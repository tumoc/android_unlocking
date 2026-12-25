/*
 * include/qunlocking/mtk/mtk_xflash.h
 * MediaTek BROM handshake, DA container parser, XFlash DA protocol session,
 * DA-level SLA authentication (RSA-OAEP-SHA256), and GPT partition table parser
 * in C++17.
 *
 * Security / Forensic invariant:
 *   Sessions default to Strict Read-Only (`isStrictReadOnly() == true`).
 *   Flash write/format commands are compiled in for protocol completeness but
 *   are hard-blocked unless the caller explicitly disables Strict Read-Only AND
 *   supplies a per-call `SMtkWriteAuthorization` with a non-empty audit reason.
 *   Boot-bypass/exploit commands are intentionally omitted.
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_XFLASH_H
#define MOBILEDIT_QUNLOCKING_MTK_XFLASH_H

#include "qunlocking/mtk/mtk_transport.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

/* ============================================================================
 * Standard MediaTek BROM / Preloader Device Identification & DA Upload
 * ============================================================================ */
struct SMtkBromTargetConfig {
    uint32_t rawFlags = 0;
    bool     sbc = false;
    bool     sla = false;
    bool     daa = false;
    bool     epp = false;
    bool     cert = false;
    bool     memread = false;
    bool     memwrite = false;
    bool     cmdC8 = false; /* flags & 0x100 -> "Cmd 0xC8 blocked" */
};

struct SMtkBromDeviceInfo {
    uint16_t             hwCode = 0;
    uint16_t             hwSubCode = 0;
    uint16_t             hwVersion = 0;
    uint16_t             swVersion = 0;
    uint8_t              blVer = 0;
    uint8_t              bromVer = 0;
    bool                 isBrom = false;
    SMtkBromTargetConfig targetConfig;
    std::vector<uint8_t> meid;
    std::vector<uint8_t> socid;
};

/* Callback for authorized OEM BROM SLA (0xE3) challenge-response signing */
using MtkSlaSignFn = std::function<bool(const std::vector<uint8_t> &challenge,
                                        std::vector<uint8_t> &outResponse)>;

/* Callback for authorized OEM DA-level SLA (RSA-OAEP-SHA256) signing */
using MtkDaSlaSignFn = std::function<bool(const std::vector<uint8_t> &challenge,
                                          std::vector<uint8_t> &outSignature)>;

/* Explicit per-call authorization required to perform flash write/erase/format
 * when a session has explicitly opted out of Strict Read-Only mode. */
struct SMtkWriteAuthorization {
    bool        allowFlashMutation = false;
    std::string auditReason;
};

/* Create an MtkSlaSignFn backed by Windows CNG from a user-supplied RSA private key
 * file (PEM or DER PKCS#1/PKCS#8) or a raw BCRYPT_RSAFULLPRIVATE_BLOB buffer. */
MtkSlaSignFn createRsaSlaSignerFromFile(const std::string &keyPath, std::string *outError = nullptr);
MtkSlaSignFn createRsaSlaSignerFromBcryptBlob(const uint8_t *blobData, size_t blobLen,
                                              std::string *outError = nullptr);

/* Create a DA-level RSA-OAEP-SHA256 signer (matches mtkclient sla.py:generate_da_sla_signature).
 * Optionally outputs the big-endian RSA modulus `n` for DA2 binary matching. */
MtkDaSlaSignFn createDaRsaOaepSignerFromFile(const std::string &keyPath,
                                             std::string *outError = nullptr,
                                             std::vector<uint8_t> *outModulusBe = nullptr);
MtkDaSlaSignFn createDaRsaOaepSignerFromBcryptBlob(const uint8_t *blobData, size_t blobLen,
                                                   std::string *outError = nullptr,
                                                   std::vector<uint8_t> *outModulusBe = nullptr);

/* Scan a directory of DA PEM/DER keys (e.g. `loaders/auth/da/`) and return the signer
 * whose RSA modulus `n` is embedded in `da2Bytes` (matches mtkclient handle_sla). */
MtkDaSlaSignFn matchDaSlaSignerFromDir(const std::vector<uint8_t> &da2Bytes,
                                       const std::string &daKeysDir,
                                       std::string *outMatchedPath = nullptr);

class CMtkBromSession {
public:
    explicit CMtkBromSession(IMtkUsbTransport &transport) : m_transport(transport) {}

