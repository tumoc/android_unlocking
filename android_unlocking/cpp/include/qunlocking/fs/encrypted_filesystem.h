/*
 * include/qunlocking/fs/encrypted_filesystem.h
 * Reconstructed C++17 declarations for filesystem interfaces (`IFsMeta`, `IFsEntry`,
 * `IFileSystem`), Linux fscrypt keyring & `CCryptContextGenericBase` binding
 * (`CFscryptInodeCipher`, `CFscryptKeyring`), `CEncryptedFilesystem` (Ext4 + F2FS
 * auto-mounter with fscrypt AES-256-CBC-CTS filename & AES-256-XTS content decryption),
 * and `CRamdiskFilesystem` (Android boot image & CPIO newc `070701` ramdisk parser).
 *
 * Original units:
 *   - IFileSystem & fscrypt keyring : 0x1403f36e0..0x1403f40b0, 0x14046b160..0x14046b320
 *   - EncryptedFilesystem.cpp       : 0x14046f290..0x14046f730
 *   - RamdiskFilesystem.cpp         : 0x140471460..0x1404771f0
 */
#ifndef MOBILEDIT_QUNLOCKING_FS_ENCRYPTED_FILESYSTEM_H
#define MOBILEDIT_QUNLOCKING_FS_ENCRYPTED_FILESYSTEM_H

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/CryptContext.h"
#include "qunlocking/fs/pi_databuffer.h"

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace filesystem_library {

class CTskImgInfoParent;

/* ============================================================================
 * EFsEntryType — Entry type enum matching vftable slot +0x08 of IFsMeta
 * Evidence: FUN_1403f3bc0 checks {1, 6, 8} for file-like; FUN_1403f3c10 checks {2} for dir.
 * ============================================================================ */
enum class EFsEntryType : int32_t {
    Unknown     = 0,
    RegularFile = 1,
    Directory   = 2,
    CharDevice  = 3,
    BlockDevice = 4,
    Fifo        = 5,
    Symlink     = 6,
    Socket      = 7,
    Special     = 8
};

/* ============================================================================
 * IFsMeta — Virtual metadata interface for filesystem entries
 * ============================================================================ */
class IFsMeta {
public:
    virtual ~IFsMeta() = default;

    virtual int32_t entryType() const = 0;       /* vft[1] +0x08 */
    virtual int64_t size() const = 0;            /* vft[2] +0x10 */
    virtual int64_t mtime() const { return 0; }  /* vft[3] +0x18 */
    virtual int64_t ctime() const { return 0; }  /* vft[4] +0x20 */
    virtual int64_t atime() const { return 0; }  /* vft[5] +0x28 */
    virtual int64_t crtime() const { return 0; } /* vft[6] +0x30 */
    virtual uint32_t mode() const { return 0; }  /* vft[7] +0x38 */
    virtual uint32_t uid() const { return 0; }   /* vft[8] +0x40 */
    virtual uint32_t gid() const { return 0; }   /* vft[9] +0x48 */
    virtual uint64_t inode() const { return 0; } /* vft[10] +0x50 */
    virtual bool isEncrypted() const { return false; }
};

/* ============================================================================
 * IFsEntry — Unified directory / file / symlink node interface
 * Evidence: vftable slots in FUN_1403f3a10..FUN_1403f3c10:
 *   +0x00: ~IFsEntry()
 *   +0x08: name()
 *   +0x10: setName()
 *   +0x18: meta()
 *   +0x20: openStream()
 *   +0x28: listEntries()
 *   +0x30: findByPath(const QStringList &)
 * ============================================================================ */
class IFsEntry {
public:
    virtual ~IFsEntry() = default;

    virtual QString name() const = 0;                                   /* +0x08 */
    virtual void setName(const QString &newName) = 0;                   /* +0x10 */
    virtual const IFsMeta *meta() const = 0;                            /* +0x18 */
    virtual std::shared_ptr<IDataStream> openStream() = 0;              /* +0x20 */
    virtual std::vector<IFsEntry *> listEntries() = 0;                  /* +0x28 */
    virtual IFsEntry *findByPath(const FsPathList &components) = 0;     /* +0x30 */

    virtual QString symlinkTarget() { return QString(); }

    /* FUN_1403f3bc0 — true if RegularFile (1), Symlink (6), or Special (8) */
    bool isFile() const;

    /* FUN_1403f3c10 — true if Directory (2) */
    bool isDirectory() const;

    bool isSymlink() const
    {
        const IFsMeta *m = meta();
        return (m != nullptr) && (m->entryType() == static_cast<int32_t>(EFsEntryType::Symlink));
    }

    IFsEntry *findEntry(const QString &relativePath);
};

using IEntry = IFsEntry;

/* ============================================================================
 * Linux fscrypt xattr (`encryption.ctx` / index 9 `"c"`) on-disk structures
 * ============================================================================ */
#pragma pack(push, 1)
struct FscryptContextV1Disk {
    uint8_t version;                      /* 1 */
    uint8_t contents_encryption_mode;     /* 1 = AES-256-XTS */
    uint8_t filenames_encryption_mode;    /* 4 = AES-256-CBC-CTS */
    uint8_t flags;                        /* padding flags (low 2 bits: 4 << (flags & 3)) */
    uint8_t master_key_descriptor[8];
    uint8_t nonce[16];
}; /* sizeof == 28 (0x1C) */

struct FscryptContextV2Disk {
    uint8_t version;                      /* 2 */
    uint8_t contents_encryption_mode;     /* 1 = AES-256-XTS */
    uint8_t filenames_encryption_mode;    /* 4 = AES-256-CBC-CTS */
    uint8_t flags;
    uint8_t reserved[4];
    uint8_t master_key_identifier[16];
    uint8_t nonce[16];
}; /* sizeof == 40 (0x28) */
#pragma pack(pop)

/* ============================================================================
 * CFscryptInodeCipher — Bound per-inode / per-directory fscrypt decryptor
 * Wraps reconstructed `qunlocking::CCryptContextGenericBase*` (from CryptContext.cpp
 * FUN_140492900) and/or derived fscrypt v1/v2 per-inode AES-256-XTS (64B) /
 * AES-256-CBC-CTS (32B) keys for on-the-fly filename & 4KB block decryption.
 * ============================================================================ */
class CFscryptInodeCipher {
public:
    CFscryptInodeCipher() = default;
    ~CFscryptInodeCipher();

    CFscryptInodeCipher(const CFscryptInodeCipher &) = delete;
    CFscryptInodeCipher &operator=(const CFscryptInodeCipher &) = delete;

    /* Construct wrapping a reconstructed qunlocking::CCryptContextGenericBase* */
    explicit CFscryptInodeCipher(qunlocking::CCryptContextGenericBase *legacyCtx,
                                 uint8_t flags = 0x02);

    /* Construct with directly derived fscrypt v1/v2 key material */
    CFscryptInodeCipher(uint8_t version,
                        uint8_t contentMode,
                        uint8_t filenameMode,
                        uint8_t flags,
                        const std::vector<uint8_t> &derivedKey,
                        const uint8_t ivSeed16[16]);

    bool isValid() const { return m_legacyCtx != nullptr || !m_derivedKey.empty(); }
    uint8_t version() const { return m_version; }
    uint8_t contentMode() const { return m_contentMode; }
    uint8_t filenameMode() const { return m_filenameMode; }
    qunlocking::CCryptContextGenericBase *rawCryptContext() const { return m_legacyCtx; }

    /* Decrypt a 4096-byte (or sector-sized) file content block via AES-256-XTS
     * (delegates to qunlocking::decryptContentXts FUN_140493330 when m_legacyCtx != nullptr,
     *  or qunlocking_cng::aesXtsCrypt with 16-byte LE logicalBlockIndex tweak). */
    bool decryptContentBlock(const void *cipherIn,
                             size_t byteLen,
                             uint64_t fileByteOffset,
                             uint64_t logicalBlockIndex,
                             void *plainOut,
                             uint64_t physicalBlockIndex = 0) const;

    void setPartitionStartLba(uint64_t lba) { m_partitionStartLba = lba; }
    void setFilenameKey(const std::vector<uint8_t> &key) { m_filenameKey = key; }

    /* Decrypt an encrypted directory entry filename or symlink target via AES-256-CBC-CTS
     * (delegates to qunlocking::decryptFilenameCts FUN_140493770 when m_legacyCtx != nullptr,
     *  or qunlocking_cng::aesCbcCtsCrypt with zero IV, stripping trailing NUL padding). */
    bool decryptFilename(const void *cipherIn,
                         size_t cipherLen,
                         QByteArray &plainOut) const;

    static QString encodeNoKeyFilename(const void *rawBytes, size_t rawLen);

private:
    qunlocking::CCryptContextGenericBase *m_legacyCtx = nullptr;
    uint8_t                               m_version = 0;
    uint8_t                               m_contentMode = 1;
    uint8_t                               m_filenameMode = 4;
    uint8_t                               m_flags = 2;
    std::vector<uint8_t>                  m_derivedKey;
    std::vector<uint8_t>                  m_filenameKey;
    uint8_t                               m_ivSeed[16]{};
    uint64_t                              m_partitionStartLba = 0;
};

/* ============================================================================
 * CFscryptKeyring — Keyring & CryptContext factory shared across a mounted FS
 * Reconstructed from `FUN_14046ada0..FUN_14046b2f0`:
 *   - Stores `0x48`-byte FBE v1 records (8B descriptor + 64B key), FBE v2
 *     identifiers (16B HKDF identifier + 64B key), and Huawei 0x780-byte UFS table.
 *   - Invokes `qunlocking::createCryptContextsForRecords` (`FUN_140492900`) and
 *     standard Linux fscrypt v1 (AES-128-ECB) / v2 (HKDF-SHA512) derivation.
 * ============================================================================ */
struct SFbeMasterKeyEntry {
    QByteArray descriptor8;     /* 8-byte v1 key descriptor (optional) */
    QByteArray identifier16;    /* 16-byte v2 HKDF-SHA512 key identifier */
    QByteArray rawKey;          /* 64-byte raw FBE master key */
};

class CFscryptKeyring {
public:
    CFscryptKeyring();
    ~CFscryptKeyring();

    /* FUN_14046ada0 — Set Huawei UFS key slot table (0x780 bytes) or extra key */
    void setUfsKeyTable(const QByteArray &ufsTable);
    const QByteArray &ufsKeyTable() const { return m_ufsKeyTable; }

    /* FUN_14046ae00 — Add v1 (8-byte descriptor) or v2 (16-byte identifier) + 64B master key */
    void addMasterKey(const QByteArray &descriptorOrId, const QByteArray &rawKey64);

    /* Convenience: register a 64-byte raw master key (auto-computes v2 16B identifier) */
    QByteArray addRawMasterKey(const QByteArray &rawKey64,
                               const QByteArray &optionalV1Descriptor8 = QByteArray());

    /* FUN_14046b2e0 — Set filesystem superblock s_uuid (16 bytes) used as HKDF/Samsung salt */
    void setVolumeUuid(const QByteArray &uuid16);
    const QByteArray &volumeUuid() const { return m_volumeUuid; }

    void setBlockParam(void *blockParam) { m_blockParam = blockParam; }
    void *blockParam() const { return m_blockParam; }

    void setPartitionStartLba(uint64_t lba) { m_partitionStartLba = lba; }
    uint64_t partitionStartLba() const { return m_partitionStartLba; }

    /* FUN_14046b280 / FUN_14046b2a0 — Raw decrypted block capture for variant probing */
    void setCaptureOutputEnabled(bool enabled) { m_captureOutput = enabled; }
    bool captureOutputEnabled() const { return m_captureOutput; }
    QByteArray capturedOutput() const { return m_capturedBuffer; }

    /* FUN_14046b2f0 — Advance variant index across CryptContext mode table */
    bool advanceVariantMode();
    void resetVariantMode() { m_currentModeIdx = 0; }
    int32_t currentVariantMode() const { return m_currentModeIdx; }

    bool hasKeys() const { return !m_keys.empty() || !m_ufsKeyTable.isEmpty(); }
    const std::vector<SFbeMasterKeyEntry> &keys() const { return m_keys; }

    /* FUN_14046b160 — Build per-inode cipher from raw `encryption.ctx` xattr bytes */
    std::shared_ptr<CFscryptInodeCipher> createCipherFromXattr(const void *xattrBytes,
                                                               size_t xattrLen,
                                                               uint32_t inodeNum = 0);

    /* Compute Linux fscrypt v2 16-byte master_key_identifier from 64-byte master key */
    static QByteArray computeV2KeyIdentifier(const void *rawKey64, size_t keyLen);

private:
    void rebuildLegacyRecordBuffer();

    std::vector<SFbeMasterKeyEntry> m_keys;
    std::vector<uint8_t>            m_legacyRecords0x48; /* contiguous 0x48-byte records */
    MsvcStdString                   m_ufsKeyTableStd{};
    QByteArray                      m_ufsKeyTable;
    QByteArray                      m_volumeUuid;
    QByteArray                      m_capturedBuffer;
    void                           *m_blockParam = nullptr;
    uint64_t                        m_partitionStartLba = 0;
    int32_t                         m_totalModes = 0;
    int32_t                         m_currentModeIdx = 0;
    bool                            m_captureOutput = false;
};

/* ============================================================================
 * IFileSystem — Base filesystem mount & lookup interface
 * Reconstructed from `0x1403f36e0..0x1403f40b0`
 * ============================================================================ */
class IFileSystem {
public:
    IFileSystem();
    explicit IFileSystem(std::shared_ptr<CFscryptKeyring> keyring);
    virtual ~IFileSystem();

    virtual IFsEntry *rootEntry() = 0;                  /* vft[1] +0x08 */
    virtual void reload() = 0;                          /* vft[2] +0x10 */
    virtual bool mount() = 0;                           /* vft[3] +0x18 */
    virtual QString fsTypeName() const = 0;             /* vft[4] +0x20 */

    /* FUN_1403f39b0 — Attach UFS key table */
    void addUfsKeyTable(const QByteArray &ufsTable);

    /* FUN_1403f39c0 — Add FBE master key (descriptor + 64B key) & auto-probe variant */
    void addFbeMasterKey(const QByteArray &descriptor, const QByteArray &rawKey);

    /* Convenience overload accepting raw 64B key with optional v1 8B descriptor */
    QByteArray addRawMasterKey(const QByteArray &rawKey64,
                               const QByteArray &optionalDescriptor8 = QByteArray());

    /* FUN_1403f3a10 — Resolve path components from root */
    IFsEntry *findEntry(const FsPathList &pathComponents);
    IFsEntry *findEntryByPath(const QString &unixPath);

    /* FUN_1403f3ab0 — Resolve directory by path components */
    IFsEntry *findDirectory(const FsPathList &pathComponents);

    /* FUN_1403f3b70 — Return root entry if it is a valid directory */
    IFsEntry *rootDirectory();

    /* FUN_1403f3c40 — Verify decrypted Android sentinel files (`version` / `locksettings.db`) */
    bool verifyDecryptedSentinelFiles();

    std::shared_ptr<CFscryptKeyring> keyring() const { return m_keyring; }
    const QByteArray &volumeUuid() const { return m_keyring->volumeUuid(); }

protected:
    std::shared_ptr<CFscryptKeyring> m_keyring;
};

/* ============================================================================
 * CEncryptedFilesystem — Auto-detecting Ext4 / F2FS fscrypt-aware filesystem
 * Reconstructed from `EncryptedFilesystem.cpp` (0x14046f290..0x14046f730):
 *   Tries mounting `CTskFilesystem` (Ext4) first, falling back to `CF2fsFilesystem`
 *   (F2FS), sharing `CFscryptKeyring` for transparent AES-256-CBC-CTS filename
 *   and AES-256-XTS file content decryption.
 * ============================================================================ */
class CEncryptedFilesystem : public IFileSystem {
public:
    CEncryptedFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                         uint64_t partitionByteOffset = 0,
                         std::shared_ptr<CFscryptKeyring> keyring = nullptr);

    CEncryptedFilesystem(std::shared_ptr<IDataStream> stream,
                         uint64_t partitionByteOffset = 0,
                         uint32_t sectorSize = 512,
                         std::shared_ptr<CFscryptKeyring> keyring = nullptr);

    ~CEncryptedFilesystem() override;

    bool mount() override;                              /* FUN_14046f540 */
    void reload() override;                             /* FUN_14046f6e0 */
    IFsEntry *rootEntry() override;                     /* FUN_14046f700 */
    QString fsTypeName() const override;

    IFileSystem *underlyingFilesystem() const { return m_impl.get(); }

private:
    std::shared_ptr<CTskImgInfoParent> m_imgInfo;
    uint64_t                           m_partitionOffset = 0;
    std::unique_ptr<IFileSystem>       m_impl;
};

