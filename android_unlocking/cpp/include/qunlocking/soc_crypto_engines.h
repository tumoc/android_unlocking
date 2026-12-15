/*
 * soc_crypto_engines.h
 * Reconstructed C++17 declarations for MediaTek, Unisoc/Spreadtrum, and Exynos
 * SoC plugin interfaces and hardware-key derivation crypto engines:
 *   - `qunlocking::IMtkDevicePlugin`        (`"cz.compelson.mtkBromExploitInterface/1.0"`)
 *   - `qunlocking::ISpreadtrumDevicePlugin` (`"cz.compelson.spreadtrumInterface/1.0"`)
 *   - `qunlocking::IExynosDevicePlugin`     (`"cz.compelson.exynosInterface/1.0"`)
 *   - `qunlocking::CMtkCryptoEngine : public CPhysicalCryptoEngine`
 *   - `qunlocking::CSpreadtrumCryptoEngine : public CPhysicalCryptoEngine`
 *
 * Original units:
 *   - `qme\src\qunlocking\MTKSource.cpp` / `MtkCryptoEngine.cpp` (`0x140406e40..0x1404070f0`)
 *   - `qme\src\qunlocking\SpreadtrumSource.cpp` / `SpreadtrumCryptoEngine.cpp` (`0x140407100..0x1404072c0`)
 *   - `qme\src\qunlocking\ExynosSource.cpp` (`0x140395890..0x140397b80`)
 */
#ifndef MOBILEDIT_QUNLOCKING_SOC_CRYPTO_ENGINES_H
#define MOBILEDIT_QUNLOCKING_SOC_CRYPTO_ENGINES_H

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/crypto_engine.h"

namespace qunlocking {

/* ============================================================================
 * IMtkDataProvider & IMtkReadCallback
 * Callback interfaces passed by `CMtkSource` into `IMtkDevicePlugin`
 * (`mtk::CMtkDataProvider` at `0x1403b6630`, `mtk::CReadCallback` at `0x1403b6e20`).
 * ============================================================================ */
class IMtkDataProvider {
public:
    virtual ~IMtkDataProvider() = default;

    /* vft+0x08: query chip config XML/blob for `hwCode` (`SELECT data FROM mtkChipConfig WHERE hwCode=%1`) */
    virtual QByteArray getChipConfig(uint16_t hwCode) = 0;

    /* vft+0x10: query Download Agent binary for `(daCode, hwSubCode, hwVer, swVer)` */
    virtual QByteArray getDownloadAgent(uint16_t daCode,
                                        uint16_t hwSubCode,
                                        uint16_t hwVer,
                                        uint16_t swVer) = 0;

    /* vft+0x18: load named payload file from `"MTK"` package */
    virtual QByteArray getPackagePayload(const QString &relativePath) = 0;
};

class IMtkReadCallback {
public:
    virtual ~IMtkReadCallback() = default;

    /* vft+0x08 (`FUN_1403b6e20`): receive chunk of raw partition/physical dump
     * and report progress/cancel status (returns false to abort). */
    virtual bool onDataChunk(const uint8_t *data, size_t size) = 0;
};

/* ============================================================================
 * IMtkDevicePlugin
 * Stand-in interface for Qt plugin `"cz.compelson.mtkBromExploitInterface/1.0"`.
 * Mirrors the vtable slots invoked by `CMtkSource` (`0x1403b3b90..0x1403b6630`)
 * and `CMtkCryptoEngine` (`0x140406ee0..0x140406f80`).
 * ============================================================================ */
struct SMtkPartitionInfo {
    std::string name;
    uint64_t    offset = 0;
    uint64_t    size   = 0;
    uint32_t    region = 0;
};

class IMtkDevicePlugin {
public:
    static constexpr const char *kInterfaceIid =
        "cz.compelson.mtkBromExploitInterface/1.0";

    virtual ~IMtkDevicePlugin() = default;

    /* Connect BROM / Preloader device using data provider (`vft+0x08`) */
    virtual bool connectDevice(const QString &portName,
                               IMtkDataProvider *dataProvider) = 0;

    /* Disconnect / reset session (`vft+0x10`) */
    virtual void disconnectDevice() = 0;

    /* Read partition table (`vft+0x18`) */
    virtual bool readPartitions(std::vector<SMtkPartitionInfo> *outPartitions) = 0;

    /* Hardware SEJ / DXCC / HACC key derivation (`vft+0x20`, called by `FUN_140406ee0`):
     *   mappedType: 1 (algo 2), 2 (algo 0), 3 (algo 3), 4 (algo 4), 5 (algo 5) */
    virtual QByteArray deriveKey(uint32_t mappedKeyType,
                                 const std::vector<QByteArray> &params) = 0;