    bool handshake(int maxAttempts = 20);
    bool getHwCode(uint16_t &outHwCode, uint16_t &outHwVer);
    bool getHwSwVer(uint16_t &outHwSubCode, uint16_t &outHwVer, uint16_t &outSwVer);
    bool getTargetConfig(SMtkBromTargetConfig &outCfg);
    bool getMeid(std::vector<uint8_t> &outMeid, bool *outIsBrom = nullptr);
    bool getSocId(std::vector<uint8_t> &outSocId);
    bool write32(uint32_t addr, uint32_t value);
    bool disableWatchdog(uint16_t hwCode, uint32_t watchdogAddr = 0x10007000U,
                         uint32_t value = 0x22000000U);
    bool probeDeviceInfo(SMtkBromDeviceInfo &outInfo);

    /* Standard OEM BROM authentication commands (SEND_AUTH 0xE2, SEND_CERT 0xE0, SLA 0xE3) */
    bool sendAuth(const std::vector<uint8_t> &authData);
    bool sendRootCert(const std::vector<uint8_t> &certData);
    bool handleSlaChallenge(const MtkSlaSignFn &signer);

    /* Standard BROM SEND_DA (0xD7) and JUMP_DA (0xD5) for authorized DA images */
    bool sendDa(uint32_t address, uint32_t size, uint32_t sigLen,
                const std::vector<uint8_t> &daData,
                const MtkSlaSignFn &slaSigner = nullptr);
    bool jumpDa(uint32_t address);

    std::string lastError() const { return m_lastError; }

private:
    bool echoByte(uint8_t b);
    bool echoBe32(uint32_t v);
    bool readBe16(uint16_t &out);
    bool readBe32(uint32_t &out);

    IMtkUsbTransport &m_transport;
    std::string       m_lastError;
};

/* ============================================================================
 * MTK_AllInOne_DA*.bin Container Parser
 * ============================================================================ */
struct SMtkDaRegion {
    uint32_t fileOffset = 0;   /* m_buf */
    uint32_t length = 0;       /* m_len */
    uint32_t loadAddr = 0;     /* m_start_addr */
    uint32_t startOffset = 0;  /* m_start_offset */
    uint32_t sigLen = 0;       /* m_sig_len */
};

struct SMtkDaEntry {
    uint16_t                  magic = 0;
    uint16_t                  hwCode = 0;
    uint16_t                  hwSubCode = 0;
    uint16_t                  hwVersion = 0;
    uint16_t                  swVersion = 0;
    uint16_t                  pageSize = 512;
    uint16_t                  entryRegionIndex = 1;
    bool                      isV6 = false;
    bool                      isOldLoader = false;
    std::string               loaderPath;
    std::vector<SMtkDaRegion> regions;
};

class CMtkDaContainer {
public:
    bool loadFromFile(const std::string &path);
    bool loadFromMemory(const uint8_t *data, size_t size, const std::string &sourceName = "");

    const SMtkDaEntry *findMatchingDa(uint16_t hwCode, uint16_t hwVer = 0, uint16_t swVer = 0) const;
    bool extractRegion(const SMtkDaRegion &region, std::vector<uint8_t> &outBytes) const;

    const std::vector<SMtkDaEntry> &entries() const { return m_entries; }
    std::string lastError() const { return m_lastError; }

private:
    std::vector<SMtkDaEntry> m_entries;
    std::vector<uint8_t>     m_fileBytes;
    std::string              m_sourcePath;
    std::string              m_lastError;
};

/* Standalone Preloader EMI extractor (supports GFH `MMM\x01\x38` and `MTK_BLOADER_INFO_v` / `MTK_BIN`).
 *
 * `wholeBufferWhenTagAtStart` mirrors `daconfig.m_extract_emi`:
 *   - true  (XFLASH damode): a `MTK_BLOADER_INFO_v` tag at offset 0 returns
 *     the WHOLE (already GFH-stripped) buffer as the EMI blob.
 *   - false (other damodes): Python falls through to the `MTK_BIN` search
 *     even when the tag sits at offset 0. */
bool extractEmiFromPreloader(const uint8_t *data, size_t size,
                             int &outVersion, std::vector<uint8_t> &outEmi,
                             bool wholeBufferWhenTagAtStart = true);

/* ============================================================================
 * Strictly Read-Only XFlash DA Session
 * ============================================================================ */
enum class EMtkStorageType : uint32_t {
    Unknown = 0,
    Emmc    = 1,
    Nand    = 2,
    Nor     = 3,
    Ufs     = 4
};

