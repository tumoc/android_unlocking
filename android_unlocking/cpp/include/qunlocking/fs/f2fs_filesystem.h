/*
 * include/qunlocking/fs/f2fs_filesystem.h
 * Reconstructed C++17 declarations for F2FS (Flash-Friendly File System) reader,
 * superblock/checkpoint/NAT/SIT/journal engine, inline & external xattr fscrypt
 * context extractor (`e_name_index == 9` `"c"`), dentry bitmap directory walker,
 * and `f2fs::CF2fsFileInputStream` 4KB block decryptor.
 *
 * Original units:
 *   - TskImageInfoInputStream.cpp : 0x14046f740..0x14046f8f0
 *   - CF2fsFilesystem wrapper     : 0x14046f900..0x140471450
 *   - F2fsFschk.h / F2fsFilesystem: 0x1404db740..0x1404e97a0, 0x14050a550..0x14050a930
 *   - F2fsDirectory.cpp           : 0x1404e97b0..0x1404eb4a0
 *   - F2fsFileInputStream.cpp     : 0x14050a940..0x14050bcb0
 */
#ifndef MOBILEDIT_QUNLOCKING_FS_F2FS_FILESYSTEM_H
#define MOBILEDIT_QUNLOCKING_FS_F2FS_FILESYSTEM_H

#include "qunlocking/fs/encrypted_filesystem.h"

#include <cstdint>
#include <map>
#include <memory>
#include <unordered_map>
#include <vector>

