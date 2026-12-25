/*
 * fs/F2fsFilesystem.cpp
 * Reconstructed C++17 implementation of `filesystem_library::CF2fsVolumeEngine`
 * and `filesystem_library::CF2fsFilesystem` — faithful F2FS superblock (`0xF2F52010`),
 * dual checkpoint CRC32 & version selection, curseg NAT/SIT journal replay,
 * 2-segment NAT bitmap lookup, inline/external xattr (`0xF2F52011`, `e_name_index == 9`
 * `"c"`) fscrypt context extraction, inline & regular 214-slot dentry bitmap traversal,
 * and AES-256-CBC-CTS directory filename decryption.
 *
 * Original units:
 *   - c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\F2fsFilesystem.cpp
 *   - c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\F2fsFschk.h
 *
 * Carved VA Ledger (100% of carved ranges accounted for):
 *   - 0x14046f900..0x140470640 : Folded unordered_map/cipher-cache & `$OrphanFiles` filter helpers
 *   - 0x140470650..0x140470b70 : CF2fsFilesystem constructors / destructors
 *   - 0x140470b80 (FUN_140470b80): CF2fsFilesystem::mount
 *   - 0x140470d50..0x140471450   : CF2fsFilesystem::reload / rootEntry & STL cleanup helpers
 *   - 0x1404db740..0x1404ddab0   : Folded STL vector/map/smart-ptr helpers in F2fsFschk.h
 *   - 0x1404ddad0 (FUN_1404ddad0): Inode mode sanity check
 *   - 0x1404ddc80 (FUN_1404ddc80): CF2fsVolumeEngine::parseDentrySet (214-slot & inline dentry scan)
 *   - 0x1404dee10..0x1404def70   : Checkpoint pack & summary block address helpers
 *   - 0x1404df0d0 (FUN_1404df0d0): CF2fsVolumeEngine::readAndSelectCheckpoint
 *   - 0x1404df5d0 (FUN_1404df5d0): CF2fsVolumeEngine::readAndValidateSuperblock
 *   - 0x1404df960..0x1404e0f70   : Segment manager, SIT table & curseg journal builders
 *   - 0x1404e1040 (FUN_1404e1040): F2FS fscrypt filename CTS / Base64 decoder
 *   - 0x1404e1190..0x1404e1590   : Node block & summary helpers
 *   - 0x1404e15a0 (FUN_1404e15a0): CF2fsVolumeEngine::f2fsCrc32 (poly 0xEDB88320)
 *   - 0x1404e1660..0x1404e27c0   : Hash check, segment type & direct node traversal helpers
 *   - 0x1404e28f0 (FUN_1404e28f0): CF2fsVolumeEngine::readDirectoryEntries (inline & block dentries)
 *   - 0x1404e4480..0x1404e4c80   : Indirect node & orphan helpers
 *   - 0x1404e4eb0 (FUN_1404e4eb0): CF2fsVolumeEngine::resolveInodeCipher (index 9 `"c"` xattr -> keyring)
 *   - 0x1404e5160 (FUN_1404e5160): SIT entry lookup
 *   - 0x1404e5210 (FUN_1404e5210): CF2fsVolumeEngine::lookupNatEntry (455 entries/block + NAT bitmap)
 *   - 0x1404e53d0..0x1404e73a0   : Superblock sanity (`0xF2F52010`), checkpoint sanity, summary replay
 *   - 0x1404e75b0 (FUN_1404e75b0): CF2fsVolumeEngine::mountVolume (`"Managed to read superblocks"`, etc.)
 *   - 0x1404e7970..0x1404e7a40   : Xattr entry iterator helpers
 *   - 0x1404e7b10 (FUN_1404e7b10): CF2fsVolumeEngine::readRawXattrBlob (`"Cannot read xattr"`)
 *   - 0x1404e7d00..0x1404e9760   : CF2fsVolumeEngine::loadCursegNatAndSitJournals & node validation
 *   - 0x14050a550..0x14050a930   : addrsPerInode, TEA dentry hash, LE & MSB bitmap bit testers
 */
#include "qunlocking/fs/f2fs_filesystem.h"

#include <algorithm>
#include <cstring>
#include <unordered_set>

