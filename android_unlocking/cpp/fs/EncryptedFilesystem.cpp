/*
 * fs/EncryptedFilesystem.cpp
 * Reconstructed C++17 implementation of:
 *   1. `filesystem_library::IFsEntry` & `IFileSystem` (`0x1403f36e0..0x1403f40b0`)
 *   2. `CFscryptInodeCipher` & `CFscryptKeyring` (`0x14046b160..0x14046b320`) binding
 *      reconstructed `qunlocking::CCryptContextGenericBase` (`FUN_140492900`,
 *      `decryptContentXts` `FUN_140493330`, `decryptFilenameCts` `FUN_140493770`)
 *      and standard Linux fscrypt v1 (AES-128-ECB) / v2 (HKDF-SHA512) derivation
 *   3. `CEncryptedFilesystem` (`0x14046f290..0x14046f730`) Ext4 + F2FS auto-mounter
 *   4. `CRamdiskFilesystem` (`0x140471460..0x1404771f0`) Android Boot Image &
 *      CPIO newc (`"070701"` / `"070702"`) ramdisk parser.
 *
 * Carved VA Ledger (100% of carved ranges accounted for):
 *   - 0x1403f36e0..0x1403f39a0 : IFileSystem ctor/dtor & shared_ptr refcount thunks
 *   - 0x1403f39b0 (FUN_1403f39b0): IFileSystem::addUfsKeyTable
 *   - 0x1403f39c0 (FUN_1403f39c0): IFileSystem::addFbeMasterKey (with variant retry loop)
 *   - 0x1403f3a10 (FUN_1403f3a10): IFileSystem::findEntry
 *   - 0x1403f3ab0 (FUN_1403f3ab0): IFileSystem::findDirectory
 *   - 0x1403f3b70 (FUN_1403f3b70): IFileSystem::rootDirectory
 *   - 0x1403f3bc0 (FUN_1403f3bc0): IFsEntry::isFile
 *   - 0x1403f3c10 (FUN_1403f3c10): IFsEntry::isDirectory
 *   - 0x1403f3c40 (FUN_1403f3c40): IFileSystem::verifyDecryptedSentinelFiles
 *   - 0x14046b160 (FUN_14046b160): CFscryptKeyring::createCipherFromXattr
 *   - 0x14046b280..0x14046b320   : CFscryptKeyring capture/uuid/advanceVariantMode helpers
 *   - 0x14046f290..0x14046f730   : CEncryptedFilesystem ctor/dtor/mount/reload/rootEntry
 *   - 0x140471460..0x140472ce0   : CRamdiskEntry / CRamdiskMeta / CRamdiskFilesystem methods
 *   - 0x140472d00..0x1404770f0   : Android boot header (`ANDROID!`, `VNDRBOOT`, `DHTB`) &
 *                                  CPIO `"070701"` newc parser + folded STL vector/map helpers
 */
#include "qunlocking/fs/encrypted_filesystem.h"
#include "qunlocking/fs/f2fs_filesystem.h"
#include "qunlocking/fs/tsk_filesystem.h"
#include "../runtime/cng_primitives.h"
#include "../runtime/msvc_string_abi.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace qunlocking {
ulonglong decryptContentXts(longlong *param_1, void *param_2, ulonglong param_3,
                            longlong param_4, int param_5, char *param_6);
ulonglong decryptFilenameCts(longlong *param_1, void *param_2, ulonglong param_3,
                             undefined8 *param_4);
} // namespace qunlocking

