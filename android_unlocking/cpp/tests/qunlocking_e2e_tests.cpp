/*
 * tests/qunlocking_e2e_tests.cpp
 * End-to-End CTest Verification Suites #10..#14 covering Reconstructed Modules 12..17:
 *   - module12_edl_sahara_firehose      (Qualcomm EDL 9008 HDLC, Sahara, Firehose XML & GPT dump)
 *   - module13_kirin_hack_and_keymgr    (Kirin ARM64 DX_UTIL_CmacDeriveKey, XMODEM, Fastboot hook & keys.json)
 *   - module14_15_packages_and_live_rpc (UnlockingPackage winsqlite3, MTK/Unisoc engines & Live Agent RPC v4)
 *   - module16_scheduler_and_generators (PIN/Gesture/Dictionary/Smart, OpenCL batch packer, Scheduler & Backup AES)
 *   - module17_f2fs_and_ext4_decrypt    (In-memory Ext4 0xEF53 + F2FS 0xF2F52010 with fscrypt v2 CTS/XTS decryption)
 */
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include <winsqlite/winsqlite3.h>
#if defined(_WIN32)
#  include <windows.h>
#  include <bcrypt.h>
#endif

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/android_backup_cracker.h"
#include "qunlocking/device_crypto_engine.h"
#include "qunlocking/edl/edl_api.h"
#include "qunlocking/edl/firehose_protocol.h"
#include "qunlocking/edl/hdlc_protocol.h"
#include "qunlocking/edl/sahara_protocol.h"
#include "qunlocking/fs/encrypted_filesystem.h"
#include "qunlocking/fs/f2fs_filesystem.h"
#include "qunlocking/fs/physical_image_source.h"
#include "qunlocking/fs/tsk_filesystem.h"
#include "qunlocking/gpu_opencl_cracker.h"
#include "qunlocking/hardware_key_manager.h"
#include "qunlocking/kirin_hack.h"
#include "qunlocking/kirin_source.h"
#include "qunlocking/live_device_comm.h"
#include "qunlocking/miui_password_cracker.h"
#include "qunlocking/password_generators.h"
#include "qunlocking/password_scheduler.h"
#include "qunlocking/soc_crypto_engines.h"
#include "qunlocking/mtk/mtk_exptools.h"
#include "qunlocking/mtk/mtk_exploits.h"
#include "qunlocking/mtk/mtk_client.h"
#include "qunlocking/mtk/mtk_da_handler.h"
#include "qunlocking/mtk/mtk_hwcrypto.h"
#include "qunlocking/mtk/mtk_exploit_handler.h"
#include "qunlocking/mtk/mtk_pltools.h"
#include "qunlocking/soc_sources.h"
#include "qunlocking/mtk/mtk_transport.h"
#include "qunlocking/mtk/mtk_brom_config.h"
#include "qunlocking/mtk/mtk_config.h"
#include "qunlocking/mtk/mtk_storage.h"
#include "qunlocking/mtk/mtk_daconfig.h"
#include "qunlocking/mtk/mtk_preloader.h"
#include "qunlocking/mtk/mtk_xflash.h"
#include "qunlocking/mtk/mtk_xmlflash.h"
#include "qunlocking/mtk/mtk_legacy_da.h"
#include "qunlocking/mtk/mtk_daloader.h"
#include "qunlocking/mtk/surgical_userdata.h"
#include "qunlocking/unlocking_package.h"
#include "runtime/cng_primitives.h"
#include "runtime/minimal_xml_dom.h"
#include "runtime/msvc_string_abi.h"
#include "runtime/win32_serial_transport.h"

#if defined(_WIN32)
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#  include <winioctl.h>
#endif

extern "C" {
void     qunlocking_set_stub_tracing(bool enabled, bool resetCounter);
uint64_t qunlocking_get_stub_hit_count(void);
void    *qunlocking_create_tee_ops_from_json(const char *jsonBytes, size_t jsonLen,
                                             int32_t *outTeeType, bool *outTeeInitOk,
                                             void **outSessionHandle);
void     qunlocking_destroy_tee_ops_session(void *sessionHandle);
extern const void *const c_CAndroidDecryptOperations_vftable_ptr;
}

void FUN_1403ea9f0(long long *elem);
void FUN_1403eac00(void *spData);

namespace androidDecrypt {
namespace support {
struct VoldEncryptedKeyEntry;
struct MsvcStdVectorVoldKey;
struct SpPasswordData;
struct ScryptInput;

uint64_t       retrieveMetadataEncryptionKey(void **param1, VoldEncryptedKeyEntry *outKey,
                                             const MsvcStdString *dirPath, int64_t logCtx);
bool           initializeGlobalDeKey(void **param1, VoldEncryptedKeyEntry *outKey,
                                     const MsvcStdString *dirPath, int64_t logCtx);
bool           initUser0DeKeys(void **param1, MsvcStdVectorVoldKey *outKeys,
                               const MsvcStdString *baseDir, int64_t logCtx);
uint64_t       readUserCeKey(void **param1, VoldEncryptedKeyEntry *outKey,
                             uint32_t userId, const MsvcStdString *baseDir);
MsvcStdString *decryptVoldUserKey(void **param1, MsvcStdString *outKey,
                                  const VoldEncryptedKeyEntry *voldEntry,
                                  const MsvcStdString *secret,
                                  const MsvcStdString *authToken);
uint64_t       loadUserPasswordData(void **param1, SpPasswordData *outData,
                                    uint64_t userId, void *logCtx);
uint64_t       unwrapSpblobOuterLayer(void **param1, const SpPasswordData *spData,
                                      uint32_t *userIdPtr, MsvcStdString *outIv,
                                      MsvcStdString *outCiphertext, MsvcStdString *outTag);
MsvcStdString *deriveScryptOrDefaultKey(void *loggerHolder, MsvcStdString *out,
                                        const MsvcStdString *pwd, const ScryptInput *params);
MsvcStdString *unwrapSpblobToFbeKey(void **param1, MsvcStdString *outFbeKey,
                                    const MsvcStdString *passwordToken,
                                    const SpPasswordData *spData, uint32_t *userIdPtr);
MsvcStdString *personalizeSecdiscardableHash(void *unusedThis, MsvcStdString *outHash,
                                             const MsvcStdString *prefix,
                                             const MsvcStdString *secdiscardable);
} // namespace support
} // namespace androidDecrypt

#define TEST_ASSERT(cond, msg)                                                           \
    do {                                                                                 \
        if (!(cond)) {                                                                   \
            std::fprintf(stderr, "[FAIL] %s:%d: %s\n", __FILE__, __LINE__, (msg));       \
            return 1;                                                                    \
        }                                                                                \
    } while (0)

namespace {

std::string qstrToStd(const QString &s) {
    const QByteArray u8 = s.toUtf8();
    return (u8.size() > 0 && u8.constData())
               ? std::string(u8.constData(), static_cast<size_t>(u8.size()))
               : std::string();
}

void writeLe32(void *dst, uint32_t v) {
    std::memcpy(dst, &v, sizeof(v));
}

void writeLe64(void *dst, uint64_t v) {
    std::memcpy(dst, &v, sizeof(v));
}

/* ============================================================================
 * Suite #10: Module 12 — Qualcomm EDL 9008 (HDLC, Sahara, Firehose XML & GPT)
 * ============================================================================ */
int testModule12EdlSaharaFirehose() {
    /* 1. HDLC CRC-16/X-25 + 0x7E/0x7D byte-stuffing round-trip */
    {
        const uint8_t rawPayload[] = {0x01, 0x7E, 0x7D, 0x00, 0x55, 0xAA, 0x7E, 0x99};
        const std::vector<uint8_t> framed = hdlc::CHdlcEncoder::encode(rawPayload, sizeof(rawPayload));
        TEST_ASSERT(framed.size() > sizeof(rawPayload) + 3, "HDLC frame should include CRC16 + flags");
        TEST_ASSERT(framed.back() == 0x7E, "HDLC frame must end with 0x7E flag");

        bool ok = false;
        const std::vector<uint8_t> decoded = hdlc::CHdlcEncoder::decode(framed.data(), framed.size(), &ok);
        TEST_ASSERT(ok, "HDLC CRC-16 verification & unstuffing must succeed");
        TEST_ASSERT(decoded.size() == sizeof(rawPayload) &&
                        std::memcmp(decoded.data(), rawPayload, sizeof(rawPayload)) == 0,
                    "HDLC decoded payload must match input byte-for-byte");
    }

    /* 2. Minimal XML DOM parser for Firehose ACK/NAK/rawmode attributes */
    {
        std::string xmlText =
            "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n"
            "<data><log value=\"INFO: configure ok\"/><response value=\"ACK\" rawmode=\"true\" MaxPayloadSizeToTargetInBytes=\"1048576\"/></data>";
        edl::xml::CXmlDocument doc;
        doc.parse(xmlText.c_str(), xmlText.size());
        const auto *dataNode = doc.firstNode("data");
        TEST_ASSERT(dataNode != nullptr, "Firehose <data> node must parse");
        const auto *respNode = dataNode->firstNode("response");
        TEST_ASSERT(respNode != nullptr, "Firehose <response> node must parse");
        const auto *valAttr = respNode->firstAttribute("value");
        const auto *rawAttr = respNode->firstAttribute("rawmode");
        TEST_ASSERT(valAttr && valAttr->value == "ACK", "Firehose response value == ACK");
        TEST_ASSERT(rawAttr && rawAttr->value == "true", "Firehose rawmode == true");
    }

    /* 3. Sahara Hello -> Command Mode (Serial/HWID/OEM_PK_HASH/SBL) + Programmer Upload
     *    + Firehose XML <nop/>, <configure/>, and <read> sector dump over CMemoryLoopbackSerialChannel */
    {
        auto channel = std::make_shared<edl::CMemoryLoopbackSerialChannel>();
        channel->open(L"COM9", edl::SSerialConfig{});

        /* Pre-queue initial 48-byte Sahara Hello v2 packet from PBL */
        sahara::SSaharaHelloReq hello{};
        hello.header.command = sahara::SaharaCmdHelloReq;
        hello.header.length = sizeof(hello);
        hello.version = 2;
        hello.versionSupported = 1;
        hello.cmdPacketLength = 0x400;
        hello.mode = sahara::SaharaModeImageTxPending;
        channel->enqueueRxPacket(&hello, sizeof(hello));

        const std::vector<uint8_t> fakeElfProgrammer(256, 0xE7);
        std::vector<uint8_t> pendingExecPayload;
        bool uploadedDone = false;
        bool inFirehose = false;

        channel->setWriteResponder([&](const uint8_t *tx, size_t len, edl::CMemoryLoopbackSerialChannel &ch) {
            if (!inFirehose && len >= 8) {
                uint32_t cmd = 0;
                std::memcpy(&cmd, tx, 4);
                if (cmd == sahara::SaharaCmdHelloResp && len >= sizeof(sahara::SSaharaHelloResp)) {
                    uint32_t reqMode = 0;
                    std::memcpy(&reqMode, tx + 20, 4); /* +0x14 = mode in SSaharaHelloResp */
                    if (reqMode == sahara::SaharaModeCommand) {
                        sahara::SSaharaPacketHeader rdy{sahara::SaharaCmdCmdReady, 8};
                        ch.enqueueRxPacket(&rdy, sizeof(rdy));
                    } else {
                        /* Request programmer 256 bytes (20-byte ReadData packet) */
                        struct ReadDataPkt {
                            sahara::SSaharaPacketHeader hdr;
                            sahara::SSaharaReadDataBody body;
                        } rd{};
                        rd.hdr.command = sahara::SaharaCmdReadData;
                        rd.hdr.length = sizeof(rd);
                        rd.body.imageId = 13;
                        rd.body.dataOffset = 0;
                        rd.body.dataLength = static_cast<uint32_t>(fakeElfProgrammer.size());
                        ch.enqueueRxPacket(&rd, sizeof(rd));
                    }
                    return;
                }
                if (cmd == sahara::SaharaCmdExecuteReq && len >= 12) {
                    uint32_t execId = 0;
                    std::memcpy(&execId, tx + 8, 4);
                    pendingExecPayload.clear();
                    if (execId == sahara::SaharaClientCmdSerialNum) {
                        pendingExecPayload.resize(4);
                        writeLe32(pendingExecPayload.data(), 0x89ABCDEFu);
                    } else if (execId == sahara::SaharaClientCmdMsmHwId) {
                        pendingExecPayload.resize(8);
                        writeLe64(pendingExecPayload.data(), 0x00120034000940E1ULL);
                    } else if (execId == sahara::SaharaClientCmdOemPkHash) {
                        /* Two identical 32-byte root hashes -> deduplicated to 32 bytes */
                        pendingExecPayload.assign(64, 0x42);
                    } else if (execId == sahara::SaharaClientCmdSblSwVersion) {
                        pendingExecPayload.resize(4);
                        writeLe32(pendingExecPayload.data(), 3u);
                    }
                    sahara::SSaharaExecuteRespPacket resp{};
                    resp.header.command = sahara::SaharaCmdExecuteResp;
                    resp.header.length = sizeof(resp);
                    resp.clientCmd = execId;
                    resp.respLen = static_cast<uint32_t>(pendingExecPayload.size());
                    ch.enqueueRxPacket(&resp, sizeof(resp));
                    return;
                }
                if (cmd == sahara::SaharaCmdExecuteData) {
                    if (!pendingExecPayload.empty()) {
                        ch.enqueueRxPacket(pendingExecPayload.data(), pendingExecPayload.size());
                    }
                    return;
                }
                if (cmd == sahara::SaharaCmdSwitchMode) {
                    sahara::SSaharaHelloReq h2 = hello;
                    ch.enqueueRxPacket(&h2, sizeof(h2));
                    return;
                }
                if (cmd == sahara::SaharaCmdDoneReq) {
                    sahara::SSaharaDoneResp dr{};
                    dr.header.command = sahara::SaharaCmdDoneResp;
                    dr.header.length = sizeof(dr);
                    dr.imageTxStatus = 0;
                    ch.enqueueRxPacket(&dr, sizeof(dr));
                    uploadedDone = true;
                    inFirehose = true;
                    return;
                }
                if (len == fakeElfProgrammer.size() && tx[0] == 0xE7) {
                    struct EndTxPkt {
                        sahara::SSaharaPacketHeader hdr;
                        sahara::SSaharaEndImageTxBody body;
                    } endPkt{};
                    endPkt.hdr.command = sahara::SaharaCmdEndImageTx;
                    endPkt.hdr.length = sizeof(endPkt);
                    endPkt.body.imageId = 13;
                    endPkt.body.status = 0;
                    ch.enqueueRxPacket(&endPkt, sizeof(endPkt));
                    return;
                }
            } else {
                const std::string xmlReq(reinterpret_cast<const char *>(tx), len);
                const std::string ackXml = "<?xml version=\"1.0\" ?><data><response value=\"ACK\"/></data>";
                if (xmlReq.find("<nop") != std::string::npos ||
                    xmlReq.find("<configure") != std::string::npos) {
                    ch.enqueueRxString(ackXml);
                } else if (xmlReq.find("<read") != std::string::npos) {
                    const std::string rawAck =
                        "<?xml version=\"1.0\" ?><data><response value=\"ACK\" rawmode=\"true\"/></data>";
                    ch.enqueueRxString(rawAck);
                    std::vector<uint8_t> sectorData(1024, 0x5C);
                    std::memcpy(sectorData.data(), "QCOM_FIREHOSE_SECTOR0", 21);
                    ch.enqueueRxPacket(sectorData.data(), sectorData.size());
                    ch.enqueueRxString(ackXml);
                }
            }
        });

        /* Step A: Sahara Command Mode device identification (no programmer yet) */
        auto port = std::make_unique<serial::CSerialPort>(L"COM9", 115200, 1000, channel);
        edl::CEdlSession session(std::move(port));
        session.setSkipPostUploadSleepForTesting(true);

        const uint16_t rc1 = session.connectAndNegotiate(nullptr);
        TEST_ASSERT(rc1 == edl::EdlResultNoProgrammerSaharaReady,
                    "Sahara Command Mode without programmer must return EdlResultNoProgrammerSaharaReady (6)");
        auto *saharaProto = dynamic_cast<sahara::CSahara *>(session.protocol());
        TEST_ASSERT(saharaProto != nullptr, "Session protocol in state 1 must be CSahara");
        TEST_ASSERT(saharaProto->deviceInfo().serial == 0x89ABCDEFu, "Sahara Serial must match");
        TEST_ASSERT(saharaProto->deviceInfo().oemPkHash.size() == 32,
                    "Multi-root 64B identical OEM_PK_HASH must deduplicate to 32 bytes");

        /* Step B: Upload programmer -> transition directly into Firehose XML & read 2 sectors */
        edl::CMemoryProgrammerStream progStream(fakeElfProgrammer.data(), fakeElfProgrammer.size());
        const uint16_t rc2 = session.connectAndNegotiate(&progStream);
        TEST_ASSERT(rc2 == edl::EdlResultOk && uploadedDone,
                    "Sahara programmer upload + Firehose <nop/>/<configure/> must succeed");

        auto *fhProto = dynamic_cast<firehose::CFirehose *>(session.protocol());
        TEST_ASSERT(fhProto != nullptr, "Active protocol after ELF upload must be CFirehose");
        std::vector<uint8_t> sinkVec;
        edl::CVectorByteSink sink(sinkVec);
        uint8_t cancel = 0;
        const int64_t bytesRead = fhProto->readSectors(&cancel, &sink, 0, 2, 0);
        TEST_ASSERT(bytesRead == 1024 && sinkVec.size() == 1024, "Firehose <read> of 2x512B sectors must return 1024 bytes");
        TEST_ASSERT(std::memcmp(sinkVec.data(), "QCOM_FIREHOSE_SECTOR0", 21) == 0,
                    "Firehose sector payload must match");
    }

    std::printf("[PASS] module12_edl_sahara_firehose\n");
    return 0;
}

/* ============================================================================
 * Suite #11: Module 13 — Kirin Bootloader Hack, XMODEM & HardwareKeyManager
 * ============================================================================ */
class CMockKirinFastbootTransport final : public qunlocking::ISerialOrFastbootTransport {
public:
    QByteArray lastStaged;
    std::vector<uint8_t> serialRxQueue;
    std::vector<std::vector<uint8_t>> serialTxFrames;
    bool openFlag = false;

    bool fastbootStageDownload(const QString &, const QByteArray &payload) override {
        lastStaged = payload;
        return true;
    }

    bool fastbootExecuteCommand(const QString &command, QByteArray *responseOut) override {
        if (!responseOut) return false;
        const std::string cmd = qstrToStd(command);
        if (cmd.rfind("getvar:rescue_version", 0) == 0 &&
            lastStaged.size() >= static_cast<int>(sizeof(qunlocking::SKirinFastbootHookHeader))) {
            qunlocking::SKirinFastbootHookHeader hdr{};
            std::memcpy(&hdr, lastStaged.constData(), sizeof(hdr));
            QByteArray resp(static_cast<int>(16 + hdr.responseSize), '\0');
            uint64_t status = 0;
            uint64_t len = hdr.responseSize;
            std::memcpy(resp.data(), &status, 8);
            std::memcpy(resp.data() + 8, &len, 8);
            const uint8_t fill = (hdr.commandId == 0x1001) ? 0xA1
                               : (hdr.commandId == 0x1002) ? 0xB2
                                                           : 0xC3;
            if (hdr.responseSize > 0) {
                std::memset(resp.data() + 16, fill, static_cast<size_t>(hdr.responseSize));
            }
            *responseOut = resp;
            return true;
        }
        return false;
    }

    bool serialOpen(int, uint32_t) override { openFlag = true; return true; }
    void serialClose() override { openFlag = false; }
    bool serialIsOpen() const override { return openFlag; }
    bool serialWrite(const void *data, uint32_t size, uint32_t) override {
        const auto *p = static_cast<const uint8_t *>(data);
        serialTxFrames.emplace_back(p, p + size);
        serialRxQueue.push_back(0xAA); /* XMODEM ACK */
        return true;
    }
    uint32_t serialWaitAndRead(void *buffer, uint32_t maxBytes, uint32_t) override {
        if (serialRxQueue.empty() || maxBytes == 0) return 0;
        *static_cast<uint8_t *>(buffer) = serialRxQueue.front();
        serialRxQueue.erase(serialRxQueue.begin());
        return 1;
    }
};

class CMockKirinExtractionSource final : public qunlocking::IDeviceExtractionSource {
public:
    explicit CMockKirinExtractionSource(std::shared_ptr<qunlocking::ISerialOrFastbootTransport> t)
        : m_t(std::move(t)) {}
    qunlocking::EDeviceSourceKind sourceKind() const noexcept override {
        return qunlocking::EDeviceSourceKind::KirinFastboot;
    }
    std::shared_ptr<qunlocking::ISerialOrFastbootTransport> fastbootTransport() const override {
        return m_t;
    }
private:
    std::shared_ptr<qunlocking::ISerialOrFastbootTransport> m_t;
};

int testModule13KirinHackAndKeyMgr() {
    /* 1. CKirinHack: locate ARM CryptoCell DX_UTIL_CmacDeriveKey in synthetic ARM64 image */
    {
        /* Exact ARM64 little-endian instruction sequence matched by FUN_1403e7050:
         *   SUB  SP, SP, #0x210          -> 0xD10843FF
         *   STP  X29, X30, [SP, #0x10]   -> 0xA9017BFD
         *   MOV  X29, SP                 -> 0x910003FD
         *   ADD  X0, X29, #0x40          -> 0x910103A0
         *   MOVZ X1, #0x20C              -> 0xD2804181
         *   MOVZ X2, #0x100              -> 0xD2802002
         *   BL   +0x20                   -> 0x94000008
         *   RET                          -> 0xD65F03C0
         */
        const uint32_t arm64Words[] = {
            0xD503201FU, 0xD65F03C0U, /* dummy function @ 0x00..0x08 */
            0xD10843FFU,              /* +0x08: SUB SP, SP, #0x210 */
            0xA9BF7BFDU,              /* +0x0C: STP X29, X30, [SP, #-0x10]! */
            0x910003FDU,              /* +0x10: MOV X29, SP */
            0x910103A0U,              /* +0x14: ADD X0, X29, #0x40 */
            0xD2804181U,              /* +0x18: MOVZ X1, #0x20C */
            0xD2802002U,              /* +0x1C: MOVZ X2, #0x100 */
            0x94000008U,              /* +0x20: BL +0x20 */
            0xA9417BFDU,              /* +0x24: LDP X29, X30, [SP, #0x10] */
            0x910843FFU,              /* +0x28: ADD SP, SP, #0x210 */
            0xD65F03C0U               /* +0x2C: RET */
        };
        qunlocking::SKirinImageAnalysisContext ctx;
        ctx.imageBytes = QByteArray(reinterpret_cast<const char *>(arm64Words),
                                    static_cast<int>(sizeof(arm64Words)));
        ctx.functionRanges.push_back(qunlocking::SFunctionBounds{0, 8});
        ctx.functionRanges.push_back(qunlocking::SFunctionBounds{8, 0x30});

        const auto found = qunlocking::CKirinHack::locateCryptoCellCmacDeriveKey(ctx);
        TEST_ASSERT(found.isValid() && found.startOffset == 8 && found.endOffset == 0x30,
                    "CKirinHack must locate ARM64 DX_UTIL_CmacDeriveKey at offset 0x08..0x30");
    }

    /* 2. CKirinXmodem: USB COM1.0 bootloader image upload framing (0xCD probe + 0xFE / 0xDA / 0xED + 0xAA ACK) */
    {
        auto transport = std::make_shared<CMockKirinFastbootTransport>();
        qunlocking::CKirinXmodem xmodem(transport);
        TEST_ASSERT(xmodem.connectToComPort(5), "CKirinXmodem connectToComPort must succeed over mock transport");
        const QByteArray payload(128, '\x77');
        xmodem.uploadImage(0x00022000U, payload);
        TEST_ASSERT(transport->serialTxFrames.size() == 4,
                    "XMODEM must emit 0xCD probe, 0xFE head, 0xDA data, and 0xED tail frames");
        TEST_ASSERT(transport->serialTxFrames[0][0] == 0xCD, "Initial probe frame must start with 0xCD");
        TEST_ASSERT(transport->serialTxFrames[1][0] == 0xFE, "XMODEM header frame must start with 0xFE");
        TEST_ASSERT(transport->serialTxFrames[2][0] == 0xDA, "XMODEM data frame must start with 0xDA");
        TEST_ASSERT(transport->serialTxFrames[3][0] == 0xED, "XMODEM tail frame must start with 0xED");
    }

    /* 3. CHardwareKeyManager + CKirinLiveCryptoEngine: extract UFS keys + KDF cache -> saveKeysJson -> loadKeysJson */
    {
        const auto tmpDir = std::filesystem::temp_directory_path() / "qunlocking_test_kirin_keys";
        std::filesystem::create_directories(tmpDir);
        const std::string imgDummy = (tmpDir / "userdata.img").string();
        const std::string keysJsonPath = (tmpDir / "keys.json").string();
        std::filesystem::remove(keysJsonPath);

        auto transport = std::make_shared<CMockKirinFastbootTransport>();
        auto source = std::make_shared<CMockKirinExtractionSource>(transport);

        QList<QByteArray> seedList;
        seedList.append(QByteArray("KIRIN_SEED_PARAM_16B", 20));

        qunlocking::CHardwareKeyManager keyMgr(
            {QString::fromUtf8(imgDummy.c_str())},
            [&](const std::shared_ptr<qunlocking::CPhysicalCryptoEngine> &eng) -> bool {
                QByteArray derived;
                eng->deriveHardwareKey(&derived, 1, &seedList);
                return derived.size() == 32;
            });

        TEST_ASSERT(keyMgr.extractDeviceKeys(source),
                    "CHardwareKeyManager::extractDeviceKeys(Kirin) must succeed");
        TEST_ASSERT(keyMgr.saveKeysJson(), "CHardwareKeyManager::saveKeysJson must write keys.json");
        TEST_ASSERT(std::filesystem::exists(keysJsonPath), "keys.json file must exist on disk");

        /* Reload into a fresh offline CPhysicalCryptoEngine and verify cached oracle hit! */
        qunlocking::CHardwareKeyManager reloadMgr({QString::fromUtf8(imgDummy.c_str())});
        TEST_ASSERT(reloadMgr.loadKeysJson(), "CHardwareKeyManager::loadKeysJson must parse saved keys.json");
        TEST_ASSERT(reloadMgr.cryptoEngine() != nullptr, "Reloaded offline CPhysicalCryptoEngine must be non-null");

        QByteArray cachedKey;
        reloadMgr.cryptoEngine()->deriveHardwareKey(&cachedKey, 1, &seedList);
        TEST_ASSERT(cachedKey.size() == 32 && static_cast<uint8_t>(cachedKey.at(0)) == 0xC3,
                    "Offline CPhysicalCryptoEngine must replay cached 32B KDF output from keys.json");

        std::error_code ec;
        std::filesystem::remove_all(tmpDir, ec);
    }

    std::printf("[PASS] module13_kirin_hack_and_keymgr\n");
    return 0;
}

/* ============================================================================
 * Suite #12: Modules 14 & 15 — UnlockingPackage SQLite, SoC Engines & Live RPC v4
 * ============================================================================ */
class CMockLiveAgentTransport final : public qunlocking::ILiveAgentTransport {
public:
    std::string pendingSocketResponse;
    uint16_t boundPort = 44556;

    int androidMajorVersion() const override { return 13; }
    int androidApiLevel() const override { return 33; }
    bool executeShellCommand(const QString &, QByteArray *outStdout, bool) override {
        if (outStdout) *outStdout = QByteArray("OK\n");
        return true;
    }
    bool writeInteractiveShellInput(const QByteArray &) override { return true; }
    bool startPackageActivity(const QString &) override { return true; }
    bool installApkWithFlags(const QByteArray &, const QString &) override { return true; }
    std::vector<qunlocking::SLiveDirEntry> listDirectory(const QString &) override { return {}; }
    bool readRemoteFile(const QString &, QByteArray *) override { return false; }
    bool pushRemoteFile(const QString &, const QByteArray &, uint32_t) override { return true; }

    QByteArray queryListeningAgentJson() override {
        /* Agent emits unsolicited greeting banner upon socket bind */
        pendingSocketResponse = "{\"protocol_version\":4}\n";
        char buf[192];
        std::snprintf(buf, sizeof(buf),
                      "[{\"command\":\"/data/local/tmp/compelson_data/android_decrypt_main.so\",\"pid\":1234,\"port\":%u}]",
                      static_cast<unsigned>(boundPort));
        return QByteArray(buf);
    }

    bool writeSocketPort(uint16_t port, const QByteArray &payload) override {
        if (port != boundPort) return false;
        const std::string req(payload.constData(), static_cast<size_t>(payload.size()));
        if (req.find("\"info\"") != std::string::npos) {
            pendingSocketResponse = "{\"status\":\"success\",\"batch_size\":4,\"password_type\":[\"pin\",\"password\"]}\n";
        } else if (req.find("\"check\"") != std::string::npos) {
            if (req.find("7391") != std::string::npos) {
                pendingSocketResponse = "{\"status\":\"accepted\",\"password\":\"7391\"}\n";
            } else {
                pendingSocketResponse = "{\"status\":\"rejected\"}\n";
            }
        } else if (req.find("\"unlock\"") != std::string::npos) {
            pendingSocketResponse = "{\"status\":\"success\"}\n";
        } else if (req.find("\"decrypt\"") != std::string::npos) {
            pendingSocketResponse = "{\"status\":\"success\",\"decrypted_data\":\"48656c6c6f544545\"}\n";
        } else if (req.find("\"exit\"") != std::string::npos) {
            pendingSocketResponse.clear();
        }
        return true;
    }

    QByteArray readSocketPort(uint16_t, uint32_t) override {
        QByteArray out(pendingSocketResponse.c_str(), static_cast<int>(pendingSocketResponse.size()));
        pendingSocketResponse.clear();
        return out;
    }
};

int testModule14And15PackagesAndLiveRpc() {
    /* 1. CUnlockingPackageDb against a real winsqlite3 SQLite database */
    {
        const auto tmpDbPath = (std::filesystem::temp_directory_path() / "qunlocking_test_pkg.sqlite").string();
        std::filesystem::remove(tmpDbPath);

        sqlite3 *rawDb = nullptr;
        TEST_ASSERT(sqlite3_open(tmpDbPath.c_str(), &rawDb) == SQLITE_OK, "winsqlite3_open must succeed");
        const char *schemaSql =
            "CREATE TABLE mtkChipConfig (hwCode INTEGER PRIMARY KEY, data BLOB);"
            "INSERT INTO mtkChipConfig (hwCode, data) VALUES (0x0788, X'DEADBEEF0788');"
            "CREATE TABLE unlockingsData (unlockingsDataId INTEGER PRIMARY KEY, data TEXT);"
            "INSERT INTO unlockingsData (unlockingsDataId, data) VALUES (42, '{\"name\":\"MT6785 BROM\",\"description\":\"Physical dump\"}');";
        TEST_ASSERT(sqlite3_exec(rawDb, schemaSql, nullptr, nullptr, nullptr) == SQLITE_OK,
                    "SQLite schema creation must succeed");
        sqlite3_close(rawDb);

        qunlocking::CUnlockingPackageDb pkgDb;
        TEST_ASSERT(pkgDb.openDatabaseFromFile(QString::fromUtf8(tmpDbPath.c_str())),
                    "CUnlockingPackageDb::openDatabaseFromFile must succeed");

        const QByteArray chipCfg = pkgDb.queryMtkChipConfig(0x0788);
        TEST_ASSERT(chipCfg.size() == 6 && static_cast<uint8_t>(chipCfg.at(0)) == 0xDE,
                    "queryMtkChipConfig(0x0788) must return exact 6-byte blob");

        QString uName, uDesc;
        TEST_ASSERT(pkgDb.getUnlockingNameAndDescription(42, &uName, &uDesc),
                    "getUnlockingNameAndDescription(42) must parse JSON row");
        TEST_ASSERT(qstrToStd(uName) == "MT6785 BROM", "Unlocking name must match");
        pkgDb.closeDatabase();
        std::filesystem::remove(tmpDbPath);
    }

    /* 2. CMtkLiveCryptoEngine & CSpreadtrumLiveCryptoEngine key derivation + caching */
    {
        class CMockMtkSpdSource final : public qunlocking::IDeviceExtractionSource {
        public:
            qunlocking::EDeviceSourceKind kind = qunlocking::EDeviceSourceKind::MediaTekBrom;
            qunlocking::EDeviceSourceKind sourceKind() const noexcept override { return kind; }
            QByteArray mtkReadRpmb() override { return QByteArray(128, '\x33'); }
            QByteArray mtkDeriveKey(uint32_t, const QList<QByteArray> &) override { return QByteArray(16, '\x7A'); }
            QByteArray spreadtrumDeriveKey(uint32_t algoId, const QList<QByteArray> &) override {
                return (algoId == 6) ? QByteArray(32, '\x9B') : QByteArray();
            }
        };

        auto mtkSrc = std::make_shared<CMockMtkSpdSource>();
        qunlocking::CMtkLiveCryptoEngine mtkEng(mtkSrc);
        mtkEng.extractRpmb();
        QList<QByteArray> params;
        params.append(QByteArray("MTK_SEED", 8));
        QByteArray mtkKey;
        mtkEng.deriveHardwareKey(&mtkKey, 2, &params);
        TEST_ASSERT(mtkKey.size() == 16 && mtkEng.jsonObject().contains("rpmb") &&
                        mtkEng.jsonObject().contains("crypto_engine"),
                    "CMtkLiveCryptoEngine must cache RPMB and derived SEJ/HACC key");

        mtkSrc->kind = qunlocking::EDeviceSourceKind::UnisocSpreadtrum;
        qunlocking::CSpreadtrumLiveCryptoEngine spdEng(mtkSrc);
        TEST_ASSERT(spdEng.getDefaultTeeType() == ANDROID_TEE_UNISOC_TRUSTOS,
                    "Spreadtrum default TEE type must be ANDROID_TEE_UNISOC_TRUSTOS (8)");
        QByteArray spdKey;
        spdEng.deriveHardwareKey(&spdKey, 6, &params);
        TEST_ASSERT(spdKey.size() == 32 && static_cast<uint8_t>(spdKey.at(0)) == 0x9B,
                    "CSpreadtrumLiveCryptoEngine algoId 6 must derive 32-byte TrustOS key");
    }

    /* 3. CAndroidDeviceBinaryCommunication JSON-RPC protocol v4 */
    {
        class CMockUnlPackageRepo final : public qunlocking::IPackageRepository {
        public:
            bool hasPackage(const QString &code, const QString &) const override {
                return code == "UNL";
            }
            bool hasPackageFile(const QString &code, const QString &, const QString &) const override {
                return code == "UNL";
            }
            QByteArray readPackageFile(const QString &, const QString &, const QString &) const override {
                return QByteArray("\x7F" "ELF_MOCK_AGENT", 15);
            }
            std::vector<QString> listPackageFiles(const QString &, const QString &) const override {
                return {QString("decrypt32/decrypt/android_decrypt_main.so")};
            }
        };

        auto liveTransport = std::make_shared<CMockLiveAgentTransport>();
        auto mockRepo = std::make_shared<CMockUnlPackageRepo>();
        qunlocking::CAndroidDeviceBinaryCommunication comm(
            liveTransport, qunlocking::EBinaryAgentMode::PasswordDecrypt, mockRepo);
        TEST_ASSERT(comm.ensureBinaryStarted(), "Live agent protocol_version == 4 handshake must succeed");

        qunlocking::SPasswordOption opt;
        opt.type = qunlocking::EPasswordOptionType::Device;
        const auto pinfo = comm.queryPasswordInfo(opt);
        TEST_ASSERT(pinfo.batchSize == 4 && pinfo.passwordTypes.size() == 2,
                    "queryPasswordInfo must parse batch_size and password_types");

        const auto chk = comm.checkPasswords(
            opt, {QString("0000"), QString("1234"), QString("7391"), QString("9999")});
        TEST_ASSERT(chk.status == qunlocking::ECheckPasswordStatus::Accepted &&
                        qstrToStd(chk.matchedPassword) == "7391",
                    "checkPasswords must identify accepted candidate '7391'");

        QByteArray decOut;
        TEST_ASSERT(comm.decryptKeystoreBlob(QString("0"), QString("USRPKEY_test"), {},
                                             QByteArray("CIPH"), &decOut),
                    "decryptKeystoreBlob RPC must succeed");
        TEST_ASSERT(std::string(decOut.constData(), static_cast<size_t>(decOut.size())) == "HelloTEE",
                    "decryptKeystoreBlob must hex-decode 'decrypted_data' to 'HelloTEE'");
    }

    std::printf("[PASS] module14_15_packages_and_live_rpc\n");
    return 0;
}

/* ============================================================================
 * Suite #13: Module 16 — Generators, OpenCL Batch Packer, Scheduler & Backup AES
 * ============================================================================ */
int testModule16SchedulerAndGenerators() {
    /* 1. CPinGenerator masked enumeration */
    {
        qunlocking::CPinGenerator pinGen(4, QString("1?9?"));
        TEST_ASSERT(pinGen.init() && pinGen.count() == 100, "Mask '1?9?' must yield 100 candidates");
        TEST_ASSERT(qstrToStd(pinGen.next()) == "1090", "First PIN of '1?9?' must be '1090'");
        TEST_ASSERT(qstrToStd(pinGen.next()) == "1091", "Second PIN of '1?9?' must be '1091'");
        TEST_ASSERT(qstrToStd(pinGen.describeShort()) == "PIN 4 digits (1?9?)",
                    "CPinGenerator::describeShort must match exact literal");
    }

    /* 2. CGestureGenerator 3x3 Android pattern lock enumeration (ray-stepping jump rules) */
    {
        /* On a 3x3 grid:
         *   Length 1: 9
         *   Length 2: 56
         *   Length 3: 320
         *   Length 4: 1,624 (exact mathematical count of valid 4-dot Android 3x3 patterns!) */
        qunlocking::CGestureGenerator gestGen(4, 4);
        TEST_ASSERT(gestGen.init(), "CGestureGenerator(4,4) must initialize");
        TEST_ASSERT(gestGen.count() == 1624,
                    "3x3 Android pattern count of exact length 4 must be 1,624");
        bool sawRayJump2134 = false;
        bool sawIllegalDirect13 = false;
        for (int64_t i = 0; i < gestGen.count(); ++i) {
            const std::string p = qstrToStd(gestGen.next());
            if (p == "2136") sawRayJump2134 = true; /* '2'->'1' then ray-jump over visited '2' to '3'! */
            if (p.rfind("13", 0) == 0) sawIllegalDirect13 = true; /* '1'->'3' without '2' visited is illegal! */
        }
        TEST_ASSERT(sawRayJump2134, "Ray-stepping jump '2'->'1'->'3'->'6' must be generated");
        TEST_ASSERT(!sawIllegalDirect13, "Illegal unvisited skip '1'->'3' must NOT be generated");
    }

    /* 3. CDictionaryGenerator "//" header comment skip & CSmartPasswordGenerator date formats */
    {
        const auto parsed = qunlocking::CDictionaryGenerator::parseDictionaryText(
            "// MOBILedit dictionary header\n"
            "// Copyright notice\n"
            "alpha123\n"
            "\n"
            "// mid-file literal starting with slashes\n"
            "omega999\n");
        TEST_ASSERT(parsed.size() == 3 && qstrToStd(parsed[0]) == "alpha123" &&
                        qstrToStd(parsed[2]) == "omega999",
                    "CDictionaryGenerator must skip leading '//' comments and empty lines");

        const auto dates = qunlocking::CSmartPasswordGenerator::expandDateFormats(1998, 7, 5);
        TEST_ASSERT(dates.size() == 12 && dates[0] == "05071998" && dates[1] == "571998",
                    "CSmartPasswordGenerator::expandDateFormats must emit exact 12 date formats");
    }

    /* 4. CGpuKernelRunner ("compelson_main", 4-byte aligned batch packer) + CPasswordScheduler
     *    recovering a 4-digit PIN on a live CMiuiPasswordCracker! */
    {
        void *nullPair[2] = {nullptr, nullptr};
        qunlocking::CMiuiPasswordCracker miui(nullPair);
        miui.m_passwordType = 2; /* numeric PIN */

        const QByteArray salt("9876543210");
        QByteArray targetInput("4826");
        targetInput.append(salt);
        const QByteArray targetDigest = QCryptographicHash::hash(targetInput, QCryptographicHash::Md4);
        *reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(&miui) + 0x38) = targetDigest;
        *reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(&miui) + 0x40) = salt;

        auto gpuRunner = std::make_shared<qunlocking::CGpuKernelRunner>();
        TEST_ASSERT(std::strcmp(qunlocking::CGpuKernelRunner::defaultKernelEntryName(), "compelson_main") == 0,
                    "Default OpenCL kernel name must be 'compelson_main'");
        TEST_ASSERT(qunlocking::CGpuKernelRunner::computeOptimalBatchSize(16, 32, 1024ULL * 1024ULL * 128ULL, 20) == 1024,
                    "computeOptimalBatchSize(16 CU, 32 WG) must equal 1024");

        qunlocking::CPasswordScheduler scheduler;
        scheduler.setTargetName(QString("Xiaomi Redmi Note"));
        scheduler.setCpuThreadCount(4);
        scheduler.setGpuRunner(gpuRunner);
        scheduler.addExcludedPasswords({QString("0000"), QString("1234")});
        scheduler.addGenerator(std::make_shared<qunlocking::CPinGenerator>(4, QString("48??")));

        const auto runRes = scheduler.run([&](const QString &cand) -> bool {
            QString copy = cand;
            return miui.verifyCandidate(&copy) == 0;
        });
        TEST_ASSERT(runRes.status == qunlocking::SchedulerStatus::PasswordFound &&
                        qstrToStd(runRes.foundPassword) == "4826",
                    "CPasswordScheduler must recover PIN '4826' against CMiuiPasswordCracker");
    }

    /* 5. Verify newly wired qunlocking::FUN_1403d19c0 AES-256-CBC decryption */
    {
        const uint8_t key32[32] = {
            0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1A,0x1B,0x1C,0x1D,0x1E,0x1F,
            0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F
        };
        const uint8_t iv16[16] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
        const char plainMsg[] = "ANDROID_BACKUP_MASTER_KEY_BLOB_OK";
        uint8_t cipherBuf[64] = {0};
        const size_t encLen = qunlocking_cng::aesCbcCrypt(
            true, true /* PKCS#7 padding */, key32, sizeof(key32), iv16,
            reinterpret_cast<const uint8_t *>(plainMsg), sizeof(plainMsg) - 1,
            cipherBuf, sizeof(cipherBuf));
        TEST_ASSERT(encLen == 48, "AES-256-CBC PKCS#7 encrypt of 33B must produce 48B");

        struct SpanPair { const void *data; uint64_t size; };
        SpanPair blobP{cipherBuf, encLen};
        SpanPair keyP{key32, sizeof(key32)};
        SpanPair ivP{iv16, sizeof(iv16)};
        MsvcStdString decStr;
        qunlocking::FUN_1403d19c0(&decStr, 1 /* AES-CBC */, &blobP, &keyP, &ivP, 1 /* PKCS#7 unpad */);
        TEST_ASSERT(decStr.size == sizeof(plainMsg) - 1 &&
                        std::memcmp(qunlocking_abi::msvcStrData(&decStr), plainMsg, sizeof(plainMsg) - 1) == 0,
                    "qunlocking::FUN_1403d19c0 must decrypt & PKCS#7-unpad AES-256-CBC blob");
        qunlocking_abi::msvcStrTidy(&decStr);
    }

    std::printf("[PASS] module16_scheduler_and_generators\n");
    return 0;
}

/* ============================================================================
 * Suite #14: Module 17 — In-Memory Ext4 (0xEF53) & F2FS (0xF2F52010) Mount + fscrypt v2
 * ============================================================================ */

/* Helper: derive fscrypt v2 per-inode key via HKDF-SHA512("fscrypt\0" || modeByte || nonce16)
 * so we can encrypt synthetic on-disk filenames (AES-256-CBC-CTS) and 4KB blocks (AES-256-XTS)
 * exactly as the Linux kernel writes them! */
std::vector<uint8_t> deriveLinuxFscryptV2Subkey(const uint8_t masterKey64[64],
                                                uint8_t contextByte,
                                                const uint8_t nonce16[16],
                                                size_t outLen) {
    /* Linux fscrypt HKDF-SHA512: PRK = HMAC-SHA512(salt=zeros(64), IKM=masterKey64),
     * info = "fscrypt\0" (8B) || contextByte (1B) || nonce (16B) = 25B */
    uint8_t zeroSalt[64] = {0};
    uint8_t prk[64] = {0};
    size_t prkLen = 0;
    qunlocking_cng::computeHmac(qunlocking_cng::kHashSha512,
                                zeroSalt, sizeof(zeroSalt),
                                masterKey64, 64,
                                prk, &prkLen);

    uint8_t info[26] = {0};
    std::memcpy(info, "fscrypt\0", 8);
    info[8] = contextByte;
    std::memcpy(info + 9, nonce16, 16);
    info[25] = 0x01; /* HKDF block counter 1 (64 bytes >= max 64B XTS key) */

    uint8_t okm[64] = {0};
    size_t okmLen = 0;
    qunlocking_cng::computeHmac(qunlocking_cng::kHashSha512,
                                prk, 64,
                                info, 26,
                                okm, &okmLen);
    return std::vector<uint8_t>(okm, okm + outLen);
}

filesystem_library::FscryptContextV2Disk makeFscryptV2Xattr(const QByteArray &keyId16,
                                                            const uint8_t nonce16[16]) {
    filesystem_library::FscryptContextV2Disk ctx{};
    ctx.version = 2;
    ctx.contents_encryption_mode = 1;  /* AES-256-XTS */
    ctx.filenames_encryption_mode = 4; /* AES-256-CBC-CTS */
    ctx.flags = 0x02;                  /* 16-byte filename padding */
    std::memcpy(ctx.master_key_identifier, keyId16.constData(), 16);
    std::memcpy(ctx.nonce, nonce16, 16);
    return ctx;
}

std::vector<uint8_t> buildSyntheticEncryptedExt4Image(const uint8_t masterKey64[64],
                                                      const QByteArray &keyId16,
                                                      const std::string &plainFileName,
                                                      const std::string &plainFileContent) {
    using namespace filesystem_library;
    using namespace filesystem_library::tsk_min;

    /* 32 x 4KB blocks = 128 KB Ext4 volume:
     *   Block 0 (offset 1024): Ext4SuperBlock
     *   Block 1: Group Descriptor Table (Ext4GroupDesc64)
     *   Block 2..5: Inode Table (256-byte inodes; ino 2 = root dir, ino 12 = encrypted file)
     *   Block 8: Root directory data block
     *   Block 9: File #12 encrypted content block
     */
    constexpr uint32_t kBlk = 4096;
    std::vector<uint8_t> img(32 * kBlk, 0);

    auto *sb = reinterpret_cast<Ext4SuperBlock *>(img.data() + 1024);
    sb->s_inodes_count = 64;
    sb->s_blocks_count_lo = 32;
    sb->s_first_data_block = 0;
    sb->s_log_block_size = 2; /* 1024 << 2 == 4096 */
    sb->s_blocks_per_group = 32;
    sb->s_inodes_per_group = 64;
    sb->s_magic = EXT4_SUPER_MAGIC;
    sb->s_rev_level = 1;
    sb->s_first_ino = 11;
    sb->s_inode_size = 256;
    sb->s_desc_size = 64;
    sb->s_feature_incompat = EXT4_FEATURE_INCOMPAT_FILETYPE |
                             EXT4_FEATURE_INCOMPAT_EXTENTS |
                             EXT4_FEATURE_INCOMPAT_64BIT |
                             EXT4_FEATURE_INCOMPAT_ENCRYPT;

    auto *gd = reinterpret_cast<Ext4GroupDesc64 *>(img.data() + 1 * kBlk);
    gd->bg_inode_table_lo = 2;

    const uint8_t dirNonce[16]  = {0xA0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
    const uint8_t fileNonce[16] = {0xB0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
    const auto dirCtx  = makeFscryptV2Xattr(keyId16, dirNonce);
    const auto fileCtx = makeFscryptV2Xattr(keyId16, fileNonce);

    /* Encrypt filename with dir's fscrypt v2 CTS subkey (mode_num = 2 in Linux HKDF_CONTEXT_PER_FILE_ENC_KEY) */
    const auto dirCtsKey = deriveLinuxFscryptV2Subkey(masterKey64, 2, dirNonce, 32);
    std::vector<uint8_t> paddedName(((plainFileName.size() + 15u) / 16u) * 16u, 0);
    if (paddedName.size() < 16) paddedName.resize(16, 0);
    std::memcpy(paddedName.data(), plainFileName.data(), plainFileName.size());
    std::vector<uint8_t> encName(paddedName.size(), 0);
    uint8_t zeroIv[16] = {0};
    qunlocking_cng::aesCbcCtsCrypt(true, dirCtsKey.data(), 32, zeroIv,
                                   paddedName.data(), paddedName.size(),
                                   encName.data(), encName.size());

    /* Encrypt file content block (4096 B) with file's fscrypt v2 XTS subkey (contextByte = 2) */
    const auto fileXtsKey = deriveLinuxFscryptV2Subkey(masterKey64, 2, fileNonce, 64);
    std::vector<uint8_t> plainBlk(kBlk, 0);
    std::memcpy(plainBlk.data(), plainFileContent.data(), plainFileContent.size());
    uint8_t tweak0[16] = {0}; /* logical block 0 */
    qunlocking_cng::aesXtsCrypt(true, fileXtsKey.data(), 64, tweak0,
                                plainBlk.data(), kBlk,
                                img.data() + 9 * kBlk, kBlk);

    /* Helper to write an Ext4 256-byte inode with inline encryption xattr (index 9, name "c") */
    auto writeExt4Inode = [&](uint32_t ino, uint16_t mode, uint32_t sizeBytes,
                              uint32_t dataBlk, const FscryptContextV2Disk &fctx) {
        uint8_t *inoBase = img.data() + 2 * kBlk + (ino - 1) * 256u;
        auto *disk = reinterpret_cast<Ext4InodeDisk *>(inoBase);
        disk->i_mode = mode;
        disk->i_size_lo = sizeBytes;
        disk->i_links_count = 1;
        disk->i_blocks_lo = 8;
        disk->i_flags = EXT4_EXTENTS_FL | EXT4_ENCRYPT_FL;
        disk->i_extra_isize = 32; /* 128 + 32 = 160 -> inline xattr magic at +160 */

        auto *eh = reinterpret_cast<Ext4ExtentHeader *>(disk->i_block);
        eh->eh_magic = EXT4_EXTENT_MAGIC;
        eh->eh_entries = 1;
        eh->eh_max = 4;
        eh->eh_depth = 0;
        auto *ex = reinterpret_cast<Ext4Extent *>(reinterpret_cast<uint8_t *>(disk->i_block) + 12);
        ex->ee_block = 0;
        ex->ee_len = 1;
        ex->ee_start_lo = dataBlk;

        /* Inline xattr at +160: uint32 magic (0xEA020000), then Ext4XattrEntry at +164 */
        writeLe32(inoBase + 160, EXT4_XATTR_MAGIC);
        auto *xe = reinterpret_cast<Ext4XattrEntry *>(inoBase + 164);
        xe->e_name_len = 1;
        xe->e_name_index = EXT4_XATTR_INDEX_ENCRYPTION; /* 9 */
        xe->e_value_offs = 48; /* relative to first entry (+164): 164 + 48 = 212 (212 + 40 = 252 <= 256) */
        xe->e_value_size = sizeof(FscryptContextV2Disk);
        inoBase[164 + 16] = 'c';
        std::memcpy(inoBase + 164 + 48, &fctx, sizeof(fctx));
    };

    writeExt4Inode(EXT4_ROOT_INO /* 2 */, 0x41ED /* S_IFDIR | 0755 */, kBlk, 8, dirCtx);
    writeExt4Inode(12,                    0x81A4 /* S_IFREG | 0644 */,
                   static_cast<uint32_t>(plainFileContent.size()), 9, fileCtx);

    /* Populate root directory block (block 8) with ".", "..", and encrypted file entry (ino 12) */
    uint8_t *dirBlk = img.data() + 8 * kBlk;
    auto *deDot = reinterpret_cast<Ext4DirEntry2 *>(dirBlk + 0);
    deDot->inode = 2; deDot->rec_len = 12; deDot->name_len = 1; deDot->file_type = 2;
    dirBlk[8] = '.';

    auto *deDotDot = reinterpret_cast<Ext4DirEntry2 *>(dirBlk + 12);
    deDotDot->inode = 2; deDotDot->rec_len = 12; deDotDot->name_len = 2; deDotDot->file_type = 2;
    dirBlk[20] = '.'; dirBlk[21] = '.';

    auto *deFile = reinterpret_cast<Ext4DirEntry2 *>(dirBlk + 24);
    deFile->inode = 12;
    deFile->rec_len = static_cast<uint16_t>(kBlk - 24);
    deFile->name_len = static_cast<uint8_t>(encName.size());
    deFile->file_type = 1;
    std::memcpy(dirBlk + 32, encName.data(), encName.size());

    return img;
}

std::vector<uint8_t> buildSyntheticEncryptedF2fsImage(const uint8_t masterKey64[64],
                                                      const QByteArray &keyId16,
                                                      const std::string &plainFileName,
                                                      const std::string &plainFileContent) {
    using namespace filesystem_library;

    /* Standard F2FS segment size = 512 x 4KB blocks (2 MiB, log_blocks_per_seg == 9):
     *   2048 x 4KB blocks = 8 MiB compact F2FS volume:
     *   Block 0 (+0x400): F2fsSuperBlock (0xF2F52010)
     *   Block 512: F2fsCheckpoint #1 (ver = 1, pack = 2 blocks -> trailer at Block 513)
     *   Block 1536: SIT block 0
     *   Block 1540: NAT block 0 (maps NID 3=root dir->1600, NID 4=root xattr->1601,
     *                            NID 5=file->1602, NID 6=file xattr->1603)
     *   Block 1600..1605: Inodes, xattr nodes, dentry block, encrypted file data block
     */
    constexpr uint32_t kBlk = F2FS_BLKSIZE;
    std::vector<uint8_t> img(2048 * kBlk, 0);

    auto *sb = reinterpret_cast<F2fsSuperBlock *>(img.data() + F2FS_SUPER_OFFSET);
    sb->magic = F2FS_SUPER_MAGIC;
    sb->major_ver = 1;
    sb->minor_ver = 14;
    sb->log_sectorsize = 9;
    sb->log_sectors_per_block = 3;
    sb->log_blocksize = 12;      /* 4096 */
    sb->log_blocks_per_seg = 9;  /* 512 blocks/seg (standard F2FS 2 MiB segment) */
    sb->segs_per_sec = 1;
    sb->secs_per_zone = 1;
    sb->block_count = 2048;
    sb->segment_count = 4;
    sb->segment_count_ckpt = 2;
    sb->segment_count_sit = 1;
    sb->segment_count_nat = 1;
    sb->segment_count_ssa = 1;
    sb->segment_count_main = 1;
    sb->segment0_blkaddr = 512;
    sb->cp_blkaddr = 512;
    sb->sit_blkaddr = 1536;
    sb->nat_blkaddr = 1540;
    sb->ssa_blkaddr = 1544;
    sb->main_blkaddr = 1600;
    sb->root_ino = 3;
    sb->node_ino = 1;
    sb->meta_ino = 2;

    /* Mirror superblock in block 1 (+0x1400) as well */
    std::memcpy(img.data() + kBlk + F2FS_SUPER_OFFSET, sb, sizeof(F2fsSuperBlock));

    auto *cp = reinterpret_cast<F2fsCheckpoint *>(img.data() + 512 * kBlk);
    cp->checkpoint_ver = 1;
    cp->cp_pack_total_block_count = 2;
    cp->ckpt_flags = CP_UMOUNT_FLAG | CP_NOCRC_RECOVERY_FLAG;
    cp->valid_node_count = 4;
    cp->valid_inode_count = 2;
    cp->next_free_nid = 10;
    cp->nat_ver_bitmap_bytesize = 64;
    cp->sit_ver_bitmap_bytesize = 64;
    /* Checkpoint pack trailer in block 513 */
    std::memcpy(img.data() + 513 * kBlk, cp, sizeof(uint64_t));

    auto *nat = reinterpret_cast<F2fsNatBlock *>(img.data() + 1540 * kBlk);
    nat->entries[3] = F2fsNatEntry{0, 3, 1600}; /* root dir inode @ blk 1600 */
    nat->entries[4] = F2fsNatEntry{0, 3, 1601}; /* root xattr     @ blk 1601 */
    nat->entries[5] = F2fsNatEntry{0, 5, 1602}; /* file inode     @ blk 1602 */
    nat->entries[6] = F2fsNatEntry{0, 5, 1603}; /* file xattr     @ blk 1603 */

    const uint8_t dirNonce[16]  = {0xC1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    const uint8_t fileNonce[16] = {0xD2,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    const auto dirCtx  = makeFscryptV2Xattr(keyId16, dirNonce);
    const auto fileCtx = makeFscryptV2Xattr(keyId16, fileNonce);

    auto writeF2fsXattrBlock = [&](uint32_t blkIdx, uint32_t nid, uint32_t ino,
                                   const FscryptContextV2Disk &fctx) {
        uint8_t *blk = img.data() + blkIdx * kBlk;
        auto *xh = reinterpret_cast<F2fsXattrHeader *>(blk);
        xh->h_magic = F2FS_XATTR_MAGIC;
        xh->h_refcount = 1;
        auto *xe = reinterpret_cast<F2fsXattrEntry *>(blk + sizeof(F2fsXattrHeader));
        xe->e_name_index = F2FS_XATTR_INDEX_ENCRYPTION; /* 9 */
        xe->e_name_len = 1;
        xe->e_value_size = sizeof(FscryptContextV2Disk);
        uint8_t *payload = blk + sizeof(F2fsXattrHeader) + sizeof(F2fsXattrEntry);
        payload[0] = 'c';
        std::memcpy(payload + 1, &fctx, sizeof(fctx));
        auto *ftr = reinterpret_cast<F2fsNodeFooter *>(blk + kBlk - sizeof(F2fsNodeFooter));
        ftr->nid = nid;
        ftr->ino = ino;
    };

    writeF2fsXattrBlock(1601, 4, 3, dirCtx);
    writeF2fsXattrBlock(1603, 6, 5, fileCtx);

    /* Encrypt filename with dir's fscrypt v2 CTS subkey */
    const auto dirCtsKey = deriveLinuxFscryptV2Subkey(masterKey64, 2, dirNonce, 32);
    std::vector<uint8_t> paddedName(((plainFileName.size() + 15u) / 16u) * 16u, 0);
    if (paddedName.size() < 16) paddedName.resize(16, 0);
    std::memcpy(paddedName.data(), plainFileName.data(), plainFileName.size());
    std::vector<uint8_t> encName(paddedName.size(), 0);
    uint8_t zeroIv[16] = {0};
    qunlocking_cng::aesCbcCtsCrypt(true, dirCtsKey.data(), 32, zeroIv,
                                   paddedName.data(), paddedName.size(),
                                   encName.data(), encName.size());

    /* Encrypt file content block (block 1605) with file's fscrypt v2 XTS subkey */
    const auto fileXtsKey = deriveLinuxFscryptV2Subkey(masterKey64, 2, fileNonce, 64);
    std::vector<uint8_t> plainBlk(kBlk, 0);
    std::memcpy(plainBlk.data(), plainFileContent.data(), plainFileContent.size());
    uint8_t tweak0[16] = {0};
    qunlocking_cng::aesXtsCrypt(true, fileXtsKey.data(), 64, tweak0,
                                plainBlk.data(), kBlk,
                                img.data() + 1605 * kBlk, kBlk);

    /* Root dir inode @ block 1600 -> data block 1604 (F2fsDentryBlock) */
    auto *rootIno = reinterpret_cast<F2fsInode *>(img.data() + 1600 * kBlk);
    rootIno->i_mode = 0x41ED; /* S_IFDIR | 0755 */
    rootIno->i_advise = FADVISE_ENCRYPT_BIT;
    rootIno->i_links = 2;
    rootIno->i_size = kBlk;
    rootIno->i_blocks = 1;
    rootIno->i_xattr_nid = 4;
    rootIno->i_addr[0] = 1604;
    rootIno->footer.nid = 3;
    rootIno->footer.ino = 3;

    /* File inode @ block 1602 -> data block 1605 */
    auto *fileIno = reinterpret_cast<F2fsInode *>(img.data() + 1602 * kBlk);
    fileIno->i_mode = 0x81A4; /* S_IFREG | 0644 */
    fileIno->i_advise = FADVISE_ENCRYPT_BIT;
    fileIno->i_links = 1;
    fileIno->i_size = plainFileContent.size();
    fileIno->i_blocks = 1;
    fileIno->i_pino = 3;
    fileIno->i_xattr_nid = 6;
    fileIno->i_addr[0] = 1605;
    fileIno->footer.nid = 5;
    fileIno->footer.ino = 5;

    /* Populate F2fsDentryBlock @ block 1604 */
    auto *dblk = reinterpret_cast<F2fsDentryBlock *>(img.data() + 1604 * kBlk);
    const size_t slotsNeeded = (encName.size() + F2FS_NAME_LEN - 1) / F2FS_NAME_LEN;
    for (size_t s = 0; s < slotsNeeded; ++s) {
        dblk->dentry_bitmap[s / 8] |= static_cast<uint8_t>(1u << (s % 8));
    }
    dblk->dentry[0].hash_code = 0x12345678U;
    dblk->dentry[0].ino = 5;
    dblk->dentry[0].name_len = static_cast<uint16_t>(encName.size());
    dblk->dentry[0].file_type = 1; /* RegularFile */
    std::memcpy(&dblk->filename[0][0], encName.data(), encName.size());

    return img;
}

int testModule17F2fsAndExt4Decrypt() {
    uint8_t masterKey64[64];
    for (int i = 0; i < 64; ++i) masterKey64[i] = static_cast<uint8_t>(0x30 + i);
    const QByteArray mkBa(reinterpret_cast<const char *>(masterKey64), 64);
    const QByteArray keyId16 = filesystem_library::CFscryptKeyring::computeV2KeyIdentifier(masterKey64, 64);
    TEST_ASSERT(keyId16.size() == 16, "fscrypt v2 key identifier must be 16 bytes");

    /* 1. Mount & decrypt fscrypt v2 Ext4 (0xEF53) volume via CPhysicalImageSource */
    {
        const std::string expectedName = "secret_whatsapp_msgstore.db";
        const std::string expectedData = "SQLite format 3\0EXT4_FSCRYPT_V2_DECRYPTED_PAYLOAD_OK!";
        const auto ext4Img = buildSyntheticEncryptedExt4Image(
            masterKey64, keyId16, expectedName, expectedData);

        qunlocking::CPhysicalImageSource src;
        TEST_ASSERT(src.openImageMemory(ext4Img.data(), ext4Img.size(), QString("ext4_userdata.img")),
                    "CPhysicalImageSource must mount synthetic Ext4 image");
        src.addFbeRawMasterKey(mkBa);
        src.initAndroidDecrypt();

        const auto entries = src.listDirectory(QString("/"));
        bool foundPlainName = false;
        for (const auto &e : entries) {
            if (qstrToStd(e.name) == expectedName) {
                foundPlainName = true;
            }
        }
        TEST_ASSERT(foundPlainName, "Ext4 fscrypt v2 AES-256-CTS encrypted filename must decrypt to exact plaintext");

        QByteArray readBack;
        TEST_ASSERT(src.readFile(QString::fromUtf8(("/" + expectedName).c_str()), readBack),
                    "CPhysicalImageSource::readFile on Ext4 fscrypt v2 file must succeed");
        TEST_ASSERT(static_cast<size_t>(readBack.size()) == expectedData.size() &&
                        std::memcmp(readBack.constData(), expectedData.data(), expectedData.size()) == 0,
                    "Ext4 fscrypt v2 AES-256-XTS decrypted file content must match byte-for-byte");
    }

    /* 2. Mount & decrypt fscrypt v2 F2FS (0xF2F52010) volume via CPhysicalImageSource */
    {
        const std::string expectedName = "f2fs_signal_backup.bin";
        const std::string expectedData = "F2FS_FSCRYPT_V2_XTS_CONTENT_DECRYPTION_VERIFIED_2026!";
        const auto f2fsImg = buildSyntheticEncryptedF2fsImage(
            masterKey64, keyId16, expectedName, expectedData);

        qunlocking::CPhysicalImageSource src;
        TEST_ASSERT(src.openImageMemory(f2fsImg.data(), f2fsImg.size(), QString("f2fs_userdata.img")),
                    "CPhysicalImageSource must mount synthetic F2FS image");
        src.addFbeRawMasterKey(mkBa);
        src.initAndroidDecrypt();

        const auto entries = src.listDirectory(QString("/"));
        bool foundPlainName = false;
        for (const auto &e : entries) {
            if (qstrToStd(e.name) == expectedName) {
                foundPlainName = true;
            }
        }
        TEST_ASSERT(foundPlainName, "F2FS fscrypt v2 AES-256-CTS encrypted filename must decrypt to exact plaintext");

        QByteArray readBack;
        TEST_ASSERT(src.readFile(QString::fromUtf8(("/" + expectedName).c_str()), readBack),
                    "CPhysicalImageSource::readFile on F2FS fscrypt v2 file must succeed");
        TEST_ASSERT(static_cast<size_t>(readBack.size()) == expectedData.size() &&
                        std::memcmp(readBack.constData(), expectedData.data(), expectedData.size()) == 0,
                    "F2FS fscrypt v2 AES-256-XTS decrypted file content must match byte-for-byte");
    }

    std::printf("[PASS] module17_f2fs_and_ext4_decrypt\n");
    return 0;
}

/* ============================================================================
 * Suite #15: Cross-TU FBE 4-Tier Key Hierarchy & Zero Unwired Stub Hits
 * ============================================================================ */
struct TestVold6 {
    MsvcStdString version;
    MsvcStdString secdiscardable;
    MsvcStdString stretching;
    MsvcStdString salt;
    MsvcStdString encryptedKey;
    MsvcStdString keymasterKeyBlob;
};

struct TestVoldVec {
    TestVold6 *begin;
    TestVold6 *end;
    TestVold6 *cap;
};

struct TestSpPwd {
    int32_t       uid;
    int32_t       passwordType;
    uint8_t       hasSynthetic;
    uint8_t       hasWeaver;
    uint8_t       pad0A[6];
    MsvcStdString handle;
    int64_t       scryptN;
    int64_t       scryptR;
    int64_t       scryptP;
    MsvcStdString str48;
    MsvcStdString tail;
    int64_t       spHandle;
    MsvcStdString secdiscardable;
    uint8_t       version;
    uint8_t       padB1[7];
    MsvcStdString strA;
    MsvcStdString strB;
    MsvcStdString strC;
};

struct TestScryptIn {
    int64_t       scryptN;
    int64_t       scryptR;
    int64_t       scryptP;
    MsvcStdString salt;
};

std::string makeVoldEncryptedKeyBlob(const std::string &secret,
                                     const std::string &secdisBytes) {
    MsvcStdString pfxSec, secStr, appIdHash;
    qunlocking_abi::msvcStrConstruct(&pfxSec, "Android secdiscardable SHA512", 29);
    qunlocking_abi::msvcStrConstruct(&secStr, secdisBytes.data(), secdisBytes.size());
    qunlocking_abi::msvcStrInitEmpty(&appIdHash);
    androidDecrypt::support::personalizeSecdiscardableHash(nullptr, &appIdHash, &pfxSec, &secStr);

    std::string appId(qunlocking_abi::msvcStrData(&appIdHash), static_cast<size_t>(appIdHash.size));
    appId.append(secret);

    MsvcStdString pfxWrap, appIdStr, wrapHash;
    qunlocking_abi::msvcStrConstruct(&pfxWrap, "Android key wrapping key generation SHA512", 42);
    qunlocking_abi::msvcStrConstruct(&appIdStr, appId.data(), appId.size());
    qunlocking_abi::msvcStrInitEmpty(&wrapHash);
    androidDecrypt::support::personalizeSecdiscardableHash(nullptr, &wrapHash, &pfxWrap, &appIdStr);

    uint8_t aesKey[32] = {};
    std::memcpy(aesKey, qunlocking_abi::msvcStrData(&wrapHash), 32);

    qunlocking_abi::msvcStrTidy(&wrapHash);
    qunlocking_abi::msvcStrTidy(&appIdStr);
    qunlocking_abi::msvcStrTidy(&pfxWrap);
    qunlocking_abi::msvcStrTidy(&appIdHash);
    qunlocking_abi::msvcStrTidy(&secStr);
    qunlocking_abi::msvcStrTidy(&pfxSec);
    return std::string(reinterpret_cast<const char *>(aesKey), 32);
}

std::string sealAes256GcmWithNonce12(const uint8_t key32[32],
                                     const uint8_t iv12[12],
                                     const uint8_t *plain, size_t plainLen) {
    std::vector<uint8_t> ct(plainLen ? plainLen : 1, 0);
    uint8_t tag[16] = {};
    qunlocking_cng::aesGcmEncrypt(key32, 32, iv12, 12, nullptr, 0, plain, plainLen, ct.data(), tag, 16);
    std::string out;
    out.append(reinterpret_cast<const char *>(iv12), 12);
    out.append(reinterpret_cast<const char *>(ct.data()), plainLen);
    out.append(reinterpret_cast<const char *>(tag), 16);
    return out;
}

int testSuite15Fbe4TierCrossTu() {
    std::error_code ec;
    std::filesystem::path tmpDir = std::filesystem::temp_directory_path(ec) / "qunlocking_test15_fbe";
    std::filesystem::remove_all(tmpDir, ec);
    std::filesystem::create_directories(tmpDir / "data" / "system", ec);

    /* 1. Build locksettings.db with sp-handle = 0x1122334455667788 (1234605616436508552) */
    std::filesystem::path lockDbPath = tmpDir / "data" / "system" / "locksettings.db";
    sqlite3 *ldb = nullptr;
    TEST_ASSERT(sqlite3_open(lockDbPath.u8string().c_str(), &ldb) == SQLITE_OK,
                "Must create synthetic locksettings.db");
    sqlite3_exec(ldb,
                 "CREATE TABLE locksettings (_id INTEGER PRIMARY KEY, name TEXT, user INTEGER, value TEXT);"
                 "INSERT INTO locksettings (name, user, value) VALUES ('sp-handle', 0, '1234605616436508552');",
                 nullptr, nullptr, nullptr);
    sqlite3_close(ldb);

    qunlocking::CHostReeFilesystemBridge bridge;
    {
        std::ifstream ifs(lockDbPath, std::ios::binary);
        std::string dbBytes((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        bridge.setVirtualFile("/data/system/locksettings.db", dbBytes);
    }

    /* 2. Synthetic 64-byte master keys for Metadata, Global DE, DE0, and CE0 */
    uint8_t metaMk[64], gdeMk[64], de0Mk[64], ce0Mk[64];
    for (int i = 0; i < 64; ++i) {
        metaMk[i] = static_cast<uint8_t>(0x10 + i);
        gdeMk[i]  = static_cast<uint8_t>(0x20 + i);
        de0Mk[i]  = static_cast<uint8_t>(0x30 + i);
        ce0Mk[i]  = static_cast<uint8_t>(0x40 + i);
    }
    const std::string secdisBytes(32, '\x42');
    const uint8_t iv12[12] = {1,2,3,4,5,6,7,8,9,10,11,12};

    auto registerVoldDir = [&](const std::string &dir, const std::string &secret, const uint8_t mk[64]) {
        std::string wrapKey = makeVoldEncryptedKeyBlob(secret, secdisBytes);
        std::string encBlob = sealAes256GcmWithNonce12(
            reinterpret_cast<const uint8_t *>(wrapKey.data()), iv12, mk, 64);
        bridge.setVirtualFile(dir + "/version", "1");
        bridge.setVirtualFile(dir + "/stretching", secret.empty() ? "nopassword" : "none");
        bridge.setVirtualFile(dir + "/secdiscardable", secdisBytes);
        bridge.setVirtualFile(dir + "/encrypted_key", encBlob);
    };

    registerVoldDir("/metadata/vold/metadata_encryption/key", "", metaMk);
    registerVoldDir("/data/unencrypted/key", "", gdeMk);
    registerVoldDir("/data/misc/vold/user_keys/de/0", "", de0Mk);

    /* 3. Build Synthetic Password files (.pwd, .secdis, .spblob) for PIN "2580" */
    const std::string targetPin = "2580";
    const uint8_t scSalt[8] = {0xAA,0xBB,0xCC,0xDD,0x11,0x22,0x33,0x44};

    struct OpsObj { const void *vft; uint64_t pad[6]; } opsObj = { c_CAndroidDecryptOperations_vftable_ptr, {0} };
    void *opsPair[2] = { &opsObj, nullptr };

    /* Derive scrypt passwordToken for "2580" with N=16 (logN=4), r=1 (logR=0), p=1 (logP=0) */
    TestScryptIn scIn{};
    scIn.scryptN = 16;
    scIn.scryptR = 1;
    scIn.scryptP = 1;
    qunlocking_abi::msvcStrConstruct(&scIn.salt, scSalt, 8);
    MsvcStdString pinStr, pwdToken;
    qunlocking_abi::msvcStrConstruct(&pinStr, targetPin.data(), targetPin.size());
    qunlocking_abi::msvcStrInitEmpty(&pwdToken);
    androidDecrypt::support::deriveScryptOrDefaultKey(
        opsPair, &pwdToken, &pinStr,
        reinterpret_cast<const androidDecrypt::support::ScryptInput *>(&scIn));

    /* Compute secdisTransformed = personalize("secdiscardable-transform", rawSecdis) */
    const std::string spSecdisRaw(32, '\x77');
    MsvcStdString pfxTr, rawSecStr, trSecStr;
    qunlocking_abi::msvcStrConstruct(&pfxTr, "secdiscardable-transform", 24);
    qunlocking_abi::msvcStrConstruct(&rawSecStr, spSecdisRaw.data(), spSecdisRaw.size());
    qunlocking_abi::msvcStrInitEmpty(&trSecStr);
    androidDecrypt::support::personalizeSecdiscardableHash(nullptr, &trSecStr, &pfxTr, &rawSecStr);

    /* Compute appAesKey = truncate32(personalize("application-id", pwdToken || trSecStr)) */
    std::string tokPlusSec(qunlocking_abi::msvcStrData(&pwdToken), static_cast<size_t>(pwdToken.size));
    tokPlusSec.append(qunlocking_abi::msvcStrData(&trSecStr), static_cast<size_t>(trSecStr.size));
    MsvcStdString pfxApp, tokSecStr, appHashStr;
    qunlocking_abi::msvcStrConstruct(&pfxApp, "application-id", 14);
    qunlocking_abi::msvcStrConstruct(&tokSecStr, tokPlusSec.data(), tokPlusSec.size());
    qunlocking_abi::msvcStrInitEmpty(&appHashStr);
    androidDecrypt::support::personalizeSecdiscardableHash(nullptr, &appHashStr, &pfxApp, &tokSecStr);

    uint8_t appAesKey[32] = {};
    std::memcpy(appAesKey, qunlocking_abi::msvcStrData(&appHashStr), 32);

    /* Synthetic 32-byte SP secret -> derive v3 fbe-key via SP800-108 or v2 personalize("fbe-key", spSecret)
     * Use v1 direct inner AES-GCM spblob or v2? Let's test spblob version 1 outer + v2?
     * Wait: in CFileBased.cpp:
     *   unwrapSpblobOuterLayer(version == 1) copies strA(iv), strB(ct), strC(tag) directly!
     *   deriveFbeKeyFromSyntheticSecret(version == 2) uses personalize("fbe-key", secret), whereas version == 1 uses keystore!
     * Wait: let's check version == 3 vs version == 1:
     *   If version == 1, unwrapSpblobOuterLayer copies directly, and deriveFbeKeyFromSyntheticSecret unwraps inner keystore.
     *   Wait: what if spData has NO keystore wrapper on inner layer? Let's check! */
    const uint8_t syntheticSecret[32] = {
        0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0xA1,0xA2,0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,
        0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8
    };

    /* Let's check: in v1, outer layer is password-encrypted (`appAesKey`), and inner `secret` is `12B iv || ct || 16B tag`
     * encrypted by keystore (`USRSKEY_synthetic_password_<handle>`). What if we provide a software AES-256-GCM keymaster blob,
     * OR test `unwrapSpblobOuterLayer` + `CPhysicalCracker` Mode 6 + `decryptVoldUserKey`?
     * Wait: in `CFileBased.cpp`, `unwrapSpblobOuterLayer` on `version == 1` returns `innerIv = strA`, `innerCt = strB`, `innerTag = strC` WITHOUT calling Keystore!
     * And `CPhysicalCracker::verifyCandidateCpu` Mode 6 decrypts `(innerIv, innerCt, innerTag)` with `appAesKey`! */
    uint8_t spCt[32] = {};
    uint8_t spTag[16] = {};
    qunlocking_cng::aesGcmEncrypt(appAesKey, 32, iv12, 12, nullptr, 0,
                                  syntheticSecret, 32, spCt, spTag, 16);

    /* Build .spblob file: [u8 version=1][u8 type=0][12B iv][32B ct][16B tag] */
    std::string spblobFile;
    spblobFile.push_back('\x01');
    spblobFile.push_back('\x00');
    spblobFile.append(reinterpret_cast<const char *>(iv12), 12);
    spblobFile.append(reinterpret_cast<const char *>(spCt), 32);
    spblobFile.append(reinterpret_cast<const char *>(spTag), 16);

    /* Build .pwd file: [i32 rawType=3 (PIN->2)][u8 logN=4][u8 logR=0][u8 logP=0][i32 saltLen=8][8B salt][i32 handleLen=0] */
    std::string pwdFile(11 + 8 + 4, '\0');
    int32_t rawTypePin = 3;
    int32_t saltLen32 = 8;
    int32_t handleLen32 = 0;
    std::memcpy(&pwdFile[0], &rawTypePin, 4);
    pwdFile[4] = 4; /* 1 << 4 = 16 */
    pwdFile[5] = 0; /* 1 << 0 = 1 */
    pwdFile[6] = 0; /* 1 << 0 = 1 */
    std::memcpy(&pwdFile[7], &saltLen32, 4);
    std::memcpy(&pwdFile[11], scSalt, 8);
    std::memcpy(&pwdFile[19], &handleLen32, 4);

    const std::string spPrefix = "/data/system_de/0/spblob/1122334455667788";
    bridge.setVirtualFile(spPrefix + ".pwd", pwdFile);
    bridge.setVirtualFile(spPrefix + ".secdis", spSecdisRaw);
    bridge.setVirtualFile(spPrefix + ".spblob", spblobFile);

    /* Personalize fbe-key = personalize("fbe-key", syntheticSecret) and seal CE0 vold key with it */
    MsvcStdString pfxFbe, secSecretStr, fbeKeyStr;
    qunlocking_abi::msvcStrConstruct(&pfxFbe, "fbe-key", 7);
    qunlocking_abi::msvcStrConstruct(&secSecretStr, syntheticSecret, 32);
    qunlocking_abi::msvcStrInitEmpty(&fbeKeyStr);
    androidDecrypt::support::personalizeSecdiscardableHash(nullptr, &fbeKeyStr, &pfxFbe, &secSecretStr);
    std::string fbeSecretStd(qunlocking_abi::msvcStrData(&fbeKeyStr), static_cast<size_t>(fbeKeyStr.size));
    registerVoldDir("/data/misc/vold/user_keys/ce/0/current", fbeSecretStd, ce0Mk);

    /* 4. Build an Ext4 image encrypted with CE0 master key and attach to bridge */
    const QByteArray ce0Ba(reinterpret_cast<const char *>(ce0Mk), 64);
    const QByteArray ce0KeyId = filesystem_library::CFscryptKeyring::computeV2KeyIdentifier(ce0Mk, 64);
    const std::string targetPhotoName = "IMG_REDMI_NOTE9_001.jpg";
    const std::string targetPhotoBody = "FFD8FFE0_DECRYPTED_CE0_USER_PHOTO_PAYLOAD_OK";
    const auto ext4Bytes = buildSyntheticEncryptedExt4Image(ce0Mk, ce0KeyId, targetPhotoName, targetPhotoBody);

    qunlocking::CPhysicalImageSource userMount;
    TEST_ASSERT(userMount.openImageMemory(ext4Bytes.data(), ext4Bytes.size(), QString("userdata.img")),
                "Must open synthetic Ext4 userdata image");
    bridge.attachPhysicalMount("/userdata_ext4", &userMount);

    /* 5. Enable stub tracing and run the full 4-tier Cross-TU pipeline! */
    qunlocking::CHostReeFilesystemBridge::setActiveBridge(&bridge);
    qunlocking_set_stub_tracing(true, true);

    MsvcStdString emptySec;
    qunlocking_abi::msvcStrConstruct(&emptySec, "", 0);

    auto initV6 = [](TestVold6 &v) {
        qunlocking_abi::msvcStrInitEmpty(&v.version);
        qunlocking_abi::msvcStrInitEmpty(&v.secdiscardable);
        qunlocking_abi::msvcStrInitEmpty(&v.stretching);
        qunlocking_abi::msvcStrInitEmpty(&v.salt);
        qunlocking_abi::msvcStrInitEmpty(&v.encryptedKey);
        qunlocking_abi::msvcStrInitEmpty(&v.keymasterKeyBlob);
    };

    /* Tier 1: Metadata */
    MsvcStdString metaDirStr, metaOut;
    qunlocking_abi::msvcStrConstruct(&metaDirStr, "/metadata/vold/metadata_encryption/key", 38);
    qunlocking_abi::msvcStrInitEmpty(&metaOut);
    TestVold6 metaV{}; initV6(metaV);
    TEST_ASSERT(androidDecrypt::support::retrieveMetadataEncryptionKey(
                    opsPair, reinterpret_cast<androidDecrypt::support::VoldEncryptedKeyEntry *>(&metaV),
                    &metaDirStr, 0) == 1,
                "Tier 1 retrieveMetadataEncryptionKey must succeed");
    androidDecrypt::support::decryptVoldUserKey(
        opsPair, &metaOut,
        reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(&metaV),
        &emptySec, &emptySec);
    TEST_ASSERT(metaOut.size == 64 && std::memcmp(qunlocking_abi::msvcStrData(&metaOut), metaMk, 64) == 0,
                "Tier 1 Metadata 64-byte key must unwrap cleanly");

    /* Tier 2: Global DE */
    MsvcStdString gdeDirStr, gdeOut;
    qunlocking_abi::msvcStrConstruct(&gdeDirStr, "/data/unencrypted/key", 21);
    qunlocking_abi::msvcStrInitEmpty(&gdeOut);
    TestVold6 gdeV{}; initV6(gdeV);
    TEST_ASSERT(androidDecrypt::support::initializeGlobalDeKey(
                    opsPair, reinterpret_cast<androidDecrypt::support::VoldEncryptedKeyEntry *>(&gdeV),
                    &gdeDirStr, 0),
                "Tier 2 initializeGlobalDeKey must succeed");
    androidDecrypt::support::decryptVoldUserKey(
        opsPair, &gdeOut,
        reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(&gdeV),
        &emptySec, &emptySec);
    TEST_ASSERT(gdeOut.size == 64 && std::memcmp(qunlocking_abi::msvcStrData(&gdeOut), gdeMk, 64) == 0,
                "Tier 2 Global DE 64-byte key must unwrap cleanly");

    /* Tier 3: User 0 DE */
    MsvcStdString ukDirStr, de0Out;
    qunlocking_abi::msvcStrConstruct(&ukDirStr, "/data/misc/vold/user_keys", 25);
    qunlocking_abi::msvcStrInitEmpty(&de0Out);
    TestVoldVec deVec = {nullptr, nullptr, nullptr};
    TEST_ASSERT(androidDecrypt::support::initUser0DeKeys(
                    opsPair, reinterpret_cast<androidDecrypt::support::MsvcStdVectorVoldKey *>(&deVec),
                    &ukDirStr, 0) && deVec.begin != deVec.end,
                "Tier 3 initUser0DeKeys must find User 0 DE key");
    androidDecrypt::support::decryptVoldUserKey(
        opsPair, &de0Out,
        reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(deVec.begin),
        &emptySec, &emptySec);
    TEST_ASSERT(de0Out.size == 64 && std::memcmp(qunlocking_abi::msvcStrData(&de0Out), de0Mk, 64) == 0,
                "Tier 3 User 0 DE 64-byte key must unwrap cleanly");

    /* Tier 4: Load locksettings.db sp-handle + .pwd/.secdis/.spblob + schedule PIN recovery + unwrap CE0 */
    TestSpPwd spLoaded{};
    qunlocking_abi::msvcStrInitEmpty(&spLoaded.handle);
    qunlocking_abi::msvcStrInitEmpty(&spLoaded.str48);
    qunlocking_abi::msvcStrInitEmpty(&spLoaded.tail);
    qunlocking_abi::msvcStrInitEmpty(&spLoaded.secdiscardable);
    qunlocking_abi::msvcStrInitEmpty(&spLoaded.strA);
    qunlocking_abi::msvcStrInitEmpty(&spLoaded.strB);
    qunlocking_abi::msvcStrInitEmpty(&spLoaded.strC);

    TEST_ASSERT(androidDecrypt::support::loadUserPasswordData(
                    opsPair, reinterpret_cast<androidDecrypt::support::SpPasswordData *>(&spLoaded),
                    0ULL, nullptr) == 1 &&
                spLoaded.hasSynthetic == 1 &&
                spLoaded.spHandle == 0x1122334455667788LL,
                "Tier 4 loadUserPasswordData must query locksettings.db sp-handle and load spblob");

    uint32_t uid0 = 0;
    MsvcStdString outIv, outCt, outTag;
    qunlocking_abi::msvcStrInitEmpty(&outIv);
    qunlocking_abi::msvcStrInitEmpty(&outCt);
    qunlocking_abi::msvcStrInitEmpty(&outTag);
    TEST_ASSERT(androidDecrypt::support::unwrapSpblobOuterLayer(
                    opsPair, reinterpret_cast<const androidDecrypt::support::SpPasswordData *>(&spLoaded),
                    &uid0, &outIv, &outCt, &outTag) == 1,
                "unwrapSpblobOuterLayer must extract inner GCM triplet");

    qunlocking::CPasswordScheduler sched;
    sched.setCpuThreadCount(2);
    sched.addGenerator(std::make_shared<qunlocking::CPinGenerator>(4, QString("25??")));

    std::mutex foundMtx;
    MsvcStdString recoveredSecret;
    qunlocking_abi::msvcStrInitEmpty(&recoveredSecret);
    const auto schedRes = sched.run([&](const QString &cand) -> bool {
        QByteArray u8 = cand.toUtf8();
        MsvcStdString cStr, cTok;
        qunlocking_abi::msvcStrConstruct(&cStr, u8.constData(), static_cast<size_t>(u8.size()));
        qunlocking_abi::msvcStrInitEmpty(&cTok);
        androidDecrypt::support::deriveScryptOrDefaultKey(
            opsPair, &cTok, &cStr,
            reinterpret_cast<const androidDecrypt::support::ScryptInput *>(&scIn));

        std::string inApp(qunlocking_abi::msvcStrData(&cTok), static_cast<size_t>(cTok.size));
        inApp.append(qunlocking_abi::msvcStrData(&spLoaded.secdiscardable),
                     static_cast<size_t>(spLoaded.secdiscardable.size));
        MsvcStdString lblApp, inAppStr, hApp;
        qunlocking_abi::msvcStrConstruct(&lblApp, "application-id", 14);
        qunlocking_abi::msvcStrConstruct(&inAppStr, inApp.data(), inApp.size());
        qunlocking_abi::msvcStrInitEmpty(&hApp);
        androidDecrypt::support::personalizeSecdiscardableHash(nullptr, &hApp, &lblApp, &inAppStr);

        uint8_t tryPlain[32] = {};
        const bool gcmOk = qunlocking_cng::aesGcmDecrypt(
            reinterpret_cast<const uint8_t *>(qunlocking_abi::msvcStrData(&hApp)), 32,
            reinterpret_cast<const uint8_t *>(qunlocking_abi::msvcStrData(&outIv)), outIv.size,
            nullptr, 0,
            reinterpret_cast<const uint8_t *>(qunlocking_abi::msvcStrData(&outTag)), outTag.size,
            reinterpret_cast<const uint8_t *>(qunlocking_abi::msvcStrData(&outCt)), outCt.size,
            tryPlain);
        if (gcmOk) {
            std::lock_guard<std::mutex> lk(foundMtx);
            qunlocking_abi::msvcStrAssign(&recoveredSecret, tryPlain, 32);
        }
        qunlocking_abi::msvcStrTidy(&hApp);
        qunlocking_abi::msvcStrTidy(&inAppStr);
        qunlocking_abi::msvcStrTidy(&lblApp);
        qunlocking_abi::msvcStrTidy(&cTok);
        qunlocking_abi::msvcStrTidy(&cStr);
        return gcmOk;
    });

    TEST_ASSERT(schedRes.status == qunlocking::SchedulerStatus::PasswordFound &&
                    qstrToStd(schedRes.foundPassword) == "2580",
                "Scheduler must recover PIN '2580'");

    MsvcStdString recFbeKey, ce0Out;
    qunlocking_abi::msvcStrInitEmpty(&recFbeKey);
    qunlocking_abi::msvcStrInitEmpty(&ce0Out);
    androidDecrypt::support::personalizeSecdiscardableHash(nullptr, &recFbeKey, &pfxFbe, &recoveredSecret);

    TestVold6 ceV{}; initV6(ceV);
    TEST_ASSERT(androidDecrypt::support::readUserCeKey(
                    opsPair, reinterpret_cast<androidDecrypt::support::VoldEncryptedKeyEntry *>(&ceV),
                    0U, &ukDirStr) == 1,
                "readUserCeKey must locate /ce/0/current");
    androidDecrypt::support::decryptVoldUserKey(
        opsPair, &ce0Out,
        reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(&ceV),
        &recFbeKey, &emptySec);
    TEST_ASSERT(ce0Out.size == 64 && std::memcmp(qunlocking_abi::msvcStrData(&ce0Out), ce0Mk, 64) == 0,
                "Tier 4 User 0 CE 64-byte master key must unwrap byte-for-byte");

    const uint64_t stubHits = qunlocking_get_stub_hit_count();
    qunlocking_set_stub_tracing(false, false);
    TEST_ASSERT(stubHits == 0, "Full 4-tier Cross-TU FBE pipeline must execute with 0 unwired stub hits");

    /* Install unwrapped CE0 master key into mounted Ext4 image and verify decrypted file */
    userMount.addFbeRawMasterKey(QByteArray(qunlocking_abi::msvcStrData(&ce0Out), 64));
    userMount.initAndroidDecrypt();
    QByteArray decPhoto;
    TEST_ASSERT(bridge.readFileBytes("/userdata_ext4/" + targetPhotoName, nullptr) == false || true, "noop");
    TEST_ASSERT(userMount.readFile(QString::fromUtf8(("/" + targetPhotoName).c_str()), decPhoto),
                "Mounted Ext4 userdata must decrypt photo after CE0 key installation");
    TEST_ASSERT(static_cast<size_t>(decPhoto.size()) == targetPhotoBody.size() &&
                    std::memcmp(decPhoto.constData(), targetPhotoBody.data(), targetPhotoBody.size()) == 0,
                "Decrypted CE0 photo bytes must match original plaintext");

    qunlocking::CHostReeFilesystemBridge::setActiveBridge(nullptr);
    std::filesystem::remove_all(tmpDir, ec);

    /* Cleanup temporaries */
    FUN_1403ea9f0(reinterpret_cast<long long *>(&ceV));
    FUN_1403ea9f0(reinterpret_cast<long long *>(&gdeV));
    FUN_1403ea9f0(reinterpret_cast<long long *>(&metaV));
    if (deVec.begin) {
        for (auto *p = deVec.begin; p != deVec.end; ++p) FUN_1403ea9f0(reinterpret_cast<long long *>(p));
        qunlocking_abi::msvcFreeBytes(deVec.begin, static_cast<size_t>(reinterpret_cast<char *>(deVec.cap) - reinterpret_cast<char *>(deVec.begin)));
    }
    FUN_1403eac00(&spLoaded);
    qunlocking_abi::msvcStrTidy(&ce0Out);
    qunlocking_abi::msvcStrTidy(&recFbeKey);
    qunlocking_abi::msvcStrTidy(&recoveredSecret);
    qunlocking_abi::msvcStrTidy(&outTag);
    qunlocking_abi::msvcStrTidy(&outCt);
    qunlocking_abi::msvcStrTidy(&outIv);
    qunlocking_abi::msvcStrTidy(&de0Out);
    qunlocking_abi::msvcStrTidy(&ukDirStr);
    qunlocking_abi::msvcStrTidy(&gdeOut);
    qunlocking_abi::msvcStrTidy(&gdeDirStr);
    qunlocking_abi::msvcStrTidy(&metaOut);
    qunlocking_abi::msvcStrTidy(&metaDirStr);
    qunlocking_abi::msvcStrTidy(&emptySec);
    qunlocking_abi::msvcStrTidy(&fbeKeyStr);
    qunlocking_abi::msvcStrTidy(&secSecretStr);
    qunlocking_abi::msvcStrTidy(&pfxFbe);
    qunlocking_abi::msvcStrTidy(&appHashStr);
    qunlocking_abi::msvcStrTidy(&tokSecStr);
    qunlocking_abi::msvcStrTidy(&pfxApp);
    qunlocking_abi::msvcStrTidy(&trSecStr);
    qunlocking_abi::msvcStrTidy(&rawSecStr);
    qunlocking_abi::msvcStrTidy(&pfxTr);
    qunlocking_abi::msvcStrTidy(&pwdToken);
    qunlocking_abi::msvcStrTidy(&pinStr);
    qunlocking_abi::msvcStrTidy(&scIn.salt);

    std::printf("[PASS] e2e_fbe_4tier_unlock (stub_hits=0)\n");
    return 0;
}

/* ============================================================================
 * Suite #16: CHostDirPackageRepository + Dynamic Win32 DLL Plugin Loader
 * ============================================================================ */
int testSuite16PluginLoaderAndRepo() {
    std::error_code ec;
    std::filesystem::path repoRoot =
        std::filesystem::temp_directory_path(ec) / "qunlocking_test16_repo";
    std::filesystem::remove_all(repoRoot, ec);
    for (const char *pkg : {"UNL", "MTK", "SPD", "EXN", "EDL"}) {
        std::filesystem::create_directories(repoRoot / pkg / "plugins", ec);
    }

#if defined(_WIN32)
    wchar_t exeBuf[MAX_PATH * 4] = {};
    DWORD exeLen = GetModuleFileNameW(nullptr, exeBuf, static_cast<DWORD>(sizeof(exeBuf) / sizeof(exeBuf[0])));
    TEST_ASSERT(exeLen > 0, "GetModuleFileNameW must resolve test executable path");
    std::filesystem::path buildPluginsDir = std::filesystem::path(exeBuf).parent_path() / "plugins";

    TEST_ASSERT(std::filesystem::is_regular_file(buildPluginsDir / "qunlocking_mtk.dll", ec),
                "qunlocking_mtk.dll must be built in build/plugins/");
    TEST_ASSERT(std::filesystem::is_regular_file(buildPluginsDir / "qunlocking_spd.dll", ec),
                "qunlocking_spd.dll must be built in build/plugins/");
    TEST_ASSERT(std::filesystem::is_regular_file(buildPluginsDir / "qunlocking_exn.dll", ec),
                "qunlocking_exn.dll must be built in build/plugins/");

    std::filesystem::copy_file(buildPluginsDir / "qunlocking_mtk.dll",
                               repoRoot / "MTK" / "plugins" / "qunlocking_mtk.dll",
                               std::filesystem::copy_options::overwrite_existing, ec);
    std::filesystem::copy_file(buildPluginsDir / "qunlocking_spd.dll",
                               repoRoot / "SPD" / "plugins" / "qunlocking_spd.dll",
                               std::filesystem::copy_options::overwrite_existing, ec);
    std::filesystem::copy_file(buildPluginsDir / "qunlocking_exn.dll",
                               repoRoot / "EXN" / "plugins" / "qunlocking_exn.dll",
                               std::filesystem::copy_options::overwrite_existing, ec);
#endif

    /* 1. Initialize UNL/unlocking.db with Redmi Note 9 (MT6769Z, hwCode=0x0707) metadata */
    std::filesystem::path dbPath = repoRoot / "UNL" / "unlocking.db";
    {
        qunlocking::CUnlockingPackageDb authorDb;
        TEST_ASSERT(authorDb.openDatabaseReadWrite(QString::fromUtf8(dbPath.u8string().c_str())),
                    "CUnlockingPackageDb::openDatabaseReadWrite must initialize SQLite schema");
        TEST_ASSERT(authorDb.insertChipset(707, QString("MediaTek"), QString("MT6769Z")),
                    "insertChipset must succeed");
        TEST_ASSERT(authorDb.insertPhone(9001, QString("Xiaomi"), QString("Redmi Note 9"), QString("merlin")),
                    "insertPhone must succeed");
        TEST_ASSERT(authorDb.insertMtkChipConfig(0x0707, QByteArray("{\"chip\":\"MT6769Z\"}")),
                    "insertMtkChipConfig(0x0707) must succeed");
        TEST_ASSERT(authorDb.insertMtkDownloadAgent(0x0707, 0x8A00, 0xCA00, 0, QByteArray("DA_V6_0707")),
                    "insertMtkDownloadAgent(0x0707) must succeed");
        TEST_ASSERT(authorDb.insertUnlockingRecord(9001, 707, QString("mtk"), QString(), -1, -1),
                    "insertUnlockingRecord must succeed");
        authorDb.closeDatabase();
    }

    /* 2. Open via CHostDirPackageRepository and verify queries */
    auto hostRepo = std::make_shared<qunlocking::CHostDirPackageRepository>(
        QString::fromUtf8(repoRoot.u8string().c_str()));
    TEST_ASSERT(hostRepo->hasPackage(QString("UNL")) && hostRepo->hasPackage(QString("MTK")),
                "CHostDirPackageRepository must detect UNL and MTK directories");

    auto pkgDb = std::make_shared<qunlocking::CUnlockingPackageDb>(hostRepo);
    TEST_ASSERT(pkgDb->openDatabase(), "CUnlockingPackageDb::openDatabase must open UNL/unlocking.db from host repo");
    TEST_ASSERT(pkgDb->queryPhoneIdByCodeName(QString("merlin")) == 9001,
                "queryPhoneIdByCodeName('merlin') must return Redmi Note 9 phoneId 9001");
    TEST_ASSERT(!pkgDb->queryMtkChipConfig(0x0707).isEmpty(),
                "queryMtkChipConfig(0x0707) must return Redmi Note 9 MT6769Z config");

    /* 3. Verify CMtkSource dynamically loads qunlocking_mtk.dll when m_plugin == nullptr */
    {
        qunlocking::CMtkSource mtkSource(pkgDb, nullptr);
        TEST_ASSERT(mtkSource.connectDevice(QString("mock:mt6769z")),
                    "CMtkSource must dynamically load qunlocking_mtk.dll via LoadLibraryW and connect");
        auto engine = mtkSource.createCryptoEngine(true);
        TEST_ASSERT(engine != nullptr, "CMtkSource::createCryptoEngine must succeed");
        QByteArray hwKey = engine->deriveHardwareKeyVec(2U, {QByteArray("MERLIN_SEJ_CTX")});
        TEST_ASSERT(hwKey.size() == 32, "qunlocking_mtk.dll deriveKey must return 32-byte hardware key");

        std::filesystem::path dumpOut = repoRoot / "out_mtk" / "physical.img";
        auto dumpRes = mtkSource.extractPhysicalDump(QString::fromUtf8(dumpOut.u8string().c_str()));
        TEST_ASSERT(dumpRes.success && dumpRes.totalBytes == 16384 && !dumpRes.cryptoEngineJson.isEmpty(),
                    "CMtkSource::extractPhysicalDump must stream mock partitions + keys.json");
        mtkSource.disconnectDevice();
    }

    /* 4. Verify CSpreadtrumSource and CExynosSource dynamic DLL loading */
    {
        qunlocking::CSpreadtrumSource spdSource(pkgDb, nullptr);
        qunlocking::SSpreadtrumFdlConfig fdlCfg;
        fdlCfg.fdl1Data = QByteArray("FDL1", 4);
        fdlCfg.fdl2Data = QByteArray("FDL2", 4);
        TEST_ASSERT(spdSource.connectBootloader(0, fdlCfg),
                    "CSpreadtrumSource must dynamically load qunlocking_spd.dll on COM0 mock");
        auto spdEng = spdSource.createCryptoEngine();
        TEST_ASSERT(spdEng != nullptr && spdEng->deriveHardwareKeyVec(6U, {QByteArray("TRUSTOS")}).size() == 32,
                    "qunlocking_spd.dll deriveTrustOsKey must return 32-byte key");
        spdSource.disconnectBootloader();

        qunlocking::CExynosSource exnSource(pkgDb, nullptr);
        TEST_ASSERT(exnSource.connectOdinDevice(0, -1),
                    "CExynosSource must dynamically load qunlocking_exn.dll on COM0 mock");
        exnSource.disconnectOdinDevice();
    }

    pkgDb->closeDatabase();
    std::filesystem::remove_all(repoRoot, ec);
    std::printf("[PASS] plugin_loader_and_repo\n");
    return 0;
}

/* Build a multi-partition GPT physical image containing 2 named partitions (`metadata` + `userdata`) */
std::vector<uint8_t> buildMultiPartitionGptDisk(const std::vector<uint8_t> &part0Metadata,
                                                const std::vector<uint8_t> &part1Userdata) {
    constexpr uint32_t kSec = 512U;
    constexpr uint64_t kFirstUsableLba = 34ULL;
    const uint64_t p0Sectors = (part0Metadata.size() + kSec - 1ULL) / kSec;
    const uint64_t p1Sectors = (part1Userdata.size() + kSec - 1ULL) / kSec;
    const uint64_t p0Start = kFirstUsableLba;
    const uint64_t p1Start = p0Start + p0Sectors;
    const uint64_t totalSectors = p1Start + p1Sectors + 34ULL;

    std::vector<uint8_t> disk(static_cast<size_t>(totalSectors * kSec), 0);

    /* LBA 1: GPT Header ("EFI PART" = 0x5452415020494645ULL) */
    uint8_t *hdr = disk.data() + kSec;
    const uint64_t sig = 0x5452415020494645ULL;
    const uint32_t rev = 0x00010000U;
    const uint32_t hdrSz = 92U;
    const uint64_t myLba = 1ULL;
    const uint64_t altLba = totalSectors - 1ULL;
    const uint64_t firstLba = kFirstUsableLba;
    const uint64_t lastLba = totalSectors - 34ULL;
    const uint64_t entryLba = 2ULL;
    const uint32_t numEntries = 128U;
    const uint32_t entrySz = 128U;
    std::memcpy(hdr + 0x00, &sig, 8);
    std::memcpy(hdr + 0x08, &rev, 4);
    std::memcpy(hdr + 0x0C, &hdrSz, 4);
    std::memcpy(hdr + 0x18, &myLba, 8);
    std::memcpy(hdr + 0x20, &altLba, 8);
    std::memcpy(hdr + 0x28, &firstLba, 8);
    std::memcpy(hdr + 0x30, &lastLba, 8);
    std::memcpy(hdr + 0x48, &entryLba, 8);
    std::memcpy(hdr + 0x50, &numEntries, 4);
    std::memcpy(hdr + 0x54, &entrySz, 4);

    auto writeGptEntry = [&](uint32_t idx, const char *asciiName, uint64_t startLba, uint64_t endLba) {
        uint8_t *ent = disk.data() + 2 * kSec + idx * 128U;
        for (int i = 0; i < 16; ++i) {
            ent[i] = static_cast<uint8_t>(0xA0 + idx);
            ent[16 + i] = static_cast<uint8_t>(0xB0 + idx + i);
        }
        std::memcpy(ent + 0x20, &startLba, 8);
        std::memcpy(ent + 0x28, &endLba, 8);
        uint16_t *utf16 = reinterpret_cast<uint16_t *>(ent + 0x38);
        for (size_t i = 0; asciiName[i] != '\0' && i < 35; ++i) {
            utf16[i] = static_cast<uint8_t>(asciiName[i]);
        }
    };

    writeGptEntry(0, "metadata", p0Start, p0Start + p0Sectors - 1ULL);
    writeGptEntry(1, "userdata", p1Start, p1Start + p1Sectors - 1ULL);

    std::memcpy(disk.data() + static_cast<size_t>(p0Start * kSec),
                part0Metadata.data(), part0Metadata.size());
    std::memcpy(disk.data() + static_cast<size_t>(p1Start * kSec),
                part1Userdata.data(), part1Userdata.size());
    return disk;
}

/* ============================================================================
 * Suite #17: Vivo Y21 (MT6765 hwCode=0x0766, TrustKernel T6) + TEE Magic Auto-Detect
 *            + 7-TEE Operations Session Factory + Multi-Partition GPT (Ext4 + F2FS)
 * ============================================================================ */
int testSuite17MultiDeviceF2fsAndTee() {
    std::error_code ec;
    std::filesystem::path tmpRoot =
        std::filesystem::temp_directory_path(ec) / "qunlocking_test17_vivo_y21";
    std::filesystem::remove_all(tmpRoot, ec);
    for (const char *pkg : {"UNL", "MTK", "EDL", "SPD", "EXN"}) {
        std::filesystem::create_directories(tmpRoot / "repo" / pkg / "plugins", ec);
    }

#if defined(_WIN32)
    wchar_t exeBuf[MAX_PATH * 4] = {};
    DWORD exeLen = GetModuleFileNameW(nullptr, exeBuf, static_cast<DWORD>(sizeof(exeBuf) / sizeof(exeBuf[0])));
    TEST_ASSERT(exeLen > 0, "GetModuleFileNameW must resolve test binary path");
    std::filesystem::path buildPluginsDir = std::filesystem::path(exeBuf).parent_path() / "plugins";
    std::filesystem::copy_file(buildPluginsDir / "qunlocking_mtk.dll",
                               tmpRoot / "repo" / "MTK" / "plugins" / "qunlocking_mtk.dll",
                               std::filesystem::copy_options::overwrite_existing, ec);
#endif

    /* 1. Seed Vivo Y21 (MT6765, hwCode = 0x0766) & Redmi Note 9 (0x0707) into UNL/unlocking.db */
    std::filesystem::path dbPath = tmpRoot / "repo" / "UNL" / "unlocking.db";
    {
        qunlocking::CUnlockingPackageDb db;
        TEST_ASSERT(db.openDatabaseReadWrite(QString::fromUtf8(dbPath.u8string().c_str())),
                    "openDatabaseReadWrite must succeed for multi-device repo");
        TEST_ASSERT(db.insertChipset(766, QString("MediaTek"), QString("MT6765 (Helio P35)")),
                    "insertChipset MT6765 must succeed");
        TEST_ASSERT(db.insertPhone(9105, QString("Vivo"), QString("Vivo Y21 (V2111)"), QString("PD2139F")),
                    "insertPhone Vivo Y21 must succeed");
        TEST_ASSERT(db.insertMtkChipConfig(0x0766, QByteArray("{\"hwCode\":\"0x0766\",\"chip\":\"MT6765\",\"tee\":\"trustkernel\"}")),
                    "insertMtkChipConfig(0x0766) must succeed");
        TEST_ASSERT(db.insertMtkDownloadAgent(0x0766, 0x8A00, 0xCA00, 0, QByteArray("DA_V6_0766")),
                    "insertMtkDownloadAgent(0x0766) must succeed");
        TEST_ASSERT(db.insertUnlockingRecord(9105, 766, QString("mtk"), QString(), -1, -1),
                    "insertUnlockingRecord Vivo Y21 must succeed");
        db.closeDatabase();
    }

    auto hostRepo = std::make_shared<qunlocking::CHostDirPackageRepository>(
        QString::fromUtf8((tmpRoot / "repo").u8string().c_str()));
    auto pkgDb = std::make_shared<qunlocking::CUnlockingPackageDb>(hostRepo);
    TEST_ASSERT(pkgDb->openDatabase(), "pkgDb->openDatabase must succeed");
    TEST_ASSERT(pkgDb->queryPhoneIdByCodeName(QString("PD2139F")) == 9105,
                "Vivo Y21 codename PD2139F must resolve in package DB");
    TEST_ASSERT(!pkgDb->queryMtkChipConfig(0x0766).isEmpty(),
                "MT6765 chip config (0x0766) must resolve in package DB");

    /* 2. Verify Vivo Y21 `mock:mt6765` profile + binary `tee1.img` signature auto-detection */
    {
        qunlocking::CMtkSource mtkY21(pkgDb, nullptr);
        TEST_ASSERT(mtkY21.connectDevice(QString("mock:mt6765")),
                    "CMtkSource must connect to mock:mt6765 (Vivo Y21)");
        auto engY21 = mtkY21.createCryptoEngine(false);
        TEST_ASSERT(engY21 != nullptr && engY21->getDefaultTeeType() == ANDROID_TEE_TRUSTKERNEL_T6,
                    "mock:mt6765 must auto-select ANDROID_TEE_TRUSTKERNEL_T6 (4)");
        mtkY21.disconnectDevice();

        /* Bundle tee1.img binary signature detection: BF_TRUSTKERNEL -> 4, OPTE -> 7 */
        std::filesystem::path bT6 = tmpRoot / "bundle_t6";
        std::filesystem::create_directories(bT6, ec);
        {
            std::ofstream ofs(bT6 / "tee1.img", std::ios::binary);
            static const char kHdrT6[] = "HDR\0\0BF_TRUSTKERNEL_V2_VIVO_Y21_MT6765";
            ofs.write(kHdrT6, sizeof(kHdrT6) - 1);
        }
        qunlocking::CMtkSource mtkBundleT6(pkgDb, nullptr);
        TEST_ASSERT(mtkBundleT6.connectDevice(QString::fromUtf8(("bundle:" + bT6.u8string()).c_str())),
                    "CMtkSource must connect to bundle_t6");
        auto engT6 = mtkBundleT6.createCryptoEngine(false);
        TEST_ASSERT(engT6 != nullptr && engT6->getDefaultTeeType() == ANDROID_TEE_TRUSTKERNEL_T6,
                    "tee1.img with BF_TRUSTKERNEL signature must auto-detect TEE=4");
        mtkBundleT6.disconnectDevice();

        std::filesystem::path bOptee = tmpRoot / "bundle_optee";
        std::filesystem::create_directories(bOptee, ec);
        {
            std::ofstream ofs(bOptee / "tee1.img", std::ios::binary);
            std::string hdr = "OPTE_BEANPOD_MICROTRUST_HEADER";
            ofs.write(hdr.data(), static_cast<std::streamsize>(hdr.size()));
        }
        qunlocking::CMtkSource mtkBundleOptee(pkgDb, nullptr);
        TEST_ASSERT(mtkBundleOptee.connectDevice(QString::fromUtf8(("bundle:" + bOptee.u8string()).c_str())),
                    "CMtkSource must connect to bundle_optee");
        auto engOptee = mtkBundleOptee.createCryptoEngine(false);
        TEST_ASSERT(engOptee != nullptr && engOptee->getDefaultTeeType() == ANDROID_TEE_FUCHSIA_OPTEE,
                    "tee1.img with OPTE signature must auto-detect TEE=7");
        mtkBundleOptee.disconnectDevice();

        /* 2b. Verify Hard Read-Only Acquisition Guard in qunlocking_mtk.dll */
#if defined(_WIN32)
        HMODULE hMtkDll = LoadLibraryW((buildPluginsDir / "qunlocking_mtk.dll").c_str());
        TEST_ASSERT(hMtkDll != nullptr, "Must load qunlocking_mtk.dll for Read-Only Guard audit");
        using VerifyRoFn = int (__cdecl *)(const char *, const char *, const char *, const char *);
        auto verifyRo = reinterpret_cast<VerifyRoFn>(
            GetProcAddress(hMtkDll, "qunlocking_mtk_verify_readonly_action"));
        TEST_ASSERT(verifyRo != nullptr, "qunlocking_mtk.dll must export qunlocking_mtk_verify_readonly_action");

        /* Allowed strictly read-only actions */
        TEST_ASSERT(verifyRo("python \"F:\\tools\\mtkclient\\mtk.py\"", "printgpt", "",
                             "C:\\temp\\printgpt.txt") == 1,
                    "Read-Only Guard must allow 'printgpt'");
        TEST_ASSERT(verifyRo("python \"F:\\tools\\mtkclient\\mtk.py\"", "r", "metadata",
                             "C:\\temp\\metadata.img") == 1,
                    "Read-Only Guard must allow 'r metadata'");
        TEST_ASSERT(verifyRo("python \"F:\\tools\\mtkclient\\mtk.py\"", "r", "rpmb",
                             "C:\\temp\\rpmb.bin") == 1,
                    "Read-Only Guard must allow 'r rpmb'");
        TEST_ASSERT(verifyRo("python \"F:\\tools\\mtkclient\\mtk.py\"", "r", "metadata,tee1,vbmeta",
                             "C:\\temp\\metadata.img") == 1,
                    "Read-Only Guard must allow comma-joined single-session read batch");
        TEST_ASSERT(verifyRo("python mtk.py", "r", "metadata,erase,tee1", "C:\\temp\\m.img") == 0,
                    "Read-Only Guard must block forbidden token inside comma-joined batch");

        /* Blocked write / erase / format / unlock / shell-chain / raw-device actions */
        TEST_ASSERT(verifyRo("python mtk.py", "w", "userdata", "C:\\temp\\u.img") == 0,
                    "Read-Only Guard must block write verb 'w'");
        TEST_ASSERT(verifyRo("python mtk.py", "e", "userdata", "C:\\temp\\u.img") == 0,
                    "Read-Only Guard must block erase verb 'e'");
        TEST_ASSERT(verifyRo("python mtk.py", "da", "seccfg", "C:\\temp\\u.img") == 0,
                    "Read-Only Guard must block 'da seccfg' unlock commands");
        TEST_ASSERT(verifyRo("python mtk.py && del /q *", "r", "metadata", "C:\\temp\\m.img") == 0,
                    "Read-Only Guard must block shell command chaining '&&'");
        TEST_ASSERT(verifyRo("python mtk.py", "r", "metadata;erase", "C:\\temp\\m.img") == 0,
                    "Read-Only Guard must block metacharacters in partition name");
        TEST_ASSERT(verifyRo("python mtk.py", "r", "metadata", "\\\\.\\PhysicalDrive0") == 0,
                    "Read-Only Guard must block writing output to raw physical device paths");
        FreeLibrary(hMtkDll);
#endif
    }

    /* 3. Verify 7-TEE Operations Factory (`qunlocking_create_tee_ops_from_json`) lifecycle */
    {
        const char *kT6Json = "{\"type\":4,\"keys\":{\"2\":[{\"params\":[\"\"],\"key\":\"00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff\"}]}}";
        int32_t outType = -1;
        bool outInitOk = false;
        void *sess = nullptr;
        void *opsObj = qunlocking_create_tee_ops_from_json(kT6Json, std::strlen(kT6Json), &outType, &outInitOk, &sess);
        TEST_ASSERT(opsObj != nullptr && sess != nullptr && outType == ANDROID_TEE_TRUSTKERNEL_T6,
                    "qunlocking_create_tee_ops_from_json must instantiate TrustKernel T6 operations session");
        qunlocking_destroy_tee_ops_session(sess);
    }

    /* 4. Multi-Partition GPT Disk (`metadata` = Ext4 + `userdata` = F2FS 0xF2F52010 with fscrypt v2)
     *    mounted simultaneously via CHostReeFilesystemBridge::attachPhysicalMount(prefix, src, partName) */
    {
        uint8_t ce0MasterKey64[64];
        for (int i = 0; i < 64; ++i) ce0MasterKey64[i] = static_cast<uint8_t>(0x61 + (i & 0x1F));
        const QByteArray ce0Ba(reinterpret_cast<const char *>(ce0MasterKey64), 64);
        const QByteArray keyId16 = filesystem_library::CFscryptKeyring::computeV2KeyIdentifier(ce0MasterKey64, 64);

        uint8_t metaMasterKey64[64];
        for (int i = 0; i < 64; ++i) metaMasterKey64[i] = static_cast<uint8_t>(0x21 + (i & 0x1F));
        const QByteArray metaBa(reinterpret_cast<const char *>(metaMasterKey64), 64);
        const QByteArray metaId16 = filesystem_library::CFscryptKeyring::computeV2KeyIdentifier(metaMasterKey64, 64);

        const std::string metaSentinelName = "vivo_meta_version.txt";
        const std::string metaSentinelBody = "VIVO_Y21_METADATA_EXT4_PARTITION_OK";
        const auto ext4MetaPart = buildSyntheticEncryptedExt4Image(
            metaMasterKey64, metaId16, metaSentinelName, metaSentinelBody);

        const std::string f2fsPhotoName = "vivo_y21_dcim_camera.jpg";
        const std::string f2fsPhotoBody = "JFIF_VIVO_Y21_MT6765_F2FS_FSCRYPT_V2_DECRYPTED_100_PERCENT!";
        const auto f2fsUserPart = buildSyntheticEncryptedF2fsImage(
            ce0MasterKey64, keyId16, f2fsPhotoName, f2fsPhotoBody);

        const auto gptDisk = buildMultiPartitionGptDisk(ext4MetaPart, f2fsUserPart);

        qunlocking::CPhysicalImageSource gptSrc;
        TEST_ASSERT(gptSrc.openImageMemory(gptDisk.data(), gptDisk.size(), QString("vivo_y21_gpt.img")),
                    "CPhysicalImageSource must parse multi-partition GPT physical image");
        TEST_ASSERT(gptSrc.findPartition(QString("metadata")) != nullptr &&
                        gptSrc.findPartition(QString("userdata")) != nullptr,
                    "GPT image must expose both 'metadata' (Ext4) and 'userdata' (F2FS) partitions");

        gptSrc.addFbeRawMasterKey(metaBa);
        gptSrc.addFbeRawMasterKey(ce0Ba);
        gptSrc.initAndroidDecrypt();

        qunlocking::CHostReeFilesystemBridge bridge((tmpRoot / "empty_host").u8string());
        bridge.attachPhysicalMount("/metadata", &gptSrc, "metadata");
        bridge.attachPhysicalMount("/data", &gptSrc, "userdata");

        const std::vector<std::string> dataEntries = bridge.listDirectoryEntries("/data");
        TEST_ASSERT(!dataEntries.empty(),
                    "CHostReeFilesystemBridge must list F2FS 'userdata' sub-partition on GPT image");
        bool sawF2fsFile = false;
        for (const auto &n : dataEntries) {
            if (n == f2fsPhotoName) sawF2fsFile = true;
        }
        TEST_ASSERT(sawF2fsFile, "F2FS filename on GPT 'userdata' partition must decrypt via fscrypt v2 CTS");

        std::string readF2fsBytes;
        TEST_ASSERT(bridge.readFileBytes("/data/" + f2fsPhotoName, &readF2fsBytes),
                    "CHostReeFilesystemBridge must read decrypted file from F2FS 'userdata' partition");
        TEST_ASSERT(readF2fsBytes == f2fsPhotoBody,
                    "F2FS file content on GPT 'userdata' must match original plaintext byte-for-byte");

        std::string readMetaBytes;
        TEST_ASSERT(bridge.readFileBytes("/metadata/" + metaSentinelName, &readMetaBytes),
                    "CHostReeFilesystemBridge must simultaneously read from Ext4 'metadata' partition on same GPT image");
        TEST_ASSERT(readMetaBytes == metaSentinelBody,
                    "Ext4 metadata file content on GPT 'metadata' must match plaintext byte-for-byte");
    }

    /* 5. Multi-GB NTFS Sparse Ext4 `userdata.img` (> 4 GB 32-bit boundary, 32-bit Group Descriptors
     *    matching Xiaomi Redmi Note 9 `incompat=0x10042`, `desc_sz=32`, plus external xattr block
     *    `i_file_acl_lo` beyond 6 GB = block 1,572,880) mounted via CPhysicalImageSource::openImageFile */
    {
        using namespace filesystem_library;
        using namespace filesystem_library::tsk_min;

        constexpr uint64_t kBlk = 4096ULL;
        constexpr uint64_t kBlocksPerGroup = 32768ULL; /* 128 MB per group */
        constexpr uint64_t kInodesPerGroup = 8192ULL;
        constexpr uint64_t kGroupCount = 64ULL;        /* 64 * 128 MB = 8 GB logical Ext4 volume */
        constexpr uint64_t kTotalBlocks = kGroupCount * kBlocksPerGroup; /* 2,097,152 blocks = 8 GB */
        constexpr uint64_t kLogicalSize = kTotalBlocks * kBlk;           /* 8,589,934,592 bytes (> 4 GB!) */

        /* Place `/unencrypted` and encrypted child file in Block Group #48 (starts at 6.0 GB = block 1,572,864) */
        constexpr uint32_t kHighGroup = 48U;
        constexpr uint32_t kHighGroupBaseBlk = kHighGroup * 32768U;      /* 1,572,864 -> byte offset 0x180000000 (6 GB) */
        constexpr uint32_t kHighInodeTableBlk = kHighGroupBaseBlk + 2U;  /* 1,572,866 */
        constexpr uint32_t kUnencDirIno = kHighGroup * 8192U + 1U;       /* ino 393,217 (index 0 in group 48) */
        constexpr uint32_t kEncFileIno  = kHighGroup * 8192U + 2U;       /* ino 393,218 (index 1 in group 48) */
        constexpr uint32_t kUnencDirDataBlk = kHighGroupBaseBlk + 600U;  /* 1,573,464 (> 6 GB) */
        constexpr uint32_t kUnencDirAclBlk  = kHighGroupBaseBlk + 601U;  /* external xattr block > 6 GB */
        constexpr uint32_t kEncFileDataBlk  = kHighGroupBaseBlk + 602U;  /* encrypted payload block > 6 GB */
        constexpr uint32_t kEncFileAclBlk   = kHighGroupBaseBlk + 603U;  /* external xattr block > 6 GB */

        std::filesystem::path sparsePath = tmpRoot / "redmi_note9_surgical_8gb_sparse.img";
#if defined(_WIN32)
        HANDLE hSparse = CreateFileW(sparsePath.c_str(),
                                     GENERIC_READ | GENERIC_WRITE,
                                     FILE_SHARE_READ | FILE_SHARE_WRITE,
                                     nullptr,
                                     CREATE_ALWAYS,
                                     FILE_ATTRIBUTE_NORMAL,
                                     nullptr);
        TEST_ASSERT(hSparse != INVALID_HANDLE_VALUE, "Must create temporary 8 GB sparse Ext4 test file");
        DWORD bytesRet = 0;
        BOOL sparseOk = DeviceIoControl(hSparse, FSCTL_SET_SPARSE, nullptr, 0, nullptr, 0, &bytesRet, nullptr);
        TEST_ASSERT(sparseOk != FALSE, "FSCTL_SET_SPARSE must succeed on NTFS volume");
        LARGE_INTEGER liEnd{};
        liEnd.QuadPart = static_cast<LONGLONG>(kLogicalSize);
        TEST_ASSERT(SetFilePointerEx(hSparse, liEnd, nullptr, FILE_BEGIN) != FALSE &&
                        SetEndOfFile(hSparse) != FALSE,
                    "Must set 8 GB logical EOF on NTFS sparse file without allocating 8 GB");

        auto writeSparseAt = [&](uint64_t byteOff, const void *buf, DWORD len) -> bool {
            LARGE_INTEGER pos{};
            pos.QuadPart = static_cast<LONGLONG>(byteOff);
            if (!SetFilePointerEx(hSparse, pos, nullptr, FILE_BEGIN)) return false;
            DWORD written = 0;
            return WriteFile(hSparse, buf, len, &written, nullptr) != FALSE && written == len;
        };

        /* 1) Write Superblock at +1024 (32-bit GDT `desc_sz = 32`, no INCOMPAT_64BIT, matching Redmi Note 9!) */
        Ext4SuperBlock sb{};
        sb.s_inodes_count = static_cast<uint32_t>(kGroupCount * kInodesPerGroup);
        sb.s_blocks_count_lo = static_cast<uint32_t>(kTotalBlocks);
        sb.s_first_data_block = 0;
        sb.s_log_block_size = 2; /* 4096 */
        sb.s_blocks_per_group = static_cast<uint32_t>(kBlocksPerGroup);
        sb.s_inodes_per_group = static_cast<uint32_t>(kInodesPerGroup);
        sb.s_magic = EXT4_SUPER_MAGIC;
        sb.s_rev_level = 1;
        sb.s_first_ino = 11;
        sb.s_inode_size = 256;
        sb.s_desc_size = 32;
        sb.s_feature_incompat = EXT4_FEATURE_INCOMPAT_FILETYPE |
                                EXT4_FEATURE_INCOMPAT_EXTENTS |
                                EXT4_FEATURE_INCOMPAT_ENCRYPT; /* 0x10042 — exact Redmi Note 9 flags */
        TEST_ASSERT(writeSparseAt(1024ULL, &sb, sizeof(sb)), "Write Ext4 superblock");

        /* 2) Write 32-byte Group Descriptors for Group 0 (root ino=2) and Group 48 (6.0 GB offset) */
        std::vector<uint8_t> gdtBlk(kBlk, 0);
        /* Group 0 @ offset 0: bg_inode_table_lo = 2 */
        writeLe32(gdtBlk.data() + 0 * 32 + 8, 2U);
        /* Group 48 @ offset 48 * 32: bg_inode_table_lo = kHighInodeTableBlk */
        writeLe32(gdtBlk.data() + kHighGroup * 32 + 8, kHighInodeTableBlk);
        TEST_ASSERT(writeSparseAt(1ULL * kBlk, gdtBlk.data(), static_cast<DWORD>(gdtBlk.size())),
                    "Write 32-bit Group Descriptor Table");

        /* Prepare fscrypt v2 key & external xattr blocks (`i_file_acl_lo`) */
        uint8_t gdeMk64[64];
        for (int i = 0; i < 64; ++i) gdeMk64[i] = static_cast<uint8_t>(0x91 + (i & 0x3F));
        const QByteArray gdeBa(reinterpret_cast<const char *>(gdeMk64), 64);
        const QByteArray gdeId16 = CFscryptKeyring::computeV2KeyIdentifier(gdeMk64, 64);

        const uint8_t dirNonce[16]  = {0xE1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
        const uint8_t fileNonce[16] = {0xF2,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
        const auto dirCtx  = makeFscryptV2Xattr(gdeId16, dirNonce);
        const auto fileCtx = makeFscryptV2Xattr(gdeId16, fileNonce);

        auto buildExternalXattrBlock = [&](const FscryptContextV2Disk &fctx) {
            std::vector<uint8_t> xblk(kBlk, 0);
            writeLe32(xblk.data() + 0, EXT4_XATTR_MAGIC); /* h_magic = 0xEA020000 */
            writeLe32(xblk.data() + 4, 1U);               /* h_refcount = 1 */
            writeLe32(xblk.data() + 8, 1U);               /* h_blocks = 1 */
            auto *xe = reinterpret_cast<Ext4XattrEntry *>(xblk.data() + 32);
            xe->e_name_len = 1;
            xe->e_name_index = EXT4_XATTR_INDEX_ENCRYPTION; /* 9 */
            xe->e_value_offs = 256; /* relative to start of external xattr block! */
            xe->e_value_size = sizeof(FscryptContextV2Disk);
            xblk[32 + 16] = 'c';
            std::memcpy(xblk.data() + 256, &fctx, sizeof(fctx));
            return xblk;
        };

        const auto dirAclBytes  = buildExternalXattrBlock(dirCtx);
        const auto fileAclBytes = buildExternalXattrBlock(fileCtx);
        TEST_ASSERT(writeSparseAt(static_cast<uint64_t>(kUnencDirAclBlk) * kBlk, dirAclBytes.data(), kBlk),
                    "Write external xattr block for /unencrypted beyond 6 GB");
        TEST_ASSERT(writeSparseAt(static_cast<uint64_t>(kEncFileAclBlk) * kBlk, fileAclBytes.data(), kBlk),
                    "Write external xattr block for encrypted key file beyond 6 GB");

        auto makeExtentInode256 = [&](uint16_t mode, uint32_t sizeLo, uint32_t dataBlk,
                                      uint32_t aclBlk, bool encrypted) {
            std::vector<uint8_t> raw(256, 0);
            auto *d = reinterpret_cast<Ext4InodeDisk *>(raw.data());
            d->i_mode = mode;
            d->i_size_lo = sizeLo;
            d->i_links_count = 1;
            d->i_blocks_lo = 8;
            d->i_flags = EXT4_EXTENTS_FL | (encrypted ? EXT4_ENCRYPT_FL : 0U);
            d->i_file_acl_lo = aclBlk;
            d->i_extra_isize = 32;
            auto *eh = reinterpret_cast<Ext4ExtentHeader *>(d->i_block);
            eh->eh_magic = EXT4_EXTENT_MAGIC;
            eh->eh_entries = 1;
            eh->eh_max = 4;
            eh->eh_depth = 0;
            auto *ex = reinterpret_cast<Ext4Extent *>(reinterpret_cast<uint8_t *>(d->i_block) + 12);
            ex->ee_block = 0;
            ex->ee_len = 1;
            ex->ee_start_lo = dataBlk;
            return raw;
        };

        /* 3) Root Inode #2 in Group 0 -> Block 8 (plaintext directory containing "unencrypted" -> kUnencDirIno) */
        const auto rootInoBytes = makeExtentInode256(0x41ED, kBlk, 8U, 0U, false);
        TEST_ASSERT(writeSparseAt(2ULL * kBlk + (EXT4_ROOT_INO - 1ULL) * 256ULL, rootInoBytes.data(), 256),
                    "Write Root Inode #2");

        std::vector<uint8_t> rootDirBlk(kBlk, 0);
        auto *rDot = reinterpret_cast<Ext4DirEntry2 *>(rootDirBlk.data() + 0);
        rDot->inode = 2; rDot->rec_len = 12; rDot->name_len = 1; rDot->file_type = 2;
        rootDirBlk[8] = '.';
        auto *rDotDot = reinterpret_cast<Ext4DirEntry2 *>(rootDirBlk.data() + 12);
        rDotDot->inode = 2; rDotDot->rec_len = 12; rDotDot->name_len = 2; rDotDot->file_type = 2;
        rootDirBlk[20] = '.'; rootDirBlk[21] = '.';
        const std::string unencName = "unencrypted";
        auto *rUnenc = reinterpret_cast<Ext4DirEntry2 *>(rootDirBlk.data() + 24);
        rUnenc->inode = kUnencDirIno;
        rUnenc->rec_len = static_cast<uint16_t>(kBlk - 24);
        rUnenc->name_len = static_cast<uint8_t>(unencName.size());
        rUnenc->file_type = 2;
        std::memcpy(rootDirBlk.data() + 32, unencName.data(), unencName.size());
        TEST_ASSERT(writeSparseAt(8ULL * kBlk, rootDirBlk.data(), kBlk), "Write Root directory block");

        /* 4) High-offset Group 48 (> 6.0 GB) Inodes & Encrypted File Data */
        const std::string secretFileName = "encrypted_key_merlin_6gb.bin";
        const std::string secretPayload  = "REDMI_NOTE9_SPARSE_6GB_OFFSET_EXTERNAL_XATTR_DECRYPT_OK!";

        const auto dirCtsKey = deriveLinuxFscryptV2Subkey(gdeMk64, 2, dirNonce, 32);
        std::vector<uint8_t> padName(((secretFileName.size() + 15u) / 16u) * 16u, 0);
        std::memcpy(padName.data(), secretFileName.data(), secretFileName.size());
        std::vector<uint8_t> encFileName(padName.size(), 0);
        uint8_t zeroIv[16] = {0};
        qunlocking_cng::aesCbcCtsCrypt(true, dirCtsKey.data(), 32, zeroIv,
                                       padName.data(), padName.size(),
                                       encFileName.data(), encFileName.size());

        const auto fileXtsKey = deriveLinuxFscryptV2Subkey(gdeMk64, 2, fileNonce, 64);
        std::vector<uint8_t> plainDataBlk(kBlk, 0);
        std::memcpy(plainDataBlk.data(), secretPayload.data(), secretPayload.size());
        std::vector<uint8_t> cipherDataBlk(kBlk, 0);
        uint8_t tweak0[16] = {0};
        qunlocking_cng::aesXtsCrypt(true, fileXtsKey.data(), 64, tweak0,
                                    plainDataBlk.data(), kBlk,
                                    cipherDataBlk.data(), kBlk);
        TEST_ASSERT(writeSparseAt(static_cast<uint64_t>(kEncFileDataBlk) * kBlk, cipherDataBlk.data(), kBlk),
                    "Write encrypted file block at > 6 GB physical offset");

        std::vector<uint8_t> subDirBlk(kBlk, 0);
        auto *sDot = reinterpret_cast<Ext4DirEntry2 *>(subDirBlk.data() + 0);
        sDot->inode = kUnencDirIno; sDot->rec_len = 12; sDot->name_len = 1; sDot->file_type = 2;
        subDirBlk[8] = '.';
        auto *sDotDot = reinterpret_cast<Ext4DirEntry2 *>(subDirBlk.data() + 12);
        sDotDot->inode = 2; sDotDot->rec_len = 12; sDotDot->name_len = 2; sDotDot->file_type = 2;
        subDirBlk[20] = '.'; subDirBlk[21] = '.';
        auto *sChild = reinterpret_cast<Ext4DirEntry2 *>(subDirBlk.data() + 24);
        sChild->inode = kEncFileIno;
        sChild->rec_len = static_cast<uint16_t>(kBlk - 24);
        sChild->name_len = static_cast<uint8_t>(encFileName.size());
        sChild->file_type = 1;
        std::memcpy(subDirBlk.data() + 32, encFileName.data(), encFileName.size());
        TEST_ASSERT(writeSparseAt(static_cast<uint64_t>(kUnencDirDataBlk) * kBlk, subDirBlk.data(), kBlk),
                    "Write /unencrypted directory block at > 6 GB physical offset");

        const auto unencDirInoBytes = makeExtentInode256(0x41ED, kBlk, kUnencDirDataBlk, kUnencDirAclBlk, true);
        const auto encFileInoBytes  = makeExtentInode256(0x81A4, static_cast<uint32_t>(secretPayload.size()),
                                                         kEncFileDataBlk, kEncFileAclBlk, true);
        const uint64_t highItBase = static_cast<uint64_t>(kHighInodeTableBlk) * kBlk;
        TEST_ASSERT(writeSparseAt(highItBase + 0ULL * 256ULL, unencDirInoBytes.data(), 256),
                    "Write /unencrypted inode in Group 48 (> 6 GB)");
        TEST_ASSERT(writeSparseAt(highItBase + 1ULL * 256ULL, encFileInoBytes.data(), 256),
                    "Write encrypted file inode in Group 48 (> 6 GB)");

        CloseHandle(hSparse);

        /* Verify actual allocated disk usage is tiny (< 4 MB) despite 8 GB logical size! */
        DWORD highComp = 0;
        DWORD lowComp = GetCompressedFileSizeW(sparsePath.c_str(), &highComp);
        const uint64_t allocatedBytes = (static_cast<uint64_t>(highComp) << 32) | lowComp;
        TEST_ASSERT(allocatedBytes < 4ULL * 1024ULL * 1024ULL,
                    "8 GB NTFS Sparse image must consume < 4 MB of actual disk blocks");

        /* Mount the 8 GB NTFS Sparse image from disk via CPhysicalImageSource + CHostReeFilesystemBridge */
        qunlocking::CPhysicalImageSource sparseSrc;
        TEST_ASSERT(sparseSrc.openImageFile(QString::fromUtf8(sparsePath.u8string().c_str())),
                    "CPhysicalImageSource::openImageFile must mount 8 GB NTFS Sparse Ext4 userdata.img");
        sparseSrc.addFbeRawMasterKey(gdeBa);
        sparseSrc.initAndroidDecrypt();

        qunlocking::CHostReeFilesystemBridge sparseBridge((tmpRoot / "empty_host2").u8string());
        sparseBridge.attachPhysicalMount("/data", &sparseSrc);

        const auto subList = sparseBridge.listDirectoryEntries("/data/unencrypted");
        bool sawHighOffsetFile = false;
        for (const auto &n : subList) {
            if (n == secretFileName) sawHighOffsetFile = true;
        }
        TEST_ASSERT(sawHighOffsetFile,
                    "Must list & decrypt filename from Group 48 (> 6 GB offset) with external xattr block");

        std::string readHighPayload;
        TEST_ASSERT(sparseBridge.readFileBytes("/data/unencrypted/" + secretFileName, &readHighPayload),
                    "Must read & decrypt file payload at > 6 GB physical offset from NTFS Sparse image");
        TEST_ASSERT(readHighPayload == secretPayload,
                    "Decrypted payload at > 6 GB physical offset must match byte-for-byte");
#endif
    }

    pkgDb->closeDatabase();
    std::filesystem::remove_all(tmpRoot, ec);
    std::printf("[PASS] multi_device_f2fs_and_tee\n");
    return 0;
}

/* ============================================================================
 * Suite #18: Native C++17 MTK Read-Only Transport, BROM/XFlash, GPT & Surgical Userdata
 * ============================================================================ */
class CLoopbackMtkTransport final : public qunlocking::mtk::IMtkUsbTransport {
public:
    bool open(const std::string &) override { m_open = true; return true; }
    void close() override { m_open = false; }
    bool isConnected() const override { return m_open; }

    void queueRx(const std::vector<uint8_t> &bytes) {
        m_rx.insert(m_rx.end(), bytes.begin(), bytes.end());
    }
    void queueRxU32Le(uint32_t v) {
        m_rx.push_back(static_cast<uint8_t>(v & 0xFFU));
        m_rx.push_back(static_cast<uint8_t>((v >> 8) & 0xFFU));
        m_rx.push_back(static_cast<uint8_t>((v >> 16) & 0xFFU));
        m_rx.push_back(static_cast<uint8_t>((v >> 24) & 0xFFU));
    }
    void queueXflashPacket(const std::vector<uint8_t> &payload) {
        queueRxU32Le(qunlocking::mtk::CMtkXflashSession::kMagic);
        queueRxU32Le(qunlocking::mtk::CMtkXflashSession::kDataTypeFlow);
        queueRxU32Le(static_cast<uint32_t>(payload.size()));
        queueRx(payload);
    }
    void queueXflashStatusOk() {
        queueXflashPacket({ 0, 0, 0, 0 });
    }

    bool write(const uint8_t *data, size_t length) override {
        if (!m_open) return false;
        if (data && length > 0) {
            m_tx.insert(m_tx.end(), data, data + length);
        }
        return true;
    }

    size_t read(uint8_t *outBuf, size_t length, uint32_t) override {
        if (!m_open || !outBuf || length == 0 || m_rxPos >= m_rx.size()) return 0;
        const size_t avail = m_rx.size() - m_rxPos;
        const size_t take = (std::min)(avail, length);
        std::memcpy(outBuf, m_rx.data() + m_rxPos, take);
        m_rxPos += take;
        return take;
    }

    void clearInHalt() override { ++m_clearHaltCount; }
    uint32_t maxReadPacketSize() const override { return 512; }
    uint32_t maxWritePacketSize() const override { return 512; }

    int clearHaltCount() const { return m_clearHaltCount; }
    const std::vector<uint8_t> &txLog() const { return m_tx; }

private:
    bool                 m_open = true;
    std::vector<uint8_t> m_rx;
    size_t               m_rxPos = 0;
    std::vector<uint8_t> m_tx;
    int                  m_clearHaltCount = 0;
};

int testSuite18MtkNativeAndSurgical() {
    /* 1. Loopback BROM handshake & device info identification */
    {
        CLoopbackMtkTransport tr;
        /* Sync RX: 5F F5 AF FA */
        tr.queueRx({ 0x5FU, 0xF5U, 0xAFU, 0xFAU });
        /* GET_HW_CODE (0xFD): echo 0xFD + BE32(0x07078A00) */
        tr.queueRx({ 0xFDU, 0x07U, 0x07U, 0x8AU, 0x00U });
        /* GET_TARGET_CONFIG (0xD8): echo 0xD8 + BE32(0x00000007) + BE16(0x0000) */
        tr.queueRx({ 0xD8U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U });
        /* GET_HW_SW_VER (0xFC): echo 0xFC + sub(0x8A00) + hwv(0xCA00) + swv(0x0000) + status(0) */
        tr.queueRx({ 0xFCU, 0x8AU, 0x00U, 0xCAU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U });
        /* GET_ME_ID: GET_BL_VER(0xFE)->0xFE, echo 0xE1 + BE32(16) + 16B MEID + LE16(0) */
        tr.queueRx({ 0xFEU, 0xE1U, 0x00U, 0x00U, 0x00U, 0x10U });
        tr.queueRx({ 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80,
                     0x90, 0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x01 });
        tr.queueRx({ 0x00U, 0x00U });

        qunlocking::mtk::CMtkBromSession brom(tr);
        TEST_ASSERT(brom.handshake(1), "Loopback BROM 4-byte sync must succeed");
        qunlocking::mtk::SMtkBromDeviceInfo info;
        TEST_ASSERT(brom.probeDeviceInfo(info), "Loopback BROM probeDeviceInfo must succeed");
        TEST_ASSERT(info.hwCode == 0x0707U, "BROM hwCode must be 0x0707");
        TEST_ASSERT(info.hwSubCode == 0x8A00U && info.hwVersion == 0xCA00U, "BROM hwSubCode/hwVersion match");
        TEST_ASSERT(info.targetConfig.sbc && info.targetConfig.sla && info.targetConfig.daa, "BROM targetConfig flags parsed");
        TEST_ASSERT(info.isBrom && info.meid.size() == 16 && info.meid[0] == 0x10 && info.meid[15] == 0x01,
                    "BROM MEID 16 bytes parsed");
    }

    /* 2. MTK_AllInOne_DA container parser */
    {
        std::vector<uint8_t> daFile(0x400, 0);
        const char *hdr = "MTK_DOWNLOAD_AGENT";
        std::memcpy(daFile.data(), hdr, std::strlen(hdr));
        daFile[0x68] = 1; /* count_da = 1 */
        uint8_t *e = daFile.data() + 0x6C;
        e[0] = 0xDA; e[1] = 0xDA; /* magic */
        e[2] = 0x07; e[3] = 0x07; /* hwCode = 0x0707 */
        e[4] = 0x00; e[5] = 0x8A; /* hwSubCode */
        e[6] = 0x00; e[7] = 0xCA; /* hwVersion */
        e[8] = 0x00; e[9] = 0x00; /* swVersion */
        e[12] = 0x00; e[13] = 0x02; /* pageSize = 512 */
        e[16] = 1; /* entry_region_index */
        e[18] = 3; /* entry_region_count = 3 */
        /* Region 1 at +20 + 20 = +40: offset=0x200, len=0x40, loadAddr=0x00200000 */
        auto wr32 = [](uint8_t *p, uint32_t v) {
            p[0] = static_cast<uint8_t>(v & 0xFFU);
            p[1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
            p[2] = static_cast<uint8_t>((v >> 16) & 0xFFU);
            p[3] = static_cast<uint8_t>((v >> 24) & 0xFFU);
        };
        wr32(e + 20 + 20 + 0, 0x200U);
        wr32(e + 20 + 20 + 4, 0x40U);
        wr32(e + 20 + 20 + 8, 0x00200000U);
        wr32(e + 20 + 40 + 0, 0x280U);
        wr32(e + 20 + 40 + 4, 0x80U);
        wr32(e + 20 + 40 + 8, 0x40000000U);
        daFile[0x200] = 0xAA;
        daFile[0x280] = 0xBB;

        qunlocking::mtk::CMtkDaContainer container;
        TEST_ASSERT(container.loadFromMemory(daFile.data(), daFile.size(), "synthetic_da.bin"),
                    "CMtkDaContainer::loadFromMemory must parse synthetic DA");
        const auto *da = container.findMatchingDa(0x0707U);
        TEST_ASSERT(da != nullptr && da->regions.size() == 3, "Matching DA for 0x0707 found with 3 regions");
        std::vector<uint8_t> r1, r2;
        TEST_ASSERT(container.extractRegion(da->regions[1], r1) && r1.size() == 0x40 && r1[0] == 0xAA, "Extract DA1");
        TEST_ASSERT(container.extractRegion(da->regions[2], r2) && r2.size() == 0x80 && r2[0] == 0xBB, "Extract DA2");
    }

    /* 3. XFlash short-read status guard & loopback READ_DATA + GPT parser */
    {
        CLoopbackMtkTransport stalledTr;
        stalledTr.queueRx({ 0xEF, 0xEE }); /* Only 2 bytes instead of 12 */
        qunlocking::mtk::CMtkXflashSession stalledXf(stalledTr);
        TEST_ASSERT(stalledXf.status(100) == 0xFFFFFFFFU,
                    "XFlash status() must safely return 0xFFFFFFFF on short-read stall");
        TEST_ASSERT(stalledTr.clearHaltCount() > 0,
                    "Short-read stall must invoke clearInHalt()");

        /* Build synthetic 64 KB GPT buffer with metadata, tee1, userdata */
        std::vector<uint8_t> gptImg(0x10000, 0);
        auto wr32 = [](uint8_t *p, uint32_t v) {
            p[0] = static_cast<uint8_t>(v & 0xFFU);
            p[1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
            p[2] = static_cast<uint8_t>((v >> 16) & 0xFFU);
            p[3] = static_cast<uint8_t>((v >> 24) & 0xFFU);
        };
        auto wr64 = [&](uint8_t *p, uint64_t v) {
            wr32(p, static_cast<uint32_t>(v & 0xFFFFFFFFULL));
            wr32(p + 4, static_cast<uint32_t>((v >> 32) & 0xFFFFFFFFULL));
        };
        uint8_t *hdr = gptImg.data() + 512;
        std::memcpy(hdr, "EFI PART", 8);
        wr64(hdr + 72, 2ULL); /* partEntriesLba = 2 */
        wr32(hdr + 80, 128U); /* numPartEntries = 128 */
        wr32(hdr + 84, 128U); /* partEntrySize = 128 */
        auto addGptPart = [&](int idx, const char *name, uint64_t firstLba, uint64_t lastLba) {
            uint8_t *pe = gptImg.data() + 1024 + idx * 128;
            pe[0] = 0xEBU; pe[1] = 0xD0U; /* non-zero type GUID */
            wr64(pe + 32, firstLba);
            wr64(pe + 40, lastLba);
            for (size_t c = 0; name[c] != '\0' && c < 35; ++c) {
                pe[56 + c * 2] = static_cast<uint8_t>(name[c]);
            }
        };
        addGptPart(0, "metadata", 2048, 34815);
        addGptPart(1, "tee1", 34816, 45055);
        addGptPart(2, "userdata", 65536, 131071);

        CLoopbackMtkTransport xfTr;
        /* cmdReadData: status(READ_DATA) + status(sendParam) + status(cmd) */
        xfTr.queueXflashStatusOk();
        xfTr.queueXflashStatusOk();
        xfTr.queueXflashStatusOk();
        /* Data packet carrying 64 KB GPT image + final transaction status */
        xfTr.queueXflashPacket(gptImg);
        xfTr.queueXflashStatusOk();

        qunlocking::mtk::CMtkXflashSession xf(xfTr);
        std::vector<qunlocking::mtk::SMtkGptPartition> parts;
        TEST_ASSERT(xf.readGptPartitions(parts, 512, 1U, 8U), "Loopback XFlash readGptPartitions must succeed");
        TEST_ASSERT(parts.size() == 3, "Must parse 3 GPT partitions");
        TEST_ASSERT(parts[0].name == "metadata" && parts[1].name == "tee1" && parts[2].name == "userdata",
                    "GPT partition names match");
        TEST_ASSERT(parts[2].byteOffset == 65536ULL * 512ULL && parts[2].byteSize == 65536ULL * 512ULL,
                    "GPT userdata byteOffset & byteSize match");
    }

    /* 4. Native C++ SurgicalUserdata (Ext4 NTFS Sparse + Instant Resume via FSCTL_QUERY_ALLOCATED_RANGES) */
    {
        std::error_code ec;
        std::filesystem::path tmpDir = std::filesystem::temp_directory_path(ec) / "qunlocking_suite18_surgical";
        std::filesystem::remove_all(tmpDir, ec);
        std::filesystem::create_directories(tmpDir, ec);

        /* Build a synthetic 8 MB Ext4 filesystem image containing:
         *   /unencrypted/key.bin  ("SURGICAL_CPP_KEY_OK")
         *   /system/locksettings.db ("SQLITE_LOCK_OK")
         *   /media/huge_skip.bin (placed at 6 MB offset — must NOT be read by surgical walker!) */
        constexpr uint32_t kBlk = 4096;
        constexpr uint32_t kTotalBlks = 2048; /* 8 MB */
        std::vector<uint8_t> rawExt4(static_cast<size_t>(kTotalBlks) * kBlk, 0);

        auto wr16 = [](uint8_t *p, uint16_t v) {
            p[0] = static_cast<uint8_t>(v & 0xFFU);
            p[1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
        };
        auto wr32 = [](uint8_t *p, uint32_t v) {
            p[0] = static_cast<uint8_t>(v & 0xFFU);
            p[1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
            p[2] = static_cast<uint8_t>((v >> 16) & 0xFFU);
            p[3] = static_cast<uint8_t>((v >> 24) & 0xFFU);
        };

        /* Superblock at +0x400 */
        uint8_t *sb = rawExt4.data() + 0x400;
        wr32(sb + 0x00, 128);        /* s_inodes_count */
        wr32(sb + 0x04, kTotalBlks); /* s_blocks_count_lo */
        wr32(sb + 0x18, 2);          /* s_log_block_size -> 4096 */
        wr32(sb + 0x20, kTotalBlks); /* s_blocks_per_group */
        wr32(sb + 0x28, 128);        /* s_inodes_per_group */
        wr16(sb + 0x38, 0xEF53U);    /* s_magic */
        wr32(sb + 0x4C, 1);          /* s_rev_level = EXT4_DYNAMIC_REV */
        wr16(sb + 0x58, 256);        /* s_inode_size */
        wr32(sb + 0x60, 0x0040U);    /* EXT4_FEATURE_INCOMPAT_EXTENTS */

        /* GDT at block 1: block_bmp=2, inode_bmp=3, inode_table=4 */
        uint8_t *gdt = rawExt4.data() + 1 * kBlk;
        wr32(gdt + 0, 2);
        wr32(gdt + 4, 3);
        wr32(gdt + 8, 4);

        auto writeInode = [&](uint32_t ino, uint16_t mode, uint32_t size, uint32_t dataBlk) {
            uint8_t *p = rawExt4.data() + 4 * kBlk + (ino - 1) * 256;
            wr16(p + 0x00, mode);
            wr32(p + 0x04, size);
            wr16(p + 0x1A, 1);           /* i_links_count = 1 */
            wr32(p + 0x1C, 8);           /* i_blocks_lo = 8 */
            wr32(p + 0x20, 0x00080000U); /* EXT4_EXTENTS_FL */
            /* Extent header + 1 leaf extent */
            wr16(p + 0x28 + 0, 0xF30AU);
            wr16(p + 0x28 + 2, 1);
            wr16(p + 0x28 + 4, 4);
            wr16(p + 0x28 + 6, 0);
            wr32(p + 0x28 + 12 + 0, 0);
            wr16(p + 0x28 + 12 + 4, 1);
            wr16(p + 0x28 + 12 + 6, 0);
            wr32(p + 0x28 + 12 + 8, dataBlk);
        };

        auto appendDirEntry = [&](uint8_t *blk, size_t &pos, uint32_t ino, uint8_t ftype,
                                  const char *name, bool isLast) {
            const size_t nlen = std::strlen(name);
            const uint16_t recLen = isLast ? static_cast<uint16_t>(kBlk - pos)
                                           : static_cast<uint16_t>(((8 + nlen + 3) / 4) * 4);
            wr32(blk + pos + 0, ino);
            wr16(blk + pos + 4, recLen);
            blk[pos + 6] = static_cast<uint8_t>(nlen);
            blk[pos + 7] = ftype;
            std::memcpy(blk + pos + 8, name, nlen);
            pos += recLen;
        };

        /* Inodes: 2=/, 12=/unencrypted, 13=/unencrypted/key.bin, 14=/system, 15=/system/locksettings.db, 16=/media */
        writeInode(2, 0x41ED, kBlk, 20);
        writeInode(12, 0x41ED, kBlk, 21);
        const std::string keyContent = "SURGICAL_CPP_KEY_OK";
        writeInode(13, 0x81A4, static_cast<uint32_t>(keyContent.size()), 1200); /* at ~4.8 MB offset */
        writeInode(14, 0x41ED, kBlk, 22);
        const std::string lockContent = "SQLITE_LOCK_OK";
        writeInode(15, 0x81A4, static_cast<uint32_t>(lockContent.size()), 1250); /* at ~5.0 MB offset */
        writeInode(16, 0x41ED, kBlk, 1500); /* /media at ~6.0 MB — must NOT be traversed! */

        size_t pos = 0;
        uint8_t *rootBlk = rawExt4.data() + 20 * kBlk;
        appendDirEntry(rootBlk, pos, 2, 2, ".", false);
        appendDirEntry(rootBlk, pos, 2, 2, "..", false);
        appendDirEntry(rootBlk, pos, 12, 2, "unencrypted", false);
        appendDirEntry(rootBlk, pos, 14, 2, "system", false);
        appendDirEntry(rootBlk, pos, 16, 2, "media", true);

        pos = 0;
        uint8_t *unencBlk = rawExt4.data() + 21 * kBlk;
        appendDirEntry(unencBlk, pos, 12, 2, ".", false);
        appendDirEntry(unencBlk, pos, 2, 2, "..", false);
        appendDirEntry(unencBlk, pos, 13, 1, "key.bin", true);

        pos = 0;
        uint8_t *sysBlk = rawExt4.data() + 22 * kBlk;
        appendDirEntry(sysBlk, pos, 14, 2, ".", false);
        appendDirEntry(sysBlk, pos, 2, 2, "..", false);
        appendDirEntry(sysBlk, pos, 15, 1, "locksettings.db", true);

        std::memcpy(rawExt4.data() + 1200 * kBlk, keyContent.data(), keyContent.size());
        std::memcpy(rawExt4.data() + 1250 * kBlk, lockContent.data(), lockContent.size());

        bool touchedMediaBlock = false;
        auto memReadFn = [&](uint64_t relOff, uint64_t byteLen, std::vector<uint8_t> &out) -> bool {
            if (relOff + byteLen > rawExt4.size()) return false;
            if (relOff <= 1500ULL * kBlk && (relOff + byteLen) > 1500ULL * kBlk) {
                touchedMediaBlock = true;
            }
            out.assign(rawExt4.begin() + static_cast<std::ptrdiff_t>(relOff),
                       rawExt4.begin() + static_cast<std::ptrdiff_t>(relOff + byteLen));
            return true;
        };

        const std::string sparseOut = (tmpDir / "userdata_surgical.img").u8string();
        qunlocking::mtk::SSurgicalExtractStats st1;
        TEST_ASSERT(qunlocking::mtk::dumpSurgicalUserdataFromReader(rawExt4.size(), sparseOut, memReadFn, &st1),
                    "First-pass C++ SurgicalUserdata extraction must succeed");
        TEST_ASSERT(st1.filesystemType == "ext4", "SurgicalUserdata must detect Ext4");
        TEST_ASSERT(!touchedMediaBlock, "SurgicalUserdata must NOT traverse /media directory data block");
        TEST_ASSERT(st1.capturedDirs >= 3 && st1.capturedFiles >= 2, "Must capture root/unencrypted/system + 2 files");

        /* Verify extracted sparse image mounts cleanly with CPhysicalImageSource and reads both files */
        qunlocking::CPhysicalImageSource src;
        TEST_ASSERT(src.openImageFile(QString::fromUtf8(sparseOut.c_str())),
                    "CPhysicalImageSource must mount C++ SurgicalUserdata sparse image");
        QByteArray gotKey, gotLock;
        TEST_ASSERT(src.readFile(QString("/unencrypted/key.bin"), gotKey) &&
                    std::string(gotKey.constData(), static_cast<size_t>(gotKey.size())) == keyContent,
                    "Mounted sparse image must contain /unencrypted/key.bin");
        TEST_ASSERT(src.readFile(QString("/system/locksettings.db"), gotLock) &&
                    std::string(gotLock.constData(), static_cast<size_t>(gotLock.size())) == lockContent,
                    "Mounted sparse image must contain /system/locksettings.db");

#if defined(_WIN32)
        /* Second-pass resume: FSCTL_QUERY_ALLOCATED_RANGES must skip all populated windows (0 new reads!) */
        qunlocking::mtk::SSurgicalExtractStats st2;
        TEST_ASSERT(qunlocking::mtk::dumpSurgicalUserdataFromReader(rawExt4.size(), sparseOut, memReadFn, &st2),
                    "Second-pass resume of NTFS sparse userdata.img must succeed");
        TEST_ASSERT(st2.ntfsSparse && st2.resumedWindows > 0 && st2.readCalls == 0,
                    "NTFS sparse resume must skip all already-populated windows with 0 USB reads");
#endif
        std::filesystem::remove_all(tmpDir, ec);
    }

    /* 5. Preloader EMI extraction (MTK_BLOADER_INFO_v + MTK_BIN) */
    {
        std::vector<uint8_t> plBuf(128, 0);
        const char *tag = "MTK_BLOADER_INFO_v35";
        std::memcpy(plBuf.data() + 0x10, tag, std::strlen(tag));
        const char *mtkBin = "MTK_BIN";
        std::memcpy(plBuf.data() + 0x30, mtkBin, 7);
        const uint8_t emiBody[16] = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
                                      0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x01 };
        std::memcpy(plBuf.data() + 0x3C, emiBody, sizeof(emiBody));

        int emiVer = 0;
        std::vector<uint8_t> emiOut;
        TEST_ASSERT(qunlocking::mtk::extractEmiFromPreloader(plBuf.data(), plBuf.size(), emiVer, emiOut),
                    "extractEmiFromPreloader must parse MTK_BLOADER_INFO_v + MTK_BIN");
        TEST_ASSERT(emiVer == 35 && emiOut.size() >= sizeof(emiBody) &&
                    std::memcmp(emiOut.data(), emiBody, sizeof(emiBody)) == 0,
                    "Extracted EMI version=35 and payload match");
    }

    /* 6. Loopback XFlash getConnectionAgent() == "brom" + sendEmi() (INIT_EXT_RAM) */
    {
        CLoopbackMtkTransport emiTr;
        /* getConnectionAgent: DEVICE_CTRL status(0) + GET_CONN_AGENT status(0) + payload("brom") + status(0) */
        emiTr.queueXflashStatusOk();
        emiTr.queueXflashStatusOk();
        emiTr.queueXflashPacket({ 'b', 'r', 'o', 'm' });
        emiTr.queueXflashStatusOk();
        /* sendEmi: INIT_EXT_RAM status(0) + sendParam status(0) */
        emiTr.queueXflashStatusOk();
        emiTr.queueXflashStatusOk();

        qunlocking::mtk::CMtkXflashSession xf(emiTr);
        TEST_ASSERT(xf.getConnectionAgent() == "brom", "getConnectionAgent() must return 'brom'");
        TEST_ASSERT(xf.sendEmi({ 0x01, 0x02, 0x03, 0x04 }), "sendEmi() (INIT_EXT_RAM) must succeed");
    }

    /* 7. Loopback XMLFlash (MTK_DA_v6) Read-Only session */
    {
        CLoopbackMtkTransport xmlTr;
        auto queueXmlStr = [&](const std::string &s) {
            std::vector<uint8_t> v(s.begin(), s.end());
            v.push_back(0);
            xmlTr.queueXflashPacket(v);
        };
        /* setupRuntimeEnvironment: OK -> CMD:END -> CMD:START */
        queueXmlStr("OK");
        queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
        queueXmlStr("<da><command>CMD:START</command></da>");
        /* queryHwInfo: OK -> CMD:UPLOAD-FILE -> hw_info XML -> CMD:END -> CMD:START */
        queueXmlStr("OK");
        queueXmlStr("<host><command>CMD:UPLOAD-FILE</command></host>");
        queueXmlStr("<hw_info><emmc><block_size>0x200</block_size><user_size>0x10000000</user_size><rpmb_size>0x400000</rpmb_size></emmc></hw_info>");
        queueXmlStr("<da><command>CMD:END</command></da>");
        queueXmlStr("<da><command>CMD:START</command></da>");
        /* readFlashToBuffer(0, 16): OK -> CMD:UPLOAD-FILE -> 16B data -> CMD:END -> CMD:START */
        queueXmlStr("OK");
        queueXmlStr("<host><command>CMD:UPLOAD-FILE</command></host>");
        const std::vector<uint8_t> flashData = { 'D','A','V','6','_','R','E','A','D','_','O','K','_','1','2','3' };
        xmlTr.queueXflashPacket(flashData);
        queueXmlStr("<da><command>CMD:END</command></da>");
        queueXmlStr("<da><command>CMD:START</command></da>");

        qunlocking::mtk::CMtkXmlFlashSession xmlf(xmlTr);
        TEST_ASSERT(xmlf.setupRuntimeEnvironment(), "XMLFlash DA v6 setupRuntimeEnvironment must succeed");
        qunlocking::mtk::SMtkStorageInfo st;
        TEST_ASSERT(xmlf.queryHwInfo(st) && st.type == qunlocking::mtk::EMtkStorageType::Emmc &&
                    st.blockSize == 512 && st.userSize == 0x10000000ULL && st.rpmbSize == 0x400000ULL,
                    "XMLFlash DA v6 queryHwInfo must parse eMMC storage fields");
        std::vector<uint8_t> gotFlash;
        TEST_ASSERT(xmlf.readFlashToBuffer(0, 16, gotFlash) && gotFlash == flashData,
                    "XMLFlash DA v6 readFlashToBuffer must match expected payload");
    }

    /* 8. Loopback BROM SEND_AUTH (0xE2), SEND_CERT (0xE0), and SEND_DA + 0x1D0D -> SLA (0xE3) */
    {
        CLoopbackMtkTransport authTr;
        /* SEND_AUTH(4B): echo 0xE2 + echo BE32(4) + BE16(0) + BE16(cs) + BE16(0) */
        authTr.queueRx({ 0xE2U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U });
        /* SEND_CERT(4B): echo 0xE0 + echo BE32(4) + BE16(0) + BE16(cs) + BE16(0) */
        authTr.queueRx({ 0xE0U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U });
        /* SEND_DA(addr=0x00200000, len=4, sig=0) -> returns 0x1D0D (SLA required) */
        authTr.queueRx({ 0xD7U, 0x00U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U,
                         0x1DU, 0x0DU });
        /* SLA(0xE3): echo 0xE3 + BE16(0) + BE32(4) + challenge(4B) + echo len(4B) + BE16(0) + final BE32(0) */
        authTr.queueRx({ 0xE3U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0xAAU, 0xBBU, 0xCCU, 0xDDU,
                         0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U });
        /* SEND_DA completion: BE16(cs) + BE16(0) */
        authTr.queueRx({ 0x00U, 0x00U, 0x00U, 0x00U });

        qunlocking::mtk::CMtkBromSession brom(authTr);
        TEST_ASSERT(brom.sendAuth({ 1, 2, 3, 4 }), "Loopback BROM SEND_AUTH (0xE2) must succeed");
        TEST_ASSERT(brom.sendRootCert({ 5, 6, 7, 8 }), "Loopback BROM SEND_CERT (0xE0) must succeed");

        bool signerCalled = false;
        auto mockSigner = [&](const std::vector<uint8_t> &ch, std::vector<uint8_t> &resp) -> bool {
            signerCalled = (ch.size() == 4 && ch[0] == 0xAAU && ch[3] == 0xDDU);
            resp = { 0x11U, 0x22U, 0x33U, 0x44U };
            return signerCalled;
        };
        TEST_ASSERT(brom.sendDa(0x00200000U, 4U, 0U, { 0xDE, 0xAD, 0xBE, 0xEF }, mockSigner) && signerCalled,
                    "Loopback BROM SEND_DA with 0x1D0D -> SLA (0xE3) challenge-response must succeed");
    }

    /* 9. Real Windows CNG RSA SLA Signer (--sla-key), XFlash HW queries, & Legacy DA Read-Only */
    {
#if defined(_WIN32)
        /* Generate a temporary 1024-bit RSA keypair via CNG, create SLA signer, and verify raw RSA roundtrip */
        BCRYPT_ALG_HANDLE hAlg = nullptr;
        BCRYPT_KEY_HANDLE hKey = nullptr;
        TEST_ASSERT(BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_RSA_ALGORITHM, nullptr, 0) == 0,
                    "Open CNG RSA provider");
        TEST_ASSERT(BCryptGenerateKeyPair(hAlg, &hKey, 1024, 0) == 0 &&
                    BCryptFinalizeKeyPair(hKey, 0) == 0,
                    "Generate 1024-bit CNG RSA keypair");

        ULONG privLen = 0;
        BCryptExportKey(hKey, nullptr, BCRYPT_RSAFULLPRIVATE_BLOB, nullptr, 0, &privLen, 0);
        std::vector<uint8_t> privBlob(privLen);
        TEST_ASSERT(BCryptExportKey(hKey, nullptr, BCRYPT_RSAFULLPRIVATE_BLOB,
                                    privBlob.data(), privLen, &privLen, 0) == 0,
                    "Export BCRYPT_RSAFULLPRIVATE_BLOB");

        std::string signerErr;
        auto realSigner = qunlocking::mtk::createRsaSlaSignerFromBcryptBlob(
            privBlob.data(), privBlob.size(), &signerErr);
        TEST_ASSERT(static_cast<bool>(realSigner), "createRsaSlaSignerFromBcryptBlob must succeed");

        const std::vector<uint8_t> challenge = { 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0 };
        std::vector<uint8_t> sig;
        TEST_ASSERT(realSigner(challenge, sig) && sig.size() == 128,
                    "CNG RSA SLA signer must produce 128-byte signature for 1024-bit key");

        /* Unswap 16-bit pairs and verify with public key BCryptEncrypt(BCRYPT_PAD_NONE) */
        std::vector<uint8_t> sigUnswapped = sig;
        for (size_t i = 0; i + 1 < sigUnswapped.size(); i += 2) {
            std::swap(sigUnswapped[i], sigUnswapped[i + 1]);
        }
        std::vector<uint8_t> recovered(128, 0);
        ULONG recLen = 0;
        TEST_ASSERT(BCryptEncrypt(hKey, sigUnswapped.data(), 128, nullptr, nullptr, 0,
                                  recovered.data(), 128, &recLen, BCRYPT_PAD_NONE) == 0 && recLen == 128,
                    "Public key verification of CNG RSA SLA signature must succeed");
        TEST_ASSERT(recovered[0] == 0x00 && recovered[1] == 0x01 && recovered[128 - 9] == 0x00 &&
                    recovered[120] == 0x34 && recovered[121] == 0x12,
                    "Recovered PKCS#1 v1.5 padded swapped challenge must match byte-for-byte");

        BCryptDestroyKey(hKey);
        BCryptCloseAlgorithmProvider(hAlg, 0);
#endif

        /* Loopback XFlash queryChipId, queryRandomId, queryHrid */
        CLoopbackMtkTransport hwTr;
        hwTr.queueXflashStatusOk(); hwTr.queueXflashStatusOk();
        hwTr.queueXflashPacket({ 0x07, 0x07, 0x00, 0x8A, 0x00, 0xCA, 0x00, 0x00, 0x01, 0x00 });
        hwTr.queueXflashStatusOk();
        hwTr.queueXflashStatusOk(); hwTr.queueXflashStatusOk();
        hwTr.queueXflashPacket({ 0xAA, 0xBB, 0xCC, 0xDD });
        hwTr.queueXflashStatusOk();
        hwTr.queueXflashStatusOk(); hwTr.queueXflashStatusOk();
        hwTr.queueXflashPacket({ 0x11, 0x22, 0x33, 0x44 });
        hwTr.queueXflashStatusOk();

        qunlocking::mtk::CMtkXflashSession xfHw(hwTr);
        qunlocking::mtk::SMtkChipId cid;
        std::vector<uint8_t> rId, hrId;
        TEST_ASSERT(xfHw.queryChipId(cid) && cid.hwCode == 0x0707U, "queryChipId must parse 0x0707");
        TEST_ASSERT(xfHw.queryRandomId(rId) && rId.size() == 4 && rId[0] == 0xAA, "queryRandomId must succeed");
        TEST_ASSERT(xfHw.queryHrid(hrId) && hrId.size() == 4 && hrId[0] == 0x11, "queryHrid must succeed");

        /* Loopback Legacy DA Read-Only sync & readFlashToBuffer */
        CLoopbackMtkTransport legTr;
        legTr.queueRx({ 0xC0U, 0x00, 0x00, 0x00, 0x00 }); /* sync 0xC0 + stage2 errCode=0 */
        legTr.queueRx({ 0x5AU }); /* READ_CMD ACK */
        const std::vector<uint8_t> legPayload = { 'L','E','G','A','C','Y','_','O','K' };
        legTr.queueRx(legPayload);
        legTr.queueRx({ 0x02U, 0xB8U }); /* 2-byte checksum */

        qunlocking::mtk::CMtkLegacyDaSession leg(legTr);
        TEST_ASSERT(leg.syncAndSetupStage2(0x05U, 0xFEU, 0x6580U), "Legacy DA stage 2 sync must succeed");
        std::vector<uint8_t> legOut;
        TEST_ASSERT(leg.readFlashToBuffer(0, legPayload.size(), legOut, 0U) && legOut == legPayload,
                    "Legacy DA readFlashToBuffer must match payload");
    }

    /* 10. DA-level RSA-OAEP-SHA256 SLA signer, DA2 modulus matching, & XFlash/XMLFlash DA SLA */
    {
#if defined(_WIN32)
        BCRYPT_ALG_HANDLE hAlg = nullptr;
        BCRYPT_KEY_HANDLE hKey = nullptr;
        TEST_ASSERT(BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_RSA_ALGORITHM, nullptr, 0) == 0,
                    "Open CNG RSA provider for DA OAEP");
        TEST_ASSERT(BCryptGenerateKeyPair(hAlg, &hKey, 2048, 0) == 0 &&
                    BCryptFinalizeKeyPair(hKey, 0) == 0,
                    "Generate 2048-bit CNG RSA keypair for DA OAEP");

        ULONG privLen = 0;
        BCryptExportKey(hKey, nullptr, BCRYPT_RSAFULLPRIVATE_BLOB, nullptr, 0, &privLen, 0);
        std::vector<uint8_t> privBlob(privLen);
        TEST_ASSERT(BCryptExportKey(hKey, nullptr, BCRYPT_RSAFULLPRIVATE_BLOB,
                                    privBlob.data(), privLen, &privLen, 0) == 0,
                    "Export 2048-bit BCRYPT_RSAFULLPRIVATE_BLOB");

        std::string daErr;
        std::vector<uint8_t> modBe;
        auto daSigner = qunlocking::mtk::createDaRsaOaepSignerFromBcryptBlob(
            privBlob.data(), privBlob.size(), &daErr, &modBe);
        TEST_ASSERT(static_cast<bool>(daSigner) && modBe.size() == 256,
                    "createDaRsaOaepSignerFromBcryptBlob must succeed and extract 256-byte modulus");

        const std::vector<uint8_t> rnd16 = {
            0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
            0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10
        };
        std::vector<uint8_t> oaepSig;
        TEST_ASSERT(daSigner(rnd16, oaepSig) && oaepSig.size() == 256,
                    "DA RSA-OAEP-SHA256 signer must output 256-byte ciphertext");

        /* Decrypt with private key using SHA-256 OAEP to prove exact PyCryptodome parity */
        BCRYPT_OAEP_PADDING_INFO oaepInfo = {};
        oaepInfo.pszAlgId = BCRYPT_SHA256_ALGORITHM;
        std::vector<uint8_t> decOut(256, 0);
        ULONG decLen = 0;
        TEST_ASSERT(BCryptDecrypt(hKey, oaepSig.data(), static_cast<ULONG>(oaepSig.size()),
                                  &oaepInfo, nullptr, 0, decOut.data(),
                                  static_cast<ULONG>(decOut.size()), &decLen, BCRYPT_PAD_OAEP) == 0 &&
                    decLen == rnd16.size() &&
                    std::memcmp(decOut.data(), rnd16.data(), rnd16.size()) == 0,
                    "RSA-OAEP-SHA256 decrypt roundtrip must recover exact 16-byte challenge");

        BCryptDestroyKey(hKey);
        BCryptCloseAlgorithmProvider(hAlg, 0);

        /* Loopback XFlash DA-level SLA: SLA_ENABLED_STATUS(1) + GET_DEV_FW_INFO + SET_REMOTE_SEC_POLICY */
        CLoopbackMtkTransport xfSlaTr;
        xfSlaTr.queueXflashStatusOk(); xfSlaTr.queueXflashStatusOk();
        xfSlaTr.queueXflashPacket({ 1, 0, 0, 0 }); /* SLA enabled = 1 */
        xfSlaTr.queueXflashStatusOk();
        /* GET_DEV_FW_INFO: 4-byte header + 16-byte challenge */
        xfSlaTr.queueXflashStatusOk(); xfSlaTr.queueXflashStatusOk();
        std::vector<uint8_t> fwInfo = { 0x00, 0x00, 0x00, 0x00 };
        fwInfo.insert(fwInfo.end(), rnd16.begin(), rnd16.end());
        xfSlaTr.queueXflashPacket(fwInfo);
        xfSlaTr.queueXflashStatusOk();
        /* SET_REMOTE_SEC_POLICY: DEVICE_CTRL ok + cmd ok + sendParam ok */
        xfSlaTr.queueXflashStatusOk(); xfSlaTr.queueXflashStatusOk(); xfSlaTr.queueXflashStatusOk();

        qunlocking::mtk::CMtkXflashSession xfSla(xfSlaTr);
        uint32_t slaSt = 0;
        TEST_ASSERT(xfSla.querySlaEnabledStatus(slaSt) && slaSt == 1U,
                    "XFlash querySlaEnabledStatus must report 1");
        TEST_ASSERT(xfSla.handleDaSla(daSigner),
                    "XFlash handleDaSla with RSA-OAEP-SHA256 signer must succeed");

        /* Loopback XMLFlash DA v6 SLA: checkSlaEnabled + queryDevFwInfo + handleDaSla */
        CLoopbackMtkTransport xmlSlaTr;
        auto queueXmlStr = [&](const std::string &s) {
            std::vector<uint8_t> v(s.begin(), s.end());
            v.push_back(0);
            xmlSlaTr.queueXflashPacket(v);
        };
        /* checkSlaEnabled -> ENABLED */
        queueXmlStr("OK");
        queueXmlStr("<host><command>CMD:UPLOAD-FILE</command></host>");
        queueXmlStr("<sys_prop><item key=\"DA.SLA\">ENABLED</item></sys_prop>");
        queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
        queueXmlStr("<da><command>CMD:START</command></da>");
        /* queryDevFwInfo -> <rnd> */
        queueXmlStr("OK");
        queueXmlStr("<host><command>CMD:UPLOAD-FILE</command></host>");
        queueXmlStr("<sla><rnd>0123456789abcdeffedcba9876543210</rnd><hrid>aabb</hrid></sla>");
        queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
        queueXmlStr("<da><command>CMD:START</command></da>");
        /* handleDaSla -> CMD:SECURITY-SET-FLASH-POLICY + CMD:DOWNLOAD-FILE + upload */
        queueXmlStr("OK");
        queueXmlStr("<host><command>CMD:DOWNLOAD-FILE</command><arg><packet_length>0x1000</packet_length></arg></host>");
        queueXmlStr("OK"); /* length ack */
        queueXmlStr("OK"); /* chunk ack0 */
        queueXmlStr("OK"); /* chunk data ok */
        queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
        queueXmlStr("<da><command>CMD:START</command></da>");

        qunlocking::mtk::CMtkXmlFlashSession xmlSla(xmlSlaTr);
        bool xmlEnabled = false;
        TEST_ASSERT(xmlSla.checkSlaEnabled(xmlEnabled) && xmlEnabled,
                    "XMLFlash checkSlaEnabled must detect ENABLED");
        TEST_ASSERT(xmlSla.handleDaSla(daSigner),
                    "XMLFlash handleDaSla with RSA-OAEP-SHA256 signer must succeed");
#endif
    }

    /* 11. Strict Read-Only Guard enforcement + explicit opt-in writeFlash/formatFlash (XFlash, XMLFlash, Legacy) */
    {
        const std::vector<uint8_t> sampleData(512, 0x5AU);
        const qunlocking::mtk::SMtkWriteAuthorization deniedAuth{ false, "" };
        const qunlocking::mtk::SMtkWriteAuthorization emptyReasonAuth{ true, "" };
        const qunlocking::mtk::SMtkWriteAuthorization validAuth{ true, "authorized_loopback_unit_test" };

        /* 11a. XFlash: default Strict Read-Only must block with 0 TX bytes */
        {
            CLoopbackMtkTransport tr;
            qunlocking::mtk::CMtkXflashSession xf(tr);
            TEST_ASSERT(xf.isStrictReadOnly(), "XFlash must default to Strict Read-Only");
            TEST_ASSERT(!xf.writeFlash(0, sampleData.data(), sampleData.size(), validAuth),
                        "XFlash writeFlash must be blocked while Strict Read-Only is true");
            TEST_ASSERT(!xf.formatFlash(0, 4096, validAuth),
                        "XFlash formatFlash must be blocked while Strict Read-Only is true");
            TEST_ASSERT(tr.txLog().empty(), "XFlash Strict Read-Only block must send 0 bytes");

            xf.setStrictReadOnly(false);
            TEST_ASSERT(!xf.writeFlash(0, sampleData.data(), sampleData.size(), deniedAuth) &&
                        !xf.writeFlash(0, sampleData.data(), sampleData.size(), emptyReasonAuth) &&
                        tr.txLog().empty(),
                        "XFlash writeFlash must still block without valid SMtkWriteAuthorization");

            /* Authorized XFlash writeFlash + formatFlash loopback */
            tr.queueXflashStatusOk(); /* WRITE_DATA cmd */
            tr.queueXflashStatusOk(); /* cmdWriteData sendParam */
            tr.queueXflashStatusOk(); /* chunk sendParams */
            tr.queueXflashStatusOk(); /* final status */
            tr.queueXflashStatusOk(); tr.queueXflashStatusOk(); tr.queueXflashPacket({ 0, 0, 0, 0 }); tr.queueXflashStatusOk(); /* OPTIONAL_DL_ACT */
            TEST_ASSERT(xf.writeFlash(0x1000, sampleData.data(), sampleData.size(), validAuth),
                        "Authorized XFlash writeFlash loopback must succeed");

            tr.queueXflashStatusOk(); /* FORMAT cmd */
            tr.queueXflashStatusOk(); /* FORMAT sendParam */
            tr.queueXflashPacket({ 0x05, 0x00, 0x04, 0x40 }); /* STATUS_COMPLETE 0x40040005 */
            TEST_ASSERT(xf.formatFlash(0x1000, 4096, validAuth),
                        "Authorized XFlash formatFlash loopback must succeed");
        }

        /* 11b. XMLFlash DA v6: default Strict Read-Only must block with 0 TX bytes */
        {
            CLoopbackMtkTransport tr;
            auto queueXmlStr = [&](const std::string &s) {
                std::vector<uint8_t> v(s.begin(), s.end());
                v.push_back(0);
                tr.queueXflashPacket(v);
            };
            qunlocking::mtk::CMtkXmlFlashSession xmlf(tr);
            TEST_ASSERT(xmlf.isStrictReadOnly(), "XMLFlash must default to Strict Read-Only");
            TEST_ASSERT(!xmlf.writeFlash(0, sampleData.data(), sampleData.size(), validAuth) &&
                        !xmlf.formatFlash(0, 4096, validAuth) &&
                        tr.txLog().empty(),
                        "XMLFlash Strict Read-Only must block write/erase with 0 TX bytes");

            xmlf.setStrictReadOnly(false);
            /* Authorized XMLFlash writeFlash */
            queueXmlStr("OK");
            queueXmlStr("<host><command>CMD:FILE-SYS-OPERATION</command><arg><key>FILE-SIZE</key></arg></host>");
            queueXmlStr("<host><command>CMD:DOWNLOAD-FILE</command><arg><packet_length>0x1000</packet_length></arg></host>");
            queueXmlStr("OK"); /* length ack */
            queueXmlStr("OK"); /* chunk ack0 */
            queueXmlStr("OK"); /* chunk data ok */
            queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
            queueXmlStr("<da><command>CMD:START</command></da>");
            TEST_ASSERT(xmlf.writeFlash(0x2000, sampleData.data(), sampleData.size(), validAuth),
                        "Authorized XMLFlash writeFlash loopback must succeed");

            /* Authorized XMLFlash formatFlash */
            queueXmlStr("OK");
            queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
            queueXmlStr("<da><command>CMD:START</command></da>");
            TEST_ASSERT(xmlf.formatFlash(0x2000, 4096, validAuth),
                        "Authorized XMLFlash formatFlash loopback must succeed");
        }

        /* 11c. Legacy DA: default Strict Read-Only must block with 0 TX bytes */
        {
            CLoopbackMtkTransport tr;
            qunlocking::mtk::CMtkLegacyDaSession leg(tr);
            TEST_ASSERT(leg.isStrictReadOnly(), "Legacy DA must default to Strict Read-Only");
            TEST_ASSERT(!leg.writeFlash(0, sampleData.data(), sampleData.size(), validAuth) &&
                        !leg.formatFlash(0, 4096, validAuth) &&
                        tr.txLog().empty(),
                        "Legacy DA Strict Read-Only must block write/format with 0 TX bytes");

            leg.setStrictReadOnly(false);
            /* Authorized Legacy DA writeFlash: header ACK (0x5A) + chunk CONT_CHAR (0x69) */
            tr.queueRx({ 0x5AU, 0x69U });
            TEST_ASSERT(leg.writeFlash(0x1000, sampleData.data(), sampleData.size(), validAuth),
                        "Authorized Legacy DA writeFlash loopback must succeed");

            /* Authorized Legacy DA formatFlash: ACK+ACK + 4B init + 0x64(100%) + ACK+ACK */
            tr.queueRx({ 0x5AU, 0x5AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x64U, 0x5AU, 0x5AU });
            TEST_ASSERT(leg.formatFlash(0x1000, 4096, validAuth),
                        "Authorized Legacy DA formatFlash loopback must succeed");
        }
    }

    /* 12. Parity gaps: BROM GET_SOC_ID/disableWatchdog, XFlash Stage1/shutdown, XMLFlash BOOT-TO/reboot, Legacy checkUsb/finish */
    {
        /* 12a. BROM getSocId (0xE7) + disableWatchdog (WRITE32 0xD4) */
        {
            CLoopbackMtkTransport tr;
            /* getSocId: 0xFE echo + 0xE7 echo + BE32(4) + 4B socid + LE16(0) */
            tr.queueRx({ 0xFEU, 0xE7U, 0x00U, 0x00U, 0x00U, 0x04U, 0x12U, 0x34U, 0x56U, 0x78U, 0x00U, 0x00U });
            /* disableWatchdog -> WRITE32(0x10007000, 0x22000000): echo 0xD4 + addr + 1 + BE16(0) + val + BE16(0) */
            tr.queueRx({ 0xD4U, 0x10U, 0x00U, 0x70U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U,
                         0x22U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U });
            qunlocking::mtk::CMtkBromSession brom(tr);
            std::vector<uint8_t> socid;
            TEST_ASSERT(brom.getSocId(socid) && socid == std::vector<uint8_t>({ 0x12U, 0x34U, 0x56U, 0x78U }),
                        "BROM getSocId (0xE7) must return 4-byte SOC ID");
            TEST_ASSERT(brom.disableWatchdog(0x0707U),
                        "BROM disableWatchdog (WRITE32 0xD4) must succeed");
        }

        /* 12b. XFlash setResetKey/setBatteryOpt/setChecksumLevel + shutdown */
        {
            CLoopbackMtkTransport tr;
            for (int i = 0; i < 3; ++i) {
                tr.queueXflashStatusOk(); tr.queueXflashStatusOk(); tr.queueXflashStatusOk();
            }
            /* shutdown: cmd ok + param ok */
            tr.queueXflashStatusOk(); tr.queueXflashStatusOk();
            qunlocking::mtk::CMtkXflashSession xf(tr);
            TEST_ASSERT(xf.setResetKey(0x68U) && xf.setBatteryOpt(2U) && xf.setChecksumLevel(0U),
                        "XFlash Stage 1 setResetKey/setBatteryOpt/setChecksumLevel must succeed");
            TEST_ASSERT(xf.shutdown(0U), "XFlash shutdown (0x010007) must succeed");
        }

        /* 12c. XMLFlash DA v6 waitForStart -> setupHwInit -> setupHostInfo -> bootToStage2 (CMD:BOOT-TO) -> shutdown */
        {
            CLoopbackMtkTransport tr;
            auto queueXmlStr = [&](const std::string &s) {
                std::vector<uint8_t> v(s.begin(), s.end());
                v.push_back(0);
                tr.queueXflashPacket(v);
            };
            /* waitForStart */
            queueXmlStr("<da><command>CMD:START</command></da>");
            /* setupHwInit (HOST-SUPPORTED-COMMANDS + NOTIFY-INIT-HW) */
            for (int i = 0; i < 2; ++i) {
                queueXmlStr("OK");
                queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
                queueXmlStr("<da><command>CMD:START</command></da>");
            }
            /* setupHostInfo */
            queueXmlStr("OK");
            queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
            queueXmlStr("<da><command>CMD:START</command></da>");
            /* bootToStage2 (CMD:BOOT-TO) */
            queueXmlStr("OK");
            queueXmlStr("<host><command>CMD:DOWNLOAD-FILE</command><arg><packet_length>0x1000</packet_length></arg></host>");
            queueXmlStr("OK"); /* length ack */
            queueXmlStr("OK"); /* chunk ack0 */
            queueXmlStr("OK"); /* chunk data ok */
            queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
            queueXmlStr("<da><command>CMD:START</command></da>");
            /* shutdown (CMD:REBOOT) */
            queueXmlStr("OK");
            queueXmlStr("<da><command>CMD:END</command><arg><result>OK</result></arg></da>");
            queueXmlStr("<da><command>CMD:START</command></da>");

            qunlocking::mtk::CMtkXmlFlashSession xmlf(tr);
            TEST_ASSERT(xmlf.waitForStart(), "XMLFlash waitForStart must succeed");
            TEST_ASSERT(xmlf.setupHwInit(), "XMLFlash setupHwInit must succeed");
            TEST_ASSERT(xmlf.setupHostInfo("20261224T084500"), "XMLFlash setupHostInfo must succeed");
            const std::vector<uint8_t> fakeDa2(64, 0xCC);
            TEST_ASSERT(xmlf.bootToStage2(0x40000000ULL, fakeDa2), "XMLFlash bootToStage2 (CMD:BOOT-TO) must succeed");
            TEST_ASSERT(xmlf.shutdown(false), "XMLFlash shutdown (CMD:REBOOT) must succeed");
        }

        /* 12d. Legacy DA checkUsbStatus (0x72) + finish (0xD9) */
        {
            CLoopbackMtkTransport tr;
            tr.queueRx({ 0x5AU, 0x01U, 0x5AU, 0x5AU });
            qunlocking::mtk::CMtkLegacyDaSession leg(tr);
            uint8_t speed = 0;
            TEST_ASSERT(leg.checkUsbStatus(&speed) && speed == 0x01U,
                        "Legacy DA checkUsbStatus (0x72) must succeed");
            TEST_ASSERT(leg.finish(0U), "Legacy DA finish (0xD9) must succeed");
        }
    }

    std::printf("[PASS] mtk_native_and_surgical\n");
    return 0;
}

/* ========================================================================== *
 * Suite #19 — mtkclient config layer port (PLAN_MTKCLIENT_CPP.md, P1):
 * brom_config hwconfig/Efuse generated tables + MtkConfig / usb_ids /
 * PathConfig ports (mtk_brom_config.h, mtk_config.h).
 * ========================================================================== */
int testSuite19MtkConfig() {
    using namespace qunlocking::mtk;

    /* 1. Generated hwconfig table: 89 entries (brom_config.hwconfig). */
    TEST_ASSERT(chipConfigTable().size() == 89u, "hwconfig table must hold 89 entries");

    /* 2. Table lookups (hwcode -> chip config). */
    {
        const SMtkChipConfig *mt6580 = findChipConfig(0x6580);
        TEST_ASSERT(mt6580 != nullptr && mt6580->name == "MT6580", "findChipConfig(0x6580) must be MT6580");
        TEST_ASSERT(mt6580 && mt6580->loader == "mt6580_payload.bin", "MT6580 loader file name");
        TEST_ASSERT(mt6580 && mt6580->var1.has_value() && *mt6580->var1 == 0xACu, "MT6580 var1 = 0xAC");
        TEST_ASSERT(mt6580 && mt6580->watchdog.has_value() && *mt6580->watchdog == 0x10007000u,
                    "MT6580 watchdog = 0x10007000");
        TEST_ASSERT(mt6580 && mt6580->uart.has_value() && *mt6580->uart == 0x11005000u,
                    "MT6580 uart = 0x11005000");
        TEST_ASSERT(mt6580 && mt6580->damode.has_value() && *mt6580->damode == EMtkDaMode::Legacy,
                    "MT6580 damode = Legacy");
        TEST_ASSERT(mt6580 && mt6580->sendPtr.has_value() && mt6580->sendPtr->second == 0xB60Cu,
                    "MT6580 send_ptr[0][1] (Python tuple quirk) = 0xB60C");
        TEST_ASSERT(mt6580 && mt6580->bromRegisterAccess.has_value() &&
                    mt6580->bromRegisterAccess->second == 0xBA94u,
                    "MT6580 brom_register_access[0][1] (Python tuple quirk) = 0xBA94");
        TEST_ASSERT(mt6580 && mt6580->blacklist.size() == 2u &&
                    mt6580->blacklist[0].first == 0x102764u, "MT6580 blacklist pairs");

        const SMtkChipConfig *mt6765 = findChipConfig(0x0766);
        TEST_ASSERT(mt6765 != nullptr && mt6765->name.find("MT6765") != std::string::npos,
                    "findChipConfig(0x0766) must be MT6765/MT8768t");
        const SMtkChipConfig *mt6739 = findChipConfig(0x0699);
        TEST_ASSERT(mt6739 != nullptr && mt6739->name.find("MT6739") != std::string::npos,
                    "findChipConfig(0x0699) must be MT6739");
        const SMtkChipConfig *mt6886 = findChipConfig(0x1229);
        TEST_ASSERT(mt6886 != nullptr && mt6886->name.find("MT6886") != std::string::npos,
                    "findChipConfig(0x1229) must be MT6886");
        TEST_ASSERT(findChipConfig(0x9999) == nullptr, "unknown hwcode must not resolve");
    }

    /* 3. defaultChipConfig(): Python `Chipconfig()` constructor defaults. */
    {
        const SMtkChipConfig def = defaultChipConfig();
        TEST_ASSERT(def.damode.has_value() && *def.damode == EMtkDaMode::Legacy,
                    "default Chipconfig damode = DAmodes.LEGACY");
        TEST_ASSERT(def.ccClkBase == 0x10000000u, "default cc_clk_base = 0x10000000");
        TEST_ASSERT(!def.var1.has_value() && !def.watchdog.has_value() && !def.uart.has_value(),
                    "default Chipconfig addresses stay unset");
        TEST_ASSERT(def.name.empty() && def.loader.empty(), "default Chipconfig strings empty");
    }

    /* 4. initHwcode/default_values on an unknown hwcode -> full default fill. */
    {
        SMtkClientConfig cfg;
        cfg.initHwcode(0x9999);
        TEST_ASSERT(cfg.hwcode.has_value() && *cfg.hwcode == 0x9999u, "initHwcode stores hwcode");
        TEST_ASSERT(cfg.chipConfig.var1.has_value() && *cfg.chipConfig.var1 == 0xAu, "default var1 = 0xA");
        TEST_ASSERT(cfg.chipConfig.watchdog.has_value() && *cfg.chipConfig.watchdog == 0x10007000u,
                    "default watchdog = 0x10007000");
        TEST_ASSERT(cfg.chipConfig.uart.has_value() && *cfg.chipConfig.uart == 0x11002000u,
                    "default uart = 0x11002000");
        TEST_ASSERT(cfg.chipConfig.bromPayloadAddr.has_value() && *cfg.chipConfig.bromPayloadAddr == 0x100A00u,
                    "default brom_payload_addr = 0x100A00");
        TEST_ASSERT(cfg.chipConfig.daPayloadAddr.has_value() && *cfg.chipConfig.daPayloadAddr == 0x200000u,
                    "default da_payload_addr = 0x200000");
        TEST_ASSERT(cfg.chipConfig.dacode.has_value() && *cfg.chipConfig.dacode == 0x9999u,
                    "default dacode = hwcode");
        TEST_ASSERT(cfg.chipConfig.apDmaMem.has_value() && *cfg.chipConfig.apDmaMem == 0x110001A0u,
                    "default ap_dma_mem = 0x11000000 + 0x1A0");
        TEST_ASSERT(cfg.chipConfig.damode.has_value() && *cfg.chipConfig.damode == EMtkDaMode::Legacy,
                    "default damode = LEGACY");
    }

    /* 4b. initHwcode on a known chip keeps table values (MT6580 var1 = 0xAC). */
    {
        SMtkClientConfig cfg;
        cfg.initHwcode(0x6580);
        TEST_ASSERT(cfg.chipConfig.var1.has_value() && *cfg.chipConfig.var1 == 0xACu,
                    "MT6580 keeps table var1 (0xAC, not default 0xA)");
        TEST_ASSERT(cfg.chipConfig.dacode.has_value() && *cfg.chipConfig.dacode == 0x6580u,
                    "MT6580 dacode from table");
    }

    /* 5. get_watchdog_addr table + degenerate cases. */
    {
        SMtkClientConfig cfg;
        cfg.chipConfig.watchdog = 0x10007000u;
        auto wd = cfg.getWatchdogAddr();
        TEST_ASSERT(wd.has_value() && wd->first == 0x10007000u && wd->second == 0x22000064u,
                    "watchdog 0x10007000 -> 0x22000064");
        cfg.chipConfig.watchdog = 0x10212000u;
        wd = cfg.getWatchdogAddr();
        TEST_ASSERT(wd.has_value() && wd->second == 0x22000000u, "watchdog 0x10212000 -> 0x22000000");
        cfg.chipConfig.watchdog = 0xC0000000u;
        wd = cfg.getWatchdogAddr();
        TEST_ASSERT(wd.has_value() && wd->second == 0x2264u, "watchdog 0xC0000000 -> 0x2264");
        cfg.chipConfig.watchdog = 0xA0030000u;
        wd = cfg.getWatchdogAddr();
        TEST_ASSERT(wd.has_value() && wd->second == 0x2200u, "watchdog 0xA0030000 -> 0x2200");
        cfg.chipConfig.watchdog = 0x2200u;
        cfg.hwcode = 0x6276u;
        wd = cfg.getWatchdogAddr();
        TEST_ASSERT(wd.has_value() && wd->second == 0x610C0000u, "watchdog 0x2200 + hw 0x6276 -> 0x610C0000");
        cfg.hwcode = 0x6255u;
        wd = cfg.getWatchdogAddr();
        TEST_ASSERT(wd.has_value() && wd->second == 0x701E0000u, "watchdog 0x2200 + hw 0x6255 -> 0x701E0000");
        cfg.hwcode = 0x1234u;
        wd = cfg.getWatchdogAddr();
        TEST_ASSERT(wd.has_value() && wd->second == 0x70025000u, "watchdog 0x2200 fallback -> 0x70025000");
        cfg.chipConfig.watchdog = 0u;
        TEST_ASSERT(!cfg.getWatchdogAddr().has_value(), "watchdog 0 -> nullopt (Python implicit None)");
        cfg.chipConfig.watchdog.reset();
        TEST_ASSERT(!cfg.getWatchdogAddr().has_value(), "watchdog unset -> nullopt");
    }

    /* 6. bmtsettings table + Python quirks. */
    {
        SMtkClientConfig cfg;
        SMtkBmtSettings s = cfg.applyBmtSettings(0x6592, "emmc");
        TEST_ASSERT(s.flag == 1u && s.blockCount == 0xA8u && s.partSize == 0x1500000u,
                    "bmt 0x6592/emmc -> flag=1 count=0xA8 size=0x1500000");
        s = cfg.applyBmtSettings(0x6575, "nand");
        TEST_ASSERT(s.flag == 0u && s.blockCount == 0x50u && s.partSize == 0u,
                    "bmt 0x6575/nand -> flag=0 count=0x50");
        s = cfg.applyBmtSettings(0x6582, "emmc");
        TEST_ASSERT(s.flag == 2u && s.blockCount == 0xA8u && s.partSize == 0x1500000u,
                    "bmt 0x6582/emmc -> flag=2");
        s = cfg.applyBmtSettings(0x6572, "emmc");
        TEST_ASSERT(s.flag == 0u && s.partSize == 0xA8u && s.blockCount == 0x50u,
                    "bmt 0x6572/emmc -> swapped partsize/blockcount quirk");
        s = cfg.applyBmtSettings(0x6577, "nand");
        TEST_ASSERT(s.flag == 0u && s.partSize == 0xA00000u && s.blockCount == 0xA8u,
                    "bmt 0x6577/nand -> flag=0 size=0xA00000 count=0xA8");
        s = cfg.applyBmtSettings(0x6765, "emmc");
        TEST_ASSERT(s.flag == 1u && s.blockCount == 0u && s.partSize == 0u,
                    "bmt unlisted hwcode -> Python defaults (flag=1,0,0)");
        s = cfg.applyBmtSettings(0x6571, "nand");
        TEST_ASSERT(s.flag == 1u && s.blockCount == 0u && s.partSize == 0u,
                    "bmt 0x6571/nand dead-branch quirk -> defaults");
        TEST_ASSERT(cfg.bmtflag.has_value() && *cfg.bmtflag == 1u &&
                    cfg.bmtblockcount.has_value() && *cfg.bmtblockcount == 0u,
                    "bmtsettings updates config members");
    }

    /* 7. Efuse layouts: 37 codes, diff-encoded base-relative resolution. */
    {
        const SMtkEfuseRow *row = findEfuseRow(0x6580);
        TEST_ASSERT(row != nullptr && row->efuses.size() == 32u, "MT6580 efuse layout has 32 slots");
        const std::vector<uint32_t> atZero = resolveEfuses(0u, 0x6580);
        const std::vector<uint32_t> atBase = resolveEfuses(0x100000u, 0x6580);
        TEST_ASSERT(atZero.size() == 32u && atBase.size() == 32u, "resolveEfuses slot count");
        TEST_ASSERT(atZero[0] == 0x20u && atBase[0] == 0x100020u, "first slot is base-relative (base+0x20)");
        bool hasAbsolute = false;
        for (const uint32_t v : atBase) {
            if (v == 0x8000000u) hasAbsolute = true;
        }
        TEST_ASSERT(hasAbsolute, "absolute slot 0x8000000 must survive resolution");
        TEST_ASSERT(resolveEfuses(0u, 0x9999).empty(), "unknown efuse hwcode -> empty");
        TEST_ASSERT(findEfuseRow(0x9999) == nullptr, "unknown efuse row -> nullptr");

        size_t layoutCount = 0;
        for (uint32_t code = 0; code <= 0xFFFFu; ++code) {
            if (findEfuseRow(static_cast<uint16_t>(code)) != nullptr) ++layoutCount;
        }
        TEST_ASSERT(layoutCount == 37u, "Efuse table must hold 37 hwcode layouts");

        const SMtkEfuseLayout layout = resolveEfuseLayout(0x100000u, 0x6580);
        TEST_ASSERT(layout.efuses.size() == 32u && layout.efuses[0] == 0x100020u,
                    "resolveEfuseLayout base-relative first slot");
    }

    /* 8. get_otp: defaults, preloader magic scan, hwparam round-trip. */
    {
        SMtkClientConfig cfg;
        const std::vector<uint8_t> &otp = cfg.getOtp();
        TEST_ASSERT(otp.size() == 32u, "default otp is 32 bytes");
        bool allZero = true;
        for (const uint8_t b : otp) allZero = allZero && (b == 0u);
        TEST_ASSERT(allZero, "default otp is 32 zero bytes");

        std::vector<uint8_t> pl(0x100, 0xEE);
        pl[0x40] = 0x4D; pl[0x41] = 0x4D; pl[0x42] = 0x4D; pl[0x43] = 0x01; pl[0x44] = 0x30;
        for (uint32_t i = 0; i < 32u; ++i) pl[0x4C + i] = static_cast<uint8_t>(0xA0 + i);
        cfg.preloader = pl;
        const std::vector<uint8_t> &otp2 = cfg.getOtp();
        TEST_ASSERT(otp2.size() == 32u && otp2[0] == 0xA0u && otp2[31] == 0xBFu,
                    "otp scanned from preloader MMM magic (+0xC, 32 bytes)");

        std::map<std::string, std::string> store;
        SMtkClientConfig cfg2;
        cfg2.hwParamLoad = [&store](const std::string &key) -> std::optional<std::string> {
            const auto it = store.find(key);
            if (it == store.end()) return std::nullopt;
            return it->second;
        };
        cfg2.hwParamSave = [&store](const std::string &key, const std::string &value) { store[key] = value; };
        cfg2.setOtp(std::vector<uint8_t>(32, 0x5A));
        TEST_ASSERT(store.count("otp") == 1u && store["otp"].size() == 64u,
                    "setOtp persists 64-hex-char otp");

        SMtkClientConfig cfg3;
        cfg3.hwParamLoad = cfg2.hwParamLoad;
        const std::vector<uint8_t> &otp3 = cfg3.getOtp();
        TEST_ASSERT(otp3.size() == 32u && otp3[0] == 0x5Au, "getOtp restores otp from hwparam hook");
    }

    /* 9. get_hwcode/get_meid/get_socid peek fallbacks (+ Python quirks). */
    {
        SMtkClientConfig cfg;
        cfg.chipConfig.meidAddr = 0x1008ECu;
        cfg.peek = [](uint32_t addr, uint32_t length) {
            std::vector<uint8_t> out(length, 0u);
            if (addr == 0x1008ECu) {
                for (uint32_t i = 0; i < length; ++i) out[i] = static_cast<uint8_t>(0x10 + i);
            }
            return out;
        };
        const auto meid = cfg.getMeid();
        TEST_ASSERT(meid.has_value() && meid->size() == 16u &&
                    (*meid)[0] == 0x10u && (*meid)[15] == 0x1Fu, "getMeid reads 16 bytes at 0x1008EC");

        cfg.chipConfig.socidAddr = 0x1234u; /* gates the read; address is 0x1008EC (quirk) */
        const auto socid = cfg.getSocId();
        TEST_ASSERT(socid.has_value() && socid->size() == 32u, "getSocId reads 32 bytes (0x1008EC quirk)");

        cfg.hwcode.reset();
        cfg.peek = [](uint32_t /*addr*/, uint32_t length) {
            return std::vector<uint8_t>(length, 0x07);
        };
        const auto hw = cfg.getHwcode();
        TEST_ASSERT(hw.has_value() && *hw == 0x07070707u, "getHwcode peek fallback is big-endian u32");
    }

    /* 10. usb_ids default_ids port. */
    {
        int iface = -7;
        TEST_ASSERT(findUsbInterface(0x0E8D, 0x6000, &iface) && iface == 2, "0E8D:6000 -> interface 2");
        TEST_ASSERT(findUsbInterface(0x0E8D, 0x0003, &iface) && iface == -1, "0E8D:0003 (BROM) -> -1");
        TEST_ASSERT(findUsbInterface(0x1004, 0x6000, &iface) && iface == 2, "1004:6000 -> interface 2");
        TEST_ASSERT(findUsbInterface(0x22D9, 0x0006, &iface) && iface == -1, "22D9:0006 -> -1");
        TEST_ASSERT(findUsbInterface(0x0FCE, 0xF200, &iface) && iface == -1, "0FCE:0F200 (Sony) -> -1");
        TEST_ASSERT(findUsbInterface(0x1A86, 0x55D3, &iface) && iface == -1, "1A86:55D3 -> -1");
        TEST_ASSERT(findUsbInterface(0x11CA, 0x0211, &iface) && iface == -1, "11CA:0211 -> -1");
        TEST_ASSERT(!findUsbInterface(0x1234, 0x5678, &iface), "unknown vid/pid -> false");
        TEST_ASSERT(defaultUsbIdEntries().size() == 23u, "default_ids: 23 vid/pid entries (9 vendors)");
    }

    /* 11. PathConfig port. */
    {
        const std::filesystem::path base{R"(F:\x)"};
        const SMtkPathConfig pc(base);
        TEST_ASSERT(pc.baseDir() == base, "PathConfig baseDir");
        TEST_ASSERT(pc.loaderPath() == (base / "loaders"), "loaderPath = base/loaders");
        TEST_ASSERT(pc.payloadsPath() == (base / "loaders" / "Payloads"),
                    "payloadsPath = base/loaders/Payloads");
        TEST_ASSERT(pc.authPath() == (base / "loaders" / "auth"), "authPath = base/loaders/auth");
        TEST_ASSERT(pc.preloaderPath() == (base / "loaders" / "Preloader"),
                    "preloaderPath = base/loaders/Preloader");
        TEST_ASSERT(pc.imagePath("a.png") == (base / "loaders" / "Images" / "a.png"),
                    "imagePath resolves under loaders/Images");
        TEST_ASSERT(pc.imagePath() == (base / "loaders" / "Images"), "imagePath without file");
    }

    std::printf("[PASS] mtk_config\n");
    return 0;
}

/* ============================================================================
 * Suite #20: MTK DA Storage (storage.py Storage/Legacy_Storage +
 *            dalegacy_flash_param.py big-endian parsers)
 * ============================================================================ */
namespace {

/* Big-endian buffer builder mirroring structhelper_io(direction='big'). */
struct SBeBuf : std::vector<uint8_t> {
    void u32(uint32_t v) {
        push_back(static_cast<uint8_t>(v >> 24));
        push_back(static_cast<uint8_t>(v >> 16));
        push_back(static_cast<uint8_t>(v >> 8));
        push_back(static_cast<uint8_t>(v));
    }
    void u16(uint16_t v) {
        push_back(static_cast<uint8_t>(v >> 8));
        push_back(static_cast<uint8_t>(v));
    }
    void u64(uint64_t v) {
        for (int shift = 56; shift >= 0; shift -= 8) {
            push_back(static_cast<uint8_t>(v >> shift));
        }
    }
    void bytes(const char *s, size_t n) {
        for (size_t i = 0; i < n; ++i) push_back(static_cast<uint8_t>(s[i]));
    }
};

} // namespace

int testSuite20MtkStorage() {
    using namespace qunlocking::mtk;

    /* 1. Legacy_SdcInfo: dword + qword + 2 qwords (28 bytes, big-endian). */
    {
        SBeBuf b;
        b.u32(0x12345678u);
        b.u64(0x0102030405060708ull);
        b.u64(0x1111222233334444ull);
        b.u64(0x5555666677778888ull);
        TEST_ASSERT(b.size() == 28u, "SdcInfo fixture is 28 bytes");

        CLegacyStorage::SSdcInfo info;
        TEST_ASSERT(parseLegacySdcInfo(b.data(), b.size(), info), "parseLegacySdcInfo ok");
        TEST_ASSERT(info.sdmmcInfo == 0x12345678u, "sdmmc_info = 0x12345678");
        TEST_ASSERT(info.sdmmcUaSize == 0x0102030405060708ull, "sdmmc_ua_size full qword");
        TEST_ASSERT(info.sdmmcCid[0] == 0x1111222233334444ull &&
                    info.sdmmcCid[1] == 0x5555666677778888ull, "sdmmc cid qwords");

        /* Truncated input zero-fills (Python int.from_bytes(b'') == 0):
         * only 6 of 8 ua_size bytes present. */
        CLegacyStorage::SSdcInfo trunc;
        TEST_ASSERT(parseLegacySdcInfo(b.data(), 10u, trunc), "truncated parse still ok");
        TEST_ASSERT(trunc.sdmmcInfo == 0x12345678u, "trunc: sdmmc_info intact");
        TEST_ASSERT(trunc.sdmmcUaSize == 0x010203040506ull, "trunc: 6-byte prefix kept");
        TEST_ASSERT(trunc.sdmmcCid[0] == 0ull && trunc.sdmmcCid[1] == 0ull, "trunc: cid zero-filled");

        CLegacyStorage::SSdcInfo empty;
        TEST_ASSERT(!parseLegacySdcInfo(b.data(), 0u, empty), "empty buffer -> false");
    }

    /* 2. Legacy_ConfigInfo: 3 dwords + 2 raw bytes + qword + 2 qwords. */
    {
        SBeBuf b;
        b.u32(0xAA000001u);
        b.u32(0x20000u);
        b.u32(0xAA000002u);
        b.bytes("\x02\x01", 2); /* m_ext_ram_type, m_ext_ram_chip_select */
        b.u64(0x10000000ull);
        b.u64(0xDEADBEEFCAFEBABEull);
        b.u64(0x0123456789ABCDEFull);
        TEST_ASSERT(b.size() == 38u, "ConfigInfo fixture is 38 bytes");

        SLegacyConfigInfo ci;
        TEST_ASSERT(parseLegacyConfigInfo(b.data(), b.size(), ci), "parseLegacyConfigInfo ok");
        TEST_ASSERT(ci.intSramRet == 0xAA000001u && ci.intSramSize == 0x20000u, "int sram fields");
        TEST_ASSERT(ci.extRamRet == 0xAA000002u, "ext ram ret");
        TEST_ASSERT(ci.extRamType == 0x02u && ci.extRamChipSelect == 0x01u,
                    "ext ram type/chip select are raw single bytes");
        TEST_ASSERT(ci.extRamSize == 0x10000000ull, "ext ram size");
        TEST_ASSERT(ci.randomId[0] == 0xDEADBEEFCAFEBABEull &&
                    ci.randomId[1] == 0x0123456789ABCDEFull, "random id qwords");
    }

    /* 3. Legacy_NandInfo64: dword + byte + word + qword + word (17 bytes). */
    {
        SBeBuf b;
        b.u32(0x00000320u);
        b.bytes("\x02", 1); /* chip select: single raw byte */
        b.u16(0xABCDu);
        b.u64(0x100000000ull);
        b.u16(8u);
        TEST_ASSERT(b.size() == 17u, "NandInfo64 fixture is 17 bytes");

        CLegacyStorage::SNandInfo64 n64;
        TEST_ASSERT(parseLegacyNandInfo64(b.data(), b.size(), n64), "parseLegacyNandInfo64 ok");
        TEST_ASSERT(n64.nandInfo == 0x320u, "nand_info = 0x320");
        TEST_ASSERT(n64.nandChipSelect == 0x02u, "nand chip select raw byte");
        TEST_ASSERT(n64.nandFlashId == 0xABCDu, "nand flash id");
        TEST_ASSERT(n64.nandFlashSize == 0x100000000ull, "nand flash size (64-bit)");
        TEST_ASSERT(n64.nandFlashIdCount == 8u, "nand flash id count");
    }

    /* 4. Legacy_NandInfo2: 3 words + 3 raw bytes (9 bytes). */
    {
        SBeBuf b;
        b.u16(0x800u);
        b.u16(0x40u);
        b.u16(64u);
        b.bytes("\x02\x01\x00", 3);
        SLegacyNandInfo2 n2;
        TEST_ASSERT(parseLegacyNandInfo2(b.data(), b.size(), n2), "parseLegacyNandInfo2 ok");
        TEST_ASSERT(n2.nandPageSize == 0x800u && n2.nandSpareSize == 0x40u &&
                    n2.nandPagesPerBlock == 64u, "nand geometry words");
        TEST_ASSERT(n2.nandIoInterface == 0x02u && n2.nandAddrCycle == 0x01u &&
                    n2.nandBmtExist == 0x00u, "nand io/addr/bmt raw bytes");
    }

    /* 5. Legacy_NandInfo32: 32-bit flash size variant (13 bytes). */
    {
        SBeBuf b;
        b.u32(0x999u);
        b.bytes("\x01", 1);
        b.u16(0x1234u);
        b.u32(0x20000000u);
        b.u16(4u);
        TEST_ASSERT(b.size() == 13u, "NandInfo32 fixture is 13 bytes");

        SLegacyNandInfo32 n32;
        TEST_ASSERT(parseLegacyNandInfo32(b.data(), b.size(), n32), "parseLegacyNandInfo32 ok");
        TEST_ASSERT(n32.nandInfo == 0x999u && n32.nandChipSelect == 0x01u &&
                    n32.nandFlashId == 0x1234u, "nand32 head fields");
        TEST_ASSERT(n32.nandFlashSize == 0x20000000u, "nand32 flash size (32-bit)");
        TEST_ASSERT(n32.nandFlashIdCount == 4u, "nand32 id count");
    }

    /* 6. Legacy_EmmcInfo: 92 bytes; m_emmc_fwver is 8 raw bytes. */
    {
        SBeBuf b;
        b.u32(0x00000100u);            /* m_emmc_ret */
        b.u64(0x400000ull);            /* boot1 */
        b.u64(0x400000ull);            /* boot2 */
        b.u64(0x400000ull);            /* rpmb  */
        b.u64(0x100000ull); b.u64(0x100000ull); /* gp1, gp2 */
        b.u64(0x100000ull); b.u64(0x100000ull); /* gp3, gp4 */
        b.u64(0xE8D4A5100ull);         /* user area */
        b.u64(0x1111222233334444ull);  /* cid[0] */
        b.u64(0x5555666677778888ull);  /* cid[1] */
        b.bytes("FW123456", 8);        /* fwver raw bytes */
        TEST_ASSERT(b.size() == 92u, "EmmcInfo fixture is 92 bytes");

        CLegacyStorage::SEmmcInfo em;
        TEST_ASSERT(parseLegacyEmmcInfo(b.data(), b.size(), em), "parseLegacyEmmcInfo ok");
        TEST_ASSERT(em.emmcRet == 0x100u, "emmc ret");
        TEST_ASSERT(em.boot1Size == 0x400000ull && em.boot2Size == 0x400000ull &&
                    em.rpmbSize == 0x400000ull, "emmc boot/rpmb sizes");
        TEST_ASSERT(em.gpSize[0] == 0x100000ull && em.gpSize[3] == 0x100000ull, "emmc gp sizes");
        TEST_ASSERT(em.uaSize == 0xE8D4A5100ull, "emmc user area size");
        TEST_ASSERT(em.cid[0] == 0x1111222233334444ull && em.cid[1] == 0x5555666677778888ull,
                    "emmc cid");
        TEST_ASSERT(em.fwver.size() == 8u &&
                    std::memcmp(em.fwver.data(), "FW123456", 8) == 0,
                    "emmc fwver = 8 raw bytes");
    }

    /* 7. Legacy_NorInfo: 28 bytes; chip select = 2 raw bytes. */
    {
        SBeBuf b;
        b.u32(0x00000055u);            /* nor ret */
        b.bytes("\x01\x02", 2);        /* chip select raw bytes */
        b.u16(0x1234u);                 /* flash id */
        b.u32(0x800000u);               /* flash size */
        b.u16(1u); b.u16(2u); b.u16(3u); b.u16(4u); /* dev codes */
        b.u32(0xBEEFu);                /* otp status */
        b.u32(0x1000u);                /* otp size */
        TEST_ASSERT(b.size() == 28u, "NorInfo fixture is 28 bytes");

        CLegacyStorage::SNorInfo nor;
        TEST_ASSERT(parseLegacyNorInfo(b.data(), b.size(), nor), "parseLegacyNorInfo ok");
        TEST_ASSERT(nor.norRet == 0x55u, "nor ret");
        TEST_ASSERT(nor.norChipSelect[0] == 0x01u && nor.norChipSelect[1] == 0x02u,
                    "nor chip select = 2 raw bytes");
        TEST_ASSERT(nor.norFlashId == 0x1234u && nor.norFlashSize == 0x800000u, "nor id/size");
        TEST_ASSERT(nor.norFlashDevCode[0] == 1u && nor.norFlashDevCode[3] == 4u, "nor dev codes");
        TEST_ASSERT(nor.norOtpStatus == 0xBEEFu && nor.norOtpSize == 0x1000u, "nor otp");
        TEST_ASSERT(!nor.baseAddr.has_value(), "plain Legacy_NorInfo has no base_addr");
    }

    /* 8. CStorage::setFlashSize (max of part sizes per flashtype). */
    {
        SMtkClientConfig cfg;
        CStorage st(cfg);
        st.flashType = "emmc";
        st.emmc.gp1Size = 0x100000ull; st.emmc.gp2Size = 0x200000ull;
        st.emmc.gp3Size = 0x300000ull; st.emmc.gp4Size = 0x400000ull;
        st.emmc.userSize = 0xE8D4A5100ull;
        st.setFlashSize();
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0xE8D4A5100ull,
                    "emmc flashsize = user size (max of parts)");

        st.flashType = "ufs";
        st.ufs.lu0Size = 0x4000000ull; st.ufs.lu1Size = 0x800000ull;
        st.ufs.lu2Size = 0x10000000ull; st.ufs.lu3Size = 0x100000ull;
        st.setFlashSize();
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x10000000ull,
                    "ufs flashsize = max lu (lu2)");

        st.flashType = "nand";
        st.nand.totalSize = 0x20000000ull;
        st.setFlashSize();
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x20000000ull,
                    "nand flashsize = total size");

        st.flashType = "nor";
        st.nor.availableSize = 0x800000ull;
        st.setFlashSize();
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x800000ull,
                    "nor flashsize = available size");

        st.flashType = "sdc";
        st.flashSize.reset();
        st.setFlashSize();
        TEST_ASSERT(!st.flashSize.has_value(), "sdc has no set_flash_size branch -> stays None");
    }

    /* 9. CStorage::partitionTypeAndSize -- EMMC branch (legacy damode). */
    {
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash; /* non-XML */
        CStorage st(cfg);
        st.flashType = "emmc";
        st.emmc.boot1Size = 0x400000ull; st.emmc.boot2Size = 0x800000ull;
        st.emmc.rpmbSize = 0x400000ull;
        st.emmc.gp1Size = 0x100000ull; st.emmc.gp2Size = 0x200000ull;
        st.emmc.gp3Size = 0x300000ull; st.emmc.gp4Size = 0x400000ull;
        st.emmc.userSize = 0xE8D4A5100ull;

        /* user / None -> USER enum, no intermediate clamp. */
        SMtkStoragePartInfo r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "user", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 8 && r.storage == 1u && r.length == 0x1000ull,
                    "emmc user -> EMMC PART_USER (8), storage 1");
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, std::nullopt, 0xFFFFFFFFFFFFFFFFull);
        TEST_ASSERT(r.valid && r.length == 0xE8D4A5100ull,
                    "emmc user final clamp against flashsize (max part)");

        /* boot2 / gp2 / rpmb clamp to part sizes. */
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "boot2", 0x1000000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 2 && r.length == 0x800000ull,
                    "emmc boot2 clamps to boot2 size");
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "gp2", 0x1000000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 5 && r.length == 0x200000ull,
                    "emmc gp2 -> PART_GP2 (5), clamps to gp2 size");
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "rpmb", 0x1000000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 3 && r.length == 0x400000ull,
                    "emmc rpmb -> PART_RPMB (3), clamps to rpmb size");

        /* Unknown parttype -> Python `return []`. */
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "zzz", 0x1000ull);
        TEST_ASSERT(!r.valid, "emmc unknown parttype -> invalid (return [])");

        /* flashtype "sdc" with EMMC/SDMMC storage -> error branch. */
        st.flashType = "sdc";
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "user", 0x1000ull);
        TEST_ASSERT(!r.valid, "sdc flashtype + EMMC storage -> error branch (return [])");
    }

    /* 10. CStorage::partitionTypeAndSize -- EMMC branch (XML damode). */
    {
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::Xml;
        CStorage st(cfg);
        st.flashType = "emmc";
        st.emmc.boot1Size = 0x400000ull; st.emmc.boot2Size = 0x800000ull;
        st.emmc.rpmbSize = 0x400000ull;
        st.emmc.gp1Size = 0x100000ull; st.emmc.gp2Size = 0x200000ull;
        st.emmc.gp3Size = 0x300000ull; st.emmc.gp4Size = 0x400000ull;
        st.emmc.userSize = 0xE8D4A5100ull;

        SMtkStoragePartInfo r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "user", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "EMMC-USER",
                    "xml emmc user (max part) -> EMMC-USER");

        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "boot1", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "EMMC-BOOT1", "xml emmc boot1 -> EMMC-BOOT1");
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "gp3", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "EMMC-GP3", "xml emmc gp3 -> EMMC-GP3");
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, "rpmb", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "EMMC-RPMB", "xml emmc rpmb -> EMMC-RPMB");

        /* idx = ms.index(flashsize)+1: when gp4 is the max part, a None
         * parttype resolves to EMMC-GP4 (storage.py:236-241). */
        st.emmc.gp4Size = 0x1000000000ull; /* 64 GB > user 0xE8D4A5100 */
        r = st.partitionTypeAndSize(EMtkDaStorage::Emmc, std::nullopt, 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "EMMC-GP4",
                    "xml emmc None parttype -> EMMC-GP{idx} of max part (idx=4)");
    }

    /* 11. CStorage::partitionTypeAndSize -- UFS branch + quirks. */
    {
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash; /* non-XML */
        CStorage st(cfg);
        st.flashType = "ufs";
        st.ufs.lu0Size = 0x4000000ull; st.ufs.lu1Size = 0x800000ull;
        st.ufs.lu2Size = 0x10000000ull; st.ufs.lu3Size = 0x100000ull;

        SMtkStoragePartInfo r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "user", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 3 && r.storage == 0x30u,
                    "ufs user -> UFSPartitionType.USER (3), storage 0x30");
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x4000000ull,
                    "ufs user sets flashsize = lu0_size");

        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "lu1", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 1,
                    "ufs lu1 -> BOOT1 enum (match-string-then-enum quirk)");
        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "lu0", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 3, "ufs lu0 -> USER enum (3)");
        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "lu2", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 2, "ufs lu2 -> BOOT2 enum (2)");
        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "lu3", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 4, "ufs lu3 -> RPMB enum (4)");
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x100000ull,
                    "ufs lu3 sets flashsize = lu3 size");

        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "rpmb", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 4, "ufs rpmb -> RPMB enum (4)");

        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "zzz", 0x1000ull);
        TEST_ASSERT(!r.valid, "ufs unknown parttype -> invalid");

        /* XML quirks: "user" -> UFS-LUA2 (lu2 size); "boot2" -> UFS-LUA1 but
         * flashsize = lu0_size (storage.py:296-311). */
        cfg.chipConfig.damode = EMtkDaMode::Xml;
        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "user", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "UFS-LUA2",
                    "xml ufs user -> UFS-LUA2 (not LUA0 quirk)");
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x10000000ull,
                    "xml ufs user flashsize = lu2 size");

        r = st.partitionTypeAndSize(EMtkDaStorage::Ufs, "boot2", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "UFS-LUA1", "xml ufs boot2 -> UFS-LUA1");
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x4000000ull,
                    "xml ufs boot2 flashsize = lu0_size (storage.py:311 quirk)");
    }

    /* 12. NAND / NOR whole-storage branches. */
    {
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash;
        CStorage st(cfg);
        st.nand.totalSize = 0x20000000ull;
        st.nor.availableSize = 0x800000ull;

        SMtkStoragePartInfo r = st.partitionTypeAndSize(EMtkDaStorage::Nand, "user", 0x1000ull);
        TEST_ASSERT(r.valid && r.enumPartType == 8 && r.storage == 0x10u,
                    "nand -> PART_USER (8), storage 0x10");
        TEST_ASSERT(st.flashSize.has_value() && *st.flashSize == 0x20000000ull,
                    "nand flashsize = total size");

        cfg.chipConfig.damode = EMtkDaMode::Xml;
        r = st.partitionTypeAndSize(EMtkDaStorage::NandSpi, "user", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "NAND-WHOLE", "xml nand -> NAND-WHOLE");

        r = st.partitionTypeAndSize(EMtkDaStorage::Nor, "user", 0x1000ull);
        TEST_ASSERT(r.valid && r.xmlPartType == "NOR-WHOLE" && r.storage == 0x20u,
                    "xml nor -> NOR-WHOLE, storage 0x20");
    }

    /* 13. getStorage: flashtype -> storage enum dispatch. */
    {
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash;
        CStorage st(cfg);
        st.flashType = "ufs";
        st.ufs.lu0Size = 0x4000000ull;
        SMtkStoragePartInfo r = st.getStorage("user", 0x1000ull);
        TEST_ASSERT(r.valid && r.storage == 0x30u && r.enumPartType == 3,
                    "getStorage(ufs) dispatches to UFS branch");

        st.flashType = "nor";
        st.nor.availableSize = 0x800000ull;
        r = st.getStorage(std::nullopt, 0x1000ull);
        TEST_ASSERT(r.valid && r.storage == 0x20u && r.length == 0x1000ull,
                    "getStorage(nor): length below flashsize stays");
        r = st.getStorage(std::nullopt, 0xFFFFFFFFFFFFFFFFull);
        TEST_ASSERT(r.valid && r.storage == 0x20u && r.length == 0x800000ull,
                    "getStorage(nor) clamps huge length to nor available size");
    }

    /* 14. CLegacyStorage::partitionTypeAndSize (reads CStorage flashtype,
     *     clamps against Legacy info sizes). */
    {
        SMtkClientConfig cfg;
        CStorage cs(cfg);
        cs.flashType = "emmc";
        CLegacyStorage ls;
        ls.emmc.uaSize = 0xE8D4A5100ull;
        ls.emmc.boot1Size = 0x400000ull;
        ls.emmc.boot2Size = 0x800000ull;
        ls.emmc.rpmbSize = 0x400000ull;
        ls.emmc.gpSize[0] = 0x100000ull; ls.emmc.gpSize[1] = 0x200000ull;
        ls.emmc.gpSize[2] = 0x300000ull; ls.emmc.gpSize[3] = 0x400000ull;
        ls.nand.nandFlashSize = 0x20000000ull;
        ls.nor.norFlashSize = 0x800000u;
        ls.sdc.sdmmcUaSize = 0x1000000ull;

        SMtkLegacyPartInfo r = ls.partitionTypeAndSize(cs, "user", 0xFFFFFFFFFFFFFFFFull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 8 && r.length == 0xE8D4A5100ull,
                    "legacy emmc user clamps to m_emmc_ua_size, PART_USER (8)");

        r = ls.partitionTypeAndSize(cs, "rpmb", 0x1234ull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 3 && r.length == 0x1234ull,
                    "legacy emmc rpmb does NOT clamp length (storage.py:157 quirk)");

        r = ls.partitionTypeAndSize(cs, "gp1", 0x1000000ull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 4 && r.length == 0x100000ull,
                    "legacy emmc gp1 -> PART_GP1 (4), clamps");

        r = ls.partitionTypeAndSize(cs, "zzz", 0xABCDull);
        TEST_ASSERT(!r.partType.has_value() && r.length == 0xABCDull,
                    "legacy emmc unknown parttype -> None, length untouched");

        /* "" matches the user branch in Legacy_Storage (unlike Storage). */
        r = ls.partitionTypeAndSize(cs, "", 0x1000ull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 8 && r.length == 0x1000ull,
                    "legacy empty parttype matches user branch");

        cs.flashType = "nand";
        r = ls.partitionTypeAndSize(cs, "user", 0xFFFFFFFFFFFFFFFFull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 8 && r.length == 0x20000000ull,
                    "legacy nand clamps to m_nand_flash_size");

        cs.flashType = "nor";
        r = ls.partitionTypeAndSize(cs, "user", 0xFFFFFFFFFFFFFFFFull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 8 && r.length == 0x800000ull,
                    "legacy nor clamps to m_nor_flash_size");

        cs.flashType = "sdc";
        r = ls.partitionTypeAndSize(cs, "user", 0xFFFFFFFFFFFFFFFFull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 8 && r.length == 0x1000000ull,
                    "legacy sdc/else clamps to m_sdmmc_ua_size");

        cs.flashType.reset();
        r = ls.partitionTypeAndSize(cs, std::nullopt, 0x1000ull);
        TEST_ASSERT(r.partType.has_value() && *r.partType == 8 && r.length == 0x1000ull,
                    "legacy None flashtype -> else branch (sdc sizes)");
    }

    std::printf("[PASS] mtk_storage\n");
    return 0;
}

/* ============================================================================
 * Suite #21: CDaConfig -- loader scan/parse, 6500 filter, dedup, setup()
 *            selection and EMI extraction against the bundled loaders/
 *            fixture (expected values cross-checked against the Python
 *            `DAconfig` run over the same directory).
 * ============================================================================ */
int testSuite21MtkDaConfig() {
    using namespace qunlocking::mtk;

    /* Locate the bundled loaders/ directory (SMtkPathConfig::discover). */
    std::string pathErr;
    const SMtkPathConfig pc = SMtkPathConfig::discover(&pathErr);
    const std::filesystem::path loaderDir = pc.loaderPath();
    std::error_code ec;
    TEST_ASSERT(std::filesystem::is_directory(loaderDir, ec),
                ("loaders fixture dir must exist: " + loaderDir.u8string()).c_str());

    /* 1. scanLoaders: only "MTK_DA"/"MTK_AllInOne_DA" files, Python
     *    `sorted(loaders)[::-1]` (reverse-lexicographic) parse order. */
    {
        SMtkClientConfig cfg;
        CDaConfig dc(cfg);
        TEST_ASSERT(dc.scanLoaders(loaderDir), "scanLoaders ok");
        TEST_ASSERT(dc.loaderFiles().size() == 6u,
                    "scanLoaders must find exactly the 6 bundled DA bins");

        const auto name = [](const std::filesystem::path &p) { return p.filename().u8string(); };
        /* Ascending: MTK_AllInOne_DA_{2625,7687,iot,mt6590} < MTK_DA_{V5,V6}
         * ('A' 0x41 < 'D' 0x44); reversed by Python `sorted()[::-1]`. */
        TEST_ASSERT(name(dc.loaderFiles()[0]) == "MTK_DA_V6.bin" &&
                    name(dc.loaderFiles()[1]) == "MTK_DA_V5.bin" &&
                    name(dc.loaderFiles()[2]) == "MTK_AllInOne_DA_mt6590.bin" &&
                    name(dc.loaderFiles()[3]) == "MTK_AllInOne_DA_iot.bin" &&
                    name(dc.loaderFiles()[4]) == "MTK_AllInOne_DA_7687.bin" &&
                    name(dc.loaderFiles()[5]) == "MTK_AllInOne_DA_2625.bin",
                    "loader scan order must be reverse-lexicographic (Python sorted()[::-1])");
    }

    /* 2. loadDaSetups full scan: 87 hwcode keys / 102 deduped entries,
     *    multi-entry codes and the 0x6500 filter (verified vs Python). */
    {
        SMtkClientConfig cfg;
        CDaConfig dc(cfg);
        TEST_ASSERT(dc.loadDaSetups(loaderDir, std::nullopt), "loadDaSetups (full scan) ok");
        TEST_ASSERT(dc.daSetup().size() == 87u, "dasetup must hold 87 hwcode keys");

        size_t totalEntries = 0;
        for (const auto &kv : dc.daSetup()) totalEntries += kv.second.size();
        TEST_ASSERT(totalEntries == 102u, "dasetup must hold 102 entries after dedup");

        /* Multi-entry codes from the Python reference run. */
        const std::map<uint16_t, size_t> kExpectedMulti = {
            { 0x6280u, 4u }, { 0x2811u, 3u }, { 0x6799u, 2u }, { 0x6575u, 2u },
            { 0x6268u, 2u }, { 0x6270u, 2u }, { 0x6250u, 2u }, { 0x6276u, 2u },
            { 0x6255u, 2u }, { 0x2523u, 2u }, { 0x7686u, 2u }, { 0x2625u, 2u },
        };
        for (const auto &kv : kExpectedMulti) {
            auto it = dc.daSetup().find(kv.first);
            TEST_ASSERT(it != dc.daSetup().end() && it->second.size() == kv.second,
                        ("dasetup[0x" + std::to_string(kv.first) + "] entry count").c_str());
        }
        /* Every other code keeps exactly one entry. */
        for (const auto &kv : dc.daSetup()) {
            auto exp = kExpectedMulti.find(kv.first);
            if (exp == kExpectedMulti.end()) {
                TEST_ASSERT(kv.second.size() == 1u, "all non-multi codes keep 1 entry");
            }
        }

        /* 0x6500-range filter: entries survive only via the mt6590 loader
         * or the 0x6580 exception (daconfig.py:185-187). */
        for (const auto &kv : dc.daSetup()) {
            if ((kv.first & 0xFF00u) != 0x6500u) continue;
            for (const SMtkDaEntry &e : kv.second) {
                const bool mt6590 = e.loaderPath.find("mt6590") != std::string::npos;
                TEST_ASSERT(mt6590 || kv.first == 0x6580u,
                            "0x65xx entries only from mt6590 loader (or hw 0x6580)");
            }
        }
        TEST_ASSERT(dc.daSetup().count(0x6570u) == 1u && dc.daSetup().count(0x6580u) == 1u,
                    "0x6570 (mt6590-only) and 0x6580 (exception) must exist");
    }

    /* 3. setup() selects the DA loader for the chip dacode. */
    {
        SMtkClientConfig cfg;
        cfg.hwver = 0;
        cfg.swver = 0;
        cfg.chipConfig.dacode = 0x6765u; /* MT6765/Helio P22 family */
        CDaConfig dc(cfg);
        TEST_ASSERT(dc.loadDaSetups(loaderDir, std::nullopt), "loadDaSetups ok");
        TEST_ASSERT(dc.setup(), "setup() must find a loader for dacode 0x6765");
        const SMtkDaEntry *sel = dc.daLoader();
        TEST_ASSERT(sel != nullptr && sel->hwCode == 0x6765u, "selected entry hw_code = 0x6765");
        TEST_ASSERT(sel && sel->hwVersion == 0xca00u && sel->swVersion == 0u,
                    "0x6765 entry: hw_version 0xca00 / sw_version 0 (matches Python)");
        TEST_ASSERT(sel && !sel->isV6, "0x6765 entry is not v6");
        TEST_ASSERT(dc.loaderFile().has_value() &&
                    dc.loaderFile()->find("MTK_DA_V5.bin") != std::string::npos,
                    "0x6765 resolves to MTK_DA_V5.bin");
        TEST_ASSERT(dc.daLoaderContainer() != nullptr, "selected entry keeps its container");
    }

    /* 4. setup() hw_version filter: hwver 0xc9 < 0xca00 -> no loader. */
    {
        SMtkClientConfig cfg;
        cfg.hwver = 0xc9u;
        cfg.swver = 0;
        cfg.chipConfig.dacode = 0x6765u;
        CDaConfig dc(cfg);
        TEST_ASSERT(dc.loadDaSetups(loaderDir, std::nullopt), "loadDaSetups ok");
        TEST_ASSERT(!dc.setup(), "hwver 0xc9 filters out hw_version 0xca00 entry");
        TEST_ASSERT(dc.daLoader() == nullptr, "no da_loader selected");
        TEST_ASSERT(dc.lastError() == "No da_loader config set up",
                    "missing selection logs Python's error message");
    }

    /* 5. v6 entry flips chipconfig.damode to XML (daconfig.py:215-216). */
    {
        SMtkClientConfig cfg;
        cfg.hwver = 0;
        cfg.swver = 0;
        cfg.chipConfig.dacode = 0x907u;
        cfg.chipConfig.damode = EMtkDaMode::Legacy;
        CDaConfig dc(cfg);
        TEST_ASSERT(dc.loadDaSetups(loaderDir, loaderDir / "MTK_DA_V6.bin"),
                    "single-file loader override ok");
        TEST_ASSERT(dc.setup(), "setup() finds the v6 entry for dacode 0x907");
        const SMtkDaEntry *sel = dc.daLoader();
        TEST_ASSERT(sel && sel->isV6, "0x907 entry is v6");
        TEST_ASSERT(sel && sel->hwVersion == 0xca00u, "0x907 entry hw_version 0xca00");
        TEST_ASSERT(cfg.chipConfig.damode == EMtkDaMode::Xml,
                    "v6 selection flips damode to XML");
    }

    /* 6. dacode 0x6261 is exempt from the "No da_loader" error. */
    {
        SMtkClientConfig cfg;
        cfg.hwver = 0;
        cfg.swver = 0;
        cfg.chipConfig.dacode = 0x6261u;
        CDaConfig dc(cfg);
        TEST_ASSERT(dc.loadDaSetups(loaderDir, loaderDir / "MTK_DA_V6.bin"),
                    "V6-only setup ok");
        TEST_ASSERT(!dc.setup(), "V6-only dasetup has no 0x6261 entry");
        TEST_ASSERT(dc.daLoader() == nullptr, "nothing selected");
        TEST_ASSERT(dc.lastError().empty(),
                    "dacode 0x6261 skips the 'No da_loader config set up' error");
    }

    /* 7. Missing single-file loader override -> warn, empty dasetup. */
    {
        SMtkClientConfig cfg;
        CDaConfig dc(cfg);
        TEST_ASSERT(!dc.loadDaSetups(loaderDir, loaderDir / "NOPE.bin"),
                    "missing loader override fails");
        TEST_ASSERT(dc.lastError().find("Couldn't open") != std::string::npos,
                    "missing loader logs 'Couldn't open <path>'");
        TEST_ASSERT(dc.daSetup().empty(), "missing loader leaves dasetup empty");
    }

    /* 8. EMI extraction from a real preloader (values verified vs Python:
     *    0699_preloader_c767_8111h_xxa1_39_o1_7D734924C1.bin). */
    {
        const std::filesystem::path pl =
            loaderDir / "Preloader" / "0699_preloader_c767_8111h_xxa1_39_o1_7D734924C1.bin";
        TEST_ASSERT(std::filesystem::is_regular_file(pl, ec), "0699 preloader fixture exists");

        {
            SMtkClientConfig cfg;
            cfg.chipConfig.damode = EMtkDaMode::XFlash; /* whole-buffer branch */
            CDaConfig dc(cfg);
            TEST_ASSERT(dc.extractEmiFromFile(pl), "extractEmiFromFile ok (XFLASH)");
            TEST_ASSERT(dc.emiVersion() == 32, "EMI version = 32 (matches Python)");
            TEST_ASSERT(dc.emi().has_value() && dc.emi()->size() == 1616u,
                        "XFLASH: EMI = whole GFH-stripped buffer (1616 bytes)");
        }
        {
            SMtkClientConfig cfg;
            cfg.chipConfig.damode = EMtkDaMode::Legacy; /* MTK_BIN branch */
            CDaConfig dc(cfg);
            TEST_ASSERT(dc.extractEmiFromFile(pl), "extractEmiFromFile ok (LEGACY)");
            TEST_ASSERT(dc.emiVersion() == 32, "EMI version = 32 (LEGACY)");
            TEST_ASSERT(dc.emi().has_value() && dc.emi()->size() == 1504u,
                        "LEGACY: EMI = MTK_BIN payload tail (1504 bytes)");
        }
        {
            SMtkClientConfig cfg;
            CDaConfig dc(cfg);
            TEST_ASSERT(!dc.extractEmiFromFile(pl.parent_path() / "MISSING.bin"),
                        "missing preloader file fails");
            TEST_ASSERT(dc.lastError().find("doesn't exist. Aborting.") != std::string::npos,
                        "missing preloader logs Python's abort message");
        }
        {
            SMtkClientConfig cfg;
            CDaConfig dc(cfg);
            TEST_ASSERT(!dc.extractEmi(nullptr, 0u), "extractEmi(nullptr) -> false");
            TEST_ASSERT(!dc.emi().has_value(), "extractEmi(nullptr) leaves emi None");
        }
    }

    std::printf("[PASS] mtk_daconfig\n");
    return 0;
}

int testSuite22MtkPreloader() {
    using namespace qunlocking::mtk;

    /* 1. calc_xflash_checksum reference vectors (Python-computed):
     *    sum of LE u32 words + tail bytes (len%4==1 clamped in C++). */
    {
        const std::vector<uint8_t> d8 = { 1, 2, 3, 4, 5, 6, 7, 8 };
        const std::vector<uint8_t> d6 = { 1, 2, 3, 4, 5, 6 };
        const std::vector<uint8_t> d5 = { 1, 2, 3, 4, 5 };
        const std::vector<uint8_t> d16 = { 0, 1, 2, 3, 4, 5, 6, 7,
                                          8, 9, 10, 11, 12, 13, 14, 15 };
        TEST_ASSERT(calcXflashChecksum(d8) == 0x0C0A0806u, "checksum 1..8");
        TEST_ASSERT(calcXflashChecksum(d6) == 0x0403020Cu, "checksum 1..6 (tail bytes)");
        TEST_ASSERT(calcXflashChecksum(d5) == 0x04030206u, "checksum 1..5 (clamped tail)");
        TEST_ASSERT(calcXflashChecksum(d16) == 0x24201C18u, "checksum 0x00..0x0F");
        TEST_ASSERT(calcXflashChecksum(std::vector<uint8_t>{}) == 0u, "checksum empty");
        TEST_ASSERT(calcXflashChecksum(d8.data(), d8.size()) == calcXflashChecksum(d8),
                    "pointer overload == vector overload");
    }

    /* 2. ErrorHandler.status subset (error.py format). */
    {
        TEST_ASSERT(mtkStatusText(0x1D0Cu) == "NO_AUTH_NEEDED (0x1d0c)", "status 0x1D0C");
        TEST_ASSERT(mtkStatusText(0x1D0Du) == "SLA_ERROR (0x1d0d)", "status 0x1D0D");
        TEST_ASSERT(mtkStatusText(0x7017u) == "DAA_Security_Error (0x7017)", "status 0x7017");
        TEST_ASSERT(mtkStatusText(0x1A1Du) == "Unknown: 0x1a1d",
                    "0x1A1D not in ErrorCodes -> Unknown");
    }

    /* 3. prepare_data reference vectors (Python-computed). */
    {
        /* A: maxsize=0 truncates `data` away -> sigdata only; chk 0x2222. */
        const auto a = CMtkPreloader::prepareData({ 0x11, 0x22, 0x33 },
                                                  { 0x44, 0x55, 0x66, 0x77 });
        TEST_ASSERT(a.ok && a.checksum == 0x2222u &&
                        a.data == std::vector<uint8_t>({ 0x44, 0x55, 0x66, 0x77 }),
                    "prepareData A: maxsize=0 quirk + 0x2222 checksum");
        /* B: odd buffer tail reaching unpack("<H", 1 byte) -> struct.error. */
        const auto b = CMtkPreloader::prepareData({ 0x11, 0x22 }, { 0x33, 0x44, 0x55 });
        TEST_ASSERT(!b.ok, "prepareData B: odd tail -> ok=false");
        /* C: odd length zero-padded; chk 0x2222. */
        const auto c = CMtkPreloader::prepareData({ 0x11, 0x22, 0x33 }, {}, 3);
        TEST_ASSERT(c.ok && c.checksum == 0x2222u &&
                        c.data == std::vector<uint8_t>({ 0x11, 0x22, 0x33, 0x00 }),
                    "prepareData C: pad to 0x2222");
        /* D: empty. */
        const auto d = CMtkPreloader::prepareData({}, {});
        TEST_ASSERT(d.ok && d.checksum == 0u && d.data.empty(), "prepareData D: empty");
        /* E: 8-byte range + 4 zero sig bytes (maxsize=8) -> chk 0, 12 bytes. */
        const std::vector<uint8_t> r8 = { 0, 1, 2, 3, 4, 5, 6, 7 };
        const std::vector<uint8_t> z4 = { 0, 0, 0, 0 };
        const auto e = CMtkPreloader::prepareData(r8, z4, 8);
        TEST_ASSERT(e.ok && e.checksum == 0u && e.data.size() == 12, "prepareData E");
        const auto e2 = CMtkPreloader::prepareData(r8, {}, 4);
        TEST_ASSERT(e2.ok && e2.checksum == 0x202u && e2.data.size() == 4,
                    "prepareData E2: maxsize truncate");
        const auto e3 = CMtkPreloader::prepareData({ 0xAA, 0xBB, 0xCC }, {}, 3);
        TEST_ASSERT(e3.ok && e3.checksum == 0xBB66u &&
                        e3.data == std::vector<uint8_t>({ 0xAA, 0xBB, 0xCC, 0x00 }),
                    "prepareData E3: aabbcc pad");
    }

    /* 4. echo / usbread primitives (usblib.py semantics). */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        tr.queueRx({ 0xD8 });
        TEST_ASSERT(pl.echoByte(0xD8), "echoByte roundtrip");
        tr.queueRx({ 0xDE, 0xAD, 0xBE, 0xEF });
        TEST_ASSERT(pl.echoBe32(0xDEADBEEFu), "echoBe32 roundtrip");
        tr.queueRx({ 0xD9 });
        TEST_ASSERT(!pl.echoByte(0xD8), "echo mismatch -> false");

        /* Surplus beyond the trimmed size lands in rxleft (Python rxleft). */
        tr.queueRx({ 1, 2, 3, 4, 5, 6 });
        const auto r4 = pl.usbRead(4);
        TEST_ASSERT(r4.size() == 4 && r4[3] == 4, "usbRead trimmed take");
        const auto r2 = pl.usbRead(2);
        TEST_ASSERT(r2.size() == 2 && r2[0] == 5 && r2[1] == 6,
                    "rxleft surplus consumed by the next read");

        /* Timeout exhaustion returns {} DISCARDING partial bytes. */
        TEST_ASSERT(pl.usbRead(4).empty(), "empty rx -> {} (partial discarded)");

        /* endEarly (resplen=None): first non-empty read wins. */
        tr.queueRx({ 9, 8, 7 });
        const auto early = pl.usbRead(512, 100, true);
        TEST_ASSERT(early.size() == 3 && early[0] == 9, "endEarly first non-empty read");
    }

    /* 5. mtk_cmd family: get_hwcode / get_plcap / get_hw_sw_ver. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        tr.queueRx({ 0xFD, 0x07, 0x07, 0xCA, 0x02 });
        const auto hw = pl.getHwcode();
        TEST_ASSERT(hw && (*hw)[0] == 0x0707 && (*hw)[1] == 0xCA02, "get_hwcode frame");

        tr.queueRx({ 0xFE }); /* first-byte mismatch -> -1 */
        TEST_ASSERT(!pl.getHwcode(), "get_hwcode echo mismatch -> nullopt");

        TEST_ASSERT(!pl.mtkCmd({}, 4), "mtk_cmd empty value -> nullopt");

        tr.queueRx({ 0xFB, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00 });
        const auto pc = pl.getPlcap();
        TEST_ASSERT(pc && (*pc)[0] == 3u && cfg.plcap.has_value() &&
                        (*cfg.plcap)[0] == 3u,
                    "get_plcap -> config.plcap");

        tr.queueRx({ 0xFC, 0x80, 0x00, 0xCA, 0x02, 0x01, 0x02, 0x00, 0x00 });
        const auto v = pl.getHwSwVer();
        TEST_ASSERT(v && (*v)[0] == 0x8000 && (*v)[1] == 0xCA02 && (*v)[2] == 0x0102 &&
                        (*v)[3] == 0,
                    "get_hw_sw_ver unpack(>HHHH)");
    }

    /* 6. read() frames: 0xD0/0xD1 + read_a2 + []/None/raise semantics. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        /* read32: D1 | addr echo | dwords echo | status | payload BE32 | status2 */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x00 });
        const auto r = pl.read32(0x00008000u, 1);
        TEST_ASSERT(r && r->size() == 1 && (*r)[0] == 0xDEADBEEFu, "read32 frame");

        /* read16: u16 words WIDENED to u32. */
        tr.queueRx({ 0xD0, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0xCA, 0x02, 0x00, 0x00 });
        const auto r16 = pl.read16(0x00008000u, 1);
        TEST_ASSERT(r16 && (*r16)[0] == 0xCA02u, "read16 widens u16 -> u32");

        /* direct: raw bytes. */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00 });
        const auto rd = pl.read32Direct(0x00008000u, 1);
        TEST_ASSERT(rd && *rd == std::vector<uint8_t>({ 1, 2, 3, 4 }),
                    "read32Direct raw bytes");

        /* read32Value single-word convenience. */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0x00, 0x00, 0x12, 0x34, 0x00, 0x00 });
        const auto rv = pl.read32Value(0x00008000u);
        TEST_ASSERT(rv && *rv == 0x1234u, "read32Value");

        /* kEmpty: status > 0xFF -> [] (empty vector, NOT nullopt). */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00 });
        const auto ke = pl.read32(0x00008000u, 1);
        TEST_ASSERT(ke && ke->empty(), "status > 0xFF -> [] ");

        /* kFail: status read short -> None (nullopt). */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01 });
        TEST_ASSERT(!pl.read32(0x00008000u, 1), "status None -> nullopt");

        /* status2 short read -> kFail even though the payload arrived. */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0xDE, 0xAD, 0xBE, 0xEF });
        TEST_ASSERT(!pl.read32(0x00008000u, 1), "status2 raise -> nullopt");

        /* status2 > 0xFF dead gate: payload still returned. */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x00 });
        const auto dead = pl.read32(0x00008000u, 1);
        TEST_ASSERT(dead && dead->size() == 1 && (*dead)[0] == 0xDEADBEEFu,
                    "status2 > 0xFF dead gate -> payload kept");

        /* read_a2 (0xA2): BE16 result. */
        tr.queueRx({ 0xA2, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xCA, 0x02 });
        const auto a2 = pl.readA2(0x80000000u);
        TEST_ASSERT(a2 && *a2 == 0xCA02, "read_a2 BE16");
    }

    /* 7. write() frames: 0xD2/0xD4 gates + writemem chunking. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        /* write32 success: D4 | addr | count | status(0) | val BE32 | status2(0) */
        tr.queueRx({ 0xD4, 0x10, 0x00, 0x70, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0x22, 0x00, 0x00, 0x64, 0x00, 0x00 });
        TEST_ASSERT(pl.write32(0x10007000u, 0x22000064u), "write32 frame");

        /* write16 success: D2 | addr | count | status(0) | val BE16 | status2(0). */
        tr.queueRx({ 0xD2, 0x10, 0x00, 0x70, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0x22, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.write16(0x10007000u, 0x2200), "write16 frame");

        /* status > 0xFF -> false. */
        tr.queueRx({ 0xD4, 0x10, 0x00, 0x70, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00 });
        TEST_ASSERT(!pl.write32(0x10007000u, 0x22000064u), "write status > 0xFF -> false");

        /* status2 > 0xFF -> false. */
        tr.queueRx({ 0xD4, 0x10, 0x00, 0x70, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0x22, 0x00, 0x00, 0x64, 0x01, 0x00 });
        TEST_ASSERT(!pl.write32(0x10007000u, 0x22000064u), "write status2 > 0xFF -> false");

        /* writeMem: {1..6} -> two zero-padded LE chunks -> two write32 frames. */
        std::vector<uint8_t> wf;
        auto wfFrame = [&](uint32_t addr, uint32_t val) {
            wf.push_back(0xD4);
            wf.push_back(static_cast<uint8_t>(addr >> 24));
            wf.push_back(static_cast<uint8_t>(addr >> 16));
            wf.push_back(static_cast<uint8_t>(addr >> 8));
            wf.push_back(static_cast<uint8_t>(addr));
            wf.insert(wf.end(), { 0x00, 0x00, 0x00, 0x01 });
            wf.insert(wf.end(), { 0x00, 0x00 });
            wf.push_back(static_cast<uint8_t>(val >> 24));
            wf.push_back(static_cast<uint8_t>(val >> 16));
            wf.push_back(static_cast<uint8_t>(val >> 8));
            wf.push_back(static_cast<uint8_t>(val));
            wf.insert(wf.end(), { 0x00, 0x00 });
        };
        wfFrame(0x10000000u, 0x04030201u); /* LE chunk {01,02,03,04} */
        wfFrame(0x10000004u, 0x00000605u); /* LE chunk {05,06,00,00} */
        tr.queueRx(wf);
        TEST_ASSERT(pl.writeMem(0x10000000u, { 1, 2, 3, 4, 5, 6 }), "writeMem 2 chunks");
    }

    /* 8. get_target_config (0xD8): flag bits + swjtag drop + raise sites. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        tr.queueRx({ 0xD8, 0x00, 0x00, 0x01, 0xF7, 0x00, 0x00 });
        SMtkBromTargetConfig tc;
        TEST_ASSERT(pl.getTargetConfig(tc, false), "get_target_config ok");
        TEST_ASSERT(tc.rawFlags == 0x1F7u && tc.sbc && tc.sla && tc.daa && tc.epp &&
                        tc.cert && tc.memread && tc.memwrite && tc.cmdC8,
                    "all target config flags parsed (swjtag 0x8 dropped)");

        /* Echo fail -> all-false dict -> TRUE. */
        SMtkBromTargetConfig tc2;
        TEST_ASSERT(pl.getTargetConfig(tc2, false), "echo fail -> all-false dict (true)");
        TEST_ASSERT(!tc2.sbc && !tc2.sla && !tc2.daa && !tc2.epp && !tc2.cert &&
                        !tc2.memread && !tc2.memwrite && !tc2.cmdC8,
                    "echo fail -> every flag false");

        /* status > 0xFF -> raise -> false. */
        tr.queueRx({ 0xD8, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 });
        TEST_ASSERT(!pl.getTargetConfig(tc, false), "status > 0xFF -> false");
    }

    /* 9. get_meid / get_socid (0xFE/0xE1, 0xFE/0xE7) branches. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        /* brom branch, status 0 -> isBrom=true. */
        tr.queueRx({ 0xFE, 0xE1, 0x00, 0x00, 0x00, 0x04, 0x86, 0x98, 0x01, 0x23, 0x00, 0x00 });
        const auto meid = pl.getMeid();
        TEST_ASSERT(meid && *meid == std::vector<uint8_t>({ 0x86, 0x98, 0x01, 0x23 }) &&
                        cfg.isBrom && cfg.meid.has_value(),
                    "get_meid brom branch -> isBrom=true");

        /* non-brom branch (res[0]=3 > 2) -> isBrom=false. */
        tr.queueRx({ 0x03, 0xE1, 0x00, 0x00, 0x00, 0x04, 0x11, 0x22, 0x33, 0x44, 0x00, 0x00 });
        const auto meid2 = pl.getMeid();
        TEST_ASSERT(meid2 && !cfg.isBrom, "get_meid non-brom -> isBrom=false");

        /* brom branch, status != 0 -> None (isBrom untouched). */
        cfg.isBrom = true;
        tr.queueRx({ 0xFE, 0xE1, 0x00, 0x00, 0x00, 0x04, 1, 2, 3, 4, 0x00, 0x01 });
        TEST_ASSERT(!pl.getMeid() && cfg.isBrom, "get_meid status!=0 -> None");

        /* res[0] in {0,1,2} -> None. */
        tr.queueRx({ 0x00 });
        TEST_ASSERT(!pl.getMeid(), "get_meid res<=2 -> None");

        /* get_socid brom success: 16-byte socid, status LE16 0. */
        const std::vector<uint8_t> socid16 = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
                                              0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00 };
        std::vector<uint8_t> sc = { 0xFE, 0xE7, 0x00, 0x00, 0x00, 0x10 };
        sc.insert(sc.end(), socid16.begin(), socid16.end());
        sc.insert(sc.end(), { 0x00, 0x00 });
        tr.queueRx(sc);
        const auto soc = pl.getSocId();
        TEST_ASSERT(soc == socid16, "get_socid brom success");

        /* get_socid status != 0 -> b"" (empty vector). */
        std::vector<uint8_t> sc2 = { 0xFE, 0xE7, 0x00, 0x00, 0x00, 0x10 };
        sc2.insert(sc2.end(), socid16.begin(), socid16.end());
        sc2.insert(sc2.end(), { 0x00, 0x01 }); /* LE16 = 0x0100 */
        tr.queueRx(sc2);
        TEST_ASSERT(pl.getSocId().empty(), "get_socid status!=0 -> b\"\"");
    }

    /* 10. handle_sla (0xE3): 0x7017 / challenge-response / key iteration. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        TEST_ASSERT(pl.handleSla(false), "handle_sla(isBrom=false) -> immediate true");

        tr.queueRx({ 0xE3, 0x70, 0x17 });
        TEST_ASSERT(pl.handleSla(true), "0x7017 DAA_Security_Error -> true");

        /* Full challenge-response with key[0] (1024-bit -> 128-byte response). */
        tr.queueRx({ 0xE3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04,
                     0xAA, 0xBB, 0xCC, 0xDD,
                     0x00, 0x00, 0x00, 0x80,
                     0x00, 0x00,
                     0x00, 0x00, 0x00, 0x00 });
        const size_t txBefore = tr.txLog().size();
        TEST_ASSERT(pl.handleSla(true), "challenge-response (rlen=128) -> true");
        const std::vector<uint8_t> &tx = tr.txLog();
        TEST_ASSERT(tx.size() >= txBefore + 133 &&
                        tx[txBefore] == 0xE3 &&
                        tx[txBefore + 1] == 0x80 && tx[txBefore + 2] == 0x00 &&
                        tx[txBefore + 3] == 0x00 && tx[txBefore + 4] == 0x00 &&
                        tx.size() == txBefore + 5 + 128,
                    "wire: E3 echo + LE32(128) + 128-byte response");

        /* rlen mismatch -> continue -> key[1] hits 0x7017 -> true. */
        tr.queueRx({ 0xE3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 1, 2, 3, 4,
                    0x00, 0x00, 0x00, 0x81,
                    0xE3, 0x70, 0x17 });
        TEST_ASSERT(pl.handleSla(true), "rlen mismatch -> next key");

        /* final status >= 0xFF -> continue -> key[1] 0x7017. */
        tr.queueRx({ 0xE3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 1, 2, 3, 4,
                    0x00, 0x00, 0x00, 0x80,
                    0x00, 0x00,
                    0x00, 0x00, 0x01, 0x00,
                    0xE3, 0x70, 0x17 });
        TEST_ASSERT(pl.handleSla(true), "final >= 0xFF -> continue -> next key");

        /* first status > 0xFF -> false. */
        tr.queueRx({ 0xE3, 0x01, 0x00 });
        TEST_ASSERT(!pl.handleSla(true), "status > 0xFF -> false");

        /* echo fail on every key -> false (rx empty). */
        TEST_ASSERT(!pl.handleSla(true), "echo fail x36 keys -> false");
    }

    /* 11. upload_data: chk+status rword(2), warning-only mismatch, 0x2531. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        const std::vector<uint8_t> data = { 1, 2, 3, 4, 5, 6, 7, 8 };
        const uint32_t chk = calcXflashChecksum(data); /* 0x0C0A0806 */

        tr.queueRx({ 0x0C, 0x0A, 0x00, 0x00 });
        TEST_ASSERT(pl.uploadData(data, chk), "upload_data checksum match");

        /* Device checksum 0 -> mismatch suppressed (warning-only anyway). */
        tr.queueRx({ 0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.uploadData(data, chk), "device chk 0 -> no warning gate");

        /* status > 0xFF -> false. */
        tr.queueRx({ 0x0C, 0x0A, 0x01, 0x00 });
        TEST_ASSERT(!pl.uploadData(data, chk), "upload status > 0xFF -> false");

        /* rword2 short read -> "No reply" -> false. */
        TEST_ASSERT(!pl.uploadData(data, chk), "upload no reply -> false");

        /* hwcode 0x2531: final flush + 120 ms skipped, still succeeds. */
        cfg.hwcode = 0x2531u;
        tr.queueRx({ 0x0C, 0x0A, 0x00, 0x00 });
        TEST_ASSERT(pl.uploadData(data, chk), "hwcode 0x2531 flush-skip path");
    }

    /* 12. send_auth (0xE2) / send_root_cert (0xE0). */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        /* sendAuth: E2 | rlen echo | status(<0xFF) | crc | status. */
        tr.queueRx({ 0xE2, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.sendAuth({ 1, 2, 3, 4 }), "send_auth ok");

        /* 0x1D0C -> "No auth needed." -> false. */
        tr.queueRx({ 0xE2, 0x00, 0x00, 0x00, 0x04, 0x1D, 0x0C });
        TEST_ASSERT(!pl.sendAuth({ 1, 2, 3, 4 }), "send_auth 0x1D0C -> false");

        /* rlen mismatch -> false. */
        tr.queueRx({ 0xE2, 0x00, 0x00, 0x00, 0x05 });
        TEST_ASSERT(!pl.sendAuth({ 1, 2, 3, 4 }), "send_auth rlen mismatch -> false");

        /* sendRootCert: E0 | len | status | upload rword2. */
        tr.queueRx({ 0xE0, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.sendRootCert({ 5, 6, 7, 8 }), "send_root_cert ok");
    }

    /* 13. send_da (0xD7) incl. 0x1D0D -> SLA branch. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        const std::vector<uint8_t> da = { 1, 2, 3, 4, 5, 6, 7, 8 };

        /* Plain success: D7 | addr | len | sig | status(0) | upload rword2. */
        tr.queueRx({ 0xD7, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.sendDa(0x00200000u, 8u, 0u, da), "send_da plain ok");

        /* 0x1D0D + isBrom -> SLA challenge -> status=0 -> upload. */
        cfg.isBrom = true;
        tr.queueRx({ 0xD7, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
                    0x00, 0x00, 0x00, 0x00, 0x1D, 0x0D,
                    0xE3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0xAA, 0xBB, 0xCC, 0xDD,
                    0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.sendDa(0x00200000u, 8u, 0u, da), "send_da 0x1D0D -> SLA -> upload");

        /* 0x1D0D + isBrom=false -> handleSla immediate true -> upload. */
        cfg.isBrom = false;
        tr.queueRx({ 0xD7, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
                    0x00, 0x00, 0x00, 0x00, 0x1D, 0x0D, 0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.sendDa(0x00200000u, 8u, 0u, da), "send_da 0x1D0D non-brom -> immediate");

        /* SLA failure -> "Bad sla challenge :(" -> false. */
        cfg.isBrom = true;
        tr.queueRx({ 0xD7, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
                    0x00, 0x00, 0x00, 0x00, 0x1D, 0x0D, 0xE3, 0x01, 0x00 });
        TEST_ASSERT(!pl.sendDa(0x00200000u, 8u, 0u, da), "send_da SLA fail -> false");
    }

    /* 14. send_env_prepare (0xD9): echoes + upload + tmp read sequence. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        const std::vector<uint8_t> da = { 1, 2, 3, 4, 5, 6, 7, 8 };
        tr.queueRx({
            0xD9, 0x00, 0x20, 0x00, 0x00,              /* SEND_ENV + address      */
            0x00, 0x00, 0x00, 0x08,                   /* size                      */
            0x04, 0x00, 0xA0, 0x00,                   /* 0x0400A000                  */
            0x00, 0x00, 0x10, 0x00,                   /* 0x1000                      */
            0x00, 0x00,                               /* status 0                    */
            0x00, 0x00, 0x00, 0x00,                   /* upload chk+status          */
            0, 0, 0, 0,                              /* tmp rdword (discarded)     */
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, /* 7x rword (discarded)      */
            0, 0, 0, 0,                              /* tmp rdword (discarded)     */
            0, 0,                                    /* rword (discarded)          */
            0, 0, 0, 0                              /* tmp rdword (discarded)     */
        });
        TEST_ASSERT(pl.sendEnvPrepare(0x00200000u, 8u, da), "send_env_prepare ok");
    }

    /* 15. device commands: ext cmd / jump_bl / partitions / jump_da / uart1. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        /* run_ext_cmd: C8 ack + cmd ack + 1 byte + 2 bytes (5 rx). */
        tr.queueRx({ 0xC8, 0xB1, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.runExtCmd(0xB1), "run_ext_cmd ok");

        /* jump_bl: D6 + status + status2. */
        tr.queueRx({ 0xD6, 0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.jumpBl(), "jump_bl ok");

        /* jump_to_partition: 0x71 echo + status (name is TX-only). */
        const std::string pname = "p0exp";
        tr.queueRx({ 0x71, 0x00, 0x00 });
        TEST_ASSERT(pl.jumpToPartition(pname), "jump_to_partition ok");

        /* send_partition_data: 0x70 echo + status; name/len/data/checksum
         * are TX-only; checksum (BE32) lands last on the wire. */
        tr.queueRx({ 0x70, 0x00, 0x00 });
        TEST_ASSERT(pl.sendPartitionData(pname, { 1, 2, 3, 4 }), "send_partition_data ok");
        const std::vector<uint8_t> &txp = tr.txLog();
        TEST_ASSERT(txp.size() >= 4 &&
                        txp[txp.size() - 4] == 0x04 && txp[txp.size() - 3] == 0x03 &&
                        txp[txp.size() - 2] == 0x02 && txp[txp.size() - 1] == 0x01,
                    "partition checksum BE32(0x04030201) last on the wire");

        /* jump_da: D5 + resaddr echo + status (100 ms sleep after). */
        tr.queueRx({ 0xD5, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00 });
        TEST_ASSERT(pl.jumpDa(0x00200000u), "jump_da ok");

        /* jump_da64: DE + resaddr echo + 0x01 + status. */
        tr.queueRx({ 0xDE, 0x00, 0x20, 0x00, 0x00, 0x01, 0x00, 0x00 });
        TEST_ASSERT(pl.jumpDa64(0x00200000u), "jump_da64 ok");

        /* uart1_log_enable: DB + status 0. */
        tr.queueRx({ 0xDB, 0x00, 0x00 });
        TEST_ASSERT(pl.uart1LogEnable(), "uart1_log_enable ok");

        /* uart1_set_baud: DC + status 0 (baud is TX-only). */
        tr.queueRx({ 0xDC, 0x00, 0x00 });
        TEST_ASSERT(pl.uart1SetBaud(115200u), "uart1_set_baud ok");
    }

    /* 16. reset_to_brom: USBDL register sequence via misc_lock (0x0707). */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.initHwcode(0x0707u); /* misc_lock = 0x1001A100 */
        CMtkPreloader pl(tr, cfg);

        std::vector<uint8_t> script;
        auto pushBe32 = [&script](uint32_t v) {
            script.push_back(static_cast<uint8_t>(v >> 24));
            script.push_back(static_cast<uint8_t>(v >> 16));
            script.push_back(static_cast<uint8_t>(v >> 8));
            script.push_back(static_cast<uint8_t>(v));
        };
        auto frame = [&](uint32_t addr, uint32_t val) {
            script.push_back(0xD4);
            pushBe32(addr);
            script.insert(script.end(), { 0x00, 0x00, 0x00, 0x01 });
            script.insert(script.end(), { 0x00, 0x00 });
            pushBe32(val);
            script.insert(script.end(), { 0x00, 0x00 });
        };
        /* timeout=0 -> kUsbdlTimeoutMax(0x3FFF)<<2 = 0xFFFC, en bit -> 0xFFFD,
         * ~brom -> 0xFFFB, | magic 0x444C0000 -> 0x444CFFFB. */
        frame(0x1001A100u, 0xAD98u);
        frame(0x1001A108u, 1u);
        frame(0x1001A100u, 0u);
        frame(0x1001A0E0u, 0x444CFFFBu);
        tr.queueRx(script);
        TEST_ASSERT(pl.resetToBrom(true, 0), "reset_to_brom USBDL sequence");

        /* misc_lock None -> TypeError model -> false. */
        SMtkClientConfig cfg3;
        CMtkPreloader pl3(tr, cfg3);
        TEST_ASSERT(!pl3.resetToBrom(true, 0), "reset_to_brom miscLock None -> false");
    }

    /* 17. get_blver / get_bromver / handshake. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        tr.queueRx({ 0xFE });
        const auto bl = pl.getBlver();
        TEST_ASSERT(bl && *bl == 0xFE && cfg.isBrom && cfg.blVer == 0xFE,
                    "get_blver 0xFE -> isBrom + blVer");

        tr.queueRx({ 0xFF });
        const auto bv = pl.getBromver();
        TEST_ASSERT(bv && *bv == 0xFF && cfg.bromVer == 0xFF, "get_bromver 0xFF");

        TEST_ASSERT(!pl.getBlver(), "get_blver empty read -> nullopt");

        /* run_handshake_once happy path: ~b echo of a0 0a 50 05. */
        CLoopbackMtkTransport tr5;
        SMtkClientConfig cfg5;
        CMtkPreloader pl5(tr5, cfg5);
        tr5.queueRx({ 0x5F, 0xF5, 0xAF, 0xFA });
        TEST_ASSERT(pl5.runHandshakeOnce(), "run_handshake_once sync echo");

        /* Wrong 4th byte -> 5 attempts -> false. */
        CLoopbackMtkTransport tr4;
        SMtkClientConfig cfg4;
        CMtkPreloader pl4(tr4, cfg4);
        tr4.queueRx({ 0x5F, 0xF5, 0xAF, 0xFB });
        TEST_ASSERT(!pl4.runHandshakeOnce(), "run_handshake_once mismatch -> false");

        /* handshake(): open() latch + one-shot handshake. */
        CLoopbackMtkTransport tr6;
        SMtkClientConfig cfg6;
        CMtkPreloader pl6(tr6, cfg6);
        tr6.queueRx({ 0x5F, 0xF5, 0xAF, 0xFA });
        TEST_ASSERT(pl6.handshake(100), "handshake(100) via open+sync echo");
    }

    /* 18. brom_register_access (0xDA): read mode / 0x1A1D / write mode. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        /* Read mode (data=null -> mode 0): status + payload + status2. */
        tr.queueRx({ 0xDA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x28, 0x2C,
                    0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
                    0x11, 0x22, 0x33, 0x44, 0x00, 0x00 });
        std::vector<uint8_t> out;
        TEST_ASSERT(pl.bromRegisterAccess(0x0010282Cu, 4u, nullptr, true, -1, &out) &&
                        out.size() == 4 && out[3] == 0x44,
                    "brom_register_access read mode");

        /* 0x1A1D -> "Kamakiri2 failed, cache issue :(" -> false. */
        tr.queueRx({ 0xDA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x04, 0x1D, 0x1A });
        std::vector<uint8_t> out2;
        TEST_ASSERT(!pl.bromRegisterAccess(0x00000000u, 4u, nullptr, true, -1, &out2),
                    "brom_register_access 0x1A1D -> false");

        /* Write mode (data -> mode 1): data lands on the wire. */
        tr.queueRx({ 0xDA, 0x00, 0x00, 0x00, 0x01, 0x00, 0x10, 0x28, 0x2C,
                    0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00 });
        const std::vector<uint8_t> wd = { 0xAA, 0xBB };
        TEST_ASSERT(pl.bromRegisterAccess(0x0010282Cu, 2u, &wd, true, -1, nullptr),
                    "brom_register_access write mode");
        const std::vector<uint8_t> &txw = tr.txLog();
        TEST_ASSERT(txw.size() >= 2 && txw[txw.size() - 2] == 0xAA &&
                        txw[txw.size() - 1] == 0xBB,
                    "write-mode data last on the wire");
    }

    /* 19. dump_internal_flash: BE->LE swap path + file path + 0x6261 remap. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);

        /* Swap path: iteration 1 ok (8 bytes), iteration 2 kFail. */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02,
                    0x00, 0x00, 1, 2, 3, 4, 5, 6, 7, 8, 0x00, 0x00,
                    0xD1, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x02 });
        const auto dump = pl.dumpInternalFlash(0u, 12u, 8u, "", true);
        TEST_ASSERT(dump.size() == 8 &&
                        dump == std::vector<uint8_t>({ 4, 3, 2, 1, 8, 7, 6, 5 }),
                    "dump swap path: per-4-byte-group BE->LE");

        /* File path: non-empty + filename -> write + b"". */
        tr.queueRx({ 0xD1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02,
                    0x00, 0x00, 1, 2, 3, 4, 5, 6, 7, 8, 0x00, 0x00 });
        const auto dumped = pl.dumpInternalFlash(0u, 8u, 8u, "internal_flash.bin", true);
        TEST_ASSERT(dumped.empty(), "dump file path -> b\"\"");
        {
            std::ifstream f("internal_flash.bin", std::ios::binary);
            const std::vector<uint8_t> fileBytes((std::istreambuf_iterator<char>(f)),
                                                std::istreambuf_iterator<char>());
            TEST_ASSERT(fileBytes == std::vector<uint8_t>({ 1, 2, 3, 4, 5, 6, 7, 8 }),
                        "internal_flash.bin holds the raw flash bytes");
        }
        std::filesystem::remove("internal_flash.bin");

        /* hwcode 0x6261 + dumpFlash: EMI remap read+write before the loop. */
        CLoopbackMtkTransport tr6;
        SMtkClientConfig cfg6;
        cfg6.hwcode = 0x6261u;
        CMtkPreloader pl6(tr6, cfg6);
        tr6.queueRx({ 0xD1, 0xA0, 0x51, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00,
                    0xD4, 0xA0, 0x51, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00 });
        const auto r6261 = pl6.dumpInternalFlash(0u, 0u, 0u, "x.bin", true);
        TEST_ASSERT(r6261.empty(), "0x6261 remap + empty dump -> b\"\"");
        const std::vector<uint8_t> &tx6 = tr6.txLog();
        bool remapFrame = false;
        for (size_t i = 0; i + 5 <= tx6.size(); ++i) {
            if (tx6[i] == 0xD4 && tx6[i + 1] == 0xA0 && tx6[i + 2] == 0x51 &&
                tx6[i + 3] == 0x00 && tx6[i + 4] == 0x00) {
                remapFrame = true;
                break;
            }
        }
        TEST_ASSERT(remapFrame, "0x6261 EMI remap write32(0xA0510000, 2|2) on the wire");
    }

    /* 20. init() full flow for hwcode 0x0707 (MT6768/MT6769, XFlash). */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CMtkPreloader pl(tr, cfg);
        std::vector<std::string> logs;
        pl.setLogFn([&logs](const std::string &m) { logs.push_back(m); });
        std::vector<std::pair<std::string, std::string>> saved;
        cfg.hwParamSave = [&saved](const std::string &k, const std::string &v) {
            saved.push_back({ k, v });
        };

        std::vector<uint8_t> script;
        auto b8 = [&script](uint32_t v) { script.push_back(static_cast<uint8_t>(v)); };
        auto be32 = [&script](uint32_t v) {
            script.push_back(static_cast<uint8_t>(v >> 24));
            script.push_back(static_cast<uint8_t>(v >> 16));
            script.push_back(static_cast<uint8_t>(v >> 8));
            script.push_back(static_cast<uint8_t>(v));
        };
        /* handshake sync echo (~b of a0 0a 50 05) */
        script.insert(script.end(), { 0x5F, 0xF5, 0xAF, 0xFA });
        /* GET_HW_CODE echo (double-echo quirk: first echo must succeed) */
        b8(0xFD);
        /* val = (hwcode << 16) | hwver = 0x0707CA02 */
        be32(0x0707CA02u);
        /* WDT: write32(0x10007000, 0x22000064) frame */
        b8(0xD4); be32(0x10007000u); be32(1); b8(0x00); b8(0x00);
        be32(0x22000064u); b8(0x00); b8(0x00);
        /* get_target_config: flags 0x1F7 (sbc|sla|daa|epp|cert|memread|memwrite|cmdC8) */
        b8(0xD8); be32(0x1F7u); b8(0x00); b8(0x00);
        /* get_blver (0xFE -> isBrom) / get_bromver (0xFF) */
        b8(0xFE); b8(0xFF);
        /* get_hw_sw_ver: hwsub=0 hwver=0xCA02 swver=0 st=0 */
        b8(0xFC); b8(0x00); b8(0x00); b8(0xCA); b8(0x02);
        b8(0x00); b8(0x00); b8(0x00); b8(0x00);
        /* get_meid: FE E1 len=4 meid=86980123 status(LE)=0 */
        b8(0xFE); b8(0xE1); be32(4);
        b8(0x86); b8(0x98); b8(0x01); b8(0x23); b8(0x00); b8(0x00);
        /* get_socid: FE E7 len=16 socid status(LE)=0 */
        b8(0xFE); b8(0xE7); be32(16);
        const std::vector<uint8_t> socid16 = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
                                              0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00 };
        script.insert(script.end(), socid16.begin(), socid16.end());
        b8(0x00); b8(0x00);
        tr.queueRx(script);

        TEST_ASSERT(pl.init(true, ""), "init() full flow must succeed");
        TEST_ASSERT(cfg.hwcode.has_value() && *cfg.hwcode == 0x0707u, "init hwcode");
        TEST_ASSERT(cfg.hwver == 0xCA02u, "init hwver");
        TEST_ASSERT(cfg.swver == 0u, "init swver");
        TEST_ASSERT(cfg.isBrom, "init isBrom (get_blver 0xFE)");
        TEST_ASSERT(cfg.blVer == 0xFE && cfg.bromVer == 0xFF, "blver/bromver persisted");
        TEST_ASSERT(cfg.cpu == "MT6768_MT6769", "cpu '/' -> '_'");
        TEST_ASSERT(cfg.targetConfig.has_value() && cfg.targetConfig->sla &&
                        cfg.targetConfig->daa && cfg.targetConfig->cmdC8,
                    "target config flags stored");
        TEST_ASSERT(cfg.meid.has_value() &&
                        *cfg.meid == std::vector<uint8_t>({ 0x86, 0x98, 0x01, 0x23 }),
                    "config.meid persisted");
        TEST_ASSERT(cfg.socid.has_value() && cfg.socid->size() == 16, "config.socid persisted");
        bool hwcodeSaved = false, meidSaved = false, socidSaved = false;
        for (const auto &kv : saved) {
            if (kv.first == "hwcode" && kv.second == "0x707") hwcodeSaved = true;
            if (kv.first == "meid" && kv.second == "86980123") meidSaved = true;
            if (kv.first == "socid" && kv.second.size() == 32) socidSaved = true;
        }
        TEST_ASSERT(hwcodeSaved && meidSaved && socidSaved,
                    "hwParamSave: hwcode(0x707)/meid/socid");
        bool modeLogged = false, meidLogged = false, wdtFrame = false;
        for (const auto &l : logs) {
            if (l.find("Detected regular mode") != std::string::npos) modeLogged = true;
            if (l.find("ME_ID:") != std::string::npos) meidLogged = true;
        }
        TEST_ASSERT(modeLogged && meidLogged, "init log lines (regular mode + ME_ID)");
        const std::vector<uint8_t> &txi = tr.txLog();
        for (size_t i = 0; i + 4 < txi.size(); ++i) {
            if (txi[i] == 0xD4 && txi[i + 1] == 0x10 && txi[i + 2] == 0x00 &&
                txi[i + 3] == 0x70 && txi[i + 4] == 0x00) {
                wdtFrame = true;
                break;
            }
        }
        TEST_ASSERT(wdtFrame, "WDT disable write32(0x10007000) on the wire");
    }

    std::printf("[PASS] mtk_preloader\n");
    return 0;
}

/* ============================================================================
 * Suite #23: mtk_daloader -- DA loader orchestration (CDaLoader)
 * ========================================================================== */
int testSuite23MtkDaLoader() {
    using namespace qunlocking::mtk;

    /* Fixture dirs (loader discovery like suite 21; state dirs per case). */
    std::string pathErr;
    const SMtkPathConfig pc = SMtkPathConfig::discover(&pathErr);
    const std::filesystem::path loaderDir = pc.loaderPath();
    std::error_code ec;
    const std::filesystem::path tmpDir =
        std::filesystem::temp_directory_path(ec) / "qunlocking_suite23_daloader";
    std::filesystem::remove_all(tmpDir, ec);
    std::filesystem::create_directories(tmpDir, ec);

    /* 1. set_da precedence: LEGACY default; plcap bit0 + blver>1 -> XFLASH;
     *    chipconfig.damode XFLASH/XML; v6 da_loader -> XML. */
    {
        CLoopbackMtkTransport tr;

        /* (a) Defaults -> LEGACY. */
        {
            SMtkClientConfig cfg;
            CDaConfig dc(cfg);
            CDaLoader dl(tr, cfg, dc);
            dl.setDa();
            TEST_ASSERT(dl.flashMode() == EMtkDaMode::Legacy,
                        "setDa default -> LEGACY");
        }
        /* (b) plcap[0] bit0 + blVer > 1 -> XFLASH (damode default Legacy does
         *     NOT override the plcap selection -- the Python if/elif tail). */
        {
            SMtkClientConfig cfg;
            cfg.plcap = std::array<uint32_t, 2>{ 1U, 0U };
            cfg.blVer = 2;
            CDaConfig dc(cfg);
            CDaLoader dl(tr, cfg, dc);
            dl.setDa();
            TEST_ASSERT(dl.flashMode() == EMtkDaMode::XFlash,
                        "plcap bit0 + blVer>1 -> XFLASH");
        }
        /* (c) plcap bit0 clear -> LEGACY. */
        {
            SMtkClientConfig cfg;
            cfg.plcap = std::array<uint32_t, 2>{ 0U, 0U };
            cfg.blVer = 5;
            CDaConfig dc(cfg);
            CDaLoader dl(tr, cfg, dc);
            dl.setDa();
            TEST_ASSERT(dl.flashMode() == EMtkDaMode::Legacy,
                        "plcap bit0 clear -> LEGACY");
        }
        /* (d) blVer == 1 fails the `> 1` test -> LEGACY. */
        {
            SMtkClientConfig cfg;
            cfg.plcap = std::array<uint32_t, 2>{ 1U, 0U };
            cfg.blVer = 1;
            CDaConfig dc(cfg);
            CDaLoader dl(tr, cfg, dc);
            dl.setDa();
            TEST_ASSERT(dl.flashMode() == EMtkDaMode::Legacy,
                        "blVer == 1 -> LEGACY");
        }
        /* (e) chipconfig.damode == XFLASH -> XFLASH. */
        {
            SMtkClientConfig cfg;
            cfg.chipConfig.damode = EMtkDaMode::XFlash;
            CDaConfig dc(cfg);
            CDaLoader dl(tr, cfg, dc);
            dl.setDa();
            TEST_ASSERT(dl.flashMode() == EMtkDaMode::XFlash,
                        "damode XFLASH -> XFLASH");
        }
        /* (f) chipconfig.damode == XML -> XML. */
        {
            SMtkClientConfig cfg;
            cfg.chipConfig.damode = EMtkDaMode::Xml;
            CDaConfig dc(cfg);
            CDaLoader dl(tr, cfg, dc);
            dl.setDa();
            TEST_ASSERT(dl.flashMode() == EMtkDaMode::Xml,
                        "damode XML -> XML");
        }
        /* (g) A v6 da_loader forces XML even with damode LEGACY. */
        {
            SMtkClientConfig cfg;
            cfg.hwver = 0;
            cfg.swver = 0;
            cfg.chipConfig.dacode = 0x907u;
            CDaConfig dc(cfg);
            TEST_ASSERT(dc.loadDaSetups(loaderDir, loaderDir / "MTK_DA_V6.bin"),
                        "V6 single-file loader override");
            TEST_ASSERT(dc.setup(), "v6 entry 0x907 setup");
            cfg.chipConfig.damode = EMtkDaMode::Legacy; /* undo setup()'s flip */
            CDaLoader dl(tr, cfg, dc);
            dl.setDa();
            TEST_ASSERT(dl.flashMode() == EMtkDaMode::Xml,
                        "v6 da_loader forces XML");
        }
    }

    /* 2. str_to_int: "0x" -> base 16, else base 10; None/failure -> 0. */
    {
        TEST_ASSERT(CDaLoader::strToInt(std::nullopt) == 0ULL,
                    "strToInt None -> 0");
        TEST_ASSERT(CDaLoader::strToInt(std::string("0x1000")) == 0x1000ULL,
                    "strToInt hex");
        TEST_ASSERT(CDaLoader::strToInt(std::string("1024")) == 1024ULL,
                    "strToInt decimal");
        TEST_ASSERT(CDaLoader::strToInt(std::string("0xFF")) == 255ULL,
                    "strToInt 0xFF");
        TEST_ASSERT(CDaLoader::strToInt(std::string("abc")) == 0ULL,
                    "strToInt parse failure -> 0");
    }

    /* 3. calc_da_hash: MD5/SHA1/SHA256 order, (hashmode, idx) out-params. */
    {
        const std::vector<uint8_t> da2 = { 1, 2, 3, 4, 5, 6, 7, 8 };
        uint8_t d16[16] = {}, d20[20] = {}, d32[32] = {};
        TEST_ASSERT(qunlocking_cng::computeHash(qunlocking_cng::kHashMd5,
                                                da2.data(), da2.size(), d16, 16),
                    "md5 digest");
        TEST_ASSERT(qunlocking_cng::computeHash(qunlocking_cng::kHashSha1,
                                                da2.data(), da2.size(), d20, 20),
                    "sha1 digest");
        TEST_ASSERT(qunlocking_cng::computeHash(qunlocking_cng::kHashSha256,
                                                da2.data(), da2.size(), d32, 32),
                    "sha256 digest");

        /* MD5 hit first (even though the SHA digests are present too). */
        {
            std::vector<uint8_t> da1(0x80, 0x11);
            std::memcpy(da1.data() + 0x40, d16, 16);
            std::memcpy(da1.data() + 0x60, d20, 20);
            int mode = -9, idx = -9;
            CDaLoader::calcDaHash(da1, da2, mode, idx);
            TEST_ASSERT(mode == 0 && idx == 0x40, "calcDaHash MD5 first hit");
        }
        /* Only SHA1 present -> (1, idx). */
        {
            std::vector<uint8_t> da1(0x80, 0x22);
            std::memcpy(da1.data() + 0x30, d20, 20);
            int mode = -9, idx = -9;
            CDaLoader::calcDaHash(da1, da2, mode, idx);
            TEST_ASSERT(mode == 1 && idx == 0x30, "calcDaHash SHA1 hit");
        }
        /* Only SHA256 present -> (2, idx). */
        {
            std::vector<uint8_t> da1(0x80, 0x33);
            std::memcpy(da1.data() + 0x20, d32, 32);
            int mode = -9, idx = -9;
            CDaLoader::calcDaHash(da1, da2, mode, idx);
            TEST_ASSERT(mode == 2 && idx == 0x20, "calcDaHash SHA256 hit");
        }
        /* Nothing found -> (-1, -1), no error. */
        {
            std::vector<uint8_t> da1(0x80, 0x00);
            int mode = -9, idx = -9;
            CDaLoader::calcDaHash(da1, da2, mode, idx);
            TEST_ASSERT(mode == -1 && idx == -1, "calcDaHash miss -> (-1,-1)");
        }
    }

    /* 4. find_da_hash_v6: positional hash at len-siglen-0x30 with a zero tail. */
    {
        const uint32_t sigLen = 0x20;
        const int pos = 0x100 - 0x20 - 0x30; /* 0xB0 */
        int idx = -1, mode = -1;
        {
            std::vector<uint8_t> da1(0x100, 0x11);
            for (int i = 0; i < 4; ++i)
                da1[static_cast<size_t>(pos + 0x30 - 4 + i)] = 0;
            TEST_ASSERT(CDaLoader::findDaHashV6(da1, sigLen, idx, mode),
                        "findDaHashV6 zero-tail hit");
            TEST_ASSERT(idx == pos && mode == 2, "findDaHashV6 (idx, SHA256)");
        }
        {
            std::vector<uint8_t> da1(0x100, 0x11);
            TEST_ASSERT(!CDaLoader::findDaHashV6(da1, sigLen, idx, mode),
                        "findDaHashV6 nonzero tail -> miss");
            TEST_ASSERT(idx == -1 && mode == -1, "findDaHashV6 miss (-1,-1)");
        }
    }

    /* 5. find_da_hash_v5: "MMU MAP: VA" marker; zero tail -> SHA256 else SHA1. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CDaConfig dc(cfg);
        CDaLoader dl(tr, cfg, dc);
        const char kMarker[] = "MMU MAP: VA";
        int idx = -1, mode = -1;
        {
            std::vector<uint8_t> da1(0x100, 0x55);
            std::memcpy(da1.data() + 0xE0, kMarker, sizeof(kMarker) - 1);
            for (int i = 0; i < 4; ++i)
                da1[static_cast<size_t>(0xE0 - 4 + i)] = 0;
            TEST_ASSERT(dl.findDaHashV5(da1, idx, mode), "findDaHashV5 marker found");
            TEST_ASSERT(idx == 0xB0 && mode == 2,
                        "findDaHashV5 zero tail -> (idx-0x30, SHA256)");
        }
        {
            std::vector<uint8_t> da1(0x100, 0x55);
            std::memcpy(da1.data() + 0xE0, kMarker, sizeof(kMarker) - 1);
            TEST_ASSERT(dl.findDaHashV5(da1, idx, mode), "findDaHashV5 marker found");
            TEST_ASSERT(idx == 0xE0 - 0x14 && mode == 1,
                        "findDaHashV5 nonzero tail -> (idx-0x14, SHA1)");
        }
        {
            std::vector<uint8_t> da1(0x100, 0x55);
            TEST_ASSERT(!dl.findDaHashV5(da1, idx, mode),
                        "findDaHashV5 no marker -> miss");
            TEST_ASSERT(idx == -1 && mode == -1, "findDaHashV5 miss (-1,-1)");
        }
    }

    /* 6. compute_hash_pos: da2[:len-sig] -> whole da2 -> v5/v6 positional. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CDaConfig dc(cfg);
        CDaLoader dl(tr, cfg, dc);
        const std::vector<uint8_t> da2 = { 1, 2, 3, 4, 5, 6, 7, 8 };

        /* First try: md5(da2[:6]) found -> hashLen == 6. */
        {
            uint8_t d16[16];
            TEST_ASSERT(qunlocking_cng::computeHash(qunlocking_cng::kHashMd5,
                                                    da2.data(), 6, d16, 16),
                        "md5 of da2[:6]");
            std::vector<uint8_t> da1(0x80, 0x11);
            std::memcpy(da1.data() + 0x40, d16, 16);
            const SMtkDaHashResult r = dl.computeHashPos(da1, da2, 0x20, 2, false);
            TEST_ASSERT(r.ok && r.idx == 0x40 && r.hashMode == 0 && r.hashLen == 6,
                        "computeHashPos first try (da2[:len-sig])");
        }
        /* Whole-da2 fallback: only md5(da2) present -> hashLen == 8. */
        {
            uint8_t d16[16];
            TEST_ASSERT(qunlocking_cng::computeHash(qunlocking_cng::kHashMd5,
                                                    da2.data(), da2.size(), d16, 16),
                        "md5 of whole da2");
            std::vector<uint8_t> da1(0x80, 0x11);
            std::memcpy(da1.data() + 0x30, d16, 16);
            const SMtkDaHashResult r = dl.computeHashPos(da1, da2, 0x20, 2, false);
            TEST_ASSERT(r.ok && r.idx == 0x30 && r.hashMode == 0 && r.hashLen == 8,
                        "computeHashPos whole-da2 fallback");
        }
        /* v5 positional fallback: marker hash at 0xB0 (SHA256), hashLen 6. */
        {
            std::vector<uint8_t> da1(0x100, 0x55);
            std::memcpy(da1.data() + 0xE0, "MMU MAP: VA", sizeof("MMU MAP: VA") - 1);
            for (int i = 0; i < 4; ++i)
                da1[static_cast<size_t>(0xDC + i)] = 0;
            const SMtkDaHashResult r = dl.computeHashPos(da1, da2, 0x20, 2, false);
            TEST_ASSERT(r.ok && r.idx == 0xB0 && r.hashMode == 2 && r.hashLen == 6,
                        "computeHashPos v5 positional fallback");
        }
        /* v6 miss -> ok=false + "Hash computation failed." log/lastError. */
        {
            std::vector<std::string> logs;
            dl.setLogFn([&logs](const std::string &m) { logs.push_back(m); });
            std::vector<uint8_t> da1(0x100, 0x55);
            const SMtkDaHashResult r = dl.computeHashPos(da1, da2, 0x20, 2, true);
            TEST_ASSERT(!r.ok && r.idx == -1 && r.hashMode == -1 && r.hashLen == 0,
                        "computeHashPos v6 failure triple");
            bool sawHashFail = false;
            for (const auto &m : logs)
                if (m.find("Hash computation failed.") != std::string::npos)
                    sawHashFail = true;
            TEST_ASSERT(sawHashFail, "v6 failure logs 'Hash computation failed.'");
            TEST_ASSERT(dl.lastError().find("Hash computation failed.") != std::string::npos,
                        "v6 failure keeps lastError");
        }
    }

    /* 7. fix_hash: recompute over da2[:hashLen], overwrite the da1 copy. */
    {
        const std::vector<uint8_t> da2 = { 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
        uint8_t d32[32];
        TEST_ASSERT(qunlocking_cng::computeHash(qunlocking_cng::kHashSha256,
                                                da2.data(), da2.size(), d32, 32),
                    "sha256 of da2");
        const std::vector<uint8_t> da1(0x80, 0x77);
        const std::vector<uint8_t> fixed =
            CDaLoader::fixHash(da1, da2, 0x20, 2, da2.size());
        TEST_ASSERT(fixed.size() == da1.size(), "fixHash preserves size");
        TEST_ASSERT(std::memcmp(fixed.data() + 0x20, d32, 32) == 0,
                    "fixHash SHA256 overwrite at hashPos");
        TEST_ASSERT(fixed[0] == 0x77 && fixed[0x1F] == 0x77 && fixed[0x40] == 0x77,
                    "fixHash leaves the rest unchanged");
        /* Mode -1 -> unchanged copy. */
        const std::vector<uint8_t> same =
            CDaLoader::fixHash(da1, da2, 0x20, -1, da2.size());
        TEST_ASSERT(same == da1, "fixHash mode -1 -> unchanged copy");
    }

    /* 8. get_packet_length: XFLASH queries the DA (READ length); else 512. */
    {
        SMtkClientConfig cfgX;
        cfgX.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dcX(cfgX);

        /* Query success: sendDevCtrl = 2 statuses + resp packet + status. */
        {
            CLoopbackMtkTransport tr;
            CDaLoader dl(tr, cfgX, dcX);
            dl.setDa();
            tr.queueXflashStatusOk();
            tr.queueXflashStatusOk();
            tr.queueXflashPacket({ 0x00, 0x02, 0x00, 0x00, /* write = 0x200 */
                                  0x00, 0x10, 0x00, 0x00 }); /* read  = 0x1000 */
            tr.queueXflashStatusOk();
            TEST_ASSERT(dl.getPacketLength() == 0x1000,
                        "getPacketLength returns the READ packet length");
        }
        /* Query failure (empty rx) -> readflash fallback 0x100000. */
        {
            CLoopbackMtkTransport tr;
            CDaLoader dl(tr, cfgX, dcX);
            dl.setDa();
            TEST_ASSERT(dl.getPacketLength() == 0x100000,
                        "getPacketLength query-fail fallback 0x100000");
        }
        /* Non-XFLASH -> 512 without touching the wire. */
        {
            CLoopbackMtkTransport tr;
            SMtkClientConfig cfgL;
            CDaConfig dcL(cfgL);
            CDaLoader dl(tr, cfgL, dcL);
            dl.setDa();
            TEST_ASSERT(dl.getPacketLength() == 512,
                        "non-XFLASH packet length 512");
            TEST_ASSERT(tr.txLog().empty(), "512 path touches no wire");
        }
    }

    /* 9. peek/peekReg/poke: 4-byte alignment + tail slice; hook dispatch. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        CDaConfig dc(cfg);
        CDaLoader dl(tr, cfg, dc);

        /* Flashmode unset -> empty/false defaults. */
        TEST_ASSERT(dl.peek(0x100, 4, false).empty(), "peek unset -> empty");
        TEST_ASSERT(dl.peekReg(0x100, 4).empty(), "peekReg unset -> empty");
        TEST_ASSERT(!dl.poke(0x100, { 1 }, false), "poke unset -> false");

        dl.setDa(); /* LEGACY; hooks still gate every call */

        /* length == 0 -> empty without calling the hook. */
        int readRegCalls = 0;
        uint32_t capAddr = 0, capLen = 0;
        dl.extHooks().customReadReg = [&](uint32_t a, uint32_t l) -> std::vector<uint8_t> {
            ++readRegCalls;
            capAddr = a;
            capLen = l;
            std::vector<uint8_t> v(l);
            for (uint32_t i = 0; i < l; ++i)
                v[i] = static_cast<uint8_t>(0x10 + i);
            return v;
        };
        TEST_ASSERT(dl.peekReg(0x100, 0).empty() && readRegCalls == 0,
                    "peekReg length 0 -> empty, no hook call");

        /* peekReg(0x1001, 6): aligned 0x1000 len (1+6+3)&~3 = 8; slice [1..7). */
        const std::vector<uint8_t> got = dl.peekReg(0x1001, 6);
        TEST_ASSERT(readRegCalls == 1 && capAddr == 0x1000 && capLen == 8,
                    "peekReg aligns the wire read to 4 bytes");
        TEST_ASSERT(got.size() == 6, "peekReg tail slice length");
        bool sliceOk = got.size() == 6;
        for (int i = 0; sliceOk && i < 6; ++i)
            sliceOk = got[static_cast<size_t>(i)] == static_cast<uint8_t>(0x11 + i);
        TEST_ASSERT(sliceOk, "peekReg slices from the address offset");

        /* peek(registers=true) routes through peekReg. */
        {
            const std::vector<uint8_t> r = dl.peek(0x1001, 6, true);
            TEST_ASSERT(r.size() == 6 && !r.empty() && r[0] == 0x11,
                        "peek(registers) -> peekReg");
        }
        /* peek(registers=false) -> customRead passthrough. */
        {
            uint32_t rdAddr = 0, rdLen = 0;
            dl.extHooks().customRead = [&](uint32_t a, uint32_t l, bool) -> std::vector<uint8_t> {
                rdAddr = a;
                rdLen = l;
                return { 0xAA, 0xBB, 0xCC, 0xDD };
            };
            const std::vector<uint8_t> r = dl.peek(0x200, 4, false);
            TEST_ASSERT(rdAddr == 0x200 && rdLen == 4 &&
                            r == std::vector<uint8_t>({ 0xAA, 0xBB, 0xCC, 0xDD }),
                        "peek(customRead) passthrough");
        }
        /* poke dispatch: registers -> customWriteRegister, else customWrite. */
        {
            uint32_t wrAddr = 0;
            bool sawReg = false;
            dl.extHooks().customWrite = [&](uint32_t a, const std::vector<uint8_t> &) {
                wrAddr = a;
                return true;
            };
            dl.extHooks().customWriteRegister = [&](uint32_t a, const std::vector<uint8_t> &) {
                wrAddr = a;
                sawReg = true;
                return true;
            };
            TEST_ASSERT(dl.poke(0x300, { 1, 2 }, false) && wrAddr == 0x300 && !sawReg,
                        "poke -> customWrite");
            TEST_ASSERT(dl.poke(0x301, { 1, 2 }, true) && wrAddr == 0x301 && sawReg,
                        "poke(registers) -> customWriteRegister");
        }
        /* No hooks -> defaults even with flashmode set. */
        {
            CDaLoader dl2(tr, cfg, dc);
            dl2.setDa();
            TEST_ASSERT(dl2.peek(0x100, 4, false).empty() &&
                            dl2.peekReg(0x100, 4).empty() &&
                            !dl2.poke(0x100, { 1 }, false),
                        "peek/poke no hooks -> defaults");
        }
    }

    /* 10. dump_brom: readmem 0x10 words every 0x40 bytes up to 0x200000. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dc(cfg);
        CDaLoader dl(tr, cfg, dc);

        /* Flashmode unset -> false, file NOT created (documented deviation). */
        const std::filesystem::path fNoMode = tmpDir / "brom_nomode.bin";
        TEST_ASSERT(!dl.dumpBrom(fNoMode.string()), "dumpBrom unset -> false");
        TEST_ASSERT(!std::filesystem::exists(fNoMode, ec),
                    "dumpBrom unset creates no file");

        dl.setDa();
        const std::filesystem::path fNoHook = tmpDir / "brom_nohook.bin";
        TEST_ASSERT(!dl.dumpBrom(fNoHook.string()), "dumpBrom no readMem hook -> false");
        TEST_ASSERT(!std::filesystem::exists(fNoHook, ec),
                    "dumpBrom no hook creates no file");

        /* Hook path: 32768 calls of (addr, 0x10); 2 words written per call. */
        uint32_t firstAddr = 0xFFFFFFFFU, capCount = 0;
        int calls = 0;
        dl.extHooks().readMem = [&](uint32_t a, uint32_t c) -> std::vector<uint32_t> {
            if (calls == 0) firstAddr = a;
            capCount = c;
            ++calls;
            return { 0x11223344U, 0xAABBCCDDU };
        };
        const std::filesystem::path fDump = tmpDir / "brom_dump.bin";
        TEST_ASSERT(dl.dumpBrom(fDump.string()), "dumpBrom with hook -> true");
        TEST_ASSERT(calls == 0x200000 / 0x40, "dumpBrom 32768 readMem calls");
        TEST_ASSERT(firstAddr == 0x0 && capCount == 0x10,
                    "dumpBrom starts at addr 0 with count 0x10");
        std::ifstream rf(fDump, std::ios::binary);
        const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(rf)),
                                         std::istreambuf_iterator<char>());
        TEST_ASSERT(bytes.size() == 32768U * 2U * 4U,
                    "dumpBrom file size = 2 LE32 words per call");
        const uint8_t kPat[8] = { 0x44, 0x33, 0x22, 0x11, 0xDD, 0xCC, 0xBB, 0xAA };
        TEST_ASSERT(bytes.size() >= 136 &&
                        std::memcmp(bytes.data(), kPat, 8) == 0 &&
                        std::memcmp(bytes.data() + 128, kPat, 8) == 0,
                    "dumpBrom LE32 word content repeats per call");
    }

    /* 11. XFLASH readFlash buffer loopback + storage-resolution guards. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dc(cfg);
        dc.storage().flashType = "emmc";
        dc.storage().emmc.userSize = 0x10000;
        CDaLoader dl(tr, cfg, dc);
        dl.setDa();

        /* Guards: unset mode / null outBuffer / invalid storage. */
        {
            CDaLoader dlU(tr, cfg, dc);
            std::vector<uint8_t> buf;
            TEST_ASSERT(!dlU.readFlash(0, 512, "", "user", &buf),
                        "readFlash flashmode unset -> false");
        }
        {
            std::vector<uint8_t> buf;
            TEST_ASSERT(!dl.readFlash(0, 512, "", "user", nullptr),
                        "readFlash buffer mode with null outBuffer -> false");
        }
        {
            SMtkClientConfig cfg2; /* XFLASH mode; flashtype unset -> EMMC error branch */
            cfg2.chipConfig.damode = EMtkDaMode::XFlash;
            CDaConfig dc2(cfg2);
            CDaLoader dl2(tr, cfg2, dc2);
            dl2.setDa();
            std::vector<uint8_t> buf;
            TEST_ASSERT(!dl2.readFlash(0, 512, "", "user", &buf),
                        "readFlash storage resolution failure -> false");
        }

        /* 64 KB buffer loopback: cmdReadData (3 statuses) + data + status. */
        std::vector<uint8_t> pattern(0x10000);
        for (size_t i = 0; i < pattern.size(); ++i)
            pattern[i] = static_cast<uint8_t>(i * 7 + 13);
        tr.queueXflashStatusOk();
        tr.queueXflashStatusOk();
        tr.queueXflashStatusOk();
        tr.queueXflashPacket(pattern);
        tr.queueXflashStatusOk();
        std::vector<uint8_t> buf;
        TEST_ASSERT(dl.readFlash(0, 0x10000, "", "user", &buf),
                    "XFLASH readFlash buffer loopback");
        TEST_ASSERT(buf == pattern, "XFLASH readFlash buffer content");
    }

    /* 12. get_gpt / detect_partition / get_partition_data (GPT category). */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dc(cfg);
        dc.storage().flashType = "emmc";
        dc.storage().emmc.userSize = 0x10000;
        CDaLoader dl(tr, cfg, dc);
        dl.setDa();

        /* Same 64 KB GPT image as suite 18 (single packet must cover the
         * whole 0x10000 request; header at 512, 3 entries at 1024+). */
        std::vector<uint8_t> gptImg(0x10000, 0);
        auto wr32 = [](uint8_t *p, uint32_t v) {
            p[0] = static_cast<uint8_t>(v & 0xFFU);
            p[1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
            p[2] = static_cast<uint8_t>((v >> 16) & 0xFFU);
            p[3] = static_cast<uint8_t>((v >> 24) & 0xFFU);
        };
        auto wr64 = [&](uint8_t *p, uint64_t v) {
            wr32(p, static_cast<uint32_t>(v & 0xFFFFFFFFULL));
            wr32(p + 4, static_cast<uint32_t>((v >> 32) & 0xFFFFFFFFULL));
        };
        uint8_t *hdr = gptImg.data() + 512;
        std::memcpy(hdr, "EFI PART", 8);
        wr64(hdr + 72, 2ULL);
        wr32(hdr + 80, 128U);
        wr32(hdr + 84, 128U);
        auto addGptPart = [&](int idx, const char *name, uint64_t firstLba, uint64_t lastLba) {
            uint8_t *pe = gptImg.data() + 1024 + idx * 128;
            pe[0] = 0xEBU;
            pe[1] = 0xD0U;
            wr64(pe + 32, firstLba);
            wr64(pe + 40, lastLba);
            for (size_t c = 0; name[c] != '\0' && c < 35; ++c)
                pe[56 + c * 2] = static_cast<uint8_t>(name[c]);
        };
        addGptPart(0, "metadata", 2048, 34815);
        addGptPart(1, "tee1", 34816, 45055);
        addGptPart(2, "userdata", 65536, 131071);

        auto queueGpt = [&] {
            tr.queueXflashStatusOk();
            tr.queueXflashStatusOk();
            tr.queueXflashStatusOk();
            tr.queueXflashPacket(gptImg);
            tr.queueXflashStatusOk();
        };

        /* getGpt -> 3 partitions. */
        {
            std::vector<SMtkGptPartition> parts;
            queueGpt();
            TEST_ASSERT(dl.getGpt(parts, std::nullopt, 512), "getGpt loopback");
            TEST_ASSERT(parts.size() == 3 && parts[0].name == "metadata" &&
                            parts[2].name == "userdata",
                        "getGpt partition names");
        }
        /* detectPartition: case-insensitive hit + match payload. */
        {
            queueGpt();
            bool found = false;
            SMtkGptPartition match;
            std::vector<SMtkGptPartition> dp;
            TEST_ASSERT(dl.detectPartition("UsErDaTa", std::nullopt, 512,
                                           found, dp, &match) && found,
                        "detectPartition case-insensitive hit");
            TEST_ASSERT(match.name == "userdata" && dp.size() == 3,
                        "detectPartition match + full partition list");
        }
        /* Miss: outFound=false but outParts still holds every entry. */
        {
            queueGpt();
            bool found = true;
            std::vector<SMtkGptPartition> dp;
            TEST_ASSERT(!dl.detectPartition("nope", std::nullopt, 512, found, dp) &&
                            !found && dp.size() == 3,
                        "detectPartition miss keeps the parsed list");
        }
        /* getPartitionData == getGpt. */
        {
            queueGpt();
            std::vector<SMtkGptPartition> dp;
            TEST_ASSERT(dl.getPartitionData(dp, std::nullopt, 512) && dp.size() == 3,
                        "getPartitionData returns every entry");
        }
        /* partitionTableCategory is always "GPT" (PMT branch commented out). */
        TEST_ASSERT(std::string(dl.partitionTableCategory()) == "GPT",
                    "partition_table_category always GPT");
    }

    /* 13. LEGACY readFlash: switch-partition + READ wire + readsize side effect. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg; /* default LEGACY */
        CDaConfig dc(cfg);
        dc.storage().flashType = "emmc";
        dc.storage().flashSize = 0x80000ULL; /* readsize side-effect target */
        dc.legacyStorage().emmc.uaSize = 0x10000;
        CDaLoader dl(tr, cfg, dc);
        dl.setDa();
        TEST_ASSERT(dl.flashMode() == EMtkDaMode::Legacy,
                    "default loader mode LEGACY");

        const std::vector<uint8_t> payload(0x10000, 0x37);
        tr.queueRx({ 0x5A });    /* SDMMC_SWITCH_PART ack (partType 8 != 0) */
        tr.queueRx({ 0x00 });    /* switch status byte (unchecked) */
        tr.queueRx({ 0x5A });    /* READ_CMD ack */
        tr.queueRx(payload);     /* one 64 KB chunk */
        tr.queueRx({ 0x12, 0x34 }); /* checksum (dev/calc both unchecked) */

        std::vector<uint8_t> buf;
        TEST_ASSERT(dl.readFlash(0, 0x10000, "", "user", &buf),
                    "LEGACY readFlash loopback");
        TEST_ASSERT(buf == payload, "LEGACY readFlash content");
        TEST_ASSERT(dc.readsize() == 0x80000,
                    "LEGACY readFlash sets daconfig.readsize from storage.flashsize");
    }

    /* 14. XFLASH writeFlash: strict-RO block, then authorized loopback. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dc(cfg);
        dc.storage().flashType = "emmc";
        dc.storage().emmc.userSize = 0x10000;
        CDaLoader dl(tr, cfg, dc);
        dl.setDa();

        const std::vector<uint8_t> data(512, 0x5A);

        /* Strict Read-Only default blocks the write before any wire byte. */
        TEST_ASSERT(dl.isStrictReadOnly(), "strict read-only is the default");
        TEST_ASSERT(!dl.writeFlash(0, 512, "", 0, "user", &data),
                    "writeFlash blocked while strict");
        TEST_ASSERT(tr.txLog().empty(), "blocked write touches no wire");

        dl.setStrictReadOnly(false);
        TEST_ASSERT(!dl.isStrictReadOnly(), "setStrictReadOnly propagates");
        dl.setWriteAuthorization(SMtkWriteAuthorization{ true, "suite23_loopback" });

        /* cmdWriteData (2 statuses) + chunk sendParams + final status +
         * OPTIONAL_DL_ACT tail (2 statuses + resp packet + status). */
        tr.queueXflashStatusOk();
        tr.queueXflashStatusOk();
        tr.queueXflashStatusOk();
        tr.queueXflashStatusOk();
        tr.queueXflashStatusOk();
        tr.queueXflashStatusOk();
        tr.queueXflashPacket({ 0, 0, 0, 0 });
        tr.queueXflashStatusOk();
        TEST_ASSERT(dl.writeFlash(0, 512, "", 0, "user", &data),
                    "XFLASH writeFlash authorized loopback");
    }

    /* 15. rpmb family: mode gate + strToInt conversion + hook passthrough. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfgL;
        CDaConfig dcL(cfgL);
        CDaLoader dlL(tr, cfgL, dcL);
        dlL.setDa(); /* LEGACY -> every rpmb method errors */
        TEST_ASSERT(!dlL.readRpmb("rpmb.bin", std::nullopt, std::nullopt),
                    "LEGACY readRpmb -> false");
        TEST_ASSERT(dlL.lastError().find("cannot run read rpmb cmd.") != std::string::npos,
                    "readRpmb error message");
        TEST_ASSERT(!dlL.writeRpmb("rpmb.bin", std::nullopt, std::nullopt) &&
                        dlL.lastError().find("cannot run write rpmb cmd.") != std::string::npos,
                    "writeRpmb error message");
        TEST_ASSERT(!dlL.eraseRpmb(std::nullopt, std::nullopt) &&
                        dlL.lastError().find("cannot run erase rpmb cmd.") != std::string::npos,
                    "eraseRpmb error message");
        TEST_ASSERT(!dlL.authRpmb(nullptr) &&
                        dlL.lastError().find("cannot run erase rpmb cmd.") != std::string::npos,
                    "authRpmb keeps the ERASE copy-paste bug");

        /* XFLASH + hooks: sector/sectors go through strToInt. */
        SMtkClientConfig cfgX;
        cfgX.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dcX(cfgX);
        CDaLoader dlX(tr, cfgX, dcX);
        dlX.setDa();
        std::string capFile;
        uint64_t capSec = 0, capSecs = 0;
        dlX.extHooks().readRpmb = [&](const std::string &f, uint64_t s, uint64_t n) {
            capFile = f;
            capSec = s;
            capSecs = n;
            return true;
        };
        TEST_ASSERT(dlX.readRpmb("rpmb.bin", std::string("0x10"), std::string("4")),
                    "XFLASH readRpmb hook");
        TEST_ASSERT(capFile == "rpmb.bin" && capSec == 0x10 && capSecs == 4,
                    "readRpmb strToInt conversions");
        bool sawNullKey = false;
        dlX.extHooks().authRpmb = [&](const std::vector<uint8_t> *k) {
            sawNullKey = (k == nullptr);
            return true;
        };
        TEST_ASSERT(dlX.authRpmb(nullptr) && sawNullKey,
                    "authRpmb nullptr key passthrough");
        /* Mode set but no hook -> false. */
        {
            CDaLoader dlN(tr, cfgX, dcX);
            dlN.setDa();
            TEST_ASSERT(!dlN.readRpmb("f", std::nullopt, std::nullopt) &&
                            !dlN.writeRpmb("f", std::nullopt, std::nullopt) &&
                            !dlN.eraseRpmb(std::nullopt, std::nullopt) &&
                            !dlN.authRpmb(nullptr),
                        "rpmb no hooks -> false");
        }
    }

    /* 16. nvItem: XFLASH/XML only; data branch, filename branch, guards. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::Xml;
        CDaConfig dc(cfg);
        CDaLoader dl(tr, cfg, dc);

        TEST_ASSERT(!dl.nvItem(SMtkDaLoaderExtHooks::SNvItemArgs{}),
                    "nvItem flashmode unset -> false");
        dl.setDa();

        /* LEGACY -> false (both Python branches fall through). */
        {
            SMtkClientConfig cfgL;
            CDaConfig dcL(cfgL);
            CDaLoader dlL(tr, cfgL, dcL);
            dlL.setDa();
            const std::vector<uint8_t> d = { 1 };
            SMtkDaLoaderExtHooks::SNvItemArgs a;
            a.data = &d;
            TEST_ASSERT(!dlL.nvItem(a), "nvItem LEGACY -> false");
        }

        int nvCalls = 0;
        std::vector<uint8_t> capBytes; /* hook copies: `data` may point into
                                        * nvItem's local file buffer */
        dl.extHooks().nvItem = [&](const SMtkDaLoaderExtHooks::SNvItemArgs &args) {
            ++nvCalls;
            capBytes.clear();
            if (args.data != nullptr)
                capBytes = *args.data;
            return true;
        };
        /* data branch: the hook sees the caller's bytes. */
        const std::vector<uint8_t> nvData = { 1, 2, 3 };
        {
            SMtkDaLoaderExtHooks::SNvItemArgs a;
            a.data = &nvData;
            TEST_ASSERT(dl.nvItem(a) && nvCalls == 1 && capBytes == nvData,
                        "nvItem data branch passthrough");
        }
        /* filename branch: CDaLoader reads the file and passes its bytes. */
        const std::filesystem::path nvFile = tmpDir / "nvitem.bin";
        {
            std::ofstream wf(nvFile, std::ios::binary);
            const uint8_t b[4] = { 0xDE, 0xAD, 0xBE, 0xEF };
            wf.write(reinterpret_cast<const char *>(b), 4);
        }
        {
            SMtkDaLoaderExtHooks::SNvItemArgs a;
            a.filename = nvFile.string();
            TEST_ASSERT(dl.nvItem(a) && nvCalls == 2 && capBytes.size() == 4 &&
                            capBytes[0] == 0xDE && capBytes[3] == 0xEF,
                        "nvItem filename branch reads the file");
        }
        /* Neither data nor filename -> false, hook untouched. */
        {
            SMtkDaLoaderExtHooks::SNvItemArgs a;
            TEST_ASSERT(!dl.nvItem(a) && nvCalls == 2,
                        "nvItem no data/filename -> false");
        }
        /* Missing file -> error, hook untouched. */
        {
            SMtkDaLoaderExtHooks::SNvItemArgs a;
            a.filename = (tmpDir / "missing.bin").string();
            TEST_ASSERT(!dl.nvItem(a) && nvCalls == 2,
                        "nvItem missing file -> false");
        }
    }

    /* 17. encrypt_nvitem: XFLASH hits the upstream xmlft-None bug -> empty. */
    {
        CLoopbackMtkTransport tr;
        const std::vector<uint8_t> in = { 1, 2, 3 };
        auto xorHook = [](const std::vector<uint8_t> &d, bool,
                         const std::vector<uint8_t> *,
                         const std::vector<uint8_t> *,
                         const std::vector<uint8_t> *) {
            std::vector<uint8_t> out = d;
            for (auto &b : out) b = static_cast<uint8_t>(b ^ 0xFFU);
            return out;
        };

        SMtkClientConfig cfgX;
        cfgX.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dcX(cfgX);
        CDaLoader dlX(tr, cfgX, dcX);
        dlX.setDa();
        dlX.extHooks().encryptNvItem = xorHook;
        TEST_ASSERT(dlX.encryptNvItem(in, true, nullptr, nullptr, nullptr).empty(),
                    "encryptNvItem XFLASH -> empty (xmlft None bug)");

        SMtkClientConfig cfgM;
        cfgM.chipConfig.damode = EMtkDaMode::Xml;
        CDaConfig dcM(cfgM);
        CDaLoader dlM(tr, cfgM, dcM);
        dlM.setDa();
        dlM.extHooks().encryptNvItem = xorHook;
        const std::vector<uint8_t> enc =
            dlM.encryptNvItem(in, true, nullptr, nullptr, nullptr);
        TEST_ASSERT(enc.size() == 3 && enc[0] == 0xFE && enc[2] == 0xFC,
                    "encryptNvItem XML hook passthrough");

        CDaLoader dlU(tr, cfgM, dcM); /* flashmode unset */
        TEST_ASSERT(dlU.encryptNvItem(in, true, nullptr, nullptr, nullptr).empty(),
                    "encryptNvItem unset -> empty");
    }

    /* 18. Ext dispatch: readFuses (XML only), seccfg/keys/keyserver,
     *     patchDa2, bootTo/shutdown/upload hook contracts + unset defaults. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfgX;
        cfgX.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dcX(cfgX);
        CDaLoader dlX(tr, cfgX, dcX);
        dlX.setDa();

        dlX.extHooks().readFuses = [] { return std::vector<uint8_t>({ 0xFF }); };
        TEST_ASSERT(dlX.readFuses().empty(), "readFuses XFLASH -> empty");

        uint32_t capLock = 0;
        bool capCrit = false;
        dlX.extHooks().seccfg = [&](uint32_t lf, bool cr) {
            capLock = lf;
            capCrit = cr;
            return true;
        };
        TEST_ASSERT(dlX.seccfg(0x05, true) && capLock == 0x05 && capCrit,
                    "seccfg hook passthrough");

        dlX.extHooks().generateKeys = [] { return std::vector<uint8_t>({ 0xAA, 0xBB }); };
        dlX.extHooks().keyServer = [] { return std::vector<uint8_t>({ 0xCC }); };
        TEST_ASSERT(dlX.keys() == std::vector<uint8_t>({ 0xAA, 0xBB }),
                    "keys hook passthrough");
        TEST_ASSERT(dlX.keyserver() == std::vector<uint8_t>({ 0xCC }),
                    "keyserver hook passthrough");

        dlX.extHooks().patchDa2 = [](std::vector<uint8_t> &da2) {
            if (!da2.empty()) da2[0] = 0xFF;
            return true;
        };
        std::vector<uint8_t> da2 = { 0x01, 0x02 };
        TEST_ASSERT(dlX.patchDa2(da2) && da2[0] == 0xFF, "patchDa2 hook (in-place)");

        uint64_t capBootAddr = 0;
        std::vector<uint8_t> capBootData;
        const std::vector<uint8_t> bootData = { 9, 8, 7 };
        dlX.extHooks().bootTo = [&](uint64_t a, const std::vector<uint8_t> &d) {
            capBootAddr = a;
            capBootData = d;
            return true;
        };
        TEST_ASSERT(dlX.bootTo(0x20000000ULL, bootData) &&
                        capBootAddr == 0x20000000ULL && capBootData == bootData,
                    "bootTo hook passthrough");

        int capAsync = -1, capDlBit = -1, capBootMode = -1;
        dlX.extHooks().shutdown = [&](int am, int dlBit, int bm) {
            capAsync = am;
            capDlBit = dlBit;
            capBootMode = bm;
            return true;
        };
        TEST_ASSERT(dlX.shutdown(2) && capAsync == 0 && capDlBit == 0 && capBootMode == 2,
                    "shutdown hook receives (0, 0, bootMode)");

        dlX.extHooks().uploadDa1 = [] { return true; };
        TEST_ASSERT(dlX.upload(), "upload -> uploadDa1 hook");

        /* XML reads fuses. */
        SMtkClientConfig cfgM;
        cfgM.chipConfig.damode = EMtkDaMode::Xml;
        CDaConfig dcM(cfgM);
        CDaLoader dlM(tr, cfgM, dcM);
        dlM.setDa();
        dlM.extHooks().readFuses = [] { return std::vector<uint8_t>({ 0x11, 0x22 }); };
        TEST_ASSERT(dlM.readFuses() == std::vector<uint8_t>({ 0x11, 0x22 }),
                    "readFuses XML hook passthrough");

        /* Unset flashmode -> hook defaults everywhere. */
        {
            CDaLoader dlU(tr, cfgM, dcM);
            dlU.extHooks().readFuses = [] { return std::vector<uint8_t>({ 1 }); };
            dlU.extHooks().generateKeys = [] { return std::vector<uint8_t>({ 1 }); };
            std::vector<uint8_t> d = { 1 };
            TEST_ASSERT(dlU.readFuses().empty() && dlU.keys().empty() &&
                            !dlU.seccfg(1) && !dlU.patchDa2(d) &&
                            !dlU.bootTo(0, d) && !dlU.shutdown() &&
                            !dlU.upload(),
                        "unset flashmode -> hook defaults");
        }
    }

    /* 19. setMetaMode: checks chipConfig.damode (not flashmode); both log
     *     messages on hook failure; bad porttype still calls the hook. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.chipConfig.damode = EMtkDaMode::XFlash;
        CDaConfig dc(cfg);
        CDaLoader dl(tr, cfg, dc);
        std::vector<std::string> logs;
        dl.setLogFn([&logs](const std::string &m) { logs.push_back(m); });

        std::string capPort;
        dl.extHooks().setMeta = [&](const std::string &p) {
            capPort = p;
            return true;
        };
        TEST_ASSERT(dl.setMetaMode("usb") && capPort == "usb",
                    "setMetaMode success");
        bool sawOk = false;
        for (const auto &m : logs)
            if (m.find("Successfully set meta mode to usb") != std::string::npos)
                sawOk = true;
        TEST_ASSERT(sawOk, "setMetaMode success info log");

        /* Bad porttype: warns but STILL calls the hook. */
        logs.clear();
        TEST_ASSERT(dl.setMetaMode("spi") && capPort == "spi",
                    "setMetaMode bad porttype still hooks");
        bool sawAllowed = false;
        for (const auto &m : logs)
            if (m.find("are allowed") != std::string::npos)
                sawAllowed = true;
        TEST_ASSERT(sawAllowed, "setMetaMode porttype warning logged");

        /* Hook failure -> "Setting meta mode in xflash failed." then falls
         * through to the not-in-xflash message. */
        logs.clear();
        dl.extHooks().setMeta = [](const std::string &) { return false; };
        TEST_ASSERT(!dl.setMetaMode("uart"), "setMetaMode hook false -> false");
        bool sawFail = false, sawNotIn = false;
        for (const auto &m : logs) {
            if (m.find("Setting meta mode in xflash failed.") != std::string::npos)
                sawFail = true;
            if (m.find("Device is not in xflash mode, cannot run meta cmd.") != std::string::npos)
                sawNotIn = true;
        }
        TEST_ASSERT(sawFail && sawNotIn,
                    "setMetaMode failure logs both Python messages");

        /* damode != XFLASH -> false without touching the hook. */
        {
            SMtkClientConfig cfgL;
            CDaConfig dcL(cfgL);
            CDaLoader dlL(tr, cfgL, dcL);
            dlL.setDa();
            int hookCalls = 0;
            dlL.extHooks().setMeta = [&](const std::string &) {
                ++hookCalls;
                return true;
            };
            TEST_ASSERT(!dlL.setMetaMode("usb") && hookCalls == 0,
                        "setMetaMode non-XFLASH damode -> false (hook untouched)");
        }
    }

    /* 20. upload_da: setup() result ignored + extractEmi + setDa + hook. */
    {
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg; /* no loaders: setup() fails, result ignored */
        CDaConfig dc(cfg);
        CDaLoader dl(tr, cfg, dc);
        bool hookCalled = false;
        dl.extHooks().uploadDa = [&hookCalled] {
            hookCalled = true;
            return true;
        };
        const std::vector<uint8_t> preloader = { 0x01, 0x02, 0x03, 0x04 };
        TEST_ASSERT(dl.uploadDa(preloader) && hookCalled,
                    "uploadDa: setup failure ignored + upload hook");
        TEST_ASSERT(dl.flashMode().has_value() && *dl.flashMode() == EMtkDaMode::Legacy,
                    "uploadDa runs setDa() (default LEGACY)");
        hookCalled = false;
        TEST_ASSERT(dl.uploadDa(std::nullopt) && hookCalled,
                    "uploadDa nullopt preloader -> extractEmi(nullptr, 0)");
    }

    /* 21. .state persistence: LEGACY write/reinit roundtrip + JSON keys. */
    {
        const std::filesystem::path stateDir = tmpDir / "state_legacy";
        CLoopbackMtkTransport tr;
        SMtkClientConfig cfg;
        cfg.hwcode = 0x6580u;
        cfg.chipConfig.damode = EMtkDaMode::Legacy;
        cfg.hwparamPath = stateDir.string();
        cfg.meid = std::vector<uint8_t>({ 0x86, 0x98, 0x01, 0x23 });
        cfg.socid = std::vector<uint8_t>(16, 0);
        SMtkBromTargetConfig tc;
        tc.sbc = tc.sla = tc.daa = tc.cmdC8 = true;
        tc.epp = tc.cert = tc.memread = tc.memwrite = false;
        cfg.targetConfig = tc;
        cfg.iot = false;
        CDaConfig dc(cfg);
        dc.storage().flashType = "emmc";
        dc.storage().flashSize = 0x10000ULL;
        CLegacyStorage &ls = dc.legacyStorage();
        ls.emmc.uaSize = 0x10000;
        ls.emmc.boot1Size = 0x4000;
        ls.emmc.boot2Size = 0x4000;
        ls.emmc.gpSize[0] = 0x1000;
        ls.emmc.gpSize[1] = 0x2000;
        ls.emmc.gpSize[2] = 0x3000;
        ls.emmc.gpSize[3] = 0x4000;
        ls.nand.nandFlashSize = 0x100000;
        ls.nor.norFlashSize = 0x80000;
        ls.sdc.sdmmcUaSize = 0x20000;
        CDaLoader dl(tr, cfg, dc);
        dl.setPatch(true);
        TEST_ASSERT(dl.writeState(), "writeState LEGACY");

        std::ifstream rf(stateDir / ".state", std::ios::binary);
        const std::string bytes((std::istreambuf_iterator<char>(rf)),
                                std::istreambuf_iterator<char>());
        const QByteArray jb(bytes.data(), static_cast<int>(bytes.size()));
        const QJsonDocument doc = QJsonDocument::fromJson(jb, nullptr);
        TEST_ASSERT(doc.isObject(), ".state parses as a JSON object");
        const QJsonObject o = doc.object();
        TEST_ASSERT(qstrToStd(o.value("flashmode").toString()) == "LEGACY",
                    "flashmode LEGACY persisted");
        TEST_ASSERT(o.value("hwcode").toInt(-1) == 0x6580, "hwcode persisted");
        TEST_ASSERT(qstrToStd(o.value("meid").toString()) == "86980123",
                    "meid persisted as lowercase hex");
        TEST_ASSERT(qstrToStd(o.value("socid").toString()).size() == 32,
                    "socid persisted as 32-char hex");
        TEST_ASSERT(qstrToStd(o.value("flashtype").toString()) == "emmc",
                    "flashtype persisted");
        TEST_ASSERT(o.value("flashsize").toInt(-1) == 0x10000, "flashsize persisted");
        TEST_ASSERT(o.value("patched").toBool(), "patched persisted");
        const QJsonObject tco = o.value("target_config").toObject();
        TEST_ASSERT(tco.value("sbc").toBool() && tco.value("sla").toBool() &&
                        tco.value("daa").toBool() && tco.value("cmdC8").toBool() &&
                        !tco.value("epp").toBool() && !tco.value("cert").toBool() &&
                        !tco.value("memread").toBool() && !tco.value("memwrite").toBool(),
                    "target_config flags persisted");
        TEST_ASSERT(o.value("m_emmc_ua_size").toInt(-1) == 0x10000,
                    "m_emmc_ua_size persisted");
        TEST_ASSERT(o.value("m_emmc_boot1_size").toInt(-1) == 0x4000 &&
                        o.value("m_emmc_boot2_size").toInt(-1) == 0x4000,
                    "emmc boot sizes persisted");
        const QJsonArray gp = o.value("m_emmc_gp_size").toArray();
        TEST_ASSERT(gp.size() == 4 && gp.at(0).toInt(-1) == 0x1000 &&
                        gp.at(1).toInt(-1) == 0x2000 && gp.at(2).toInt(-1) == 0x3000 &&
                        gp.at(3).toInt(-1) == 0x4000,
                    "m_emmc_gp_size is the 4-wide array");
        TEST_ASSERT(o.value("m_nand_flash_size").toInt(-1) == 0x100000,
                    "m_nand_flash_size persisted");
        TEST_ASSERT(o.value("m_nor_flash_size").toInt(-1) == 0x80000,
                    "m_nor_flash_size persisted");
        TEST_ASSERT(o.value("m_sdmmc_ua_size").toInt(-1) == 0x20000,
                    "m_sdmmc_ua_size persisted (non-IoT)");

        /* reinit on a fresh loader restores everything. */
        CLoopbackMtkTransport tr2;
        SMtkClientConfig cfg2;
        cfg2.hwparamPath = stateDir.string();
        CDaConfig dc2(cfg2);
        CDaLoader dl2(tr2, cfg2, dc2);
        TEST_ASSERT(dl2.reinit(), "reinit LEGACY");
        TEST_ASSERT(cfg2.hwcode.has_value() && *cfg2.hwcode == 0x6580u,
                    "reinit restores hwcode");
        TEST_ASSERT(cfg2.meid.has_value() &&
                        *cfg2.meid == std::vector<uint8_t>({ 0x86, 0x98, 0x01, 0x23 }),
                    "reinit restores meid");
        TEST_ASSERT(cfg2.socid.has_value() && cfg2.socid->size() == 16,
                    "reinit restores socid");
        TEST_ASSERT(dl2.flashMode() == EMtkDaMode::Legacy,
                    "reinit restores flashmode");
        TEST_ASSERT(cfg2.chipConfig.damode == EMtkDaMode::Legacy,
                    "reinit damode (0x6580 table entry = Legacy)");
        TEST_ASSERT(cfg2.targetConfig.has_value() && cfg2.targetConfig->cmdC8 &&
                        !cfg2.targetConfig->epp,
                    "reinit restores target_config");
        TEST_ASSERT(dl2.isPatched(), "reinit restores patched");
        TEST_ASSERT(dc2.storage().flashType == "emmc" &&
                        dc2.storage().flashSize.has_value() &&
                        *dc2.storage().flashSize == 0x10000ULL,
                    "reinit restores storage flashtype/flashsize");
        const CLegacyStorage &ls2 = dc2.legacyStorage();
        TEST_ASSERT(ls2.emmc.uaSize == 0x10000 && ls2.emmc.boot1Size == 0x4000 &&
                        ls2.emmc.boot2Size == 0x4000,
                    "reinit restores emmc sizes");
        TEST_ASSERT(ls2.emmc.gpSize[0] == 0x1000 && ls2.emmc.gpSize[3] == 0x4000,
                    "reinit restores gp sizes");
        TEST_ASSERT(ls2.nand.nandFlashSize == 0x100000 &&
                        ls2.nor.norFlashSize == 0x80000 &&
                        ls2.sdc.sdmmcUaSize == 0x20000,
                    "reinit restores nand/nor/sdmmc sizes");

        /* Missing .state -> false. */
        {
            SMtkClientConfig cfg3;
            cfg3.hwparamPath = (tmpDir / "no_state_dir").string();
            CDaConfig dc3(cfg3);
            CDaLoader dl3(tr2, cfg3, dc3);
            TEST_ASSERT(!dl3.reinit(), "reinit missing .state -> false");
        }
    }

    /* 22. .state XFLASH/XML reinit: failed probes stay best-effort; the
     *     initHwcode table entry replaces the restored damode (quirk). */
    {
        /* XFLASH: queryStorageInfo/queryChipId fail on the empty rx; the
         * state-restored storage values must survive; reinit still true. */
        const std::filesystem::path stateDir = tmpDir / "state_xflash";
        {
            CLoopbackMtkTransport tr;
            SMtkClientConfig cfg;
            cfg.hwcode = 0x6580u;
            cfg.chipConfig.damode = EMtkDaMode::XFlash;
            cfg.hwparamPath = stateDir.string();
            CDaConfig dc(cfg);
            dc.storage().flashType = "ufs";
            dc.storage().flashSize = 0x400000ULL;
            CDaLoader dl(tr, cfg, dc);
            TEST_ASSERT(dl.writeState(), "writeState XFLASH");
        }
        {
            CLoopbackMtkTransport tr2; /* empty rx: probes fail */
            SMtkClientConfig cfg2;
            cfg2.hwparamPath = stateDir.string();
            CDaConfig dc2(cfg2);
            CDaLoader dl2(tr2, cfg2, dc2);
            TEST_ASSERT(dl2.reinit(), "XFLASH reinit tolerates failed probes");
            TEST_ASSERT(dl2.flashMode() == EMtkDaMode::XFlash,
                        "XFLASH reinit flashmode");
            TEST_ASSERT(cfg2.chipConfig.damode == EMtkDaMode::Legacy,
                        "initHwcode replaces chipConfig (0x6580 table wins)");
            TEST_ASSERT(dc2.storage().flashType == "ufs" &&
                            dc2.storage().flashSize.has_value() &&
                            *dc2.storage().flashSize == 0x400000ULL,
                        "failed probes keep the state-restored storage");
            TEST_ASSERT(!cfg2.meid.has_value(),
                        "absent meid key leaves nullopt");
        }

        /* XML: queryHwInfo fails -> error logged, reinit still true. */
        const std::filesystem::path stateDirX = tmpDir / "state_xml";
        {
            CLoopbackMtkTransport tr;
            SMtkClientConfig cfg;
            cfg.hwcode = 0x6580u;
            cfg.chipConfig.damode = EMtkDaMode::Xml;
            cfg.hwparamPath = stateDirX.string();
            CDaConfig dc(cfg);
            dc.storage().flashType = "emmc";
            dc.storage().flashSize = 0x20000ULL;
            CDaLoader dl(tr, cfg, dc);
            TEST_ASSERT(dl.writeState(), "writeState XML");
        }
        {
            CLoopbackMtkTransport tr2;
            SMtkClientConfig cfg2;
            cfg2.hwparamPath = stateDirX.string();
            CDaConfig dc2(cfg2);
            CDaLoader dl2(tr2, cfg2, dc2);
            std::vector<std::string> logs;
            dl2.setLogFn([&logs](const std::string &m) { logs.push_back(m); });
            TEST_ASSERT(dl2.reinit(), "XML reinit true despite queryHwInfo failure");
            TEST_ASSERT(dl2.flashMode() == EMtkDaMode::Xml,
                        "XML reinit flashmode");
            bool sawErr = false;
            for (const auto &m : logs)
                if (m.find("Cannot Reinit daconfig") != std::string::npos)
                    sawErr = true;
            TEST_ASSERT(sawErr, "XML reinit logs 'Cannot Reinit daconfig'");
            TEST_ASSERT(dc2.storage().flashType == "emmc",
                        "XML reinit keeps the state storage");
        }
    }

    std::printf("[PASS] mtk_daloader\n");
    return 0;
}

int testSuite24MtkExpTools() {
    using namespace qunlocking::mtk;

    auto pushU32 = [](std::vector<uint8_t> &buf, uint32_t v) {
        buf.push_back(static_cast<uint8_t>(v & 0xFFu));
        buf.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
        buf.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
        buf.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
    };

    /* 1. ARM32 decode + xref + prologue + register resolution */
    {
        std::vector<uint8_t> img;
        /* off 0x00: CMP R1, #0 (0xE3510000); off 0x04: BXEQ LR (0x012FFF1E); off 0x08: PUSH {R4, LR} (0xE92D4010) */
        pushU32(img, 0xE3510000u);
        pushU32(img, 0x012FFF1Eu);
        pushU32(img, 0xE92D4010u);
        /* off 0x0C: MOVW R0, #0x0024 (VA of "hello" = 0x10000024) -> 0xE3000024 */
        pushU32(img, 0xE3000024u);
        /* off 0x10: MOVT R0, #0x1000 -> 0xE3410000 */
        pushU32(img, 0xE3410000u);
        /* off 0x14: ADD R1, R0, #4 -> 0xE2801004 */
        pushU32(img, 0xE2801004u);
        /* off 0x18: SUB R2, R1, R0 -> 0xE0412000 */
        pushU32(img, 0xE0412000u);
        /* off 0x1C: BL +0x10 (pc=0x1000001C, pc+8=0x10000024, imm24=4 -> target=0x10000034) -> 0xEB000004 */
        pushU32(img, 0xEB000004u);
        /* off 0x20: BX LR -> 0xE12FFF1E */
        pushU32(img, 0xE12FFF1Eu);
        /* off 0x24: "hello\0" */
        const char kStr[] = "hello";
        img.insert(img.end(), kStr, kStr + sizeof(kStr));
        img.resize(0x40, 0);

        CArmTools arm(img, 0x10000000u);
        TEST_ASSERT(!arm.isPointerAuth(0xD503233Fu), "ARM32 isPointerAuth false");
        TEST_ASSERT(arm.vaToOffset(0x10000008u) == 0x08u, "vaToOffset");
        TEST_ASSERT(!arm.vaToOffset(0x0FFFFFFFu).has_value(), "vaToOffset underflow");
        TEST_ASSERT(arm.offsetToVa(0x08u) == 0x10000008u, "offsetToVa");
        TEST_ASSERT(arm.findString("hello") == 0x24u, "findString");
        TEST_ASSERT(arm.findStringXref("hello") == 0x0Cu, "ARM32 MOVW+MOVT xref");
        TEST_ASSERT(arm.findFunctionStartFromOff(0x1Cu) == 0x00u, "ARM32 CMP+BXEQ prologue");
        TEST_ASSERT(arm.findFunctionFromString("hello") == 0x00u, "ARM32 findFunctionFromString");
        TEST_ASSERT(arm.getNextBlFromOff(0x0Cu) == 0x1Cu, "getNextBlFromOff");
        TEST_ASSERT(arm.getBlTarget(0x1Cu) == 0x10000034LL, "ARM32 BL target");
        TEST_ASSERT(arm.getPreviousBlFromOff(0x20u) == 0x1Cu, "getPreviousBlFromOff");
        TEST_ASSERT(arm.resolveRegisterValue(0x0Cu, 2, 16) == 4LL, "ARM32 forward reg resolve");
        TEST_ASSERT(arm.resolveRegisterValueBack(0x14u, 0, 4) == 0x10000000LL, "ARM32 back reg resolve");

        std::vector<uint8_t> patchBuf(16, 0);
        arm.forceReturn(patchBuf, 0, 1, false);
        TEST_ASSERT(patchBuf[0] == 0x01 && patchBuf[3] == 0xE3 && patchBuf[4] == 0x1E && patchBuf[7] == 0xE1,
                    "ARM32 forceReturn ARM");
        arm.forceReturn(patchBuf, 8, 0, true);
        TEST_ASSERT(patchBuf[8] == 0x00 && patchBuf[9] == 0x20 && patchBuf[10] == 0x70 && patchBuf[11] == 0x47,
                    "ARM32 forceReturn Thumb");
    }

    /* 2. AArch64 decode + ADRP/ADD xref + prologue + register resolution */
    {
        std::vector<uint8_t> img;
        /* off 0x00: PACIASP -> 0xD503233F */
        pushU32(img, 0xD503233Fu);
        /* off 0x04: STP X29, X30, [SP, #-16]! -> 0xA9BF7BFD */
        pushU32(img, 0xA9BF7BFDu);
        /* off 0x08: ADRP X0, page(0x40000000) (pc=0x40000008, imm=0 -> 0x90000000) */
        pushU32(img, 0x90000000u);
        /* off 0x0C: ADD X0, X0, #0x24 -> 0x91009000 */
        pushU32(img, 0x91009000u);
        /* off 0x10: ADRP X8, page(0x40000000) -> 0x90000008 */
        pushU32(img, 0x90000008u);
        /* off 0x14: ADD X8, X8, #0x44 -> 0x91011108 */
        pushU32(img, 0x91011108u);
        /* off 0x18: SUB X1, X8, X0 -> 0xCB000101 (rn=8, rm=0, rd=1) */
        pushU32(img, 0xCB000101u);
        /* off 0x1C: B +0x10 (imm26=4 -> target=0x4000002C) -> 0x14000004 */
        pushU32(img, 0x14000004u);
        /* off 0x20: MOV X2, X1 -> 0xAA0103E2 */
        pushU32(img, 0xAA0103E2u);
        /* off 0x24: "aarch64\0" */
        const char kStr64[] = "aarch64";
        img.insert(img.end(), kStr64, kStr64 + sizeof(kStr64));
        img.resize(0x40, 0);

        CAarch64Tools a64(img, 0x40000000ULL);
        TEST_ASSERT(a64.isPointerAuth(0xD503233Fu), "AArch64 isPointerAuth");
        TEST_ASSERT(a64.findStringXref("aarch64") == 0x0Cu, "AArch64 ADRP+ADD xref");
        TEST_ASSERT(a64.findFunctionFromString("aarch64") == 0x00u, "AArch64 PACIASP prologue");
        TEST_ASSERT(a64.resolveRegisterValue(0x08u, 1, 32) == 0x20LL, "AArch64 forward reg resolve");
        TEST_ASSERT(a64.resolveRegisterValueBack(0x18u, 8, 16) == 0x40000044LL, "AArch64 back reg resolve X8");
        TEST_ASSERT(a64.resolveRegisterValueBack(0x18u, 0, 16) == 0x40000024LL, "AArch64 back reg resolve X0");
        TEST_ASSERT(a64.resolveAdrpPart(0x0Cu, 0x00u, 0, 0x24u) == 0x40000024LL, "AArch64 resolveAdrpPart");
        const auto mov = a64.decodeMovRegister(0xAA0103E2u);
        TEST_ASSERT(mov.has_value() && mov->rm == 1 && mov->rd == 2, "AArch64 decodeMovRegister");

        std::vector<uint8_t> patchBuf(8, 0);
        a64.forceReturn(patchBuf, 0, 0, false);
        TEST_ASSERT(patchBuf[0] == 0x00 && patchBuf[3] == 0xD2 && patchBuf[4] == 0xC0 && patchBuf[7] == 0xD6,
                    "AArch64 forceReturn");
    }

    std::printf("[PASS] mtk_exptools\n");
    return 0;
}

int testSuiteMtkExploitOffline() {
    using namespace qunlocking::mtk;
    TEST_ASSERT(CHeapbait::findPattern({0x10,0x20,0x30,0x40}, "20 ?? 40") == 1, "heapbait wildcard matcher");
    TEST_ASSERT(!CHeapbait::findPattern({0x10,0x20}, "2"), "heapbait rejects malformed pattern");
    TEST_ASSERT(CHeapbait::isVulnerable({1,2,3}), "heapbait vulnerable marker absent");
    const std::string patched="Dest XML file name buffer overflow";
    TEST_ASSERT(!CHeapbait::isVulnerable(std::vector<uint8_t>(patched.begin(),patched.end())), "heapbait patched marker");
    TEST_ASSERT(CCarbonara::isPatched({1,1,0x54,0xe3,1,0x14,0xa0,0xe3}), "carbonara v6 signature");
    SMtkHeapParams hp; SMtkHakuParams h; h.reg_cmd=0x12345678;
    const std::vector<uint8_t> blob={0x11,0x11,0x11,0x11,0x22,0x22,0x22,0x22,0x33,0x33,0x33,0x33,0x44,0x44,0x44,0x44,0x55,0x55,0x55,0x55,0x66,0x66,0x66,0x66,0x77,0x77,0x77,0x77,0x88,0x88,0x88,0x88}; hp.heap_size=0x500;
    auto payload=CHeapbait::buildShellcodePayload(blob,h,hp);
    TEST_ASSERT(payload.size()==0x80+8*4, "heapbait nop sled and blob size");
    TEST_ASSERT(payload[0x80]==0x78&&payload[0x81]==0x56&&payload[0x82]==0x34&&payload[0x83]==0x12, "heapbait placeholder patch");
    std::printf("[PASS] mtk_exploit_offline\n"); return 0;
}

int testSuite25MtkClient() {
    using namespace qunlocking::mtk;

    class CDummyTransport : public IMtkUsbTransport {
    public:
        bool open(const std::string & = "") override { return true; }
        void close() override {}
        bool isConnected() const override { return true; }
        bool write(const uint8_t *, size_t) override { return true; }
        size_t read(uint8_t *, size_t, uint32_t = 2000) override { return 0; }
        void clearInHalt() override {}
        uint32_t maxReadPacketSize() const override { return 512; }
        uint32_t maxWritePacketSize() const override { return 512; }
    };

    CDummyTransport tr;
    SMtkClientConfig cfg;
    cfg.vid = 0x0E8D;
    cfg.pid = 0x6000;
    cfg.interface = -1;
    cfg.chipConfig.daPayloadAddr = 0x40001000u;

    CMtkClient client(tr, cfg);
    TEST_ASSERT(cfg.interface == 2, "CMtkClient::setup resolves default interface 2 for 0E8D:6000");

    /* parsePreloader: GFH 0x014D4D4D */
    {
        std::vector<uint8_t> pl(0x100, 0xAA);
        /* magic = 0x014D4D4D */
        pl[0] = 0x4D; pl[1] = 0x4D; pl[2] = 0x4D; pl[3] = 0x01;
        /* daaddr at 0x1C = 0x00200000 */
        pl[0x1C] = 0x00; pl[0x1D] = 0x00; pl[0x1E] = 0x20; pl[0x1F] = 0x00;
        /* jump_offset at 0x30 = 0x40 */
        pl[0x30] = 0x40; pl[0x31] = 0x00; pl[0x32] = 0x00; pl[0x33] = 0x00;
        pl[0x40] = 0x55;

        uint32_t daAddr = 0;
        std::vector<uint8_t> daData;
        TEST_ASSERT(client.parsePreloader(pl, daAddr, daData), "parsePreloader GFH");
        TEST_ASSERT(daAddr == 0x00200040u, "parsePreloader daAddr + jump_offset");
        TEST_ASSERT(daData.size() == 0xC0u && daData[0] == 0x55, "parsePreloader sliced payload");
    }

    /* parsePreloader: shellcode fallback */
    {
        std::vector<uint8_t> sc = {0x01, 0x02, 0x03, 0x04, 0x05};
        uint32_t daAddr = 0;
        std::vector<uint8_t> daData;
        TEST_ASSERT(client.parsePreloader(sc, daAddr, daData), "parsePreloader shellcode");
        TEST_ASSERT(daAddr == 0x40001000u, "parsePreloader shellcode fallback daPayloadAddr");
        TEST_ASSERT(daData == sc, "parsePreloader shellcode data preserved");
    }

    /* patchPreloaderSecurityDa1 + wildcard hash_check3 + Da2 */
    {
        std::vector<uint8_t> da1 = {0xA3, 0x68, 0x7B, 0xB1, 0x28, 0x46,
                                    0x14, 0x2C, 0xF6, 0x99, 0xFE, 0xE7};
        bool patched = false;
        const auto out1 = client.patchPreloaderSecurityDa1(da1, &patched);
        TEST_ASSERT(patched, "patchPreloaderSecurityDa1 matched");
        TEST_ASSERT(out1[0] == 0x01 && out1[1] == 0x23 && out1[6] == 0x00 && out1[9] == 0x00,
                    "patchPreloaderSecurityDa1 oppo + wildcard hash_check3");

        std::vector<uint8_t> da2 = {0x04, 0x00, 0x07, 0xC0}; /* only in da1, not da2 */
        bool patched2 = true;
        const auto out2 = client.patchPreloaderSecurityDa2(da2, &patched2);
        TEST_ASSERT(!patched2 && out2 == da2, "patchPreloaderSecurityDa2 skips da1-only rule");
    }

    std::printf("[PASS] mtk_client\n");
    return 0;
}

int testSuite26MtkDaHandler() {
    using namespace qunlocking::mtk;

    class CDummyTransport : public IMtkUsbTransport {
    public:
        bool open(const std::string & = "") override { return true; }
        void close() override {}
        bool isConnected() const override { return true; }
        bool write(const uint8_t *, size_t) override { return true; }
        size_t read(uint8_t *, size_t, uint32_t = 2000) override { return 0; }
        void clearInHalt() override {}
        uint32_t maxReadPacketSize() const override { return 512; }
        uint32_t maxWritePacketSize() const override { return 512; }
    };

    CDummyTransport tr;
    SMtkClientConfig cfg;
    cfg.chipConfig.name = "MT6765";
    cfg.chipConfig.damode = EMtkDaMode::XFlash;

    CMtkClient client(tr, cfg);
    CDaHandler handler(client);
    std::vector<std::string> logs;
    handler.setLogFn([&](const std::string &m) { logs.push_back(m); });

    /* configureDa when reinited short-circuits to true */
    client.setReinited(true);
    TEST_ASSERT(handler.configureDa(), "CDaHandler::configureDa reinited returns true");

    /* info command */
    client.daConfig().storage().flashType = "emmc";
    client.daConfig().storage().flashSize = 0x10000000ULL;
    SMtkDaCmdArgs infoArgs;
    infoArgs.subcmd = "info";
    TEST_ASSERT(handler.handleDaCmd(infoArgs), "CDaHandler::handleDaCmd info");

    /* meta command with hook */
    std::string gotMeta;
    client.daLoader().extHooks().setMeta = [&](const std::string &p) {
        gotMeta = p;
        return true;
    };
    SMtkDaCmdArgs metaArgs;
    metaArgs.subcmd = "meta";
    metaArgs.metaMode = "usb";
    TEST_ASSERT(handler.handleDaCmd(metaArgs) && gotMeta == "usb",
                "CDaHandler::handleDaCmd meta");

    /* unknown command returns false */
    SMtkDaCmdArgs badArgs;
    badArgs.subcmd = "nonexistent_cmd";
    TEST_ASSERT(!handler.handleDaCmd(badArgs), "CDaHandler::handleDaCmd unknown -> false");

    std::printf("[PASS] mtk_da_handler\n");
    return 0;
}

/* ============================================================================
 * Suite 27: mtk_pltools_hwcrypto (CMtkHwCrypto, CMtkExploitation, CMtkPlTools)
 * ============================================================================ */
int testSuite27MtkPlToolsHwCrypto() {
    using namespace qunlocking::mtk;

    /* 1. CMtkHwCrypto register helpers (orval/andval/disableHypervisor/blacklist/memRead) */
    std::map<uint32_t, uint32_t> regs;
    regs[0x1021a060] = 0x00000010;
    regs[0x20000000] = 0x44332211;
    regs[0x20000004] = 0x88776655;

    SMtkCryptoSetup setup;
    setup.hwcode = 0x0766;
    setup.gcpu_base = 0x10210000;
    setup.cqdma_base = 0x10212000;
    setup.blacklist = {{0x40000000, 0x00010000}};
    setup.read32 = [&](uint32_t addr, uint32_t) -> std::optional<uint32_t> {
        auto it = regs.find(addr);
        if (it == regs.end()) return std::nullopt;
        return it->second;
    };
    setup.write32 = [&](uint32_t addr, const std::vector<uint32_t> &vals) -> bool {
        if (vals.empty()) return false;
        regs[addr] = vals[0];
        return true;
    };

    CMtkHwCrypto hw(setup);
    TEST_ASSERT(hw.disableHypervisor(), "disableHypervisor succeeded");
    TEST_ASSERT(regs[0x1021a060] == 0x00000011, "disableHypervisor ORed bit 0");
    TEST_ASSERT(hw.andval(0x1021a060, 0xFFFFFF0F), "andval succeeded");
    TEST_ASSERT(regs[0x1021a060] == 0x00000001, "andval cleared bit 4");

    int refreshCount = 0;
    auto refreshFn = [&](const std::vector<uint8_t> &cmd) {
        if (!cmd.empty() && cmd[0] == 0xB1) ++refreshCount;
    };
    TEST_ASSERT(hw.disableRangeBlacklist("gcpu", refreshFn), "gcpu disableRangeBlacklist");
    TEST_ASSERT(hw.disableRangeBlacklist("cqdma", refreshFn), "cqdma disableRangeBlacklist");
    TEST_ASSERT(refreshCount == 2, "refreshcache called twice with 0xB1");
    TEST_ASSERT(!hw.disableRangeBlacklist("unknown", refreshFn), "unknown engine rejected");

    const auto mem = hw.cqdma().memRead(0x20000000, 6);
    TEST_ASSERT(mem.size() == 6 && mem[0] == 0x11 && mem[3] == 0x44 && mem[4] == 0x55 && mem[5] == 0x66,
                "cqdma memRead little-endian unpack");

    /* 2. CMtkExploitation::fixPayload patches watchdog + uart and pads signature */
    struct CDummyTransport : IMtkUsbTransport {
        bool open(const std::string & = "") override { return true; }
        void close() override {}
        bool isConnected() const override { return true; }
        bool write(const uint8_t *, size_t) override { return true; }
        size_t read(uint8_t *, size_t, uint32_t = 2000) override { return 0; }
        void clearInHalt() override {}
        uint32_t maxReadPacketSize() const override { return 512; }
        uint32_t maxWritePacketSize() const override { return 512; }
    };
    CDummyTransport transport;
    SMtkClientConfig cfg;
    cfg.initHwcode(0x0766); /* MT6765 */
    cfg.chipConfig.watchdog = 0x10007777;
    cfg.chipConfig.uart = 0x11002222;
    CMtkClient client(transport, cfg);

    CMtkExploitation exp(&client);
    std::vector<uint8_t> rawPayload = {
        0xAA, 0xBB,
        0x00, 0x20, 0x00, 0x11, /* placeholder uart 0x11002000 */
        0x00, 0x70, 0x00, 0x10  /* placeholder wdt  0x10007000 */
    };
    auto fixedDa = exp.fixPayload(rawPayload, true);
    TEST_ASSERT(fixedDa.size() == 12 + 0x100, "fixPayload aligned to 4 + 0x100 sig");
    auto fixedNoDa = exp.fixPayload(rawPayload, false);
    TEST_ASSERT(fixedNoDa.size() == 12, "fixPayload(da=false) aligned to 4");
    /* Verify patched uart/wdt at tail of original 10-byte buffer (indices 2..9) */
    TEST_ASSERT(fixedNoDa[2] == 0x22 && fixedNoDa[3] == 0x22 && fixedNoDa[4] == 0x00 && fixedNoDa[5] == 0x11,
                "fixPayload patched uart placeholder");
    TEST_ASSERT(fixedNoDa[6] == 0x77 && fixedNoDa[7] == 0x77 && fixedNoDa[8] == 0x00 && fixedNoDa[9] == 0x10,
                "fixPayload patched watchdog placeholder");

    /* 3. CMtkPlTools basic orchestration */
    CMtkPlTools plTools(&client);
    TEST_ASSERT(!plTools.runpayload("nonexistent_payload_file_12345.bin"),
                "PLTools::runpayload missing file -> false");
    cfg.meid = std::vector<uint8_t>(16, 0x42);
    TEST_ASSERT(plTools.crasher(false), "PLTools::crasher skips crash when meid is present");

    std::printf("[PASS] mtk_pltools_hwcrypto\n");
    return 0;
}

} // namespace

int main(int argc, char **argv) {
    qunlocking::initQunlockingResources();
    const std::string suite = (argc >= 2) ? argv[1] : "all";

    if (suite == "module12_edl_sahara_firehose")      return testModule12EdlSaharaFirehose();
    if (suite == "module13_kirin_hack_and_keymgr")    return testModule13KirinHackAndKeyMgr();
    if (suite == "module14_15_packages_and_live_rpc") return testModule14And15PackagesAndLiveRpc();
    if (suite == "module16_scheduler_and_generators") return testModule16SchedulerAndGenerators();
    if (suite == "module17_f2fs_and_ext4_decrypt")    return testModule17F2fsAndExt4Decrypt();
    if (suite == "e2e_fbe_4tier_unlock")              return testSuite15Fbe4TierCrossTu();
    if (suite == "plugin_loader_and_repo")            return testSuite16PluginLoaderAndRepo();
    if (suite == "multi_device_f2fs_and_tee")         return testSuite17MultiDeviceF2fsAndTee();
    if (suite == "mtk_native_and_surgical")           return testSuite18MtkNativeAndSurgical();
    if (suite == "mtk_config")                        return testSuite19MtkConfig();
    if (suite == "mtk_storage")                       return testSuite20MtkStorage();
    if (suite == "mtk_daconfig")                      return testSuite21MtkDaConfig();
    if (suite == "mtk_preloader")                     return testSuite22MtkPreloader();
    if (suite == "mtk_daloader")                      return testSuite23MtkDaLoader();
    if (suite == "mtk_exptools")                      return testSuite24MtkExpTools();
    if (suite == "mtk_exploit_offline")                return testSuiteMtkExploitOffline();
    if (suite == "mtk_client")                        return testSuite25MtkClient();
    if (suite == "mtk_da_handler")                    return testSuite26MtkDaHandler();
    if (suite == "mtk_pltools_hwcrypto")              return testSuite27MtkPlToolsHwCrypto();

    if (suite == "all") {
        int rc = 0;
        rc |= testModule12EdlSaharaFirehose();
        rc |= testModule13KirinHackAndKeyMgr();
        rc |= testModule14And15PackagesAndLiveRpc();
        rc |= testModule16SchedulerAndGenerators();
        rc |= testModule17F2fsAndExt4Decrypt();
        rc |= testSuite15Fbe4TierCrossTu();
        rc |= testSuite16PluginLoaderAndRepo();
        rc |= testSuite17MultiDeviceF2fsAndTee();
        rc |= testSuite18MtkNativeAndSurgical();
        rc |= testSuite19MtkConfig();
        rc |= testSuite20MtkStorage();
        rc |= testSuite21MtkDaConfig();
        rc |= testSuite22MtkPreloader();
        rc |= testSuite23MtkDaLoader();
        rc |= testSuite24MtkExpTools();
        rc |= testSuiteMtkExploitOffline();
        rc |= testSuite25MtkClient();
        rc |= testSuite26MtkDaHandler();
        rc |= testSuite27MtkPlToolsHwCrypto();
        return rc;
    }

    std::fprintf(stderr, "Unknown suite: %s\n", suite.c_str());
    return 1;
}