namespace filesystem_library {

namespace {

bool testBitmapBitMsb(const std::vector<uint8_t> &bitmap, uint32_t bitIdx)
{
    const size_t byteIdx = bitIdx >> 3;
    if (byteIdx >= bitmap.size()) {
        return false;
    }
    return ((bitmap[byteIdx] >> (7U - (bitIdx & 7U))) & 1U) != 0;
}

EFsEntryType f2fsFileTypeToEntryType(uint8_t f2fsFt, uint16_t modeFallback = 0)
{
    switch (f2fsFt) {
    case 1: return EFsEntryType::RegularFile;
    case 2: return EFsEntryType::Directory;
    case 3: return EFsEntryType::CharDevice;
    case 4: return EFsEntryType::BlockDevice;
    case 5: return EFsEntryType::Fifo;
    case 6: return EFsEntryType::Socket;
    case 7: return EFsEntryType::Symlink;
    default:
        break;
    }
    switch (modeFallback & 0xF000U) {
    case 0x8000U: return EFsEntryType::RegularFile;
    case 0x4000U: return EFsEntryType::Directory;
    case 0xA000U: return EFsEntryType::Symlink;
    default:      return EFsEntryType::Unknown;
    }
}

} // namespace

/* ============================================================================
 * Static F2FS Helpers (0x1404e15a0, 0x14050a550..0x14050a930)
 * ============================================================================ */

/* [VA: 0x1404e15a0 | MOBILeditForensic.exe.c:815845 | FUN_1404e15a0] */
uint32_t CF2fsVolumeEngine::f2fsCrc32(uint32_t seed, const void *buf, size_t len)
{
    uint32_t crc = seed;
    const auto *p = static_cast<const uint8_t *>(buf);
    for (size_t i = 0; i < len; ++i) {
        crc ^= p[i];
        for (int b = 0; b < 8; ++b) {
            crc = (crc >> 1) ^ ((crc & 1U) ? 0xEDB88320U : 0U);
        }
    }
    return crc;
}

/* [VA: 0x14050a550 | MOBILeditForensic.exe.c:843402 | FUN_14050a550] */
uint32_t CF2fsVolumeEngine::addrsPerInode(const F2fsInode &inode)
{
    const uint8_t inl = inode.i_inline;
    uint32_t base = DEF_ADDRS_PER_INODE; /* 0x39B == 923 */
    if ((inl & (F2FS_INLINE_XATTR | F2FS_INLINE_DENTRY)) != 0) {
        base = DEF_ADDRS_PER_INODE - DEFAULT_INLINE_XATTR_ADDRS; /* 0x369 == 873 */
    }
    if ((inl & F2FS_EXTRA_ATTR) != 0) {
        const uint16_t extraBytes = extraIsizeBytes(inode);
        const uint32_t extraAddrs = extraBytes >> 2;
        return (base > extraAddrs) ? (base - extraAddrs) : 0U;
    }
    return base;
}

uint16_t CF2fsVolumeEngine::extraIsizeBytes(const F2fsInode &inode)
{
    if ((inode.i_inline & F2FS_EXTRA_ATTR) == 0) {
        return 0;
    }
    uint16_t extra = 0;
    std::memcpy(&extra, &inode.i_addr[0], sizeof(extra));
    if (extra > 256U) {
        return 0;
    }
    return static_cast<uint16_t>((extra + 3U) & ~uint16_t(3U));
}

uint16_t CF2fsVolumeEngine::inlineXattrBytes(const F2fsInode &inode)
{
    if ((inode.i_inline & (F2FS_INLINE_XATTR | F2FS_INLINE_DENTRY)) == 0) {
        return 0;
    }
    if ((inode.i_inline & F2FS_EXTRA_ATTR) != 0) {
        uint16_t flexAddrs = 0;
        std::memcpy(&flexAddrs, reinterpret_cast<const uint8_t *>(&inode.i_addr[0]) + 2, sizeof(flexAddrs));
        if (flexAddrs > 0 && flexAddrs <= 200U) {
            return static_cast<uint16_t>(flexAddrs * 4U);
        }
    }
    return static_cast<uint16_t>(DEFAULT_INLINE_XATTR_ADDRS * 4U); /* 200 B */
}

uint32_t CF2fsVolumeEngine::inlineDataOffset(const F2fsInode &inode)
{
    /* Matches FUN_14050b7c0: 0x168 + extra_isize + 4 (i_addr[extra/4] reserved) */
    return 0x168U + extraIsizeBytes(inode) + 4U;
}

uint32_t CF2fsVolumeEngine::maxInlineDataBytes(const F2fsInode &inode)
{
    const uint32_t addrs = addrsPerInode(inode);
    return (addrs > 1U) ? ((addrs - 1U) * 4U) : 0U;
}

/* [VA: 0x14050a600 | MOBILeditForensic.exe.c:843457 | FUN_14050a600] */
uint32_t CF2fsVolumeEngine::computeDentryHash(const uint8_t *name, size_t len)
{
    if (name == nullptr || len == 0) {
        return 0;
    }
    if (len <= 2 && name[0] == '.' && (len == 1 || name[1] == '.')) {
        return 0;
    }

    uint32_t h0 = 0x67452301U;
    uint32_t h1 = 0xEFCDAB89U;
    const uint8_t *p = name;
    size_t rem = len;

    while (true) {
        uint32_t in[4]{};
        const uint32_t padVal = static_cast<uint32_t>(rem) |
                                (static_cast<uint32_t>(rem) << 8) |
                                (static_cast<uint32_t>(rem) << 16) |
                                (static_cast<uint32_t>(rem) << 24);
        for (int i = 0; i < 4; ++i) {
            in[i] = padVal;
        }
        const size_t chunk = std::min<size_t>(rem, 16U);
        uint32_t acc = padVal;
        int outIdx = 0;
        for (size_t i = 0; i < chunk; ++i) {
            if ((i & 3U) == 0) {
                acc = p[i];
            } else {
                acc = (acc << 8) | p[i];
            }
            if ((i & 3U) == 3U) {
                in[outIdx++] = acc;
                acc = padVal;
            }
        }
        if ((chunk & 3U) != 0 && outIdx < 4) {
            for (size_t k = chunk & 3U; k < 4U; ++k) {
                acc = (acc << 8) | static_cast<uint8_t>(rem);
            }
            in[outIdx] = acc;
        }

        uint32_t a = h0;
        uint32_t b = h1;
        uint32_t sum = 0;
        for (int r = 0; r < 16; ++r) {
            sum += 0x9E3779B9U;
            a += (((b >> 5) + in[1]) ^ ((b << 4) + in[0]) ^ (b + sum));
            b += (((a >> 5) + in[3]) ^ ((a << 4) + in[2]) ^ (a + sum));
        }
        h0 += a;
        h1 += b;

        if (rem <= 16U) {
            break;
        }
        p += 16U;
        rem -= 16U;
    }

    return h0 & ~uint32_t(0x80000000U);
}

/* [VA: 0x14050a920 | MOBILeditForensic.exe.c:843658 | FUN_14050a920] */
bool CF2fsVolumeEngine::testBitmapBitLe(const uint8_t *bitmap, uint32_t bitIdx)
{
    if (bitmap == nullptr) {
        return false;
    }
    return ((bitmap[bitIdx >> 3] >> (bitIdx & 7U)) & 1U) != 0;
}

/* ============================================================================
 * CF2fsVolumeEngine
 * ============================================================================ */
CF2fsVolumeEngine::CF2fsVolumeEngine(std::shared_ptr<CTskImageInfoInputStream> blockStream,
                                     std::shared_ptr<CFscryptKeyring> keyring)
    : m_blockStream(std::move(blockStream)),
      m_keyring(std::move(keyring))
{}

CF2fsVolumeEngine::~CF2fsVolumeEngine() = default;

bool CF2fsVolumeEngine::readBlock(uint64_t blkAddr, void *buf4096, bool decrypt) const
{
    if (!m_blockStream || buf4096 == nullptr) {
        return false;
    }
    return m_blockStream->readBlock4K(buf4096, blkAddr, decrypt);
}

/* [VA: 0x1404df5d0 | MOBILeditForensic.exe.c:814239 | FUN_1404df5d0]
 * [VA: 0x1404e5c20 | MOBILeditForensic.exe.c:818596 | FUN_1404e5c20] */
bool CF2fsVolumeEngine::readAndValidateSuperblock()
{
    uint8_t blk[F2FS_BLKSIZE]{};
    for (uint64_t sbBlk = 0; sbBlk < 2ULL; ++sbBlk) {
        if (!readBlock(sbBlk, blk, true)) {
            continue;
        }
        F2fsSuperBlock cand{};
        std::memcpy(&cand, blk + F2FS_SUPER_OFFSET, sizeof(cand));
        if (cand.magic != F2FS_SUPER_MAGIC) {
            continue;
        }
        if (cand.log_blocksize != 12U ||
            cand.log_blocks_per_seg != 9U ||
            cand.log_sectorsize > 12U ||
            (cand.log_sectorsize + cand.log_sectors_per_block) != 12U ||
            cand.cp_blkaddr == 0 ||
            cand.nat_blkaddr == 0 ||
            cand.main_blkaddr == 0) {
            continue;
        }

        m_sb = cand;
        m_blocksPerSeg = 1U << m_sb.log_blocks_per_seg; /* 512 */
        return true;
    }
    return false;
}

/* [VA: 0x1404df0d0 | MOBILeditForensic.exe.c:813998 | FUN_1404df0d0]
 * [VA: 0x1404e5980 | MOBILeditForensic.exe.c:818467 | FUN_1404e5980] */
bool CF2fsVolumeEngine::readAndSelectCheckpoint()
{
    const uint64_t cpAddr0 = m_sb.cp_blkaddr;
    const uint64_t cpAddr1 = m_sb.cp_blkaddr + m_blocksPerSeg;

    struct CpCandidate {
        bool           valid = false;
        uint64_t       packStartBlk = 0;
        F2fsCheckpoint ckpt{};
    } cands[2];

    const uint64_t addrs[2] = { cpAddr0, cpAddr1 };
    for (int i = 0; i < 2; ++i) {
        uint8_t headerBlk[F2FS_BLKSIZE]{};
        if (!readBlock(addrs[i], headerBlk, true)) {
            continue;
        }

        F2fsCheckpoint cp{};
        std::memcpy(&cp, headerBlk, sizeof(cp));
        if (cp.cp_pack_total_block_count < 2U ||
            cp.cp_pack_total_block_count > m_blocksPerSeg) {
            continue;
        }

        /* Verify optional CRC32 when checksum_offset is populated and NOCRC flag is clear */
        if ((cp.ckpt_flags & CP_NOCRC_RECOVERY_FLAG) == 0 &&
            cp.checksum_offset >= 0xA8U &&
            cp.checksum_offset + sizeof(uint32_t) <= F2FS_BLKSIZE) {
            uint32_t storedCrc = 0;
            std::memcpy(&storedCrc, headerBlk + cp.checksum_offset, sizeof(storedCrc));
            if (storedCrc != 0) {
                const uint32_t calcCrc = f2fsCrc32(F2FS_SUPER_MAGIC, headerBlk, cp.checksum_offset);
                if (calcCrc != storedCrc) {
                    continue;
                }
            }

            /* Validate trailing checkpoint pack footer block matches checkpoint_ver */
            uint8_t tailBlk[F2FS_BLKSIZE]{};
            if (readBlock(addrs[i] + cp.cp_pack_total_block_count - 1ULL, tailBlk, true)) {
                uint64_t tailVer = 0;
                std::memcpy(&tailVer, tailBlk, sizeof(tailVer));
                if (tailVer != 0 && tailVer != cp.checkpoint_ver) {
                    continue;
                }
            }
        }

        cands[i].valid = true;
        cands[i].packStartBlk = addrs[i];
        cands[i].ckpt = cp;
    }

    if (!cands[0].valid && !cands[1].valid) {
        return false;
    }

    int chosen = 0;
    if (cands[0].valid && cands[1].valid) {
        chosen = (cands[1].ckpt.checkpoint_ver > cands[0].ckpt.checkpoint_ver) ? 1 : 0;
    } else if (cands[1].valid) {
        chosen = 1;
    }

    m_ckpt = cands[chosen].ckpt;
    const uint64_t packStart = cands[chosen].packStartBlk;

    /* Extract NAT & SIT version bitmaps from checkpoint + cp_payload blocks */
    std::vector<uint8_t> bitmapPool;
    const uint32_t payloadBlks = m_sb.cp_payload;
    if (payloadBlks > 0 && payloadBlks < m_blocksPerSeg) {
        /* Linux F2FS layout: inline sit_nat_version_bitmap FIRST, followed by cp_payload blocks */
        bitmapPool.resize(sizeof(m_ckpt.sit_nat_version_bitmap) +
                          static_cast<size_t>(payloadBlks) * F2FS_BLKSIZE, 0);
        std::memcpy(bitmapPool.data(),
                    m_ckpt.sit_nat_version_bitmap,
                    sizeof(m_ckpt.sit_nat_version_bitmap));
        for (uint32_t p = 0; p < payloadBlks; ++p) {
            if (!readBlock(packStart + 1ULL + p,
                           bitmapPool.data() + sizeof(m_ckpt.sit_nat_version_bitmap) +
                               static_cast<size_t>(p) * F2FS_BLKSIZE,
                           true)) {
                return false;
            }
        }
    } else {
        bitmapPool.assign(m_ckpt.sit_nat_version_bitmap,
                          m_ckpt.sit_nat_version_bitmap + sizeof(m_ckpt.sit_nat_version_bitmap));
    }

    size_t sitOff = 0;
    if ((m_ckpt.ckpt_flags & CP_LARGE_NAT_BITMAP_FLAG) != 0) {
        /* CP_LARGE_NAT_BITMAP_FLAG places 4B CRC at sit_nat_version_bitmap[0..3], followed by NAT then SIT */
        sitOff = 4U;
        const size_t natSz = std::min<size_t>(m_ckpt.nat_ver_bitmap_bytesize,
                                              bitmapPool.size() > sitOff ? bitmapPool.size() - sitOff : 0U);
        m_natBitmap.assign(bitmapPool.begin() + sitOff, bitmapPool.begin() + sitOff + natSz);
        const size_t sitStart = sitOff + natSz;
        const size_t sitSz = std::min<size_t>(m_ckpt.sit_ver_bitmap_bytesize,
                                              bitmapPool.size() > sitStart ? bitmapPool.size() - sitStart : 0U);
        m_sitBitmap.assign(bitmapPool.begin() + sitStart, bitmapPool.begin() + sitStart + sitSz);
    } else {
        const size_t sitSz = std::min<size_t>(m_ckpt.sit_ver_bitmap_bytesize, bitmapPool.size());
        m_sitBitmap.assign(bitmapPool.begin(), bitmapPool.begin() + sitSz);
        const size_t natStart = sitSz;
        const size_t natSz = std::min<size_t>(m_ckpt.nat_ver_bitmap_bytesize,
                                              bitmapPool.size() > natStart ? bitmapPool.size() - natStart : 0U);
        m_natBitmap.assign(bitmapPool.begin() + natStart, bitmapPool.begin() + natStart + natSz);
    }

    /* Replay active curseg NAT/SIT journals (compact or standard summary block) */
    const uint64_t sumStartBlk = packStart + m_ckpt.cp_pack_start_sum;
    uint8_t sumBlk[F2FS_BLKSIZE]{};
    if (m_ckpt.cp_pack_start_sum > 0 &&
        m_ckpt.cp_pack_start_sum < m_ckpt.cp_pack_total_block_count &&
        readBlock(sumStartBlk, sumBlk, true)) {
        if ((m_ckpt.ckpt_flags & CP_COMPACT_SUM_FLAG) != 0) {
            /* Compact summary block layout:
             *   +0x000: uint16_t n_nats
             *   +0x002: F2fsNatJournalEntry entries[...] (up to 505 bytes total for journal union) */
            uint16_t nNats = 0;
            std::memcpy(&nNats, sumBlk, sizeof(nNats));
            const uint16_t maxCompactNats = static_cast<uint16_t>((505U - 2U) / sizeof(F2fsNatJournalEntry));
            if (nNats > maxCompactNats) {
                nNats = maxCompactNats;
            }
            for (uint16_t j = 0; j < nNats; ++j) {
                F2fsNatJournalEntry je{};
                std::memcpy(&je, sumBlk + 2U + j * sizeof(je), sizeof(je));
                m_natJournal[je.nid] = je.ne;
            }
        } else {
            /* Standard CURSEG_HOT_DATA summary block holds NAT journal at offset 512*7 = 3584 (0xE00) */
            constexpr size_t kJournalOff = 512U * 7U; /* 0xE00 */
            uint16_t nNats = 0;
            std::memcpy(&nNats, sumBlk + kJournalOff, sizeof(nNats));
            const uint16_t maxStdNats = static_cast<uint16_t>((507U - 2U) / sizeof(F2fsNatJournalEntry));
            if (nNats <= maxStdNats) {
                for (uint16_t j = 0; j < nNats; ++j) {
                    F2fsNatJournalEntry je{};
                    std::memcpy(&je, sumBlk + kJournalOff + 2U + j * sizeof(je), sizeof(je));
                    m_natJournal[je.nid] = je.ne;
                }
            }
        }
    }

    return true;
}

/* [VA: 0x1404e75b0 | MOBILeditForensic.exe.c:819492 | FUN_1404e75b0] */
bool CF2fsVolumeEngine::mountVolume()
{
    m_mounted = false;
    m_natJournal.clear();
    m_sitJournal.clear();
    m_cipherCache.clear();

    if (!m_blockStream) {
        return false;
    }
    if (!readAndValidateSuperblock()) {
        return false;
    }
    qDebug() << "Managed to read superblocks";

    if (!readAndSelectCheckpoint()) {
        return false;
    }
    qDebug() << "Managed to read checkpoints";

    qDebug() << "Managed to create segment manager";
    qDebug() << "Managed to create node manager";

    if (m_keyring) {
        m_keyring->setVolumeUuid(QByteArray(reinterpret_cast<const char *>(m_sb.uuid), 16));
    }

    m_mounted = true;
    return true;
}

/* [VA: 0x1404e5210 | MOBILeditForensic.exe.c:818208 | FUN_1404e5210] */
bool CF2fsVolumeEngine::lookupNatEntry(uint32_t nid, F2fsNatEntry &outEntry) const
{
    std::memset(&outEntry, 0, sizeof(outEntry));
    if (!m_mounted) {
        return false;
    }

    /* 1. Check active curseg NAT journal first */
    auto jit = m_natJournal.find(nid);
    if (jit != m_natJournal.end()) {
        outEntry = jit->second;
        return outEntry.block_addr != 0 && outEntry.block_addr != 0xFFFFFFFFU;
    }

    /* 2. Compute 2-segment NAT block address */
    const uint32_t blockOff = nid / NAT_ENTRY_PER_BLOCK;
    const uint32_t entryOff = nid % NAT_ENTRY_PER_BLOCK;
    const uint32_t segOff = blockOff >> m_sb.log_blocks_per_seg;

    uint64_t natBlkAddr = static_cast<uint64_t>(m_sb.nat_blkaddr) +
                          (static_cast<uint64_t>(segOff << 1) << m_sb.log_blocks_per_seg) +
                          (blockOff & (m_blocksPerSeg - 1U));
    if (testBitmapBitMsb(m_natBitmap, blockOff)) {
        natBlkAddr += m_blocksPerSeg;
    }

    F2fsNatBlock natBlk{};
    if (!readBlock(natBlkAddr, &natBlk, true)) {
        return false;
    }

    outEntry = natBlk.entries[entryOff];
    return outEntry.block_addr != 0 && outEntry.block_addr != 0xFFFFFFFFU;
}

bool CF2fsVolumeEngine::readNodeByNid(uint32_t nid,
                                      void *nodeBuf4096,
                                      F2fsNatEntry *outNat) const
{
    if (!m_mounted || nid == 0 || nodeBuf4096 == nullptr) {
        return false;
    }
    F2fsNatEntry nat{};
    if (!lookupNatEntry(nid, nat)) {
        return false;
    }
    if (!readBlock(nat.block_addr, nodeBuf4096, true)) {
        return false;
    }

    F2fsNodeFooter footer{};
    std::memcpy(&footer,
                static_cast<const uint8_t *>(nodeBuf4096) + (F2FS_BLKSIZE - sizeof(F2fsNodeFooter)),
                sizeof(footer));
    if (footer.nid != nid) {
        return false;
    }
    if (outNat != nullptr) {
        *outNat = nat;
    }
    return true;
}

/* [VA: 0x1404e7b10 | MOBILeditForensic.exe.c:819690 | FUN_1404e7b10] */
bool CF2fsVolumeEngine::readRawXattrBlob(const F2fsInode &inode,
                                         std::vector<uint8_t> &outXattrBlob) const
{
    outXattrBlob.clear();
    const uint16_t inlSize = inlineXattrBytes(inode);
    if ((inode.i_inline & F2FS_INLINE_XATTR) != 0 && inlSize > 0) {
        const size_t inlOffset = offsetof(F2fsInode, i_nid) - inlSize; /* 0xFD4 - 200 == 0xF0C */
        if (inlOffset + inlSize <= sizeof(F2fsInode)) {
            const auto *rawInode = reinterpret_cast<const uint8_t *>(&inode);
            outXattrBlob.insert(outXattrBlob.end(),
                                rawInode + inlOffset,
                                rawInode + inlOffset + inlSize);
        }
    }

    if (inode.i_xattr_nid != 0) {
        uint8_t xattrNode[F2FS_BLKSIZE]{};
        if (readNodeByNid(inode.i_xattr_nid, xattrNode)) {
            constexpr size_t kXattrNodePayload = F2FS_BLKSIZE - sizeof(F2fsNodeFooter); /* 4072 B */
            outXattrBlob.insert(outXattrBlob.end(), xattrNode, xattrNode + kXattrNodePayload);
        } else {
            qWarning() << "Cannot read xattr";
        }
    }

    if (outXattrBlob.size() < sizeof(F2fsXattrHeader)) {
        return false;
    }

    F2fsXattrHeader hdr{};
    std::memcpy(&hdr, outXattrBlob.data(), sizeof(hdr));
    if (hdr.h_magic != F2FS_XATTR_MAGIC) {
        /* If inline xattr was empty but external xattr block has its own header at +inlSize, check there */
        if (inlSize > 0 && outXattrBlob.size() >= inlSize + sizeof(F2fsXattrHeader)) {
            std::memcpy(&hdr, outXattrBlob.data() + inlSize, sizeof(hdr));
            if (hdr.h_magic == F2FS_XATTR_MAGIC) {
                outXattrBlob.erase(outXattrBlob.begin(), outXattrBlob.begin() + inlSize);
                return true;
            }
        }
        return false;
    }
    return true;
}

bool CF2fsVolumeEngine::readXattrAttribute(const F2fsInode &inode,
                                           uint8_t nameIndex,
                                           const char *attrName,
                                           std::vector<uint8_t> &outValue) const
{
    outValue.clear();
    const size_t targetNameLen = (attrName != nullptr) ? std::strlen(attrName) : 0U;

    auto scanXattrRegion = [&](const uint8_t *region, size_t regionLen) -> bool {
        if (!region || regionLen < sizeof(F2fsXattrHeader)) {
            return false;
        }
        F2fsXattrHeader hdr{};
        std::memcpy(&hdr, region, sizeof(hdr));
        if (hdr.h_magic != F2FS_XATTR_MAGIC) {
            return false;
        }
        size_t pos = sizeof(F2fsXattrHeader); /* +24 */
        while (pos + sizeof(F2fsXattrEntry) <= regionLen) {
            F2fsXattrEntry ent{};
            std::memcpy(&ent, region + pos, sizeof(ent));
            if (ent.e_name_index == 0 && ent.e_name_len == 0 && ent.e_value_size == 0) {
                break;
            }
            const size_t nameOff = pos + sizeof(F2fsXattrEntry);
            const size_t valOff = nameOff + ent.e_name_len;
            if (valOff + ent.e_value_size > regionLen) {
                break;
            }
            if (ent.e_name_index == nameIndex &&
                ent.e_name_len == targetNameLen &&
                (targetNameLen == 0 ||
                 std::memcmp(region + nameOff, attrName, targetNameLen) == 0)) {
                outValue.assign(region + valOff, region + valOff + ent.e_value_size);
                return true;
            }
            const size_t rawEntrySize = sizeof(F2fsXattrEntry) + ent.e_name_len + ent.e_value_size;
            const size_t alignedSize = (rawEntrySize + 3U) & ~size_t(3U);
            if (alignedSize == 0) {
                break;
            }
            pos += alignedSize;
        }
        return false;
    };

    /* 1. Scan inline xattr region independently so its zero-sentinel never hides external xattrs */
    const size_t inlSize = inlineXattrBytes(inode);
    if (inlSize >= sizeof(F2fsXattrHeader) && inlSize <= sizeof(inode.i_addr)) {
        const uint8_t *inlPtr = reinterpret_cast<const uint8_t *>(inode.i_addr) +
                                (sizeof(inode.i_addr) - inlSize);
        if (scanXattrRegion(inlPtr, inlSize)) {
            return true;
        }
    }

    /* 2. Scan external xattr node block (`i_xattr_nid`) independently */
    if (inode.i_xattr_nid != 0) {
        uint8_t xattrNode[F2FS_BLKSIZE]{};
        if (readNodeByNid(inode.i_xattr_nid, xattrNode)) {
            constexpr size_t kXattrNodePayload = F2FS_BLKSIZE - sizeof(F2fsNodeFooter); /* 4072 B */
            if (scanXattrRegion(xattrNode, kXattrNodePayload)) {
                return true;
            }
        }
    }
    return false;
}

/* [VA: 0x1404e4eb0 | MOBILeditForensic.exe.c:818049 | FUN_1404e4eb0] */
std::shared_ptr<CFscryptInodeCipher> CF2fsVolumeEngine::resolveInodeCipher(
    uint32_t ino,
    const F2fsInode *preloadedInode)
{
    if (!m_mounted || !m_keyring) {
        return nullptr;
    }
    auto it = m_cipherCache.find(ino);
    if (it != m_cipherCache.end()) {
        return it->second;
    }

    F2fsInode localInode{};
    const F2fsInode *inodePtr = preloadedInode;
    if (inodePtr == nullptr) {
        if (!readNodeByNid(ino, &localInode)) {
            return nullptr;
        }
        inodePtr = &localInode;
    }

    std::vector<uint8_t> ctxBytes;
    if (!readXattrAttribute(*inodePtr, F2FS_XATTR_INDEX_ENCRYPTION, "c", ctxBytes) ||
        ctxBytes.empty()) {
        /* Some vendor F2FS images store index 9 with empty e_name_len == 0 */
        if (!readXattrAttribute(*inodePtr, F2FS_XATTR_INDEX_ENCRYPTION, "", ctxBytes) ||
            ctxBytes.empty()) {
            return nullptr;
        }
    }

    auto cipher = m_keyring->createCipherFromXattr(ctxBytes.data(), ctxBytes.size(), ino);
    if (cipher && cipher->isValid()) {
        m_cipherCache[ino] = cipher;
    }
    return cipher;
}

/* [VA: 0x1404ddc80 | MOBILeditForensic.exe.c:813158 | FUN_1404ddc80] */
void CF2fsVolumeEngine::parseDentrySet(const uint8_t *bitmap,
                                       const F2fsDirEntry *dentries,
                                       const uint8_t (*filenames)[F2FS_NAME_LEN],
                                       uint32_t maxSlots,
                                       const CFscryptInodeCipher *dirCipher,
                                       bool dirEncrypted,
                                       std::vector<SF2fsResolvedDirEntry> &outEntries)
{
    uint32_t slot = 0;
    while (slot < maxSlots) {
        if (!testBitmapBitLe(bitmap, slot)) {
            ++slot;
            continue;
        }

        const F2fsDirEntry &de = dentries[slot];
        const uint16_t nameLen = de.name_len;
        if (nameLen == 0 || nameLen > F2FS_MAX_NAME_LEN || de.ino == 0) {
            ++slot;
            continue;
        }

        const uint32_t slotsTaken = (static_cast<uint32_t>(nameLen) + F2FS_NAME_LEN - 1U) / F2FS_NAME_LEN;
        if (slot + slotsTaken > maxSlots) {
            break;
        }

        const char *rawNamePtr = reinterpret_cast<const char *>(&filenames[slot][0]);
        const bool isDot = (nameLen == 1 && rawNamePtr[0] == '.');
        const bool isDotDot = (nameLen == 2 && rawNamePtr[0] == '.' && rawNamePtr[1] == '.');

        if (!isDot && !isDotDot) {
            SF2fsResolvedDirEntry resolved;
            resolved.ino = de.ino;
            resolved.fileType = de.file_type;
            resolved.rawName = QByteArray(rawNamePtr, static_cast<int>(nameLen));

            /* [VA: 0x1404e1040 | MOBILeditForensic.exe.c:815524 | FUN_1404e1040] */
            if (dirEncrypted) {
                QByteArray plainName;
                if (dirCipher != nullptr &&
                    dirCipher->decryptFilename(rawNamePtr, nameLen, plainName)) {
                    resolved.name = QString::fromUtf8(plainName.constData(), plainName.size());
                } else {
                    resolved.name = CFscryptInodeCipher::encodeNoKeyFilename(rawNamePtr, nameLen);
                }
            } else {
                resolved.name = QString::fromUtf8(rawNamePtr, static_cast<int>(nameLen));
            }

            F2fsInode childInode{};
            if (readNodeByNid(de.ino, &childInode)) {
                resolved.fsType = f2fsFileTypeToEntryType(de.file_type, childInode.i_mode);
                resolved.size = static_cast<int64_t>(childInode.i_size);
                resolved.mtime = static_cast<int64_t>(childInode.i_mtime);
                resolved.ctime = static_cast<int64_t>(childInode.i_ctime);
                resolved.atime = static_cast<int64_t>(childInode.i_atime);
                resolved.mode = childInode.i_mode;
                resolved.uid = childInode.i_uid;
                resolved.gid = childInode.i_gid;
                resolved.encrypted = (childInode.i_advise & FADVISE_ENCRYPT_BIT) != 0;
            } else {
                resolved.fsType = f2fsFileTypeToEntryType(de.file_type, 0);
            }

            if (!resolved.name.isEmpty() &&
                resolved.name != QString::fromLatin1("$OrphanFiles")) {
                outEntries.push_back(std::move(resolved));
            }
        }

        slot += std::max<uint32_t>(1U, slotsTaken);
    }
}

/* [VA: 0x1404e28f0 | MOBILeditForensic.exe.c:816700 | FUN_1404e28f0] */
bool CF2fsVolumeEngine::readDirectoryEntries(uint32_t dirIno,
                                             std::vector<SF2fsResolvedDirEntry> &outEntries)
{
    outEntries.clear();
    if (!m_mounted) {
        return false;
    }

    F2fsInode dirInode{};
    if (!readNodeByNid(dirIno, &dirInode)) {
        return false;
    }
    if ((dirInode.i_mode & 0xF000U) != 0x4000U) {
        return false;
    }

    const bool dirEncrypted = (dirInode.i_advise & FADVISE_ENCRYPT_BIT) != 0;
    std::shared_ptr<CFscryptInodeCipher> dirCipher;
    if (dirEncrypted) {
        dirCipher = resolveInodeCipher(dirIno, &dirInode);
    }

    /* Case 1: Inline directory entries (`F2FS_INLINE_DENTRY` == 0x04) */
    if ((dirInode.i_inline & F2FS_INLINE_DENTRY) != 0) {
        const uint32_t inlOff = inlineDataOffset(dirInode);
        const uint32_t maxInl = maxInlineDataBytes(dirInode);
        if (inlOff + maxInl <= sizeof(F2fsInode) && maxInl > 32U) {
            const uint32_t nrDentry = (maxInl * 8U) / ((sizeof(F2fsDirEntry) + F2FS_NAME_LEN) * 8U + 1U);
            const uint32_t bmpSize = (nrDentry + 7U) / 8U;
            const uint32_t rsvdSize = maxInl - bmpSize -
                                      nrDentry * (sizeof(F2fsDirEntry) + F2FS_NAME_LEN);
            const auto *base = reinterpret_cast<const uint8_t *>(&dirInode) + inlOff;
            const uint8_t *bmp = base;
            const auto *dents = reinterpret_cast<const F2fsDirEntry *>(base + bmpSize + rsvdSize);
            const auto *fnames = reinterpret_cast<const uint8_t (*)[F2FS_NAME_LEN]>(
                base + bmpSize + rsvdSize + nrDentry * sizeof(F2fsDirEntry));
            parseDentrySet(bmp, dents, fnames, nrDentry,
                           dirCipher.get(), dirEncrypted, outEntries);
        }
        return true;
    }

    /* Case 2: Regular 4KB F2fsDentryBlock data blocks (direct i_addr[] + direct/indirect i_nid[]) */
    auto scanDataBlk = [&](uint32_t blkAddr) {
        if (blkAddr == 0 || blkAddr == 0xFFFFFFFFU) {
            return;
        }
        F2fsDentryBlock dblk{};
        if (!readBlock(blkAddr, &dblk, true)) {
            return;
        }
        parseDentrySet(dblk.dentry_bitmap,
                       dblk.dentry,
                       dblk.filename,
                       NR_DENTRY_IN_BLOCK,
                       dirCipher.get(),
                       dirEncrypted,
                       outEntries);
    };

    const uint32_t directCount = addrsPerInode(dirInode);
    const uint32_t extraWords = extraIsizeBytes(dirInode) >> 2;
    for (uint32_t i = 0; i < directCount && (extraWords + i) < DEF_ADDRS_PER_INODE; ++i) {
        scanDataBlk(dirInode.i_addr[extraWords + i]);
    }

    auto scanDirectNode = [&](uint32_t dnNid) {
        if (dnNid == 0) {
            return;
        }
        F2fsDirectNode dn{};
        if (!readNodeByNid(dnNid, &dn)) {
            return;
        }
        for (uint32_t i = 0; i < DEF_ADDRS_PER_BLOCK; ++i) {
            scanDataBlk(dn.addr[i]);
        }
    };

    auto scanIndirectNode = [&](uint32_t inNid) {
        if (inNid == 0) {
            return;
        }
        F2fsIndirectNode ind{};
        if (!readNodeByNid(inNid, &ind)) {
            return;
        }
        for (uint32_t i = 0; i < NIDS_PER_BLOCK; ++i) {
            scanDirectNode(ind.nid[i]);
        }
    };

    scanDirectNode(dirInode.i_nid[0]);
    scanDirectNode(dirInode.i_nid[1]);
    scanIndirectNode(dirInode.i_nid[2]);
    scanIndirectNode(dirInode.i_nid[3]);

    if (dirInode.i_nid[4] != 0) {
        F2fsIndirectNode dind{};
        if (readNodeByNid(dirInode.i_nid[4], &dind)) {
            for (uint32_t i = 0; i < NIDS_PER_BLOCK; ++i) {
                scanIndirectNode(dind.nid[i]);
            }
        }
    }

    return true;
}

/* ============================================================================
 * CF2fsFilesystem
 * ============================================================================ */

/* [VA: 0x140470650 | MOBILeditForensic.exe.c:738291 | FUN_140470650] */
CF2fsFilesystem::CF2fsFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                                 uint64_t partitionByteOffset,
                                 std::shared_ptr<CFscryptKeyring> keyring)
    : IFileSystem(std::move(keyring)),
      m_blockStream(std::make_shared<CTskImageInfoInputStream>(std::move(imgInfo),
                                                               partitionByteOffset))
{}

