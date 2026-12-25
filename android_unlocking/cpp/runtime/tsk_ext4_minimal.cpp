/*
 * runtime/tsk_ext4_minimal.cpp
 * Self-contained C++17 GPT (`EFI PART`), DOS MBR (`0xAA55`), and Ext2/Ext3/Ext4
 * (`0xEF53`) filesystem & xattr reader replacing external SleuthKit (`libtsk`)
 * calls (`FUN_140469d00`, `FUN_14046b330`, `FUN_14046bc50`, `FUN_14049b*`,
 * `FUN_1404d8*`) with zero external SDK dependencies.
 *
 * Supports:
 *   - GPT partition tables (512B & 4096B sector auto-detection, UTF-16LE names) + MBR
 *   - Ext4 32-bit & 64-bit group descriptors (`INCOMPAT_64BIT`)
 *   - Ext4 extent trees (`0xF30A`, multi-depth & unwritten sparse extents)
 *   - Legacy direct / single / double / triple indirect block maps
 *   - Inline data (`EXT4_INLINE_DATA_FL` + `system.data` xattr) & fast symlinks
 *   - Directory entry (`ext4_dir_entry_2`) linear & inline directory scanning
 *   - Inline inode xattr & external `i_file_acl` xattr (`0xEA020000`) extraction,
 *     including Linux fscrypt `e_name_index == 9` (`"c"`) encryption contexts.
 */
#include "qunlocking/fs/tsk_filesystem.h"

#include <algorithm>
#include <cstring>