namespace filesystem_library {

/* ============================================================================
 * F2FS On-Disk Constants & Packed Structures (Linux f2fs_fs.h + Ghidra offsets)
 * ============================================================================ */
constexpr uint32_t F2FS_SUPER_MAGIC          = 0xF2F52010U;
constexpr uint32_t F2FS_XATTR_MAGIC          = 0xF2F52011U;
constexpr uint32_t F2FS_SUPER_OFFSET         = 0x400U;      /* 1024 B inside block 0 / 1 */
constexpr uint32_t F2FS_BLKSIZE              = 0x1000U;     /* 4096 B */
constexpr uint32_t F2FS_MAX_NAME_LEN         = 255U;
constexpr uint32_t F2FS_NAME_LEN             = 8U;          /* 8 B per filename slot */
constexpr uint32_t NAT_ENTRY_PER_BLOCK       = 455U;        /* 0x1C7 * 9 B = 4095 B */
constexpr uint32_t SIT_ENTRY_PER_BLOCK       = 55U;         /* 55 * 74 B = 4070 B */
constexpr uint32_t NR_DENTRY_IN_BLOCK        = 214U;        /* 0xD6 dentries per 4KB block */
constexpr uint32_t SIZE_OF_DENTRY_BITMAP     = 27U;         /* ceil(214 / 8) */
constexpr uint32_t SIZE_OF_RESERVED          = 3U;
constexpr uint32_t DEF_ADDRS_PER_INODE       = 923U;        /* 0x39B */
constexpr uint32_t DEF_ADDRS_PER_BLOCK       = 1018U;       /* 0x3FA */
constexpr uint32_t NIDS_PER_BLOCK            = 1018U;       /* 0x3FA */
constexpr uint32_t DEFAULT_INLINE_XATTR_ADDRS = 50U;        /* 50 * 4 = 200 B */

/* i_advise bits (+0x02) */
constexpr uint8_t FADVISE_ENCRYPT_BIT        = 0x04U;

/* i_inline bits (+0x03) */
constexpr uint8_t F2FS_INLINE_XATTR          = 0x01U;
constexpr uint8_t F2FS_INLINE_DATA           = 0x02U;
constexpr uint8_t F2FS_INLINE_DENTRY         = 0x04U;
constexpr uint8_t F2FS_DATA_EXIST            = 0x08U;
constexpr uint8_t F2FS_INLINE_DOTS           = 0x10U;
constexpr uint8_t F2FS_EXTRA_ATTR            = 0x20U;

/* Checkpoint flags (+0x2C) */
constexpr uint32_t CP_UMOUNT_FLAG            = 0x00000001U;
constexpr uint32_t CP_ORPHAN_PRESENT_FLAG    = 0x00000002U;
constexpr uint32_t CP_COMPACT_SUM_FLAG       = 0x00000004U;
constexpr uint32_t CP_ERROR_FLAG             = 0x00000008U;
constexpr uint32_t CP_LARGE_NAT_BITMAP_FLAG  = 0x00000400U;
constexpr uint32_t CP_NOCRC_RECOVERY_FLAG    = 0x00000200U;

/* Xattr index for Linux fscrypt context ("c") */
constexpr uint8_t F2FS_XATTR_INDEX_ENCRYPTION = 9U;

#pragma pack(push, 1)

struct F2fsSuperBlock {
    uint32_t magic;                     /* +0x00: 0xF2F52010 */
    uint16_t major_ver;                 /* +0x04 */
    uint16_t minor_ver;                 /* +0x06 */
    uint32_t log_sectorsize;            /* +0x08 */
    uint32_t log_sectors_per_block;     /* +0x0C */
    uint32_t log_blocksize;             /* +0x10 (12 -> 4096) */
    uint32_t log_blocks_per_seg;        /* +0x14 (9 -> 512) */
    uint32_t segs_per_sec;              /* +0x18 */
    uint32_t secs_per_zone;             /* +0x1C */
    uint32_t checksum_offset;           /* +0x20 */
    uint64_t block_count;               /* +0x24 */
    uint32_t section_count;             /* +0x2C */
    uint32_t segment_count;             /* +0x30 */
    uint32_t segment_count_ckpt;        /* +0x34 */
    uint32_t segment_count_sit;         /* +0x38 */
    uint32_t segment_count_nat;         /* +0x3C */
    uint32_t segment_count_ssa;         /* +0x40 */
    uint32_t segment_count_main;        /* +0x44 */
    uint32_t segment0_blkaddr;          /* +0x48 */
    uint32_t cp_blkaddr;                /* +0x4C */
    uint32_t sit_blkaddr;               /* +0x50 */
    uint32_t nat_blkaddr;               /* +0x54 */
    uint32_t ssa_blkaddr;               /* +0x58 */
    uint32_t main_blkaddr;              /* +0x5C */
    uint32_t root_ino;                  /* +0x60 */
    uint32_t node_ino;                  /* +0x64 */
    uint32_t meta_ino;                  /* +0x68 */
    uint8_t  uuid[16];                  /* +0x6C */
    uint16_t volume_name[512];          /* +0x7C..+0x47B */
    uint32_t extension_count;           /* +0x47C */
    uint8_t  extension_list[64][8];     /* +0x480..+0x67F */
    uint32_t cp_payload;                /* +0x680 */
    uint8_t  version[256];              /* +0x684..+0x783 */
    uint8_t  init_version[256];         /* +0x784..+0x883 */
    uint32_t feature;                   /* +0x884 */
    uint8_t  encryption_level;          /* +0x888 */
    uint8_t  encrypt_pw_salt[16];       /* +0x889 */
    uint8_t  reserved[871];             /* pad to 3072 (0xC00) bytes */
    uint32_t crc;                       /* +0xBFC */
};

struct F2fsCheckpoint {
    uint64_t checkpoint_ver;            /* +0x00 */
    uint64_t user_block_count;          /* +0x08 */
    uint64_t valid_block_count;         /* +0x10 */
    uint32_t rsvd_segment_count;        /* +0x18 */
    uint32_t overprov_segment_count;    /* +0x1C */
    uint32_t free_segment_count;        /* +0x20 */
    uint32_t cur_node_segno[8];         /* +0x24..+0x43 */
    uint16_t cur_node_blkoff[8];        /* +0x44..+0x53 */
    uint32_t cur_data_segno[8];         /* +0x54..+0x73 */
    uint16_t cur_data_blkoff[8];        /* +0x74..+0x83 */
    uint32_t ckpt_flags;                /* +0x84 */
    uint32_t cp_pack_total_block_count; /* +0x88 */
    uint32_t cp_pack_start_sum;         /* +0x8C */
    uint32_t valid_node_count;          /* +0x90 */
    uint32_t valid_inode_count;         /* +0x94 */
    uint32_t next_free_nid;             /* +0x98 */
    uint32_t sit_ver_bitmap_bytesize;   /* +0x9C */
    uint32_t nat_ver_bitmap_bytesize;   /* +0xA0 */
    uint32_t checksum_offset;           /* +0xA4 */
    uint64_t elapsed_time;              /* +0xA8 */
    uint8_t  alloc_type[16];            /* +0xB0..+0xBF */
    uint8_t  sit_nat_version_bitmap[3900]; /* +0xC0..+0xFFB */
};

struct F2fsNatEntry {
    uint8_t  version;                   /* +0x00 */
    uint32_t ino;                       /* +0x01 */
    uint32_t block_addr;                /* +0x05 */
}; /* sizeof == 9 */

struct F2fsNatBlock {
    F2fsNatEntry entries[NAT_ENTRY_PER_BLOCK]; /* 455 * 9 = 4095 */
    uint8_t      pad;
}; /* sizeof == 4096 */

struct F2fsNatJournalEntry {
    uint32_t     nid;
    F2fsNatEntry ne;
}; /* sizeof == 13 */

struct F2fsSitEntry {
    uint16_t vblocks;
    uint8_t  valid_map[64];
    uint64_t mtime;
}; /* sizeof == 74 */

struct F2fsSitBlock {
    F2fsSitEntry entries[SIT_ENTRY_PER_BLOCK]; /* 55 * 74 = 4070 */
    uint8_t      pad[26];
}; /* sizeof == 4096 */

struct F2fsSitJournalEntry {
    uint32_t     segno;
    F2fsSitEntry se;
}; /* sizeof == 78 */

struct F2fsNodeFooter {
    uint32_t nid;                       /* +0xFE8 */
    uint32_t ino;                       /* +0xFEC */
    uint32_t flag;                      /* +0xFF0 */
    uint64_t cp_ver;                    /* +0xFF4 */
    uint32_t next_blkaddr;              /* +0xFFC */
}; /* sizeof == 24 */

struct F2fsExtent {
    uint32_t fofs;
    uint32_t blk;
    uint32_t len;
}; /* sizeof == 12 */

struct F2fsInode {
    uint16_t       i_mode;              /* +0x00 */
    uint8_t        i_advise;            /* +0x02 */
    uint8_t        i_inline;            /* +0x03 */
    uint32_t       i_uid;               /* +0x04 */
    uint32_t       i_gid;               /* +0x08 */
    uint32_t       i_links;             /* +0x0C */
    uint64_t       i_size;              /* +0x10 */
    uint64_t       i_blocks;            /* +0x18 */
    uint64_t       i_atime;             /* +0x20 */
    uint64_t       i_ctime;             /* +0x28 */
    uint64_t       i_mtime;             /* +0x30 */
    uint32_t       i_atime_nsec;        /* +0x38 */
    uint32_t       i_ctime_nsec;        /* +0x3C */
    uint32_t       i_mtime_nsec;        /* +0x40 */
    uint32_t       i_generation;        /* +0x44 */
    uint32_t       i_current_depth;     /* +0x48 */
    uint32_t       i_xattr_nid;         /* +0x4C */
    uint32_t       i_flags;             /* +0x50 */
    uint32_t       i_pino;              /* +0x54 */
    uint32_t       i_namelen;           /* +0x58 */
    uint8_t        i_name[F2FS_MAX_NAME_LEN]; /* +0x5C..+0x15A */
    uint8_t        i_dir_level;         /* +0x15B */
    F2fsExtent     i_ext;               /* +0x15C..+0x167 */
    uint32_t       i_addr[DEF_ADDRS_PER_INODE]; /* +0x168..+0xFD3 (extra_isize shares i_addr[0]) */
    uint32_t       i_nid[5];            /* +0xFD4..+0xFE7 */
    F2fsNodeFooter footer;              /* +0xFE8..+0xFFF */
}; /* sizeof == 4096 */

struct F2fsDirectNode {
    uint32_t       addr[DEF_ADDRS_PER_BLOCK]; /* 1018 * 4 = 4072 */
    F2fsNodeFooter footer;
}; /* sizeof == 4096 */

struct F2fsIndirectNode {
    uint32_t       nid[NIDS_PER_BLOCK];       /* 1018 * 4 = 4072 */
    F2fsNodeFooter footer;
}; /* sizeof == 4096 */

struct F2fsDirEntry {
    uint32_t hash_code;                 /* +0x00 */
    uint32_t ino;                       /* +0x04 */
    uint16_t name_len;                  /* +0x08 */
    uint8_t  file_type;                 /* +0x0A: 1=REG, 2=DIR, 7=LNK */
}; /* sizeof == 11 */

struct F2fsDentryBlock {
    uint8_t      dentry_bitmap[SIZE_OF_DENTRY_BITMAP]; /* +0x000..+0x01A (27 B) */
    uint8_t      reserved[SIZE_OF_RESERVED];           /* +0x01B..+0x01D (3 B) */
    F2fsDirEntry dentry[NR_DENTRY_IN_BLOCK];           /* +0x01E..+0x951 (214 * 11 = 2354 B) */
    uint8_t      filename[NR_DENTRY_IN_BLOCK][F2FS_NAME_LEN]; /* +0x952..+0xFFF (214 * 8 = 1712 B) */
}; /* sizeof == 4096 */

struct F2fsXattrHeader {
    uint32_t h_magic;                   /* +0x00: 0xF2F52011 */
    uint32_t h_refcount;                /* +0x04 */
    uint32_t h_reserved[4];             /* +0x08..+0x17 */
}; /* sizeof == 24 */

struct F2fsXattrEntry {
    uint8_t  e_name_index;              /* +0x00: 9 == encryption ("c") */
    uint8_t  e_name_len;                /* +0x01 */
    uint16_t e_value_size;              /* +0x02 */
    /* followed by char e_name[e_name_len] + uint8_t value[e_value_size], 4-byte aligned */
}; /* sizeof == 4 */

#pragma pack(pop)

/* ============================================================================
 * CTskImageInfoInputStream — 4096-byte partition block reader
 * Reconstructed from `TskImageInfoInputStream.cpp` (0x14046f740..0x14046f8f0)
 * ============================================================================ */
class CTskImageInfoInputStream {
public:
    CTskImageInfoInputStream(std::shared_ptr<CTskImgInfoParent> imgInfo,
                             uint64_t partitionByteOffset = 0);
    CTskImageInfoInputStream(std::shared_ptr<IDataStream> rawStream,
                             uint64_t partitionByteOffset = 0);
    virtual ~CTskImageInfoInputStream();

