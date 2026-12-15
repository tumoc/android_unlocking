/*
 * KirinXmodem.cpp
 * Reconstructed C++17 implementation for CKirinXmodem (Huawei HiSilicon
 * `HUAWEI USB COM` VID `0x12D1` PID `0x3609` XMODEM-variant bootloader frame
 * builder and overlapped Win32 / transport uploader).
 *
 * Original unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\KirinXmodem.cpp
 * Carved source:
 *   ../src/13_soc_hardware_key_manager_and_kirin.c (0x1403b8ab0..0x1403b8ff0,
 *   0x1403b9100, 0x1403b9e70, 0x1403ba310, 0x1403bab40, 0x1403baf10,
 *   0x14158b130..0x14158bc70) paired with MOBILeditForensic.exe.c
 *   lines 659520..660260 (0x140407470..0x140408720).
 *
 * VA Ledger (100% accounted):
 *   Domain functions reconstructed below:
 *     - 0x1403b8ab0 (FUN_1403b8ab0): CKirinXmodem::readFromDeviceLoop
 *     - 0x1403b8ff0 (FUN_1403b8ff0): CKirinXmodem::disconnect (Win32 handle closer)
 *     - 0x1403b9100 (FUN_1403b9100): invokeReadListenerAndReportProgress
 *     - 0x1403b9e70 (FUN_1403b9e70): queryComInQueueBytes (ClearCommError cbInQue)
 *     - 0x1403bab40 (FUN_1403bab40): overlappedComRead (ReadFile + GetOverlappedResult)
 *     - 0x1403baf10 (FUN_1403baf10): waitComRxBytes (WaitCommEvent + ClearCommError)
 *     - 0x140407470 (FUN_140407470): CKirinXmodem::ensureConnected
 *     - 0x1404074c0 (FUN_1404074c0): CKirinXmodem::connectToComPort
 *     - 0x140407910 (FUN_140407910): CKirinXmodem::computeCrc16Ccitt
 *     - 0x1404079b0 (FUN_1404079b0): CKirinXmodem::buildDataFrame (0xDA)
 *     - 0x140407a00 (FUN_140407a00): CKirinXmodem::disconnect
 *     - 0x140407a70 (FUN_140407a70): appendCrc16BigEndian
 *     - 0x140407b10 (FUN_140407b10): initFrameHeader (opcode, seq, ~seq, ++seq)
 *     - 0x140407b90 (FUN_140407b90): CKirinXmodem::buildHeadFrame (0xFE)
 *     - 0x140407c60 (FUN_140407c60): CKirinXmodem::buildProbeFrame (0xCD)
 *     - 0x140407c90 (FUN_140407c90): openWin32ComPort115200
 *     - 0x1404081d0 (FUN_1404081d0): CKirinXmodem::sendFrame (ACK 0xAA / NAK 0x55 check)
 *     - 0x140408570 (FUN_140408570): waitAndReadStringChunk
 *     - 0x140408630 (FUN_140408630): CKirinXmodem::buildTailFrame (0xED)
 *     - 0x140408660 (FUN_140408660): overlappedComWrite
 *   Folded MSVC x64 SEH / C++ EH catch & unwind thunks in 0x14158b130..0x14158bc60:
 *     - 0x14158b130, 0x14158b250: catch loggers (KirinXmodem.cpp line 0x90)
 *     - 0x14158b3b0             : catch logger (KirinXmodem.cpp line 0x80)
 *     - 0x14158b630             : MsvcStdString unwind helper
 *     - 0x14158b660, 0x14158b780: catch loggers (KirinXmodem.cpp line 0x99)
 *     - 0x14158b880..0x14158ba30: catch loggers (KirinXmodem.cpp line 0xa7)
 *     - 0x14158bab0..0x14158bc60: catch loggers (KirinXmodem.cpp line 0xa2)
 */

#include "qunlocking/kirin_source.h"
#include "../include/android_unlocking_structs.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <cstring>
#include <stdexcept>

namespace qunlocking {

struct CKirinXmodem::SWin32ComHandles {
#ifdef _WIN32
    HANDLE hCom        = INVALID_HANDLE_VALUE; /* +0x00 */
    HANDLE hWaitEvent  = nullptr;              /* +0x08 */
    HANDLE hReadEvent  = nullptr;              /* +0x10 */
    HANDLE hWriteEvent = nullptr;              /* +0x18 */

