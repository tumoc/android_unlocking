/*
 * include/qunlocking/mtk/mtk_xmlflash.h
 * MediaTek DA v6 (XMLFlash) protocol session in C++17.
 *
 * Implements the XML-framed DA v6 commands over `IMtkUsbTransport`:
 *   - `CMD:SET-RUNTIME-PARAMETER`, `CMD:GET-HW-INFO`
 *   - DA-level SLA: `CMD:GET-SYS-PROPERTY` (DA.SLA), `CMD:SECURITY-GET-DEV-FW-INFO`,
 *     `CMD:SECURITY-SET-FLASH-POLICY`
 *   - `CMD:READ-FLASH` + `CMD:UPLOAD-FILE` chunked data receiver
 *   - `CMD:WRITE-FLASH` / `CMD:ERASE-FLASH` (hard-blocked while Strict Read-Only)
 *   - `readGptPartitions()` reusing `parseGptBuffer()`
 *
 * Security / Forensic invariant:
 *   Strict Read-Only is enabled by default (`isStrictReadOnly() == true`).
 *   Flash write/erase commands reject immediately unless Strict Read-Only is
 *   explicitly disabled AND a valid `SMtkWriteAuthorization` is provided.
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_XMLFLASH_H
#define MOBILEDIT_QUNLOCKING_MTK_XMLFLASH_H

#include "qunlocking/mtk/mtk_transport.h"
#include "qunlocking/mtk/mtk_xflash.h"

#include <cstdint>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

struct SMtkXmlDevInfo {
    std::vector<uint8_t> rnd;
    std::vector<uint8_t> hrid;
    std::vector<uint8_t> socid;
};

class CMtkXmlFlashSession {
public:
    static constexpr uint32_t kMagic        = 0xFEEEEEEFU;
    static constexpr uint32_t kDataTypeFlow = 1U;
    static constexpr uint32_t kDataTypeMsg  = 2U;

    explicit CMtkXmlFlashSession(IMtkUsbTransport &transport) : m_transport(transport) {}

    /* Strict Read-Only policy (enabled by default; blocks all write/erase calls) */
    bool isStrictReadOnly() const { return m_strictReadOnly; }
    void setStrictReadOnly(bool strict) { m_strictReadOnly = strict; }

    /* Low-level XMLFlash framing (`0xFEEEEEEF` + dataType + length) */
    bool xsendText(const std::string &text, uint32_t dataType = kDataTypeFlow);
    bool xsendRaw(const uint8_t *data, size_t len, uint32_t dataType = kDataTypeFlow);
    bool xreadHeader(uint32_t &outDataType, uint32_t &outLength, uint32_t timeoutMs = 2000);
    std::string getResponseText(uint32_t timeoutMs = 2000);
    bool ack();
    bool ackHexValue(uint64_t val);

    /* Stage 1 -> Stage 2 initialization, read-only DA v6 commands & DA-level SLA */
    bool waitForStart(uint32_t timeoutMs = 5000);
    bool setupRuntimeEnvironment();
    bool setupHwInit();
    bool setupHostInfo(const std::string &hostInfo = "");
    bool bootToStage2(uint64_t addr, const std::vector<uint8_t> &da2Data);
    bool canHigherUsbSpeed(std::string *outResp = nullptr);
    bool queryHwInfo(SMtkStorageInfo &outStorage);
    bool checkSlaEnabled(bool &outEnabled);
    bool queryDevFwInfo(SMtkXmlDevInfo &outInfo);
    bool handleDaSla(const MtkDaSlaSignFn &signer = nullptr);
    bool handleAllInOneSignature(const std::string& filename,const std::vector<uint8_t>& data,
                                 uint32_t hostOffset=0x08000000U,uint32_t packetLength=0x1000U);
    bool heapbaitStage3(const std::string& filename,const std::vector<uint8_t>& overflow,
                        const std::vector<uint8_t>& trigger,uint32_t advertisedLength=0x13fcU);
    bool shutdown(bool disconnect = false, const std::string &bootMode = "");

    bool readFlash(uint64_t byteAddr,
                   uint64_t byteLength,
                   const MtkReadChunkFn &onChunk,
                   const std::string &partitionRegion = "EMMC-USER");

    bool readFlashToBuffer(uint64_t byteAddr,
                           uint64_t byteLength,
                           std::vector<uint8_t> &outBuf,
                           const std::string &partitionRegion = "EMMC-USER");

    bool readFlashToFile(uint64_t byteAddr,
                         uint64_t byteLength,
                         const std::string &outPath,
                         const std::string &partitionRegion = "EMMC-USER");

    bool readGptPartitions(std::vector<SMtkGptPartition> &outParts,
                           uint32_t sectorSize = 512,
                           const std::string &partitionRegion = "EMMC-USER");

    /* Flash Write / Erase commands (HARD-BLOCKED while isStrictReadOnly() == true) */
    bool writeFlash(uint64_t byteAddr,
                    const uint8_t *data,
                    size_t byteLength,
                    const SMtkWriteAuthorization &auth,
                    const std::string &partitionRegion = "EMMC-USER");

    bool writeFlashFromFile(uint64_t byteAddr,
                            uint64_t maxLength,
                            const std::string &inPath,
                            const SMtkWriteAuthorization &auth,
                            uint64_t fileOffset = 0,
                            const std::string &partitionRegion = "EMMC-USER");

    bool formatFlash(uint64_t byteAddr,
                     uint64_t byteLength,
                     const SMtkWriteAuthorization &auth,
                     const std::string &partitionRegion = "EMMC-USER");

    static std::string extractXmlField(const std::string &xml, const std::string &tagName);

    std::string lastError() const { return m_lastError; }

private:
    bool verifyWriteAllowed(const char *opName, const SMtkWriteAuthorization &auth);
    bool readExactChunked(uint8_t *outBuf, size_t length, uint32_t timeoutMs = 2000);
    bool uploadXmlData(const uint8_t *data, size_t len, uint32_t packetLength, bool raw);
    bool downloadXmlPayload(std::string &outPayload);

    IMtkUsbTransport &m_transport;
    bool              m_strictReadOnly = true;
    std::string       m_lastError;
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_XMLFLASH_H */
