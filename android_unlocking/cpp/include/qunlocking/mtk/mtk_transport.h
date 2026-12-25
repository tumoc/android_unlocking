/*
 * include/qunlocking/mtk/mtk_transport.h
 * Native Windows WinUSB + CDC-ACM Serial transport abstraction for MediaTek
 * read-only acquisition, plus an in-memory loopback transport interface for
 * deterministic CTest verification.
 *
 * Incorporates Windows USB stability fixes:
 *   - Explicit per-pipe timeouts (2000 ms) so bulk reads never block forever.
 *   - Automatic endpoint STALL recovery (`WinUsb_ResetPipe` + `WinUsb_AbortPipe`)
 *     on timeout or transient I/O errors with short backoff.
 *   - 8 KB (`0x2000`) maximum single bulk-IN URB cap on Windows.
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_TRANSPORT_H
#define MOBILEDIT_QUNLOCKING_MTK_TRANSPORT_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

/* Default MediaTek USB identifiers */
static constexpr uint16_t kMtkUsbVid          = 0x0E8DU;
static constexpr uint16_t kMtkPidBrom         = 0x0003U;
static constexpr uint16_t kMtkPidPreloader    = 0x2000U;
static constexpr uint16_t kMtkPidDaHighSpeed  = 0x2001U;

/* Windows safe bulk-IN URB size to prevent mid-packet USB drops */
static constexpr size_t   kWinSafeBulkUrbSize = 0x2000U;

struct SMtkUsbDeviceInfo {
    uint16_t    vid = 0;
    uint16_t    pid = 0;
    std::string devicePath;
    std::string friendlyName;
};

class IMtkUsbTransport {
public:
    virtual ~IMtkUsbTransport() = default;

    virtual bool open(const std::string &target = "") = 0;
    virtual void close() = 0;
    virtual bool isConnected() const = 0;

    virtual bool write(const uint8_t *data, size_t length) = 0;
    virtual size_t read(uint8_t *outBuf, size_t length, uint32_t timeoutMs = 2000) = 0;

    virtual void clearInHalt() = 0;
    virtual uint32_t maxReadPacketSize() const = 0;
    virtual uint32_t maxWritePacketSize() const = 0;

    /* Convenience helpers */
    bool writeBytes(const std::vector<uint8_t> &buf) {
        return write(buf.data(), buf.size());
    }
    bool readExact(uint8_t *outBuf, size_t length, uint32_t timeoutMs = 2000);
    std::vector<uint8_t> readBytes(size_t length, uint32_t timeoutMs = 2000);
};

/*
 * Enumerate currently attached MediaTek WinUSB devices (VID 0x0E8D) via SetupAPI.
 */
std::vector<SMtkUsbDeviceInfo> enumerateMtkWinUsbDevices();

/*
 * Native Windows WinUSB bulk transport (dynamically loads `winusb.dll`).
 * Targets VID 0x0E8D (BROM 0x0003 / Preloader 0x2000 / DA 0x2001) or an explicit
 * device interface path.
 */
class CMtkWinUsbTransport final : public IMtkUsbTransport {
public:
    CMtkWinUsbTransport();
    ~CMtkWinUsbTransport() override;

    CMtkWinUsbTransport(const CMtkWinUsbTransport &) = delete;
    CMtkWinUsbTransport &operator=(const CMtkWinUsbTransport &) = delete;

    bool open(const std::string &target = "") override;
    void close() override;
    bool isConnected() const override;

    bool write(const uint8_t *data, size_t length) override;
    size_t read(uint8_t *outBuf, size_t length, uint32_t timeoutMs = 2000) override;

    void clearInHalt() override;
    uint32_t maxReadPacketSize() const override { return m_maxInPacket; }
    uint32_t maxWritePacketSize() const override { return m_maxOutPacket; }

    std::string lastError() const { return m_lastError; }

private:
    struct Impl;
    Impl    *m_impl = nullptr;
    uint32_t m_maxInPacket = 512;
    uint32_t m_maxOutPacket = 512;
    std::string m_lastError;
};

/*
 * Win32 CDC-ACM Serial Port (`\\\\.\\COMx`) transport fallback for MediaTek VCOM.
 */
class CMtkSerialTransport final : public IMtkUsbTransport {
public:
    CMtkSerialTransport();
    ~CMtkSerialTransport() override;

    CMtkSerialTransport(const CMtkSerialTransport &) = delete;
    CMtkSerialTransport &operator=(const CMtkSerialTransport &) = delete;

    bool open(const std::string &comPort) override;
    void close() override;
    bool isConnected() const override;

    bool write(const uint8_t *data, size_t length) override;
    size_t read(uint8_t *outBuf, size_t length, uint32_t timeoutMs = 2000) override;

    void clearInHalt() override;
    uint32_t maxReadPacketSize() const override { return 512; }
    uint32_t maxWritePacketSize() const override { return 512; }

    std::string lastError() const { return m_lastError; }

private:
    void       *m_handle = nullptr; /* HANDLE */
    std::string m_portName;
    std::string m_lastError;
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_TRANSPORT_H */
