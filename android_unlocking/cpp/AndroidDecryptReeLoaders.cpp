/*
 * AndroidDecryptReeLoaders.cpp
 * Reconstructed C++17 implementation of the Host REE Filesystem Bridge and
 * Android Keystore v1 (legacy `user_*` `.chr` directory) & v2 (`persistent.sqlite`)
 * loaders carved in `src/15_live_device_agent_and_cve_extractor.c` (`0x140419f10..0x1404362f0`),
 * kept cleanly separate from `AndroidDecryptRee.cpp`.
 *
 * Original units:
 *   - `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptRee.cpp`
 *     (`0x140419f10..0x14041bc40` — REE directory cache, `mounts` parser, file lookup, FDE footer reader)
 *   - `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidKeystore.cpp` / `support`
 *     (`0x1404317d0..0x1404362f0` — `CKeystoreLoader`, `CKeystoreDirLoader`, `CKeystoreDbLoader`,
 *      KeyMaster tag lookup, `keyparameter` SQLite query, `user_0` / `user_<uid>` matcher)
 *
 * Complete VA Coverage Ledger (`0x140419f10..0x1404362f0` — 434 carved VAs):
 *   - Reconstructed Domain Functions:
 *       0x140419f10 / 0x14041a3c0 (`CHostReeFilesystemBridge::listDirectoryEntries`)
 *       0x14041a850 (`CHostReeFilesystemBridge::readMountPoints` — `"mounts"`, `"Failed listing mountpoints"`)
 *       0x14041af70 (`CHostReeFilesystemBridge::readFileBytes` / `readFileOrThrow` — `"File does not exist"`)
 *       0x14041b2b0 (`CHostReeFilesystemBridge::loadFdeCryptoFooterForPartition` — `" ("`, `"_a ("`)
 *       0x14041bb10 (`CHostReeFilesystemBridge::readCryptoFooterBytes`)
 *       0x140421ca0 / 0x140432840 / 0x140432a50 (`CKeystoreDirLoader::matchesUserDirForNamespace` — `"user_0"`, `"user_"`)
 *       0x140431960 / 0x140431ad0 / 0x140431c40 (`SReeKeystoreBlobComponent::findUintParam`)
 *       0x140432140 / 0x140432e20 / 0x140435c20 (`CKeystoreDbLoader` ctor/init/loadEntry — `"persistent.sqlite"`)
 *       0x140432250 / 0x140432ed0 / 0x140435e40 (`CKeystoreDirLoader` ctor/init/loadEntry)
 *       0x140432700 (`CKeystoreDbLoader::loadKeyParametersForEntryId` — `"SELECT kp.tag, kp.data FROM keyparameter kp WHERE kp.keyentryid = {}"`)
 *       0x140435f80 (`CKeystoreLoaderBase` ctor).
 *   - Folded MSVC STL / `<format>` / `<charconv>` / RB-tree / `std::vector` / `std::variant` boilerplate
 *     (`0x14041bcb0..0x1404317c0`, `0x1404317d0..0x140431950`, `0x140431db0..0x140432130`,
 *      `0x140432310..0x1404326f0`, `0x140432cb0..0x140432e10`, `0x140433430..0x140435c10`,
 *      `0x140436090..0x1404362f0`):
 *       Inlined MSVC v143 `std::format` / `std::_Fmt_write` / `std::to_chars` floating-point & integer
 *       tables (`"000102...99"`, `"0123456789abcdefghijklmnopqrstuvwxyz"`, `"nan(ind)"`, `"Precision is not an integer."`),
 *       `std::_Tree` node alloc/copy/erase (`0x58` & `0x68` byte nodes), and `std::vector` growth helpers,
 *       all replaced by standard C++17 `std::string`, `std::vector`, `std::map`, `<filesystem>`, and `<winsqlite/winsqlite3.h>`
 *       (and bridged for existing `.obj` callers via `runtime/ext_alternatenames.inc`).
 */
#include "qunlocking/live_device_comm.h"
#include "qunlocking/fs/physical_image_source.h"

#include <algorithm>
#include <atomic>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace qunlocking {

