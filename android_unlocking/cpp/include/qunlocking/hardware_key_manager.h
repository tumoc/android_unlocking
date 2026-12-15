/*
 * hardware_key_manager.h
 * Reconstructed C++17 declarations for CHardwareKeyManager and lightweight
 * MediaTek / Spreadtrum live device crypto engine adapters used during live
 * hardware key extraction.
 *
 * Original unit:
 *   qme\src\qunlocking\HardwareKeyManager.cpp (0x1403b7930..0x1403b8a90)
 *
 * Evidence: android_unlocking_structs.h §1A, §6B, §7
 *   (HardwareKeyManager_extractDeviceKeys = FUN_1403b7930,
 *    HardwareKeyManager_saveKeysJson      = FUN_1403b86d0).
 */
#ifndef MOBILEDIT_QUNLOCKING_HARDWARE_KEY_MANAGER_H
#define MOBILEDIT_QUNLOCKING_HARDWARE_KEY_MANAGER_H

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/device_crypto_engine.h"

namespace qunlocking {

/* ============================================================================
 * IDeviceExtractionSource
 * Clean polymorphic device-source descriptor replacing raw MSVC RTTI casts
 * (__RTDynamicCast against CMtkSource / CSpreadtrumSource / CDeviceSource)
 * in FUN_1403b7930 while remaining 100% compatible with unit tests & real sources.
 * ============================================================================ */
enum class EDeviceSourceKind {
    Unsupported       = 0,
    KirinFastboot     = 1, /* qsources::CDeviceSource -> CKirinLiveCryptoEngine */
    MediaTekBrom      = 2, /* qunlocking::CMtkSource  -> CMtkDeviceCryptoEngine */
    UnisocSpreadtrum  = 3  /* qunlocking::CSpreadtrumSource -> CSpreadtrumDeviceCryptoEngine */
};

class IDeviceExtractionSource {
public:
    virtual ~IDeviceExtractionSource() = default;
    virtual EDeviceSourceKind sourceKind() const noexcept = 0;

    /* For Kirin Fastboot hook transport */
    virtual std::shared_ptr<ISerialOrFastbootTransport> fastbootTransport() const {
        return nullptr;
    }

    /* For MediaTek BROM/DA plugin: read raw RPMB image & derive hardware key */
    virtual QByteArray mtkReadRpmb() { return QByteArray(); }
    virtual QByteArray mtkDeriveKey(uint32_t algoId,
                                    const QList<QByteArray> &params) {
        (void)algoId;
        (void)params;
        return QByteArray();
    }

    /* For Unisoc / Spreadtrum bootloader plugin (vft[+0x38] keyType 6) */
    virtual QByteArray spreadtrumDeriveKey(uint32_t algoId,
                                           const QList<QByteArray> &params) {
        (void)algoId;
        (void)params;
        return QByteArray();
    }
};

/* ============================================================================
 * CMtkLiveCryptoEngine & CSpreadtrumLiveCryptoEngine
 * Clean device-engine adapters invoked by CHardwareKeyManager::extractDeviceKeys
 * when dispatching MediaTek (FUN_1403b8190: TEE probe order {6, 2, 3, 4, 5, 7, 9})
 * and Unisoc/Spreadtrum (FUN_1403b7ea0: algoId == 6) sources.
 * ============================================================================ */
class CMtkLiveCryptoEngine : public CDeviceCryptoEngine {
public:
    explicit CMtkLiveCryptoEngine(std::shared_ptr<IDeviceExtractionSource> source);
    ~CMtkLiveCryptoEngine() override = default;

    int getDefaultTeeType() const override { return m_currentTeeType; }
    void setCurrentTeeType(int teeType);
    void extractRpmb();

    QByteArray *deriveFromDevice(QByteArray *out, uint32_t algoId,
                                 const void *paramsQList) override;

private:
    std::shared_ptr<IDeviceExtractionSource> m_source;
    int                                      m_currentTeeType = ANDROID_TEE_TRUSTEDCORE_2;
};

class CSpreadtrumLiveCryptoEngine : public CDeviceCryptoEngine {
public:
    explicit CSpreadtrumLiveCryptoEngine(std::shared_ptr<IDeviceExtractionSource> source);
    ~CSpreadtrumLiveCryptoEngine() override = default;

    int getDefaultTeeType() const override { return ANDROID_TEE_UNISOC_TRUSTOS; }