    ~SWin32ComHandles() {
        closeAll();
    }

    bool isOpen() const noexcept {
        return hCom != nullptr && hCom != INVALID_HANDLE_VALUE;
    }

    /* [VA: 0x1403b8ff0 | MOBILeditForensic.exe.c:600549 | FUN_1403b8ff0] */
    void closeAll() noexcept {
        if (hCom != nullptr && hCom != INVALID_HANDLE_VALUE) {
            ::CloseHandle(hCom);
            hCom = INVALID_HANDLE_VALUE;
        }
        if (hWaitEvent != nullptr) {
            ::CloseHandle(hWaitEvent);
            hWaitEvent = nullptr;
        }
        if (hReadEvent != nullptr) {
            ::CloseHandle(hReadEvent);
            hReadEvent = nullptr;
        }
        if (hWriteEvent != nullptr) {
            ::CloseHandle(hWriteEvent);
            hWriteEvent = nullptr;
        }
    }
#else
    bool isOpen() const noexcept { return false; }
    void closeAll() noexcept {}
#endif
};

namespace {

#ifdef _WIN32
/* [VA: 0x1403b9e70 | MOBILeditForensic.exe.c:601311 | FUN_1403b9e70] */
DWORD queryComInQueueBytes(HANDLE hCom) noexcept {
    DWORD errors = 0;
    COMSTAT stat{};
    if (::ClearCommError(hCom, &errors, &stat) != FALSE && errors == 0) {
        return stat.cbInQue;
    }
    return 0;
}

/* [VA: 0x1403baf10 | MOBILeditForensic.exe.c:602132 | FUN_1403baf10] */
DWORD waitComRxBytes(CKirinXmodem::SWin32ComHandles *handles, DWORD timeoutMs) noexcept {
    if (!handles || !handles->isOpen()) {
        return 0;
    }

    DWORD errors = 0;
    COMSTAT stat{};
    if (::ClearCommError(handles->hCom, &errors, &stat) != FALSE &&
        errors == 0 && stat.cbInQue != 0) {
        return stat.cbInQue;
    }

    for (int attempt = 0; attempt < 2; ++attempt) {
        OVERLAPPED ov{};
        ::ResetEvent(handles->hWaitEvent);
        ov.hEvent = handles->hWaitEvent;
        DWORD evtMask = 0;

        if (::WaitCommEvent(handles->hCom, &evtMask, &ov) == FALSE) {
            const DWORD err = ::GetLastError();
            if (err == ERROR_IO_PENDING) {
                const DWORD waitRes = ::WaitForSingleObject(ov.hEvent, timeoutMs);
                if (waitRes == WAIT_OBJECT_0) {
                    COMSTAT afterStat{};
                    DWORD afterErr = 0;
                    if (::ClearCommError(handles->hCom, &afterErr, &afterStat) != FALSE &&
                        afterErr == 0 && afterStat.cbInQue != 0) {
                        return afterStat.cbInQue;
                    }
                    continue;
                }
                if (waitRes == WAIT_TIMEOUT) {
                    ::CancelIo(handles->hCom);
                    return queryComInQueueBytes(handles->hCom);
                }
                qCritical() << "Cannot wait on data" << " (" << ::GetLastError() << ")";
            } else {
                qCritical() << "Waiting on data failed: " << err;
            }
            ::CancelIo(handles->hCom);
            break;
        }

        COMSTAT nowStat{};
        DWORD nowErr = 0;
        if (::ClearCommError(handles->hCom, &nowErr, &nowStat) != FALSE &&
            nowErr == 0 && nowStat.cbInQue != 0) {
            return nowStat.cbInQue;
        }
    }

    return 0;
}

/* [VA: 0x1403bab40 | MOBILeditForensic.exe.c:601948 | FUN_1403bab40] */
DWORD overlappedComRead(CKirinXmodem::SWin32ComHandles *handles,
                        void *buffer, DWORD maxBytes) noexcept {
    if (!handles || !handles->isOpen() || maxBytes == 0) {
        return 0;
    }

    OVERLAPPED ov{};
    ::ResetEvent(handles->hReadEvent);
    ov.hEvent = handles->hReadEvent;
    DWORD bytesRead = 0;

    if (::ReadFile(handles->hCom, buffer, maxBytes, &bytesRead, &ov) == FALSE) {
        if (::GetLastError() == ERROR_IO_PENDING) {
            if (::GetOverlappedResult(handles->hCom, &ov, &bytesRead, FALSE) != FALSE) {
                return bytesRead;
            }
        }
        ::CancelIo(handles->hCom);
    }
    return bytesRead;
}

/* [VA: 0x140408660 | MOBILeditForensic.exe.c:660224 | FUN_140408660] */
bool overlappedComWrite(CKirinXmodem::SWin32ComHandles *handles,
                        const void *data, uint32_t size, DWORD timeoutMs) noexcept {
    if (!handles || !handles->isOpen()) {
        return size == 0;
    }

    OVERLAPPED ov{};
    ::ResetEvent(handles->hWriteEvent);
    ov.hEvent = handles->hWriteEvent;
    DWORD written = 0;

    if (::WriteFile(handles->hCom, data, size, nullptr, &ov) != FALSE) {
        return true;
    }
    if (::GetLastError() == ERROR_IO_PENDING) {
        if (::WaitForSingleObject(ov.hEvent, timeoutMs) == WAIT_OBJECT_0 &&
            ::GetOverlappedResult(handles->hCom, &ov, &written, FALSE) != FALSE) {
            return written == size;
        }
    }
    ::CancelIo(handles->hCom);
    return false;
}

/* [VA: 0x140407c90 | MOBILeditForensic.exe.c:659867 | FUN_140407c90] */
bool openWin32ComPort115200(CKirinXmodem::SWin32ComHandles *handles,
                            const char *devicePath) noexcept {
    if (!handles || !devicePath) {
        return false;
    }

    for (int retry = 0; retry < 15; ++retry) {
        handles->hCom = ::CreateFileA(devicePath,
                                      GENERIC_READ | GENERIC_WRITE,
                                      0,
                                      nullptr,
                                      OPEN_EXISTING,
                                      FILE_FLAG_OVERLAPPED,
                                      nullptr);
        if (handles->hCom != INVALID_HANDLE_VALUE) {
            break;
        }
        ::Sleep(200);
    }

    if (handles->hCom == INVALID_HANDLE_VALUE) {
        qCritical() << "Cannot open port: " << devicePath
                    << " (" << ::GetLastError() << ")";
        return false;
    }

    if (::PurgeComm(handles->hCom,
                    PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR) == FALSE) {
        qCritical() << "Cannot purge port" << " (" << ::GetLastError() << ")";
        return false;
    }

    DCB dcb{};
    dcb.DCBlength = sizeof(DCB);
    if (::GetCommState(handles->hCom, &dcb) == FALSE) {
        qCritical() << "Cannot get port state" << " (" << ::GetLastError() << ")";
        return false;
    }

    dcb.BaudRate = CBR_115200; /* 0x1C200 */
    dcb.Parity   = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    dcb.ByteSize = 8;
    if (::SetCommState(handles->hCom, &dcb) == FALSE) {
        qCritical() << "Cannot set port state" << " (" << ::GetLastError() << ")";
        return false;
    }

    if (::SetupComm(handles->hCom, 0x1000, 0x1000) == FALSE) {
        qCritical() << "Cannot set port buffers" << " (" << ::GetLastError() << ")";
        return false;
    }

    COMMTIMEOUTS timeouts{};
    timeouts.ReadIntervalTimeout         = MAXDWORD;
    timeouts.ReadTotalTimeoutMultiplier  = 0;
    timeouts.ReadTotalTimeoutConstant    = 0;
    timeouts.WriteTotalTimeoutMultiplier = 2000;
    timeouts.WriteTotalTimeoutConstant   = 1;
    if (::SetCommTimeouts(handles->hCom, &timeouts) == FALSE) {
        qCritical() << "Cannot set port timeouts" << " (" << ::GetLastError() << ")";
        return false;
    }

    if (::SetCommMask(handles->hCom, EV_RXCHAR) == FALSE) {
        qCritical() << "Cannot set port mask" << " (" << ::GetLastError() << ")";
        return false;
    }

    handles->hWaitEvent  = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    handles->hReadEvent  = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    handles->hWriteEvent = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!handles->hWaitEvent || !handles->hReadEvent || !handles->hWriteEvent) {
        qCritical() << "Cannot create events" << " (" << ::GetLastError() << ")";
        return false;
    }

