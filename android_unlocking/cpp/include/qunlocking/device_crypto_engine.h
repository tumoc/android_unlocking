/*
 * device_crypto_engine.h
 * Reconstructed C++17 class declarations for CDeviceCryptoEngine,
 * ISerialOrFastbootTransport, and CKirinLiveCryptoEngine.
 *
 * Original units:
 *   qme\src\qunlocking\CryptoEngine.cpp (CDeviceCryptoEngine: 0x1403e7a30, 0x1403e7b80)
 *   qme\src\qunlocking\KirinCryptoEngine.cpp (0x1403de380..0x1403decd0)
 *
 * Evidence: android_unlocking_structs.h §1A, §6B, §7 (CDeviceCryptoEngineLayout,
 *   KIRIN_FASTBOOT_CMD_*, CKirinCryptoEngine_execFastbootHook, etc.).
 */
#ifndef MOBILEDIT_QUNLOCKING_DEVICE_CRYPTO_ENGINE_H
#define MOBILEDIT_QUNLOCKING_DEVICE_CRYPTO_ENGINE_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/crypto_engine.h"

namespace qunlocking {

/* ============================================================================
 * ISerialOrFastbootTransport
 * Clean abstract transport interface for sending Fastboot commands, staging
 * download buffers, and exchanging raw serial frames so both real Win32
 * COM/USB devices and unit-test loopback mocks operate seamlessly.
 * ============================================================================ */
class ISerialOrFastbootTransport {
public:
    virtual ~ISerialOrFastbootTransport() = default;

    /* Fastboot data stage (Ghidra: FUN_140bd8610 — stage download buffer for
     * optional partitionName; empty partitionName = raw download stage). */
    virtual bool fastbootStageDownload(const QString &partitionName,
                                       const QByteArray &payload) = 0;

    /* Fastboot command execution (Ghidra: FUN_140bba5a0 + task->run vft[+0xa8],
     * writing device response bytes into responseOut). */
    virtual bool fastbootExecuteCommand(const QString &command,
                                        QByteArray *responseOut) = 0;

    /* Raw serial port connection & I/O for XMODEM / USBSER bootloader protocol */
    virtual bool serialOpen(int comPortNumber, uint32_t baudRate = 115200) {
        (void)comPortNumber;
        (void)baudRate;
        return false;
    }

    virtual void serialClose() {}

    virtual bool serialIsOpen() const { return false; }

    virtual bool serialWrite(const void *data, uint32_t size,
                             uint32_t timeoutMs = 0xFFFFFFFFU) {
        (void)data;
        (void)size;
        (void)timeoutMs;
        return false;
    }

    virtual uint32_t serialWaitAndRead(void *buffer, uint32_t maxBytes,
                                       uint32_t timeoutMs = 20U) {
        (void)buffer;
        (void)maxBytes;
        (void)timeoutMs;
        return 0;
    }
};

/* ============================================================================
 * CDeviceCryptoEngine
 * Live-device hardware oracle subclass of CPhysicalCryptoEngine.
 * Initializes m_json["version"] = 1 (FUN_1403e7a30), delegates live hardware
 * derivation to virtual deriveFromDevice(...) (vft slot [3] +0x18), and caches
 * non-empty results as hex under m_json["crypto_engine"][cacheKey] (FUN_1403e7b80).
 *
 * Vftable layout (extends CPhysicalCryptoEngineVtbl):
 *   [0] +0x00  deriveHardwareKey(out, algoId, paramsQList) -> FUN_1403e7b80
 *   [1] +0x08  ~CDeviceCryptoEngine() / isCompatible()     -> FUN_1403decd0
 *   [2] +0x10  getDefaultTeeType()
 *   [3] +0x18  deriveFromDevice(out, algoId, paramsQList)  -> pure virtual
 * ============================================================================ */
class CDeviceCryptoEngine : public CPhysicalCryptoEngine {
public:
    /* [VA: 0x1403e7a30 | FUN_1403e7a30] — sets m_isInitialized = 0, inserts "version": 1 */
    CDeviceCryptoEngine();
    ~CDeviceCryptoEngine() override = default;

    /* [VA: 0x1403e7b80 | FUN_1403e7b80] — vft [0] +0x00: calls deriveFromDevice,
     * caches hex output in m_json["crypto_engine"] keyed by buildAlgoCacheKey(). */
    QByteArray *deriveHardwareKey(QByteArray *out, uint32_t algoId,
                                  const void *paramsQList) override;

    /* Alias matching Ghidra semantics for FUN_1403e7b80 */
    QByteArray *deriveAndCache(QByteArray *out, uint32_t algoId,
                               const void *paramsQList);

    /* [VA: 0x1403decd0 | FUN_1403decd0] — live device engines are save-compatible */
    virtual bool isCompatibleEngine() const { return true; }

    /* vft [3] +0x18 — device-specific hardware KDF oracle */
    virtual QByteArray *deriveFromDevice(QByteArray *out, uint32_t algoId,
                                         const void *paramsQList) = 0;

    /* Helper for construct-from-JSON reload (FUN_1403e7ad0) */
    static std::shared_ptr<CPhysicalCryptoEngine> createPhysicalFromJsonBytes(
        const QByteArray &jsonBytes);