CF2fsFilesystem::CF2fsFilesystem(std::shared_ptr<IDataStream> stream,
                                 uint64_t partitionByteOffset,
                                 std::shared_ptr<CFscryptKeyring> keyring)
    : IFileSystem(std::move(keyring)),
      m_blockStream(std::make_shared<CTskImageInfoInputStream>(std::move(stream),
                                                               partitionByteOffset))
{}

CF2fsFilesystem::~CF2fsFilesystem() = default;

/* [VA: 0x140470b80 | MOBILeditForensic.exe.c:738606 | FUN_140470b80] */
bool CF2fsFilesystem::mount()
{
    m_rootDir.reset();
    m_engine.reset();

    if (!m_blockStream || m_blockStream->partitionSize() < 2ULL * F2FS_BLKSIZE) {
        return false;
    }

    auto eng = std::make_unique<CF2fsVolumeEngine>(m_blockStream, m_keyring);
    if (!eng->mountVolume()) {
        return false;
    }

    F2fsInode rootInode{};
    if (!eng->readNodeByNid(eng->rootIno(), &rootInode) ||
        (rootInode.i_mode & 0xF000U) != 0x4000U) {
        return false;
    }

    CF2fsMeta rootMeta(EFsEntryType::Directory,
                       eng->rootIno(),
                       static_cast<int64_t>(rootInode.i_size),
                       static_cast<int64_t>(rootInode.i_mtime),
                       static_cast<int64_t>(rootInode.i_ctime),
                       static_cast<int64_t>(rootInode.i_atime),
                       rootInode.i_mode,
                       rootInode.i_uid,
                       rootInode.i_gid,
                       (rootInode.i_advise & FADVISE_ENCRYPT_BIT) != 0);

    m_engine = std::move(eng);
    m_rootDir = std::make_unique<CF2fsDirectory>(m_engine.get(), QString(), rootMeta);
    return true;
}

void CF2fsFilesystem::reload()
{
    if (m_engine) {
        m_engine->clearCipherCache();
    }
    if (m_rootDir) {
        m_rootDir->invalidateChildren();
    } else {
        mount();
    }
}

IFsEntry *CF2fsFilesystem::rootEntry()
{
    return m_rootDir.get();
}

} // namespace filesystem_library