    /* FUN_14046f7d0 — Read 4096-byte filesystem block at `blockIdx` */
    virtual bool readBlock4K(void *outBuf4096, uint64_t blockIdx, bool decrypt = true);

    uint64_t partitionSize() const;
    uint64_t partitionOffset() const { return m_partitionOffset; }

private:
    std::shared_ptr<CTskImgInfoParent> m_imgInfo;
    std::shared_ptr<IDataStream>       m_rawStream;
    uint64_t                           m_partitionOffset = 0;
};

/* ============================================================================
 * SF2fsResolvedDirEntry — Parsed & filename-decrypted F2FS directory entry
 * ============================================================================ */
struct SF2fsResolvedDirEntry {
    uint32_t     ino = 0;
    uint8_t      fileType = 0;       /* F2FS FT_REG_FILE=1, FT_DIR=2, FT_SYMLINK=7 */
    EFsEntryType fsType = EFsEntryType::Unknown;
    QString      name;
    QByteArray   rawName;
    int64_t      size = 0;
    int64_t      mtime = 0;
    int64_t      ctime = 0;
    int64_t      atime = 0;
    uint32_t     mode = 0;
    uint32_t     uid = 0;
    uint32_t     gid = 0;
    bool         encrypted = false;
};

/* ============================================================================
 * CF2fsVolumeEngine — Core F2FS superblock / checkpoint / NAT / SIT / dentry engine
 * Reconstructed from `F2fsFilesystem.cpp` & `F2fsFschk.h` (0x1404db740..0x1404e97a0)
 * ============================================================================ */
class CF2fsVolumeEngine {
public:
    CF2fsVolumeEngine(std::shared_ptr<CTskImageInfoInputStream> blockStream,
                      std::shared_ptr<CFscryptKeyring> keyring);
    ~CF2fsVolumeEngine();