/* ============================================================================
 * CRamdiskFilesystem — Android Boot Image & CPIO newc (`070701`/`070702`) FS
 * Reconstructed from `0x140471460..0x1404771f0`
 * ============================================================================ */
class CRamdiskMeta : public IFsMeta {
public:
    CRamdiskMeta() = default;
    CRamdiskMeta(EFsEntryType type, int64_t sz, uint32_t modeBits,
                 uint32_t uidVal, uint32_t gidVal, int64_t mtimeVal, uint64_t inoVal)
        : m_type(type),
          m_size(sz),
          m_mtime(mtimeVal),
          m_mode(modeBits),
          m_uid(uidVal),
          m_gid(gidVal),
          m_inode(inoVal)
    {}

    int32_t entryType() const override { return static_cast<int32_t>(m_type); }
    int64_t size() const override { return m_size; }
    int64_t mtime() const override { return m_mtime; }
    uint32_t mode() const override { return m_mode; }
    uint32_t uid() const override { return m_uid; }
    uint32_t gid() const override { return m_gid; }
    uint64_t inode() const override { return m_inode; }

    void setSize(int64_t sz) { m_size = sz; }

private:
    EFsEntryType m_type = EFsEntryType::Unknown;
    int64_t      m_size = 0;
    int64_t      m_mtime = 0;
    uint32_t     m_mode = 0;
    uint32_t     m_uid = 0;
    uint32_t     m_gid = 0;
    uint64_t     m_inode = 0;
};