namespace filesystem_library {
namespace tsk_min {

namespace {

#pragma pack(push, 1)
struct GptHeaderDisk {
    uint64_t signature;                 /* +0x00: "EFI PART" = 0x5452415020494645 */
    uint32_t revision;                  /* +0x08 */
    uint32_t header_size;               /* +0x0C */
    uint32_t header_crc32;              /* +0x10 */
    uint32_t reserved1;                 /* +0x14 */
    uint64_t my_lba;                    /* +0x18 */
    uint64_t alternate_lba;             /* +0x20 */
    uint64_t first_usable_lba;          /* +0x28 */
    uint64_t last_usable_lba;           /* +0x30 */
    uint8_t  disk_guid[16];             /* +0x38 */
    uint64_t partition_entry_lba;       /* +0x48 */
    uint32_t num_partition_entries;     /* +0x50 */
    uint32_t sizeof_partition_entry;    /* +0x54 */
    uint32_t partition_entry_array_crc32; /* +0x58 */
};

struct GptEntryDisk {
    uint8_t  type_guid[16];             /* +0x00 */
    uint8_t  unique_guid[16];           /* +0x10 */
    uint64_t starting_lba;              /* +0x20 */
    uint64_t ending_lba;                /* +0x28 */
    uint64_t attributes;                /* +0x30 */
    uint16_t partition_name[36];        /* +0x38..+0x7F (UTF-16LE) */
}; /* sizeof == 128 */

struct DosMbrPartition {
    uint8_t  status;
    uint8_t  chs_first[3];
    uint8_t  part_type;
    uint8_t  chs_last[3];
    uint32_t lba_start;
    uint32_t sector_count;
}; /* sizeof == 16 */
#pragma pack(pop)

bool isAllZero16(const uint8_t b[16])
{
    uint8_t acc = 0;
    for (int i = 0; i < 16; ++i) {
        acc |= b[i];
    }
    return acc == 0;
}

QString decodeUtf16LeName(const uint16_t *chars, size_t maxUnits)
{
    return fs_str::fromUtf16LeUnits(chars, maxUnits);
}

EFsEntryType modeToFsEntryType(uint16_t mode)
{
    switch (mode & 0xF000U) {
    case 0x8000U: return EFsEntryType::RegularFile;
    case 0x4000U: return EFsEntryType::Directory;
    case 0xA000U: return EFsEntryType::Symlink;
    case 0x2000U: return EFsEntryType::CharDevice;
    case 0x6000U: return EFsEntryType::BlockDevice;
    case 0x1000U: return EFsEntryType::Fifo;
    case 0xC000U: return EFsEntryType::Socket;
    default:      return EFsEntryType::Unknown;
    }
}

bool scanExt4XattrEntries(const uint8_t *entriesStart,
                          size_t entriesMaxLen,
                          const uint8_t *valueBase,
                          size_t valueRegionLen,
                          uint8_t targetIndex,
                          const char *targetName,
                          std::vector<uint8_t> &outValue)
{
    const size_t targetNameLen = (targetName != nullptr) ? std::strlen(targetName) : 0;
    size_t pos = 0;
    while (pos + 4 <= entriesMaxLen) {
        uint32_t firstWord = 0;
        std::memcpy(&firstWord, entriesStart + pos, sizeof(firstWord));
        if (firstWord == 0) {
            break; /* End-of-xattr sentinel */
        }
        if (pos + sizeof(Ext4XattrEntry) > entriesMaxLen) {
            break;
        }
        Ext4XattrEntry ent{};
        std::memcpy(&ent, entriesStart + pos, sizeof(ent));
        const size_t nameOffset = pos + sizeof(Ext4XattrEntry);
        if (nameOffset + ent.e_name_len > entriesMaxLen) {
            break;
        }

        if (ent.e_name_index == targetIndex &&
            ent.e_name_len == targetNameLen &&
            (targetNameLen == 0 ||
             std::memcmp(entriesStart + nameOffset, targetName, targetNameLen) == 0)) {
            if (ent.e_value_inum == 0 &&
                static_cast<size_t>(ent.e_value_offs) + ent.e_value_size <= valueRegionLen) {
                outValue.assign(valueBase + ent.e_value_offs,
                                valueBase + ent.e_value_offs + ent.e_value_size);
                return true;
            }
        }

        const size_t entryTotal = (sizeof(Ext4XattrEntry) + ent.e_name_len + 3U) & ~size_t(3U);
        if (entryTotal == 0) {
            break;
        }
        pos += entryTotal;
    }
    return false;
}

bool tryParseGptWithSectorSize(CTskImgInfoParent &img,
                               uint32_t secSize,
                               std::vector<SPartitionRecord> &outPartitions)
{
    if (img.size() < static_cast<uint64_t>(secSize) * 2ULL) {
        return false;
    }
    std::vector<uint8_t> hdrBuf(secSize, 0);
    if (img.read(secSize, hdrBuf.data(), secSize, false) != static_cast<int64_t>(secSize)) {
        return false;
    }

    GptHeaderDisk hdr{};
    std::memcpy(&hdr, hdrBuf.data(), sizeof(hdr));
    if (hdr.signature != GPT_HEADER_SIGNATURE ||
        hdr.sizeof_partition_entry < sizeof(GptEntryDisk) ||
        hdr.sizeof_partition_entry > 4096U ||
        hdr.num_partition_entries == 0) {
        return false;
    }

    const uint32_t maxEntries = std::min<uint32_t>(hdr.num_partition_entries, 512U);
    const uint64_t tableOffset = hdr.partition_entry_lba * static_cast<uint64_t>(secSize);
    const size_t tableBytes = static_cast<size_t>(maxEntries) * hdr.sizeof_partition_entry;
    if (tableOffset + tableBytes > img.size()) {
        return false;
    }

    std::vector<uint8_t> tableBuf(tableBytes, 0);
    if (img.read(tableOffset, tableBuf.data(), tableBytes, false) != static_cast<int64_t>(tableBytes)) {
        return false;
    }

    outPartitions.clear();
    for (uint32_t i = 0; i < maxEntries; ++i) {
        const uint8_t *rawEnt = tableBuf.data() + static_cast<size_t>(i) * hdr.sizeof_partition_entry;
        GptEntryDisk ent{};
        std::memcpy(&ent, rawEnt, sizeof(ent));
        if (isAllZero16(ent.type_guid) || ent.ending_lba < ent.starting_lba) {
            continue;
        }

        SPartitionRecord rec;
        rec.index = i;
        rec.name = decodeUtf16LeName(ent.partition_name, 36);
        rec.typeGuid = QByteArray(reinterpret_cast<const char *>(ent.type_guid), 16);
        rec.uniqueGuid = QByteArray(reinterpret_cast<const char *>(ent.unique_guid), 16);
        rec.startLba = ent.starting_lba;
        rec.sectorCount = (ent.ending_lba - ent.starting_lba) + 1ULL;
        rec.sectorSize = secSize;
        rec.byteOffset = rec.startLba * static_cast<uint64_t>(secSize);
        rec.byteLength = rec.sectorCount * static_cast<uint64_t>(secSize);
        outPartitions.push_back(std::move(rec));
    }
    return !outPartitions.empty();
}

} // namespace

bool parsePartitionTable(CTskImgInfoParent &img,
                         std::vector<SPartitionRecord> &outPartitions,
                         uint32_t *outDetectedSectorSize)
{
    outPartitions.clear();
    if (!img.isOpen() || img.size() < 512ULL) {
        return false;
    }

    const uint32_t preferred = (img.sectorSize() == 4096U) ? 4096U : 512U;
    const uint32_t alternate = (preferred == 512U) ? 4096U : 512U;

    if (tryParseGptWithSectorSize(img, preferred, outPartitions)) {
        if (outDetectedSectorSize != nullptr) {
            *outDetectedSectorSize = preferred;
        }
        return true;
    }
    if (tryParseGptWithSectorSize(img, alternate, outPartitions)) {
        if (outDetectedSectorSize != nullptr) {
            *outDetectedSectorSize = alternate;
        }
        return true;
    }

    /* Fallback: DOS MBR (`0x55, 0xAA` at +0x1FE) */
    uint8_t mbr[512]{};
    if (img.read(0, mbr, sizeof(mbr), false) != 512) {
        return false;
    }
    if (mbr[510] != 0x55U || mbr[511] != 0xAAU) {
        return false;
    }

    /* Guard against mistaking an F2FS/Ext4 boot sector for MBR */
    for (uint32_t i = 0; i < 4; ++i) {
        DosMbrPartition p{};
        std::memcpy(&p, mbr + 0x1BE + i * sizeof(DosMbrPartition), sizeof(p));
        if (p.part_type == 0 || p.part_type == 0xEEU || p.lba_start == 0 || p.sector_count == 0) {
            continue;
        }
        const uint64_t byteOff = static_cast<uint64_t>(p.lba_start) * 512ULL;
        const uint64_t byteLen = static_cast<uint64_t>(p.sector_count) * 512ULL;
        if (byteOff + byteLen > img.size()) {
            continue;
        }
        SPartitionRecord rec;
        rec.index = i;
        rec.name = QString::fromLatin1("mbr_part_%1").arg(static_cast<int64_t>(i));
        rec.startLba = p.lba_start;
        rec.sectorCount = p.sector_count;
        rec.sectorSize = 512U;
        rec.byteOffset = byteOff;
        rec.byteLength = byteLen;
        outPartitions.push_back(std::move(rec));
    }

    if (!outPartitions.empty() && outDetectedSectorSize != nullptr) {
        *outDetectedSectorSize = 512U;
    }
    return !outPartitions.empty();
}

/* ============================================================================
 * CExt4Volume Implementation
 * ============================================================================ */
CExt4Volume::CExt4Volume(std::shared_ptr<CTskImgInfoParent> img, uint64_t partitionByteOffset)
    : m_img(std::move(img)),
      m_partitionOffset(partitionByteOffset)
{}

bool CExt4Volume::open()
{
    m_open = false;
    if (!m_img || !m_img->isOpen()) {
        return false;
    }
    if (m_partitionOffset + 0x400ULL + sizeof(Ext4SuperBlock) > m_img->size()) {
        return false;
    }

    const int64_t got = m_img->read(m_partitionOffset + 0x400ULL, &m_sb, sizeof(m_sb), true);
    if (got != static_cast<int64_t>(sizeof(m_sb))) {
        return false;
    }

    if (m_sb.s_magic != EXT4_SUPER_MAGIC ||
        m_sb.s_log_block_size > 6U ||
        m_sb.s_inodes_per_group == 0U ||
        m_sb.s_inodes_count == 0U) {
        return false;
    }

    m_blockSize = 1024U << m_sb.s_log_block_size;
    m_inodeSize = (m_sb.s_rev_level == 0U) ? 128U : m_sb.s_inode_size;
    if (m_inodeSize < 128U || m_inodeSize > m_blockSize) {
        return false;
    }

    if ((m_sb.s_feature_incompat & EXT4_FEATURE_INCOMPAT_64BIT) != 0 && m_sb.s_desc_size >= 64U) {
        m_descSize = m_sb.s_desc_size;
    } else {
        m_descSize = (m_sb.s_desc_size >= 32U) ? m_sb.s_desc_size : 32U;
    }

    m_gdtByteOffset = (m_blockSize == 1024U) ? 2048ULL : static_cast<uint64_t>(m_blockSize);
    m_open = true;
    return true;
}

QByteArray CExt4Volume::volumeUuid() const
{
    return QByteArray(reinterpret_cast<const char *>(m_sb.s_uuid), 16);
}

QString CExt4Volume::volumeName() const
{
    size_t len = 0;
    while (len < sizeof(m_sb.s_volume_name) && m_sb.s_volume_name[len] != '\0') {
        ++len;
    }
    return QString::fromUtf8(m_sb.s_volume_name, static_cast<int>(len));
}

bool CExt4Volume::readFsBlock(uint64_t blockNr, void *outBuf) const
{
    if (!m_open || outBuf == nullptr) {
        return false;
    }
    const uint64_t byteOff = m_partitionOffset + blockNr * static_cast<uint64_t>(m_blockSize);
    if (byteOff + m_blockSize > m_img->size()) {
        return false;
    }
    return m_img->read(byteOff, outBuf, m_blockSize, true) == static_cast<int64_t>(m_blockSize);
}

bool CExt4Volume::readGroupDescriptor(uint32_t groupIdx, Ext4GroupDesc64 &outDesc) const
{
    std::memset(&outDesc, 0, sizeof(outDesc));
    if (!m_open) {
        return false;
    }
    const uint64_t off = m_partitionOffset + m_gdtByteOffset +
                         static_cast<uint64_t>(groupIdx) * static_cast<uint64_t>(m_descSize);
    const size_t toRead = std::min<size_t>(m_descSize, sizeof(Ext4GroupDesc64));
    if (off + toRead > m_img->size()) {
        return false;
    }
    return m_img->read(off, &outDesc, toRead, true) == static_cast<int64_t>(toRead);
}

bool CExt4Volume::readInode(uint32_t ino, SExt4ParsedInode &outInode) const
{
    if (!m_open || ino == 0 || ino > m_sb.s_inodes_count) {
        return false;
    }

    const uint32_t groupIdx = (ino - 1U) / m_sb.s_inodes_per_group;
    const uint32_t indexInGroup = (ino - 1U) % m_sb.s_inodes_per_group;

    Ext4GroupDesc64 gd{};
    if (!readGroupDescriptor(groupIdx, gd)) {
        return false;
    }

    uint64_t inodeTableBlk = gd.bg_inode_table_lo;
    if ((m_sb.s_feature_incompat & EXT4_FEATURE_INCOMPAT_64BIT) != 0 && m_descSize >= 64U) {
        inodeTableBlk |= (static_cast<uint64_t>(gd.bg_inode_table_hi) << 32);
    }
    if (inodeTableBlk == 0) {
        return false;
    }

    const uint64_t inodeByteOff =
        m_partitionOffset +
        inodeTableBlk * static_cast<uint64_t>(m_blockSize) +
        static_cast<uint64_t>(indexInGroup) * static_cast<uint64_t>(m_inodeSize);
    if (inodeByteOff + m_inodeSize > m_img->size()) {
        return false;
    }

    outInode.ino = ino;
    outInode.rawBytes.assign(m_inodeSize, 0);
    if (m_img->read(inodeByteOff, outInode.rawBytes.data(), m_inodeSize, true) !=
        static_cast<int64_t>(m_inodeSize)) {
        return false;
    }

    std::memset(&outInode.disk, 0, sizeof(outInode.disk));
    std::memcpy(&outInode.disk,
                outInode.rawBytes.data(),
                std::min<size_t>(sizeof(outInode.disk), outInode.rawBytes.size()));

    outInode.entryType = modeToFsEntryType(outInode.disk.i_mode);
    outInode.fileSize = static_cast<uint64_t>(outInode.disk.i_size_lo);
    if (outInode.entryType == EFsEntryType::RegularFile ||
        outInode.entryType == EFsEntryType::Directory) {
        outInode.fileSize |= (static_cast<uint64_t>(outInode.disk.i_size_high) << 32);
    }

    outInode.uid = static_cast<uint32_t>(outInode.disk.i_uid) |
                   (static_cast<uint32_t>(outInode.disk.i_uid_high) << 16);
    outInode.gid = static_cast<uint32_t>(outInode.disk.i_gid) |
                   (static_cast<uint32_t>(outInode.disk.i_gid_high) << 16);
    outInode.isEncrypted = (outInode.disk.i_flags & EXT4_ENCRYPT_FL) != 0;
    outInode.isInlineData = (outInode.disk.i_flags & EXT4_INLINE_DATA_FL) != 0;
    outInode.usesExtents = (outInode.disk.i_flags & EXT4_EXTENTS_FL) != 0;
    return true;
}

bool CExt4Volume::resolveExtentTree(const uint8_t *ehBytes,
                                    size_t maxBytes,
                                    uint64_t logicalBlock,
                                    uint64_t &outPhysicalBlock,
                                    bool &outIsSparse) const
{
    outPhysicalBlock = 0;
    outIsSparse = false;
    if (ehBytes == nullptr || maxBytes < sizeof(Ext4ExtentHeader)) {
        return false;
    }

    Ext4ExtentHeader eh{};
    std::memcpy(&eh, ehBytes, sizeof(eh));
    if (eh.eh_magic != EXT4_EXTENT_MAGIC || eh.eh_depth > 6U) {
        return false;
    }

    const size_t availEntries = (maxBytes - sizeof(Ext4ExtentHeader)) / 12U;
    const uint16_t count = static_cast<uint16_t>(std::min<size_t>(eh.eh_entries, availEntries));

    if (eh.eh_depth == 0) {
        for (uint16_t i = 0; i < count; ++i) {
            Ext4Extent ext{};
            std::memcpy(&ext, ehBytes + sizeof(Ext4ExtentHeader) + i * sizeof(Ext4Extent), sizeof(ext));
            const bool unwritten = (ext.ee_len > 0x8000U);
            const uint32_t len = unwritten ? (ext.ee_len - 0x8000U) : ext.ee_len;
            if (len == 0) {
                continue;
            }
            if (logicalBlock >= ext.ee_block && logicalBlock < static_cast<uint64_t>(ext.ee_block) + len) {
                if (unwritten) {
                    outIsSparse = true;
                    outPhysicalBlock = 0;
                } else {
                    const uint64_t startBlk =
                        (static_cast<uint64_t>(ext.ee_start_hi) << 32) | ext.ee_start_lo;
                    outPhysicalBlock = startBlk + (logicalBlock - ext.ee_block);
                }
                return true;
            }
        }
        /* Logical block lies in an unallocated hole */
        outIsSparse = true;
        outPhysicalBlock = 0;
        return true;
    }

    /* Internal index node: pick last index entry with ei_block <= logicalBlock */
    int32_t chosen = -1;
    Ext4ExtentIdx chosenIdx{};
    for (uint16_t i = 0; i < count; ++i) {
        Ext4ExtentIdx idx{};
        std::memcpy(&idx, ehBytes + sizeof(Ext4ExtentHeader) + i * sizeof(Ext4ExtentIdx), sizeof(idx));
        if (logicalBlock >= idx.ei_block) {
            chosen = static_cast<int32_t>(i);
            chosenIdx = idx;
        } else {
            break;
        }
    }

    if (chosen < 0) {
        outIsSparse = true;
        outPhysicalBlock = 0;
        return true;
    }

    const uint64_t leafBlk =
        (static_cast<uint64_t>(chosenIdx.ei_leaf_hi) << 32) | chosenIdx.ei_leaf_lo;
    std::vector<uint8_t> childBuf(m_blockSize, 0);
    if (!readFsBlock(leafBlk, childBuf.data())) {
        return false;
    }
    /* Guard against cyclic/corrupt extent trees: child eh_depth MUST strictly decrease */
    if (childBuf.size() < sizeof(Ext4ExtentHeader)) {
        return false;
    }
    Ext4ExtentHeader childEh{};
    std::memcpy(&childEh, childBuf.data(), sizeof(childEh));
    if (childEh.eh_magic != EXT4_EXTENT_MAGIC || childEh.eh_depth >= eh.eh_depth) {
        return false;
    }
    return resolveExtentTree(childBuf.data(), childBuf.size(), logicalBlock, outPhysicalBlock, outIsSparse);
}

bool CExt4Volume::resolveIndirectBlockMap(const SExt4ParsedInode &inode,
                                          uint64_t logicalBlock,
                                          uint64_t &outPhysicalBlock) const
{
    outPhysicalBlock = 0;
    const uint64_t ptrsPerBlk = m_blockSize / sizeof(uint32_t);
    if (ptrsPerBlk == 0) {
        return false;
    }

    if (logicalBlock < 12ULL) {
        outPhysicalBlock = inode.disk.i_block[logicalBlock];
        return true;
    }
    uint64_t rel = logicalBlock - 12ULL;

    auto readPtrAt = [this](uint64_t tableBlk, uint64_t index, uint32_t &outVal) -> bool {
        if (tableBlk == 0) {
            outVal = 0;
            return true;
        }
        std::vector<uint8_t> buf(m_blockSize, 0);
        if (!readFsBlock(tableBlk, buf.data())) {
            return false;
        }
        std::memcpy(&outVal, buf.data() + index * sizeof(uint32_t), sizeof(uint32_t));
        return true;
    };

    if (rel < ptrsPerBlk) {
        uint32_t p = 0;
        if (!readPtrAt(inode.disk.i_block[12], rel, p)) {
            return false;
        }
        outPhysicalBlock = p;
        return true;
    }
    rel -= ptrsPerBlk;

    const uint64_t dblSpan = ptrsPerBlk * ptrsPerBlk;
    if (rel < dblSpan) {
        uint32_t l1 = 0;
        uint32_t l2 = 0;
        if (!readPtrAt(inode.disk.i_block[13], rel / ptrsPerBlk, l1) ||
            !readPtrAt(l1, rel % ptrsPerBlk, l2)) {
            return false;
        }
        outPhysicalBlock = l2;
        return true;
    }
    rel -= dblSpan;

    const uint64_t triSpan = dblSpan * ptrsPerBlk;
    if (rel < triSpan) {
        uint32_t l1 = 0;
        uint32_t l2 = 0;
        uint32_t l3 = 0;
        if (!readPtrAt(inode.disk.i_block[14], rel / dblSpan, l1) ||
            !readPtrAt(l1, (rel % dblSpan) / ptrsPerBlk, l2) ||
            !readPtrAt(l2, rel % ptrsPerBlk, l3)) {
            return false;
        }
        outPhysicalBlock = l3;
        return true;
    }
    return false;
}

bool CExt4Volume::mapLogicalBlock(const SExt4ParsedInode &inode,
                                  uint64_t logicalBlock,
                                  uint64_t &outPhysicalBlock,
                                  bool &outIsSparse) const
{
    outPhysicalBlock = 0;
    outIsSparse = false;
    if (inode.usesExtents) {
        return resolveExtentTree(reinterpret_cast<const uint8_t *>(inode.disk.i_block),
                                 sizeof(inode.disk.i_block),
                                 logicalBlock,
                                 outPhysicalBlock,
                                 outIsSparse);
    }
    if (!resolveIndirectBlockMap(inode, logicalBlock, outPhysicalBlock)) {
        return false;
    }
    outIsSparse = (outPhysicalBlock == 0);
    return true;
}

bool CExt4Volume::readInlineData(const SExt4ParsedInode &inode,
                                 std::vector<uint8_t> &outData) const
{
    outData.clear();
    const size_t targetSize = static_cast<size_t>(std::min<uint64_t>(inode.fileSize, m_blockSize));
    const uint8_t *iblockBytes = reinterpret_cast<const uint8_t *>(inode.disk.i_block);
    const size_t firstPart = std::min<size_t>(targetSize, sizeof(inode.disk.i_block));
    outData.insert(outData.end(), iblockBytes, iblockBytes + firstPart);

    if (targetSize > sizeof(inode.disk.i_block)) {
        std::vector<uint8_t> extra;
        if (readXattr(inode, EXT4_XATTR_INDEX_SYSTEM, "data", extra) && !extra.empty()) {
            const size_t need = targetSize - outData.size();
            const size_t take = std::min<size_t>(need, extra.size());
            outData.insert(outData.end(), extra.begin(), extra.begin() + take);
        }
    }
    if (outData.size() < targetSize) {
        outData.resize(targetSize, 0);
    }
    return true;
}

bool CExt4Volume::readInodeLogicalBlock(const SExt4ParsedInode &inode,
                                        uint64_t logicalBlock,
                                        std::vector<uint8_t> &outBlockBytes) const
{
    outBlockBytes.assign(m_blockSize, 0);

    if (inode.isInlineData) {
        if (logicalBlock != 0) {
            return false;
        }
        std::vector<uint8_t> inlineBytes;
        if (!readInlineData(inode, inlineBytes)) {
            return false;
        }
        std::memcpy(outBlockBytes.data(),
                    inlineBytes.data(),
                    std::min<size_t>(inlineBytes.size(), outBlockBytes.size()));
        return true;
    }

    /* Fast symlink stored inline inside i_block[15] (60 bytes) when i_blocks_lo == 0 */
    if (inode.entryType == EFsEntryType::Symlink &&
        inode.disk.i_blocks_lo == 0 &&
        inode.fileSize <= sizeof(inode.disk.i_block)) {
        if (logicalBlock != 0) {
            return false;
        }
        std::memcpy(outBlockBytes.data(),
                    inode.disk.i_block,
                    static_cast<size_t>(inode.fileSize));
        return true;
    }

    uint64_t physBlk = 0;
    bool isSparse = false;
    if (!mapLogicalBlock(inode, logicalBlock, physBlk, isSparse)) {
        return false;
    }
    if (isSparse || physBlk == 0) {
        return true; /* Zero-filled sparse block */
    }
    return readFsBlock(physBlk, outBlockBytes.data());
}

bool CExt4Volume::readXattr(const SExt4ParsedInode &inode,
                            uint8_t nameIndex,
                            const char *attrName,
                            std::vector<uint8_t> &outValue) const
{
    outValue.clear();

    /* 1. Probe inline xattr region inside extra inode space (`128 + i_extra_isize`) */
    if (inode.rawBytes.size() > 132U) {
        const uint16_t extraIsize = inode.disk.i_extra_isize;
        const size_t inlineOff = 128U + extraIsize;
        if (inlineOff + 4U <= inode.rawBytes.size()) {
            uint32_t magic = 0;
            std::memcpy(&magic, inode.rawBytes.data() + inlineOff, sizeof(magic));
            if (magic == EXT4_XATTR_MAGIC) {
                const uint8_t *entriesStart = inode.rawBytes.data() + inlineOff + 4U;
                const size_t regionLen = inode.rawBytes.size() - (inlineOff + 4U);
                if (scanExt4XattrEntries(entriesStart, regionLen,
                                         entriesStart, regionLen,
                                         nameIndex, attrName, outValue)) {
                    return true;
                }
            }
        }
    }

    /* 2. Probe external xattr block (`i_file_acl_lo` / `i_file_acl_high`) */
    uint64_t aclBlk = inode.disk.i_file_acl_lo;
    if ((m_sb.s_feature_incompat & EXT4_FEATURE_INCOMPAT_64BIT) != 0) {
        aclBlk |= (static_cast<uint64_t>(inode.disk.i_file_acl_high) << 32);
    }
    if (aclBlk != 0) {
        std::vector<uint8_t> blk(m_blockSize, 0);
        if (readFsBlock(aclBlk, blk.data()) && blk.size() > 32U) {
            uint32_t magic = 0;
            std::memcpy(&magic, blk.data(), sizeof(magic));
            if (magic == EXT4_XATTR_MAGIC) {
                if (scanExt4XattrEntries(blk.data() + 32U, blk.size() - 32U,
                                         blk.data(), blk.size(),
                                         nameIndex, attrName, outValue)) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool CExt4Volume::readFscryptContext(const SExt4ParsedInode &inode,
                                     std::vector<uint8_t> &outCtx) const
{
    return readXattr(inode, EXT4_XATTR_INDEX_ENCRYPTION, "c", outCtx);
}

bool CExt4Volume::readDirectoryRaw(const SExt4ParsedInode &dirInode,
                                   std::vector<SExt4RawDirEntry> &outEntries) const
{
    outEntries.clear();
    if (dirInode.entryType != EFsEntryType::Directory) {
        return false;
    }

    auto parseLinearSpan = [&outEntries](const uint8_t *span, size_t spanLen) {
        size_t pos = 0;
        while (pos + sizeof(Ext4DirEntry2) <= spanLen) {
            Ext4DirEntry2 de{};
            std::memcpy(&de, span + pos, sizeof(de));
            if (de.rec_len < sizeof(Ext4DirEntry2) || pos + de.rec_len > spanLen) {
                break;
            }
            if (de.inode != 0 && de.name_len > 0 && pos + sizeof(Ext4DirEntry2) + de.name_len <= spanLen) {
                const char *namePtr = reinterpret_cast<const char *>(span + pos + sizeof(Ext4DirEntry2));
                const bool isDot = (de.name_len == 1 && namePtr[0] == '.');
                const bool isDotDot = (de.name_len == 2 && namePtr[0] == '.' && namePtr[1] == '.');
                if (!isDot && !isDotDot) {
                    SExt4RawDirEntry rec;
                    rec.inode = de.inode;
                    rec.fileType = de.file_type;
                    rec.rawName = QByteArray(namePtr, static_cast<int>(de.name_len));
                    outEntries.push_back(std::move(rec));
                }
            }
            pos += de.rec_len;
        }
    };

    if (dirInode.isInlineData) {
        std::vector<uint8_t> inlineDir;
        if (!readInlineData(dirInode, inlineDir)) {
            return false;
        }
        /* Ext4 inline directory format: first 4 bytes = parent inode, followed by dir_entry_2 records */
        if (inlineDir.size() > 4U) {
            parseLinearSpan(inlineDir.data() + 4U, inlineDir.size() - 4U);
        }
        return true;
    }

    const uint64_t totalBlocks = (dirInode.fileSize + m_blockSize - 1ULL) / m_blockSize;
    std::vector<uint8_t> blk;
    for (uint64_t lblk = 0; lblk < totalBlocks; ++lblk) {
        if (!readInodeLogicalBlock(dirInode, lblk, blk)) {
            break;
        }
        const uint64_t rem = dirInode.fileSize - lblk * m_blockSize;
        const size_t validLen = static_cast<size_t>(std::min<uint64_t>(rem, blk.size()));
        parseLinearSpan(blk.data(), validLen);
    }
    return true;
}

} // namespace tsk_min
} // namespace filesystem_library
