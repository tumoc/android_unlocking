/*
 * tools/qunlocking_cli.cpp
 * End-to-End Command-Line Tool for the Reconstructed Android Unlocking &
 * Forensic Pipeline (Modules 01..17 of MOBILedit Forensic v9.8.0.34378).
 *
 * Subcommands:
 *   info-manifest     <device_manifest.json>
 *   verify-ab         <backup.ab | --blob-hex ...> <password>
 *   verify-miui       --type <pin|mixed|pattern> --key-hex <hex> [--salt <s_str>] [--password <cand> | --crack]
 *   decrypt-fde       --in <encrypted.bin> --out <plain.bin> --key-hex <hex> [--lba <0>]
 *   decrypt-fscrypt   --mode <v1|v2> --master-key-hex <128_hex> --nonce-hex <32_hex> [--fname-cts-hex <hex> | --block-xts-hex <hex>]
 *   extract-keys-json --soc <kirin|mtk|unisoc> --out <keys.json>
 *   mount-image       <image.img> [--fbe-key-hex <128_hex>] [--fde-key-hex <32_or_64_hex>] [--ls <path>] [--cat <path>]
 */
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#  include <setupapi.h>
#endif

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/PhysicalCracker.h"
#include "qunlocking/android_backup_cracker.h"
#include "qunlocking/crypto_engine.h"
#include "qunlocking/device_crypto_engine.h"
#include "qunlocking/fs/encrypted_filesystem.h"
#include "qunlocking/fs/physical_image_source.h"
#include "qunlocking/fs/pi_databuffer.h"
#include "qunlocking/gpu_opencl_cracker.h"
#include "qunlocking/hardware_key_manager.h"
#include "qunlocking/live_device_comm.h"
#include "qunlocking/miui_password_cracker.h"
#include "qunlocking/password_generators.h"
#include "qunlocking/password_scheduler.h"
#include "qunlocking/soc_crypto_engines.h"
#include "qunlocking/soc_sources.h"
#include "qunlocking/mtk/surgical_userdata.h"
#include "qunlocking/mtk/mtk_da_handler.h"
#include "qunlocking/unlocking_package.h"
#include "runtime/msvc_string_abi.h"

extern "C" {
void     qunlocking_set_stub_tracing(bool enabled, bool resetCounter);
uint64_t qunlocking_get_stub_hit_count(void);
void    *qunlocking_create_tee_ops_from_json(const char *jsonBytes, size_t jsonLen,
                                             int32_t *outTeeType, bool *outTeeInitOk,
                                             void **outSessionHandle);
void     qunlocking_destroy_tee_ops_session(void *sessionHandle);
extern const void *const c_CAndroidDecryptOperations_vftable_ptr;
}

/* Cross-TU FBE 4-tier & verifier functions in qunlocking.lib */
QMapNodeBase *FUN_1403edc40(QMapDataBase *data, uint32_t *keyPtr,
                            uint32_t *valueSrc, QMapNodeBase *parent, bool hint);
void          FUN_1403ea9f0(long long *elem);
void          FUN_1403eac00(void *spData);
MsvcStdString *FUN_1404873b0(void *outHash, const void *inData);
void          FUN_1404858f0(void *outHolder, int mode, const void *keyStr,
                            const void *ivStr, const void *ctAndTagStr);

namespace qunlocking {
undefined4 *buildVerifyParamsFbeSyntheticNoGk(undefined4 *outParams,
                                              undefined4 userId,
                                              void *scryptInfo,
                                              MsvcStdString *secdisOrAppId,
                                              MsvcStdString *spblobCipher,
                                              MsvcStdString *spblobIv,
                                              MsvcStdString *spblobTag);
} // namespace qunlocking

namespace androidDecrypt {
namespace support {

struct VoldKey6 {
    MsvcStdString version;
    MsvcStdString secdiscardable;
    MsvcStdString stretching;
    MsvcStdString salt;
    MsvcStdString encryptedKey;
    MsvcStdString keymasterKeyBlob;
};

struct VoldKeyVec {
    VoldKey6 *begin;
    VoldKey6 *end;
    VoldKey6 *cap;
};

struct SpPwdLayout {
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

struct ScryptInputHeader {
    int64_t       scryptN;
    int64_t       scryptR;
    int64_t       scryptP;
    MsvcStdString salt;
};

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

} // namespace support
} // namespace androidDecrypt

namespace {

std::string qstrToStd(const QString &s) {
    const QByteArray u8 = s.toUtf8();
    return (u8.size() > 0 && u8.constData())
               ? std::string(u8.constData(), static_cast<size_t>(u8.size()))
               : std::string();
}

QByteArray hexToBytes(const std::string &hex) {
    return QByteArray::fromHex(QByteArray(hex.c_str(), static_cast<int>(hex.size())));
}

std::string bytesToHex(const QByteArray &ba) {
    const QByteArray hx = ba.toHex();
    return (hx.size() > 0 && hx.constData())
               ? std::string(hx.constData(), static_cast<size_t>(hx.size()))
               : std::string();
}

bool readFileBytes(const std::string &path, std::vector<uint8_t> &out) {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs.is_open()) return false;
    ifs.seekg(0, std::ios::end);
    const auto sz = ifs.tellg();
    if (sz < 0) return false;
    ifs.seekg(0, std::ios::beg);
    out.resize(static_cast<size_t>(sz));
    if (sz > 0) {
        ifs.read(reinterpret_cast<char *>(out.data()), sz);
    }
    return true;
}

bool writeFileBytes(const std::string &path, const void *data, size_t size) {
    std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) return false;
    if (size > 0 && data) {
        ofs.write(static_cast<const char *>(data), static_cast<std::streamsize>(size));
    }
    return ofs.good();
}

std::string getOpt(int argc, char **argv, const std::string &flag, const std::string &defVal = "") {
    for (int i = 2; i + 1 < argc; ++i) {
        if (flag == argv[i]) {
            return argv[i + 1];
        }
    }
    return defVal;
}

std::string getOptAlias(int argc, char **argv,
                        const std::string &primary,
                        const std::string &alias,
                        const std::string &defVal = "") {
    for (int i = 2; i + 1 < argc; ++i) {
        if (primary == argv[i] || alias == argv[i]) {
            return argv[i + 1];
        }
    }
    return defVal;
}

bool hasFlag(int argc, char **argv, const std::string &flag) {
    for (int i = 2; i < argc; ++i) {
        if (flag == argv[i]) return true;
    }
    return false;
}

void printUsage() {
    std::printf(
        "qunlocking_cli — End-to-End Android Forensic Pipeline (Modules 01..17)\n"
        "Usage:\n"
        "  qunlocking_cli info-manifest <device_manifest.json>\n"
        "  qunlocking_cli verify-ab <backup.ab> <password>\n"
        "  qunlocking_cli verify-miui --type <pin|mixed|pattern> --key-hex <hex> [--salt <str>] [--password <cand> | --crack-pin <len>]\n"
        "  qunlocking_cli decrypt-fde --in <enc.bin> --out <dec.bin> --key-hex <32_or_64_hex> [--lba <0>]\n"
        "  qunlocking_cli decrypt-fscrypt --mode <v1|v2> --master-key-hex <128_hex> --nonce-hex <32_hex> [--fname-cts-hex <hex> | --block-xts-hex <hex>]\n"
        "  qunlocking_cli extract-keys-json --soc <kirin|mtk|unisoc> --out <keys.json>\n"
        "  qunlocking_cli mount-image <image.img> [--fbe-key-hex <128_hex>] [--fde-key-hex <hex>] [--ls <dir>] [--cat <file>]\n"
        "  qunlocking_cli pack-repo --repo <dir> [--init] [--seed-all-supported] [--seed-manifest <json>] [--seed-redmi-note9] [--add-edl <file> --msm <hex> --pkhash <hex>] [--add-mtk-config <file> --hw-code <hex>] [--add-mtk-da <file> --da-code <hex>]\n"
        "  qunlocking_cli acquire-device [--soc <auto|mtk|spd|exn|edl|kirin>] --repo <dir> [--port|--device <port_or_mock>] --out-dir <bundle_dir> [--wait-sec <120> | --no-wait] [--surgical-keys | --dump-userdata] [--fresh] [--no-beep] [--dry-run]\n"
        "  qunlocking_cli unlock-fbe --bundle <dir> [--userdata <img_or_dir>] [--metadata <img_or_dir>] [--pin-len <4|6|4-6> | --password|--passcode <str> | --mask <pat> | --wordlist <file> | --pattern] [--threads <N>] [--out-keys <json>] [--ls <dir>] [--cat <file>] [--trace-stubs]\n");
}

/* 1. info-manifest */
int cmdInfoManifest(int argc, char **argv) {
    if (argc < 3) {
        std::fprintf(stderr, "Error: missing manifest path.\n");
        return 1;
    }
    std::vector<uint8_t> raw;
    if (!readFileBytes(argv[2], raw)) {
        std::fprintf(stderr, "Error: cannot open manifest '%s'\n", argv[2]);
        return 1;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(
        QByteArray(reinterpret_cast<const char *>(raw.data()), static_cast<int>(raw.size())));
    if (!doc.isObject()) {
        std::fprintf(stderr, "Error: invalid JSON object in '%s'\n", argv[2]);
        return 1;
    }
    const QJsonObject root = doc.object();
    const QJsonArray devices = root.value("devices").toArray();
    QJsonArray chipsets = root.value("soc_matrix").toArray();
    if (chipsets.size() == 0) {
        chipsets = root.value("chipsets").toArray();
    }
    const auto &gpus = qunlocking::opencl::COpenClRuntime::instance().enumerateGpuDevices();
    std::printf("Manifest: %s\n", argv[2]);
    std::printf("  Devices listed  : %d\n", devices.size());
    std::printf("  Chipsets listed : %d\n", chipsets.size());
    std::printf("  OpenCL GPUs     : %zu\n", gpus.size());
    std::printf("  Pipeline modules: 01..17 active (Acquisition -> Scheduler/GPU -> TEE/FDE/FBE/fscrypt -> Ext4/F2FS)\n");
    return 0;
}

/* 2. verify-ab: parses standard ANDROID BACKUP v1..v5 encrypted header */
int cmdVerifyAb(int argc, char **argv) {
    if (argc < 4) {
        std::fprintf(stderr, "Usage: qunlocking_cli verify-ab <backup.ab> <password>\n");
        return 1;
    }
    std::vector<uint8_t> raw;
    if (!readFileBytes(argv[2], raw)) {
        std::fprintf(stderr, "Error: cannot read '%s'\n", argv[2]);
        return 1;
    }
    std::istringstream iss(std::string(reinterpret_cast<const char *>(raw.data()),
                                       std::min<size_t>(raw.size(), 2048)));
    std::string magic, verStr, compStr, encAlg;
    std::getline(iss, magic);
    std::getline(iss, verStr);
    std::getline(iss, compStr);
    std::getline(iss, encAlg);
    if (magic.rfind("ANDROID BACKUP", 0) != 0) {
        std::fprintf(stderr, "Error: not an ANDROID BACKUP header.\n");
        return 1;
    }
    if (encAlg != "AES-256") {
        std::fprintf(stderr, "Backup encryption mode is '%s' (not AES-256).\n", encAlg.c_str());
        return 1;
    }
    std::string userSaltHex, ckSaltHex, roundsStr, userIvHex, masterBlobHex;
    std::getline(iss, userSaltHex);
    std::getline(iss, ckSaltHex);
    std::getline(iss, roundsStr);
    std::getline(iss, userIvHex);
    std::getline(iss, masterBlobHex);

    const QByteArray userSalt = hexToBytes(userSaltHex);
    const QByteArray ckSalt = hexToBytes(ckSaltHex);
    const QByteArray userIv = hexToBytes(userIvHex);
    const QByteArray masterBlob = hexToBytes(masterBlobHex);
    const int rounds = std::atoi(roundsStr.c_str());

    qunlocking::CAndroidBackupCracker cracker{};
    cracker.m_gpuCtxMapData = qunlocking::shared_null_exref;
    qunlocking_abi::msvcStrInitEmpty(&cracker.m_blob);
    std::vector<char> passSpan(userSalt.constData(), userSalt.constData() + userSalt.size());
    std::vector<char> saltSpan(ckSalt.constData(), ckSalt.constData() + ckSalt.size());
    std::vector<char> ivSpan(userIv.constData(), userIv.constData() + userIv.size());

    cracker.m_passwordSpanBegin = passSpan.data();
    cracker.m_passwordSpanEnd = passSpan.data() + passSpan.size();
    cracker.m_passwordSpanCap = cracker.m_passwordSpanEnd;
    cracker.m_saltSpanBegin = saltSpan.data();
    cracker.m_saltSpanEnd = saltSpan.data() + saltSpan.size();
    cracker.m_saltSpanCap = cracker.m_saltSpanEnd;
    cracker.m_ivSpanBegin = ivSpan.data();
    cracker.m_ivSpanEnd = ivSpan.data() + ivSpan.size();
    cracker.m_ivSpanCap = cracker.m_ivSpanEnd;
    qunlocking_abi::msvcStrAssign(&cracker.m_blob, masterBlob.constData(),
                                  static_cast<size_t>(masterBlob.size()));
    cracker.m_iterations = rounds > 0 ? rounds : 10000;

    QString candidate = QString::fromUtf8(argv[3]);
    const uint64_t rc = cracker.verifyCandidate(&candidate);

    /* Clear temporary non-owned vector pointers before dtor runs */
    cracker.m_passwordSpanBegin = cracker.m_passwordSpanEnd = cracker.m_passwordSpanCap = nullptr;
    cracker.m_saltSpanBegin = cracker.m_saltSpanEnd = cracker.m_saltSpanCap = nullptr;
    cracker.m_ivSpanBegin = cracker.m_ivSpanEnd = cracker.m_ivSpanCap = nullptr;
    qunlocking_abi::msvcStrTidy(&cracker.m_blob);

    if ((rc & 0xFF) == 0) {
        std::printf("MATCH: password '%s' verified for '%s'\n", argv[3], argv[2]);
        return 0;
    }
    std::printf("NO MATCH: password '%s' rejected.\n", argv[3]);
    return 2;
}

/* 3. verify-miui */
int cmdVerifyMiui(int argc, char **argv) {
    const std::string typeStr = getOpt(argc, argv, "--type", "pin");
    const std::string keyHex = getOpt(argc, argv, "--key-hex");
    const std::string saltStr = getOpt(argc, argv, "--salt");
    const std::string password = getOpt(argc, argv, "--password");
    const std::string crackPinLen = getOpt(argc, argv, "--crack-pin");

    if (keyHex.empty()) {
        std::fprintf(stderr, "Error: --key-hex is required.\n");
        return 1;
    }

    void *nullPair[2] = {nullptr, nullptr};
    qunlocking::CMiuiPasswordCracker cracker(nullPair);
    if (typeStr == "pattern") {
        cracker.m_passwordType = 4;
    } else if (typeStr == "pin") {
        cracker.m_passwordType = 2;
    } else {
        cracker.m_passwordType = 1;
    }

    const QByteArray keyBytes = hexToBytes(keyHex);
    const QByteArray saltBytes(saltStr.c_str(), static_cast<int>(saltStr.size()));
    *reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(&cracker) + 0x38) = keyBytes;
    *reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(&cracker) + 0x40) = saltBytes;

    if (!crackPinLen.empty()) {
        const int pinLen = std::atoi(crackPinLen.c_str());
        qunlocking::CPasswordScheduler scheduler;
        scheduler.setTargetName(QString::fromUtf8("MIUI AppLock"));
        scheduler.addGenerator(std::make_shared<qunlocking::CPinGenerator>(pinLen));
        const auto res = scheduler.run([&](const QString &cand) -> bool {
            QString copy = cand;
            return cracker.verifyCandidate(&copy) == 0;
        });
        if (res.status == qunlocking::SchedulerStatus::PasswordFound) {
            std::printf("FOUND: %s (tested %lld/%lld)\n",
                        qstrToStd(res.foundPassword).c_str(),
                        static_cast<long long>(res.testedCandidates),
                        static_cast<long long>(res.totalCandidates));
            return 0;
        }
        std::printf("NOT FOUND (tested %lld)\n", static_cast<long long>(res.testedCandidates));
        return 2;
    }

    QString cand = QString::fromUtf8(password.c_str());
    if (cracker.verifyCandidate(&cand) == 0) {
        std::printf("MATCH: '%s'\n", password.c_str());
        return 0;
    }
    std::printf("NO MATCH\n");
    return 2;
}