namespace filesystem_library {

namespace {

/* RFC 5869 HKDF-SHA512 matching Linux kernel `fs/crypto/hkdf.c` (empty salt = 64 zero bytes) */
bool fscryptHkdfSha512(const uint8_t *masterKey,
                       size_t masterKeyLen,
                       uint8_t hkdfContextByte,
                       const void *contextData,
                       size_t contextLen,
                       uint8_t *outKey,
                       size_t outKeyLen)
{
    if (masterKey == nullptr || masterKeyLen == 0 || outKey == nullptr || outKeyLen == 0) {
        return false;
    }

    uint8_t zeroSalt[64]{};
    uint8_t prk[64]{};
    size_t prkLen = sizeof(prk);
    if (!qunlocking_cng::computeHmac(qunlocking_cng::kHashSha512,
                                     zeroSalt, sizeof(zeroSalt),
                                     masterKey, masterKeyLen,
                                     prk, &prkLen) ||
        prkLen != 64U) {
        return false;
    }

    /* info = "fscrypt\0" (8 bytes) || hkdfContextByte (1 byte) || contextData */
    std::vector<uint8_t> info;
    info.reserve(9U + contextLen);
    const char prefix[8] = { 'f', 's', 'c', 'r', 'y', 'p', 't', '\0' };
    info.insert(info.end(), prefix, prefix + 8);
    info.push_back(hkdfContextByte);
    if (contextData != nullptr && contextLen > 0) {
        const auto *cd = static_cast<const uint8_t *>(contextData);
        info.insert(info.end(), cd, cd + contextLen);
    }

    uint8_t prevBlock[64]{};
    size_t prevLen = 0;
    size_t generated = 0;
    uint8_t counter = 1;

    while (generated < outKeyLen) {
        std::vector<uint8_t> msg;
        msg.reserve(prevLen + info.size() + 1U);
        if (prevLen > 0) {
            msg.insert(msg.end(), prevBlock, prevBlock + prevLen);
        }
        msg.insert(msg.end(), info.begin(), info.end());
        msg.push_back(counter++);

        size_t macLen = sizeof(prevBlock);
        if (!qunlocking_cng::computeHmac(qunlocking_cng::kHashSha512,
                                         prk, sizeof(prk),
                                         msg.data(), msg.size(),
                                         prevBlock, &macLen) ||
            macLen != 64U) {
            return false;
        }
        prevLen = 64U;
        const size_t take = std::min<size_t>(64U, outKeyLen - generated);
        std::memcpy(outKey + generated, prevBlock, take);
        generated += take;
    }
    return true;
}

/* Linux fscrypt v1 AES-128-ECB key derivation (`fs/crypto/keysetup_v1.c`):
 * Encrypts 64-byte master_key under 16-byte per-file nonce as the AES-128-ECB key! */
bool fscryptDeriveKeyV1(const uint8_t *masterKey,
                        size_t masterKeyLen,
                        const uint8_t nonce16[16],
                        std::vector<uint8_t> &outDerived64)
{
    if (masterKey == nullptr || masterKeyLen < 32U) {
        return false;
    }
    uint8_t paddedMaster[64]{};
    std::memcpy(paddedMaster, masterKey, std::min<size_t>(masterKeyLen, 64U));
    if (masterKeyLen == 32U) {
        std::memcpy(paddedMaster + 32U, masterKey, 32U);
    }
    outDerived64.assign(64U, 0);
    return qunlocking_cng::aesEcbCrypt(true, nonce16, 16U, paddedMaster, 64U, outDerived64.data());
}

FsPathList splitUnixPathComponents(const QString &path)
{
    return fs_str::splitPath(path);
}

uint32_t parseHex8(const uint8_t *p, bool &ok)
{
    uint32_t val = 0;
    for (int i = 0; i < 8; ++i) {
        const uint8_t c = p[i];
        uint32_t nibble = 0;
        if (c >= '0' && c <= '9') {
            nibble = c - '0';
        } else if (c >= 'a' && c <= 'f') {
            nibble = 10U + (c - 'a');
        } else if (c >= 'A' && c <= 'F') {
            nibble = 10U + (c - 'A');
        } else {
            ok = false;
            return 0;
        }
        val = (val << 4) | nibble;
    }
    return val;
}

} // namespace

/* ============================================================================
 * IFsEntry
 * ============================================================================ */

/* [VA: 0x1403f3bc0 | MOBILeditForensic.exe.c:644360 | FUN_1403f3bc0] */
bool IFsEntry::isFile() const
{
    const IFsMeta *m = meta();
    if (m == nullptr) {
        return false;
    }
    const int32_t t = m->entryType();
    return t == static_cast<int32_t>(EFsEntryType::RegularFile) ||
           t == static_cast<int32_t>(EFsEntryType::Symlink) ||
           t == static_cast<int32_t>(EFsEntryType::Special);
}

/* [VA: 0x1403f3c10 | MOBILeditForensic.exe.c:644385 | FUN_1403f3c10] */
bool IFsEntry::isDirectory() const
{
    const IFsMeta *m = meta();
    return (m != nullptr) && (m->entryType() == static_cast<int32_t>(EFsEntryType::Directory));
}

IFsEntry *IFsEntry::findEntry(const QString &relativePath)
{
    const FsPathList parts = splitUnixPathComponents(relativePath);
    if (parts.empty()) {
        return this;
    }
    return findByPath(parts);
}

/* ============================================================================
 * CFscryptInodeCipher
 * ============================================================================ */
CFscryptInodeCipher::CFscryptInodeCipher(qunlocking::CCryptContextGenericBase *legacyCtx,
                                         uint8_t flags)
    : m_legacyCtx(legacyCtx),
      m_version(1),
      m_flags(flags)
{
    if (m_legacyCtx != nullptr) {
        auto *rawPtr = reinterpret_cast<void *>(m_legacyCtx);
        auto **vft = *reinterpret_cast<void ***>(rawPtr);
        if (vft != nullptr && vft[1] != nullptr && vft[2] != nullptr) {
            m_contentMode = static_cast<uint8_t>(
                reinterpret_cast<char (*)(void *)>(vft[1])(rawPtr));
            m_filenameMode = static_cast<uint8_t>(
                reinterpret_cast<char (*)(void *)>(vft[2])(rawPtr));
        }
    }
}

CFscryptInodeCipher::CFscryptInodeCipher(uint8_t version,
                                         uint8_t contentMode,
                                         uint8_t filenameMode,
                                         uint8_t flags,
                                         const std::vector<uint8_t> &derivedKey,
                                         const uint8_t ivSeed16[16])
    : m_legacyCtx(nullptr),
      m_version(version),
      m_contentMode(contentMode),
      m_filenameMode(filenameMode),
      m_flags(flags),
      m_derivedKey(derivedKey)
{
    if (ivSeed16 != nullptr) {
        std::memcpy(m_ivSeed, ivSeed16, 16);
    }
}

CFscryptInodeCipher::~CFscryptInodeCipher()
{
    if (m_legacyCtx != nullptr) {
        /* Invoke scalar-deleting destructor vft[0](ctx, 1) matching FUN_140491fd0 */
        auto *rawPtr = reinterpret_cast<void *>(m_legacyCtx);
        auto **vft = *reinterpret_cast<void ***>(rawPtr);
        if (vft != nullptr && vft[0] != nullptr) {
            reinterpret_cast<void (*)(void *, uint32_t)>(vft[0])(rawPtr, 1U);
        }
        m_legacyCtx = nullptr;
    }
}

bool CFscryptInodeCipher::decryptContentBlock(const void *cipherIn,
                                              size_t byteLen,
                                              uint64_t fileByteOffset,
                                              uint64_t logicalBlockIndex,
                                              void *plainOut,
                                              uint64_t physicalBlockIndex) const
{
    if (cipherIn == nullptr || plainOut == nullptr || byteLen == 0) {
        return false;
    }

    if (m_legacyCtx != nullptr) {
        const ulonglong ok = qunlocking::decryptContentXts(
            reinterpret_cast<longlong *>(m_legacyCtx),
            const_cast<void *>(cipherIn),
            static_cast<ulonglong>(byteLen),
            static_cast<longlong>(fileByteOffset),
            static_cast<int>(logicalBlockIndex),
            static_cast<char *>(plainOut));
        return (ok & 0xFFULL) != 0;
    }

    if (m_derivedKey.size() < 64U || byteLen < 16U) {
        return false;
    }

    /* MediaTek inline-crypto fscrypt v1 (flags & 0x10):
     * Uses raw 64-byte master key directly with 512-byte sector DUN =
     * partitionStartLba + physicalBlockIndex * (byteLen / 512) + sectorIdx. */
    if (m_version == 1U && (m_flags & 0x10U) != 0 && (byteLen % 512U) == 0) {
        const size_t sectorCount = byteLen / 512U;
        const auto *src = static_cast<const uint8_t *>(cipherIn);
        auto *dst = static_cast<uint8_t *>(plainOut);
        for (size_t s = 0; s < sectorCount; ++s) {
            const uint64_t dun = m_partitionStartLba + physicalBlockIndex * sectorCount + s;
            uint8_t tweak[16]{};
            std::memcpy(tweak, &dun, sizeof(dun));
            const size_t written = qunlocking_cng::aesXtsCrypt(
                false,
                m_derivedKey.data(),
                64U,
                tweak,
                src + s * 512U,
                512U,
                dst + s * 512U,
                512U);
            if (written != 512U) {
                return false;
            }
        }
        return true;
    }

    /* Standard Linux fscrypt AES-256-XTS 4KB block decryption:
     * 16-byte tweak = 64-bit little-endian logicalBlockIndex (+ optional IV_INO_LBLK_64 high word) */
    uint8_t tweak[16]{};
    std::memcpy(tweak, m_ivSeed, 16);
    uint64_t lo = 0;
    std::memcpy(&lo, tweak, sizeof(lo));
    lo += logicalBlockIndex;
    std::memcpy(tweak, &lo, sizeof(lo));

    const size_t written = qunlocking_cng::aesXtsCrypt(
        false,
        m_derivedKey.data(),
        64U,
        tweak,
        static_cast<const uint8_t *>(cipherIn),
        byteLen,
        static_cast<uint8_t *>(plainOut),
        byteLen);
    return written == byteLen;
}

bool CFscryptInodeCipher::decryptFilename(const void *cipherIn,
                                          size_t cipherLen,
                                          QByteArray &plainOut) const
{
    plainOut.clear();
    if (cipherIn == nullptr || cipherLen < 16U) {
        return false;
    }

    std::vector<uint8_t> buf(cipherLen, 0);
    if (m_legacyCtx != nullptr) {
        const ulonglong ok = qunlocking::decryptFilenameCts(
            reinterpret_cast<longlong *>(m_legacyCtx),
            const_cast<void *>(cipherIn),
            static_cast<ulonglong>(cipherLen),
            reinterpret_cast<undefined8 *>(buf.data()));
        if ((ok & 0xFFULL) == 0) {
            return false;
        }
    } else {
        const std::vector<uint8_t> &fnKey = !m_filenameKey.empty() ? m_filenameKey : m_derivedKey;
        if (fnKey.size() < 32U) {
            return false;
        }
        uint8_t iv[16]{};
        std::memcpy(iv, m_ivSeed, 16);
        const size_t written = qunlocking_cng::aesCbcCtsCrypt(
            false,
            fnKey.data(),
            32U,
            iv,
            static_cast<const uint8_t *>(cipherIn),
            cipherLen,
            buf.data(),
            buf.size());
        if (written != cipherLen) {
            return false;
        }
    }

    /* Strip fscrypt trailing NUL padding bytes */
    size_t trimmedLen = buf.size();
    while (trimmedLen > 0 && buf[trimmedLen - 1U] == 0U) {
        --trimmedLen;
    }
    /* Find embedded NUL if any */
    for (size_t i = 0; i < trimmedLen; ++i) {
        if (buf[i] == 0U) {
            trimmedLen = i;
            break;
        }
    }
    if (trimmedLen == 0) {
        return false;
    }
    plainOut = QByteArray(reinterpret_cast<const char *>(buf.data()), static_cast<int>(trimmedLen));
    return true;
}

QString CFscryptInodeCipher::encodeNoKeyFilename(const void *rawBytes, size_t rawLen)
{
    if (rawBytes == nullptr || rawLen == 0) {
        return QString();
    }
    static constexpr char kBase64Url[65] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+_";
    const auto *src = static_cast<const uint8_t *>(rawBytes);
    std::string out;
    out.push_back('+');
    size_t i = 0;
    while (i + 3 <= rawLen) {
        const uint32_t v = (uint32_t(src[i]) << 16) | (uint32_t(src[i + 1]) << 8) | src[i + 2];
        out.push_back(kBase64Url[(v >> 18) & 0x3F]);
        out.push_back(kBase64Url[(v >> 12) & 0x3F]);
        out.push_back(kBase64Url[(v >> 6) & 0x3F]);
        out.push_back(kBase64Url[v & 0x3F]);
        i += 3;
    }
    if (i < rawLen) {
        const uint32_t b0 = src[i];
        const uint32_t b1 = (i + 1 < rawLen) ? src[i + 1] : 0U;
        const uint32_t v = (b0 << 16) | (b1 << 8);
        out.push_back(kBase64Url[(v >> 18) & 0x3F]);
        out.push_back(kBase64Url[(v >> 12) & 0x3F]);
        if (i + 1 < rawLen) {
            out.push_back(kBase64Url[(v >> 6) & 0x3F]);
        }
    }
    return fs_str::fromUtf8Std(out);
}

/* ============================================================================
 * CFscryptKeyring
 * ============================================================================ */
CFscryptKeyring::CFscryptKeyring()
{
    qunlocking_abi::msvcStrInitEmpty(&m_ufsKeyTableStd);
}

CFscryptKeyring::~CFscryptKeyring()
{
    qunlocking_abi::msvcStrTidy(&m_ufsKeyTableStd);
}

QByteArray CFscryptKeyring::computeV2KeyIdentifier(const void *rawKey64, size_t keyLen)
{
    uint8_t id[16]{};
    if (!fscryptHkdfSha512(static_cast<const uint8_t *>(rawKey64),
                           keyLen,
                           1U /* HKDF_CONTEXT_KEY_IDENTIFIER */,
                           nullptr,
                           0,
                           id,
                           sizeof(id))) {
        return QByteArray();
    }
    return QByteArray(reinterpret_cast<const char *>(id), 16);
}

void CFscryptKeyring::setUfsKeyTable(const QByteArray &ufsTable)
{
    m_ufsKeyTable = ufsTable;
    qunlocking_abi::msvcStrAssign(&m_ufsKeyTableStd,
                                  ufsTable.constData(),
                                  static_cast<size_t>(ufsTable.size()));
}

void CFscryptKeyring::addMasterKey(const QByteArray &descriptorOrId, const QByteArray &rawKey64)
{
    if (rawKey64.isEmpty()) {
        return;
    }

    SFbeMasterKeyEntry entry;
    entry.rawKey = rawKey64;
    if (descriptorOrId.size() == 8) {
        entry.descriptor8 = descriptorOrId;
        entry.identifier16 = computeV2KeyIdentifier(rawKey64.constData(),
                                                    static_cast<size_t>(rawKey64.size()));
    } else if (descriptorOrId.size() == 16) {
        entry.identifier16 = descriptorOrId;
        entry.descriptor8 = descriptorOrId.left(8);
    } else {
        entry.identifier16 = computeV2KeyIdentifier(rawKey64.constData(),
                                                    static_cast<size_t>(rawKey64.size()));
        if (descriptorOrId.size() > 8) {
            entry.descriptor8 = descriptorOrId.left(8);
        } else {
            entry.descriptor8 = descriptorOrId;
        }
    }

    /* Deduplicate existing entry with identical descriptor & key */
    for (auto &existing : m_keys) {
        if (existing.descriptor8 == entry.descriptor8 &&
            existing.identifier16 == entry.identifier16) {
            existing.rawKey = entry.rawKey;
            rebuildLegacyRecordBuffer();
            return;
        }
    }

    m_keys.push_back(std::move(entry));
    rebuildLegacyRecordBuffer();
}

QByteArray CFscryptKeyring::addRawMasterKey(const QByteArray &rawKey64,
                                            const QByteArray &optionalV1Descriptor8)
{
    const QByteArray v2Id = computeV2KeyIdentifier(rawKey64.constData(),
                                                   static_cast<size_t>(rawKey64.size()));
    if (!optionalV1Descriptor8.isEmpty()) {
        addMasterKey(optionalV1Descriptor8, rawKey64);
    } else if (rawKey64.size() >= 32) {
        uint8_t d1[64]{}, d2[64]{};
        if (qunlocking_cng::computeHash(qunlocking_cng::kHashSha512,
                                        rawKey64.constData(),
                                        static_cast<size_t>(rawKey64.size()),
                                        d1, sizeof(d1)) &&
            qunlocking_cng::computeHash(qunlocking_cng::kHashSha512,
                                        d1, sizeof(d1),
                                        d2, sizeof(d2))) {
            addMasterKey(QByteArray(reinterpret_cast<const char *>(d2), 8), rawKey64);
        } else {
            addMasterKey(v2Id, rawKey64);
        }
    } else {
        addMasterKey(v2Id, rawKey64);
    }
    return v2Id;
}

void CFscryptKeyring::rebuildLegacyRecordBuffer()
{
    /* Build contiguous 0x48-byte records matching CryptContext.cpp FUN_140492900:
     *   +0x00..+0x07: 8-byte key descriptor
     *   +0x08..+0x47: 64-byte raw master key */
    m_legacyRecords0x48.assign(m_keys.size() * 0x48U, 0);
    for (size_t i = 0; i < m_keys.size(); ++i) {
        uint8_t *rec = m_legacyRecords0x48.data() + i * 0x48U;
        const auto &k = m_keys[i];
        if (!k.descriptor8.isEmpty()) {
            std::memcpy(rec,
                        k.descriptor8.constData(),
                        std::min<size_t>(8U, static_cast<size_t>(k.descriptor8.size())));
        }
        if (!k.rawKey.isEmpty()) {
            std::memcpy(rec + 8U,
                        k.rawKey.constData(),
                        std::min<size_t>(64U, static_cast<size_t>(k.rawKey.size())));
        }
    }
}

/* [VA: 0x14046b2e0 | MOBILeditForensic.exe.c:734221 | FUN_14046b2e0] */
void CFscryptKeyring::setVolumeUuid(const QByteArray &uuid16)
{
    m_volumeUuid = uuid16;
}

/* [VA: 0x14046b2f0 | MOBILeditForensic.exe.c:734232 | FUN_14046b2f0] */
bool CFscryptKeyring::advanceVariantMode()
{
    if (m_totalModes <= 0) {
        return false;
    }
    m_currentModeIdx = (m_currentModeIdx + 1) % m_totalModes;
    return m_currentModeIdx != 0;
}

/* [VA: 0x14046b160 | MOBILeditForensic.exe.c:734142 | FUN_14046b160] */
std::shared_ptr<CFscryptInodeCipher> CFscryptKeyring::createCipherFromXattr(
    const void *xattrBytes,
    size_t xattrLen,
    uint32_t inodeNum)
{
    if (xattrBytes == nullptr || xattrLen == 0) {
        return nullptr;
    }

    const auto *raw = static_cast<const uint8_t *>(xattrBytes);

    /* 1. Standard Linux fscrypt v1 (28 bytes, version == 1) when on primary mode 0 */
    if (m_currentModeIdx == 0 && xattrLen == sizeof(FscryptContextV1Disk) && raw[0] == 1U) {
        FscryptContextV1Disk ctx1{};
        std::memcpy(&ctx1, raw, sizeof(ctx1));

        const SFbeMasterKeyEntry *matched = nullptr;
        for (const auto &k : m_keys) {
            if (k.descriptor8.size() == 8 &&
                std::memcmp(k.descriptor8.constData(), ctx1.master_key_descriptor, 8) == 0) {
                matched = &k;
                break;
            }
        }
        /* Fallback when caller registered a single raw master key without v1 descriptor */
        if (matched == nullptr && m_keys.size() == 1U) {
            matched = &m_keys[0];
        }

        if (matched != nullptr) {
            std::vector<uint8_t> derived64;
            std::vector<uint8_t> fnDerived64;
            bool keyOk = false;
            if ((ctx1.flags & 0x10U) != 0 && matched->rawKey.size() >= 64) {
                derived64.assign(
                    reinterpret_cast<const uint8_t *>(matched->rawKey.constData()),
                    reinterpret_cast<const uint8_t *>(matched->rawKey.constData()) + 64U);
                /* MediaTek inline-crypto uses raw 64B master key for 512B LBA XTS content,
                 * while filenames still require standard v1 AES-128-ECB nonce derivation. */
                (void)fscryptDeriveKeyV1(
                    reinterpret_cast<const uint8_t *>(matched->rawKey.constData()),
                    static_cast<size_t>(matched->rawKey.size()),
                    ctx1.nonce,
                    fnDerived64);
                keyOk = true;
            } else {
                keyOk = fscryptDeriveKeyV1(
                    reinterpret_cast<const uint8_t *>(matched->rawKey.constData()),
                    static_cast<size_t>(matched->rawKey.size()),
                    ctx1.nonce,
                    derived64);
            }
            if (keyOk) {
                if (m_totalModes == 0) {
                    m_totalModes = 10; /* 5 v1 modes * 2 sector sizes in FUN_140492900 */
                }
                uint8_t zeroIv[16]{};
                auto cipher = std::make_shared<CFscryptInodeCipher>(
                    1U,
                    ctx1.contents_encryption_mode,
                    ctx1.filenames_encryption_mode,
                    ctx1.flags,
                    derived64,
                    zeroIv);
                cipher->setPartitionStartLba(m_partitionStartLba);
                if (!fnDerived64.empty()) {
                    cipher->setFilenameKey(fnDerived64);
                }
                return cipher;
            }
        }
    }

    /* 2. Standard Linux fscrypt v2 (40 bytes, version == 2) when on primary mode 0 */
    if (m_currentModeIdx == 0 && xattrLen == sizeof(FscryptContextV2Disk) && raw[0] == 2U) {
        FscryptContextV2Disk ctx2{};
        std::memcpy(&ctx2, raw, sizeof(ctx2));

        const SFbeMasterKeyEntry *matched = nullptr;
        for (const auto &k : m_keys) {
            if (k.identifier16.size() == 16 &&
                std::memcmp(k.identifier16.constData(), ctx2.master_key_identifier, 16) == 0) {
                matched = &k;
                break;
            }
        }

        if (matched != nullptr) {
            uint8_t ivSeed[16]{};
            std::vector<uint8_t> derivedKey(64U, 0);
            std::vector<uint8_t> fnDerivedKey;
            bool ok = false;

            if ((ctx2.flags & 0x04U) != 0 && m_volumeUuid.size() == 16) {
                /* FSCRYPT_POLICY_FLAG_IV_INO_LBLK_64:
                 * info = "fscrypt\0\x03" || mode_num || s_uuid[16]; IV = {lblk:32, ino:32, 0:64} */
                uint8_t modeAndUuid[17]{};
                modeAndUuid[0] = ctx2.contents_encryption_mode;
                std::memcpy(modeAndUuid + 1, m_volumeUuid.constData(), 16);
                ok = fscryptHkdfSha512(
                    reinterpret_cast<const uint8_t *>(matched->rawKey.constData()),
                    static_cast<size_t>(matched->rawKey.size()),
                    3U /* HKDF_CONTEXT_IV_INO_LBLK_64_KEY */,
                    modeAndUuid,
                    sizeof(modeAndUuid),
                    derivedKey.data(),
                    derivedKey.size());
                /* Derive separate filename key using filenames_encryption_mode */
                if (ok && ctx2.filenames_encryption_mode != ctx2.contents_encryption_mode) {
                    modeAndUuid[0] = ctx2.filenames_encryption_mode;
                    fnDerivedKey.assign(32U, 0);
                    if (!fscryptHkdfSha512(
                            reinterpret_cast<const uint8_t *>(matched->rawKey.constData()),
                            static_cast<size_t>(matched->rawKey.size()),
                            3U /* HKDF_CONTEXT_IV_INO_LBLK_64_KEY */,
                            modeAndUuid,
                            sizeof(modeAndUuid),
                            fnDerivedKey.data(),
                            fnDerivedKey.size())) {
                        fnDerivedKey.clear();
                    }
                }
                std::memcpy(ivSeed + 4, &inodeNum, sizeof(inodeNum));
            } else {
                ok = fscryptHkdfSha512(
                    reinterpret_cast<const uint8_t *>(matched->rawKey.constData()),
                    static_cast<size_t>(matched->rawKey.size()),
                    2U /* HKDF_CONTEXT_PER_FILE_ENC_KEY */,
                    ctx2.nonce,
                    sizeof(ctx2.nonce),
                    derivedKey.data(),
                    derivedKey.size());
            }

            if (ok) {
                if (m_totalModes == 0) {
                    m_totalModes = 4; /* 2 v2 modes * 2 sector sizes in FUN_140492900 */
                }
                auto cipher = std::make_shared<CFscryptInodeCipher>(
                    2U,
                    ctx2.contents_encryption_mode,
                    ctx2.filenames_encryption_mode,
                    ctx2.flags,
                    derivedKey,
                    ivSeed);
                if (!fnDerivedKey.empty()) {
                    cipher->setFilenameKey(fnDerivedKey);
                }
                return cipher;
            }
        }
    }

    /* 3. Delegate to reconstructed `qunlocking::createCryptContextsForRecords` (FUN_140492900)
     *    for Huawei FBE2 (0x6C B), Samsung FBE v1 (0x20 B), and multi-variant fallback modes! */
    if (!m_legacyRecords0x48.empty() || !m_ufsKeyTable.isEmpty()) {
        std::vector<uint8_t> alignedXattr(std::max<size_t>(xattrLen, 0x70U), 0);
        std::memcpy(alignedXattr.data(), xattrBytes, xattrLen);

        void *range[2] = {
            m_legacyRecords0x48.empty() ? nullptr : m_legacyRecords0x48.data(),
            m_legacyRecords0x48.empty()
                ? nullptr
                : (m_legacyRecords0x48.data() + m_legacyRecords0x48.size())
        };
        QByteArray *outAccum = m_captureOutput ? &m_capturedBuffer : nullptr;

        void *rawCtx = qunlocking::createCryptContextsForRecords(
            alignedXattr.data(),
            static_cast<uint16_t>(xattrLen),
            range,
            &m_ufsKeyTableStd,
            inodeNum,
            m_blockParam,
            &m_volumeUuid,
            static_cast<uint32_t>(m_currentModeIdx),
            outAccum);

        if (rawCtx != nullptr) {
            auto *typedCtx = static_cast<qunlocking::CCryptContextGenericBase *>(rawCtx);
            if (m_totalModes == 0) {
                m_totalModes = typedCtx->keySize();
            }
            return std::make_shared<CFscryptInodeCipher>(typedCtx);
        }
    }

    return nullptr;
}

/* ============================================================================
 * IFileSystem
 * ============================================================================ */

/* [VA: 0x1403f36e0 | MOBILeditForensic.exe.c:643993 | FUN_1403f36e0] */
IFileSystem::IFileSystem()
    : m_keyring(std::make_shared<CFscryptKeyring>())
{}

IFileSystem::IFileSystem(std::shared_ptr<CFscryptKeyring> keyring)
    : m_keyring(keyring ? std::move(keyring) : std::make_shared<CFscryptKeyring>())
{}

IFileSystem::~IFileSystem() = default;

/* [VA: 0x1403f39b0 | MOBILeditForensic.exe.c:644227 | FUN_1403f39b0] */
void IFileSystem::addUfsKeyTable(const QByteArray &ufsTable)
{
    if (m_keyring) {
        m_keyring->setUfsKeyTable(ufsTable);
    }
}

/* [VA: 0x1403f39c0 | MOBILeditForensic.exe.c:644236 | FUN_1403f39c0] */
void IFileSystem::addFbeMasterKey(const QByteArray &descriptor, const QByteArray &rawKey)
{
    if (!m_keyring) {
        return;
    }
    m_keyring->addMasterKey(descriptor, rawKey);
    reload();
    bool ok = verifyDecryptedSentinelFiles();
    while (!ok && m_keyring->advanceVariantMode()) {
        reload();
        ok = verifyDecryptedSentinelFiles();
    }
}

QByteArray IFileSystem::addRawMasterKey(const QByteArray &rawKey64,
                                        const QByteArray &optionalDescriptor8)
{
    if (!m_keyring) {
        return QByteArray();
    }
    const QByteArray id = m_keyring->addRawMasterKey(rawKey64, optionalDescriptor8);
    reload();
    return id;
}

/* [VA: 0x1403f3a10 | MOBILeditForensic.exe.c:644257 | FUN_1403f3a10] */
IFsEntry *IFileSystem::findEntry(const FsPathList &pathComponents)
{
    IFsEntry *root = rootEntry();
    if (root == nullptr) {
        return nullptr;
    }
    if (pathComponents.empty()) {
        return root;
    }
    if (!root->isDirectory()) {
        return nullptr;
    }
    return root->findByPath(pathComponents);
}

IFsEntry *IFileSystem::findEntryByPath(const QString &unixPath)
{
    return findEntry(splitUnixPathComponents(unixPath));
}

/* [VA: 0x1403f3ab0 | MOBILeditForensic.exe.c:644291 | FUN_1403f3ab0] */
IFsEntry *IFileSystem::findDirectory(const FsPathList &pathComponents)
{
    IFsEntry *ent = findEntry(pathComponents);
    return (ent != nullptr && ent->isDirectory()) ? ent : nullptr;
}

/* [VA: 0x1403f3b70 | MOBILeditForensic.exe.c:644336 | FUN_1403f3b70] */
IFsEntry *IFileSystem::rootDirectory()
{
    IFsEntry *root = rootEntry();
    return (root != nullptr && root->isDirectory()) ? root : nullptr;
}

/* [VA: 0x1403f3c40 | MOBILeditForensic.exe.c:644401 | FUN_1403f3c40] */
bool IFileSystem::verifyDecryptedSentinelFiles()
{
    if (!m_keyring) {
        return true;
    }

    IFsEntry *root = rootDirectory();
    if (root == nullptr) {
        return false;
    }

    m_keyring->setCaptureOutputEnabled(true);
    struct CaptureReset {
        CFscryptKeyring *kr;
        ~CaptureReset() { kr->setCaptureOutputEnabled(false); }
    } resetGuard{ m_keyring.get() };

    static const char *const kSentinels[3] = {
        "misc/vold/user_keys/de/0/version",
        "misc/vold/user_keys/ce/0/current/version",
        "system/locksettings.db"
    };

    bool foundAnySentinel = false;
    for (int i = 0; i < 3; ++i) {
        IFsEntry *ent = findEntryByPath(QString::fromLatin1(kSentinels[i]));
        if (ent == nullptr || !ent->isFile()) {
            continue;
        }
        foundAnySentinel = true;
        auto stream = ent->openStream();
        if (!stream || !stream->isOpen()) {
            continue;
        }
        uint8_t probe[32]{};
        const size_t n = stream->readAt(0, probe, sizeof(probe));
        if (n == 0) {
            continue;
        }
        if (i < 2) {
            /* `version` sentinel file starts with ASCII digits (e.g. "1\n") */
            if (probe[0] >= '0' && probe[0] <= '9') {
                return true;
            }
        } else {
            /* `locksettings.db` starts with "SQLite format 3\0" */
            if (n >= 15 && std::memcmp(probe, "SQLite format 3", 15) == 0) {
                return true;
            }
        }
    }

    /* If this partition is not a full Android `/data` layout with vold/locksettings
     * sentinels (e.g., general encrypted volume or test image), accept current mode. */
    return !foundAnySentinel;
}

/* ============================================================================
 * CEncryptedFilesystem
 * ============================================================================ */

/* [VA: 0x14046f290 | MOBILeditForensic.exe.c:737374 | FUN_14046f290] */
CEncryptedFilesystem::CEncryptedFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                                           uint64_t partitionByteOffset,
                                           std::shared_ptr<CFscryptKeyring> keyring)
    : IFileSystem(std::move(keyring)),
      m_imgInfo(std::move(imgInfo)),
      m_partitionOffset(partitionByteOffset)
{}

