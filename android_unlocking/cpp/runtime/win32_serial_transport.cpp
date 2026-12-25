/*
 * runtime/win32_serial_transport.cpp
 * Win32 overlapped COM port implementation (`CWin32SerialChannel`) &
 * deterministic in-memory loopback transport (`CMemoryLoopbackSerialChannel`).
 *
 * Isolates `<windows.h>` cleanly with `WIN32_LEAN_AND_MEAN` and `NOMINMAX`
 * so zero Win32 macros leak into public headers.
 */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "qunlocking/qt_ghidra_compat.h"
#include "win32_serial_transport.h"

#include <windows.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <mutex>

namespace edl {

namespace {

std::string wideToUtf8Log(const std::wstring &w) {
    if (w.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                                     nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                        &out[0], needed, nullptr, nullptr);
    return out;
}

} // namespace

struct CWin32SerialChannel::Impl {
    HANDLE       hComm            = nullptr;   /* +0x00 */
    COMMTIMEOUTS savedTimeouts    = {};        /* +0x30..+0x43 */
    bool         hasSavedTimeouts = false;
    OVERLAPPED   ovRead           = {};        /* +0x48..+0x67 (`hEvent` at +0x60) */
    OVERLAPPED   ovWrite          = {};        /* +0x68..+0x87 (`hEvent` at +0x80) */
    bool         opened           = false;     /* +0x88 */
    std::recursive_mutex ioMutex;

    void cancelOverlapped(LPOVERLAPPED ov) {
        if (!hComm || !ov) return;
        DWORD transferred = 0;
        BOOL ok = GetOverlappedResult(hComm, ov, &transferred, FALSE);
        DWORD err = GetLastError();
        if (!ok && err == ERROR_IO_INCOMPLETE) {
            if (!CancelIoEx(hComm, ov)) {
                DWORD cancelErr = GetLastError();
                if (cancelErr != ERROR_NOT_FOUND) {
                    qCritical() << "'CancelIoEx' failed: " << static_cast<uint32_t>(cancelErr); // SerialPortImpl.cpp:405
                }
            }
            /* Wait for cancelled overlapped I/O to complete before freeing OVERLAPPED/event */
            (void)GetOverlappedResult(hComm, ov, &transferred, TRUE);
        }
    }
};

CWin32SerialChannel::CWin32SerialChannel()
    : m_impl(std::make_unique<Impl>()) {}

CWin32SerialChannel::~CWin32SerialChannel() {
    close();
}

bool CWin32SerialChannel::isOpen() const noexcept {
    return m_impl && m_impl->opened;
}

void *CWin32SerialChannel::nativeHandle() const noexcept {
    return m_impl ? static_cast<void *>(m_impl->hComm) : nullptr;
}

bool CWin32SerialChannel::applyConfig(const SSerialConfig &cfg) {
    if (!m_impl) {
        return false;
    }
    std::lock_guard<std::recursive_mutex> lk(m_impl->ioMutex);
    m_cfg = cfg;
    if (!m_impl->hComm) {
        return false;
    }

    COMMTIMEOUTS timeouts = {};
    if (m_cfg.readTimeoutMs == 0) {
        /* Documented Win32 non-blocking immediate-return combination */
        timeouts.ReadIntervalTimeout        = MAXDWORD;
        timeouts.ReadTotalTimeoutMultiplier = 0;
        timeouts.ReadTotalTimeoutConstant   = 0;
    } else {
        timeouts.ReadIntervalTimeout        = (m_cfg.readIntervalMs != 0) ? m_cfg.readIntervalMs : MAXDWORD;
        timeouts.ReadTotalTimeoutMultiplier = MAXDWORD;
        timeouts.ReadTotalTimeoutConstant   = m_cfg.readTimeoutMs;
    }
    timeouts.WriteTotalTimeoutMultiplier = 0;
    timeouts.WriteTotalTimeoutConstant   = m_cfg.writeTimeoutMs;

    if (!SetCommTimeouts(m_impl->hComm, &timeouts)) {
        DWORD err = GetLastError();
        qCritical() << "'SetCommTimeouts' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:146
        return false;
    }

    if (!SetCommMask(m_impl->hComm, EV_ERR)) {
        DWORD err = GetLastError();
        qCritical() << "'SetCommMask' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:152
        return false;
    }

    DCB dcb = {};
    dcb.DCBlength = sizeof(DCB);
    if (!GetCommState(m_impl->hComm, &dcb)) {
        DWORD err = GetLastError();
        qCritical() << "'GetCommState' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:161
        return false;
    }

    dcb.BaudRate = m_cfg.baudRate;
    dcb.ByteSize = m_cfg.byteSize;
    dcb.Parity   = m_cfg.parity;
    dcb.fParity  = (m_cfg.parity != 0) ? TRUE : FALSE;
    dcb.StopBits = m_cfg.stopBits;
    dcb.fBinary  = TRUE;

    if (m_cfg.customFlowControl != 0) {
        return false;
    }

    if (m_cfg.rtsCts == 0) {
        dcb.fRtsControl = m_cfg.enableRts ? RTS_CONTROL_ENABLE : RTS_CONTROL_DISABLE;
        dcb.fOutxCtsFlow = FALSE;
    } else {
        dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
        dcb.fOutxCtsFlow = TRUE;
    }

    if (m_cfg.dtrDsr == 0) {
        dcb.fDtrControl = m_cfg.enableDtr ? DTR_CONTROL_ENABLE : DTR_CONTROL_DISABLE;
        dcb.fOutxDsrFlow = FALSE;
    } else {
        dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;
        dcb.fOutxDsrFlow = TRUE;
    }

    dcb.fOutX    = (m_cfg.xonXoff & 1) ? TRUE : FALSE;
    dcb.fInX     = (m_cfg.xonXoff & 1) ? TRUE : FALSE;
    dcb.XonChar  = 0x11;
    dcb.XoffChar = 0x13;

    if (!SetCommState(m_impl->hComm, &dcb)) {
        DWORD err = GetLastError();
        qCritical() << "'SetCommState' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:209
        return false;
    }
    return true;
}

bool CWin32SerialChannel::open(const std::wstring &portName, const SSerialConfig &cfg) {
    if (portName.empty() || !m_impl) {
        return false;
    }
    if (m_impl->opened) {
        return true;
    }
    m_cfg = cfg;

    /* Prefix `\\.\` when port starts with `COM` (case-insensitive) and COM number > 8 */
    std::wstring normalizedPath = portName;
    if (normalizedPath.size() > 3 &&
        _wcsnicmp(normalizedPath.c_str(), L"COM", 3) == 0) {
        long comNum = std::wcstol(normalizedPath.c_str() + 3, nullptr, 10);
        if (comNum > 8) {
            normalizedPath = L"\\\\.\\" + normalizedPath;
        }
    }

    HANDLE h = CreateFileW(normalizedPath.c_str(),
                           GENERIC_READ | GENERIC_WRITE,
                           0,
                           nullptr,
                           OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED,
                           nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        qCritical() << "Failed to open comm port: " << wideToUtf8Log(normalizedPath).c_str()
                    << " Err code:" << static_cast<uint32_t>(err); // SerialPortImpl.cpp:235
        m_impl->hComm = nullptr;
        return false;
    }
    m_impl->hComm = h;

    m_impl->ovRead = {};
    m_impl->ovRead.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!m_impl->ovRead.hEvent) {
        DWORD err = GetLastError();
        qCritical() << "'CreateEventW' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:243
        close();
        return false;
    }

