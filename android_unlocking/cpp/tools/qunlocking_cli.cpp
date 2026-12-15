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
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#if defined(_WIN32)
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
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
#include "qunlocking/unlocking_package.h"
#include "runtime/msvc_string_abi.h"

extern "C" {
void     qunlocking_set_stub_tracing(bool enabled, bool resetCounter);
uint64_t qunlocking_get_stub_hit_count(void);
extern const void *const c_CAndroidDecryptOperations_vftable_ptr;
}

/* Cross-TU FBE 4-tier & verifier functions in qunlocking.lib */
QMapNodeBase *FUN_1403edc40(QMapDataBase *data, uint32_t *keyPtr,
                            uint32_t *valueSrc, QMapNodeBase *parent, bool hint);
void          FUN_1403ea9f0(long long *elem);
void          FUN_1403eac00(void *spData);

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
        "  qunlocking_cli pack-repo --repo <dir> [--init] [--seed-redmi-note9] [--add-edl <file> --msm <hex> --pkhash <hex>] [--add-mtk-config <file> --hw-code <hex>] [--add-mtk-da <file> --da-code <hex>]\n"
        "  qunlocking_cli acquire-device --soc <mtk|spd|exn|edl> --repo <dir> --port <port_or_mock> --out-dir <bundle_dir>\n"
        "  qunlocking_cli unlock-fbe --bundle <dir> [--userdata <img_or_dir>] [--metadata <img_or_dir>] [--pin-len <4..6> | --password <str> | --pattern] [--ls <dir>] [--cat <file>] [--trace-stubs]\n");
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