    qInfo() << "Successfuly opened port: " << devicePath;
    return true;
}
#endif

/* [VA: 0x140407b10 | MOBILeditForensic.exe.c:659812 | FUN_140407b10] */
void initFrameHeader(QByteArray *outFrame, uint8_t opcode, uint8_t *inOutSeq) {
    const uint8_t seq = inOutSeq ? *inOutSeq : 0U;
    const uint8_t invSeq = static_cast<uint8_t>(~seq);
    outFrame->clear();
    outFrame->append(static_cast<char>(opcode));
    outFrame->append(static_cast<char>(seq));
    outFrame->append(static_cast<char>(invSeq));
    if (inOutSeq) {
        *inOutSeq = static_cast<uint8_t>(seq + 1U);
    }
}

/* [VA: 0x140407a70 | MOBILeditForensic.exe.c:659786 | FUN_140407a70] */
void appendCrc16BigEndian(QByteArray *inOutFrame) {
    const uint16_t crc = CKirinXmodem::computeCrc16Ccitt(*inOutFrame);
    const char crcBytes[2] = {
        static_cast<char>((crc >> 8) & 0xFFU),
        static_cast<char>(crc & 0xFFU)
    };
    inOutFrame->append(crcBytes, 2);
}

} // namespace

CKirinXmodem::CKirinXmodem()
    : m_transport(nullptr)
    , m_win32Handles(std::make_unique<SWin32ComHandles>()) {
}