    m_impl->ovWrite = {};
    m_impl->ovWrite.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!m_impl->ovWrite.hEvent) {
        DWORD err = GetLastError();
        qCritical() << "'CreateEventW' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:249
        close();
        return false;
    }

    if (!SetupComm(m_impl->hComm, 0x1000, 0x1000)) {
        DWORD err = GetLastError();
        qCritical() << "'SetupComm' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:256
        close();
        return false;
    }

    if (!GetCommTimeouts(m_impl->hComm, &m_impl->savedTimeouts)) {
        DWORD err = GetLastError();
        qCritical() << "'GetCommTimeouts' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:263
        close();
        return false;
    }
    m_impl->hasSavedTimeouts = true;

    if (!applyConfig(m_cfg)) {
        close();
        return false;
    }

    if (!PurgeComm(m_impl->hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR)) {
        DWORD err = GetLastError();
        qCritical() << "'PurgeComm' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:273
        close();
        return false;
    }

    m_impl->opened = true;
    return true;
}

void CWin32SerialChannel::close() {
    if (!m_impl) return;
    std::lock_guard<std::recursive_mutex> lk(m_impl->ioMutex);
    if (m_impl->hComm != nullptr) {
        if (m_impl->hasSavedTimeouts && !SetCommTimeouts(m_impl->hComm, &m_impl->savedTimeouts)) {
            DWORD err = GetLastError();
            qCritical() << "'SetCommTimeouts' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:285
        }
        m_impl->hasSavedTimeouts = false;
        if (m_impl->ovRead.hEvent != nullptr) {
            m_impl->cancelOverlapped(&m_impl->ovRead);
            CloseHandle(m_impl->ovRead.hEvent);
            m_impl->ovRead.hEvent = nullptr;
        }
        if (m_impl->ovWrite.hEvent != nullptr) {
            m_impl->cancelOverlapped(&m_impl->ovWrite);
            CloseHandle(m_impl->ovWrite.hEvent);
            m_impl->ovWrite.hEvent = nullptr;
        }
        CloseHandle(m_impl->hComm);
        m_impl->hComm = nullptr;
    }
    m_impl->opened = false;
}

