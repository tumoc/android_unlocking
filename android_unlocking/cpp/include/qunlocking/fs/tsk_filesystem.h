/*
 * include/qunlocking/fs/tsk_filesystem.h
 * Reconstructed C++17 declarations for SleuthKit-compatible physical/FDE/DM image
 * wrappers (`CTskImgInfoParent`, `CTskImgInfoBase`, `CTskImgInfo`, `CTskImgInfoDm`,
 * `CTskImgInfoFde`), Ext4 filesystem classes (`CBasicMeta`, `CTskDirectory`,
 * `CTskFile`, `CTskFilesystem`, `CTskFileInputStream`), and self-contained minimal
 * GPT + Ext4 reader `filesystem_library::tsk_min` (zero libtsk external dependency).
 *
 * Original units:
 *   - TskImgInfo.cpp        : 0x1403f19d0..0x1403f36d0, 0x1403f4d20
 *   - CTskFilesystem/File   : 0x14046c540..0x14046f280
 *   - tsk_directory.cpp     : 0x1404d8fd0..0x1404db730
 *   - CTskFileInputStream   : 0x14050a210..0x14050a540
 *   - tsk_ext4_minimal.cpp  : Self-contained GPT (`EFI PART`) + Ext4 (`0xEF53`) engine
 */
#ifndef MOBILEDIT_QUNLOCKING_FS_TSK_FILESYSTEM_H
#define MOBILEDIT_QUNLOCKING_FS_TSK_FILESYSTEM_H