    /* FUN_1404e75b0 / FUN_1404ddc80 — Mount & validate superblock, checkpoint, SIT, NAT */
    bool mountVolume();

    bool isMounted() const { return m_mounted; }
    const F2fsSuperBlock &superBlock() const { return m_sb; }
    const F2fsCheckpoint &checkpoint() const { return m_ckpt; }
    uint32_t rootIno() const { return m_sb.root_ino; }
    std::shared_ptr<CFscryptKeyring> keyring() const { return m_keyring; }

    /* Read raw 4KB block */
    bool readBlock(uint64_t blkAddr, void *buf4096, bool decrypt = true) const;

    /* FUN_1404e5210 — Lookup node block address in NAT journal + NAT bitmap segments */
    bool lookupNatEntry(uint32_t nid, F2fsNatEntry &outEntry) const;

    /* Read and validate 4KB node/inode block for `nid` */
    bool readNodeByNid(uint32_t nid, void *nodeBuf4096, F2fsNatEntry *outNat = nullptr) const;

    /* FUN_1404e7b10 — Collect raw xattr bytes (inline xattr + external i_xattr_nid) */
    bool readRawXattrBlob(const F2fsInode &inode, std::vector<uint8_t> &outXattrBlob) const;

    /* Extract specific xattr value by `(nameIndex, attrName)` (e.g. index 9, `"c"`) */
    bool readXattrAttribute(const F2fsInode &inode,
                            uint8_t nameIndex,
                            const char *attrName,
                            std::vector<uint8_t> &outValue) const;