size_t CWin32SerialChannel::read(void *dst, size_t maxBytes) {
    if (!m_impl || maxBytes == 0 || !dst) {
        return 0;
    }
    std::lock_guard<std::recursive_mutex> lk(m_impl->ioMutex);
    if (!m_impl->opened) {
        return 0;
    }

    ResetEvent(m_impl->ovRead.hEvent);

    DWORD commErrors = 0;
    COMSTAT comStat = {};
    if (!ClearCommError(m_impl->hComm, &commErrors, &comStat)) {
        DWORD err = GetLastError();
        qCritical() << "'ClearCommError' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:317
        return 0;
    }

    size_t toRead = std::min<size_t>(maxBytes, static_cast<size_t>(0xFFFFFFFFU));
    if (m_cfg.readTimeoutMs == 0) {
        toRead = std::min<size_t>(toRead, static_cast<size_t>(comStat.cbInQue));
        if (toRead == 0) {
            return 0;
        }
    }

    DWORD bytesRead = 0;
    BOOL ok = ReadFile(m_impl->hComm, dst, static_cast<DWORD>(toRead), &bytesRead, &m_impl->ovRead);
    if (!ok) {
        DWORD err = GetLastError();
        if (err != ERROR_SUCCESS && err != ERROR_IO_PENDING) {
            qCritical() << "'ReadFile' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:328
            return 0;
        }
    }

    if (GetOverlappedResult(m_impl->hComm, &m_impl->ovRead, &bytesRead, TRUE)) {
        return static_cast<size_t>(bytesRead);
    }

    DWORD err = GetLastError();
    if (err == ERROR_OPERATION_ABORTED) {
        return static_cast<size_t>(bytesRead);
    }
    qCritical() << "'GetOverlappedResult' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:336
    return 0;
}

size_t CWin32SerialChannel::write(const void *src, size_t numBytes) {
    if (!m_impl || !src || numBytes == 0) {
        return 0;
    }
    std::lock_guard<std::recursive_mutex> lk(m_impl->ioMutex);
    if (!m_impl->opened) {
        return 0;
    }

    const size_t clampedBytes = std::min<size_t>(numBytes, static_cast<size_t>(0xFFFFFFFFU));
    ResetEvent(m_impl->ovWrite.hEvent);
    DWORD bytesWritten = 0;
    BOOL ok = WriteFile(m_impl->hComm, src, static_cast<DWORD>(clampedBytes), &bytesWritten, &m_impl->ovWrite);
    DWORD err = GetLastError();

    if (!ok && err != ERROR_SUCCESS && err != ERROR_IO_PENDING) {
        qCritical() << "'WriteFile' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:359
        return 0;
    }

    /* Always wait for overlapped write completion so caller buffers and `ovWrite`
     * cannot be freed/reused while kernel I/O is still in-flight. */
    if (GetOverlappedResult(m_impl->hComm, &m_impl->ovWrite, &bytesWritten, TRUE)) {
        DWORD ovErr = GetLastError();
        if (ovErr != ERROR_OPERATION_ABORTED && static_cast<size_t>(bytesWritten) != clampedBytes) {
            qWarning() << "write timeout. err: " << static_cast<uint32_t>(ovErr); // SerialPortImpl.cpp:375
        }
        return static_cast<size_t>(bytesWritten);
    }

    DWORD ovErr = GetLastError();
    qCritical() << "'GetOverlappedResult' failed: " << static_cast<uint32_t>(ovErr); // SerialPortImpl.cpp:367
    return 0;
}

void CWin32SerialChannel::flushAndPurge() {
    if (!m_impl) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lk(m_impl->ioMutex);
    if (!m_impl->opened) {
        return;
    }
    uint32_t savedReadTimeout = m_cfg.readTimeoutMs;
    m_cfg.readTimeoutMs = 1;
    applyConfig(m_cfg);

    uint8_t drainBuf[1024] = {};
    (void)read(drainBuf, sizeof(drainBuf));

    m_cfg.readTimeoutMs = savedReadTimeout;
    if (m_impl->opened) {
        applyConfig(m_cfg);
    }

    if (!PurgeComm(m_impl->hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR)) {
        DWORD err = GetLastError();
        qCritical() << "'PurgeComm' failed: " << static_cast<uint32_t>(err); // SerialPortImpl.cpp:84
    }

    m_impl->cancelOverlapped(&m_impl->ovWrite);
    m_impl->cancelOverlapped(&m_impl->ovRead);
}