/* 4. decrypt-fde */
int cmdDecryptFde(int argc, char **argv) {
    const std::string inPath = getOpt(argc, argv, "--in");
    const std::string outPath = getOpt(argc, argv, "--out");
    const std::string keyHex = getOpt(argc, argv, "--key-hex");
    const uint64_t startLba = static_cast<uint64_t>(std::strtoull(getOpt(argc, argv, "--lba", "0").c_str(), nullptr, 10));

    if (inPath.empty() || outPath.empty() || keyHex.empty()) {
        std::fprintf(stderr, "Error: --in, --out, and --key-hex are required.\n");
        return 1;
    }
    std::vector<uint8_t> buf;
    if (!readFileBytes(inPath, buf) || (buf.size() % 512u) != 0) {
        std::fprintf(stderr, "Error: input must exist and be a multiple of 512-byte sectors.\n");
        return 1;
    }
    const QByteArray rawKey = hexToBytes(keyHex);
    MsvcStdString mk;
    qunlocking_abi::msvcStrConstruct(&mk, rawKey.constData(), static_cast<size_t>(rawKey.size()));
    filesystem_library::CFdeBlockDecryptor decryptor(&mk);
    qunlocking_abi::msvcStrTidy(&mk);

    const size_t numSectors = buf.size() / 512u;
    for (size_t s = 0; s < numSectors; ++s) {
        decryptor.decryptSector(buf.data() + s * 512u, startLba + s);
    }
    if (!writeFileBytes(outPath, buf.data(), buf.size())) {
        std::fprintf(stderr, "Error: cannot write '%s'\n", outPath.c_str());
        return 1;
    }
    std::printf("Decrypted %zu sectors (%zu bytes) -> %s\n", numSectors, buf.size(), outPath.c_str());
    return 0;
}

/* 5. decrypt-fscrypt */
int cmdDecryptFscrypt(int argc, char **argv) {
    const std::string mode = getOpt(argc, argv, "--mode", "v2");
    const std::string mkHex = getOpt(argc, argv, "--master-key-hex");
    const std::string nonceHex = getOpt(argc, argv, "--nonce-hex");
    const std::string fnameHex = getOpt(argc, argv, "--fname-cts-hex");
    const std::string blockHex = getOpt(argc, argv, "--block-xts-hex");

    const QByteArray mk = hexToBytes(mkHex);
    const QByteArray nonce = hexToBytes(nonceHex);
    if (mk.size() != 64 || nonce.size() != 16) {
        std::fprintf(stderr, "Error: --master-key-hex must be 64 bytes (128 hex) and --nonce-hex 16 bytes (32 hex).\n");
        return 1;
    }

    filesystem_library::CFscryptKeyring keyring;
    QByteArray policyId;
    if (mode == "v1") {
        policyId = QByteArray(8, '\x11');
        keyring.addMasterKey(policyId, mk);
    } else {
        policyId = keyring.addRawMasterKey(mk);
    }

    /* Build synthetic 24B (v1) or 40B (v2) fscrypt xattr context */
    QByteArray xattr;
    if (mode == "v1") {
        xattr.resize(24);
        std::memset(xattr.data(), 0, 24);
        xattr.data()[0] = 1; /* format v1 */
        xattr.data()[1] = 1; /* AES-256-XTS */
        xattr.data()[2] = 4; /* AES-256-CTS */
        std::memcpy(xattr.data() + 4, policyId.constData(), 8);
        std::memcpy(xattr.data() + 12, nonce.constData(), 16 < 12 ? 16 : 12);
        /* Correct v1 layout: format(1), contents(1), filenames(1), flags(1), desc(8), nonce(16) = 28B */
        xattr.resize(28);
        std::memcpy(xattr.data() + 12, nonce.constData(), 16);
    } else {
        xattr.resize(40);
        std::memset(xattr.data(), 0, 40);
        xattr.data()[0] = 2; /* format v2 */
        xattr.data()[1] = 1; /* AES-256-XTS */
        xattr.data()[2] = 4; /* AES-256-CTS */
        std::memcpy(xattr.data() + 8, policyId.constData(), 16);
        std::memcpy(xattr.data() + 24, nonce.constData(), 16);
    }

    auto cipher = keyring.createCipherFromXattr(
        xattr.constData(), static_cast<size_t>(xattr.size()), 1);
    if (!cipher || !cipher->isValid()) {
        std::fprintf(stderr, "Error: failed to derive fscrypt inode cipher.\n");
        return 1;
    }

    if (!fnameHex.empty()) {
        const QByteArray encName = hexToBytes(fnameHex);
        QByteArray plainName;
        if (!cipher->decryptFilename(encName.constData(), static_cast<size_t>(encName.size()), plainName)) {
            std::fprintf(stderr, "Error: filename CTS decrypt failed.\n");
            return 1;
        }
        std::printf("Plaintext filename: %.*s\n", plainName.size(), plainName.constData());
    }
    if (!blockHex.empty()) {
        QByteArray blk = hexToBytes(blockHex);
        std::vector<uint8_t> plain(static_cast<size_t>(blk.size()), 0u);
        if (!cipher->decryptContentBlock(blk.constData(), static_cast<size_t>(blk.size()),
                                         0, 0, plain.data())) {
            std::fprintf(stderr, "Error: block XTS decrypt failed.\n");
            return 1;
        }
        const QByteArray plainBa(reinterpret_cast<const char *>(plain.data()),
                                 static_cast<int>(plain.size()));
        std::printf("Plaintext block hex: %s\n", bytesToHex(plainBa).c_str());
    }
    return 0;
}

/* 6. extract-keys-json */
class CLoopbackDemoSource final : public qunlocking::IDeviceExtractionSource {
public:
    explicit CLoopbackDemoSource(qunlocking::EDeviceSourceKind kind) : m_kind(kind) {}
    qunlocking::EDeviceSourceKind sourceKind() const noexcept override { return m_kind; }
    QByteArray mtkReadRpmb() override { return QByteArray(256, '\xA5'); }
    QByteArray mtkDeriveKey(uint32_t, const QList<QByteArray> &) override { return QByteArray(32, '\x5A'); }
    QByteArray spreadtrumDeriveKey(uint32_t, const QList<QByteArray> &) override { return QByteArray(32, '\x3C'); }
private:
    qunlocking::EDeviceSourceKind m_kind;
};

int cmdExtractKeysJson(int argc, char **argv) {
    const std::string soc = getOpt(argc, argv, "--soc", "mtk");
    const std::string outFile = getOpt(argc, argv, "--out", "keys.json");

    auto kind = qunlocking::EDeviceSourceKind::MediaTekBrom;
    if (soc == "unisoc" || soc == "spd") {
        kind = qunlocking::EDeviceSourceKind::UnisocSpreadtrum;
    } else if (soc == "kirin") {
        kind = qunlocking::EDeviceSourceKind::KirinFastboot;
    }

    /* HardwareKeyManager resolves `<dir_of_first_image>/keys.json` */
    std::string dirPart = ".";
    const size_t slash = outFile.find_last_of("/\\");
    if (slash != std::string::npos) {
        dirPart = outFile.substr(0, slash);
    }
    const std::string dummyImg = dirPart + "/userdata.img";

    qunlocking::CHardwareKeyManager mgr(
        {QString::fromUtf8(dummyImg.c_str())},
        [](const std::shared_ptr<qunlocking::CPhysicalCryptoEngine> &eng) {
            return eng != nullptr;
        });

    auto src = std::make_shared<CLoopbackDemoSource>(kind);
    if (kind == qunlocking::EDeviceSourceKind::KirinFastboot) {
        std::fprintf(stderr, "Note: live Kirin fastboot transport not attached; writing offline template.\n");
    } else {
        mgr.extractDeviceKeys(src);
    }

    if (mgr.cryptoEngine()) {
        QByteArray jsonBytes;
        mgr.cryptoEngine()->toJson(&jsonBytes);
        if (!writeFileBytes(outFile, jsonBytes.constData(), static_cast<size_t>(jsonBytes.size()))) {
            std::fprintf(stderr, "Error: failed to write '%s'\n", outFile.c_str());
            return 1;
        }
        std::printf("Wrote extracted keys JSON (%d bytes) -> %s\n", jsonBytes.size(), outFile.c_str());
        return 0;
    }
    std::fprintf(stderr, "Error: no crypto engine data extracted.\n");
    return 1;
}

/* 7. mount-image */
int cmdMountImage(int argc, char **argv) {
    if (argc < 3) {
        std::fprintf(stderr, "Usage: qunlocking_cli mount-image <image.img> [options]\n");
        return 1;
    }
    const std::string imgPath = argv[2];
    const std::string fbeKeyHex = getOpt(argc, argv, "--fbe-key-hex");
    const std::string fdeKeyHex = getOpt(argc, argv, "--fde-key-hex");
    const std::string lsPath = getOpt(argc, argv, "--ls", "/");
    const std::string catPath = getOpt(argc, argv, "--cat");

    qunlocking::CPhysicalImageSource img;
    if (!img.openImageFile(QString::fromUtf8(imgPath.c_str()))) {
        std::fprintf(stderr, "Error: failed to open physical image '%s'\n", imgPath.c_str());
        return 1;
    }
    if (!fdeKeyHex.empty()) {
        img.attachFdeMasterKey(hexToBytes(fdeKeyHex));
    }
    if (!fbeKeyHex.empty()) {
        img.addFbeRawMasterKey(hexToBytes(fbeKeyHex));
        img.initAndroidDecrypt();
    }

    std::printf("Opened image: %s\nPartitions:\n", imgPath.c_str());
    for (const QString &p : img.partitionNames()) {
        std::printf("  - %s\n", qstrToStd(p).c_str());
    }

    if (!catPath.empty()) {
        QByteArray content;
        if (!img.readFile(QString::fromUtf8(catPath.c_str()), content)) {
            std::fprintf(stderr, "Error: cannot read file '%s'\n", catPath.c_str());
            return 1;
        }
        std::fwrite(content.constData(), 1, static_cast<size_t>(content.size()), stdout);
        std::printf("\n");
        return 0;
    }

    const auto entries = img.listDirectory(QString::fromUtf8(lsPath.c_str()));
    std::printf("Directory '%s' (%zu entries):\n", lsPath.c_str(), entries.size());
    for (const auto &e : entries) {
        std::printf("  [ino=%llu size=%llu] %s\n",
                    static_cast<unsigned long long>(e.inode),
                    static_cast<unsigned long long>(e.size),
                    qstrToStd(e.name).c_str());
    }
    return 0;
}

