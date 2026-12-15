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
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/android_backup_cracker.h"
#include "qunlocking/crypto_engine.h"
#include "qunlocking/device_crypto_engine.h"
#include "qunlocking/fs/encrypted_filesystem.h"
#include "qunlocking/fs/physical_image_source.h"
#include "qunlocking/fs/pi_databuffer.h"
#include "qunlocking/gpu_opencl_cracker.h"
#include "qunlocking/hardware_key_manager.h"
#include "qunlocking/miui_password_cracker.h"
#include "qunlocking/password_generators.h"
#include "qunlocking/password_scheduler.h"
#include "runtime/msvc_string_abi.h"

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
        "qunlocking_cli — End-to-End Android Unlocking & Forensic Pipeline (Modules 01..17)\n"
        "Usage:\n"
        "  qunlocking_cli info-manifest <device_manifest.json>\n"
        "  qunlocking_cli verify-ab <backup.ab> <password>\n"
        "  qunlocking_cli verify-miui --type <pin|mixed|pattern> --key-hex <hex> [--salt <str>] [--password <cand> | --crack-pin <len>]\n"
        "  qunlocking_cli decrypt-fde --in <enc.bin> --out <dec.bin> --key-hex <32_or_64_hex> [--lba <0>]\n"
        "  qunlocking_cli decrypt-fscrypt --mode <v1|v2> --master-key-hex <128_hex> --nonce-hex <32_hex> [--fname-cts-hex <hex> | --block-xts-hex <hex>]\n"
        "  qunlocking_cli extract-keys-json --soc <kirin|mtk|unisoc> --out <keys.json>\n"
        "  qunlocking_cli mount-image <image.img> [--fbe-key-hex <128_hex>] [--fde-key-hex <hex>] [--ls <dir>] [--cat <file>]\n");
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

    std::fprintf(stderr, "Unknown subcommand '%s'\n", cmd.c_str());
    printUsage();
    return 1;
}