CEncryptedFilesystem::CEncryptedFilesystem(std::shared_ptr<IDataStream> stream,
                                           uint64_t partitionByteOffset,
                                           uint32_t sectorSize,
                                           std::shared_ptr<CFscryptKeyring> keyring)
    : IFileSystem(std::move(keyring)),
      m_imgInfo(std::make_shared<CTskImgInfoBase>(std::move(stream), sectorSize)),
      m_partitionOffset(partitionByteOffset)
{}

CEncryptedFilesystem::~CEncryptedFilesystem() = default;

/* [VA: 0x14046f540 | MOBILeditForensic.exe.c:737586 | FUN_14046f540] */
bool CEncryptedFilesystem::mount()
{
    m_impl.reset();
    if (!m_imgInfo || !m_imgInfo->isOpen()) {
        return false;
    }

    /* 1. Try Ext4 / TSK filesystem first (FUN_14046e1d0) */
    auto tskFs = std::make_unique<CTskFilesystem>(m_imgInfo, m_partitionOffset, m_keyring);
    if (tskFs->mount()) {
        m_impl = std::move(tskFs);
        return true;
    }

    /* 2. Fall back to F2FS filesystem (FUN_140470b80) */
    auto f2fsFs = std::make_unique<CF2fsFilesystem>(m_imgInfo, m_partitionOffset, m_keyring);
    if (f2fsFs->mount()) {
        m_impl = std::move(f2fsFs);
        return true;
    }

    /* 3. Fall back to CPIO / Android Boot Ramdisk filesystem */
    auto ramdiskFs = std::make_unique<CRamdiskFilesystem>(m_imgInfo, m_partitionOffset, 0);
    if (ramdiskFs->mount()) {
        m_impl = std::move(ramdiskFs);
        return true;
    }

    return false;
}