/* Sync the plugin DLLs built for this executable into the package repository.
 * The dynamic loader prefers `<repoRoot>/<packageCode>/plugins/*.dll`, so a stale copy in
 * the repo would silently shadow a freshly built `build/<preset>/plugins/*.dll`. Both
 * `pack-repo` and `acquire-device` call this so every run uses the current DLLs. */
void syncBuiltPluginDllsToRepo(const std::filesystem::path &repoRoot) {
#if defined(_WIN32)
    std::error_code ec;
    wchar_t exeBuf[MAX_PATH * 4] = {};
    if (GetModuleFileNameW(nullptr, exeBuf, static_cast<DWORD>(sizeof(exeBuf) / sizeof(exeBuf[0]))) == 0) {
        return;
    }
    const std::filesystem::path exePlugins = std::filesystem::path(exeBuf).parent_path() / "plugins";
    const std::pair<const char *, const char *> pluginMap[] = {
        {"qunlocking_mtk.dll", "MTK"},
        {"qunlocking_spd.dll", "SPD"},
        {"qunlocking_exn.dll", "EXN"}
    };
    for (const auto &kv : pluginMap) {
        const std::filesystem::path srcDll = exePlugins / kv.first;
        if (std::filesystem::is_regular_file(srcDll, ec)) {
            std::filesystem::create_directories(repoRoot / kv.second / "plugins", ec);
            std::filesystem::copy_file(
                srcDll, repoRoot / kv.second / "plugins" / kv.first,
                std::filesystem::copy_options::overwrite_existing, ec);
        }
    }
#else
    (void)repoRoot;
#endif
}

/* 8. pack-repo: initialize package directory & SQLite metadata */
int cmdPackRepo(int argc, char **argv) {
    const std::string repoDir = getOpt(argc, argv, "--repo");
    if (repoDir.empty()) {
        std::fprintf(stderr, "Error: --repo <dir> is required.\n");
        return 1;
    }

    std::error_code ec;
    std::filesystem::path root = std::filesystem::u8path(repoDir);
    const bool repoInit = hasFlag(argc, argv, "--init") ||
                          !std::filesystem::exists(root / "UNL" / "unlocking.db", ec);
    if (repoInit) {
        for (const char *pkg : {"UNL", "MTK", "EDL", "KIRIN", "SPD", "EXN", "ADG"}) {
            std::filesystem::create_directories(root / pkg / "plugins", ec);
        }
    }
    syncBuiltPluginDllsToRepo(root);

    std::filesystem::path dbFile = root / "UNL" / "unlocking.db";
    std::string dbPathU8 = dbFile.u8string();
    qunlocking::CUnlockingPackageDb db;
    if (!db.openDatabaseReadWrite(QString::fromUtf8(dbPathU8.c_str(), static_cast<int>(dbPathU8.size())))) {
        std::fprintf(stderr, "Error: failed to initialize '%s'\n", dbPathU8.c_str());
        return 1;
    }

    const std::string seedManifestOpt = getOpt(argc, argv, "--seed-manifest");
    const bool seedAll = hasFlag(argc, argv, "--seed-all-supported") || !seedManifestOpt.empty();
    const bool seedNote9 = hasFlag(argc, argv, "--seed-redmi-note9") || seedAll;

    if (seedNote9) {
        db.insertChipset(707, QString("MediaTek"), QString("MT6769Z (Helio G85)"));
        db.insertPhone(9001, QString("Xiaomi"), QString("Redmi Note 9"), QString("merlin"));
        QByteArray cfg("{\"hwCode\":\"0x0707\",\"chip\":\"MT6769Z\",\"codename\":\"merlin\",\"tee\":\"kinibi\"}");
        db.insertMtkChipConfig(0x0707, cfg);
        QByteArray da("MTK_DA_V6_MT6769Z_PLACEHOLDER");
        db.insertMtkDownloadAgent(0x0707, 0x8A00, 0xCA00, 0x0000, da);
        QByteArray unlJson("{\"name\":\"Redmi Note 9 (MT6769Z)\",\"description\":\"MediaTek Helio G85 diagnostic profile\"}");
        db.insertUnlockingDataJson(9001, unlJson);
        db.insertUnlockingRecord(9001, 707, QString("mtk"), QString(), 9001, -1);
    }

    if (seedAll) {
        struct SMtkSeedRow {
            uint16_t    hwCode;
            int         chipId;
            const char *chipName;
            const char *teeName;
            const char *brand;
            const char *model;
            const char *codename;
            int         phoneId;
        };
        static const SMtkSeedRow kMtkRows[] = {
            {0x0321, 321, "MT6735",              "kinibi",      "Generic", "MT6735 Reference",   "mt6735",   9101},
            {0x0335, 335, "MT6737",              "kinibi",      "Generic", "MT6737 Reference",   "mt6737",   9102},
            {0x0699, 699, "MT6739",              "trustkernel", "Xiaomi",  "Redmi 7A / 6A",      "pine",     9103},
            {0x0717, 717, "MT6761 (Helio A22)",  "trustkernel", "Xiaomi",  "Redmi 6A",           "cactus",   9104},
            {0x0766, 766, "MT6765 (Helio P35)",  "trustkernel", "Vivo",    "Vivo Y21 (V2111)",   "PD2139F",  9105},
            {0x0788, 788, "MT6771 (Helio P60)",  "kinibi",      "Oppo",    "F7 / Realme 1",      "CPH1819",  9106},
            {0x0813, 813, "MT6785 (Helio G90T)", "kinibi",      "Xiaomi",  "Redmi Note 8 Pro",   "begonia",  9107},
            {0x0816, 816, "MT6853 (Dimensity 720)", "optee",    "Realme",  "Realme V3 / 7 5G",   "RMX2111",  9108},
            {0x0959, 959, "MT6833 (Dimensity 700)", "kinibi",   "Xiaomi",  "Redmi Note 10 5G",   "camellian",9109},
            {0x0886, 886, "MT6877 (Dimensity 900)", "optee",    "Vivo",    "Vivo V23 5G",        "V2130",    9110}
        };
        for (const auto &r : kMtkRows) {
            db.insertChipset(r.chipId, QString("MediaTek"), QString::fromUtf8(r.chipName));
            db.insertPhone(r.phoneId, QString::fromUtf8(r.brand), QString::fromUtf8(r.model), QString::fromUtf8(r.codename));
            char cfgBuf[256] = {};
            std::snprintf(cfgBuf, sizeof(cfgBuf),
                          "{\"hwCode\":\"0x%04X\",\"chip\":\"%s\",\"codename\":\"%s\",\"tee\":\"%s\"}",
                          static_cast<unsigned>(r.hwCode), r.chipName, r.codename, r.teeName);
            db.insertMtkChipConfig(r.hwCode, QByteArray(cfgBuf));
            char daBuf[64] = {};
            std::snprintf(daBuf, sizeof(daBuf), "MTK_DA_V6_0x%04X_PROFILE", static_cast<unsigned>(r.hwCode));
            db.insertMtkDownloadAgent(r.hwCode, 0x8A00, 0xCA00, 0x0000, QByteArray(daBuf));
            char unlBuf[256] = {};
            std::snprintf(unlBuf, sizeof(unlBuf),
                          "{\"name\":\"%s %s\",\"chip\":\"%s\"}", r.brand, r.model, r.chipName);
            db.insertUnlockingDataJson(r.phoneId, QByteArray(unlBuf));
            db.insertUnlockingRecord(r.phoneId, r.chipId, QString("mtk"), QString(), r.phoneId, -1);
        }
        /* Additional phones sharing MT6765 (0x0766) & MT6769 (0x0707) */
        db.insertPhone(9111, QString("Vivo"),    QString("Vivo Y21s (V2110)"), QString("PD2138F"));
        db.insertPhone(9112, QString("Samsung"), QString("Galaxy A12"),        QString("a12nsxx"));
        db.insertPhone(9113, QString("Xiaomi"),  QString("Redmi 9C"),          QString("angelica"));

        /* Seed Qualcomm EDL, Unisoc SPD, Kirin, and Exynos families */
        struct SEdlSeedRow {
            uint32_t    msmId;
            int         chipId;
            const char *chipName;
            const char *progName;
            const char *brand;
            const char *model;
            const char *codename;
            int         phoneId;
        };
        static const SEdlSeedRow kEdlRows[] = {
            {0x000460E1U, 1001, "MSM8953 (Snapdragon 625)", "prog_emmc_firehose_8953.mbn",  "Xiaomi", "Redmi Note 4X", "mido",    9201},
            {0x0008C0E1U, 1002, "SDM660 (Snapdragon 660)",  "prog_emmc_firehose_Sdm660.elf","Xiaomi", "Redmi Note 7",  "lavender",9202},
            {0x0014D0E1U, 1003, "SM6115 (Snapdragon 662)",  "prog_firehose_sm6115.elf",     "Xiaomi", "POCO M3",       "citrus",  9203},
            {0x001B80E1U, 1004, "SM6225 (Snapdragon 680)",  "prog_firehose_sm6225.elf",     "Vivo",   "Vivo Y21T",     "V2131",   9204},
            {0x000CC0E1U, 1005, "SM7125 (Snapdragon 720G)", "prog_ufs_firehose_sm7125.elf", "Xiaomi", "Redmi Note 9S", "curtana", 9205}
        };
        for (const auto &e : kEdlRows) {
            db.insertChipset(e.chipId, QString("Qualcomm"), QString::fromUtf8(e.chipName));
            db.insertPhone(e.phoneId, QString::fromUtf8(e.brand), QString::fromUtf8(e.model), QString::fromUtf8(e.codename));
            QString relEdl = QString("EDL/v1/%1").arg(QString::fromUtf8(e.progName));
            db.insertEdlProgrammer(relEdl, QString(), QString(), QString(), e.msmId, 0, 0, 0);
            db.insertUnlockingDataJson(e.phoneId, QByteArray("{\"transport\":\"edl_firehose\"}"));
            db.insertUnlockingRecord(e.phoneId, e.chipId, QString("edl"), QString(), e.phoneId, -1);
        }

        /* Unisoc / Spreadtrum, HiSilicon Kirin, Samsung Exynos */
        db.insertChipset(2001, QString("Unisoc"),    QString("Tiger T606 / T610 / SC9863A"));
        db.insertPhone(9301,   QString("Realme"),    QString("Realme C21Y / C31"), QString("RMX3261"));
        db.insertUnlockingRecord(9301, 2001, QString("spd"), QString(), -1, -1);

        db.insertChipset(3001, QString("HiSilicon"), QString("Kirin 710 / 980"));
        db.insertPhone(9401,   QString("Huawei"),    QString("P30 / Y9 Prime"),    QString("ele"));
        db.insertUnlockingRecord(9401, 3001, QString("kirin"), QString(), -1, -1);

        db.insertChipset(4001, QString("Samsung"),   QString("Exynos 9611 / 9820 / 850"));
        db.insertPhone(9501,   QString("Samsung"),   QString("Galaxy A50 / S10"),  QString("a50dd"));
        db.insertUnlockingRecord(9501, 4001, QString("exn"), QString(), -1, -1);

        /* Import additional entries from device_manifest.json if provided or auto-found */
        std::filesystem::path manifestPath;
        if (!seedManifestOpt.empty()) {
            manifestPath = std::filesystem::u8path(seedManifestOpt);
        } else {
            if (std::filesystem::is_regular_file("tests/device_manifest.json", ec)) {
                manifestPath = "tests/device_manifest.json";
            } else if (std::filesystem::is_regular_file("../tests/device_manifest.json", ec)) {
                manifestPath = "../tests/device_manifest.json";
            }
        }
        std::vector<uint8_t> mfRaw;
        if (!manifestPath.empty() && readFileBytes(manifestPath.u8string(), mfRaw)) {
            QJsonDocument doc = QJsonDocument::fromJson(
                QByteArray(reinterpret_cast<const char *>(mfRaw.data()), static_cast<int>(mfRaw.size())));
            if (doc.isObject()) {
                QJsonArray devs = doc.object().value("devices").toArray();
                int baseId = 9700;
                for (int i = 0; i < devs.size(); ++i) {
                    QJsonObject d = devs.at(i).toObject();
                    QString vendor = d.value("vendor").toString();
                    QString model  = d.value("model").toString();
                    QString soc    = d.value("soc").toString();
                    if (!model.isEmpty()) {
                        db.insertChipset(baseId + i, vendor, soc);
                        db.insertPhone(baseId + i, vendor, model, d.value("id").toString());
                    }
                }
            }
        }
    }

    const std::string addEdl = getOpt(argc, argv, "--add-edl");
    if (!addEdl.empty()) {
        std::vector<uint8_t> elfBytes;
        if (!readFileBytes(addEdl, elfBytes)) {
            std::fprintf(stderr, "Error: cannot read '%s'\n", addEdl.c_str());
            return 1;
        }
        std::string fname = std::filesystem::u8path(addEdl).filename().u8string();
        qunlocking::CHostDirPackageRepository repo(QString::fromUtf8(repoDir.c_str()));
        repo.writePackageFile(
            QString("EDL"), QString("v1"), QString::fromUtf8(fname.c_str()),
            QByteArray(reinterpret_cast<const char *>(elfBytes.data()), static_cast<int>(elfBytes.size())));

        const uint32_t msm = static_cast<uint32_t>(std::strtoul(getOpt(argc, argv, "--msm", "0").c_str(), nullptr, 0));
        const std::string pkHash = getOpt(argc, argv, "--pkhash");
        QString relDbPath = QString("EDL/v1/%1").arg(QString::fromUtf8(fname.c_str()));
        QString h1 = (pkHash.size() == 40) ? QString::fromUtf8(pkHash.c_str()) : QString();
        QString h2 = (pkHash.size() == 64 || pkHash.empty()) ? QString::fromUtf8(pkHash.c_str()) : QString();
        QString h3 = (pkHash.size() == 96) ? QString::fromUtf8(pkHash.c_str()) : QString();
        db.insertEdlProgrammer(relDbPath, h1, h2, h3, msm, 0, 0, 0);
    }

    const std::string addMtkCfg = getOpt(argc, argv, "--add-mtk-config");
    if (!addMtkCfg.empty()) {
        std::vector<uint8_t> cfgBytes;
        if (!readFileBytes(addMtkCfg, cfgBytes)) {
            std::fprintf(stderr, "Error: cannot read '%s'\n", addMtkCfg.c_str());
            return 1;
        }
        uint16_t hwCode = static_cast<uint16_t>(
            std::strtoul(getOpt(argc, argv, "--hw-code", "0x0707").c_str(), nullptr, 0));
        db.insertMtkChipConfig(
            hwCode,
            QByteArray(reinterpret_cast<const char *>(cfgBytes.data()), static_cast<int>(cfgBytes.size())));
    }

    const std::string addMtkDa = getOpt(argc, argv, "--add-mtk-da");
    if (!addMtkDa.empty()) {
        std::vector<uint8_t> daBytes;
        if (!readFileBytes(addMtkDa, daBytes)) {
            std::fprintf(stderr, "Error: cannot read '%s'\n", addMtkDa.c_str());
            return 1;
        }
        uint16_t daCode = static_cast<uint16_t>(
            std::strtoul(getOpt(argc, argv, "--da-code", "0x0707").c_str(), nullptr, 0));
        db.insertMtkDownloadAgent(
            daCode, 0, 0, 0,
            QByteArray(reinterpret_cast<const char *>(daBytes.data()), static_cast<int>(daBytes.size())));
    }

    db.closeDatabase();
    std::printf("Repository ready at: %s (DB: %s)\n", repoDir.c_str(), dbPathU8.c_str());
    return 0;
}