namespace {

std::string normalizeRelPath(const std::string &p) {
    std::string out;
    out.reserve(p.size());
    for (char c : p) {
        char norm = (c == '\\') ? '/' : c;
        if (norm == '/' && !out.empty() && out.back() == '/') {
            continue;
        }
        out.push_back(norm);
    }
    while (!out.empty() && out.front() == '/') {
        out.erase(out.begin());
    }
    while (!out.empty() && out.back() == '/') {
        out.pop_back();
    }
    return out;
}

uint32_t readLeU32(const uint8_t *p) noexcept {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

uint64_t readLeU64(const uint8_t *p) noexcept {
    return static_cast<uint64_t>(readLeU32(p)) |
           (static_cast<uint64_t>(readLeU32(p + 4)) << 32);
}

uint32_t readBeU32(const uint8_t *p) noexcept {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

bool startsWithPrefix(const std::string &str, const std::string &prefix) noexcept {
    return str.size() >= prefix.size() &&
           std::memcmp(str.data(), prefix.data(), prefix.size()) == 0;
}

} // namespace

/* ============================================================================
 * CHostReeFilesystemBridge (`0x140419f10..0x14041bb10`)
 * ============================================================================ */

namespace {
thread_local CHostReeFilesystemBridge *g_activeReeBridge = nullptr;
} // namespace

CHostReeFilesystemBridge::CHostReeFilesystemBridge(
    const std::filesystem::path &rootDirectory)
    : m_rootDir(rootDirectory) {}

void CHostReeFilesystemBridge::setRootDirectory(
    const std::filesystem::path &rootDirectory) {
    m_rootDir = rootDirectory;
}

void CHostReeFilesystemBridge::attachPhysicalMount(const std::string &mountPrefix,
                                                   CPhysicalImageSource *imageSource,
                                                   const std::string &partitionName) {
    const std::string norm = normalizeRelPath(mountPrefix);
    if (imageSource) {
        m_physicalMounts[norm] = SPhysicalMountBinding{imageSource, partitionName};
    } else {
        m_physicalMounts.erase(norm);
    }
}

void CHostReeFilesystemBridge::clearPhysicalMounts() {
    m_physicalMounts.clear();
}

void CHostReeFilesystemBridge::setActiveBridge(CHostReeFilesystemBridge *bridge) noexcept {
    g_activeReeBridge = bridge;
}

CHostReeFilesystemBridge *CHostReeFilesystemBridge::activeBridge() noexcept {
    return g_activeReeBridge;
}

void CHostReeFilesystemBridge::setVirtualFile(const std::string &virtualPath,
                                              const std::string &contents) {
    m_virtualFiles[normalizeRelPath(virtualPath)] = contents;
}

/* [VA: 0x14041a3c0 | MOBILeditForensic.exe.c:673667 | FUN_14041a3c0] */
std::vector<std::string> CHostReeFilesystemBridge::listDirectoryEntries(
    const std::string &relativeDirPath) const {
    std::vector<std::string> entries;
    const std::string normDir = normalizeRelPath(relativeDirPath);
    const std::string prefix = normDir.empty() ? std::string() : (normDir + "/");

    /* 1. Check virtual in-memory files */
    for (const auto &kv : m_virtualFiles) {
        if (prefix.empty() || startsWithPrefix(kv.first, prefix)) {
            std::string rem = kv.first.substr(prefix.size());
            if (rem.empty()) continue;
            size_t slash = rem.find('/');
            std::string child = (slash != std::string::npos) ? rem.substr(0, slash) : rem;
            if (std::find(entries.begin(), entries.end(), child) == entries.end()) {
                entries.push_back(std::move(child));
            }
        }
    }

    /* 2. Check attached CPhysicalImageSource mounts (Ext4 / F2FS / GPT) */
    for (const auto &mp : m_physicalMounts) {
        if (!mp.second.source) continue;
        const std::string &mountPrefix = mp.first; /* e.g. "data" or "metadata" or "" */
        const QString qPart = mp.second.partitionName.empty()
            ? QString()
            : QString::fromUtf8(mp.second.partitionName.c_str());
        if (mountPrefix.empty()) {
            const QString qSub = QString::fromUtf8(("/" + normDir).c_str());
            for (const auto &ent : mp.second.source->listDirectory(qSub, qPart)) {
                QByteArray u8 = ent.name.toUtf8();
                std::string child(u8.constData() ? u8.constData() : "", static_cast<size_t>(u8.size()));
                if (!child.empty() && child != "." && child != ".." &&
                    std::find(entries.begin(), entries.end(), child) == entries.end()) {
                    entries.push_back(std::move(child));
                }
            }
        } else if (normDir.empty()) {
            /* Listing root "/" exposes top-level mount directory name */
            size_t slash = mountPrefix.find('/');
            std::string top = (slash != std::string::npos) ? mountPrefix.substr(0, slash) : mountPrefix;
            if (!top.empty() && std::find(entries.begin(), entries.end(), top) == entries.end()) {
                entries.push_back(std::move(top));
            }
        } else if (normDir == mountPrefix || startsWithPrefix(normDir, mountPrefix + "/")) {
            std::string subRel = (normDir == mountPrefix)
                ? std::string("/")
                : ("/" + normDir.substr(mountPrefix.size() + 1));
            for (const auto &ent : mp.second.source->listDirectory(QString::fromUtf8(subRel.c_str()), qPart)) {
                QByteArray u8 = ent.name.toUtf8();
                std::string child(u8.constData() ? u8.constData() : "", static_cast<size_t>(u8.size()));
                if (!child.empty() && child != "." && child != ".." &&
                    std::find(entries.begin(), entries.end(), child) == entries.end()) {
                    entries.push_back(std::move(child));
                }
            }
        }
    }

    /* 3. Check host `<filesystem>` directory if configured */
    if (!m_rootDir.empty()) {
        std::filesystem::path targetDir = normDir.empty()
            ? m_rootDir
            : (m_rootDir / std::filesystem::u8path(normDir));
        std::error_code ec;
        if (std::filesystem::exists(targetDir, ec) &&
            std::filesystem::is_directory(targetDir, ec)) {
            for (const auto &dirEnt : std::filesystem::directory_iterator(targetDir, ec)) {
                std::string name = dirEnt.path().filename().u8string();
                if (!name.empty() &&
                    std::find(entries.begin(), entries.end(), name) == entries.end()) {
                    entries.push_back(std::move(name));
                }
            }
        }
    }

    return entries;
}

/* [VA: 0x14041af70 | MOBILeditForensic.exe.c:674275 | FUN_14041af70] */
bool CHostReeFilesystemBridge::readFileBytes(const std::string &relativeFilePath,
                                             std::string *outContents) const {
    if (outContents) {
        outContents->clear();
    }

    const std::string norm = normalizeRelPath(relativeFilePath);
    auto vit = m_virtualFiles.find(norm);
    if (vit != m_virtualFiles.end()) {
        if (outContents) *outContents = vit->second;
        return true;
    }

    /* Check attached CPhysicalImageSource mounts (longest matching mountPrefix first) */
    const CPhysicalImageSource *bestSrc = nullptr;
    std::string bestPartName;
    std::string bestSubPath;
    size_t bestLen = 0;
    bool foundMount = false;
    for (const auto &mp : m_physicalMounts) {
        if (!mp.second.source) continue;
        const std::string &mountPrefix = mp.first;
        if (mountPrefix.empty() && !foundMount) {
            bestSrc = mp.second.source;
            bestPartName = mp.second.partitionName;
            bestSubPath = "/" + norm;
            foundMount = true;
        } else if (!mountPrefix.empty() && startsWithPrefix(norm, mountPrefix + "/") &&
                   mountPrefix.size() >= bestLen) {
            bestSrc = mp.second.source;
            bestPartName = mp.second.partitionName;
            bestSubPath = "/" + norm.substr(mountPrefix.size() + 1);
            bestLen = mountPrefix.size();
            foundMount = true;
        }
    }
    if (foundMount && bestSrc) {
        QByteArray rawBytes;
        const QString qPart = bestPartName.empty()
            ? QString()
            : QString::fromUtf8(bestPartName.c_str());
        if (const_cast<CPhysicalImageSource *>(bestSrc)->readFile(
                QString::fromUtf8(bestSubPath.c_str()), rawBytes, qPart)) {
            if (outContents) {
                outContents->assign(rawBytes.constData() ? rawBytes.constData() : "",
                                    static_cast<size_t>(rawBytes.size()));
            }
            return true;
        }
    }

    if (!m_rootDir.empty()) {
        std::filesystem::path fullPath = m_rootDir / std::filesystem::u8path(norm);
        std::error_code ec;
        if (std::filesystem::exists(fullPath, ec) &&
            std::filesystem::is_regular_file(fullPath, ec)) {
            std::ifstream ifs(fullPath, std::ios::binary | std::ios::ate);
            if (ifs.is_open()) {
                const std::streamsize sz = ifs.tellg();
                if (sz >= 0) {
                    std::string buf(static_cast<size_t>(sz), '\0');
                    ifs.seekg(0, std::ios::beg);
                    if (sz == 0 || ifs.read(&buf[0], sz)) {
                        if (outContents) *outContents = std::move(buf);
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

std::string CHostReeFilesystemBridge::readFileOrThrow(
    const std::string &relativeFilePath) const {
    std::string data;
    if (!readFileBytes(relativeFilePath, &data)) {
        throw std::runtime_error("File does not exist");
    }
    return data;
}

/* [VA: 0x14041a850 | MOBILeditForensic.exe.c:673903 | FUN_14041a850] */
std::vector<SHostMountEntry> CHostReeFilesystemBridge::readMountPoints() const {
    std::vector<SHostMountEntry> mounts;
    std::string rawMounts;
    if (readFileBytes("mounts", &rawMounts)) {
        std::istringstream iss(rawMounts);
        std::string line;
        while (std::getline(iss, line, '\n')) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            size_t tabPos = line.find('\t');
            if (tabPos != std::string::npos) {
                SHostMountEntry entry;
                entry.blockDevice = line.substr(0, tabPos);
                std::string mp = line.substr(tabPos + 1);
                entry.mountPoint = (mp == "/") ? std::string() : std::move(mp);
                mounts.push_back(std::move(entry));
            }
        }
    }

    if (mounts.empty()) {
        qWarning() << "Failed listing mountpoints";
    }
    return mounts;
}

/* [VA: 0x14041bb10 | MOBILeditForensic.exe.c:674868 | FUN_14041bb10] */
std::string CHostReeFilesystemBridge::readCryptoFooterBytes(
    const std::string &footerPath) const {
    std::string out;
    readFileBytes(footerPath, &out);
    return out;
}

/* [VA: 0x14041b2b0 | MOBILeditForensic.exe.c:674435 | FUN_14041b2b0] */
std::string CHostReeFilesystemBridge::loadFdeCryptoFooterForPartition(
    const std::string &partitionPrefix) const {
    std::vector<SHostMountEntry> mounts = readMountPoints();
    const std::string exactParen   = partitionPrefix + " (";
    const std::string slotAParen   = partitionPrefix + "_a (";

    std::string tier1Footer;
    std::string tier2Footer;
    std::string tier3Footer;

    for (const SHostMountEntry &m : mounts) {
        if (!startsWithPrefix(m.blockDevice, partitionPrefix)) {
            continue;
        }
        if (startsWithPrefix(m.blockDevice, exactParen)) {
            tier1Footer = readCryptoFooterBytes(m.mountPoint);
        } else if (startsWithPrefix(m.blockDevice, slotAParen)) {
            tier2Footer = readCryptoFooterBytes(m.mountPoint);
        } else {
            tier3Footer = readCryptoFooterBytes(m.mountPoint);
        }
    }

    if (!tier1Footer.empty()) return tier1Footer;
    if (!tier2Footer.empty()) return tier2Footer;
    return tier3Footer;
}

/* ============================================================================
 * KeyMaster Tag Lookup (`0x140431960`, `0x140431ad0`, `0x140431c40`)
 * ============================================================================ */

/* [VA: 0x140431960 | MOBILeditForensic.exe.c:690657 | FUN_140431960] */
uint32_t SReeKeystoreBlobComponent::findUintParam(
    uint32_t tag,
    uint32_t defaultVal) const noexcept {
    const uint32_t tagType = tag & 0xF0000000U;
    /* KM_BOOL = 0x70000000 returns 1 if present, 0 if absent */
    if (tagType == 0x70000000U) {
        for (const auto &p : parameters) {
            if (p.tag == tag) return 1U;
        }
        return 0U;
    }

    /* KM_ENUM (0x10000000), KM_ENUM_REP (0x20000000), KM_UINT (0x30000000),
     * KM_UINT_REP (0x40000000), KM_ULONG (0x50000000), KM_DATE (0x60000000), KM_ULONG_REP (0xA0000000) */
    const bool numericType =
        tagType == 0x10000000U || tagType == 0x20000000U ||
        tagType == 0x30000000U || tagType == 0x40000000U ||
        tagType == 0x50000000U || tagType == 0x60000000U ||
        tagType == 0xA0000000U;
    if (!numericType) {
        return 0U;
    }

    for (const auto &p : parameters) {
        if (p.tag == tag) {
            return static_cast<uint32_t>(p.intValue);
        }
    }
    return defaultVal;
}

/* ============================================================================
 * CKeystoreLoaderBase (`FUN_140435f80`)
 * ============================================================================ */

/* [VA: 0x140435f80 | MOBILeditForensic.exe.c:693507 | FUN_140435f80] */
CKeystoreLoaderBase::CKeystoreLoaderBase(
    std::shared_ptr<CHostReeFilesystemBridge> fs,
    ReeKeystoreCacheMap *cacheMap,
    std::string keystoreDir)
    : m_fs(std::move(fs)),
      m_cacheMap(cacheMap),
      m_keystoreDir(std::move(keystoreDir)) {}

/* ============================================================================
 * CKeystoreDirLoader (`0x140432840`, `0x140432ed0`, `0x140435e40`)
 * ============================================================================ */

/* [VA: 0x140435e40 | MOBILeditForensic.exe.c:693431 | FUN_140435e40] */
CKeystoreDirLoader::CKeystoreDirLoader(
    std::shared_ptr<CHostReeFilesystemBridge> fs,
    ReeKeystoreCacheMap *cacheMap,
    std::string keystoreDir)
    : CKeystoreLoaderBase(std::move(fs), cacheMap, std::move(keystoreDir)) {}

/* [VA: 0x140432840 | MOBILeditForensic.exe.c:691519 | FUN_140432840] */
bool CKeystoreDirLoader::matchesUserDirForNamespace(
    const std::string &dirName,
    const std::string &nsDecimal) {
    if (dirName == "user_0") {
        return true;
    }
    const std::string expected = "user_" + nsDecimal;
    return dirName.size() <= expected.size() &&
           std::memcmp(expected.data(), dirName.data(), dirName.size()) == 0 &&
           dirName == expected;
}

std::string CKeystoreDirLoader::encodeLegacyAlias(const std::string &rawAlias) {
    /* Mirrors `FUN_140441ca0`: bytes in ['0'..'~'] (`b - 0x30 < 0x4f`) stay literal;
     * all other bytes map to `('+' + ((int8_t)b >> 6))` followed by `('0' + (b & 0x3f))`. */
    std::string encoded;
    encoded.reserve(rawAlias.size() * 2);
    for (unsigned char b : rawAlias) {
        if (static_cast<uint8_t>(b - 0x30U) < 0x4FU) {
            encoded.push_back(static_cast<char>(b));
        } else {
            char hi = static_cast<char>((static_cast<signed char>(b) >> 6) + '+');
            char lo = static_cast<char>((b & 0x3FU) + 0x30U);
            encoded.push_back(hi);
            encoded.push_back(lo);
        }
    }
    return encoded;
}

bool CKeystoreDirLoader::initialize() {
    m_userDirs.clear();
    if (!m_fs) {
        return false;
    }

    std::vector<std::string> children = m_fs->listDirectoryEntries(m_keystoreDir);
    for (const std::string &name : children) {
        if (startsWithPrefix(name, "user_")) {
            m_userDirs.push_back(name);
        }
    }
    return !m_userDirs.empty();
}

void CKeystoreDirLoader::parseLegacyChrCharacteristics(
    const std::string &chrBytes,
    std::vector<SReeKeymasterParam> *outParams) {
    if (!outParams || chrBytes.size() < 8) {
        return;
    }

    /* Legacy KeyMaster serialized authorization set TLV:
     *   [u32 indirectSize] [indirectBuf] [u32 elemCount] [u32 elemsSize] [elems...] */
    const auto *base = reinterpret_cast<const uint8_t *>(chrBytes.data());
    const size_t total = chrBytes.size();
    size_t pos = 0;

    /* Skip optional 0x28 legacy keystore blob header if present */
    if (total >= 0x28 && base[0] == 3) {
        uint32_t bodyLen = readBeU32(base + 0x24);
        if (0x28ULL + bodyLen <= total) {
            base += 0x28;
            pos = 0;
        }
    }

    const size_t avail = static_cast<size_t>((reinterpret_cast<const uint8_t *>(chrBytes.data()) + total) - base);
    if (avail < 12) {
        return;
    }

    const uint32_t indirectSize = readLeU32(base + pos);
    pos += 4;
    if (pos + indirectSize + 8 > avail) {
        return;
    }
    const uint8_t *indirectBase = base + pos;
    pos += indirectSize;

    const uint32_t elemCount = readLeU32(base + pos);
    pos += 8; /* elemCount + elemsDataSize */

    for (uint32_t i = 0; i < elemCount && pos + 4 <= avail; ++i) {
        const uint32_t tag = readLeU32(base + pos);
        pos += 4;
        const uint32_t tagType = tag & 0xF0000000U;

        SReeKeymasterParam param;
        param.tag = tag;

        if (tagType == 0x70000000U) { /* KM_BOOL */
            if (pos + 1 > avail) break;
            param.intValue = base[pos++];
        } else if (tagType == 0x10000000U || tagType == 0x20000000U ||
                   tagType == 0x30000000U || tagType == 0x40000000U) {
            if (pos + 4 > avail) break;
            param.intValue = readLeU32(base + pos);
            pos += 4;
        } else if (tagType == 0x50000000U || tagType == 0x60000000U ||
                   tagType == 0xA0000000U) {
            if (pos + 8 > avail) break;
            param.intValue = readLeU64(base + pos);
            pos += 8;
        } else if (tagType == 0x80000000U || tagType == 0x90000000U) {
            if (pos + 8 > avail) break;
            const uint32_t dataLen = readLeU32(base + pos);
            const uint32_t dataOff = readLeU32(base + pos + 4);
            pos += 8;
            if (static_cast<uint64_t>(dataOff) + dataLen <= indirectSize) {
                param.blobValue.assign(
                    reinterpret_cast<const char *>(indirectBase + dataOff),
                    dataLen);
            }
        } else {
            break;
        }

        outParams->push_back(std::move(param));
    }
}

bool CKeystoreDirLoader::loadEntry(const SReeKeystoreCompositeKey &key) {
    if (!m_fs || !m_cacheMap) {
        return false;
    }

    static const struct {
        uint32_t    subType;
        const char *prefix;
    } kComponents[4] = {
        { 0U, "USRPKEY" },
        { 0U, "USRSKEY" },
        { 2U, "CACERT"  },
        { 1U, "USRCERT" }
    };

    const std::string nsStr = std::to_string(key.ns);
    const std::string encodedAlias = encodeLegacyAlias(key.alias);
    const std::string baseDir = normalizeRelPath(m_keystoreDir);

    std::vector<SReeKeystoreBlobComponent> loaded;

    for (const std::string &uDir : m_userDirs) {
        if (!matchesUserDirForNamespace(uDir, nsStr)) {
            continue;
        }
        const std::string fullUserDir = baseDir.empty() ? uDir : (baseDir + "/" + uDir);

        for (const auto &comp : kComponents) {
            const std::string fileName =
                nsStr + "_" + comp.prefix + "_" + encodedAlias;
            const std::string filePath = fullUserDir + "/" + fileName;

            std::string rawBlob;
            if (!m_fs->readFileBytes(filePath, &rawBlob) || rawBlob.size() < 0x28) {
                continue;
            }

            const auto *hdr = reinterpret_cast<const uint8_t *>(rawBlob.data());
            const uint8_t blobType  = hdr[1];
            const uint32_t hdrFlags = readLeU32(hdr);
            uint32_t payloadLen     = readBeU32(hdr + 0x24);
            if (0x28ULL + payloadLen > rawBlob.size()) {
                payloadLen = readLeU32(hdr + 0x24);
            }
            if (0x28ULL + payloadLen > rawBlob.size()) {
                continue;
            }

            const bool typeMatches =
                (blobType == 4U && comp.subType == 0U) ||
                (blobType == 1U && (comp.subType == 1U || comp.subType == 2U));
            if (!typeMatches) {
                continue;
            }

            SReeKeystoreBlobComponent entry;
            entry.subcomponentType = comp.subType;
            entry.encrypted = ((hdrFlags & 0x10000U) != 0U || (hdrFlags & 0x40000U) != 0U);
            entry.blob = rawBlob.substr(0x28, payloadLen);

            if (comp.subType == 0U) {
                const std::string chrPath =
                    fullUserDir + "/." + nsStr + "_chr_" + comp.prefix + "_" + encodedAlias;
                std::string chrBytes;
                if (m_fs->readFileBytes(chrPath, &chrBytes)) {
                    parseLegacyChrCharacteristics(chrBytes, &entry.parameters);
                }
            }

            loaded.push_back(std::move(entry));
        }
    }

    if (loaded.empty()) {
        return false;
    }

    (*m_cacheMap)[key] = std::move(loaded);
    return true;
}

/* ============================================================================
 * CKeystoreDbLoader (`0x140432700`, `0x140432e20`, `0x140435c20`)
 * ============================================================================ */

/* [VA: 0x140435c20 | MOBILeditForensic.exe.c:693323 | FUN_140435c20] */
CKeystoreDbLoader::CKeystoreDbLoader(
    std::shared_ptr<CHostReeFilesystemBridge> fs,
    ReeKeystoreCacheMap *cacheMap,
    std::string keystoreDir)
    : CKeystoreLoaderBase(std::move(fs), cacheMap, std::move(keystoreDir)) {}

CKeystoreDbLoader::~CKeystoreDbLoader() {
    closeSqlite();
}

void CKeystoreDbLoader::closeSqlite() {
    if (m_db != nullptr) {
        sqlite3_close_v2(m_db);
        m_db = nullptr;
    }
    if (m_ownsTempFile && !m_tempSqliteFile.empty()) {
        std::error_code ec;
        std::filesystem::remove(m_tempSqliteFile, ec);
    }
    m_ownsTempFile = false;
    m_tempSqliteFile.clear();
}

bool CKeystoreDbLoader::initialize() {
    closeSqlite();
    if (!m_fs) {
        return false;
    }

    const std::string baseDir = normalizeRelPath(m_keystoreDir);
    const std::string relDbPath = baseDir.empty()
        ? std::string("persistent.sqlite")
        : (baseDir + "/persistent.sqlite");

    std::string sqliteBytes;
    if (!m_fs->readFileBytes(relDbPath, &sqliteBytes) || sqliteBytes.empty()) {
        return false;
    }

    /* Forensic dumps from powered-off Android devices can have a SQLite
     * header whose db_pages count (bytes 28..31) is slightly larger than
     * the on-disk file size (e.g. 141 vs 140 pages after auto_vacuum or
     * unclean shutdown). SQLite refuses to open such files with
     * SQLITE_CORRUPT even when all B-tree pages are intact. Zero-padding
     * the missing tail page(s) in our temporary copy allows read-only
     * queries against the intact tables to succeed. */
    if (sqliteBytes.size() >= 100 &&
        std::memcmp(sqliteBytes.data(), "SQLite format 3\0", 16) == 0) {
        const auto *hdr = reinterpret_cast<const uint8_t *>(sqliteBytes.data());
        uint32_t pageSize = (static_cast<uint32_t>(hdr[16]) << 8) | hdr[17];
        if (pageSize == 1U) {
            pageSize = 65536U;
        }
        const uint32_t dbPages = readBeU32(hdr + 28);
        if (pageSize >= 512U && pageSize <= 65536U &&
            (pageSize & (pageSize - 1U)) == 0U && dbPages > 0U) {
            const uint64_t expectedBytes =
                static_cast<uint64_t>(dbPages) * static_cast<uint64_t>(pageSize);
            if (expectedBytes > sqliteBytes.size() &&
                (expectedBytes - sqliteBytes.size()) <= 16ULL * pageSize) {
                sqliteBytes.resize(static_cast<size_t>(expectedBytes), '\0');
            }
        }
    }

    static std::atomic<uint32_t> s_ksSeq{0};
    std::error_code ec;
    std::filesystem::path tmpDir = std::filesystem::temp_directory_path(ec);
    if (ec) {
        return false;
    }

    m_tempSqliteFile = tmpDir / ("mef_persistent_" + std::to_string(++s_ksSeq) + ".sqlite");
    {
        std::ofstream ofs(m_tempSqliteFile, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open()) {
            return false;
        }
        ofs.write(sqliteBytes.data(), static_cast<std::streamsize>(sqliteBytes.size()));
        if (!ofs.good()) {
            ofs.close();
            std::error_code rmEc;
            std::filesystem::remove(m_tempSqliteFile, rmEc);
            return false;
        }
    }
    m_ownsTempFile = true;

    std::string u8File = m_tempSqliteFile.u8string();
    if (sqlite3_open_v2(u8File.c_str(), &m_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        closeSqlite();
        return false;
    }
    return true;
}

/* [VA: 0x140432700 | MOBILeditForensic.exe.c:691463 | FUN_140432700] */
bool CKeystoreDbLoader::loadKeyParametersForEntryId(
    int64_t keyEntryId,
    std::vector<SReeKeymasterParam> *outParams) {
    if (!m_db || !outParams) {
        return false;
    }

    std::string sql =
        "\n\t\t\t\t\tSELECT\n\t\t\t\t\t\tkp.tag,\n\t\t\t\t\t\tkp.data"
        "\n\t\t\t\t\tFROM keyparameter kp\n\t\t\t\t\tWHERE kp.keyentryid = " +
        std::to_string(keyEntryId);

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql.c_str(), static_cast<int>(sql.size()), &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        SReeKeymasterParam kp;
        kp.tag = static_cast<uint32_t>(sqlite3_column_int64(stmt, 0));
        const uint32_t tagType = kp.tag & 0xF0000000U;

        const void *blobPtr = sqlite3_column_blob(stmt, 1);
        const int blobLen   = sqlite3_column_bytes(stmt, 1);

        if (tagType == 0x80000000U || tagType == 0x90000000U) {
            if (blobPtr && blobLen > 0) {
                kp.blobValue.assign(static_cast<const char *>(blobPtr),
                                    static_cast<size_t>(blobLen));
            }
        } else if (sqlite3_column_type(stmt, 1) == SQLITE_INTEGER) {
            kp.intValue = static_cast<uint64_t>(sqlite3_column_int64(stmt, 1));
        } else if (blobPtr && blobLen == 4) {
            kp.intValue = readLeU32(static_cast<const uint8_t *>(blobPtr));
        } else if (blobPtr && blobLen >= 8) {
            kp.intValue = readLeU64(static_cast<const uint8_t *>(blobPtr));
        }

        outParams->push_back(std::move(kp));
    }

    sqlite3_finalize(stmt);
    return true;
}

bool CKeystoreDbLoader::loadEntry(const SReeKeystoreCompositeKey &key) {
    if (!m_db || !m_cacheMap) {
        return false;
    }

    std::string sql =
        "\n\t\t\t\t\tSELECT\n\t\t\t\t\t\tke.id,\n\t\t\t\t\t\tke.key_type,"
        "\n\t\t\t\t\t\tke.km_uuid,\n\t\t\t\t\t\tbe.subcomponent_type,"
        "\n\t\t\t\t\t\tbe.blob,\n\t\t\t\t\t\tEXISTS(SELECT 1 FROM blobmetadata bm "
        "WHERE bm.blobentryid = be.id and tag != 4) AS encrypted"
        "\n\t\t\t\t\tFROM keyentry ke\n\t\t\t\t\tLEFT JOIN blobentry be "
        "ON be.keyentryid = ke.id\n\t\t\t\t\tWHERE ke.domain = " +
        std::to_string(key.domain) +
        " and ke.namespace = " + std::to_string(key.ns) +
        " and ke.alias = ?";

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql.c_str(), static_cast<int>(sql.size()), &stmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(stmt, 1, key.alias.c_str(), static_cast<int>(key.alias.size()), SQLITE_TRANSIENT);

    std::vector<SReeKeystoreBlobComponent> entries;
    int stepRc = SQLITE_OK;
    while ((stepRc = sqlite3_step(stmt)) == SQLITE_ROW) {
        const int64_t keyEntryId = sqlite3_column_int64(stmt, 0);

        SReeKeystoreBlobComponent comp;
        const void *uuidBlob = sqlite3_column_blob(stmt, 2);
        const int uuidLen    = sqlite3_column_bytes(stmt, 2);
        if (uuidBlob && uuidLen > 0) {
            comp.kmUuid.assign(static_cast<const char *>(uuidBlob),
                               static_cast<size_t>(uuidLen));
        }

        comp.subcomponentType = static_cast<uint32_t>(sqlite3_column_int(stmt, 3));

        const void *blobPtr = sqlite3_column_blob(stmt, 4);
        const int blobLen   = sqlite3_column_bytes(stmt, 4);
        if (blobPtr && blobLen > 0) {
            comp.blob.assign(static_cast<const char *>(blobPtr),
                             static_cast<size_t>(blobLen));
        }

        comp.encrypted = (sqlite3_column_int(stmt, 5) != 0);
        loadKeyParametersForEntryId(keyEntryId, &comp.parameters);
        entries.push_back(std::move(comp));
    }
    sqlite3_finalize(stmt);

    if (entries.empty()) {
        /* Fallback: match by alias alone in case domain/namespace differs across Android 12+ builds */
        std::string fallbackSql =
            "SELECT ke.id, ke.key_type, ke.km_uuid, be.subcomponent_type, be.blob, "
            "EXISTS(SELECT 1 FROM blobmetadata bm WHERE bm.blobentryid = be.id and tag != 4) AS encrypted "
            "FROM keyentry ke LEFT JOIN blobentry be ON be.keyentryid = ke.id "
            "WHERE ke.alias = ?";
        if (sqlite3_prepare_v2(m_db, fallbackSql.c_str(), static_cast<int>(fallbackSql.size()), &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, key.alias.c_str(), static_cast<int>(key.alias.size()), SQLITE_TRANSIENT);
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                const int64_t keyEntryId = sqlite3_column_int64(stmt, 0);
                SReeKeystoreBlobComponent comp;
                const void *uuidBlob = sqlite3_column_blob(stmt, 2);
                const int uuidLen    = sqlite3_column_bytes(stmt, 2);
                if (uuidBlob && uuidLen > 0) {
                    comp.kmUuid.assign(static_cast<const char *>(uuidBlob), static_cast<size_t>(uuidLen));
                }
                comp.subcomponentType = static_cast<uint32_t>(sqlite3_column_int(stmt, 3));
                const void *blobPtr = sqlite3_column_blob(stmt, 4);
                const int blobLen   = sqlite3_column_bytes(stmt, 4);
                if (blobPtr && blobLen > 0) {
                    comp.blob.assign(static_cast<const char *>(blobPtr), static_cast<size_t>(blobLen));
                }
                comp.encrypted = (sqlite3_column_int(stmt, 5) != 0);
                loadKeyParametersForEntryId(keyEntryId, &comp.parameters);
                entries.push_back(std::move(comp));
            }
            sqlite3_finalize(stmt);
        }
    }

    if (entries.empty()) {
        return false;
    }

    (*m_cacheMap)[key] = std::move(entries);
    return true;
}

} // namespace qunlocking