    /* FUN_1404e4eb0 — Resolve or cache fscrypt `CFscryptInodeCipher` for `ino` */
    std::shared_ptr<CFscryptInodeCipher> resolveInodeCipher(uint32_t ino,
                                                            const F2fsInode *preloadedInode = nullptr);

    void clearCipherCache() { m_cipherCache.clear(); }

    /* FUN_1404ddc80 / FUN_1404e28f0 — Enumerate directory entries (inline & data blocks) */
    bool readDirectoryEntries(uint32_t dirIno,
                              std::vector<SF2fsResolvedDirEntry> &outEntries);

    /* Static helpers reconstructed from 0x1404e15a0, 0x14050a550..0x14050a880 */
    static uint32_t f2fsCrc32(uint32_t seed, const void *buf, size_t len);
    static uint32_t addrsPerInode(const F2fsInode &inode);
    static uint16_t extraIsizeBytes(const F2fsInode &inode);
    static uint16_t inlineXattrBytes(const F2fsInode &inode);
    static uint32_t inlineDataOffset(const F2fsInode &inode);
    static uint32_t maxInlineDataBytes(const F2fsInode &inode);
    static uint32_t computeDentryHash(const uint8_t *name, size_t len);
    static bool testBitmapBitLe(const uint8_t *bitmap, uint32_t bitIdx);

private:
    bool readAndValidateSuperblock();
    bool readAndSelectCheckpoint();
    bool loadCursegNatAndSitJournals();
    void parseDentrySet(const uint8_t *bitmap,
                        const F2fsDirEntry *dentries,
                        const uint8_t (*filenames)[F2FS_NAME_LEN],
                        uint32_t maxSlots,
                        const CFscryptInodeCipher *dirCipher,
                        bool dirEncrypted,
                        std::vector<SF2fsResolvedDirEntry> &outEntries);