void CEncryptedFilesystem::reload()
{
    if (m_impl) {
        m_impl->reload();
    }
}

IFsEntry *CEncryptedFilesystem::rootEntry()
{
    return m_impl ? m_impl->rootEntry() : nullptr;
}

QString CEncryptedFilesystem::fsTypeName() const
{
    return m_impl ? m_impl->fsTypeName() : QString::fromLatin1("unknown");
}

/* ============================================================================
 * CRamdiskEntry & CRamdiskFilesystem (CPIO `"070701"` / Android Boot Image)
 * ============================================================================ */

/* [VA: 0x140471460 | MOBILeditForensic.exe.c:739061 | FUN_140471460] */
CRamdiskEntry::CRamdiskEntry(const QString &entryName, const CRamdiskMeta &metaInfo)
    : m_name(entryName),
      m_meta(metaInfo)
{}

void CRamdiskEntry::setData(QByteArray payload)
{
    m_meta.setSize(payload.size());
    m_data = std::move(payload);
}

/* [VA: 0x1404729b0 | MOBILeditForensic.exe.c:740254 | FUN_1404729b0] */
std::shared_ptr<IDataStream> CRamdiskEntry::openStream()
{
    if (isDirectory()) {
        return nullptr;
    }
    return std::make_shared<CMemoryDataStream>(m_data);
}