CKirinXmodem::CKirinXmodem(std::shared_ptr<ISerialOrFastbootTransport> transport)
    : m_transport(std::move(transport))
    , m_win32Handles(std::make_unique<SWin32ComHandles>()) {
}

CKirinXmodem::~CKirinXmodem() {
    disconnect();
}

void CKirinXmodem::setTransport(
    std::shared_ptr<ISerialOrFastbootTransport> transport) noexcept {
    m_transport = std::move(transport);
}

bool CKirinXmodem::isConnected() const noexcept {
    if (m_transport && m_transport->serialIsOpen()) {
        return true;
    }
    return m_win32Handles && m_win32Handles->isOpen();
}

/* [VA: 0x140407470 | MOBILeditForensic.exe.c:659516 | FUN_140407470]
 * Reconstructed: qunlocking::CKirinXmodem::ensureConnected
 * Original unit: KirinXmodem.cpp
 */
void CKirinXmodem::ensureConnected() const {
    if (!isConnected()) {
        throw std::runtime_error("Xmodem communicator is not connected to a COM port");
    }
}

/* [VA: 0x140407a00 | MOBILeditForensic.exe.c:659758 | FUN_140407a00]
 * [VA: 0x1403b8ff0 | MOBILeditForensic.exe.c:600549 | FUN_1403b8ff0]
 * Reconstructed: qunlocking::CKirinXmodem::disconnect
 * Original unit: KirinXmodem.cpp / KirinSource.cpp
 */
void CKirinXmodem::disconnect() noexcept {
    if (m_transport && m_transport->serialIsOpen()) {
        m_transport->serialClose();
    }
    if (m_win32Handles) {
        m_win32Handles->closeAll();
    }
}

/* [VA: 0x1404074c0 | MOBILeditForensic.exe.c:659534 | FUN_1404074c0]
 * Reconstructed: qunlocking::CKirinXmodem::connectToComPort
 * Original unit: KirinXmodem.cpp
 *
 * Opens `\\.\COM<comPortNumber>` at 115200 8N1 (or mock transport), sends an
 * initial `0xCD` probe packet, and verifies that the device responds.
 */
