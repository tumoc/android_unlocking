/*
 * edl_dump/SerialPortImpl.cpp
 * Reconstructed C++17 — Original compilation unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\SerialPortImpl.cpp
 * Source carved unit: ../src/12_edl_dump_qualcomm.c
 *   (VA 0x1400eecb0..0x1400ef4c0, 0x1400ffae0..0x140101320)
 *
 * Delegates physical OS I/O to `edl::ISerialChannel` (`edl::CWin32SerialChannel` by default,
 * or `edl::CMemoryLoopbackSerialChannel` in deterministic unit tests), keeping `<windows.h>`
 * completely out of this file and all headers.
 *
 * VA Accountability Ledger (100% of carved VAs in SerialPortImpl.cpp range):
 *   - 0x1400eecb0 (FUN_1400eecb0): serial::CSerialPort::CSerialPort (default 115200 / 1000ms)
 *   - 0x1400eed70 (FUN_1400eed70): serial::CSerialPort::CSerialPort (custom baud / timeout)
 *   - 0x1400eee70 (FUN_1400eee70): serial::CSerialPort::setDefault500msTimeouts
 *   - 0x1400eef10 (FUN_1400eef10): serial::CSerialPort::write
 *   - 0x1400eefa0 (FUN_1400eefa0): serial::CSerialPort::purge
 *   - 0x1400ef0d0..0x1400ef4c0 (FUN_1400ef0d0, FUN_1400ef1f0, FUN_1400ef300, FUN_1400ef400,
 *     FUN_1400ef4c0): serial::CSerialPort::~CSerialPort & std::make_unique<CSerialPortImpl> helpers
 *   - 0x1400ffae0 (FUN_1400ffae0): serial::CSerialPortImpl::CSerialPortImpl
 *   - 0x1400ffb90 (FUN_1400ffb90): serial::CSerialPortImpl::~CSerialPortImpl
 *   - 0x1400ffcf0 (FUN_1400ffcf0): serial::CSerialPortImpl::read (with optional tempTimeoutMs)
 *   - 0x1400ffd80 (FUN_1400ffd80): serial::CSerialPortImpl::write (with optional tempTimeoutMs)
 *   - 0x1400ffe10 (FUN_1400ffe10): serial::CSerialPortImpl::purgeAndDrain
 *   - 0x1400fff30 (FUN_1400fff30): serial::CSerialPortImpl::applyCommSettings
 *   - 0x140100200 (FUN_140100200): serial::CSerialPortImpl::open
 *   - 0x140100990 (FUN_140100990): serial::CSerialPortImpl::close
 *   - 0x140100aa0 (FUN_140100aa0): serial::CSerialPortImpl::read (core overlapped read via channel)
 *   - 0x140100c90 (FUN_140100c90): serial::CSerialPortImpl::write (core overlapped write via channel)
 *   - 0x140100ef0 (FUN_140100ef0): CancelIoEx overlapped helper (implemented inside CWin32SerialChannel)
 *   - 0x140100fc0..0x140101320 (FUN_140100fc0, FUN_140101130, FUN_140101280, FUN_140101320):
 *     Folded `std::wstring::operator+` (`L"\\\\.\\" + portName`) and move-assign helpers.
 */

#include "qunlocking/edl/edl_protocol.h"