/* ============================================================================
 * CMemoryLoopbackSerialChannel Implementation
 * ============================================================================ */
bool CMemoryLoopbackSerialChannel::open(const std::wstring &portName, const SSerialConfig &cfg) {
    std::lock_guard<std::mutex> lk(m_mtx);
    if (!m_allowOpen || portName.empty()) {
        return false;
    }
    m_portName = portName;
    m_cfg      = cfg;
    m_isOpen   = true;
    return true;
}

void CMemoryLoopbackSerialChannel::close() {
    std::lock_guard<std::mutex> lk(m_mtx);
    m_isOpen = false;
}

bool CMemoryLoopbackSerialChannel::applyConfig(const SSerialConfig &cfg) {
    std::lock_guard<std::mutex> lk(m_mtx);
    m_cfg = cfg;
    return m_isOpen;
}

size_t CMemoryLoopbackSerialChannel::read(void *dst, size_t maxBytes) {
    std::lock_guard<std::mutex> lk(m_mtx);
    if (!m_isOpen || !dst || maxBytes == 0) {
        return 0;
    }

    if (m_packetFraming) {
        if (m_rxPackets.empty()) {
            return 0;
        }
        auto &front = m_rxPackets.front();
        const size_t n = std::min(maxBytes, front.size());
        std::memcpy(dst, front.data(), n);
        if (n == front.size()) {
            m_rxPackets.pop_front();
        } else {
            front.erase(front.begin(), front.begin() + static_cast<ptrdiff_t>(n));
        }
        return n;
    }

    const size_t n = std::min(maxBytes, m_rxStream.size());
    auto *out = static_cast<uint8_t *>(dst);
    for (size_t i = 0; i < n; ++i) {
        out[i] = m_rxStream.front();
        m_rxStream.pop_front();
    }
    return n;
}

size_t CMemoryLoopbackSerialChannel::write(const void *src, size_t numBytes) {
    TWriteResponder responderCopy;
    {
        std::lock_guard<std::mutex> lk(m_mtx);
        if (!m_isOpen || !src || numBytes == 0) {
            return 0;
        }
        const auto *bytes = static_cast<const uint8_t *>(src);
        m_txPackets.emplace_back(bytes, bytes + numBytes);
        responderCopy = m_responder;
    }
    if (responderCopy) {
        responderCopy(static_cast<const uint8_t *>(src), numBytes, *this);
    }
    return numBytes;
}

void CMemoryLoopbackSerialChannel::flushAndPurge() {
    std::lock_guard<std::mutex> lk(m_mtx);
    m_rxPackets.clear();
    m_rxStream.clear();
}

void CMemoryLoopbackSerialChannel::setWriteResponder(TWriteResponder responder) {
    std::lock_guard<std::mutex> lk(m_mtx);
    m_responder = std::move(responder);
}

void CMemoryLoopbackSerialChannel::enqueueRxPacket(const void *data, size_t len) {
    if (!data || len == 0) return;
    std::lock_guard<std::mutex> lk(m_mtx);
    const auto *b = static_cast<const uint8_t *>(data);
    if (m_packetFraming) {
        m_rxPackets.emplace_back(b, b + len);
    } else {
        m_rxStream.insert(m_rxStream.end(), b, b + len);
    }
}

void CMemoryLoopbackSerialChannel::enqueueRxPacket(const std::vector<uint8_t> &packet) {
    enqueueRxPacket(packet.data(), packet.size());
}

void CMemoryLoopbackSerialChannel::enqueueRxString(const std::string &str) {
    enqueueRxPacket(str.data(), str.size());
}

std::vector<std::vector<uint8_t>> CMemoryLoopbackSerialChannel::takeTxPackets() {
    std::lock_guard<std::mutex> lk(m_mtx);
    std::vector<std::vector<uint8_t>> out;
    out.swap(m_txPackets);
    return out;
}

std::vector<uint8_t> CMemoryLoopbackSerialChannel::takeAllTxBytes() {
    std::lock_guard<std::mutex> lk(m_mtx);
    std::vector<uint8_t> flat;
    for (const auto &pkt : m_txPackets) {
        flat.insert(flat.end(), pkt.begin(), pkt.end());
    }
    m_txPackets.clear();
    return flat;
}

size_t CMemoryLoopbackSerialChannel::pendingRxBytes() const {
    std::lock_guard<std::mutex> lk(m_mtx);
    size_t total = m_rxStream.size();
    for (const auto &pkt : m_rxPackets) {
        total += pkt.size();
    }
    return total;
}

} // namespace edl