bool CKirinXmodem::connectToComPort(int comPortNumber) {
    disconnect();
    if (comPortNumber < 0) {
        return false;
    }

    uint8_t seq = 0;
    const QByteArray probeFrame = buildProbeFrame(&seq);

    if (m_transport) {
        if (!m_transport->serialOpen(comPortNumber, 115200)) {
            return false;
        }
        if (!m_transport->serialWrite(probeFrame.constData(),
                                      static_cast<uint32_t>(probeFrame.size()),
                                      0xFFFFFFFFU)) {
            m_transport->serialClose();
            return false;
        }
        uint8_t rxBuf[64]{};
        const uint32_t nRead = m_transport->serialWaitAndRead(rxBuf, sizeof(rxBuf), 20U);
        if (nRead == 0) {
            m_transport->serialClose();
            return false;
        }
        return true;
    }

#ifdef _WIN32
    QString comPath = QString::fromLatin1("\\\\.\\COM%1")
                          .arg(static_cast<int64_t>(comPortNumber));
    auto handles = std::make_unique<SWin32ComHandles>();
    if (!openWin32ComPort115200(handles.get(), comPath.toUtf8().constData())) {
        return false;
    }

    if (!overlappedComWrite(handles.get(),
                            probeFrame.constData(),
                            static_cast<uint32_t>(probeFrame.size()),
                            INFINITE)) {
        return false;
    }

    const DWORD avail = waitComRxBytes(handles.get(), 20U);
    if (avail == 0) {
        return false;
    }
    std::vector<uint8_t> drain(avail, 0);
    if (overlappedComRead(handles.get(), drain.data(), avail) == 0) {
        return false;
    }

    m_win32Handles = std::move(handles);
    return true;
#else
    return false;
#endif
}

/* [VA: 0x140407910 | MOBILeditForensic.exe.c:659728 | FUN_140407910]
 * Reconstructed: qunlocking::CKirinXmodem::computeCrc16Ccitt
 * Original unit: KirinXmodem.cpp
 *
 * Augmented CRC-16/XMODEM (poly = 0x1021, init = 0x0000, big-endian byte stream,
 * equivalent to table `DAT_141ce7e20` with two trailing 0x00 augmentation steps).
 */
uint16_t CKirinXmodem::computeCrc16Ccitt(const uint8_t *data, size_t size) noexcept {
    uint16_t crc = 0x0000U;
    if (data != nullptr) {
        for (size_t i = 0; i < size; ++i) {
            crc ^= static_cast<uint16_t>(static_cast<uint16_t>(data[i]) << 8);
            for (int bit = 0; bit < 8; ++bit) {
                if ((crc & 0x8000U) != 0U) {
                    crc = static_cast<uint16_t>((crc << 1) ^ 0x1021U);
                } else {
                    crc = static_cast<uint16_t>(crc << 1);
                }
            }
        }
    }
    return crc;
}

uint16_t CKirinXmodem::computeCrc16Ccitt(const QByteArray &data) noexcept {
    return computeCrc16Ccitt(reinterpret_cast<const uint8_t *>(data.constData()),
                             static_cast<size_t>(data.size()));
}

/* [VA: 0x140407c60 | MOBILeditForensic.exe.c:659857 | FUN_140407c60] */
QByteArray CKirinXmodem::buildProbeFrame(uint8_t *inOutSeq) {
    QByteArray frame;
    initFrameHeader(&frame, kCmdProbe, inOutSeq); /* 0xCD, seq, ~seq */
    appendCrc16BigEndian(&frame);
    return frame;
}

/* [VA: 0x140407b90 | MOBILeditForensic.exe.c:659830 | FUN_140407b90]
 * Head packet: `0xFE`, `seq` (0x00), `~seq` (0xFF), `imageType` (0x01),
 * `totalBytes` (BE32), `targetAddress` (BE32), `crc16` (BE16).
 */
QByteArray CKirinXmodem::buildHeadFrame(uint8_t imageType,
                                        uint32_t totalBytes,
                                        uint32_t targetAddress,
                                        uint8_t *inOutSeq) {
    QByteArray frame;
    initFrameHeader(&frame, kCmdHead, inOutSeq); /* 0xFE, 0x00, 0xFF */
    frame.append(static_cast<char>(imageType));

    const char sizeBe[4] = {
        static_cast<char>((totalBytes >> 24) & 0xFFU),
        static_cast<char>((totalBytes >> 16) & 0xFFU),
        static_cast<char>((totalBytes >> 8)  & 0xFFU),
        static_cast<char>(totalBytes & 0xFFU)
    };
    frame.append(sizeBe, 4);

    const char addrBe[4] = {
        static_cast<char>((targetAddress >> 24) & 0xFFU),
        static_cast<char>((targetAddress >> 16) & 0xFFU),
        static_cast<char>((targetAddress >> 8)  & 0xFFU),
        static_cast<char>(targetAddress & 0xFFU)
    };
    frame.append(addrBe, 4);

    appendCrc16BigEndian(&frame);
    return frame;
}