struct SDetectedUsbDevice {
    std::string soc;
    std::string port;
    std::string friendlyName;
    std::string hardwareId;
};

bool detectConnectedUsbSocAndPort(SDetectedUsbDevice &outDev) {
#if defined(_WIN32)
    HDEVINFO hDevInfo = SetupDiGetClassDevsW(nullptr, L"USB", nullptr,
                                             DIGCF_PRESENT | DIGCF_ALLCLASSES);
    if (hDevInfo == INVALID_HANDLE_VALUE) {
        return false;
    }
    SP_DEVINFO_DATA devData = {};
    devData.cbSize = sizeof(devData);
    bool found = false;
    for (DWORD idx = 0; SetupDiEnumDeviceInfo(hDevInfo, idx, &devData); ++idx) {
        wchar_t hwIdBuf[1024] = {};
        wchar_t friendlyBuf[512] = {};
        SetupDiGetDeviceRegistryPropertyW(hDevInfo, &devData, SPDRP_HARDWAREID, nullptr,
                                          reinterpret_cast<PBYTE>(hwIdBuf), sizeof(hwIdBuf) - 2, nullptr);
        SetupDiGetDeviceRegistryPropertyW(hDevInfo, &devData, SPDRP_FRIENDLYNAME, nullptr,
                                          reinterpret_cast<PBYTE>(friendlyBuf), sizeof(friendlyBuf) - 2, nullptr);
        auto wideToUtf8 = [](const wchar_t *wstr) -> std::string {
            if (!wstr || wstr[0] == L'\0') return std::string();
            int len = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
            if (len <= 1) return std::string();
            std::string out(static_cast<size_t>(len - 1), '\0');
            WideCharToMultiByte(CP_UTF8, 0, wstr, -1, &out[0], len, nullptr, nullptr);
            return out;
        };
        std::string hwId = wideToUtf8(hwIdBuf);
        std::string friendly = wideToUtf8(friendlyBuf);
        std::string hwUpper = hwId;
        for (char &c : hwUpper) {
            if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        }

        std::string matchedSoc;
        if (hwUpper.find("VID_0E8D") != std::string::npos) {
            matchedSoc = "mtk";
        } else if (hwUpper.find("VID_05C6") != std::string::npos &&
                   hwUpper.find("PID_9008") != std::string::npos) {
            matchedSoc = "edl";
        } else if (hwUpper.find("VID_1782") != std::string::npos) {
            matchedSoc = "spd";
        } else if (hwUpper.find("VID_04E8") != std::string::npos &&
                   (hwUpper.find("PID_685D") != std::string::npos || friendly.find("Modem") != std::string::npos)) {
            matchedSoc = "exn";
        } else if (hwUpper.find("VID_12D1") != std::string::npos) {
            matchedSoc = "kirin";
        }

        if (!matchedSoc.empty()) {
            outDev.soc = matchedSoc;
            outDev.friendlyName = friendly;
            outDev.hardwareId = hwId;
            /* Extract `(COMx)` from FriendlyName if present */
            size_t comPos = friendly.find("(COM");
            if (comPos != std::string::npos) {
                size_t endPos = friendly.find(')', comPos + 1);
                if (endPos != std::string::npos && endPos > comPos + 1) {
                    outDev.port = friendly.substr(comPos + 1, endPos - comPos - 1);
                }
            }
            if (outDev.port.empty()) {
                outDev.port = (matchedSoc == "mtk") ? "mtkclient" : "0";
            }
            found = true;
            break;
        }
    }
    SetupDiDestroyDeviceInfoList(hDevInfo);
    return found;
#else
    (void)outDev;
    return false;
#endif
}