/* 8. pack-repo: initialize package directory & SQLite metadata */
int cmdPackRepo(int argc, char **argv) {
    const std::string repoDir = getOpt(argc, argv, "--repo");
    if (repoDir.empty()) {
        std::fprintf(stderr, "Error: --repo <dir> is required.\n");
        return 1;
    }

    std::error_code ec;
    std::filesystem::path root = std::filesystem::u8path(repoDir);
    if (hasFlag(argc, argv, "--init") || !std::filesystem::exists(root / "UNL" / "unlocking.db", ec)) {
        for (const char *pkg : {"UNL", "MTK", "EDL", "KIRIN", "SPD", "EXN", "ADG"}) {
            std::filesystem::create_directories(root / pkg / "plugins", ec);
        }
#if defined(_WIN32)
        wchar_t exeBuf[MAX_PATH * 4] = {};
        if (GetModuleFileNameW(nullptr, exeBuf, static_cast<DWORD>(sizeof(exeBuf) / sizeof(exeBuf[0]))) > 0) {
            std::filesystem::path exePlugins = std::filesystem::path(exeBuf).parent_path() / "plugins";
            const std::pair<const char *, const char *> pluginMap[] = {
                {"qunlocking_mtk.dll", "MTK"},
                {"qunlocking_spd.dll", "SPD"},
                {"qunlocking_exn.dll", "EXN"}
            };
            for (const auto &kv : pluginMap) {
                std::filesystem::path srcDll = exePlugins / kv.first;
                if (std::filesystem::is_regular_file(srcDll, ec)) {
                    std::filesystem::copy_file(
                        srcDll, root / kv.second / "plugins" / kv.first,
                        std::filesystem::copy_options::overwrite_existing, ec);
                }
            }
        }
#endif
    }

    std::filesystem::path dbFile = root / "UNL" / "unlocking.db";
    std::string dbPathU8 = dbFile.u8string();
    qunlocking::CUnlockingPackageDb db;
    if (!db.openDatabaseReadWrite(QString::fromUtf8(dbPathU8.c_str(), static_cast<int>(dbPathU8.size())))) {
        std::fprintf(stderr, "Error: failed to initialize '%s'\n", dbPathU8.c_str());
        return 1;
    }

    if (hasFlag(argc, argv, "--seed-redmi-note9")) {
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

/* 9. acquire-device: load SoC plugin via package repository & export device bundle */
int cmdAcquireDevice(int argc, char **argv) {
    const std::string soc = getOpt(argc, argv, "--soc", "mtk");
    const std::string repoDir = getOpt(argc, argv, "--repo");
    const std::string port = getOpt(argc, argv, "--port", "mock:mt6769z");
    const std::string outDir = getOpt(argc, argv, "--out-dir");

    if (repoDir.empty() || outDir.empty()) {
        std::fprintf(stderr, "Error: --repo <dir> and --out-dir <bundle_dir> are required.\n");
        return 1;
    }

    auto repo = std::make_shared<qunlocking::CHostDirPackageRepository>(
        QString::fromUtf8(repoDir.c_str()));
    auto pkgDb = std::make_shared<qunlocking::CUnlockingPackageDb>(repo);
    pkgDb->openDatabase();

    std::error_code ec;
    std::filesystem::path bundleP = std::filesystem::u8path(outDir);
    std::filesystem::create_directories(bundleP, ec);

    if (soc == "mtk") {
        qunlocking::CMtkSource mtk(pkgDb, nullptr);
        if (!mtk.connectDevice(QString::fromUtf8(port.c_str()))) {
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
            writeFileBytes((bundleP / "keys.json").u8string(),
                           res.cryptoEngineJson.constData(),
                           static_cast<size_t>(res.cryptoEngineJson.size()));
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
            writeFileBytes((bundleP / "keys.json").u8string(),
                           res.cryptoEngineJson.constData(),
                           static_cast<size_t>(res.cryptoEngineJson.size()));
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
    const std::string bundleDir = getOpt(argc, argv, "--bundle");
    const std::string userdataOpt = getOpt(argc, argv, "--userdata");
    const std::string metadataOpt = getOpt(argc, argv, "--metadata");
    const std::string passcodeOpt = getOpt(argc, argv, "--password");
    const std::string pinLenOpt = getOpt(argc, argv, "--pin-len");
    const bool usePattern = hasFlag(argc, argv, "--pattern");
    const bool traceStubs = hasFlag(argc, argv, "--trace-stubs");
    const std::string lsPath = getOpt(argc, argv, "--ls", "/");
    const std::string catPath = getOpt(argc, argv, "--cat");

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

    auto metaImg = std::make_unique<qunlocking::CPhysicalImageSource>();
    std::filesystem::path metaImgPath = !metadataOpt.empty()
        ? std::filesystem::u8path(metadataOpt)
        : (bRoot / "metadata.img");
    if (std::filesystem::is_regular_file(metaImgPath, ec)) {
        if (metaImg->openImageFile(QString::fromUtf8(metaImgPath.u8string().c_str()))) {
            bridge.attachPhysicalMount("/metadata", metaImg.get());
        }
    }

    auto userImg = std::make_unique<qunlocking::CPhysicalImageSource>();
    std::filesystem::path userImgPath = !userdataOpt.empty()
        ? std::filesystem::u8path(userdataOpt)
        : (bRoot / "userdata.img");
    bool hasUserImg = false;
    if (std::filesystem::is_regular_file(userImgPath, ec)) {
        hasUserImg = userImg->openImageFile(QString::fromUtf8(userImgPath.u8string().c_str()));
        if (hasUserImg) {
            bridge.attachPhysicalMount("/data", userImg.get());
        }
    }

    qunlocking::CHostReeFilesystemBridge::setActiveBridge(&bridge);

    struct OpsDummy {
        const void *vft;
        uint64_t    pad[6];
    } opsInstance = { c_CAndroidDecryptOperations_vftable_ptr, {0} };
    void *opsPair[2] = { &opsInstance, nullptr };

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
        if (hasUserImg && globalDeRawKey.size == 64) {
            userImg->addFbeRawMasterKey(
                QByteArray(qunlocking_abi::msvcStrData(&globalDeRawKey), 64));
        }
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
        if (hasUserImg && user0DeRawKey.size == 64) {
            userImg->addFbeRawMasterKey(
                QByteArray(qunlocking_abi::msvcStrData(&user0DeRawKey), 64));
            userImg->initAndroidDecrypt();
        }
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

    std::string resolvedSecret = passcodeOpt;
    if (resolvedSecret.empty() && spData.hasSynthetic != 0 && (!pinLenOpt.empty() || usePattern)) {
        MsvcStdString innerIv, innerCt, innerTag;
        qunlocking_abi::msvcStrInitEmpty(&innerIv);
        qunlocking_abi::msvcStrInitEmpty(&innerCt);
        qunlocking_abi::msvcStrInitEmpty(&innerTag);

        if (androidDecrypt::support::unwrapSpblobOuterLayer(
                opsPair,
                reinterpret_cast<const androidDecrypt::support::SpPasswordData *>(&spData),
                &uid0, &innerIv, &innerCt, &innerTag) != 0) {
            qunlocking::CPasswordScheduler sched;
            sched.setTargetName(QString("User 0 FBE"));
            if (usePattern) {
                sched.addGenerator(std::make_shared<qunlocking::CGestureGenerator>(4, 9));
            } else {
                sched.addGenerator(std::make_shared<qunlocking::CPinGenerator>(std::atoi(pinLenOpt.c_str())));
            }

            const auto *scIn = reinterpret_cast<const androidDecrypt::support::ScryptInput *>(&spData.scryptN);

            const auto runRes = sched.run([&](const QString &cand) -> bool {
                QByteArray utf8 = cand.toUtf8();
                MsvcStdString candStr, tok, fbeKeyTry;
                qunlocking_abi::msvcStrConstruct(&candStr, utf8.constData(), static_cast<size_t>(utf8.size()));
                qunlocking_abi::msvcStrInitEmpty(&tok);
                qunlocking_abi::msvcStrInitEmpty(&fbeKeyTry);
                androidDecrypt::support::deriveScryptOrDefaultKey(
                    opsPair, &tok, &candStr,
                    reinterpret_cast<const androidDecrypt::support::ScryptInput *>(scIn));
                androidDecrypt::support::unwrapSpblobToFbeKey(
                    opsPair, &fbeKeyTry, &tok,
                    reinterpret_cast<const androidDecrypt::support::SpPasswordData *>(&spData),
                    &uid0);
                const bool ok = (fbeKeyTry.size > 0);
                qunlocking_abi::msvcStrTidy(&fbeKeyTry);
                qunlocking_abi::msvcStrTidy(&tok);
                qunlocking_abi::msvcStrTidy(&candStr);
                return ok;
            });
            if (runRes.status == qunlocking::SchedulerStatus::PasswordFound) {
                resolvedSecret = qstrToStd(runRes.foundPassword);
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
        if (fbeSecret.size > 0 &&
            androidDecrypt::support::readUserCeKey(
                opsPair,
                reinterpret_cast<androidDecrypt::support::VoldEncryptedKeyEntry *>(&ceEntry),
                0U, &userKeysDir) != 0) {
            androidDecrypt::support::decryptVoldUserKey(
                opsPair, &ceRawKey,
                reinterpret_cast<const androidDecrypt::support::VoldEncryptedKeyEntry *>(&ceEntry),
                &fbeSecret, &emptySecret);
        }
        FUN_1403ea9f0(reinterpret_cast<long long *>(&ceEntry));
        qunlocking_abi::msvcStrTidy(&fbeSecret);
        qunlocking_abi::msvcStrTidy(&pwdTok);
        qunlocking_abi::msvcStrTidy(&pwdStr);
    }

    FUN_1403eac00(&spData);
    qunlocking_abi::msvcStrTidy(&userKeysDir);
    qunlocking_abi::msvcStrTidy(&emptySecret);
    qunlocking::CHostReeFilesystemBridge::setActiveBridge(nullptr);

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
    if (traceStubs) {
        outJson.insert(QString("stub_hits"), QJsonValue(static_cast<int>(qunlocking_get_stub_hit_count())));
    }
    QByteArray jsonBytes = QJsonDocument(outJson).toJson();
    writeFileBytes((bRoot / "unlocked_keys.json").u8string(),
                   jsonBytes.constData(), static_cast<size_t>(jsonBytes.size()));

    std::printf("FBE 4-tier unwrap succeeded (credential='%s', CE0=%d bytes",
                resolvedSecret.c_str(), static_cast<int>(ceRawKey.size));
    if (traceStubs) {
        std::printf(", stub_hits=%llu", static_cast<unsigned long long>(qunlocking_get_stub_hit_count()));
    }
    std::printf(")\n");

    int exitCode = 0;
    if (hasUserImg) {
        userImg->addFbeRawMasterKey(ceKeyBa);
        userImg->initAndroidDecrypt();
        if (!catPath.empty()) {
            QByteArray fileContent;
            if (userImg->readFile(QString::fromUtf8(catPath.c_str()), fileContent)) {
                std::fwrite(fileContent.constData(), 1, static_cast<size_t>(fileContent.size()), stdout);
                std::printf("\n");
            } else {
                std::fprintf(stderr, "Error: cannot read '%s' from mounted userdata.\n", catPath.c_str());
                exitCode = 1;
            }
        } else if (!lsPath.empty()) {
            const auto list = userImg->listDirectory(QString::fromUtf8(lsPath.c_str()));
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

    std::fprintf(stderr, "Unknown subcommand '%s'\n", cmd.c_str());
    printUsage();
    return 1;
}