/* [VA: 0x1404079b0 | MOBILeditForensic.exe.c:659747 | FUN_1404079b0]
 * Data chunk packet: `0xDA`, `seq`, `~seq`, `chunkData[0..chunkSize-1]`, `crc16` (BE16).
 */
QByteArray CKirinXmodem::buildDataFrame(const char *chunkData,
                                        int chunkSize,
                                        uint8_t *inOutSeq) {
    QByteArray frame;
    initFrameHeader(&frame, kCmdData, inOutSeq); /* 0xDA */
    if (chunkData && chunkSize > 0) {
        frame.append(chunkData, chunkSize);
    }
    appendCrc16BigEndian(&frame);
    return frame;
}

/* [VA: 0x140408630 | MOBILeditForensic.exe.c:660214 | FUN_140408630]
 * Tail packet: `0xED`, `seq`, `~seq`, `crc16` (BE16).
 */
QByteArray CKirinXmodem::buildTailFrame(uint8_t *inOutSeq) {
    QByteArray frame;
    initFrameHeader(&frame, kCmdTail, inOutSeq); /* 0xED */
    appendCrc16BigEndian(&frame);
    return frame;
}

/* [VA: 0x1404081d0 | MOBILeditForensic.exe.c:660031 | FUN_1404081d0]
 * Reconstructed: qunlocking::CKirinXmodem::sendFrame
 * Original unit: KirinXmodem.cpp
 *
 * Writes `frame` to the serial port; if `verifyAck` is true, reads 1 response
 * byte (20 ms wait) and compares against `expectedResponse` (0xAA ACK vs 0x55 NAK).
 */
void CKirinXmodem::sendFrame(const QByteArray &frame,
                             bool verifyAck,
                             uint8_t expectedResponse) {
    ensureConnected();

    bool writeOk = false;
    if (m_transport && m_transport->serialIsOpen()) {
        writeOk = m_transport->serialWrite(frame.constData(),
                                           static_cast<uint32_t>(frame.size()),
                                           0xFFFFFFFFU);
    } else {
#ifdef _WIN32
        writeOk = overlappedComWrite(m_win32Handles.get(),
                                     frame.constData(),
                                     static_cast<uint32_t>(frame.size()),
                                     INFINITE);
#endif
    }

    if (!writeOk) {
        throw std::runtime_error("Failed writing to the COM port");
    }

    if (!verifyAck) {
        return;
    }

    uint8_t rxBuf[16]{};
    uint32_t rxCount = 0;
    if (m_transport && m_transport->serialIsOpen()) {
        rxCount = m_transport->serialWaitAndRead(rxBuf, 1U, 20U);
    } else {
#ifdef _WIN32
        const DWORD avail = waitComRxBytes(m_win32Handles.get(), 20U);
        if (avail > 0) {
            const DWORD toRead = (avail < sizeof(rxBuf))
                ? avail
                : static_cast<DWORD>(sizeof(rxBuf));
            rxCount = overlappedComRead(m_win32Handles.get(), rxBuf, toRead);
        }
#endif
    }

    if (rxCount != 1U) {
        throw std::runtime_error("Failed reading device response");
    }

    if (rxBuf[0] != expectedResponse) {
        QString msg = QString::fromLatin1("Recieved response %1, expected %2")
                          .arg(static_cast<uint64_t>(rxBuf[0]), 2, 16, '0')
                          .arg(static_cast<uint64_t>(expectedResponse), 2, 16, '0');
        throw std::runtime_error(msg.toUtf8().constData());
    }
}

/* [VA: 0x1403b8ab0 | MOBILeditForensic.exe.c:600240 | FUN_1403b8ab0]
 * [VA: 0x1403b9100 | MOBILeditForensic.exe.c:600596 | FUN_1403b9100]
 * Reconstructed: qunlocking::CKirinXmodem::readFromDeviceLoop
 * Original unit: KirinSource.cpp / KirinXmodem.cpp
 */