/* 9. acquire-device: load SoC plugin via package repository & export device bundle */
int cmdAcquireDevice(int argc, char **argv) {
    std::string soc = getOpt(argc, argv, "--soc", "auto");
    const std::string repoDir = getOpt(argc, argv, "--repo");
    std::string port = getOptAlias(argc, argv, "--port", "--device", "");
    const std::string outDir = getOptAlias(argc, argv, "--out-dir", "--out", "");
    const std::string waitSecOpt = getOpt(argc, argv, "--wait-sec", "120");
    const bool noWait = hasFlag(argc, argv, "--no-wait");
    const bool noBeep = hasFlag(argc, argv, "--no-beep");
    const bool dumpUserdata = hasFlag(argc, argv, "--dump-userdata");
    const bool surgicalKeys = hasFlag(argc, argv, "--surgical-keys");
    const bool freshClear = hasFlag(argc, argv, "--fresh") || hasFlag(argc, argv, "--clear");
    const bool dryRun = hasFlag(argc, argv, "--dry-run");

    if (repoDir.empty() || outDir.empty()) {
        std::fprintf(stderr, "Error: --repo <dir> and --out-dir <bundle_dir> are required.\n");
        return 1;
    }

    /* Loader prefers `<repo>/<pkg>/plugins/*.dll` over the build output; re-sync from the
     * current build so a stale repo copy can never shadow freshly compiled plugin DLLs. */
    syncBuiltPluginDllsToRepo(std::filesystem::u8path(repoDir));

    if (dumpUserdata) {
#if defined(_WIN32)
        _putenv_s("QUNLOCKING_MTK_DUMP_USERDATA", "1");
        _putenv_s("QUNLOCKING_MTK_SURGICAL_KEYS", "0");
#else
        setenv("QUNLOCKING_MTK_DUMP_USERDATA", "1", 1);
        setenv("QUNLOCKING_MTK_SURGICAL_KEYS", "0", 1);
#endif
    } else if (surgicalKeys) {
#if defined(_WIN32)
        _putenv_s("QUNLOCKING_MTK_DUMP_USERDATA", "0");
        _putenv_s("QUNLOCKING_MTK_SURGICAL_KEYS", "1");
#else
        setenv("QUNLOCKING_MTK_DUMP_USERDATA", "0", 1);
        setenv("QUNLOCKING_MTK_SURGICAL_KEYS", "1", 1);
#endif
        std::printf("[SURGICAL-KEYS] Sparse forensic key-tree extraction enabled (~15s instead of full userdata dump).\n");
    }

    if (freshClear) {
#if defined(_WIN32)
        _putenv_s("QUNLOCKING_MTK_FRESH", "1");
#else
        setenv("QUNLOCKING_MTK_FRESH", "1", 1);
#endif
        std::printf("[FRESH] Sẽ xóa toàn bộ artifact cũ trong \"%s\" (giữ lại readonly_audit.log) "
                    "và đọc lại TRỌN BỘ phân vùng từ đầu trong 1 phiên BROM duy nhất.\n",
                    outDir.c_str());
    }

    if (dryRun) {
#if defined(_WIN32)
        _putenv_s("QUNLOCKING_DRY_RUN", "1");
#else
        setenv("QUNLOCKING_DRY_RUN", "1", 1);
#endif
        std::printf("[READ-ONLY GUARD] Dry-run enabled: NO USB write or hardware command will execute.\n");
    }

    auto notifyDeviceGrabbed = [&](const SDetectedUsbDevice &dev) {
#if defined(_WIN32)
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO csbi = {};
        const bool hasConsoleAttr = (hConsole != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hConsole, &csbi));

        if (!dryRun) {
            /* 1. Flash taskbar button orange even when window is behind other apps */
            HWND hwndConsole = GetConsoleWindow();
            if (hwndConsole) {
                FLASHWINFO fwi = {};
                fwi.cbSize = sizeof(fwi);
                fwi.hwnd = hwndConsole;
                fwi.dwFlags = FLASHW_ALL;
                fwi.uCount = 5;
                fwi.dwTimeout = 100;
                FlashWindowEx(&fwi);
            }

            /* 2. Spawn detached non-blocking Topmost visual popup (auto-closes after 4s via MessageBoxTimeoutW)
             *    so users without speakers/headphones immediately see a bright popup in the center of the screen! */
            if (!noBeep) {
                std::string devLabel = dev.friendlyName.empty() ? dev.hardwareId : dev.friendlyName;
                std::thread([devLabel]() {
                    using MsgBoxTimeoutWFn = int (WINAPI *)(HWND, LPCWSTR, LPCWSTR, UINT, WORD, DWORD);
                    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
                    auto fnTimeout = hUser32
                        ? reinterpret_cast<MsgBoxTimeoutWFn>(GetProcAddress(hUser32, "MessageBoxTimeoutW"))
                        : nullptr;
                    const wchar_t *kMsg =
                        L"DA NHAN CONG USB THIET BI!\n\n"
                        L">>> THA NGAY PHIM VOL+ / VOL- TREN DIEN THOAI! <<<\n\n"
                        L"(Cua so nay tu dong tat sau 4 giay - qua trinh doc dang chay...)";
                    const wchar_t *kTitle = L"QUNLOCKING - THA PHIM NGAY (RELEASE BUTTONS NOW)";
                    if (fnTimeout) {
                        fnTimeout(nullptr, kMsg, kTitle,
                                  MB_OK | MB_ICONINFORMATION | MB_TOPMOST | MB_SETFOREGROUND,
                                  0, 4000);
                    }
                }).detach();

                Beep(1200, 80);
            }
        }

        /* 3. High-contrast Bright Green banner inside Console window */
        if (hasConsoleAttr) {
            SetConsoleTextAttribute(hConsole,
                                    BACKGROUND_GREEN | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        }
#endif
        std::printf("\n########################################################################\n");
        std::printf("  [DETECTED] %-57s  \n",
                    (dev.friendlyName.empty() ? dev.hardwareId : dev.friendlyName).c_str());
        std::printf("  >>> DA BAT DUOC CONG USB! THA PHIM NGAY (RELEASE BUTTONS NOW)! <<<    \n");
        std::printf("########################################################################\n");
#if defined(_WIN32)
        if (hasConsoleAttr) {
            SetConsoleTextAttribute(hConsole, csbi.wAttributes);
        }
#endif
        std::printf("\n");
        std::fflush(stdout);
    };

    const bool isSyntheticPort = !port.empty() &&
        (port.rfind("mock", 0) == 0 || port.rfind("bundle:", 0) == 0);

    int maxWaitSec = std::atoi(waitSecOpt.c_str());
    if (maxWaitSec <= 0) maxWaitSec = 120;
    const uint32_t connectTimeoutMs = static_cast<uint32_t>(maxWaitSec) * 1000U;

    /* Check if a target USB device is ALREADY attached right now before waiting */
    SDetectedUsbDevice initialDev;
    const bool alreadyAttached = (!isSyntheticPort && detectConnectedUsbSocAndPort(initialDev));
    const std::string defaultMtkPort = "native";

    bool useParallelMtkPreWarm = false;
    if (soc == "auto") {
        if (isSyntheticPort || port.rfind("native", 0) == 0) {
            soc = "mtk";
        } else if (dryRun) {
            if (alreadyAttached) {
                soc = initialDev.soc;
                if (port.empty() || port == "auto") {
                    port = (soc == "mtk") ? defaultMtkPort : initialDev.port;
                }
            } else {
                soc = "mtk";
                if (port.empty() || port == "auto") port = defaultMtkPort;
                std::printf("[DRY-RUN] No USB device attached; previewing default MediaTek read-only acquisition plan.\n");
            }
        } else if (alreadyAttached) {
            /* Persistent port (e.g. Qualcomm 9008, Exynos Odin, Unisoc FDL, or already-held BROM) */
            soc = initialDev.soc;
            if (port.empty() || port == "auto") {
                port = (soc == "mtk") ? defaultMtkPort : initialDev.port;
            }
            notifyDeviceGrabbed(initialDev);
        } else if (!noWait) {
            soc = "mtk";
            if (port.empty() || port == "auto") {
                port = defaultMtkPort;
            }
            useParallelMtkPreWarm = true;
        } else {
            std::fprintf(stderr, "Error: No connected BROM/EDL/FDL/Odin/Kirin USB device detected.\n");
            return 1;
        }
    } else if (soc == "mtk" && !dryRun && !noWait && !isSyntheticPort &&
               (port.empty() || port == "auto" || port.rfind("native", 0) == 0)) {
        if (alreadyAttached && initialDev.soc == "mtk") {
            notifyDeviceGrabbed(initialDev);
        } else {
            useParallelMtkPreWarm = true;
        }
        if (port.empty() || port == "auto") {
            port = defaultMtkPort;
        }
    } else if (!dryRun && !noWait && !isSyntheticPort && (port.empty() || port == "auto")) {
        /* Non-MTK explicit `--soc edl|spd|exn|kirin`: ports stay open persistently once entered */
        SDetectedUsbDevice usbDev = initialDev;
        if (usbDev.soc != soc) {
            usbDev = SDetectedUsbDevice{};
            std::printf("[AUTO-WAIT] Dang canh cong USB cho --soc %s (%d giay) — Cam cap thiet bi ngay bay gio...\n",
                        soc.c_str(), maxWaitSec);
            std::fflush(stdout);
            const int totalPolls = (maxWaitSec * 1000) / 120;
            for (int poll = 0; poll < totalPolls; ++poll) {
                if (detectConnectedUsbSocAndPort(usbDev) && usbDev.soc == soc) {
                    break;
                }
#if defined(_WIN32)
                Sleep(120);
#endif
            }
        }
        if (!usbDev.soc.empty()) {
            if (port.empty() || port == "auto") {
                port = usbDev.port;
            }
            notifyDeviceGrabbed(usbDev);
        }
    }
    if (port.empty() || port == "auto") {
        port = (soc == "mtk") ? defaultMtkPort : "0";
    }

    const std::string daFileOpt = getOpt(argc, argv, "--da");
    const std::string preloaderOpt = getOpt(argc, argv, "--preloader");
    const std::string authFileOpt = getOpt(argc, argv, "--auth");
    const std::string certFileOpt = getOpt(argc, argv, "--cert");
    const std::string slaKeyOpt = getOpt(argc, argv, "--sla-key");
#if defined(_WIN32)
    if (!daFileOpt.empty()) _putenv_s("QUNLOCKING_MTK_DA_FILE", daFileOpt.c_str());
    if (!preloaderOpt.empty()) _putenv_s("QUNLOCKING_MTK_PRELOADER_FILE", preloaderOpt.c_str());
    if (!authFileOpt.empty()) _putenv_s("QUNLOCKING_MTK_AUTH_FILE", authFileOpt.c_str());
    if (!certFileOpt.empty()) _putenv_s("QUNLOCKING_MTK_CERT_FILE", certFileOpt.c_str());
    if (!slaKeyOpt.empty()) _putenv_s("QUNLOCKING_MTK_SLA_KEY", slaKeyOpt.c_str());
#else
    if (!daFileOpt.empty()) setenv("QUNLOCKING_MTK_DA_FILE", daFileOpt.c_str(), 1);
    if (!preloaderOpt.empty()) setenv("QUNLOCKING_MTK_PRELOADER_FILE", preloaderOpt.c_str(), 1);
    if (!authFileOpt.empty()) setenv("QUNLOCKING_MTK_AUTH_FILE", authFileOpt.c_str(), 1);
    if (!certFileOpt.empty()) setenv("QUNLOCKING_MTK_CERT_FILE", certFileOpt.c_str(), 1);
    if (!slaKeyOpt.empty()) setenv("QUNLOCKING_MTK_SLA_KEY", slaKeyOpt.c_str(), 1);
#endif

    auto repo = std::make_shared<qunlocking::CHostDirPackageRepository>(
        QString::fromUtf8(repoDir.c_str()));
    auto pkgDb = std::make_shared<qunlocking::CUnlockingPackageDb>(repo);
    pkgDb->openDatabase();

    std::error_code ec;
    std::filesystem::path bundleP = std::filesystem::absolute(std::filesystem::u8path(outDir), ec);
    if (bundleP.empty()) {
        bundleP = std::filesystem::u8path(outDir);
    }
    std::filesystem::create_directories(bundleP, ec);

    if (soc == "mtk") {
        /* Point `MtkPlugin` directly at `bundleP` (e.g. on `F:\`) so `--dump-userdata` (~110 GB)
         * writes straight to `bundleP\userdata.img` instead of `C:\Users\...\Temp`! */
#if defined(_WIN32)
        _putenv_s("QUNLOCKING_MTK_OUT_DIR", bundleP.u8string().c_str());
#else
        setenv("QUNLOCKING_MTK_OUT_DIR", bundleP.u8string().c_str(), 1);
#endif
        qunlocking::CMtkSource mtk(pkgDb, nullptr);
        std::atomic<bool> stopUsbWatcher{false};
        std::thread usbWatcherThread;
        if (useParallelMtkPreWarm) {
            std::printf("[PRE-WARM] Dang khoi dong san listener USB/VCOM truoc khi cam cap (%d giay)...\n",
                        maxWaitSec);
            std::printf("  -> Cho dong '[READ-ONLY GUARD OK] Pre-warmed...' hien ra, sau do TAT NGUON va CAM CAP!\n");
            std::fflush(stdout);
            usbWatcherThread = std::thread([&]() {
                SDetectedUsbDevice seenDev;
                while (!stopUsbWatcher.load()) {
                    if (detectConnectedUsbSocAndPort(seenDev)) {
                        notifyDeviceGrabbed(seenDev);
                        break;
                    }
#if defined(_WIN32)
                    Sleep(60);
#endif
                }
            });
        }

        const bool connectedOk = mtk.connectDevice(QString::fromUtf8(port.c_str()), connectTimeoutMs);
        stopUsbWatcher.store(true);
        if (usbWatcherThread.joinable()) {
            usbWatcherThread.join();
        }

        if (!connectedOk) {
            std::fprintf(stderr, "Error: MTK connect failed (%s)\n",
                         qstrToStd(mtk.lastError()).c_str());
            return 1;
        }
        std::filesystem::path physOut = bundleP / "physical.img";
        auto res = mtk.extractPhysicalDump(
            QString::fromUtf8(physOut.u8string().c_str()));
        if (!res.success) {
            std::fprintf(stderr, "Error: MTK extraction failed (%s)\n",
                         qstrToStd(mtk.lastError()).c_str());
            return 1;
        }
        if (!res.cryptoEngineJson.isEmpty()) {
            /* Enrich `keys.json` with pre-derived hardware keys from `hwparam.json` (`kmkey`, `fdekey`, `rpmbkey`, ...)
             * so offline `unlock-fbe` has immediate access to SEJ/DXCC hardware keys! */
            QByteArray finalJson = res.cryptoEngineJson;
            std::filesystem::path hwP = bundleP / "hwparam.json";
            if (!std::filesystem::is_regular_file(hwP, ec)) {
                std::filesystem::path cwdHwP = std::filesystem::current_path(ec) / "hwparam.json";
                if (std::filesystem::is_regular_file(cwdHwP, ec)) {
                    std::filesystem::copy_file(cwdHwP, hwP, std::filesystem::copy_options::overwrite_existing, ec);
                }
            }
            std::vector<uint8_t> hwBytes;
            if (std::filesystem::is_regular_file(hwP, ec) && readFileBytes(hwP.u8string(), hwBytes)) {
                QJsonDocument kDoc = QJsonDocument::fromJson(finalJson);
                QJsonDocument hDoc = QJsonDocument::fromJson(
                    QByteArray(reinterpret_cast<const char *>(hwBytes.data()), static_cast<int>(hwBytes.size())));
                if (kDoc.isObject() && hDoc.isObject()) {
                    QJsonObject kObj = kDoc.object();
                    QJsonObject hObj = hDoc.object();
                    for (const char *fld : {"meid", "socid", "hwcode", "cid", "rpmbkey", "mirpmbkey", "fdekey", "kmkey", "provkey", "hrid", "mtee", "mtee3"}) {
                        QString v = hObj.value(fld).toString();
                        if (!v.isEmpty()) {
                            kObj.insert(QString::fromUtf8(fld), QJsonValue(v));
                        }
                    }
                    finalJson = QJsonDocument(kObj).toJson();
                }
            }
            writeFileBytes((bundleP / "keys.json").u8string(),
                           finalJson.constData(),
                           static_cast<size_t>(finalJson.size()));
        }
        std::printf("MTK bundle acquired (%llu bytes) -> %s\n",
                    static_cast<unsigned long long>(res.totalBytes), outDir.c_str());
        return 0;
    }

    if (soc == "spd" || soc == "unisoc") {
        qunlocking::CSpreadtrumSource spd(pkgDb, nullptr);
        int comNum = 0;
        if (port.size() > 3 && (port.rfind("COM", 0) == 0 || port.rfind("com", 0) == 0)) {
            comNum = std::atoi(port.c_str() + 3);
        }
        qunlocking::SSpreadtrumFdlConfig cfg;
        cfg.fdl1Data = QByteArray("FDL1_STAGE", 10);
        cfg.fdl2Data = QByteArray("FDL2_STAGE", 10);
        if (!spd.connectBootloader(comNum, cfg)) {
            std::fprintf(stderr, "Error: SPD connect failed (%s)\n",
                         qstrToStd(spd.lastError()).c_str());
            return 1;
        }
        auto res = spd.extractPhysicalPartitions(QString::fromUtf8(outDir.c_str()));
        if (!res.success) {
            std::fprintf(stderr, "Error: SPD extraction failed (%s)\n",
                         qstrToStd(spd.lastError()).c_str());
            return 1;
        }
        if (!res.cryptoEngineJson.isEmpty()) {
            /* Enrich `keys.json` with pre-derived hardware keys from `hwparam.json` (`kmkey`, `fdekey`, `rpmbkey`, ...)
             * so offline `unlock-fbe` has immediate access to SEJ/DXCC hardware keys! */
            QByteArray finalJson = res.cryptoEngineJson;
            std::filesystem::path hwP = bundleP / "hwparam.json";
            if (!std::filesystem::is_regular_file(hwP, ec)) {
                std::filesystem::path cwdHwP = std::filesystem::current_path(ec) / "hwparam.json";
                if (std::filesystem::is_regular_file(cwdHwP, ec)) {
                    std::filesystem::copy_file(cwdHwP, hwP, std::filesystem::copy_options::overwrite_existing, ec);
                }
            }
            std::vector<uint8_t> hwBytes;
            if (std::filesystem::is_regular_file(hwP, ec) && readFileBytes(hwP.u8string(), hwBytes)) {
                QJsonDocument kDoc = QJsonDocument::fromJson(finalJson);
                QJsonDocument hDoc = QJsonDocument::fromJson(
                    QByteArray(reinterpret_cast<const char *>(hwBytes.data()), static_cast<int>(hwBytes.size())));
                if (kDoc.isObject() && hDoc.isObject()) {
                    QJsonObject kObj = kDoc.object();
                    QJsonObject hObj = hDoc.object();
                    for (const char *fld : {"meid", "socid", "hwcode", "cid", "rpmbkey", "mirpmbkey", "fdekey", "kmkey", "provkey", "hrid", "mtee", "mtee3"}) {
                        QString v = hObj.value(fld).toString();
                        if (!v.isEmpty()) {
                            kObj.insert(QString::fromUtf8(fld), QJsonValue(v));
                        }
                    }
                    finalJson = QJsonDocument(kObj).toJson();
                }
            }
            writeFileBytes((bundleP / "keys.json").u8string(),
                           finalJson.constData(),
                           static_cast<size_t>(finalJson.size()));
        }
        std::printf("SPD bundle acquired (%llu bytes) -> %s\n",
                    static_cast<unsigned long long>(res.totalBytes), outDir.c_str());
        return 0;
    }

    if (soc == "exn" || soc == "exynos") {
        qunlocking::CExynosSource exn(pkgDb, nullptr);
        int comNum = 0;
        if (port.size() > 3 && (port.rfind("COM", 0) == 0 || port.rfind("com", 0) == 0)) {
            comNum = std::atoi(port.c_str() + 3);
        }
        if (!exn.connectOdinDevice(comNum, -1)) {
            std::fprintf(stderr, "Error: Exynos Odin connect failed (%s)\n",
                         qstrToStd(exn.lastError()).c_str());
            return 1;
        }
        exn.disconnectOdinDevice();
        std::printf("Exynos Odin session verified -> %s\n", outDir.c_str());
        return 0;
    }

    if (soc == "edl") {
        qunlocking::CEdlSource edl(pkgDb);
        uint16_t portIdx = static_cast<uint16_t>(std::strtoul(port.c_str(), nullptr, 0));
        if (!edl.connectAndLoadProgrammer(portIdx)) {
            std::fprintf(stderr, "Error: EDL connect failed (%s)\n",
                         qstrToStd(edl.lastError()).c_str());
            return 1;
        }
        std::filesystem::path physOut = bundleP / "physical.img";
        auto res = edl.downloadPhysicalDump(QString::fromUtf8(physOut.u8string().c_str()));
        if (!res.success) {
            std::fprintf(stderr, "Error: EDL dump failed (%s)\n",
                         qstrToStd(edl.lastError()).c_str());
            return 1;
        }
        std::printf("EDL dump acquired (%llu bytes) -> %s\n",
                    static_cast<unsigned long long>(res.totalBytes), outDir.c_str());
        return 0;
    }

    std::fprintf(stderr, "Error: unsupported --soc '%s'\n", soc.c_str());
    return 1;
}