std::vector<IFsEntry *> CRamdiskEntry::listEntries()
{
    std::vector<IFsEntry *> out;
    out.reserve(m_children.size());
    for (const auto &ch : m_children) {
        out.push_back(ch.get());
    }
    return out;
}

CRamdiskEntry *CRamdiskEntry::findDirectChild(const QString &childName) const
{
    for (const auto &ch : m_children) {
        if (ch->name() == childName) {
            return ch.get();
        }
    }
    return nullptr;
}

CRamdiskEntry *CRamdiskEntry::addOrGetChild(std::unique_ptr<CRamdiskEntry> child)
{
    if (!child) {
        return nullptr;
    }
    if (CRamdiskEntry *existing = findDirectChild(child->name())) {
        if (!child->isDirectory()) {
            /* Replace file entry if overwritten later in CPIO stream */
            for (auto &slot : m_children) {
                if (slot.get() == existing) {
                    slot = std::move(child);
                    return slot.get();
                }
            }
        }
        return existing;
    }
    CRamdiskEntry *raw = child.get();
    m_children.push_back(std::move(child));
    return raw;
}

IFsEntry *CRamdiskEntry::findByPath(const FsPathList &components)
{
    if (components.empty()) {
        return this;
    }
    CRamdiskEntry *cur = this;
    for (size_t i = 0; i < components.size(); ++i) {
        if (!cur->isDirectory()) {
            return nullptr;
        }
        cur = cur->findDirectChild(components[i]);
        if (cur == nullptr) {
            return nullptr;
        }
    }
    return cur;
}

