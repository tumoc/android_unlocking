/*
 * kirin_source.h
 * Reconstructed C++17 declarations for CKirinXmodem and CKirinSource.
 *
 * Original units:
 *   qme\src\qunlocking\KirinXmodem.cpp (0x140407470..0x140408720, 0x14158b130..0x14158bc70)
 *   qme\src\qunlocking\KirinSource.cpp (0x1403b8ab0..0x1403bb3f0, 0x14157bff0..0x14157df00)
 */
#ifndef MOBILEDIT_QUNLOCKING_KIRIN_SOURCE_H
#define MOBILEDIT_QUNLOCKING_KIRIN_SOURCE_H

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/device_crypto_engine.h"
#include "qunlocking/kirin_hack.h"

namespace qunlocking {

/* Huawei HiSilicon USB VCOM 1.0 Download Mode USB Identifiers */
constexpr uint16_t KIRIN_USB_COM_VID = 0x12D1U;
constexpr uint16_t KIRIN_USB_COM_PID = 0x3609U;

/* ============================================================================
 * CKirinXmodem
 * Huawei USBSER ("HUAWEI USB COM" VID 0x12D1 PID 0x3609) XMODEM-variant
 * bootloader frame builder and serial uploader.
 *
 * Frame layout:
 *   [cmdByte] [seq] [~seq] [optional payload...] [crc16_hi] [crc16_lo]
 * Packet opcodes verified from KirinXmodem.cpp:
 *   - Probe / query packet : 0xCD (FUN_140407c60)
 *   - Head packet          : 0xFE [type=0x01] [size BE32] [addr BE32] (FUN_140407b90)
 *   - Data chunk packet    : 0xDA [up to 0x400 bytes] (FUN_1404079b0)
 *   - Tail / EOT packet    : 0xED (FUN_140408630)
 *   - Device responses     : ACK = 0xAA, NAK = 0x55
 * ============================================================================ */
class CKirinXmodem {
public:
    static constexpr uint8_t  kCmdProbe      = 0xCDU;
    static constexpr uint8_t  kCmdHead       = 0xFEU;
    static constexpr uint8_t  kCmdData       = 0xDAU;
    static constexpr uint8_t  kCmdTail       = 0xEDU;
    static constexpr uint8_t  kResponseAck   = 0xAAU;
    static constexpr uint8_t  kResponseNak   = 0x55U;
    static constexpr uint32_t kMaxChunkBytes = 0x400U; /* 1024 bytes per data frame */

    CKirinXmodem();
    explicit CKirinXmodem(std::shared_ptr<ISerialOrFastbootTransport> transport);
    ~CKirinXmodem();

    void setTransport(std::shared_ptr<ISerialOrFastbootTransport> transport) noexcept;
    std::shared_ptr<ISerialOrFastbootTransport> transport() const noexcept {
        return m_transport;
    }

    /* Opens Win32 "\\.\COM<portNumber>" at 115200 8N1 (or mock transport) and
     * sends an initial 0xCD probe packet (FUN_1404074c0 + FUN_140407c90). */
    bool connectToComPort(int comPortNumber);

    /* Closes active Win32 COM handles or mock transport (FUN_1403b8ff0 / FUN_140407a00). */
    void disconnect() noexcept;

    bool isConnected() const noexcept;

    /* Throws runtime_error("Xmodem communicator is not connected to a COM port")
     * if disconnected (FUN_140407470). */
    void ensureConnected() const;

    /* CRC-16-CCITT (poly 0x1021, init 0x0000, big-endian augmented, FUN_140407910) */
    static uint16_t computeCrc16Ccitt(const uint8_t *data, size_t size) noexcept;
    static uint16_t computeCrc16Ccitt(const QByteArray &data) noexcept;

    /* Packet builders (FUN_140407b10, FUN_140407a70, FUN_140407c60, FUN_140407b90,
     * FUN_1404079b0, FUN_140408630) */
    static QByteArray buildProbeFrame(uint8_t *inOutSeq);
    static QByteArray buildHeadFrame(uint8_t imageType, uint32_t totalBytes,
                                     uint32_t targetAddress, uint8_t *inOutSeq);
    static QByteArray buildDataFrame(const char *chunkData, int chunkSize,
                                     uint8_t *inOutSeq);
    static QByteArray buildTailFrame(uint8_t *inOutSeq);

    /* Sends frame and optionally verifies a 1-byte expected response (e.g. 0xAA ACK)
     * (FUN_1404081d0: checkResponse == true -> expects expectedResponse). */
    void sendFrame(const QByteArray &frame, bool verifyAck = true,
                   uint8_t expectedResponse = kResponseAck);