/* 10. unlock-fbe: unwrap 4-tier FBE keys from bundle & mount encrypted userdata */
int cmdUnlockFbe(int argc, char **argv) {
    const std::string bundleDir   = getOpt(argc, argv, "--bundle");
    const std::string userdataOpt = getOpt(argc, argv, "--userdata");
    const std::string metadataOpt = getOpt(argc, argv, "--metadata");
    const std::string passcodeOpt = getOptAlias(argc, argv, "--password", "--passcode", "");
    const std::string pinLenOpt   = getOpt(argc, argv, "--pin-len");
    const std::string maskOpt     = getOpt(argc, argv, "--mask");
    const std::string wordlistOpt = getOpt(argc, argv, "--wordlist");
    const std::string threadsOpt  = getOpt(argc, argv, "--threads");
    const std::string outKeysOpt  = getOpt(argc, argv, "--out-keys");
    const bool usePattern         = hasFlag(argc, argv, "--pattern");
    const bool traceStubs         = hasFlag(argc, argv, "--trace-stubs");
    const std::string lsPath      = getOpt(argc, argv, "--ls", "/");
    const std::string catPath     = getOpt(argc, argv, "--cat");

    if (bundleDir.empty() && userdataOpt.empty()) {
        std::fprintf(stderr, "Error: --bundle <dir> or --userdata <path> is required.\n");
        return 1;
    }

    if (traceStubs) {
        qunlocking_set_stub_tracing(true, true);
    }

    std::filesystem::path bRoot = bundleDir.empty()
        ? std::filesystem::u8path(userdataOpt).parent_path()
        : std::filesystem::u8path(bundleDir);

    std::error_code ec;
    qunlocking::CHostReeFilesystemBridge bridge(bRoot.u8string());

    /* Multi-partition GPT physical.img fallback when separate metadata.img / userdata.img are not used */
    auto gptImg = std::make_unique<qunlocking::CPhysicalImageSource>();
    bool hasGptImg = false;
    std::filesystem::path physImgPath = bRoot / "physical.img";
    if (std::filesystem::is_regular_file(physImgPath, ec)) {
        hasGptImg = gptImg->openImageFile(QString::fromUtf8(physImgPath.u8string().c_str()));
    }

    auto metaImg = std::make_unique<qunlocking::CPhysicalImageSource>();
    auto isValidFsHeader = [](const std::filesystem::path &p) -> bool {
        std::ifstream ifs(p, std::ios::binary);
        if (!ifs.is_open()) return false;
        std::vector<uint8_t> hdr(4096, 0);
        ifs.read(reinterpret_cast<char *>(hdr.data()), static_cast<std::streamsize>(hdr.size()));
        if (ifs.gcount() < 0x440) return false;
        uint16_t ext4Magic = 0;
        uint32_t f2fsMagic = 0;
        std::memcpy(&ext4Magic, hdr.data() + 0x438, 2);
        std::memcpy(&f2fsMagic, hdr.data() + 0x400, 4);
        if (ext4Magic == 0xEF53U || f2fsMagic == 0xF2F52010U) return true;
        for (uint8_t b : hdr) {
            if (b != 0) return true;
        }
        return false;
    };
    std::filesystem::path metaImgPath = !metadataOpt.empty()
        ? std::filesystem::u8path(metadataOpt)
        : (bRoot / "metadata.img");
    /* On MediaTek MIUI devices (e.g. Redmi Note 9), `metadata.img` is an all-zero placeholder
     * while `md_udc.img` holds the real Ext4 `/metadata` filesystem (`/vold`, `/password_slots`)! */
    if (metadataOpt.empty() &&
        (!std::filesystem::is_regular_file(metaImgPath, ec) || !isValidFsHeader(metaImgPath))) {
        std::filesystem::path mdUdc = bRoot / "md_udc.img";
        if (std::filesystem::is_regular_file(mdUdc, ec) && isValidFsHeader(mdUdc)) {
            metaImgPath = mdUdc;
        }
    }
    if (std::filesystem::is_regular_file(metaImgPath, ec)) {
        if (metaImg->openImageFile(QString::fromUtf8(metaImgPath.u8string().c_str()))) {
            bridge.attachPhysicalMount("/metadata", metaImg.get());
        }
    } else if (hasGptImg) {
        if (gptImg->findPartition(QString("metadata")) != nullptr) {
            bridge.attachPhysicalMount("/metadata", gptImg.get(), "metadata");
        } else if (gptImg->findPartition(QString("md_udc")) != nullptr) {
            bridge.attachPhysicalMount("/metadata", gptImg.get(), "md_udc");
        }
    }

    auto userImg = std::make_unique<qunlocking::CPhysicalImageSource>();
    qunlocking::CPhysicalImageSource *activeUserFs = nullptr;
    QString activeUserPartName;
    std::filesystem::path userImgPath = !userdataOpt.empty()
        ? std::filesystem::u8path(userdataOpt)
        : (bRoot / "userdata.img");
    bool hasUserImg = false;
    if (std::filesystem::is_regular_file(userImgPath, ec)) {
        hasUserImg = userImg->openImageFile(QString::fromUtf8(userImgPath.u8string().c_str()));
        if (hasUserImg) {
            activeUserFs = userImg.get();
            if (hasGptImg) {
                if (auto *udPart = gptImg->findPartition(QString("userdata"))) {
                    activeUserFs->setPartitionStartLba(udPart->byteOffset / 512ULL);
                }
            }
            bridge.attachPhysicalMount("/data", activeUserFs);
        }
    } else if (hasGptImg && gptImg->findPartition(QString("userdata")) != nullptr) {
        hasUserImg = true;
        activeUserFs = gptImg.get();
        activeUserPartName = QString("userdata");
        bridge.attachPhysicalMount("/data", activeUserFs, "userdata");
    }

    /* Activate REE filesystem bridge BEFORE constructing hardware TEE so trustlet loaders can read files */
    qunlocking::CHostReeFilesystemBridge::setActiveBridge(&bridge);

    struct OpsDummy {
        const void *vft;
        uint64_t    pad[6];
    } opsInstance = { c_CAndroidDecryptOperations_vftable_ptr, {0} };

    void   *teeSessionHandle = nullptr;
    void   *realOpsInstance  = nullptr;
    int32_t detectedTeeType  = -1;
    bool    realTeeInitOk    = false;

    std::filesystem::path keysJsonPath = bRoot / "keys.json";
    std::vector<uint8_t> keysJsonBytes;
    if (std::filesystem::is_regular_file(keysJsonPath, ec) &&
        readFileBytes(keysJsonPath.u8string(), keysJsonBytes) &&
        !keysJsonBytes.empty()) {
        /* If rpmb.bin is present alongside keys.json and rpmb hex isn't embedded yet, enrich in-memory JSON */
        QJsonDocument kDoc = QJsonDocument::fromJson(
            QByteArray(reinterpret_cast<const char *>(keysJsonBytes.data()),
                       static_cast<int>(keysJsonBytes.size())));
        if (kDoc.isObject()) {
            QJsonObject kObj = kDoc.object();
            bool modifiedJson = false;
            std::vector<uint8_t> rpmbRaw;
            if (!kObj.contains("rpmb") &&
                std::filesystem::is_regular_file(bRoot / "rpmb.bin", ec) &&
                readFileBytes((bRoot / "rpmb.bin").u8string(), rpmbRaw) && !rpmbRaw.empty()) {
                QByteArray rpmbBa(reinterpret_cast<const char *>(rpmbRaw.data()),
                                  static_cast<int>(rpmbRaw.size()));
                kObj.insert(QString("rpmb"), QJsonValue(QString::fromUtf8(rpmbBa.toHex())));
                modifiedJson = true;
            }
            /* Map flat hardware keys (`meid`, `fdekey`, `kmkey`, `rpmbkey`) into `crypto_engine`
             * cache entries (`01000000` = algoId 1 MEID/HUID, `02000000` = algoId 2 FDE/KM,
             * `03000000` = algoId 3 RPMB) expected by `CPhysicalCryptoEngine::deriveHardwareKey`! */
            QJsonObject ceMap = kObj.value("crypto_engine").toObject();
            auto ensureCeKey = [&](const char *cacheHexKey, const char *flatField) {
                QString val = kObj.value(flatField).toString();
                if (!val.isEmpty() && !ceMap.contains(cacheHexKey)) {
                    ceMap.insert(QString::fromUtf8(cacheHexKey), QJsonValue(val));
                    modifiedJson = true;
                }
            };
            ensureCeKey("01000000", "meid");
            ensureCeKey("02000000", "fdekey");
            ensureCeKey("03000000", "rpmbkey");
            if (modifiedJson) {
                kObj.insert(QString("crypto_engine"), QJsonValue(ceMap));
                if (!kObj.contains("version")) {
                    kObj.insert(QString("version"), QJsonValue(1));
                }
                QByteArray updated = QJsonDocument(kObj).toJson();
                keysJsonBytes.assign(reinterpret_cast<const uint8_t *>(updated.constData()),
                                     reinterpret_cast<const uint8_t *>(updated.constData()) + updated.size());
            }
        }
        realOpsInstance = qunlocking_create_tee_ops_from_json(
            reinterpret_cast<const char *>(keysJsonBytes.data()),
            keysJsonBytes.size(),
            &detectedTeeType,
            &realTeeInitOk,
            &teeSessionHandle);
    }

    void *activeOps = (realOpsInstance && realTeeInitOk)
                          ? realOpsInstance
                          : static_cast<void *>(&opsInstance);
    void *opsPair[2] = { activeOps, nullptr };

    MsvcStdString emptySecret;
    qunlocking_abi::msvcStrConstruct(&emptySecret, "", 0);

    auto initVold6 = [](androidDecrypt::support::VoldKey6 &k) {
        qunlocking_abi::msvcStrInitEmpty(&k.version);
        qunlocking_abi::msvcStrInitEmpty(&k.secdiscardable);
        qunlocking_abi::msvcStrInitEmpty(&k.stretching);
        qunlocking_abi::msvcStrInitEmpty(&k.salt);
        qunlocking_abi::msvcStrInitEmpty(&k.encryptedKey);
        qunlocking_abi::msvcStrInitEmpty(&k.keymasterKeyBlob);
    };

    /* Tier 1: Metadata key (optional on devices without metadata encryption) */
    MsvcStdString metaKeyDir;
    qunlocking_abi::msvcStrConstruct(&metaKeyDir, "/metadata/vold/metadata_encryption/key", 38);
    androidDecrypt::support::VoldKey6 metaEntry{};
    initVold6(metaEntry);
    MsvcStdString metaRawKey;
    qunlocking_abi::msvcStrInitEmpty(&metaRawKey);
    if (androidDecrypt::support::retrieveMetadataEncryptionKey(
            opsPair,
            reinterpret_cast<androidDecrypt::support::VoldEncryptedKeyEntry *>(&metaEntry),
            &metaKeyDir, 0) != 0) {
        androidDecrypt::support::decryptVoldUserKey(
            opsPair, &metaRawKey,
            reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(&metaEntry),
            &emptySecret, &emptySecret);
    }
    FUN_1403ea9f0(reinterpret_cast<long long *>(&metaEntry));
    qunlocking_abi::msvcStrTidy(&metaKeyDir);

    /* Tier 2: Global DE key */
    MsvcStdString globalDeDir;
    qunlocking_abi::msvcStrConstruct(&globalDeDir, "/data/unencrypted/key", 21);
    androidDecrypt::support::VoldKey6 globalDeEntry{};
    initVold6(globalDeEntry);
    MsvcStdString globalDeRawKey;
    qunlocking_abi::msvcStrInitEmpty(&globalDeRawKey);
    if (androidDecrypt::support::initializeGlobalDeKey(
            opsPair,
            reinterpret_cast<androidDecrypt::support::VoldEncryptedKeyEntry *>(&globalDeEntry),
            &globalDeDir, 0)) {
        androidDecrypt::support::decryptVoldUserKey(
            opsPair, &globalDeRawKey,
            reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(&globalDeEntry),
            &emptySecret, &emptySecret);
        std::printf("[FBE-TIER2] Global DE key unwrap: %s (%llu bytes, teeType=%d, teeHwInit=%s)\n",
                    (globalDeRawKey.size == 64) ? "OK" : "FAILED",
                    static_cast<unsigned long long>(globalDeRawKey.size),
                    static_cast<int>(detectedTeeType),
                    realTeeInitOk ? "true" : "false");
        std::fflush(stdout);
        if (hasUserImg && activeUserFs && globalDeRawKey.size == 64) {
            /* Install Global DE key with BOTH v2 identifier and v1 8-byte descriptor from `/data/unencrypted/ref`! */
            std::string refBytes;
            QByteArray v1Desc;
            if (bridge.readFileBytes("/data/unencrypted/ref", &refBytes) && refBytes.size() == 8) {
                v1Desc = QByteArray(refBytes.data(), 8);
            }
            activeUserFs->addFbeRawMasterKey(
                QByteArray(qunlocking_abi::msvcStrData(&globalDeRawKey), 64),
                v1Desc);
            activeUserFs->initAndroidDecrypt();
        }
    } else {
        std::printf("[FBE-TIER2] initializeGlobalDeKey('/data/unencrypted/key') failed.\n");
    }
    FUN_1403ea9f0(reinterpret_cast<long long *>(&globalDeEntry));
    qunlocking_abi::msvcStrTidy(&globalDeDir);

    /* Tier 3: User 0 DE keys */
    MsvcStdString userKeysDir;
    qunlocking_abi::msvcStrConstruct(&userKeysDir, "/data/misc/vold/user_keys", 25);
    androidDecrypt::support::VoldKeyVec deVec = { nullptr, nullptr, nullptr };
    MsvcStdString user0DeRawKey;
    qunlocking_abi::msvcStrInitEmpty(&user0DeRawKey);
    if (androidDecrypt::support::initUser0DeKeys(
            opsPair,
            reinterpret_cast<androidDecrypt::support::MsvcStdVectorVoldKey *>(&deVec),
            &userKeysDir, 0) && deVec.begin != deVec.end) {
        androidDecrypt::support::decryptVoldUserKey(
            opsPair, &user0DeRawKey,
            reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(deVec.begin),
            &emptySecret, &emptySecret);
        std::printf("[FBE-TIER3] User 0 DE key unwrap: %s (%llu bytes)\n",
                    (user0DeRawKey.size == 64) ? "OK" : "FAILED",
                    static_cast<unsigned long long>(user0DeRawKey.size));
        std::fflush(stdout);
        if (hasUserImg && activeUserFs && user0DeRawKey.size == 64) {
            activeUserFs->addFbeRawMasterKey(
                QByteArray(qunlocking_abi::msvcStrData(&user0DeRawKey), 64));
            activeUserFs->initAndroidDecrypt();
        }
    } else {
        std::printf("[FBE-TIER3] initUser0DeKeys('/data/misc/vold/user_keys') found 0 entries.\n");
    }
    if (deVec.begin) {
        for (auto *p = deVec.begin; p != deVec.end; ++p) {
            FUN_1403ea9f0(reinterpret_cast<long long *>(p));
        }
        qunlocking_abi::msvcFreeBytes(
            deVec.begin,
            static_cast<size_t>(reinterpret_cast<char *>(deVec.cap) - reinterpret_cast<char *>(deVec.begin)));
    }

    /* Tier 4: User 0 Synthetic Password & CE key */
    androidDecrypt::support::SpPwdLayout spData{};
    qunlocking_abi::msvcStrInitEmpty(&spData.handle);
    qunlocking_abi::msvcStrInitEmpty(&spData.str48);
    qunlocking_abi::msvcStrInitEmpty(&spData.tail);
    qunlocking_abi::msvcStrInitEmpty(&spData.secdiscardable);
    qunlocking_abi::msvcStrInitEmpty(&spData.strA);
    qunlocking_abi::msvcStrInitEmpty(&spData.strB);
    qunlocking_abi::msvcStrInitEmpty(&spData.strC);

    uint32_t uid0 = 0;
    androidDecrypt::support::loadUserPasswordData(
        opsPair,
        reinterpret_cast<androidDecrypt::support::SpPasswordData *>(&spData),
        0ULL, nullptr);
    std::printf("[FBE-TIER4] spblob: hasSynthetic=%u, spHandle=%016llx, version=%u, handle=%llu bytes\n",
                static_cast<unsigned>(spData.hasSynthetic),
                static_cast<unsigned long long>(spData.spHandle),
                static_cast<unsigned>(spData.version),
                static_cast<unsigned long long>(spData.handle.size));
    std::fflush(stdout);

    std::string resolvedSecret = passcodeOpt;
    const bool hasScheduleOpt = !pinLenOpt.empty() || !maskOpt.empty() || !wordlistOpt.empty() || usePattern;
    if (resolvedSecret.empty() && spData.hasSynthetic != 0 && hasScheduleOpt) {
        MsvcStdString innerIv, innerCt, innerTag;
        qunlocking_abi::msvcStrInitEmpty(&innerIv);
        qunlocking_abi::msvcStrInitEmpty(&innerCt);
        qunlocking_abi::msvcStrInitEmpty(&innerTag);

        const uint64_t outerOk = androidDecrypt::support::unwrapSpblobOuterLayer(
                opsPair,
                reinterpret_cast<const androidDecrypt::support::SpPasswordData *>(&spData),
                &uid0, &innerIv, &innerCt, &innerTag);
        std::printf("[FBE-TIER4] spblob outer unwrap: %s\n", outerOk != 0 ? "OK" : "FAILED");
        if (outerOk == 0) {
            auto ksFiles = bridge.listDirectoryEntries("/data/misc/keystore");
            std::printf("[FBE-TIER4] /data/misc/keystore (%zu entries):", ksFiles.size());
            for (const auto &f : ksFiles) std::printf(" %s", f.c_str());
            std::printf("\n");
            auto spFiles = bridge.listDirectoryEntries("/data/system_de/0/spblob");
            std::printf("[FBE-TIER4] /data/system_de/0/spblob (%zu entries):", spFiles.size());
            for (const auto &f : spFiles) std::printf(" %s", f.c_str());
            std::printf("\n");
        }
        std::fflush(stdout);
        if (outerOk != 0) {
            qunlocking::CPasswordScheduler sched;
            sched.setTargetName(QString("User 0 FBE"));
            if (!threadsOpt.empty()) {
                int th = std::atoi(threadsOpt.c_str());
                if (th >= 0) sched.setCpuThreadCount(static_cast<uint32_t>(th));
            }
            if (usePattern) {
                sched.addGenerator(std::make_shared<qunlocking::CGestureGenerator>(4, 9));
            }
            if (!maskOpt.empty()) {
                sched.addGenerator(std::make_shared<qunlocking::CPinGenerator>(
                    static_cast<int32_t>(maskOpt.size()), QString::fromUtf8(maskOpt.c_str())));
            }
            if (!pinLenOpt.empty()) {
                const size_t dash = pinLenOpt.find('-');
                if (dash != std::string::npos) {
                    int minL = std::atoi(pinLenOpt.substr(0, dash).c_str());
                    int maxL = std::atoi(pinLenOpt.substr(dash + 1).c_str());
                    if (minL < 1) minL = 4;
                    if (maxL < minL) maxL = minL;
                    for (int len = minL; len <= maxL; ++len) {
                        sched.addGenerator(std::make_shared<qunlocking::CPinGenerator>(len));
                    }
                } else {
                    std::istringstream csv(pinLenOpt);
                    std::string tokLen;
                    while (std::getline(csv, tokLen, ',')) {
                        int len = std::atoi(tokLen.c_str());
                        if (len > 0) {
                            sched.addGenerator(std::make_shared<qunlocking::CPinGenerator>(len));
                        }
                    }
                }
            }
            if (!wordlistOpt.empty()) {
                sched.addGenerator(std::make_shared<qunlocking::CDictionaryGenerator>(
                    QString::fromUtf8(wordlistOpt.c_str())));
            }

            const auto *scIn = reinterpret_cast<const androidDecrypt::support::ScryptInput *>(&spData.scryptN);
            const std::string innerIvStr(qunlocking_abi::msvcStrData(&innerIv), innerIv.size);
            const std::string innerCtStr(qunlocking_abi::msvcStrData(&innerCt), innerCt.size);
            const std::string innerTagStr(qunlocking_abi::msvcStrData(&innerTag), innerTag.size);
            const std::string secdisStr(qunlocking_abi::msvcStrData(&spData.secdiscardable), spData.secdiscardable.size);
            const std::string saltStr(qunlocking_abi::msvcStrData(&spData.str48), spData.str48.size);
            std::printf("[FBE-TIER4] spblob params: N=%lld r=%lld p=%lld salt=%zuB secdis=%zuB innerIv=%zuB innerCt=%zuB innerTag=%zuB\n",
                        static_cast<long long>(spData.scryptN),
                        static_cast<long long>(spData.scryptR),
                        static_cast<long long>(spData.scryptP),
                        saltStr.size(), secdisStr.size(),
                        innerIvStr.size(), innerCtStr.size(), innerTagStr.size());
            std::fflush(stdout);

            const std::string innerCtAndTag = innerCtStr + innerTagStr;
            struct GcmExpected {
                uint8_t       ok;
                uint8_t       pad[7];
                MsvcStdString plain;
                MsvcStdString err;
            };
            auto tryInnerGcm = [&](const uint8_t *tokData, size_t tokLen) -> bool {
                std::string combined(128 + tokLen + secdisStr.size(), '\0');
                std::memcpy(&combined[0], "application-id", 14);
                std::memcpy(&combined[128], tokData, tokLen);
                std::memcpy(&combined[128 + tokLen], secdisStr.data(), secdisStr.size());

                MsvcStdString combStr, hashStr, keyStr, ivMsvc, ctTagMsvc;
                qunlocking_abi::msvcStrConstruct(&combStr, combined.data(), combined.size());
                qunlocking_abi::msvcStrInitEmpty(&hashStr);
                FUN_1404873b0(&hashStr, &combStr);

                qunlocking_abi::msvcStrConstruct(&keyStr, qunlocking_abi::msvcStrData(&hashStr),
                                                 hashStr.size < 32 ? hashStr.size : 32);
                qunlocking_abi::msvcStrConstruct(&ivMsvc, innerIvStr.data(), innerIvStr.size());
                qunlocking_abi::msvcStrConstruct(&ctTagMsvc, innerCtAndTag.data(), innerCtAndTag.size());

                GcmExpected gcm{};
                qunlocking_abi::msvcStrInitEmpty(&gcm.plain);
                qunlocking_abi::msvcStrInitEmpty(&gcm.err);
                FUN_1404858f0(&gcm, 0, &keyStr, &ivMsvc, &ctTagMsvc);
                const bool ok = (gcm.ok != 0);

                qunlocking_abi::msvcStrTidy(&gcm.plain);
                qunlocking_abi::msvcStrTidy(&gcm.err);
                qunlocking_abi::msvcStrTidy(&ctTagMsvc);
                qunlocking_abi::msvcStrTidy(&ivMsvc);
                qunlocking_abi::msvcStrTidy(&keyStr);
                qunlocking_abi::msvcStrTidy(&hashStr);
                qunlocking_abi::msvcStrTidy(&combStr);
                return ok;
            };

            std::atomic<bool> matchedHexToken{false};
            std::atomic<uint64_t> testedCount{0};
            const auto tStart = std::chrono::steady_clock::now();
            const auto runRes = sched.run([&](const QString &cand) -> bool {
                QByteArray utf8 = cand.toUtf8();
                const uint64_t n = testedCount.fetch_add(1, std::memory_order_relaxed) + 1;
                if ((n % 5000ULL) == 0ULL) {
                    const double elapsed = std::chrono::duration<double>(
                        std::chrono::steady_clock::now() - tStart).count();
                    const double rate = elapsed > 0.001 ? (static_cast<double>(n) / elapsed) : 0.0;
                    std::printf("[FBE-TIER4] progress: tested=%llu (%.0f/s, current=%.*s)\n",
                                static_cast<unsigned long long>(n), rate,
                                static_cast<int>(utf8.size()), utf8.constData());
                    std::fflush(stdout);
                }
                MsvcStdString candStr, tok;
                qunlocking_abi::msvcStrConstruct(&candStr, utf8.constData(), static_cast<size_t>(utf8.size()));
                qunlocking_abi::msvcStrInitEmpty(&tok);
                androidDecrypt::support::deriveScryptOrDefaultKey(
                    opsPair, &tok, &candStr,
                    reinterpret_cast<const androidDecrypt::support::ScryptInput *>(scIn));
                bool ok = false;
                if (tok.size > 0) {
                    const auto *tokPtr = reinterpret_cast<const uint8_t *>(qunlocking_abi::msvcStrData(&tok));
                    if (tryInnerGcm(tokPtr, tok.size)) {
                        ok = true;
                    } else {
                        static const char kHex[] = "0123456789abcdef";
                        std::string hexTok(tok.size * 2, '\0');
                        for (size_t i = 0; i < tok.size; ++i) {
                            hexTok[i * 2]     = kHex[(tokPtr[i] >> 4) & 0xFU];
                            hexTok[i * 2 + 1] = kHex[tokPtr[i] & 0xFU];
                        }
                        if (tryInnerGcm(reinterpret_cast<const uint8_t *>(hexTok.data()), hexTok.size())) {
                            matchedHexToken.store(true);
                            ok = true;
                        }
                    }
                }
                qunlocking_abi::msvcStrTidy(&tok);
                qunlocking_abi::msvcStrTidy(&candStr);
                return ok;
            });
            if (runRes.status == qunlocking::SchedulerStatus::PasswordFound) {
                resolvedSecret = qstrToStd(runRes.foundPassword);
                std::printf("[FBE-TIER4] PIN FOUND: %s (hexToken=%d)\n",
                            resolvedSecret.c_str(), matchedHexToken.load() ? 1 : 0);
                std::fflush(stdout);
            }
        }
        qunlocking_abi::msvcStrTidy(&innerTag);
        qunlocking_abi::msvcStrTidy(&innerCt);
        qunlocking_abi::msvcStrTidy(&innerIv);
    }

    MsvcStdString ceRawKey;
    qunlocking_abi::msvcStrInitEmpty(&ceRawKey);
    if (spData.hasSynthetic != 0) {
        const auto *scIn = reinterpret_cast<const androidDecrypt::support::ScryptInput *>(&spData.scryptN);

        MsvcStdString pwdStr, pwdTok, fbeSecret;
        qunlocking_abi::msvcStrConstruct(&pwdStr, resolvedSecret.data(), resolvedSecret.size());
        qunlocking_abi::msvcStrInitEmpty(&pwdTok);
        qunlocking_abi::msvcStrInitEmpty(&fbeSecret);

        androidDecrypt::support::deriveScryptOrDefaultKey(
            opsPair, &pwdTok, &pwdStr,
            reinterpret_cast<const androidDecrypt::support::ScryptInput *>(scIn));
        androidDecrypt::support::unwrapSpblobToFbeKey(
            opsPair, &fbeSecret, &pwdTok,
            reinterpret_cast<const androidDecrypt::support::SpPasswordData *>(&spData),
            &uid0);

        androidDecrypt::support::VoldKey6 ceEntry{};
        initVold6(ceEntry);
        uint64_t ceReadOk = 0;
        if (fbeSecret.size > 0) {
            ceReadOk = androidDecrypt::support::readUserCeKey(
                opsPair,
                reinterpret_cast<androidDecrypt::support::VoldEncryptedKeyEntry *>(&ceEntry),
                0U, &userKeysDir);
        }
        if (ceReadOk != 0) {
            androidDecrypt::support::decryptVoldUserKey(
                opsPair, &ceRawKey,
                reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(&ceEntry),
                &fbeSecret, &emptySecret);
        }
        if (ceReadOk == 0) {
            auto ceDirs = bridge.listDirectoryEntries("/data/misc/vold/user_keys/ce/0");
            std::printf("[FBE-TIER4] /data/misc/vold/user_keys/ce/0 (%zu entries):", ceDirs.size());
            for (const auto &d : ceDirs) {
                std::printf(" %s", d.c_str());
            }
            std::printf("\n");
            for (const auto &d : ceDirs) {
                auto sub = bridge.listDirectoryEntries("/data/misc/vold/user_keys/ce/0/" + d);
                std::printf("[FBE-TIER4]   ce/0/%s (%zu):", d.c_str(), sub.size());
                for (const auto &f : sub) std::printf(" %s", f.c_str());
                std::printf("\n");
            }
            std::fflush(stdout);
        }
        std::printf("[FBE-TIER4] fbeSecret=%lluB ceReadOk=%llu ceRawKey=%lluB "
                    "(ver='%.*s' stretch='%.*s' salt=%lluB secdis=%lluB enc=%lluB km=%lluB)\n",
                    static_cast<unsigned long long>(fbeSecret.size),
                    static_cast<unsigned long long>(ceReadOk),
                    static_cast<unsigned long long>(ceRawKey.size),
                    static_cast<int>(ceEntry.version.size), qunlocking_abi::msvcStrData(&ceEntry.version),
                    static_cast<int>(ceEntry.stretching.size), qunlocking_abi::msvcStrData(&ceEntry.stretching),
                    static_cast<unsigned long long>(ceEntry.salt.size),
                    static_cast<unsigned long long>(ceEntry.secdiscardable.size),
                    static_cast<unsigned long long>(ceEntry.encryptedKey.size),
                    static_cast<unsigned long long>(ceEntry.keymasterKeyBlob.size));
        std::fflush(stdout);
        FUN_1403ea9f0(reinterpret_cast<long long *>(&ceEntry));
        qunlocking_abi::msvcStrTidy(&fbeSecret);
        qunlocking_abi::msvcStrTidy(&pwdTok);
        qunlocking_abi::msvcStrTidy(&pwdStr);
    }

    FUN_1403eac00(&spData);
    qunlocking_abi::msvcStrTidy(&userKeysDir);
    qunlocking_abi::msvcStrTidy(&emptySecret);
    qunlocking::CHostReeFilesystemBridge::setActiveBridge(nullptr);
    if (teeSessionHandle) {
        qunlocking_destroy_tee_ops_session(teeSessionHandle);
        teeSessionHandle = nullptr;
    }

    if (ceRawKey.size != 64) {
        std::fprintf(stderr, "Error: failed to unwrap 64-byte User 0 CE master key.\n");
        qunlocking_abi::msvcStrTidy(&ceRawKey);
        qunlocking_abi::msvcStrTidy(&user0DeRawKey);
        qunlocking_abi::msvcStrTidy(&globalDeRawKey);
        qunlocking_abi::msvcStrTidy(&metaRawKey);
        return 2;
    }

    QByteArray ceKeyBa(qunlocking_abi::msvcStrData(&ceRawKey), 64);
    QJsonObject outJson;
    outJson.insert(QString("credential"), QJsonValue(QString::fromUtf8(resolvedSecret.c_str())));
    outJson.insert(QString("ce0_master_key_hex"), QJsonValue(QString::fromUtf8(ceKeyBa.toHex())));
    if (user0DeRawKey.size == 64) {
        QByteArray de0Ba(qunlocking_abi::msvcStrData(&user0DeRawKey), 64);
        outJson.insert(QString("de0_master_key_hex"), QJsonValue(QString::fromUtf8(de0Ba.toHex())));
    }
    if (metaRawKey.size > 0) {
        QByteArray metaBa(qunlocking_abi::msvcStrData(&metaRawKey), static_cast<int>(metaRawKey.size));
        outJson.insert(QString("metadata_key_hex"), QJsonValue(QString::fromUtf8(metaBa.toHex())));
    }
    if (detectedTeeType > 0) {
        outJson.insert(QString("tee_type"), QJsonValue(static_cast<int>(detectedTeeType)));
        outJson.insert(QString("tee_hw_active"), QJsonValue(realTeeInitOk));
    }
    if (traceStubs) {
        outJson.insert(QString("stub_hits"), QJsonValue(static_cast<int>(qunlocking_get_stub_hit_count())));
    }
    QByteArray jsonBytes = QJsonDocument(outJson).toJson();
    std::string outKeysPath = outKeysOpt.empty() ? (bRoot / "unlocked_keys.json").u8string() : outKeysOpt;
    writeFileBytes(outKeysPath, jsonBytes.constData(), static_cast<size_t>(jsonBytes.size()));

    std::printf("FBE 4-tier unwrap succeeded (credential='%s', CE0=%d bytes",
                resolvedSecret.c_str(), static_cast<int>(ceRawKey.size));
    if (traceStubs) {
        std::printf(", stub_hits=%llu", static_cast<unsigned long long>(qunlocking_get_stub_hit_count()));
    }
    std::printf(")\n");

    int exitCode = 0;
    if (hasUserImg && activeUserFs) {
        activeUserFs->addFbeRawMasterKey(ceKeyBa);
        activeUserFs->initAndroidDecrypt();
        if (!catPath.empty()) {
            QByteArray fileContent;
            if (activeUserFs->readFile(QString::fromUtf8(catPath.c_str()), fileContent, activeUserPartName)) {
                std::fwrite(fileContent.constData(), 1, static_cast<size_t>(fileContent.size()), stdout);
                std::printf("\n");
            } else {
                std::fprintf(stderr, "Error: cannot read '%s' from mounted userdata.\n", catPath.c_str());
                exitCode = 1;
            }
        } else if (!lsPath.empty()) {
            const auto list = activeUserFs->listDirectory(QString::fromUtf8(lsPath.c_str()), activeUserPartName);
            for (const auto &e : list) {
                std::printf("  [ino=%llu size=%llu] %s\n",
                            static_cast<unsigned long long>(e.inode),
                            static_cast<unsigned long long>(e.size),
                            qstrToStd(e.name).c_str());
            }
        }
    }

    qunlocking_abi::msvcStrTidy(&ceRawKey);
    qunlocking_abi::msvcStrTidy(&user0DeRawKey);
    qunlocking_abi::msvcStrTidy(&globalDeRawKey);
    qunlocking_abi::msvcStrTidy(&metaRawKey);
    return exitCode;
}