/* [VA: 0x140471550 | MOBILeditForensic.exe.c:739092 | FUN_140471550] */
CRamdiskFilesystem::CRamdiskFilesystem(std::shared_ptr<IDataStream> stream,
                                       uint64_t byteOffset,
                                       uint64_t byteLength)
    : m_stream(std::move(stream)),
      m_offset(byteOffset),
      m_length(byteLength)
{}

CRamdiskFilesystem::CRamdiskFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                                       uint64_t byteOffset,
                                       uint64_t byteLength)
    : m_imgInfo(std::move(imgInfo)),
      m_offset(byteOffset),
      m_length(byteLength)
{}

CRamdiskFilesystem::~CRamdiskFilesystem() = default;

void CRamdiskFilesystem::reload()
{
    mount();
}

/* [VA: 0x140474790 | MOBILeditForensic.exe.c:741772 | FUN_140474790] */
bool CRamdiskFilesystem::extractBootRamdiskSlice(std::vector<uint8_t> &outCpioBytes)
{
    outCpioBytes.clear();

    auto readSlice = [this](uint64_t relOff, void *dst, size_t len) -> size_t {
        if (m_imgInfo && m_imgInfo->isOpen()) {
            const int64_t got = m_imgInfo->read(m_offset + relOff, dst, len, true);
            return (got > 0) ? static_cast<size_t>(got) : 0U;
        }
        if (m_stream && m_stream->isOpen()) {
            return m_stream->readAt(m_offset + relOff, dst, len);
        }
        return 0U;
    };

    uint64_t totalAvail = 0;
    if (m_length != 0) {
        totalAvail = m_length;
    } else if (m_imgInfo && m_imgInfo->isOpen() && m_imgInfo->size() > m_offset) {
        totalAvail = m_imgInfo->size() - m_offset;
    } else if (m_stream && m_stream->isOpen() && m_stream->size() > m_offset) {
        totalAvail = m_stream->size() - m_offset;
    }
    if (totalAvail < 110ULL) {
        return false;
    }

    uint8_t hdr[4096]{};
    const size_t hdrGot = readSlice(0, hdr, std::min<uint64_t>(sizeof(hdr), totalAvail));
    if (hdrGot < 64U) {
        return false;
    }

    /* Case 1: Direct CPIO newc archive (`"070701"` or `"070702"`) */
    if (std::memcmp(hdr, "070701", 6) == 0 || std::memcmp(hdr, "070702", 6) == 0) {
        const size_t cap = static_cast<size_t>(std::min<uint64_t>(totalAvail, 0x10000000ULL));
        outCpioBytes.resize(cap, 0);
        const size_t got = readSlice(0, outCpioBytes.data(), cap);
        outCpioBytes.resize(got);
        return got >= 110U;
    }

    /* Optional `DHTB` 512-byte wrapper header */
    uint64_t bootBase = 0;
    if (std::memcmp(hdr, "DHTB", 4) == 0 && totalAvail > 512ULL + 64ULL) {
        bootBase = 512ULL;
        if (readSlice(bootBase, hdr, std::min<uint64_t>(sizeof(hdr), totalAvail - bootBase)) < 64U) {
            return false;
        }
    }

    auto alignUp = [](uint64_t v, uint64_t page) -> uint64_t {
        return (page != 0) ? ((v + page - 1ULL) / page) * page : v;
    };

    /* Case 2: Android `ANDROID!` boot image header (v0..v4) */
    if (std::memcmp(hdr, "ANDROID!", 8) == 0) {
        uint32_t kernelSize = 0;
        uint32_t ramdiskSize = 0;
        uint32_t pageSize = 2048U;
        uint32_t headerVer = 0;
        std::memcpy(&kernelSize, hdr + 8, 4);
        std::memcpy(&ramdiskSize, hdr + 16, 4);
        std::memcpy(&pageSize, hdr + 36, 4);
        std::memcpy(&headerVer, hdr + 40, 4);

        uint64_t ramdiskOff = 0;
        if (headerVer >= 3U) {
            /* Boot image v3/v4: fixed 4096 page size; kernel_size @+8, ramdisk_size @+12 */
            pageSize = 4096U;
            std::memcpy(&kernelSize, hdr + 8, 4);
            std::memcpy(&ramdiskSize, hdr + 12, 4);
            ramdiskOff = bootBase + pageSize + alignUp(kernelSize, pageSize);
        } else {
            if (pageSize < 512U || pageSize > 65536U) {
                pageSize = 2048U;
            }
            ramdiskOff = bootBase + pageSize + alignUp(kernelSize, pageSize);
        }

        if (ramdiskSize == 0 || ramdiskOff + ramdiskSize > totalAvail) {
            return false;
        }
        outCpioBytes.resize(ramdiskSize, 0);
        const size_t got = readSlice(ramdiskOff, outCpioBytes.data(), ramdiskSize);
        outCpioBytes.resize(got);
        return got >= 110U;
    }

    /* Case 3: Android `VNDRBOOT` vendor_boot header (v3/v4) */
    if (std::memcmp(hdr, "VNDRBOOT", 8) == 0) {
        uint32_t pageSize = 2048U;
        uint32_t vendorRamdiskSize = 0;
        std::memcpy(&pageSize, hdr + 12, 4);
        std::memcpy(&vendorRamdiskSize, hdr + 24, 4);
        if (pageSize < 512U || pageSize > 65536U) {
            pageSize = 2048U;
        }
        const uint64_t ramdiskOff = bootBase + alignUp(2112ULL, pageSize);
        if (vendorRamdiskSize == 0 || vendorRamdiskSize > (256U * 1024U * 1024U) ||
            ramdiskOff + vendorRamdiskSize > totalAvail) {
            return false;
        }
        outCpioBytes.resize(vendorRamdiskSize, 0);
        const size_t got = readSlice(ramdiskOff, outCpioBytes.data(), vendorRamdiskSize);
        outCpioBytes.resize(got);
        return got >= 110U;
    }

    return false;
}