struct SMtkChipId {
    uint16_t hwCode = 0;
    uint16_t hwSubCode = 0;
    uint16_t hwVersion = 0;
    uint16_t swVersion = 0;
    uint16_t chipEvolution = 0;
};

struct SMtkStorageInfo {
    EMtkStorageType      type = EMtkStorageType::Unknown;
    uint32_t             blockSize = 512;
    uint64_t             userSize = 0;
    uint64_t             boot1Size = 0;
    uint64_t             boot2Size = 0;
    uint64_t             rpmbSize = 0;
    std::vector<uint8_t> cid;
};

struct SMtkGptPartition {
    std::string name;
    uint64_t    firstLba = 0;
    uint64_t    lastLba = 0;
    uint64_t    sectorCount = 0;
    uint64_t    byteOffset = 0;
    uint64_t    byteSize = 0;
    uint32_t    sectorSize = 512;
};

using MtkReadChunkFn = std::function<bool(const uint8_t *data, size_t len)>;

class CMtkXflashSession {
public:
    static constexpr uint32_t kMagic                  = 0xFEEEEEEFU;
    static constexpr uint32_t kSyncSignal             = 0x434E5953U; /* "SYNC" */
    static constexpr uint32_t kDataTypeFlow           = 1U;
    static constexpr uint32_t kCmdFormat              = 0x010003U;
    static constexpr uint32_t kCmdWriteData           = 0x010004U;
    static constexpr uint32_t kCmdReadData            = 0x010005U;
    static constexpr uint32_t kCmdShutdown            = 0x010007U;
    static constexpr uint32_t kCmdBootTo              = 0x010008U;
    static constexpr uint32_t kCmdDeviceCtrl          = 0x010009U;
    static constexpr uint32_t kCmdInitExtRam          = 0x01000AU;
    static constexpr uint32_t kCmdSetupEnv            = 0x010100U;
    static constexpr uint32_t kCmdSetupHwInit         = 0x010101U;
    static constexpr uint32_t kDevSetBatteryOpt       = 0x020002U;
    static constexpr uint32_t kDevSetChecksumLevel    = 0x020003U;
    static constexpr uint32_t kDevSetResetKey         = 0x020004U;
    static constexpr uint32_t kDevSetRemoteSecPolicy  = 0x02000BU;
    static constexpr uint32_t kDevGetEmmcInfo         = 0x040001U;
    static constexpr uint32_t kDevGetUfsInfo          = 0x040004U;
    static constexpr uint32_t kDevGetDaVersion        = 0x040005U;
    static constexpr uint32_t kDevGetPktLen           = 0x040007U;
    static constexpr uint32_t kDevGetConnAgent        = 0x04000AU;
    static constexpr uint32_t kDevGetChipId           = 0x04000DU;
    static constexpr uint32_t kDevGetDevFwInfo        = 0x040013U;
    static constexpr uint32_t kDevSlaEnabledStatus    = 0x040016U;
    static constexpr uint32_t kDevOptionalDownloadAct = 0x080005U;
    static constexpr uint32_t kStatusContinue         = 0x40040004U;
    static constexpr uint32_t kStatusComplete         = 0x40040005U;

    explicit CMtkXflashSession(IMtkUsbTransport &transport) : m_transport(transport) {}

    /* Strict Read-Only policy (enabled by default; blocks all write/format calls) */
    bool isStrictReadOnly() const { return m_strictReadOnly; }
    void setStrictReadOnly(bool strict) { m_strictReadOnly = strict; }

    /* Low-level XFlash framing */
    bool xsend(const uint8_t *data, size_t len, uint32_t dataType = kDataTypeFlow);
    bool xsendU32(uint32_t value, uint32_t dataType = kDataTypeFlow);
    bool xread(std::vector<uint8_t> &outData, uint32_t timeoutMs = 2000);
    /* Returns 0 on success, non-zero DA status code, or 0xFFFFFFFFU on short-read/link stall */
    uint32_t status(uint32_t timeoutMs = 2000);
    bool ack(bool readStatus = false);
    bool sendParam(const std::vector<uint8_t> &param);
    bool sendParams(const std::vector<std::vector<uint8_t>> &params);
    bool sendDevCtrl(uint32_t ctrlCmd, std::vector<uint8_t> *outResp = nullptr,
                     const std::vector<uint8_t> *param = nullptr);