int cmdSurgicalUserdata(int argc, char **argv) {
    const std::string inPath = getOpt(argc, argv, "--in");
    const std::string outPath = getOpt(argc, argv, "--out");
    if (inPath.empty() || outPath.empty()) {
        std::fprintf(stderr, "Usage: qunlocking_cli surgical-userdata --in <userdata.img> --out <sparse_userdata.img>\n");
        return 2;
    }
    qunlocking::mtk::SSurgicalExtractStats stats;
    const bool ok = qunlocking::mtk::dumpSurgicalUserdataFromFile(inPath, outPath, &stats);
    if (!ok) {
        std::fprintf(stderr, "surgical-userdata failed: %s\n", stats.errorMessage.c_str());
        return 1;
    }
    std::printf("surgical-userdata OK: fs=%s sparse=%d dirs=%u files=%u read=%llu bytes resumed=%llu\n",
                stats.filesystemType.c_str(),
                stats.ntfsSparse ? 1 : 0,
                stats.capturedDirs,
                stats.capturedFiles,
                static_cast<unsigned long long>(stats.totalReadBytes),
                static_cast<unsigned long long>(stats.resumedWindows));
    return 0;
}

int cmdMtk(int argc, char **argv) {
    if (argc < 3) {
        std::fprintf(stderr,
                     "Usage: qunlocking_cli mtk <devices|info|gpt|printgpt|readflash|reset|meta|peek> [options]\n");
        return 2;
    }
    const std::string sub = argv[2];
    const bool isMutatingSubcmd =
        (sub == "w" || sub == "writeflash" || sub == "e" || sub == "erase" || sub == "poke" ||
         (sub == "rpmb" && argc >= 4 && (std::strcmp(argv[3], "w") == 0 || std::strcmp(argv[3], "e") == 0)));
    if (isMutatingSubcmd && !hasFlag(argc, argv, "--allow-write")) {
        std::fprintf(stderr,
                     "[SAFETY GUARD] Refusing mutating MTK command '%s' in default read-only forensic mode.\n"
                     "               Pass --allow-write explicitly if you intend to modify device storage/memory.\n",
                     sub.c_str());
        return 2;
    }
    if (sub == "devices") {
        const auto devs = qunlocking::mtk::enumerateMtkWinUsbDevices();
        std::printf("Found %zu MTK USB device(s):\n", devs.size());
        for (const auto &d : devs) {
            std::printf("  VID=%04X PID=%04X %s (%s)\n",
                        d.vid, d.pid, d.friendlyName.c_str(), d.devicePath.c_str());
        }
        return 0;
    }

    qunlocking::mtk::CMtkWinUsbTransport transport;
    qunlocking::mtk::SMtkClientConfig cfg;
    const std::string daFile = getOpt(argc, argv, "--da");
    const std::string plFile = getOpt(argc, argv, "--preloader");
    const std::string authFile = getOpt(argc, argv, "--auth");
    const std::string certFile = getOpt(argc, argv, "--cert");
    if (!daFile.empty()) cfg.loader = daFile;
    if (!plFile.empty()) cfg.preloaderFilename = plFile;
    if (!authFile.empty()) cfg.auth = authFile;
    if (!certFile.empty()) cfg.cert = certFile;

    qunlocking::mtk::CMtkClient client(transport, cfg);
    qunlocking::mtk::CDaHandler handler(client);
    handler.setLogFn([](const std::string &m) { std::printf("[MTK] %s\n", m.c_str()); });

    if (!handler.connect()) {
        std::fprintf(stderr, "mtk connect failed: %s\n", handler.lastError().c_str());
        return 1;
    }
    std::optional<std::vector<uint8_t>> plBytes;
    if (cfg.preloaderFilename.has_value()) {
        std::ifstream pf(*cfg.preloaderFilename, std::ios::binary);
        if (pf) {
            plBytes = std::vector<uint8_t>(
                (std::istreambuf_iterator<char>(pf)),
                std::istreambuf_iterator<char>());
        }
    }
    if (!handler.configureDa(plBytes)) {
        std::fprintf(stderr, "mtk configureDa failed: %s\n", handler.lastError().c_str());
        return 1;
    }

    qunlocking::mtk::SMtkDaCmdArgs args;
    args.subcmd = sub;
    args.partitionName = getOpt(argc, argv, "--part");
    args.filename = getOpt(argc, argv, "--out");
    args.partType = getOpt(argc, argv, "--parttype");
    args.metaMode = getOpt(argc, argv, "--mode");
    const std::string offStr = getOpt(argc, argv, "--offset");
    const std::string lenStr = getOpt(argc, argv, "--length");
    const std::string addrStr = getOpt(argc, argv, "--addr");
    if (!offStr.empty()) args.offset = std::strtoull(offStr.c_str(), nullptr, 0);
    if (!lenStr.empty()) args.length = std::strtoull(lenStr.c_str(), nullptr, 0);
    if (!addrStr.empty()) args.addr = static_cast<uint32_t>(std::strtoul(addrStr.c_str(), nullptr, 0));

    return handler.handleDaCmd(args) ? 0 : 1;
}

} // namespace