/* [VA: 0x1404722e0 | MOBILeditForensic.exe.c:739835 | FUN_1404722e0] */
bool CRamdiskFilesystem::mount()
{
    m_root.reset();
    std::vector<uint8_t> cpioBytes;
    if (!extractBootRamdiskSlice(cpioBytes)) {
        return false;
    }
    return parseCpioNewc(cpioBytes.data(), cpioBytes.size());
}

/* [VA: 0x140472d00 | MOBILeditForensic.exe.c:740460 | FUN_140472d00] */
bool CRamdiskFilesystem::parseCpioNewc(const uint8_t *data, size_t len)
{
    m_root.reset();
    if (data == nullptr || len < 110U) {
        return false;
    }
    if (std::memcmp(data, "070701", 6) != 0 && std::memcmp(data, "070702", 6) != 0) {
        return false;
    }

    CRamdiskMeta rootMeta(EFsEntryType::Directory, 0, 040755U, 0, 0, 0, 1);
    m_root = std::make_unique<CRamdiskEntry>(QString(), rootMeta);

    std::map<uint32_t, QByteArray> hardlinkPayloadByIno;
    size_t pos = 0;
    size_t parsedCount = 0;

    while (pos + 110U <= len) {
        if (std::memcmp(data + pos, "070701", 6) != 0 &&
            std::memcmp(data + pos, "070702", 6) != 0) {
            break;
        }

        bool ok = true;
        const uint32_t ino      = parseHex8(data + pos + 6, ok);
        const uint32_t mode     = parseHex8(data + pos + 14, ok);
        const uint32_t uid      = parseHex8(data + pos + 22, ok);
        const uint32_t gid      = parseHex8(data + pos + 30, ok);
        const uint32_t nlink    = parseHex8(data + pos + 38, ok);
        const uint32_t mtime    = parseHex8(data + pos + 46, ok);
        const uint32_t filesize = parseHex8(data + pos + 54, ok);
        const uint32_t namesize = parseHex8(data + pos + 94, ok);
        if (!ok || namesize == 0 || namesize > 65536U || filesize > (256U * 1024U * 1024U)) {
            break;
        }

        const size_t nameStart = pos + 110U;
        if (nameStart + namesize > len) {
            break;
        }
        const size_t rawNameLen = (data[nameStart + namesize - 1U] == 0U)
            ? (namesize - 1U)
            : namesize;
        const QString entryPath = QString::fromUtf8(
            reinterpret_cast<const char *>(data + nameStart),
            static_cast<int>(rawNameLen));

        const size_t dataStart = (nameStart + namesize + 3U) & ~size_t(3U);
        if (dataStart + filesize > len) {
            break;
        }

        if (entryPath == QString::fromLatin1("TRAILER!!!")) {
            ++parsedCount;
            break;
        }

        const FsPathList parts = splitUnixPathComponents(entryPath);
        if (!parts.empty()) {
            /* Ensure intermediate parent directories exist */
            CRamdiskEntry *parentDir = m_root.get();
            for (size_t i = 0; i + 1 < parts.size(); ++i) {
                CRamdiskEntry *next = parentDir->findDirectChild(parts[i]);
                if (next == nullptr) {
                    CRamdiskMeta dirMeta(EFsEntryType::Directory, 0, 040755U, uid, gid, mtime, 0);
                    next = parentDir->addOrGetChild(
                        std::make_unique<CRamdiskEntry>(parts[i], dirMeta));
                }
                parentDir = next;
            }

            EFsEntryType eType = EFsEntryType::RegularFile;
            switch (mode & 0xF000U) {
            case 0x4000U: eType = EFsEntryType::Directory; break;
            case 0xA000U: eType = EFsEntryType::Symlink; break;
            case 0x8000U: eType = EFsEntryType::RegularFile; break;
            default:      eType = EFsEntryType::Special; break;
            }

            CRamdiskMeta meta(eType, filesize, mode, uid, gid, mtime, ino);
            auto node = std::make_unique<CRamdiskEntry>(parts.back(), meta);

            QByteArray payload(reinterpret_cast<const char *>(data + dataStart),
                               static_cast<int>(filesize));
            if (eType == EFsEntryType::RegularFile) {
                if (filesize == 0 && nlink > 1U) {
                    auto it = hardlinkPayloadByIno.find(ino);
                    if (it != hardlinkPayloadByIno.end()) {
                        payload = it->second;
                    }
                } else if (filesize > 0 && nlink > 1U) {
                    hardlinkPayloadByIno[ino] = payload;
                }
                node->setData(std::move(payload));
            } else if (eType == EFsEntryType::Symlink) {
                node->setSymlinkTarget(QString::fromUtf8(payload.constData(), payload.size()));
                node->setData(std::move(payload));
            }

            parentDir->addOrGetChild(std::move(node));
        }

        ++parsedCount;
        pos = (dataStart + filesize + 3U) & ~size_t(3U);
    }

    if (parsedCount == 0) {
        m_root.reset();
        return false;
    }
    return true;
}

} // namespace filesystem_library