    /* Read special region / partition (`vft+0x28`, called by `FUN_140406f80` with
     * `partitionType = 1` for RPMB, or `0` for full user eMMC/UFS dump). */
    virtual bool readRegion(uint32_t regionType,
                            IMtkReadCallback *callback) = 0;

    /* Read named GPT partition via streaming callback (`vft+0x30`) */
    virtual bool readPartitionByName(const std::string &partitionName,
                                     IMtkReadCallback *callback) = 0;

    /* Query detected TEE type on connected MTK device (default = 2 per FUN_140406e40) */
    virtual int32_t detectedTeeType() const { return ANDROID_TEE_TRUSTEDCORE_2; }
};

/* ============================================================================
 * ISpreadtrumDevicePlugin
 * Stand-in interface for Qt plugin `"cz.compelson.spreadtrumInterface/1.0"`.
 * Mirrors the vtable slots invoked by `CSpreadtrumSource` (`0x1403c33b0..0x1403c6a60`)
 * and `CSpreadtrumCryptoEngine` (`0x1404071a0`).
 * ============================================================================ */
struct SSpreadtrumPartitionInfo {
    std::string name;
    uint64_t    size = 0;
};

class ISpreadtrumDevicePlugin {
public:
    static constexpr const char *kInterfaceIid =
        "cz.compelson.spreadtrumInterface/1.0";

    virtual ~ISpreadtrumDevicePlugin() = default;

    /* Initialize FDL1/FDL2 session on `COM%1` (`vft+0x08..0x18`) */
    virtual bool connectBootloader(int comPortNumber,
                                   const QByteArray &fdl1Payload,
                                   uint32_t fdl1Address,
                                   const QByteArray &fdl2Payload,
                                   uint32_t fdl2Address) = 0;

    virtual void disconnectBootloader() = 0;

    /* Enumerate partitions (`vft+0x20`) */
    virtual std::vector<SSpreadtrumPartitionInfo> listPartitions() = 0;

    /* Read partition to buffer or callback (`vft+0x28`) */
    virtual bool readPartition(
        const std::string &partitionName,
        uint64_t maxBytes,
        const std::function<bool(const uint8_t *chunk, size_t len)> &onChunk) = 0;

    /* Hardware TrustOS CE / KDF key derivation (`vft+0x38`, called by `FUN_1404071a0`
     * when `algoId == 6` (`UNISOC_CRYPTO_ENGINE_KEY_TYPE`)) */
    virtual QByteArray deriveTrustOsKey(const std::vector<QByteArray> &params) = 0;
};

/* ============================================================================
 * IExynosDevicePlugin
 * Stand-in interface for Qt plugin `"cz.compelson.exynosInterface/1.0"`.
 * Mirrors Odin / EUB / custom recovery upload in `ExynosSource.cpp` (`0x140395890..0x140397b80`).
 * ============================================================================ */
class IExynosDevicePlugin {
public:
    static constexpr const char *kInterfaceIid =
        "cz.compelson.exynosInterface/1.0";

    virtual ~IExynosDevicePlugin() = default;

    virtual bool connectOdin(const QString &comPortName) = 0;
    virtual void disconnectOdin() = 0;
    virtual bool uploadRecoveryAndRamdisk(
        const QByteArray &payload,
        const std::map<std::string, QByteArray> &ramdiskAndObexFiles) = 0;
};

/* ============================================================================
 * CMtkCryptoEngine : public CPhysicalCryptoEngine
 * Reconstructed MediaTek live BROM/DA hardware key-derivation & RPMB engine.
 *
 * Original VAs (`MTKSource.cpp` / `MtkCryptoEngine.cpp`, `0x140406e40..0x1404070f0`):
 *   - `FUN_140406e40`: ctor — initializes base `CPhysicalCryptoEngine`, stores
 *                      `std::shared_ptr<IMtkDevicePlugin>` at `+0x20`, sets
 *                      `m_defaultTeeType = 2` (`ANDROID_TEE_KINIBI`) at `+0x30`.
 *   - `FUN_140406ea0`: scalar deleting destructor
 *   - `FUN_140406ee0`: `deriveHardwareKey` — maps `algoId` `{0->2, 2->1, 3->3, 4->4, 5->5, else 0}`,
 *                      invokes `m_device->deriveKey(...)`, caches hex in `m_json["crypto_engine"]`.
 *   - `FUN_140406f80`: `extractRpmb` — reads region `1` (RPMB) via streaming callback,
 *                      hex-encodes bytes and stores under `m_json["rpmb"]`.
 *   - `FUN_1404070a0`: `setDefaultTeeType` — updates `m_defaultTeeType` (`+0x30`) and refreshes `"type"`.
 *   - `FUN_1404070f0`: `getDefaultTeeType` — returns `m_defaultTeeType` (`+0x30`).
 * ============================================================================ */
class CMtkCryptoEngine : public CPhysicalCryptoEngine {
public:
    /* [VA: 0x140406e40 | MOBILeditForensic.exe.c:660069 | FUN_140406e40] */
    explicit CMtkCryptoEngine(std::shared_ptr<IMtkDevicePlugin> device);