    /* Stage 1 -> Stage 2 initialization & DA-level SLA auth */
    bool syncAndSetupStage1();
    bool setResetKey(uint32_t key = 0x68U);
    bool setBatteryOpt(uint32_t opt = 2U);
    bool setChecksumLevel(uint32_t level = 0U);
    std::string getConnectionAgent();
    bool sendEmi(const std::vector<uint8_t> &emiBytes);
    bool bootToStage2(uint64_t addr, const std::vector<uint8_t> &da2Data);
    bool querySlaEnabledStatus(uint32_t &outStatus);
    bool queryDevFwInfo(std::vector<uint8_t> &outInfo);
    bool setRemoteSecPolicy(const std::vector<uint8_t> &signature);
    bool handleDaSla(const MtkDaSlaSignFn &signer = nullptr);
    bool shutdown(uint32_t bootMode = 0U, uint32_t asyncMode = 0U, uint32_t dlBit = 0U);
    bool queryStorageInfo(SMtkStorageInfo &outInfo);
    bool queryPacketLength(uint32_t &outWriteLen, uint32_t &outReadLen);
    bool queryChipId(SMtkChipId &outChipId);
    bool queryRandomId(std::vector<uint8_t> &outRandomId);
    bool queryHrid(std::vector<uint8_t> &outHrid);

    /* Strictly Read-Only Flash Reading (16 MB DA transactions, 8 KB safe URB reads) */
    bool readFlash(uint64_t byteAddr,
                   uint64_t byteLength,
                   const MtkReadChunkFn &onChunk,
                   uint32_t storageType = 1U,   /* 1=eMMC, 4=UFS */
                   uint32_t partType = 8U);     /* 8=EMMC_USER / 3=UFS_LU2 */

    bool readFlashToBuffer(uint64_t byteAddr,
                           uint64_t byteLength,
                           std::vector<uint8_t> &outBuf,
                           uint32_t storageType = 1U,
                           uint32_t partType = 8U);

    bool readFlashToFile(uint64_t byteAddr,
                         uint64_t byteLength,
                         const std::string &outPath,
                         bool allowResume = true,
                         uint32_t storageType = 1U,
                         uint32_t partType = 8U);

    /* Read and parse GPT partition table directly from flash */
    bool readGptPartitions(std::vector<SMtkGptPartition> &outParts,
                           uint32_t sectorSize = 512,
                           uint32_t storageType = 1U,
                           uint32_t partType = 8U);

    /* Strictly Read-Only eMMC RPMB region dump (partType = 3) */
    bool readRpmbToFile(uint64_t rpmbSize,
                        const std::string &outPath,
                        uint32_t storageType = 1U);

    /* Flash Write / Format commands (HARD-BLOCKED while isStrictReadOnly() == true) */
    bool writeFlash(uint64_t byteAddr,
                    const uint8_t *data,
                    size_t byteLength,
                    const SMtkWriteAuthorization &auth,
                    uint32_t storageType = 1U,
                    uint32_t partType = 8U);

    bool writeFlashFromFile(uint64_t byteAddr,
                            uint64_t maxLength,
                            const std::string &inPath,
                            const SMtkWriteAuthorization &auth,
                            uint64_t fileOffset = 0,
                            uint32_t storageType = 1U,
                            uint32_t partType = 8U);

    bool formatFlash(uint64_t byteAddr,
                     uint64_t byteLength,
                     const SMtkWriteAuthorization &auth,
                     uint32_t storageType = 1U,
                     uint32_t partType = 8U);

    std::string lastError() const { return m_lastError; }

private:
    bool verifyWriteAllowed(const char *opName, const SMtkWriteAuthorization &auth);
    bool cmdReadData(uint64_t addr, uint64_t size, uint32_t storageType, uint32_t partType);
    bool cmdWriteData(uint64_t addr, uint64_t size, uint32_t storageType, uint32_t partType);

    IMtkUsbTransport &m_transport;
    bool              m_strictReadOnly = true;
    uint32_t          m_writePacketLen = 0x100000U;
    uint32_t          m_readPacketLen = 0x100000U;
    std::string       m_lastError;
};

/* Standalone GPT parser helper (works on raw GPT buffer from flash or file) */
bool parseGptBuffer(const uint8_t *data, size_t len, uint32_t sectorSize,
                    std::vector<SMtkGptPartition> &outParts);

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_XFLASH_H */