#include "qunlocking/fs/encrypted_filesystem.h"

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace filesystem_library {

/* ============================================================================
 * CTskImgInfo Hierarchy — Sector-aware image & partition readers (FDE / DM / Raw)
 * Reconstructed from `TskImgInfo.cpp` (0x1403f19d0..0x1403f36d0)
 * ============================================================================ */
struct SDmLinearExtent {
    uint64_t logicalOffset = 0;     /* Logical byte offset inside DM virtual volume */
    uint64_t byteLength = 0;        /* Length in bytes */
    uint64_t physicalOffset = 0;    /* Physical byte offset inside backing image */
};

class CTskImgInfoParent {
public:
    virtual ~CTskImgInfoParent() = default;

    virtual bool isOpen() const = 0;
    virtual void close() = 0;
    virtual uint64_t size() const = 0;
    virtual uint32_t sectorSize() const = 0;

    /* Read `len` bytes at `byteOffset` (relative to this image view).
     * When `decrypt == true`, FDE wrappers apply sector-aligned decryption. */
    virtual int64_t read(uint64_t byteOffset, void *buf, size_t len, bool decrypt = true) = 0;
};

/* Raw stream / file backed image (`FUN_1403f1a30`) */
class CTskImgInfoBase : public CTskImgInfoParent {
public:
    explicit CTskImgInfoBase(std::shared_ptr<IDataStream> stream,
                             uint32_t sectorSize = 512);
    CTskImgInfoBase(const QString &imagePath, uint32_t sectorSize = 512);
    ~CTskImgInfoBase() override;

    bool isOpen() const override;
    void close() override;
    uint64_t size() const override;
    uint32_t sectorSize() const override { return m_sectorSize; }
    int64_t read(uint64_t byteOffset, void *buf, size_t len, bool decrypt = true) override;

    std::shared_ptr<IDataStream> backingStream() const { return m_stream; }

private:
    std::shared_ptr<IDataStream> m_stream;
    uint32_t                     m_sectorSize = 512;
    bool                         m_closed = false;
};

/* Sub-range partition view over a parent image (`FUN_1403f1ad0`) */
class CTskImgInfo : public CTskImgInfoParent {
public:
    CTskImgInfo(std::shared_ptr<CTskImgInfoParent> parent,
                uint64_t byteOffset = 0,
                uint64_t byteLength = 0,
                uint32_t sectorSizeOverride = 0);
    ~CTskImgInfo() override;

    bool isOpen() const override;
    void close() override;
    uint64_t size() const override;
    uint32_t sectorSize() const override;
    int64_t read(uint64_t byteOffset, void *buf, size_t len, bool decrypt = true) override;

    uint64_t partitionOffset() const { return m_byteOffset; }
    std::shared_ptr<CTskImgInfoParent> parent() const { return m_parent; }

protected:
    std::shared_ptr<CTskImgInfoParent> m_parent;
    uint64_t                           m_byteOffset = 0;
    uint64_t                           m_byteLength = 0;
    uint32_t                           m_sectorSize = 512;
    bool                               m_closed = false;
};

/* Device-Mapper (`super` dynamic partitions) linear extent image (`FUN_1403f1b70`) */
class CTskImgInfoDm : public CTskImgInfoParent {
public:
    CTskImgInfoDm(std::shared_ptr<CTskImgInfoParent> parent,
                  std::vector<SDmLinearExtent> extents,
                  uint32_t sectorSizeOverride = 0);
    ~CTskImgInfoDm() override;

    bool isOpen() const override;
    void close() override;
    uint64_t size() const override { return m_totalSize; }
    uint32_t sectorSize() const override;
    int64_t read(uint64_t byteOffset, void *buf, size_t len, bool decrypt = true) override;

    const std::vector<SDmLinearExtent> &extents() const { return m_extents; }

private:
    std::shared_ptr<CTskImgInfoParent> m_parent;
    std::vector<SDmLinearExtent>       m_extents;
    uint64_t                           m_totalSize = 0;
    uint32_t                           m_sectorSize = 512;
    bool                               m_closed = false;
};

/* Full-Disk Encryption (FDE / FBE metadata) sector-decrypting image (`FUN_1403f1ca0`) */
class CTskImgInfoFde : public CTskImgInfo {
public:
    CTskImgInfoFde(std::shared_ptr<CTskImgInfoParent> parent,
                   uint64_t partitionByteOffset,
                   uint64_t partitionByteLength,
                   CBlockDecryptor *decryptor = nullptr);
    ~CTskImgInfoFde() override;

    /* FUN_1403f3680 — Attach block decryptor & configure MTK partition LBA offset */
    void setBlockDecryptor(CBlockDecryptor *decryptor);
    CBlockDecryptor *blockDecryptor() const { return m_decryptor; }

    /* FUN_1403f3370 — Sector-aligned read + CBlockDecryptor::decryptSector */
    int64_t read(uint64_t byteOffset, void *buf, size_t len, bool decrypt = true) override;

private:
    CBlockDecryptor *m_decryptor = nullptr;
};

/* ============================================================================
 * filesystem_library::tsk_min — Self-contained GPT + Ext4 parser
 * Implemented in `runtime/tsk_ext4_minimal.cpp`
 * ============================================================================ */
namespace tsk_min {

constexpr uint64_t GPT_HEADER_SIGNATURE      = 0x5452415020494645ULL; /* "EFI PART" */
constexpr uint16_t EXT4_SUPER_MAGIC          = 0xEF53U;
constexpr uint16_t EXT4_EXTENT_MAGIC         = 0xF30AU;
constexpr uint32_t EXT4_XATTR_MAGIC          = 0xEA020000U;
constexpr uint32_t EXT4_ROOT_INO             = 2U;

/* Ext4 inode i_flags */
constexpr uint32_t EXT4_ENCRYPT_FL           = 0x00000800U;
constexpr uint32_t EXT4_INDEX_FL             = 0x00001000U;
constexpr uint32_t EXT4_EXTENTS_FL           = 0x00080000U;
constexpr uint32_t EXT4_INLINE_DATA_FL       = 0x10000000U;

/* Ext4 feature_incompat */
constexpr uint32_t EXT4_FEATURE_INCOMPAT_FILETYPE = 0x0002U;
constexpr uint32_t EXT4_FEATURE_INCOMPAT_EXTENTS  = 0x0040U;
constexpr uint32_t EXT4_FEATURE_INCOMPAT_64BIT    = 0x0080U;
constexpr uint32_t EXT4_FEATURE_INCOMPAT_ENCRYPT  = 0x10000U;

/* Ext4 xattr name index */
constexpr uint8_t EXT4_XATTR_INDEX_SYSTEM     = 7U; /* "data" for inline data */
constexpr uint8_t EXT4_XATTR_INDEX_ENCRYPTION = 9U; /* "c" for fscrypt context */

struct SPartitionRecord {
    uint32_t index = 0;
    QString  name;
    QByteArray typeGuid;
    QByteArray uniqueGuid;
    uint64_t startLba = 0;
    uint64_t sectorCount = 0;
    uint64_t byteOffset = 0;
    uint64_t byteLength = 0;
    uint32_t sectorSize = 512;
};

/* Parse GPT (`EFI PART` at LBA 1, 512B or 4096B sector) or DOS MBR (`0xAA55`) */
bool parsePartitionTable(CTskImgInfoParent &img,
                         std::vector<SPartitionRecord> &outPartitions,
                         uint32_t *outDetectedSectorSize = nullptr);

#pragma pack(push, 1)

struct Ext4SuperBlock {
    uint32_t s_inodes_count;            /* +0x00 */
    uint32_t s_blocks_count_lo;         /* +0x04 */
    uint32_t s_r_blocks_count_lo;       /* +0x08 */
    uint32_t s_free_blocks_count_lo;    /* +0x0C */
    uint32_t s_free_inodes_count;       /* +0x10 */
    uint32_t s_first_data_block;        /* +0x14 */
    uint32_t s_log_block_size;          /* +0x18: blockSize = 1024 << s_log_block_size */
    uint32_t s_log_cluster_size;        /* +0x1C */
    uint32_t s_blocks_per_group;        /* +0x20 */
    uint32_t s_clusters_per_group;      /* +0x24 */
    uint32_t s_inodes_per_group;        /* +0x28 */
    uint32_t s_mtime;                   /* +0x2C */
    uint32_t s_wtime;                   /* +0x30 */
    uint16_t s_mnt_count;               /* +0x34 */
    uint16_t s_max_mnt_count;           /* +0x36 */
    uint16_t s_magic;                   /* +0x38: 0xEF53 */
    uint16_t s_state;                   /* +0x3A */
    uint16_t s_errors;                  /* +0x3C */
    uint16_t s_minor_rev_level;         /* +0x3E */
    uint32_t s_lastcheck;               /* +0x40 */
    uint32_t s_checkinterval;           /* +0x44 */
    uint32_t s_creator_os;              /* +0x48 */
    uint32_t s_rev_level;               /* +0x4C */
    uint16_t s_def_resuid;              /* +0x50 */
    uint16_t s_def_resgid;              /* +0x52 */
    uint32_t s_first_ino;               /* +0x54 */
    uint16_t s_inode_size;              /* +0x58 */
    uint16_t s_block_group_nr;          /* +0x5A */
    uint32_t s_feature_compat;          /* +0x5C */
    uint32_t s_feature_incompat;        /* +0x60 */
    uint32_t s_feature_ro_compat;       /* +0x64 */
    uint8_t  s_uuid[16];                /* +0x68..+0x77 */
    char     s_volume_name[16];         /* +0x78..+0x87 */
    char     s_last_mounted[64];        /* +0x88..+0xC7 */
    uint32_t s_algorithm_usage_bitmap;  /* +0xC8 */
    uint8_t  s_prealloc_blocks;         /* +0xCC */
    uint8_t  s_prealloc_dir_blocks;     /* +0xCD */
    uint16_t s_reserved_gdt_blocks;     /* +0xCE */
    uint8_t  s_journal_uuid[16];        /* +0xD0..+0xDF */
    uint32_t s_journal_inum;            /* +0xE0 */
    uint32_t s_journal_dev;             /* +0xE4 */
    uint32_t s_last_orphan;             /* +0xE8 */
    uint32_t s_hash_seed[4];            /* +0xEC..+0xFB */
    uint8_t  s_def_hash_version;        /* +0xFC */
    uint8_t  s_jnl_backup_type;         /* +0xFD */
    uint16_t s_desc_size;               /* +0xFE */
    uint32_t s_default_mount_opts;      /* +0x100 */
    uint32_t s_first_meta_bg;           /* +0x104 */
    uint32_t s_mkfs_time;               /* +0x108 */
    uint32_t s_jnl_blocks[17];          /* +0x10C..+0x14F */
    uint32_t s_blocks_count_hi;         /* +0x150 */
    uint32_t s_r_blocks_count_hi;       /* +0x154 */
    uint32_t s_free_blocks_count_hi;    /* +0x158 */
    uint16_t s_min_extra_isize;         /* +0x15C */
    uint16_t s_want_extra_isize;        /* +0x15E */
    uint32_t s_flags;                   /* +0x160 */
    uint16_t s_raid_stride;             /* +0x164 */
    uint16_t s_mmp_update_interval;     /* +0x166 */
    uint64_t s_mmp_block;               /* +0x168 */
    uint32_t s_raid_stripe_width;       /* +0x170 */
    uint8_t  s_log_groups_per_flex;     /* +0x174 */
    uint8_t  s_checksum_type;           /* +0x175 */
    uint8_t  s_encryption_level;        /* +0x176 */
    uint8_t  s_reserved_pad;            /* +0x177 */
    uint64_t s_kbytes_written;          /* +0x178 */
    uint8_t  s_pad_to_1024[640];        /* +0x180..+0x3FF */
}; /* sizeof == 1024 */

struct Ext4GroupDesc64 {
    uint32_t bg_block_bitmap_lo;        /* +0x00 */
    uint32_t bg_inode_bitmap_lo;        /* +0x04 */
    uint32_t bg_inode_table_lo;         /* +0x08 */
    uint16_t bg_free_blocks_count_lo;   /* +0x0C */
    uint16_t bg_free_inodes_count_lo;   /* +0x0E */
    uint16_t bg_used_dirs_count_lo;     /* +0x10 */
    uint16_t bg_flags;                  /* +0x12 */
    uint32_t bg_exclude_bitmap_lo;      /* +0x14 */
    uint16_t bg_block_bitmap_csum_lo;   /* +0x18 */
    uint16_t bg_inode_bitmap_csum_lo;   /* +0x1A */
    uint16_t bg_itable_unused_lo;       /* +0x1C */
    uint16_t bg_checksum;               /* +0x1E */
    /* 64-bit extension (+0x20..+0x3F when s_desc_size >= 64) */
    uint32_t bg_block_bitmap_hi;        /* +0x20 */
    uint32_t bg_inode_bitmap_hi;        /* +0x24 */
    uint32_t bg_inode_table_hi;         /* +0x28 */
    uint16_t bg_free_blocks_count_hi;   /* +0x2C */
    uint16_t bg_free_inodes_count_hi;   /* +0x2E */
    uint16_t bg_used_dirs_count_hi;     /* +0x30 */
    uint16_t bg_itable_unused_hi;       /* +0x32 */
    uint32_t bg_exclude_bitmap_hi;      /* +0x34 */
    uint16_t bg_block_bitmap_csum_hi;   /* +0x38 */
    uint16_t bg_inode_bitmap_csum_hi;   /* +0x3A */
    uint32_t bg_reserved;               /* +0x3C */
}; /* sizeof == 64 */

struct Ext4InodeDisk {
    uint16_t i_mode;                    /* +0x00 */
    uint16_t i_uid;                     /* +0x02 */
    uint32_t i_size_lo;                 /* +0x04 */
    uint32_t i_atime;                   /* +0x08 */
    uint32_t i_ctime;                   /* +0x0C */
    uint32_t i_mtime;                   /* +0x10 */
    uint32_t i_dtime;                   /* +0x14 */
    uint16_t i_gid;                     /* +0x18 */
    uint16_t i_links_count;             /* +0x1A */
    uint32_t i_blocks_lo;               /* +0x1C */
    uint32_t i_flags;                   /* +0x20 */
    uint32_t i_osd1;                    /* +0x24 */
    uint32_t i_block[15];               /* +0x28..+0x63 (60 B) */
    uint32_t i_generation;              /* +0x64 */
    uint32_t i_file_acl_lo;             /* +0x68 */
    uint32_t i_size_high;               /* +0x6C */
    uint32_t i_obso_faddr;              /* +0x70 */
    uint16_t i_blocks_high;             /* +0x74 */
    uint16_t i_file_acl_high;           /* +0x76 */
    uint16_t i_uid_high;                /* +0x78 */
    uint16_t i_gid_high;                /* +0x7A */
    uint16_t i_checksum_lo;             /* +0x7C */
    uint16_t i_reserved;                /* +0x7E (end of classic 128 B inode) */
    uint16_t i_extra_isize;             /* +0x80 */
    uint16_t i_checksum_hi;             /* +0x82 */
    uint32_t i_ctime_extra;             /* +0x84 */
    uint32_t i_mtime_extra;             /* +0x88 */
    uint32_t i_atime_extra;             /* +0x8C */
    uint32_t i_crtime;                  /* +0x90 */
    uint32_t i_crtime_extra;            /* +0x94 */
    uint32_t i_version_hi;              /* +0x98 */
    uint32_t i_projid;                  /* +0x9C */
}; /* sizeof == 160 */

struct Ext4ExtentHeader {
    uint16_t eh_magic;                  /* 0xF30A */
    uint16_t eh_entries;
    uint16_t eh_max;
    uint16_t eh_depth;                  /* 0 == leaf Ext4Extent, >0 == Ext4ExtentIdx */
    uint32_t eh_generation;
}; /* sizeof == 12 */

struct Ext4Extent {
    uint32_t ee_block;                  /* first logical block */
    uint16_t ee_len;                    /* block count (> 0x8000 => unwritten/sparse) */
    uint16_t ee_start_hi;
    uint32_t ee_start_lo;
}; /* sizeof == 12 */

struct Ext4ExtentIdx {
    uint32_t ei_block;
    uint32_t ei_leaf_lo;
    uint16_t ei_leaf_hi;
    uint16_t ei_unused;
}; /* sizeof == 12 */

struct Ext4DirEntry2 {
    uint32_t inode;
    uint16_t rec_len;
    uint8_t  name_len;
    uint8_t  file_type;                 /* 1=REG, 2=DIR, 7=SYMLINK */
    /* char name[name_len] */
}; /* sizeof == 8 */

struct Ext4XattrEntry {
    uint8_t  e_name_len;                /* +0x00 */
    uint8_t  e_name_index;              /* +0x01: 9 == encryption ("c") */
    uint16_t e_value_offs;              /* +0x02: relative to value base */
    uint32_t e_value_inum;              /* +0x04 */
    uint32_t e_value_size;              /* +0x08 */
    uint32_t e_hash;                    /* +0x0C */
    /* char e_name[e_name_len] at +0x10; next entry at +align4(0x10 + e_name_len) */
}; /* sizeof == 16 */

#pragma pack(pop)

struct SExt4ParsedInode {
    uint32_t             ino = 0;
    Ext4InodeDisk        disk{};
    std::vector<uint8_t> rawBytes;      /* full s_inode_size bytes */
    uint64_t             fileSize = 0;
    uint32_t             uid = 0;
    uint32_t             gid = 0;
    EFsEntryType         entryType = EFsEntryType::Unknown;
    bool                 isEncrypted = false;
    bool                 isInlineData = false;
    bool                 usesExtents = false;
};

struct SExt4RawDirEntry {
    uint32_t   inode = 0;
    uint8_t    fileType = 0;
    QByteArray rawName;
};

class CExt4Volume {
public:
    CExt4Volume(std::shared_ptr<CTskImgInfoParent> img, uint64_t partitionByteOffset = 0);
    ~CExt4Volume() = default;

    bool open();
    bool isOpen() const { return m_open; }

    const Ext4SuperBlock &superBlock() const { return m_sb; }
    uint32_t blockSize() const { return m_blockSize; }
    uint32_t inodeSize() const { return m_inodeSize; }
    QByteArray volumeUuid() const;
    QString volumeName() const;

    bool readFsBlock(uint64_t blockNr, void *outBuf) const;
    bool readInode(uint32_t ino, SExt4ParsedInode &outInode) const;

    /* Map logical file block `logicalBlock` to physical FS block (`0` = sparse hole) */
    bool mapLogicalBlock(const SExt4ParsedInode &inode,
                         uint64_t logicalBlock,
                         uint64_t &outPhysicalBlock,
                         bool &outIsSparse) const;

    /* Read logical block bytes (handles inline data, fast symlinks, sparse holes, extents, indirects) */
    bool readInodeLogicalBlock(const SExt4ParsedInode &inode,
                               uint64_t logicalBlock,
                               std::vector<uint8_t> &outBlockBytes) const;

    /* Extract inline data payload (first 60B in i_block + `system.data` xattr) */
    bool readInlineData(const SExt4ParsedInode &inode,
                        std::vector<uint8_t> &outData) const;

    /* Read xattr by `(nameIndex, attrName)` from inline inode xattr or `i_file_acl` block */
    bool readXattr(const SExt4ParsedInode &inode,
                   uint8_t nameIndex,
                   const char *attrName,
                   std::vector<uint8_t> &outValue) const;

    /* Convenience: extract fscrypt context (`index == 9, name == "c"`) */
    bool readFscryptContext(const SExt4ParsedInode &inode,
                            std::vector<uint8_t> &outCtx) const;

    /* Enumerate raw directory entries for `dirInode` */
    bool readDirectoryRaw(const SExt4ParsedInode &dirInode,
                          std::vector<SExt4RawDirEntry> &outEntries) const;

private:
    bool readGroupDescriptor(uint32_t groupIdx, Ext4GroupDesc64 &outDesc) const;
    bool resolveExtentTree(const uint8_t *ehBytes,
                           size_t maxBytes,
                           uint64_t logicalBlock,
                           uint64_t &outPhysicalBlock,
                           bool &outIsSparse) const;
    bool resolveIndirectBlockMap(const SExt4ParsedInode &inode,
                                 uint64_t logicalBlock,
                                 uint64_t &outPhysicalBlock) const;

    std::shared_ptr<CTskImgInfoParent> m_img;
    uint64_t                           m_partitionOffset = 0;
    Ext4SuperBlock                     m_sb{};
    uint32_t                           m_blockSize = 4096;
    uint32_t                           m_inodeSize = 256;
    uint32_t                           m_descSize = 32;
    uint64_t                           m_gdtByteOffset = 0;
    bool                               m_open = false;
};

} // namespace tsk_min

/* ============================================================================
 * CBasicMeta / CTskDirectory / CTskFile / CTskFilesystem / CTskFileInputStream
 * Reconstructed from `tsk_directory.cpp` & `CTskFilesystem`
 * ============================================================================ */
class CBasicMeta : public IFsMeta {
public:
    CBasicMeta() = default;
    CBasicMeta(EFsEntryType type, uint64_t ino, int64_t size,
               int64_t mtime, int64_t ctime, int64_t atime, int64_t crtime,
               uint32_t mode, uint32_t uid, uint32_t gid, bool encrypted)
        : m_type(type),
          m_ino(ino),
          m_size(size),
          m_mtime(mtime),
          m_ctime(ctime),
          m_atime(atime),
          m_crtime(crtime),
          m_mode(mode),
          m_uid(uid),
          m_gid(gid),
          m_encrypted(encrypted)
    {}

    int32_t entryType() const override { return static_cast<int32_t>(m_type); }
    int64_t size() const override { return m_size; }
    int64_t mtime() const override { return m_mtime; }
    int64_t ctime() const override { return m_ctime; }
    int64_t atime() const override { return m_atime; }
    int64_t crtime() const override { return m_crtime; }
    uint32_t mode() const override { return m_mode; }
    uint32_t uid() const override { return m_uid; }
    uint32_t gid() const override { return m_gid; }
    uint64_t inode() const override { return m_ino; }
    bool isEncrypted() const override { return m_encrypted; }

private:
    EFsEntryType m_type = EFsEntryType::Unknown;
    uint64_t     m_ino = 0;
    int64_t      m_size = 0;
    int64_t      m_mtime = 0;
    int64_t      m_ctime = 0;
    int64_t      m_atime = 0;
    int64_t      m_crtime = 0;
    uint32_t     m_mode = 0;
    uint32_t     m_uid = 0;
    uint32_t     m_gid = 0;
    bool         m_encrypted = false;
};

class CTskFilesystem;

class CTskFileInputStream : public IDataStream {
public:
    CTskFileInputStream(CTskFilesystem *fs, uint32_t ino);
    ~CTskFileInputStream() override;

    bool open();                                        /* FUN_14050a210 */
    bool isOpen() const override { return m_isOpen; }
    uint64_t size() const override { return m_fileSize; }
    size_t readAt(uint64_t offset, void *buf, size_t len) override; /* FUN_14050a310 */
    void close() override;

    QString readSymlinkTarget();

private:
    CTskFilesystem                       *m_fs = nullptr;
    uint32_t                              m_ino = 0;
    tsk_min::SExt4ParsedInode             m_inode{};
    uint64_t                              m_fileSize = 0;
    std::shared_ptr<CFscryptInodeCipher>  m_cipher;
    bool                                  m_isOpen = false;
};

class CTskFile : public IFsEntry {
public:
    CTskFile(CTskFilesystem *fs, const QString &fileName, const CBasicMeta &metaInfo);
    ~CTskFile() override;

    QString name() const override { return m_name; }
    void setName(const QString &newName) override { m_name = newName; }
    const IFsMeta *meta() const override { return &m_meta; }
    std::shared_ptr<IDataStream> openStream() override; /* FUN_14046ce20 */
    std::vector<IFsEntry *> listEntries() override { return {}; }
    IFsEntry *findByPath(const FsPathList &) override { return nullptr; }
    QString symlinkTarget() override;

private:
    CTskFilesystem *m_fs = nullptr;
    QString         m_name;
    CBasicMeta      m_meta;
};

class CTskDirectory : public IFsEntry {
public:
    CTskDirectory(CTskFilesystem *fs, const QString &dirName, const CBasicMeta &metaInfo);
    ~CTskDirectory() override;

    QString name() const override { return m_name; }
    void setName(const QString &newName) override { m_name = newName; }
    const IFsMeta *meta() const override { return &m_meta; }
    std::shared_ptr<IDataStream> openStream() override { return nullptr; }
    std::vector<IFsEntry *> listEntries() override;                     /* FUN_1404daf80 */
    IFsEntry *findByPath(const FsPathList &components) override;        /* FUN_1404dabc0 */

    void invalidateChildren();

private:
    void ensurePopulated();                                             /* FUN_1404db1d0 */

    CTskFilesystem                         *m_fs = nullptr;
    QString                                 m_name;
    CBasicMeta                              m_meta;
    bool                                    m_populated = false;
    std::vector<std::unique_ptr<IFsEntry>>  m_children;
};

class CTskFilesystem : public IFileSystem {
public:
    CTskFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                   uint64_t partitionByteOffset = 0,
                   std::shared_ptr<CFscryptKeyring> keyring = nullptr);

    CTskFilesystem(std::shared_ptr<IDataStream> stream,
                   uint64_t partitionByteOffset = 0,
                   uint32_t sectorSize = 512,
                   std::shared_ptr<CFscryptKeyring> keyring = nullptr);

    ~CTskFilesystem() override;

    bool mount() override;                              /* FUN_14046e1d0 */
    void reload() override;                             /* FUN_14046f0e0 */
    IFsEntry *rootEntry() override;                     /* FUN_14046f0d0 */
    QString fsTypeName() const override { return QString::fromLatin1("ext4"); }

    tsk_min::CExt4Volume *ext4Volume() const { return m_volume.get(); }

    /* Resolve or cache fscrypt `CFscryptInodeCipher` for `ino` */
    std::shared_ptr<CFscryptInodeCipher> resolveInodeCipher(
        uint32_t ino,
        const tsk_min::SExt4ParsedInode *preloadedInode = nullptr);

private:
    std::shared_ptr<CTskImgInfoParent>                                 m_imgInfo;
    uint64_t                                                           m_partitionOffset = 0;
    std::unique_ptr<tsk_min::CExt4Volume>                              m_volume;
    std::unique_ptr<CTskDirectory>                                     m_rootDir;
    std::unordered_map<uint32_t, std::shared_ptr<CFscryptInodeCipher>> m_cipherCache;
};

} // namespace filesystem_library

#endif // MOBILEDIT_QUNLOCKING_FS_TSK_FILESYSTEM_H