    QByteArray *deriveFromDevice(QByteArray *out, uint32_t algoId,
                                 const void *paramsQList) override;

private:
    std::shared_ptr<IDeviceExtractionSource> m_source;
};

/* ============================================================================
 * CHardwareKeyManager
 * Orchestrates live SoC hardware key extraction across Kirin, MediaTek, and
 * Spreadtrum devices, probes decryption compatibility against the target image,
 * persists extracted oracle JSON to `keys.json`, and reloads offline
 * `CPhysicalCryptoEngine` instances from `keys.json`.
 *
 * Original unit: qme\src\qunlocking\HardwareKeyManager.cpp
 * ============================================================================ */
class CHardwareKeyManager {
public:
    using DecryptProbeCallback =
        std::function<bool(const std::shared_ptr<CPhysicalCryptoEngine> &engine)>;

    CHardwareKeyManager() = default;
    explicit CHardwareKeyManager(const std::vector<QString> &imageFilePaths,
                                 DecryptProbeCallback probeCallback = nullptr);

    void setImageFilePaths(const std::vector<QString> &paths);
    const std::vector<QString> &imageFilePaths() const noexcept {
        return m_imageFilePaths;
    }

    void setEncryptionState(int state) noexcept { m_encryptionState = state; }
    int encryptionState() const noexcept { return m_encryptionState; }

    void setDecryptProbeCallback(DecryptProbeCallback cb) {
        m_probeCallback = std::move(cb);
    }

    void setCryptoEngine(std::shared_ptr<CPhysicalCryptoEngine> engine) noexcept {
        m_cryptoEngine = std::move(engine);
    }
    std::shared_ptr<CPhysicalCryptoEngine> cryptoEngine() const noexcept {
        return m_cryptoEngine;
    }

    /* [VA: 0x1403b7930 | FUN_1403b7930] — dispatches live extraction by source type
     * (MediaTek -> probeMtkKeys, Spreadtrum -> probeSpreadtrumKeys,
     *  Kirin/DeviceSource -> probeKirinKeys; otherwise logs
     *  qWarning() << "Keys extraction is not supported"). */
    bool extractDeviceKeys(const std::shared_ptr<IDeviceExtractionSource> &source);

    /* [VA: 0x1403b7ea0 | FUN_1403b7ea0] — installs Spreadtrum engine & runs probe */
    bool probeSpreadtrumKeys(const std::shared_ptr<CSpreadtrumLiveCryptoEngine> &engine);

    /* [VA: 0x1403b7f80 | FUN_1403b7f80] — 6-iteration Kirin FBE2 / UFS unwrap state
     * machine probing combinations of fbe2_ca_mk, ufs_keys_algorithm {0, 1},
     * and UFS key slot tables {0, 1}. */
    bool probeKirinKeys(const std::shared_ptr<CKirinLiveCryptoEngine> &engine);

    /* [VA: 0x1403b8190 | FUN_1403b8190] — extracts MediaTek RPMB and probes TEE
     * types in exact firmware priority order: {6, 2, 3, 4, 5, 7, 9}. */
    bool probeMtkKeys(const std::shared_ptr<CMtkLiveCryptoEngine> &engine);

    /* [VA: 0x1403b8360 | FUN_1403b8360] — resolves `<dir_of_first_image>/keys.json`;
     * throws std::runtime_error("Cannot get path to keys.json") if image list empty. */
    QString resolveKeysJsonPath() const;

    /* [VA: 0x1403b8590 | FUN_1403b8590] — returns true if unencrypted (state == 1)
     * or if m_cryptoEngine->hasEngineData() is true. */
    bool hasRequiredCryptoKeys() const;

    /* [VA: 0x1403b8640 | FUN_1403b8640] — returns m_cryptoEngine->isInitialized() */
    bool isCryptoEngineInitialized() const;

    /* [VA: 0x1403b86c0 & 0x1403b86d0 | FUN_1403b86c0 / FUN_1403b86d0] — validates
     * engine compatibility (logs "Incompatible crypto engine" if offline engine)
     * and writes m_cryptoEngine->toJson() to resolveKeysJsonPath()
     * (logs "Cannot save crypto engine keys" on I/O failure). */
    bool saveKeysJson() const;

    /* [VA: 0x1403b8900 | FUN_1403b8900] — reads `keys.json` from resolveKeysJsonPath()
     * and constructs/installs an offline CPhysicalCryptoEngine (FUN_1403e7ad0). */
    bool loadKeysJson();

private:
    bool invokeDecryptProbe(const std::shared_ptr<CPhysicalCryptoEngine> &engine);

    std::vector<QString>                   m_imageFilePaths;
    int                                    m_encryptionState = 0;
    std::shared_ptr<CPhysicalCryptoEngine> m_cryptoEngine;
    DecryptProbeCallback                   m_probeCallback;
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_HARDWARE_KEY_MANAGER_H */