    /* Direct read/write access to underlying QJsonObject for unit tests & managers */
    const QJsonObject &jsonObject() const noexcept { return m_json; }
    QJsonObject &jsonObject() noexcept { return m_json; }
};

/* ============================================================================
 * SKirinFastbootHookHeader (0x28 = 40 bytes, little-endian)
 * Request frame staged into Fastboot download buffer before invoking
 * "getvar:rescue_version%1%2" (FUN_1403de380 / FUN_1403de600 / FUN_1403de820).
 * ============================================================================ */
#pragma pack(push, 1)
struct SKirinFastbootHookHeader {
    uint64_t commandId;     /* +0x00: 0x1000 / 0x1001 / 0x1002 / 0x1003 */
    uint64_t responseSize;  /* +0x08: expected payload size (e.g. 0x10, 0x20, 0x30, 0x780) */
    uint64_t param0;        /* +0x10: mode / slot algorithm / key selector */
    uint64_t param1;        /* +0x18: secondary length or offset */
    uint64_t payloadLength; /* +0x20: trailing seed/data length appended after +0x28 */
};
#pragma pack(pop)
static_assert(sizeof(SKirinFastbootHookHeader) == 0x28,
              "SKirinFastbootHookHeader must be 0x28 bytes");

/* ============================================================================
 * CKirinLiveCryptoEngine
 * Full live implementation of KirinCryptoEngine.cpp (0x1403de380..0x1403decd0).
 * Note: CKirinCryptoEngine (ctor FUN_1403de2d0 & kirinScratchBuffer) is already
 * declared in crypto_engine.h and defined in CryptoEngine.cpp; this class
 * implements the live CDeviceCryptoEngine vtable & Fastboot hook protocol.
 *
 * Memory layout (matches CDeviceCryptoEngineLayout + 0x30 scratch buffer):
 *   +0x00  vftable
 *   +0x08  QJsonObject m_json ("version": 1, "crypto_engine", "ufs_master_key", ...)
 *   +0x18  uint8_t     m_isInitialized
 *   +0x20  std::shared_ptr<ISerialOrFastbootTransport> m_transport
 *   +0x30  QByteArray  m_requestBuffer (0x28-byte header + trailing seed)
 * ============================================================================ */
class CKirinLiveCryptoEngine : public CDeviceCryptoEngine {
public:
    explicit CKirinLiveCryptoEngine(
        std::shared_ptr<ISerialOrFastbootTransport> transport);
    ~CKirinLiveCryptoEngine() override = default;

    /* [VA: 0x1403dea40 | FUN_1403dea40] — returns ANDROID_TEE_TRUSTEDCORE_1 (1) */
    int getDefaultTeeType() const override;

    /* [VA: 0x1403decd0 | FUN_1403decd0] — returns true (1) */
    bool isCompatibleEngine() const override;

    /* [VA: 0x1403de380 | FUN_1403de380] — stages m_requestBuffer and sends
     * "getvar:rescue_version%1%2" (arg1=0, arg2=header.responseSize).
     * Strips 16-byte status header {int64 status, int64 len} on success. */
    QByteArray *execFastbootHook(QByteArray *out);

    /* [VA: 0x1403de600 | FUN_1403de600] — vft [3] +0x18: builds 0x28-byte header
     * (cmd 0x1003 / 0x1000 family, outLen 0x20) + 1 or 2 seed QByteArrays from
     * paramsQList (QList<QByteArray> or QListData*), then calls execFastbootHook. */
    QByteArray *deriveFromDevice(QByteArray *out, uint32_t algoId,
                                 const void *paramsQList) override;

    /* Convenience overload accepting typed QList<QByteArray> directly */
    QByteArray deriveHardwareKeyTyped(uint32_t algoId,
                                      const QList<QByteArray> &seedParams);

    /* [VA: 0x1403de820 | FUN_1403de820] — sends KIRIN_FASTBOOT_CMD_UFS_MASTER
     * (0x1001, len 0x30) -> m_json["ufs_master_key"] and KIRIN_FASTBOOT_CMD_UFS_SLOTS
     * (0x1002, len 0x780, param0 = slotType) -> m_json["ufs_keys"]. */
    void extractUfsMasterAndSlotKeys(uint64_t slotType);

    /* [VA: 0x1403dea50 | FUN_1403dea50] — prepares command 0x1000 (KIRIN_FASTBOOT_CMD_DERIVE_KEY)
     * with UTF-8 null-terminated partition/key name in m_requestBuffer. */
    void preparePartitionReadOrSeedCommand(const QString &name);

    /* [VA: 0x1403deb90 | FUN_1403deb90] — patches offset (+0x10) and length (+0x08, +0x18)
     * in m_requestBuffer and executes execFastbootHook (partition chunk reader). */
    QByteArray *readPartitionChunk(QByteArray *out, uint64_t byteOffset,
                                   int64_t byteCount);

    /* [VA: 0x1403debf0 | FUN_1403debf0] — sets m_json["fbe2_ca_mk"] = enabled */
    void setFbe2Flag(bool enabled);

    /* [VA: 0x1403dec60 | FUN_1403dec60] — sets m_json["ufs_keys_algorithm"] = algorithm */
    void setUfsKeysAlgorithm(int algorithm);

    /* [VA: 0x1403e7960 | FUN_1403e7960] — AES-ECB (mode 0) or AES-CBC (mode 1)
     * unwrap of 0x780-byte Kirin UFS inline crypto key table. */
    static QByteArray *unwrapUfsKeys(QByteArray *out, int mode,
                                     const MsvcStdString *ufsKeys,
                                     const MsvcStdString *ufsMasterKey,
                                     const uint8_t iv[16], uint8_t paddingFlag);

    QByteArray &requestBuffer() noexcept { return m_requestBuffer; }
    const QByteArray &requestBuffer() const noexcept { return m_requestBuffer; }

    std::shared_ptr<ISerialOrFastbootTransport> transport() const noexcept {
        return m_transport;
    }

private:
    std::shared_ptr<ISerialOrFastbootTransport> m_transport;     /* +0x20 */
    QByteArray                                  m_requestBuffer; /* +0x30 */
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_DEVICE_CRYPTO_ENGINE_H */
