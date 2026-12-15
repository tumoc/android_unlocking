/*
 * runtime/win32_serial_transport.h
 * Clean abstract serial transport interface (`edl::ISerialChannel`),
 * Win32 overlapped COM port implementation (`edl::CWin32SerialChannel`),
 * and deterministic in-memory loopback transport (`edl::CMemoryLoopbackSerialChannel`)
 * for unit testing Sahara, Firehose XML, Streaming DLOAD, and HDLC without hardware.
 *
 * Notice: <windows.h> is strictly isolated inside win32_serial_transport.cpp so headers
 * remain 100% clean under `/FIqunlocking/qt_ghidra_compat.h`.
 */
#ifndef MOBILEDIT_QUNLOCKING_RUNTIME_WIN32_SERIAL_TRANSPORT_H
#define MOBILEDIT_QUNLOCKING_RUNTIME_WIN32_SERIAL_TRANSPORT_H

#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace edl {

struct SSerialConfig {
    uint32_t baudRate          = 115200; /* 0x1C200 */
    uint8_t  byteSize          = 8;
    uint8_t  parity            = 0;      /* NOPARITY */
    uint8_t  stopBits          = 0;      /* ONESTOPBIT */
    uint8_t  xonXoff           = 0;
    uint8_t  rtsCts            = 0;
    uint8_t  dtrDsr            = 0;
    uint8_t  enableDtr         = 1;      /* +0x28 = 0x01 */
    uint8_t  enableRts         = 1;      /* +0x29 = 0x01 */
    uint32_t readTimeoutMs     = 1000;
    uint32_t readIntervalMs    = 0;
    uint32_t writeTimeoutMs    = 1000;
    uint64_t customFlowControl = 0;      /* +0x20 */
};

class ISerialChannel {
public:
    virtual ~ISerialChannel() = default;

    virtual bool open(const std::wstring &portName, const SSerialConfig &cfg) = 0;
    virtual void close() = 0;
    virtual bool isOpen() const noexcept = 0;

    virtual bool applyConfig(const SSerialConfig &cfg) = 0;
    virtual const SSerialConfig &config() const noexcept = 0;

    virtual size_t read(void *dst, size_t maxBytes) = 0;
    virtual size_t write(const void *src, size_t numBytes) = 0;
    virtual void flushAndPurge() = 0;
};

/* ============================================================================
 * CWin32SerialChannel — Win32 COM port transport (`CreateFileW`, `SetupComm`,
 * `GetCommState`/`SetCommState`, `GetCommTimeouts`/`SetCommTimeouts`,
 * `PurgeComm`, overlapped `ReadFile`/`WriteFile` + `GetOverlappedResult` +
 * `CancelIoEx`). Exact behavior of `SerialPortImpl.cpp` (`FUN_1400ffae0..0x140100ef0`).
 * ============================================================================ */
class CWin32SerialChannel : public ISerialChannel {
public:
    CWin32SerialChannel();
    ~CWin32SerialChannel() override;

    CWin32SerialChannel(const CWin32SerialChannel &) = delete;
    CWin32SerialChannel &operator=(const CWin32SerialChannel &) = delete;

    bool open(const std::wstring &portName, const SSerialConfig &cfg) override;
    void close() override;
    bool isOpen() const noexcept override;

    bool applyConfig(const SSerialConfig &cfg) override;
    const SSerialConfig &config() const noexcept override { return m_cfg; }

    size_t read(void *dst, size_t maxBytes) override;
    size_t write(const void *src, size_t numBytes) override;
    void flushAndPurge() override;

    void *nativeHandle() const noexcept;

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
    SSerialConfig         m_cfg;
};

/* ============================================================================
 * CMemoryLoopbackSerialChannel — Deterministic in-memory serial channel for
 * unit testing Sahara, Firehose XML, Streaming DLOAD & HDLC state machines
 * without physical Qualcomm 9008 hardware.
 * ============================================================================ */
class CMemoryLoopbackSerialChannel : public ISerialChannel {
public:
    using TWriteResponder = std::function<void(const uint8_t *txData, size_t txLen,
                                               CMemoryLoopbackSerialChannel &channel)>;

    CMemoryLoopbackSerialChannel() = default;
    ~CMemoryLoopbackSerialChannel() override = default;

    bool open(const std::wstring &portName, const SSerialConfig &cfg) override;
    void close() override;
    bool isOpen() const noexcept override { return m_isOpen; }

    bool applyConfig(const SSerialConfig &cfg) override;
    const SSerialConfig &config() const noexcept override { return m_cfg; }

    size_t read(void *dst, size_t maxBytes) override;
    size_t write(const void *src, size_t numBytes) override;
    void flushAndPurge() override;

    /* Test harness helpers */
    void setOpenAllowed(bool allow) noexcept { m_allowOpen = allow; }
    void setWriteResponder(TWriteResponder responder);

    /* Enqueue a discrete device->host packet (or stream bytes if packetMode == false) */
    void enqueueRxPacket(const void *data, size_t len);
    void enqueueRxPacket(const std::vector<uint8_t> &packet);
    void enqueueRxString(const std::string &str);
    void setPacketFramingMode(bool packetFraming) noexcept { m_packetFraming = packetFraming; }

    std::vector<std::vector<uint8_t>> takeTxPackets();
    std::vector<uint8_t>              takeAllTxBytes();
    size_t                            pendingRxBytes() const;

private:
    mutable std::mutex                m_mtx;
    bool                              m_allowOpen     = true;
    bool                              m_isOpen        = false;
    bool                              m_packetFraming = true;
    std::wstring                      m_portName;
    SSerialConfig                     m_cfg;
    std::deque<std::vector<uint8_t>>  m_rxPackets;
    std::deque<uint8_t>               m_rxStream;
    std::vector<std::vector<uint8_t>> m_txPackets;
    TWriteResponder                   m_responder;
};

} // namespace edl

#endif /* MOBILEDIT_QUNLOCKING_RUNTIME_WIN32_SERIAL_TRANSPORT_H */
