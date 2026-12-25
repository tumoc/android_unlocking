/*
 * mtk/MtkDaLoader.cpp
 * Implementation of include/qunlocking/mtk/mtk_daloader.h
 * (mtk_daloader.py DAloader: flashmode selection, DA hash utilities, flash
 * read/write/format dispatch over the three protocol sessions, partition
 * helpers, peek/poke, Ext-layer hooks and the `.state` persistence pair).
 */
#include "qunlocking/mtk/mtk_daloader.h"

#include "qunlocking/qt_ghidra_compat.h"
#include "../runtime/cng_primitives.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <system_error>

namespace qunlocking {
namespace mtk {

namespace {

/* JSON kind tags (qt_minimal_runtime.cpp `JsonKind`). */
constexpr uint32_t kJsonNullTag      = 0u;   /* null                        */
constexpr uint32_t kJsonBoolTag       = 1u;
constexpr uint32_t kJsonNumberTag     = 2u;
constexpr uint32_t kJsonStringTag      = 3u;
constexpr uint32_t kJsonArrayTag       = 4u;
constexpr uint32_t kJsonObjectTag      = 5u;

/* QJsonValue with a wide (uint64) number payload: QJsonValue has no uint64
 * constructor, so the kJsonNumber `data` field is set directly. */
QJsonValue wideNumber(const uint64_t v) {
    QJsonValue n;
    n.data = v;
    n.t = kJsonNumberTag;
    return n;
}

QJsonValue jsonNull() {
    QJsonValue n; /* t == 0 == kJsonNull */
    return n;
}

std::string jsonStr(const QJsonValue &v) {
    if (v.t != kJsonStringTag || !v.b) return std::string();
    const QString s = v.toString();
    const QByteArray ba = s.toUtf8();
    if (ba.isEmpty()) return std::string();
    return std::string(ba.data(), static_cast<size_t>(ba.size()));
}

std::string bytesToHexLower(const std::vector<uint8_t> &data) {
    static const char kHexDigits[] = "0123456789abcdef";
    std::string out;
    out.reserve(data.size() * 2);
    for (const uint8_t b : data) {
        out.push_back(kHexDigits[b >> 4]);
        out.push_back(kHexDigits[b & 0xF]);
    }
    return out;
}

std::vector<uint8_t> hexToBytes(const std::string &hex) {
    auto nibble = [](const char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    std::vector<uint8_t> out;
    out.reserve(hex.size() / 2);
    for (size_t i = 0; i + 1 < hex.size(); i += 2) {
        const int hi = nibble(hex[i]);
        const int lo = nibble(hex[i + 1]);
        if (hi < 0 || lo < 0) break;
        out.push_back(static_cast<uint8_t>((hi << 4) | lo));
    }
    return out;
}

/* Python slice semantics (`data[start:stop]`): negative indices wrap around
 * the end, out-of-range bounds clamp, stop < start yields empty. */
std::vector<uint8_t> pySlice(const std::vector<uint8_t> &data,
                            int64_t start, int64_t stop) {
    const int64_t n = static_cast<int64_t>(data.size());
    if (start < 0) start += n;
    if (start < 0) start = 0;
    if (start > n)  start = n;
    if (stop < 0) stop += n;
    if (stop < 0) stop = 0;
    if (stop > n)  stop = n;
    if (stop < start) stop = start;
    return std::vector<uint8_t>(data.begin() + static_cast<ptrdiff_t>(start),
                                data.begin() + static_cast<ptrdiff_t>(stop));
}

/* `bytes.find(needle)` -> first index or -1. */
int64_t findBytes(const std::vector<uint8_t> &haystack,
                 const uint8_t *needle, size_t needleLen) {
    if (needleLen == 0 || haystack.size() < needleLen) return -1;
    for (size_t i = 0; i + needleLen <= haystack.size(); ++i) {
        if (std::memcmp(haystack.data() + i, needle, needleLen) == 0)
            return static_cast<int64_t>(i);
    }
    return -1;
}

bool readFileAll(const std::string &path, std::vector<uint8_t> &out) {
    std::ifstream rf(path, std::ios::binary);
    if (!rf) return false;
    out.assign((std::istreambuf_iterator<char>(rf)),
              std::istreambuf_iterator<char>());
    return true;
}

uint64_t ceilTo512(const uint64_t v) {
    return (v + 511ULL) & ~0x1FFULL;
}

/* C++ session + MtkPlugin.cpp:1630 convention: 1 = eMMC, 4 = UFS. Python
 * packs the RAW DaStorage value on the wire (emmc=1, ufs=0x30); the session
 * wire layer expects the collapsed 1/4 encoding. */
uint32_t xflashStorageType(const uint32_t rawStorage) {
    return (rawStorage == static_cast<uint32_t>(EMtkDaStorage::Ufs)) ? 4U : 1U;
}

} // namespace

CDaLoader::CDaLoader(IMtkUsbTransport &transport, SMtkClientConfig &config,
                    CDaConfig &daConfig)
    : m_transport(transport), m_config(config), m_daConfig(daConfig),
      m_xflash(transport), m_legacy(transport), m_xml(transport) {
}

/* ============================================================================
 * Logging (LogBase funnel; mirrors CMtkPreloader)
 * ========================================================================== */

void CDaLoader::info(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CDaLoader::warning(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CDaLoader::error(const std::string &msg) const {
    m_lastError = msg;
    if (m_logFn) m_logFn(msg);
}

std::string CDaLoader::toLowerAscii(const std::string &s) {
    std::string out = s;
    for (char &c : out)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

/* ============================================================================
 * Strict Read-Only policy
 * ========================================================================== */

bool CDaLoader::isStrictReadOnly() const {
    return m_xflash.isStrictReadOnly();
}

void CDaLoader::setStrictReadOnly(const bool strict) {
    m_xflash.setStrictReadOnly(strict);
    m_legacy.setStrictReadOnly(strict);
    m_xml.setStrictReadOnly(strict);
}

/* ============================================================================
 * set_da / flashmode selection (mtk_daloader.py:238)
 * ========================================================================== */

void CDaLoader::setDa() {
    m_flashMode = EMtkDaMode::Legacy;

    if (m_config.plcap.has_value()) {
        constexpr uint32_t kPlCap0XflashSupport = 0x1U << 0;
        const uint32_t cap0 = (*m_config.plcap)[0];
        if ((cap0 & kPlCap0XflashSupport) == kPlCap0XflashSupport &&
            m_config.blVer > 1) {
            m_flashMode = EMtkDaMode::XFlash;
        }
    }

    /* mtk_daloader.py:245-249 -- `chipconfig.damode` None compares unequal to
     * every DAmode (modelled via value_or(Legacy)); a plcap-selected XFLASH
     * therefore survives when damode is neither XFLASH nor XML/v6. */
    const EMtkDaMode damode = m_config.chipConfig.damode.value_or(EMtkDaMode::Legacy);
    if (damode == EMtkDaMode::XFlash) {
        m_flashMode = EMtkDaMode::XFlash;
    } else if (damode == EMtkDaMode::Xml ||
               (m_daConfig.daLoader() != nullptr && m_daConfig.daLoader()->isV6)) {
        m_flashMode = EMtkDaMode::Xml;
    }
    /* The Python tail (DAXFlash/DALegacy/DAXML + Ext construction) maps onto
     * the three member sessions + SMtkDaLoaderExtHooks; only m_flashMode is
     * resolved here. */
}

/* ============================================================================
 * Storage resolution (shared by the flash dispatch methods)
 * ========================================================================== */

bool CDaLoader::resolveStorage(const std::optional<std::string> &partType,
                              uint64_t length,
                              SMtkStoragePartInfo &outPart,
                              SMtkLegacyPartInfo &outLegacy) {
    if (m_flashMode.has_value() &&
        (*m_flashMode == EMtkDaMode::XFlash || *m_flashMode == EMtkDaMode::Xml)) {
        outPart = m_daConfig.storage().getStorage(partType, length);
        return outPart.valid;
    }
    /* LEGACY: always resolves (unknown parttype keeps partType nullopt). */
    outLegacy = m_daConfig.legacyStorage().partitionTypeAndSize(
        m_daConfig.storage(), partType, length);
    return true;
}

/* ============================================================================
 * Hash utilities (mtk_daloader.py:90-162)
 *
 * Tuple-order quirk: `calc_da_hash` returns (hashmode, idx) while
 * `find_da_hash_v5/v6` return (idx, hashmode) -- each C++ helper keeps its
 * function's own order and `computeHashPos` re-assembles them.
 * ========================================================================== */

void CDaLoader::calcDaHash(const std::vector<uint8_t> &da1,
                          const std::vector<uint8_t> &da2,
                          int &outHashMode, int &outIdx) {
    uint8_t digest[32];
    /* MD5 */
    if (qunlocking_cng::computeHash(qunlocking_cng::kHashMd5,
                                    da2.data(), da2.size(), digest, 16)) {
        const int64_t idx = findBytes(da1, digest, 16);
        if (idx >= 0) {
            outHashMode = 0;
            outIdx = static_cast<int>(idx);
            return;
        }
    }
    /* SHA1 */
    if (qunlocking_cng::computeHash(qunlocking_cng::kHashSha1,
                                    da2.data(), da2.size(), digest, 20)) {
        const int64_t idx = findBytes(da1, digest, 20);
        if (idx >= 0) {
            outHashMode = 1;
            outIdx = static_cast<int>(idx);
            return;
        }
    }
    /* SHA256 */
    if (qunlocking_cng::computeHash(qunlocking_cng::kHashSha256,
                                    da2.data(), da2.size(), digest, 32)) {
        const int64_t idx = findBytes(da1, digest, 32);
        if (idx >= 0) {
            outHashMode = 2;
            outIdx = static_cast<int>(idx);
            return;
        }
    }
    outHashMode = -1;
    outIdx = -1;
}

bool CDaLoader::findDaHashV6(const std::vector<uint8_t> &da1, const uint32_t sigLen,
                            int &outIdx, int &outHashMode) {
    const int64_t pos = static_cast<int64_t>(da1.size()) -
                       static_cast<int64_t>(sigLen) - 0x30;
    const std::vector<uint8_t> hash = pySlice(da1, pos, pos + 0x30);
    /* `_hash[-4:] == b"\x00\x00\x00\x00"` (short slices stay short in Python
     * and never match the 4-zero comparison). */
    if (hash.size() >= 4 &&
        hash[hash.size() - 4] == 0 && hash[hash.size() - 3] == 0 &&
        hash[hash.size() - 2] == 0 && hash[hash.size() - 1] == 0) {
        outIdx = static_cast<int>(pos);
        outHashMode = 2;
        return true;
    }
    outIdx = -1;
    outHashMode = -1;
    return false;
}

bool CDaLoader::findDaHashV5(const std::vector<uint8_t> &da1,
                            int &outIdx, int &outHashMode) const {
    static const uint8_t kMarker[] = "MMU MAP: VA";
    const int64_t idx1 = findBytes(da1, kMarker, sizeof(kMarker) - 1);
    if (idx1 >= 0) {
        /* `da1[idx1 - 0x30:idx1]` -- negative start wraps (pySlice). */
        const std::vector<uint8_t> hashed = pySlice(da1, idx1 - 0x30, idx1);
        if (hashed.size() >= 4 &&
            hashed[hashed.size() - 4] == 0 && hashed[hashed.size() - 3] == 0 &&
            hashed[hashed.size() - 2] == 0 && hashed[hashed.size() - 1] == 0) {
            /* debug("SHA256(...)") -- no debug channel; skipped. */
            outIdx = static_cast<int>(idx1 - 0x30);
            outHashMode = 2;
        } else {
            outIdx = static_cast<int>(idx1 - 0x14);
            outHashMode = 1;
        }
        return true;
    }
    /* debug("Error: No hash found") -- skipped. */
    outIdx = -1;
    outHashMode = -1;
    return false;
}

SMtkDaHashResult CDaLoader::computeHashPos(const std::vector<uint8_t> &da1,
                                          const std::vector<uint8_t> &da2,
                                          const uint32_t da1SigLen,
                                          const uint32_t da2SigLen,
                                          const bool v6) const {
    SMtkDaHashResult r;
    int64_t hashlen = static_cast<int64_t>(da2.size()) - static_cast<int64_t>(da2SigLen);
    int hashMode = 0;
    int idx = -1;

    calcDaHash(da1, pySlice(da2, 0, hashlen), hashMode, idx);
    if (idx == -1) {
        hashlen = static_cast<int64_t>(da2.size());
        calcDaHash(da1, pySlice(da2, 0, hashlen), hashMode, idx);
        if (idx == -1 && !v6) {
            hashlen = static_cast<int64_t>(da2.size()) - static_cast<int64_t>(da2SigLen);
            /* (idx, hashmode) order -- find_da_hash_v5 tuple. */
            findDaHashV5(da1, idx, hashMode);
            /* v5 not found: Python still returns (idx, hashmode, hashlen)
             * with (-1, -1) and NO error. */
        } else if (idx == -1 && v6) {
            hashlen = static_cast<int64_t>(da2.size()) - static_cast<int64_t>(da2SigLen);
            findDaHashV6(da1, da1SigLen, idx, hashMode);
            if (idx == -1) {
                error("Hash computation failed.");
                r.idx = -1;
                r.hashMode = -1;
                r.hashLen = 0;
                r.ok = false;
                return r;
            }
        }
    }
    r.idx = idx;
    r.hashMode = hashMode;
    r.hashLen = (hashlen >= 0) ? static_cast<size_t>(hashlen) : 0;
    r.ok = true;
    return r;
}

std::vector<uint8_t> CDaLoader::fixHash(const std::vector<uint8_t> &da1,
                                       const std::vector<uint8_t> &da2,
                                       const size_t hashPos, const int hashMode,
                                       const size_t hashLen) {
    std::vector<uint8_t> out = da1; /* Python `bytearray(da1)` copy */
    uint8_t digest[32];
    size_t digestLen = 0;
    qunlocking_cng::HashAlg alg = qunlocking_cng::kHashMd5;
    switch (hashMode) {
    case 0: alg = qunlocking_cng::kHashMd5;    digestLen = 16; break;
    case 1: alg = qunlocking_cng::kHashSha1;   digestLen = 20; break;
    case 2: alg = qunlocking_cng::kHashSha256; digestLen = 32; break;
    default: return out; /* mode -1: unchanged copy */
    }
    const std::vector<uint8_t> sub = pySlice(da2, 0, static_cast<int64_t>(hashLen));
    if (!qunlocking_cng::computeHash(alg, sub.data(), sub.size(), digest, digestLen))
        return out;
    /* `da1[hashpos:hashpos+len(dahash)] = dahash` -- bytearray slice assign;
     * overflow beyond the buffer extends (zero-filled gap; Python would keep
     * the tail -- unrealistic edge, da1 is patched at a known position). */
    const size_t end = (hashPos <= SIZE_MAX - digestLen) ? (hashPos + digestLen) : out.size();
    if (hashPos > SIZE_MAX - digestLen)
        return out;
    if (end > out.size()) out.resize(end, 0);
    std::memcpy(out.data() + hashPos, digest, digestLen);
    return out;
}

/* ============================================================================
 * Partition table (always the "GPT" category)
 * ========================================================================== */

bool CDaLoader::getGpt(std::vector<SMtkGptPartition> &outParts,
                      const std::optional<std::string> &partType,
                      const uint32_t sectorSize) {
    if (!m_flashMode.has_value()) {
        error("Flashmode is not set; call set_da()/reinit() first.");
        return false;
    }
    SMtkStoragePartInfo part;
    SMtkLegacyPartInfo legacy;
    /* Probe the wire parameters with a 2-sector length (GPT header + first
     * entry block), then let the session parse the table. */
    if (!resolveStorage(partType, 2ULL * sectorSize, part, legacy)) {
        error("getGpt: storage/parttype resolution failed.");
        return false;
    }

    switch (*m_flashMode) {
    case EMtkDaMode::XFlash:
        return m_xflash.readGptPartitions(outParts, sectorSize,
                                          xflashStorageType(part.storage),
                                          static_cast<uint32_t>(part.enumPartType));
    case EMtkDaMode::Xml:
        return m_xml.readGptPartitions(outParts, sectorSize, part.xmlPartType);
    default:
        return m_legacy.readGptPartitions(outParts, sectorSize,
                                         static_cast<uint8_t>(legacy.partType.value_or(0)));
    }
}

bool CDaLoader::detectPartition(const std::string &partitionName,
                               const std::optional<std::string> &partType,
                               const uint32_t sectorSize, bool &outFound,
                               std::vector<SMtkGptPartition> &outParts,
                               SMtkGptPartition *outMatch) {
    outFound = false;
    outParts.clear();
    if (!getGpt(outParts, partType, sectorSize))
        return false; /* Python [False, []] */
    const std::string want = toLowerAscii(partitionName);
    for (const SMtkGptPartition &p : outParts) {
        if (toLowerAscii(p.name) == want) {
            outFound = true;
            if (outMatch) *outMatch = p;
            return true;
        }
    }
    return false; /* [False, fpartitions] -- outParts still holds every entry */
}

bool CDaLoader::getPartitionData(std::vector<SMtkGptPartition> &outParts,
                                const std::optional<std::string> &partType,
                                const uint32_t sectorSize) {
    return getGpt(outParts, partType, sectorSize);
}

/* ============================================================================
 * Flash read / write / format dispatch
 * ========================================================================== */

bool CDaLoader::readFlash(const uint64_t addr, const uint64_t length,
                         const std::string &filename,
                         const std::optional<std::string> &partType,
                         std::vector<uint8_t> *outBuffer) {
    if (!m_flashMode.has_value()) {
        error("Flashmode is not set; call set_da()/reinit() first.");
        return false;
    }
    const bool toFile = !filename.empty();
    if (!toFile && outBuffer == nullptr) {
        error("readFlash: outBuffer is null in buffer mode.");
        return false;
    }

    SMtkStoragePartInfo part;
    SMtkLegacyPartInfo legacy;

    if (*m_flashMode == EMtkDaMode::XFlash) {
        if (!resolveStorage(partType, length, part, legacy)) {
            error("Error on reading flash: storage/parttype resolution failed.");
            return false;
        }
        const uint32_t storageType = xflashStorageType(part.storage);
        const uint32_t pt = static_cast<uint32_t>(part.enumPartType);
        if (toFile) {
            /* The session owns resume/sparse handling (NTFS sparse removal,
             * 0x10000-aligned resume, skip-when-complete). */
            return m_xflash.readFlashToFile(addr, part.length, filename,
                                           /*allowResume=*/true, storageType, pt);
        }
        return m_xflash.readFlashToBuffer(addr, part.length, *outBuffer,
                                          storageType, pt);
    }

    if (*m_flashMode == EMtkDaMode::Xml) {
        if (!resolveStorage(partType, length, part, legacy)) {
            error("Error on reading flash: storage/parttype resolution failed.");
            return false;
        }
        if (toFile)
            return m_xml.readFlashToFile(addr, part.length, filename,
                                        part.xmlPartType);
        return m_xml.readFlashToBuffer(addr, part.length, *outBuffer,
                                       part.xmlPartType);
    }

    /* LEGACY -- the resolved length replaces the request (Python unpacks
     * `length, parttype = partitiontype_and_size(...)` first). */
    resolveStorage(partType, length, part, legacy);
    const uint64_t rlength = legacy.length;
    const uint8_t pt = static_cast<uint8_t>(legacy.partType.value_or(0));
    const bool ok = toFile
        ? m_legacy.readFlashToFile(addr, rlength, filename, pt)
        : m_legacy.readFlashToBuffer(addr, rlength, *outBuffer, pt);
    if (ok) {
        /* Python side effect (dalegacy_lib.readflash @1155/@1197):
         * `self.daconfig.readsize = self.daconfig.storage.flashsize`. */
        m_daConfig.setReadsize(m_daConfig.storage().flashSize.value_or(0));
    }
    return ok;
}

bool CDaLoader::writeFlash(const uint64_t addr, const uint64_t length,
                          const std::string &filename, const uint64_t offset,
                          const std::optional<std::string> &partType,
                          const std::vector<uint8_t> *wdata) {
    if (!m_flashMode.has_value()) {
        error("Flashmode is not set; call set_da()/reinit() first.");
        return false;
    }
    const bool toFile = !filename.empty();

    if (*m_flashMode == EMtkDaMode::XFlash) {
        /* xflash_lib.writeflash @904-920: file clamp -> unconditional 512-pad
         * -> getStorage -> `length = min(length, plength)`. */
        uint64_t wlength = length;
        if (toFile) {
            std::error_code ec;
            const auto fsize = std::filesystem::file_size(filename, ec);
            if (ec) {
                error("Filename doesn't exists: " + filename +
                      ", aborting flash write.");
                return false;
            }
            wlength = (std::min)(static_cast<uint64_t>(fsize), length);
        }
        wlength = ceilTo512(wlength);
        SMtkStoragePartInfo part;
        SMtkLegacyPartInfo legacy;
        if (!resolveStorage(partType, wlength, part, legacy)) {
            error("Error on writing flash: storage/parttype resolution failed.");
            return false;
        }
        wlength = (std::min)(wlength, part.length);
        const uint32_t storageType = xflashStorageType(part.storage);
        const uint32_t pt = static_cast<uint32_t>(part.enumPartType);
        if (toFile)
            return m_xflash.writeFlashFromFile(addr, wlength, filename,
                                              m_writeAuth, offset,
                                              storageType, pt);
        if (wdata == nullptr) {
            error("writeFlash: wdata is null in buffer mode.");
            return false;
        }
        /* Buffer path: zero-filled buffer of the resolved length, copy the
         * available prefix (Python slices wdata[pos:pos+dsize] per chunk and
         * zero-pads the tail; the session pads internally as well). */
        if (wlength == 0 && !wdata->empty())
            wlength = (std::min)(ceilTo512(wdata->size()), part.length);
        if (wlength > 256ULL * 1024ULL * 1024ULL) {
            error("writeFlash: buffer write length exceeds 256 MiB safety cap.");
            return false;
        }
        std::vector<uint8_t> buf(static_cast<size_t>(wlength), 0);
        const size_t srcOff = (offset < wdata->size()) ? static_cast<size_t>(offset) : wdata->size();
        const size_t cp = (std::min)(wdata->size() - srcOff, static_cast<size_t>(wlength));
        if (cp != 0) std::memcpy(buf.data(), wdata->data() + srcOff, cp);
        return m_xflash.writeFlash(addr, buf.data(), buf.size(), m_writeAuth,
                                   storageType, pt);
    }

    if (*m_flashMode == EMtkDaMode::Xml) {
        /* xml_lib.writeflash @951-970: the 512-pad happens ONLY in the
         * filename branch; getStorage's resolved `rlength` is unused (wire
         * mem_length stays the padded length). */
        uint64_t wlength = length;
        if (toFile) {
            std::error_code ec;
            const auto fsize = std::filesystem::file_size(filename, ec);
            if (ec) {
                error("Filename doesn't exists: " + filename +
                      ", aborting flash write.");
                return false;
            }
            wlength = (std::min)(static_cast<uint64_t>(fsize), length);
            wlength = ceilTo512(wlength);
        }
        SMtkStoragePartInfo part;
        SMtkLegacyPartInfo legacy;
        if (!resolveStorage(partType, wlength, part, legacy)) {
            error("Error on writing flash: storage/parttype resolution failed.");
            return false;
        }
        if (toFile)
            return m_xml.writeFlashFromFile(addr, wlength, filename,
                                            m_writeAuth, offset,
                                            part.xmlPartType);
        if (wdata == nullptr) {
            error("writeFlash: wdata is null in buffer mode.");
            return false;
        }
        /* Upload the ENTIRE wdata -- the session pads internally
         * (alignedLen = ceil512; the FILE-SIZE ack value is alignedLen). */
        return m_xml.writeFlash(addr, wdata->data(), wdata->size(),
                                m_writeAuth, part.xmlPartType);
    }

    /* LEGACY -- dalegacy_lib.sdmmc_write_data @984: legacy storage resolution
     * FIRST, then the storage byte derived from the CStorage flashtype. */
    SMtkStoragePartInfo part;
    SMtkLegacyPartInfo legacy;
    resolveStorage(partType, length, part, legacy);
    uint64_t wlength = legacy.length;
    const std::string flashtype = m_daConfig.storage().flashType.value_or(std::string());
    uint8_t storage = 0x01; /* EMMC default */
    if (flashtype == "sdc")       storage = 0x02; /* SDMMC */
    else if (flashtype == "ufs")  storage = 0x30; /* UFS   */
    else if (flashtype == "nor")   storage = 0x20; /* NOR   */
    else if (flashtype == "nand")  storage = 0x10; /* NAND  */
    const uint8_t pt = static_cast<uint8_t>(legacy.partType.value_or(0));
    if (toFile) {
        std::error_code ec;
        const auto fsize = std::filesystem::file_size(filename, ec);
        if (ec) {
            error("Filename doesn't exists: " + filename +
                  ", aborting flash write.");
            return false;
        }
        wlength = (std::min)(static_cast<uint64_t>(fsize), wlength);
        wlength = ceilTo512(wlength);
        return m_legacy.writeFlashFromFile(addr, wlength, filename, m_writeAuth,
                                           offset, pt, storage);
    }
    if (wdata == nullptr) {
        error("writeFlash: wdata is null in buffer mode.");
        return false;
    }
    if (length == 0 && !wdata->empty())
        wlength = ceilTo512(wdata->size());
    if (wlength > 256ULL * 1024ULL * 1024ULL) {
        error("writeFlash: buffer write length exceeds 256 MiB safety cap.");
        return false;
    }
    std::vector<uint8_t> buf(static_cast<size_t>(wlength), 0);
    const size_t srcOff = (offset < wdata->size()) ? static_cast<size_t>(offset) : wdata->size();
    const size_t cp = (std::min)(wdata->size() - srcOff, static_cast<size_t>(wlength));
    if (cp != 0) std::memcpy(buf.data(), wdata->data() + srcOff, cp);
    return m_legacy.writeFlash(addr, buf.data(), buf.size(), m_writeAuth,
                               pt, storage);
}

bool CDaLoader::formatFlash(const uint64_t addr, const uint64_t length,
                           const std::optional<std::string> &partType) {
    if (!m_flashMode.has_value()) {
        error("Flashmode is not set; call set_da()/reinit() first.");
        return false;
    }
    SMtkStoragePartInfo part;
    SMtkLegacyPartInfo legacy;

    if (*m_flashMode == EMtkDaMode::XFlash) {
        if (!resolveStorage(partType, length, part, legacy)) {
            error("Error on format: storage/parttype resolution failed.");
            return false;
        }
        return m_xflash.formatFlash(addr, part.length, m_writeAuth,
                                    xflashStorageType(part.storage),
                                    static_cast<uint32_t>(part.enumPartType));
    }

    if (*m_flashMode == EMtkDaMode::Xml) {
        if (!resolveStorage(partType, length, part, legacy)) {
            error("Error on format: storage/parttype resolution failed.");
            return false;
        }
        return m_xml.formatFlash(addr, part.length, m_writeAuth,
                                part.xmlPartType);
    }

    /* LEGACY -- dalegacy_lib.formatflash @1095: emmc only (the Python body
     * falls through to an implicit None for other flashtypes; no log). */
    resolveStorage(partType, length, part, legacy);
    if (m_daConfig.storage().flashType.value_or(std::string()) != "emmc")
        return false;
    return m_legacy.formatFlash(addr, legacy.length, m_writeAuth,
                               static_cast<uint8_t>(legacy.partType.value_or(0)),
                               /*storageType=*/0x02U);
}

uint32_t CDaLoader::getPacketLength() {
    if (m_flashMode.has_value() && *m_flashMode == EMtkDaMode::XFlash) {
        uint32_t writeLen = 0;
        uint32_t readLen = 0;
        /* Python unpack "<II" -> write first, read second; DAloader returns
         * the READ packet length (xflash_lib.get_packet_length @631). */
        if (m_xflash.queryPacketLength(writeLen, readLen))
            return readLen;
        /* Query failure: Python `pt.read_packet_length` on None would raise;
         * modelled lenient with the readflash fallback (xflash_lib.py:766). */
        return 0x100000U;
    }
    return 512;
}

/* ============================================================================
 * peek / poke (Ext hooks)
 * ========================================================================== */

std::vector<uint8_t> CDaLoader::peek(const uint32_t addr, const uint32_t length,
                                    const bool registers) {
    if (registers)
        return peekReg(addr, length);
    if (!m_flashMode.has_value())
        return std::vector<uint8_t>(); /* Python None */
    if (!m_hooks.customRead)
        return std::vector<uint8_t>();
    return m_hooks.customRead(addr, length, registers);
}

std::vector<uint8_t> CDaLoader::peekReg(const uint32_t addr, const uint32_t length) {
    if (length == 0)
        return std::vector<uint8_t>(); /* Python `length <= 0 -> b""` */
    if (!m_flashMode.has_value())
        return std::vector<uint8_t>(); /* Python None */
    if (!m_hooks.customReadReg)
        return std::vector<uint8_t>();

    /* mtk_daloader.peek_reg @361: 4-byte aligned read + tail slice. */
    const uint32_t alignedAddr = addr & ~0x3U;
    const uint32_t addrOffset = addr - alignedAddr;
    const uint32_t alignedLength = (addrOffset + length + 3U) & ~0x3U;
    std::vector<uint8_t> data = m_hooks.customReadReg(alignedAddr, alignedLength);

    const uint64_t start64 = addrOffset;
    const uint64_t stop64 = static_cast<uint64_t>(addrOffset) + length;
    const size_t start = static_cast<size_t>((std::min)(start64, static_cast<uint64_t>(data.size())));
    const size_t stop64c = static_cast<size_t>((std::min)(stop64, static_cast<uint64_t>(data.size())));
    const size_t stop = (stop64c > start) ? stop64c : start;
    return std::vector<uint8_t>(data.begin() + static_cast<ptrdiff_t>(start),
                                data.begin() + static_cast<ptrdiff_t>(stop));
}

bool CDaLoader::poke(const uint32_t addr, const std::vector<uint8_t> &data,
                    const bool registers) {
    if (!m_flashMode.has_value())
        return false;
    if (registers)
        return m_hooks.customWriteRegister
            ? m_hooks.customWriteRegister(addr, data) : false;
    return m_hooks.customWrite ? m_hooks.customWrite(addr, data) : false;
}

/* ============================================================================
 * Ext-layer dispatch (hooks; empty hook -> Python None / no-op default)
 * ========================================================================== */

bool CDaLoader::readRpmb(const std::string &filename,
                        const std::optional<std::string> &sector,
                        const std::optional<std::string> &sectors) {
    const uint64_t sec = strToInt(sector);
    const uint64_t secs = strToInt(sectors);
    if (m_flashMode.has_value() &&
        (*m_flashMode == EMtkDaMode::XFlash || *m_flashMode == EMtkDaMode::Xml)) {
        return m_hooks.readRpmb ? m_hooks.readRpmb(filename, sec, secs) : false;
    }
    error("Device is not in xflash/xml mode, cannot run read rpmb cmd.");
    return false;
}

bool CDaLoader::writeRpmb(const std::string &filename,
                         const std::optional<std::string> &sector,
                         const std::optional<std::string> &sectors) {
    const uint64_t sec = strToInt(sector);
    const uint64_t secs = strToInt(sectors);
    if (m_flashMode.has_value() &&
        (*m_flashMode == EMtkDaMode::XFlash || *m_flashMode == EMtkDaMode::Xml)) {
        return m_hooks.writeRpmb ? m_hooks.writeRpmb(filename, sec, secs) : false;
    }
    error("Device is not in xflash/xml mode, cannot run write rpmb cmd.");
    return false;
}

bool CDaLoader::eraseRpmb(const std::optional<std::string> &sector,
                         const std::optional<std::string> &sectors) {
    const uint64_t sec = strToInt(sector);
    const uint64_t secs = strToInt(sectors);
    if (m_flashMode.has_value() &&
        (*m_flashMode == EMtkDaMode::XFlash || *m_flashMode == EMtkDaMode::Xml)) {
        return m_hooks.eraseRpmb ? m_hooks.eraseRpmb(sec, secs) : false;
    }
    error("Device is not in xflash/xml mode, cannot run erase rpmb cmd.");
    return false;
}

bool CDaLoader::authRpmb(const std::vector<uint8_t> *rpmbKey) {
    if (m_flashMode.has_value() &&
        (*m_flashMode == EMtkDaMode::XFlash || *m_flashMode == EMtkDaMode::Xml)) {
        return m_hooks.authRpmb ? m_hooks.authRpmb(rpmbKey) : false;
    }
    /* Copy-paste bug kept: the auth branch reports the *erase* message. */
    error("Device is not in xflash/xml mode, cannot run erase rpmb cmd.");
    return false;
}

bool CDaLoader::nvItem(const SMtkDaLoaderExtHooks::SNvItemArgs &args) {
    if (!m_flashMode.has_value())
        return false;
    /* XFLASH/XML only -- LEGACY and unset fall through both Python branches
     * (implicit None). */
    if (*m_flashMode != EMtkDaMode::XFlash && *m_flashMode != EMtkDaMode::Xml)
        return false;

    SMtkDaLoaderExtHooks::SNvItemArgs a = args;
    std::vector<uint8_t> fileData;
    if (args.data != nullptr && !args.data->empty()) {
        a.data = args.data;
    } else if (!args.filename.empty()) {
        if (!readFileAll(args.filename, fileData)) {
            error("Error: Cannot open nvitem file: " + args.filename);
            return false;
        }
        a.data = &fileData;
    } else {
        return false; /* neither `if data` nor `elif filename` fired */
    }
    return m_hooks.nvItem ? m_hooks.nvItem(a) : false;
}

std::vector<uint8_t> CDaLoader::encryptNvItem(const std::vector<uint8_t> &data,
                                             const bool encrypt,
                                             const std::vector<uint8_t> *otp,
                                             const std::vector<uint8_t> *seed,
                                             const std::vector<uint8_t> *aesKey) {
    if (!m_flashMode.has_value())
        return std::vector<uint8_t>();
    /* XFLASH: upstream calls `self.xmlft.encrypt_nvitem(...)` while xmlft is
     * still None in XFLASH mode (AttributeError) -> modelled as empty. */
    if (*m_flashMode != EMtkDaMode::Xml)
        return std::vector<uint8_t>();
    if (!m_hooks.encryptNvItem)
        return std::vector<uint8_t>();
    return m_hooks.encryptNvItem(data, encrypt, otp, seed, aesKey);
}

bool CDaLoader::seccfg(const uint32_t lockFlag, const bool critical) {
    if (!m_flashMode.has_value())
        return false;
    return m_hooks.seccfg ? m_hooks.seccfg(lockFlag, critical) : false;
}

std::vector<uint8_t> CDaLoader::keys() {
    if (!m_flashMode.has_value())
        return std::vector<uint8_t>();
    return m_hooks.generateKeys ? m_hooks.generateKeys() : std::vector<uint8_t>();
}

std::vector<uint8_t> CDaLoader::keyserver() {
    if (!m_flashMode.has_value())
        return std::vector<uint8_t>();
    return m_hooks.keyServer ? m_hooks.keyServer() : std::vector<uint8_t>();
}

std::vector<uint8_t> CDaLoader::readFuses() {
    /* XFLASH/LEGACY branches are `pass` (None); only XML reads fuses. */
    if (!m_flashMode.has_value() || *m_flashMode != EMtkDaMode::Xml)
        return std::vector<uint8_t>();
    return m_hooks.readFuses ? m_hooks.readFuses() : std::vector<uint8_t>();
}

bool CDaLoader::dumpBrom(const std::string &filename) {
    /* Python opens the file BEFORE the flashmode dispatch (`rm` stays None
     * and the loop crashes on the first rm() call); C++ gates first -- the
     * file is not created when no mode/hook is available (documented
     * deviation). */
    if (!m_flashMode.has_value())
        return false;
    if (!m_hooks.readMem)
        return false;

    std::ofstream wf(filename, std::ios::binary);
    if (!wf) {
        error("Cannot open dump file: " + filename);
        return false;
    }
    for (uint32_t addr = 0x0; addr < 0x200000U; addr += 0x40U) {
        const std::vector<uint32_t> words = m_hooks.readMem(addr, 0x10U);
        if (words.empty()) {
            error("dumpBrom: readMem returned empty at " + std::to_string(addr));
            return false;
        }
        for (const uint32_t w : words) {
            /* `int.to_bytes(val, 4, 'little')` per word. */
            const uint8_t b[4] = {
                static_cast<uint8_t>(w & 0xFFU),
                static_cast<uint8_t>((w >> 8) & 0xFFU),
                static_cast<uint8_t>((w >> 16) & 0xFFU),
                static_cast<uint8_t>((w >> 24) & 0xFFU),
            };
            if (!wf.write(reinterpret_cast<const char *>(b), 4)) {
                error("dumpBrom: write failed for " + filename);
                return false;
            }
        }
    }
    return wf.good();
}

bool CDaLoader::patchDa2(std::vector<uint8_t> &da2) {
    if (!m_flashMode.has_value())
        return false;
    return m_hooks.patchDa2 ? m_hooks.patchDa2(da2) : false;
}

/* ============================================================================
 * DA-level upload / boot / shutdown / meta
 * ========================================================================== */

bool CDaLoader::upload() {
    return m_hooks.uploadDa1 ? m_hooks.uploadDa1() : false;
}

bool CDaLoader::uploadDa(const std::optional<std::vector<uint8_t>> &preloader) {
    /* mtk_daloader.upload_da @323: setup() first (its return is ignored in
     * Python), then EMI extraction, then set_da(), then da.upload_da(). */
    m_daConfig.setup();
    if (preloader.has_value())
        m_daConfig.extractEmi(preloader->data(), preloader->size());
    else
        m_daConfig.extractEmi(nullptr, 0);
    setDa();
    return m_hooks.uploadDa ? m_hooks.uploadDa() : false;
}

bool CDaLoader::bootTo(const uint64_t addr, const std::vector<uint8_t> &data) {
    return m_hooks.bootTo ? m_hooks.bootTo(addr, data) : false;
}

bool CDaLoader::shutdown(const int bootMode) {
    /* Hook signature governs: (asyncMode, dlBit, bootMode); Python
     * `shutdown(async_mode=0, dl_bit=0, bootmode=bootmode)`. */
    return m_hooks.shutdown ? m_hooks.shutdown(0, 0, bootMode) : false;
}

bool CDaLoader::setMetaMode(const std::string &portType) {
    /* Checks `chipconfig.damode` (NOT the resolved flashmode) -- mtk_daloader
     * .setmetamode @263. */
    if (m_config.chipConfig.damode.has_value() &&
        *m_config.chipConfig.damode == EMtkDaMode::XFlash) {
        if (portType != "off" && portType != "usb" && portType != "uart")
            error("Only \"off\",\"usb\" or \"uart\" are allowed.");
        if (m_hooks.setMeta && m_hooks.setMeta(portType)) {
            info("Successfully set meta mode to " + portType);
            return true;
        }
        error("Setting meta mode in xflash failed.");
    }
    error("Device is not in xflash mode, cannot run meta cmd.");
    return false;
}

/* ============================================================================
 * `.state` persistence (hwparamPath/.state)
 * ========================================================================== */

bool CDaLoader::writeState() const {
    QJsonObject config;

    const std::optional<EMtkDaMode> damode = m_config.chipConfig.damode;
    if (damode.has_value()) {
        const char *modeName =
            (*damode == EMtkDaMode::Legacy) ? "LEGACY" :
            (*damode == EMtkDaMode::XFlash) ? "XFLASH" : "XML";
        config.insert("flashmode", QJsonValue(modeName));
    }
    config.insert("patched", QJsonValue(m_patch));

    if (m_config.hwcode.has_value())
        config.insert("hwcode", wideNumber(*m_config.hwcode));
    else
        config.insert("hwcode", jsonNull());

    /* meid/socid: keys ABSENT when None (Python `if ... is not None`). */
    if (m_config.meid.has_value())
        config.insert("meid", QJsonValue(bytesToHexLower(*m_config.meid).c_str()));
    if (m_config.socid.has_value())
        config.insert("socid", QJsonValue(bytesToHexLower(*m_config.socid).c_str()));

    if (m_daConfig.storage().flashType.has_value())
        config.insert("flashtype", QJsonValue(m_daConfig.storage().flashType->c_str()));
    else
        config.insert("flashtype", jsonNull());

    if (m_daConfig.storage().flashSize.has_value())
        config.insert("flashsize", wideNumber(*m_daConfig.storage().flashSize));
    else
        config.insert("flashsize", jsonNull());

    /* target_config: dict or null. */
    if (m_config.targetConfig.has_value()) {
        const SMtkBromTargetConfig &tc = *m_config.targetConfig;
        QJsonObject tco;
        tco.insert("sbc", QJsonValue(tc.sbc));
        tco.insert("sla", QJsonValue(tc.sla));
        tco.insert("daa", QJsonValue(tc.daa));
        tco.insert("epp", QJsonValue(tc.epp));
        tco.insert("cert", QJsonValue(tc.cert));
        tco.insert("memread", QJsonValue(tc.memread));
        tco.insert("memwrite", QJsonValue(tc.memwrite));
        tco.insert("cmdC8", QJsonValue(tc.cmdC8));
        config.insert("target_config", QJsonValue(tco));
    } else {
        config.insert("target_config", jsonNull());
    }

    /* LEGACY extra branch (Python KeyErrors when "flashmode" is absent --
     * guarded here on the damode value). */
    if (damode.has_value() && *damode == EMtkDaMode::Legacy) {
        const CLegacyStorage &ls = m_daConfig.legacyStorage();
        const std::optional<uint32_t> dacode = m_config.chipConfig.dacode;
        const bool norIot = dacode.has_value() &&
            (*dacode == 0x2625 || *dacode == 0x2523 || *dacode == 0x7682 ||
             *dacode == 0x7686 || *dacode == 0x5932);
        if (norIot) {
            /* IoT NOR-info dacodes persist ONLY the NOR sizes (+ physical
             * offset == m_nor_base_addr, null when absent). */
            config.insert("m_nor_flash_size", wideNumber(ls.nor.norFlashSize));
            if (ls.nor.baseAddr.has_value())
                config.insert("m_nor_physical_offset", wideNumber(*ls.nor.baseAddr));
            else
                config.insert("m_nor_physical_offset", jsonNull());
        } else {
            config.insert("m_emmc_ua_size", wideNumber(ls.emmc.uaSize));
            config.insert("m_emmc_boot1_size", wideNumber(ls.emmc.boot1Size));
            config.insert("m_emmc_boot2_size", wideNumber(ls.emmc.boot2Size));
            /* m_emmc_gp_size is a 4-qword JSON array; QJsonArray is
             * read-only -> build via a {"k":[...]} wrapper parse. */
            QByteArray arr("{\"k\":[");
            arr.append(QByteArray::number(ls.emmc.gpSize[0]));
            for (int i = 1; i < 4; ++i) {
                arr.append(',');
                arr.append(QByteArray::number(ls.emmc.gpSize[i]));
            }
            arr.append("]}");
            const QJsonDocument arrDoc = QJsonDocument::fromJson(arr, nullptr);
            config.insert("m_emmc_gp_size",
                          QJsonValue(arrDoc.object().value("k").toArray()));
            config.insert("m_nand_flash_size", wideNumber(ls.nand.nandFlashSize));
            config.insert("m_nor_flash_size", wideNumber(ls.nor.norFlashSize));
            if (!m_config.iot)
                config.insert("m_sdmmc_ua_size", wideNumber(ls.sdc.sdmmcUaSize));
        }
    }

    /* mkdir hwparam_path when missing; write <hwparam_path>/.state. */
    const std::filesystem::path dir(m_config.hwparamPath.value_or(std::string(".")));
    std::error_code ec;
    if (!std::filesystem::is_directory(dir, ec))
        std::filesystem::create_directories(dir, ec);
    std::ofstream wf(dir / ".state", std::ios::binary);
    if (!wf)
        return false;
    const QJsonDocument doc(config);
    const QByteArray json = doc.toJson(QJsonDocument::Compact);
    wf.write(json.data(), json.size());
    return true;
}

bool CDaLoader::reinit() {
    const std::filesystem::path statePath =
        std::filesystem::path(m_config.hwparamPath.value_or(std::string("."))) / ".state";
    std::ifstream rf(statePath, std::ios::binary);
    if (!rf)
        return false; /* Python: os.path.exists guard -> False */

    const std::string bytes((std::istreambuf_iterator<char>(rf)),
                           std::istreambuf_iterator<char>());
    const QByteArray jsonBytes(bytes.data(), static_cast<int>(bytes.size()));
    const QJsonDocument doc = QJsonDocument::fromJson(jsonBytes, nullptr);
    if (!doc.isObject())
        return false;
    const QJsonObject cfg = doc.object();

    /* hwcode (number or null). */
    std::optional<uint32_t> hwcode;
    const QJsonValue hwv = cfg.value("hwcode");
    if (hwv.t == kJsonNumberTag)
        hwcode = static_cast<uint32_t>(hwv.data);
    if (hwcode.has_value())
        m_config.hwcode = hwcode;

    /* meid / socid: lowercase hex strings -> bytes. */
    const QJsonValue meidv = cfg.value("meid");
    if (meidv.t == kJsonStringTag)
        m_config.meid = hexToBytes(jsonStr(meidv));
    if (cfg.contains("socid")) {
        const QJsonValue sv = cfg.value("socid");
        if (sv.t == kJsonStringTag)
            m_config.socid = hexToBytes(jsonStr(sv));
    }
    /* Python: `self.config.hwparam = HwParam(...)` -- construction only
     * (file-backed settings bag); skipped. */

    /* flashmode string -> chipconfig.damode + m_flashMode. */
    std::optional<EMtkDaMode> mode;
    const QJsonValue mv = cfg.value("flashmode");
    if (mv.t == kJsonStringTag) {
        const std::string modeName = jsonStr(mv);
        if (modeName == "LEGACY")      mode = EMtkDaMode::Legacy;
        else if (modeName == "XFLASH") mode = EMtkDaMode::XFlash;
        else if (modeName == "XML")     mode = EMtkDaMode::Xml;
    }
    if (mode.has_value()) {
        m_config.chipConfig.damode = *mode;
        m_flashMode = *mode;
    }

    /* init_hwcode REPLACES chipConfig with the table entry (Python quirk:
     * the damode assignment above may be overwritten by the table default). */
    m_config.initHwcode(m_config.hwcode.value_or(0));

    /* target_config + storage restore happen in ALL three Python branches
     * before the per-mode wire work. */
    const QJsonValue tcv = cfg.value("target_config");
    if (tcv.t == kJsonObjectTag) {
        const QJsonObject t = tcv.toObject();
        SMtkBromTargetConfig tc;
        tc.sbc      = t.value("sbc").toBool();
        tc.sla      = t.value("sla").toBool();
        tc.daa      = t.value("daa").toBool();
        tc.epp      = t.value("epp").toBool();
        tc.cert     = t.value("cert").toBool();
        tc.memread  = t.value("memread").toBool();
        tc.memwrite = t.value("memwrite").toBool();
        tc.cmdC8    = t.value("cmdC8").toBool();
        m_config.targetConfig = tc;
    } else {
        m_config.targetConfig.reset();
    }
    const QJsonValue ftv = cfg.value("flashtype");
    m_daConfig.storage().flashType =
        (ftv.t == kJsonStringTag)
            ? std::optional<std::string>(jsonStr(ftv))
            : std::nullopt;
    const QJsonValue fsv = cfg.value("flashsize");
    m_daConfig.storage().flashSize =
        (fsv.t == kJsonNumberTag)
            ? std::optional<uint64_t>(static_cast<uint64_t>(fsv.data))
            : std::nullopt;

    /* ---- per-mode reinit ---- */
    if (mode.has_value() && *mode == EMtkDaMode::Xml) {
        SMtkStorageInfo info;
        if (!m_xml.queryHwInfo(info)) {
            /* Python: DAXML.reinit logs the error and returns; the caller
             * ignores the return value -> reinit() still succeeds. */
            error("Error: Cannot Reinit daconfig");
        } else if (info.type == EMtkStorageType::Ufs) {
            m_daConfig.storage().flashType = "ufs";
        } else if (info.type == EMtkStorageType::Emmc) {
            m_daConfig.storage().flashType = "emmc";
        }
    } else if (mode.has_value() && *mode == EMtkDaMode::XFlash) {
        /* Python does a FULL wire reinit (ram/emmc/nand/nor/ufs info +
         * usb-speed reconnect); simplified to best-effort probes. Probe
         * results refill the storage info so setFlashSize() computes from
         * real data; on probe failure the state-restored values survive. */
        SMtkStorageInfo info;
        if (m_xflash.queryStorageInfo(info)) {
            CStorage &st = m_daConfig.storage();
            if (info.type == EMtkStorageType::Emmc) {
                st.flashType = "emmc";
                st.emmc.blockSize = info.blockSize;
                st.emmc.boot1Size = info.boot1Size;
                st.emmc.boot2Size = info.boot2Size;
                st.emmc.rpmbSize = info.rpmbSize;
                st.emmc.userSize = info.userSize;
            } else if (info.type == EMtkStorageType::Ufs) {
                st.flashType = "ufs";
                st.ufs.blockSize = info.blockSize;
                st.ufs.lu0Size = info.boot1Size; /* lu0 = boot1 */
                st.ufs.lu1Size = info.boot2Size; /* lu1 = boot2 */
                st.ufs.lu2Size = info.userSize;  /* lu2 = user */
            }
            st.setFlashSize();
        }
        SMtkChipId chipId;
        m_xflash.queryChipId(chipId); /* best-effort probe */
    } else if (mode.has_value() && *mode == EMtkDaMode::Legacy) {
        /* Reset the legacy info structs, then restore the persisted sizes
         * LENIENTLY: a missing key keeps the fresh default (Python would
         * KeyError; m_nor_physical_offset is never restored -- Python reinit
         * does not read it, and there is no wire reinit here). */
        CLegacyStorage &ls = m_daConfig.legacyStorage();
        ls.nor = CLegacyStorage::SNorInfo{};
        ls.nand = CLegacyStorage::SNandInfo64{};
        ls.emmc = CLegacyStorage::SEmmcInfo{};
        ls.sdc = CLegacyStorage::SSdcInfo{};

        const auto numOr = [&cfg](const char *key, const uint64_t dflt) -> uint64_t {
            const QJsonValue v = cfg.value(key);
            return (v.t == kJsonNumberTag) ? v.data : dflt;
        };
        ls.emmc.uaSize = numOr("m_emmc_ua_size", ls.emmc.uaSize);
        ls.emmc.boot1Size = numOr("m_emmc_boot1_size", ls.emmc.boot1Size);
        ls.emmc.boot2Size = numOr("m_emmc_boot2_size", ls.emmc.boot2Size);
        const QJsonValue gpv = cfg.value("m_emmc_gp_size");
        if (gpv.t == kJsonArrayTag) {
            const QJsonArray arr = gpv.toArray();
            for (int i = 0; i < 4 && i < arr.size(); ++i) {
                const QJsonValue elem = arr.at(i);
                if (elem.t == kJsonNumberTag)
                    ls.emmc.gpSize[i] = elem.data;
            }
        }
        ls.nand.nandFlashSize = numOr("m_nand_flash_size", ls.nand.nandFlashSize);
        ls.nor.norFlashSize =
            static_cast<uint32_t>(numOr("m_nor_flash_size", ls.nor.norFlashSize));
        if (!m_config.iot)
            ls.sdc.sdmmcUaSize = numOr("m_sdmmc_ua_size", ls.sdc.sdmmcUaSize);
    }

    const QJsonValue pv = cfg.value("patched");
    if (pv.t == kJsonBoolTag)
        m_patch = (pv.data != 0);

    return true;
}

/* ============================================================================
 * str_to_int (mtk_daloader.py:498)
 * ========================================================================== */

uint64_t CDaLoader::strToInt(const std::optional<std::string> &arg) {
    if (!arg.has_value())
        return 0;
    const std::string &s = *arg;
    /* `"0x" in arg` -> base 16, else base 10; parse failure -> 0 (Python
     * would raise ValueError; strtoull never throws). */
    const int base = (s.find("0x") != std::string::npos ||
                      s.find("0X") != std::string::npos) ? 16 : 10;
    return std::strtoull(s.c_str(), nullptr, base);
}

} // namespace mtk
} // namespace qunlocking