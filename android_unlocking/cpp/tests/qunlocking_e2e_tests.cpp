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
#include "qunlocking/unlocking_package.h"
#include "runtime/cng_primitives.h"
#include "runtime/minimal_xml_dom.h"
#include "runtime/msvc_string_abi.h"
#include "runtime/win32_serial_transport.h"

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

} // namespace

int main(int argc, char **argv) {
    qunlocking::initQunlockingResources();
    const std::string suite = (argc >= 2) ? argv[1] : "all";

    if (suite == "module12_edl_sahara_firehose")      return testModule12EdlSaharaFirehose();
    if (suite == "module13_kirin_hack_and_keymgr")    return testModule13KirinHackAndKeyMgr();
    if (suite == "module14_15_packages_and_live_rpc") return testModule14And15PackagesAndLiveRpc();
    if (suite == "module16_scheduler_and_generators") return testModule16SchedulerAndGenerators();
    if (suite == "module17_f2fs_and_ext4_decrypt")    return testModule17F2fsAndExt4Decrypt();

    if (suite == "all") {
        int rc = 0;
        rc |= testModule12EdlSaharaFirehose();
        rc |= testModule13KirinHackAndKeyMgr();
        rc |= testModule14And15PackagesAndLiveRpc();
        rc |= testModule16SchedulerAndGenerators();
        rc |= testModule17F2fsAndExt4Decrypt();
        return rc;
    }

    std::fprintf(stderr, "Unknown suite: %s\n", suite.c_str());
    return 1;
}