    /* [VA: 0x140406ea0 | MOBILeditForensic.exe.c:660092 | FUN_140406ea0] */
    ~CMtkCryptoEngine() override;

    /* [VA: 0x140406ee0 | MOBILeditForensic.exe.c:660110 | FUN_140406ee0] */
    QByteArray *deriveHardwareKey(QByteArray *out, uint32_t algoId,
                                  const void *paramsQList) override;

    /* Convenience vector overload for direct C++17 callers */
    QByteArray deriveHardwareKeyVec(uint32_t algoId,
                                    const std::vector<QByteArray> &params);

    /* [VA: 0x140406f80 | MOBILeditForensic.exe.c:660149 | FUN_140406f80] */
    bool extractRpmb();

    /* [VA: 0x1404070a0 | MOBILeditForensic.exe.c:660208 | FUN_1404070a0] */
    void setDefaultTeeType(int teeType);

    /* [VA: 0x1404070f0 | MOBILeditForensic.exe.c:660224 | FUN_1404070f0] */
    int getDefaultTeeType() const override;

    static uint32_t mapMtkKeyAlgo(uint32_t algoId) noexcept;

    std::shared_ptr<IMtkDevicePlugin> device() const noexcept { return m_device; }
    const QJsonObject &jsonObject() const noexcept { return m_json; }
    QJsonObject &jsonObject() noexcept { return m_json; }

private:
    std::shared_ptr<IMtkDevicePlugin> m_device;         /* +0x20..+0x2F */
    int32_t                           m_defaultTeeType; /* +0x30 (default = 2: Kinibi) */
};

/* ============================================================================
 * CSpreadtrumCryptoEngine : public CPhysicalCryptoEngine
 * Reconstructed Unisoc / Spreadtrum FDL2 TrustOS hardware key-derivation engine.
 *
 * Original VAs (`SpreadtrumCryptoEngine.cpp`, `0x140407100..0x1404072c0`):
 *   - `FUN_140407100`: ctor — initializes base `CPhysicalCryptoEngine` + `m_device` at `+0x20`
 *   - `FUN_140407160`: scalar deleting destructor
 *   - `FUN_1404071a0`: `deriveHardwareKey` — requires `algoId == 6` (`UNISOC_CRYPTO_ENGINE_KEY_TYPE`);
 *                      logs `"Unsupported key type: "` if `algoId != 6`, or
 *                      `"No device for key derivation"` if `!m_device`.
 *   - `FUN_1404072c0`: `getDefaultTeeType` — returns `8` (`ANDROID_TEE_UNISOC_TRUSTOS`).
 * ============================================================================ */
class CSpreadtrumCryptoEngine : public CPhysicalCryptoEngine {
public:
    static constexpr uint32_t kUnisocSupportedAlgoId = 6U;

    /* [VA: 0x140407100 | MOBILeditForensic.exe.c:660232 | FUN_140407100] */
    explicit CSpreadtrumCryptoEngine(std::shared_ptr<ISpreadtrumDevicePlugin> device);

    /* [VA: 0x140407160 | MOBILeditForensic.exe.c:660254 | FUN_140407160] */
    ~CSpreadtrumCryptoEngine() override;

    /* [VA: 0x1404071a0 | MOBILeditForensic.exe.c:660272 | FUN_1404071a0] */
    QByteArray *deriveHardwareKey(QByteArray *out, uint32_t algoId,
                                  const void *paramsQList) override;

    /* Convenience vector overload for direct C++17 callers */
    QByteArray deriveHardwareKeyVec(uint32_t algoId,
                                    const std::vector<QByteArray> &params);

    /* [VA: 0x1404072c0 | MOBILeditForensic.exe.c:660330 | FUN_1404072c0] */
    int getDefaultTeeType() const override;

    std::shared_ptr<ISpreadtrumDevicePlugin> device() const noexcept { return m_device; }
    const QJsonObject &jsonObject() const noexcept { return m_json; }
    QJsonObject &jsonObject() noexcept { return m_json; }

private:
    std::shared_ptr<ISpreadtrumDevicePlugin> m_device; /* +0x20..+0x2F */
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_SOC_CRYPTO_ENGINES_H */