    /* Polls device via 0xCD probe frames until KirinListenerFn reports 0 remaining bytes
     * (FUN_1403b8ab0 + FUN_1403b9100). */
    void readFromDeviceLoop(const KirinListenerFn &listener,
                            const QString &listenerName,
                            std::function<void(int64_t, int64_t)> progressCb = nullptr);

    /* Uploads full image (Head 0xFE -> 1024B Data chunks 0xDA -> Tail 0xED)
     * expecting 0xAA ACK on each frame (FUN_1403ba310). */
    void uploadImage(uint32_t targetAddress, const QByteArray &payload,
                     uint8_t imageType = 0x01U,
                     std::function<void(int64_t, int64_t)> progressCb = nullptr);

    struct SWin32ComHandles;

private:
    std::shared_ptr<ISerialOrFastbootTransport> m_transport;
    std::unique_ptr<SWin32ComHandles>           m_win32Handles;
};

/* ============================================================================
 * CKirinSource
 * Device source representing a Huawei Kirin device in "COM 1.0 mode"
 * ("HUAWEI USB COM"). Orchestrates XMODEM upload/read/invoke steps to boot a
 * hooked Fastboot environment in RAM.
 *
 * Original unit: qme\src\qunlocking\KirinSource.cpp
 * ============================================================================ */
class CKirinSource {
public:
    /* [VA: 0x1403b8e50 | FUN_1403b8e50] */
    CKirinSource(const QString &portName = QString(),
                 const QString &deviceDescription = QString());

    /* [VA: 0x1403b9380 | FUN_1403b9380] */
    virtual ~CKirinSource();

    /* [VA: 0x1403b94f0 | FUN_1403b94f0] — factory helper returning shared_ptr */
    static std::shared_ptr<CKirinSource> create(const QString &portName = QString(),
                                                const QString &deviceDescription = QString());

    /* [VA: 0x1403ba740 | FUN_1403ba740] — thread-safe singleton instance */
    static std::shared_ptr<CKirinSource> instance();

    /* [VA: 0x1403ba710 | FUN_1403ba710] — returns "COM 1.0 mode" */
    static QString modeDisplayName();

    /* [VA: 0x1403babf0 | FUN_1403babf0] — case-insensitive prefix check for
     * "HUAWEI USB COM" (VID 0x12D1, PID 0x3609) */
    static bool isHuaweiUsbComPort(const QString &portDescription);
    static bool matchesUsbVidPid(uint16_t vid, uint16_t pid) noexcept {
        return vid == KIRIN_USB_COM_VID && pid == KIRIN_USB_COM_PID;
    }

    void setComPortNumber(int portNumber) noexcept { m_comPortNumber = portNumber; }
    int comPortNumber() const noexcept { return m_comPortNumber; }

    void setTransport(std::shared_ptr<ISerialOrFastbootTransport> transport);
    std::shared_ptr<ISerialOrFastbootTransport> transport() const noexcept {
        return m_transport;
    }

    CKirinXmodem &xmodem() noexcept { return *m_xmodem; }
    const CKirinXmodem &xmodem() const noexcept { return *m_xmodem; }

    /* [VA: 0x1403ba880 | FUN_1403ba880] — connects to m_comPortNumber; logs
     * qWarning() << "Cannot connect to port " << m_comPortNumber on failure. */
    bool connectPort();

    /* [VA: 0x1403b9560 | FUN_1403b9560] — disconnects XMODEM communicator */
    void disconnectPort() noexcept;

    /* [VA: 0x1403b9230, 0x1403ba070, 0x1403ba1f0, 0x1403ba310] — executes a single
     * SFlashableImage step (0 = Read, 1 = Write XMODEM, 2 = Invoke). */
    void executeStepAction(const CKirinFastbootHack::SFlashableImage &step,
                           SKirinWorkflowContext &workflowCtx,
                           std::function<void(int64_t, int64_t)> progressCb = nullptr);

    /* [VA: 0x1403b9590 & 0x1403baca0] — runs multi-step Kirin XMODEM -> Fastboot
     * RAM patching sequence (`xloader` / `uce` / `fastboot`). */
    bool switchToHookedFastboot(
        const std::vector<std::vector<CKirinFastbootHack::SFlashableImage>> &stepBatches,
        bool isNormalBootMode,
        const bool *cancelFlag = nullptr);

private:
    QString                                     m_portName;
    QString                                     m_deviceDescription;
    int                                         m_comPortNumber = -1; /* +0x5C */
    std::shared_ptr<ISerialOrFastbootTransport> m_transport;
    std::unique_ptr<CKirinXmodem>               m_xmodem;             /* +0xA0 */
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_KIRIN_SOURCE_H */