int main(int argc, char **argv) {
    qunlocking::initQunlockingResources();
    if (argc < 2 || hasFlag(argc, argv, "--help") || std::strcmp(argv[1], "--help") == 0) {
        printUsage();
        return (argc < 2) ? 1 : 0;
    }

    const std::string cmd = argv[1];
    if (cmd == "info-manifest")     return cmdInfoManifest(argc, argv);
    if (cmd == "verify-ab")         return cmdVerifyAb(argc, argv);
    if (cmd == "verify-miui")       return cmdVerifyMiui(argc, argv);
    if (cmd == "decrypt-fde")       return cmdDecryptFde(argc, argv);
    if (cmd == "decrypt-fscrypt")   return cmdDecryptFscrypt(argc, argv);
    if (cmd == "extract-keys-json") return cmdExtractKeysJson(argc, argv);
    if (cmd == "mount-image")       return cmdMountImage(argc, argv);
    if (cmd == "pack-repo")         return cmdPackRepo(argc, argv);
    if (cmd == "acquire-device")    return cmdAcquireDevice(argc, argv);
    if (cmd == "unlock-fbe")        return cmdUnlockFbe(argc, argv);
    if (cmd == "surgical-userdata") return cmdSurgicalUserdata(argc, argv);
    if (cmd == "mtk")               return cmdMtk(argc, argv);

    std::fprintf(stderr, "Unknown subcommand '%s'\n", cmd.c_str());
    printUsage();
    return 1;
}
