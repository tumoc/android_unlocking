/*
 * include/qunlocking/mtk/mtk_legacy_da.h
 * MediaTek Legacy DA protocol session in C++17
 * for older MediaTek SoCs (`daEntry->isOldLoader == true`, e.g. MT6572/MT6580/MT6582/MT6735).
 *
 * Security / Forensic invariant:
 *   Strict Read-Only is enabled by default (`isStrictReadOnly() == true`).
 *   Write/Format commands (`SDMMC_WRITE_DATA 0x62`, `FORMAT_CMD 0xD4`) are
 *   hard-blocked unless Strict Read-Only is explicitly disabled AND a valid
 *   `SMtkWriteAuthorization` with a non-empty audit reason is supplied.
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_LEGACY_DA_H
#define MOBILEDIT_QUNLOCKING_MTK_LEGACY_DA_H

#include "qunlocking/mtk/mtk_transport.h"
#include "qunlocking/mtk/mtk_xflash.h"

#include <cstdint>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

class CMtkLegacyDaSession {
public:
    static constexpr uint8_t kRspAck             = 0x5AU;
    static constexpr uint8_t kRspNack            = 0xA5U;
    static constexpr uint8_t kRspContChar        = 0x69U;
    static constexpr uint8_t kCmdSdmmcSwitchPart = 0x60U;
    static constexpr uint8_t kCmdSdmmcWriteData  = 0x62U;
    static constexpr uint8_t kCmdUsbCheckStatus  = 0x72U;
    static constexpr uint8_t kCmdFormat          = 0xD4U;
    static constexpr uint8_t kCmdRead            = 0xD6U;
    static constexpr uint8_t kCmdFinish          = 0xD9U;

    explicit CMtkLegacyDaSession(IMtkUsbTransport &transport) : m_transport(transport) {}

    /* Strict Read-Only policy (enabled by default; blocks all write/format calls) */
    bool isStrictReadOnly() const { return m_strictReadOnly; }
    void setStrictReadOnly(bool strict) { m_strictReadOnly = strict; }

    bool syncAndSetupStage2(uint8_t bromVer = 0x05U, uint8_t blVer = 0xFEU, uint16_t hwCode = 0);
    bool checkUsbStatus(uint8_t *outSpeed = nullptr);
    bool sdmmcSwitchPartition(uint8_t partType);
    bool finish(uint32_t bootMode = 0U);

    bool readFlash(uint64_t byteAddr,
                   uint64_t byteLength,
                   const MtkReadChunkFn &onChunk,
                   uint8_t partType = 0U);

    bool readFlashToBuffer(uint64_t byteAddr,
                           uint64_t byteLength,
                           std::vector<uint8_t> &outBuf,
                           uint8_t partType = 0U);

    bool readFlashToFile(uint64_t byteAddr,
                         uint64_t byteLength,
                         const std::string &outPath,
                         uint8_t partType = 0U);

    bool readGptPartitions(std::vector<SMtkGptPartition> &outParts,
                           uint32_t sectorSize = 512,
                           uint8_t partType = 0U);

    /* Flash Write / Format commands (HARD-BLOCKED while isStrictReadOnly() == true) */
    bool writeFlash(uint64_t byteAddr,
                    const uint8_t *data,
                    size_t byteLength,
                    const SMtkWriteAuthorization &auth,
                    uint8_t partType = 0U,
                    uint8_t storageType = 0x02U);

    bool writeFlashFromFile(uint64_t byteAddr,
                            uint64_t maxLength,
                            const std::string &inPath,
                            const SMtkWriteAuthorization &auth,
                            uint64_t fileOffset = 0,
                            uint8_t partType = 0U,
                            uint8_t storageType = 0x02U);

    bool formatFlash(uint64_t byteAddr,
                     uint64_t byteLength,
                     const SMtkWriteAuthorization &auth,
                     uint8_t partType = 0U,
                     uint8_t storageType = 0x02U);

    std::string lastError() const { return m_lastError; }

private:
    bool verifyWriteAllowed(const char *opName, const SMtkWriteAuthorization &auth);
    bool readExactChunked(uint8_t *outBuf, size_t length, uint32_t timeoutMs = 2000);

    IMtkUsbTransport &m_transport;
    bool              m_strictReadOnly = true;
    std::string       m_lastError;
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_LEGACY_DA_H */