    std::shared_ptr<CTskImageInfoInputStream>                         m_blockStream;
    std::shared_ptr<CFscryptKeyring>                                  m_keyring;
    F2fsSuperBlock                                                    m_sb{};
    F2fsCheckpoint                                                    m_ckpt{};
    std::vector<uint8_t>                                              m_natBitmap;
    std::vector<uint8_t>                                              m_sitBitmap;
    std::unordered_map<uint32_t, F2fsNatEntry>                        m_natJournal;
    std::unordered_map<uint32_t, F2fsSitEntry>                        m_sitJournal;
    std::unordered_map<uint32_t, std::shared_ptr<CFscryptInodeCipher>> m_cipherCache;
    uint32_t                                                          m_blocksPerSeg = 512;
    bool                                                              m_mounted = false;
};

/* ============================================================================
 * CF2fsMeta / CF2fsDirectory / CF2fsFile — F2FS Entry Hierarchy
 * Reconstructed from `F2fsDirectory.cpp` (0x1404e97b0..0x1404eb4a0)
 * ============================================================================ */
class CF2fsMeta : public IFsMeta {
public:
    CF2fsMeta() = default;
    CF2fsMeta(EFsEntryType type, uint32_t ino, int64_t size,
              int64_t mtime, int64_t ctime, int64_t atime,
              uint32_t mode, uint32_t uid, uint32_t gid, bool encrypted)
        : m_type(type),
          m_ino(ino),
          m_size(size),
          m_mtime(mtime),
          m_ctime(ctime),
          m_atime(atime),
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
    uint32_t mode() const override { return m_mode; }
    uint32_t uid() const override { return m_uid; }
    uint32_t gid() const override { return m_gid; }
    uint64_t inode() const override { return m_ino; }
    bool isEncrypted() const override { return m_encrypted; }

private:
    EFsEntryType m_type = EFsEntryType::Unknown;
    uint32_t     m_ino = 0;
    int64_t      m_size = 0;
    int64_t      m_mtime = 0;
    int64_t      m_ctime = 0;
    int64_t      m_atime = 0;
    uint32_t     m_mode = 0;
    uint32_t     m_uid = 0;
    uint32_t     m_gid = 0;
    bool         m_encrypted = false;
};

class CF2fsDirectory : public IFsEntry {
public:
    CF2fsDirectory(CF2fsVolumeEngine *engine,
                   const QString &dirName,
                   const CF2fsMeta &metaInfo);
    ~CF2fsDirectory() override;

    QString name() const override { return m_name; }
    void setName(const QString &newName) override { m_name = newName; }
    const IFsMeta *meta() const override { return &m_meta; }
    std::shared_ptr<IDataStream> openStream() override { return nullptr; }
    std::vector<IFsEntry *> listEntries() override;                     /* FUN_1404ea3b0 */
    IFsEntry *findByPath(const FsPathList &components) override;        /* FUN_1404e9ff0 */

    void invalidateChildren();

private:
    void ensurePopulated();                                             /* FUN_1404ea5a0 */

    CF2fsVolumeEngine                       *m_engine = nullptr;
    QString                                  m_name;
    CF2fsMeta                                m_meta;
    bool                                     m_populated = false;
    std::vector<std::unique_ptr<IFsEntry>>   m_children;
};

class CF2fsFile : public IFsEntry {
public:
    CF2fsFile(CF2fsVolumeEngine *engine,
              const QString &fileName,
              const CF2fsMeta &metaInfo);
    ~CF2fsFile() override;