namespace serial {

/* [VA: 0x1400ffae0 | MOBILeditForensic.exe.c:89606 | FUN_1400ffae0]
 * Reconstructed: serial::CSerialPortImpl::CSerialPortImpl
 * Original unit: SerialPortImpl.cpp
 */
CSerialPortImpl::CSerialPortImpl(const std::wstring &portName,
                                 uint32_t baudRate,
                                 uint32_t readTimeoutMs,
                                 std::shared_ptr<edl::ISerialChannel> customChannel)
    : m_channel(customChannel ? std::move(customChannel)
                              : std::make_shared<edl::CWin32SerialChannel>()) {
    m_cfg.baudRate          = baudRate;
    m_cfg.byteSize          = 8;
    m_cfg.parity            = 0;
    m_cfg.stopBits          = 0;
    m_cfg.xonXoff           = 0;
    m_cfg.dtrDsr            = 0;
    m_cfg.rtsCts            = 0;
    m_cfg.enableRts         = 1;
    m_cfg.enableDtr         = 1;
    m_cfg.readTimeoutMs     = readTimeoutMs;
    m_cfg.writeTimeoutMs    = 1000;
    m_cfg.readIntervalMs    = 0;
    m_cfg.customFlowControl = 0;

    open(portName);
}

CSerialPortImpl::CSerialPortImpl(std::shared_ptr<edl::ISerialChannel> customChannel)
    : m_channel(customChannel ? std::move(customChannel)
                              : std::make_shared<edl::CWin32SerialChannel>()) {
    m_cfg.baudRate       = 115200;
    m_cfg.byteSize       = 8;
    m_cfg.enableRts      = 1;
    m_cfg.enableDtr      = 1;
    m_cfg.readTimeoutMs  = 1000;
    m_cfg.writeTimeoutMs = 1000;
    if (m_channel && m_channel->isOpen()) {
        m_cfg = m_channel->config();
    }
}

/* [VA: 0x1400ffb90 | MOBILeditForensic.exe.c:89636 | FUN_1400ffb90]
 * Reconstructed: serial::CSerialPortImpl::~CSerialPortImpl
 * Original unit: SerialPortImpl.cpp
 */
CSerialPortImpl::~CSerialPortImpl() {
    close();
}

/* [VA: 0x140100200 | MOBILeditForensic.exe.c:89895 | FUN_140100200]
 * Reconstructed: serial::CSerialPortImpl::open
 * Original unit: SerialPortImpl.cpp
 */
bool CSerialPortImpl::open(const std::wstring &portName) {
    if (portName.empty() || !m_channel) {
        return false;
    }
    if (m_channel->isOpen()) {
        return true;
    }
    return m_channel->open(portName, m_cfg);
}

/* [VA: 0x140100990 | MOBILeditForensic.exe.c:90201 | FUN_140100990]
 * Reconstructed: serial::CSerialPortImpl::close
 * Original unit: SerialPortImpl.cpp
 */
void CSerialPortImpl::close() {
    if (m_channel) {
        m_channel->close();
    }
}

bool CSerialPortImpl::isOpen() const noexcept {
    return m_channel && m_channel->isOpen();
}

/* [VA: 0x1400fff30 | MOBILeditForensic.exe.c:89773 | FUN_1400fff30]
 * Reconstructed: serial::CSerialPortImpl::applyCommSettings
 * Original unit: SerialPortImpl.cpp
 */
bool CSerialPortImpl::applyCommSettings() {
    if (!m_channel || !m_channel->isOpen()) {
        return false;
    }
    return m_channel->applyConfig(m_cfg);
}

void CSerialPortImpl::setTimeouts(uint32_t readTimeoutMs, uint32_t writeTimeoutMs) {
    m_cfg.readTimeoutMs = readTimeoutMs;
    if (isOpen()) {
        applyCommSettings();
    }
    m_cfg.writeTimeoutMs = writeTimeoutMs;
    if (isOpen()) {
        applyCommSettings();
    }
}

/* [VA: 0x140100aa0 | MOBILeditForensic.exe.c:90246 | FUN_140100aa0]
 * [VA: 0x1400ffcf0 | MOBILeditForensic.exe.c:89681 | FUN_1400ffcf0]
 * Reconstructed: serial::CSerialPortImpl::read
 * Original unit: SerialPortImpl.cpp
 */
uint32_t CSerialPortImpl::read(void *dst, size_t maxBytes, uint32_t tempTimeoutMs) {
    if (!m_channel || !m_channel->isOpen()) {
        return 0;
    }
    if (tempTimeoutMs == 0) {
        return static_cast<uint32_t>(m_channel->read(dst, maxBytes));
    }
    const uint32_t savedReadTimeout = m_cfg.readTimeoutMs;
    m_cfg.readTimeoutMs = tempTimeoutMs;
    if (isOpen()) {
        applyCommSettings();
    }
    const uint32_t bytesRead = static_cast<uint32_t>(m_channel->read(dst, maxBytes));
    m_cfg.readTimeoutMs = savedReadTimeout;
    if (isOpen()) {
        applyCommSettings();
    }
    return bytesRead;
}

/* [VA: 0x140100c90 | MOBILeditForensic.exe.c:90325 | FUN_140100c90]
 * [VA: 0x1400ffd80 | MOBILeditForensic.exe.c:89706 | FUN_1400ffd80]
 * Reconstructed: serial::CSerialPortImpl::write
 * Original unit: SerialPortImpl.cpp
 */
size_t CSerialPortImpl::write(const void *src, size_t numBytes, uint32_t tempTimeoutMs) {
    if (!m_channel || !m_channel->isOpen()) {
        return 0;
    }
    if (tempTimeoutMs == 0) {
        return m_channel->write(src, numBytes);
    }
    const uint32_t savedWriteTimeout = m_cfg.writeTimeoutMs;
    m_cfg.writeTimeoutMs = tempTimeoutMs;
    if (isOpen()) {
        applyCommSettings();
    }
    const size_t written = m_channel->write(src, numBytes);
    m_cfg.writeTimeoutMs = savedWriteTimeout;
    if (isOpen()) {
        applyCommSettings();
    }
    return written;
}

/* [VA: 0x1400ffe10 | MOBILeditForensic.exe.c:89731 | FUN_1400ffe10]
 * Reconstructed: serial::CSerialPortImpl::purgeAndDrain
 * Original unit: SerialPortImpl.cpp
 */
void CSerialPortImpl::purgeAndDrain() {
    if (m_channel && m_channel->isOpen()) {
        m_channel->flushAndPurge();
    }
}

/* ============================================================================
 * CSerialPort Wrapper (`FUN_1400eecb0..0x1400ef0d0`)
 * ============================================================================ */

/* [VA: 0x1400eecb0 | MOBILeditForensic.exe.c:78353 | FUN_1400eecb0]
 * [VA: 0x1400eed70 | MOBILeditForensic.exe.c:78388 | FUN_1400eed70]
 * Reconstructed: serial::CSerialPort::CSerialPort
 * Original unit: SerialPortImpl.cpp
 */
CSerialPort::CSerialPort(const std::wstring &portName,
                         uint32_t baudRate,
                         uint32_t readTimeoutMs,
                         std::shared_ptr<edl::ISerialChannel> customChannel)
    : m_impl(std::make_unique<CSerialPortImpl>(portName, baudRate, readTimeoutMs, std::move(customChannel))) {}

CSerialPort::CSerialPort(std::unique_ptr<CSerialPortImpl> impl)
    : m_impl(std::move(impl)) {}

/* [VA: 0x1400ef0d0 | MOBILeditForensic.exe.c:78515 | FUN_1400ef0d0]
 * Reconstructed: serial::CSerialPort::~CSerialPort
 * Original unit: SerialPortImpl.cpp
 */
CSerialPort::~CSerialPort() = default;

bool CSerialPort::isOpen() const noexcept {
    return m_impl && m_impl->isOpen();
}

/* [VA: 0x1400eee70 | MOBILeditForensic.exe.c:78423 | FUN_1400eee70]
 * Reconstructed: serial::CSerialPort::setDefault500msTimeouts
 * Original unit: SerialPortImpl.cpp
 */
void CSerialPort::setDefault500msTimeouts() {
    if (m_impl) {
        m_impl->setTimeouts(500, 500);
    }
}

/* [VA: 0x1400eefa0 | MOBILeditForensic.exe.c:78471 | FUN_1400eefa0]
 * Reconstructed: serial::CSerialPort::purge
 * Original unit: SerialPortImpl.cpp
 */
void CSerialPort::purge() {
    if (m_impl) {
        m_impl->purgeAndDrain();
    }
}

uint32_t CSerialPort::read(void *dst, size_t maxBytes, uint32_t tempTimeoutMs) {
    return m_impl ? m_impl->read(dst, maxBytes, tempTimeoutMs) : 0;
}

/* [VA: 0x1400eef10 | MOBILeditForensic.exe.c:78444 | FUN_1400eef10]
 * Reconstructed: serial::CSerialPort::write
 * Original unit: SerialPortImpl.cpp
 */
size_t CSerialPort::write(const void *src, size_t numBytes, uint32_t tempTimeoutMs) {
    return m_impl ? m_impl->write(src, numBytes, tempTimeoutMs) : 0;
}

} // namespace serial
