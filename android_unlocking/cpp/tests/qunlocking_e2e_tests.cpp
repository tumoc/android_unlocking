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
#include "qunlocking/soc_sources.h"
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
        TEST_ASSERT(verifyRo("python mtk.py", "r", "metadata", "\\\\?\\PhysicalDrive0") == 0,
                    "Read-Only Guard must block \\\\?\\ raw device output paths");
        TEST_ASSERT(verifyRo("python mtk.py ^w", "r", "metadata", "F:\\out\\meta.img") == 0,
                    "Read-Only Guard must block cmd.exe caret/escape metacharacters");
        TEST_ASSERT(verifyRo("python mtk.py %EVIL%", "r", "metadata", "F:\\out\\meta.img") == 0,
                    "Read-Only Guard must block cmd.exe percent env expansion");
        TEST_ASSERT(verifyRo("python mtk.py seccfg", "r", "metadata", "F:\\out\\meta.img") == 0,
                    "Read-Only Guard must block seccfg/wo/da/python -c verbs in base command");
        TEST_ASSERT(verifyRo("python -c \"import os\"", "r", "metadata", "F:\\out\\meta.img") == 0,
                    "Read-Only Guard must block python -c execution in base command");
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
        return rc;
    }

    std::fprintf(stderr, "Unknown suite: %s\n", suite.c_str());
    return 1;
}