class CRamdiskEntry : public IFsEntry {
public:
    CRamdiskEntry(const QString &entryName, const CRamdiskMeta &metaInfo);
    ~CRamdiskEntry() override = default;

    QString name() const override { return m_name; }
    void setName(const QString &newName) override { m_name = newName; }
    const IFsMeta *meta() const override { return &m_meta; }
    std::shared_ptr<IDataStream> openStream() override;
    std::vector<IFsEntry *> listEntries() override;
    IFsEntry *findByPath(const FsPathList &components) override;
    QString symlinkTarget() override { return m_symlinkTarget; }

    void setData(QByteArray payload);
    void setSymlinkTarget(const QString &target) { m_symlinkTarget = target; }
    CRamdiskEntry *addOrGetChild(std::unique_ptr<CRamdiskEntry> child);
    CRamdiskEntry *findDirectChild(const QString &childName) const;

private:
    QString                                     m_name;
    CRamdiskMeta                                m_meta;
    QByteArray                                  m_data;
    QString                                     m_symlinkTarget;
    std::vector<std::unique_ptr<CRamdiskEntry>> m_children;
};

class CRamdiskFilesystem : public IFileSystem {
public:
    explicit CRamdiskFilesystem(std::shared_ptr<IDataStream> stream,
                                uint64_t byteOffset = 0,
                                uint64_t byteLength = 0);

    explicit CRamdiskFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                                uint64_t byteOffset = 0,
                                uint64_t byteLength = 0);

    ~CRamdiskFilesystem() override;

    bool mount() override;
    void reload() override;
    IFsEntry *rootEntry() override { return m_root.get(); }
    QString fsTypeName() const override { return QString::fromLatin1("ramdisk"); }

    /* Parse raw CPIO `"070701"` / `"070702"` archive bytes directly */
    bool parseCpioNewc(const uint8_t *data, size_t len);

private:
    bool extractBootRamdiskSlice(std::vector<uint8_t> &outCpioBytes);

    std::shared_ptr<IDataStream>       m_stream;
    std::shared_ptr<CTskImgInfoParent> m_imgInfo;
    uint64_t                           m_offset = 0;
    uint64_t                           m_length = 0;
    std::unique_ptr<CRamdiskEntry>     m_root;
};

} // namespace filesystem_library

#endif // MOBILEDIT_QUNLOCKING_FS_ENCRYPTED_FILESYSTEM_H