void CKirinXmodem::readFromDeviceLoop(
    const KirinListenerFn &listener,
    const QString &listenerName,
    std::function<void(int64_t, int64_t)> progressCb) {
    if (!listener) {
        throw std::bad_function_call();
    }

    auto invokeListener = [&](const QByteArray &chunk, bool &firstStep,
                              int64_t &accumulated) -> int {
        int remaining = 0;
        if (!listener(chunk, &remaining)) {
            QString err = QString::fromLatin1("Listener failure: %1").arg(listenerName);
            throw std::runtime_error(err.toUtf8().constData());
        }
        if (firstStep) {
            if (remaining == 4) {
                return 4;
            }
            if (progressCb) {
                progressCb(0, remaining);
            }
            firstStep = false;
            if (chunk.size() == 4) {
                return remaining;
            }
        }
        accumulated += chunk.size();
        if (progressCb) {
            progressCb(accumulated, accumulated + remaining);
        }
        return remaining;
    };

    bool firstStep = true;
    int64_t accumulated = 0;
    int remaining = invokeListener(QByteArray(), firstStep, accumulated);

    while (remaining > 0) {
        uint8_t probeSeq = 0;
        const QByteArray probe = buildProbeFrame(&probeSeq);
        sendFrame(probe, /*verifyAck=*/false, 0);

        QByteArray rxChunk;
        if (m_transport && m_transport->serialIsOpen()) {
            uint8_t buf[4096];
            const uint32_t n = m_transport->serialWaitAndRead(buf, sizeof(buf), 20U);
            if (n > 0) {
                rxChunk = QByteArray(reinterpret_cast<const char *>(buf),
                                     static_cast<int>(n));
            }
        } else {
#ifdef _WIN32
            const DWORD avail = waitComRxBytes(m_win32Handles.get(), 20U);
            if (avail > 0) {
                std::vector<char> tmp(avail, '\0');
                const DWORD got = overlappedComRead(m_win32Handles.get(), tmp.data(), avail);
                if (got > 0) {
                    rxChunk = QByteArray(tmp.data(), static_cast<int>(got));
                }
            }
#endif
        }

        remaining = invokeListener(rxChunk, firstStep, accumulated);
    }
}

/* [VA: 0x1403ba310 | MOBILeditForensic.exe.c:601532 | FUN_1403ba310 (XMODEM upload loop)]
 * Reconstructed: qunlocking::CKirinXmodem::uploadImage
 * Original unit: KirinSource.cpp / KirinXmodem.cpp
 *
 * Sends Head frame (`0xFE 0x00 0xFF` + type + totalSize BE32 + address BE32 + CRC16),
 * streams `0x400`-byte Data frames (`0xDA` + seq + ~seq + chunk + CRC16), and finishes
 * with Tail frame (`0xED` + seq + ~seq + CRC16), verifying `0xAA` ACK after each frame.
 */
void CKirinXmodem::uploadImage(uint32_t targetAddress,
                               const QByteArray &payload,
                               uint8_t imageType,
                               std::function<void(int64_t, int64_t)> progressCb) {
    const int totalSize = payload.size();
    if (progressCb) {
        progressCb(0, totalSize);
    }

    uint8_t seq = 0; /* Head packet starts at seq = 0x00 -> 0xFE 0x00 0xFF */
    const QByteArray head = buildHeadFrame(
        imageType, static_cast<uint32_t>(totalSize), targetAddress, &seq);
    sendFrame(head, /*verifyAck=*/true, kResponseAck);

    const char *cursor = payload.constData();
    int remaining = totalSize;
    while (remaining > 0) {
        const int chunkLen = (remaining > static_cast<int>(kMaxChunkBytes))
            ? static_cast<int>(kMaxChunkBytes)
            : remaining;
        const QByteArray dataFrame = buildDataFrame(cursor, chunkLen, &seq);
        sendFrame(dataFrame, /*verifyAck=*/true, kResponseAck);

        cursor += chunkLen;
        remaining -= chunkLen;
        if (progressCb) {
            progressCb(totalSize - remaining, totalSize);
        }
    }

    if (progressCb) {
        progressCb(totalSize, totalSize);
    }

    const QByteArray tail = buildTailFrame(&seq);
    sendFrame(tail, /*verifyAck=*/true, kResponseAck);
}

} // namespace qunlocking