    QString name() const override { return m_name; }
    void setName(const QString &newName) override { m_name = newName; }
    const IFsMeta *meta() const override { return &m_meta; }
    std::shared_ptr<IDataStream> openStream() override;                 /* FUN_1404ead20 */
    std::vector<IFsEntry *> listEntries() override { return {}; }
    IFsEntry *findByPath(const FsPathList &) override { return nullptr; }
    QString symlinkTarget() override;

private:
    CF2fsVolumeEngine *m_engine = nullptr;
    QString            m_name;
    CF2fsMeta          m_meta;
};

/* ============================================================================
 * CF2fsFilesystem — Top-level F2FS `IFileSystem` implementation
 * Reconstructed from `0x14046f900..0x140471450`
 * ============================================================================ */
class CF2fsFilesystem : public IFileSystem {
public:
    CF2fsFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                    uint64_t partitionByteOffset = 0,
                    std::shared_ptr<CFscryptKeyring> keyring = nullptr);

    CF2fsFilesystem(std::shared_ptr<IDataStream> stream,
                    uint64_t partitionByteOffset = 0,
                    std::shared_ptr<CFscryptKeyring> keyring = nullptr);

    ~CF2fsFilesystem() override;

    bool mount() override;                              /* FUN_140470b80 */
    void reload() override;                             /* FUN_140471200 */
    IFsEntry *rootEntry() override;                     /* FUN_1404711f0 */
    QString fsTypeName() const override { return QString::fromLatin1("f2fs"); }

    CF2fsVolumeEngine *engine() const { return m_engine.get(); }

private:
    std::shared_ptr<CTskImageInfoInputStream> m_blockStream;
    std::unique_ptr<CF2fsVolumeEngine>        m_engine;
    std::unique_ptr<CF2fsDirectory>           m_rootDir;
};

/* ============================================================================
 * f2fs::CF2fsFileInputStream — 4KB block reader + fscrypt XTS/CTS decryptor
 * Reconstructed from `F2fsFileInputStream.cpp` (0x14050a940..0x14050bcb0)
 * ============================================================================ */
namespace f2fs {

class CF2fsFileInputStream : public IDataStream {
public:
    CF2fsFileInputStream(CF2fsVolumeEngine *engine, uint32_t ino);
    ~CF2fsFileInputStream() override;

    bool open();                                        /* FUN_14050b580 */
    bool isOpen() const override { return m_isOpen; }
    uint64_t size() const override { return m_fileSize; }
    size_t readAt(uint64_t offset, void *buf, size_t len) override;
    void close() override;

    bool isSymlink() const { return m_isSymlink; }
    bool isEncrypted() const { return m_isEncrypted; }
    QString readSymlinkTarget();

private:
    bool loadInodeAndBuildMap();                        /* FUN_14050b1d0 + FUN_14050ad30 */
    void traverseNodeTree(int nodeType, uint32_t nid, uint64_t &logicalBlkIdx); /* FUN_14050afa0 */
    bool readLogicalBlock4K(uint64_t logicalBlkIdx, uint8_t outBlock4096[F2FS_BLKSIZE],
                            size_t &outValidBytes);      /* FUN_14050b7c0 */

    CF2fsVolumeEngine                     *m_engine = nullptr;
    uint32_t                               m_ino = 0;
    uint64_t                               m_fileSize = 0;
    bool                                   m_isOpen = false;
    bool                                   m_isInlineData = false;
    bool                                   m_isSymlink = false;
    bool                                   m_isEncrypted = false;
    std::vector<uint8_t>                   m_inlineData;
    std::unordered_map<uint64_t, uint32_t> m_blockAddrMap; /* logicalBlock -> diskBlockAddr */
    std::shared_ptr<CFscryptInodeCipher>   m_cipher;
};

} // namespace f2fs
} // namespace filesystem_library

#endif // MOBILEDIT_QUNLOCKING_FS_F2FS_FILESYSTEM_H
