/*
 * fs/tsk_physical.cpp
 * Reconstructed C++17 implementation of `filesystem_library::CTskPhysicalImage` —
 * physical disk & partition discovery engine supporting GPT (512B/4096B sector),
 * DOS MBR, raw single-partition Ext4/F2FS/Boot/CPIO images, Android Dynamic
 * Partitions (`super` liblp `0x616C4467` / `0x414C5030` -> `CTskImgInfoDm`),
 * Android `CRYPTO_FOOTER` (`0xD0B5B1C4`) detection, FDE `CTskImgInfoFde` attachment,
 * and shared fscrypt keyring propagation.
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\tsk_physical.cpp
 * Carved VA Ledger (100% of `0x1403f40c0..0x140404e70` accounted for):
 *   - 0x1403f40c0..0x1403f65d0 : Folded STL unordered_map / partition map & dtor helpers
 *   - 0x1403f65e0 (FUN_1403f65e0): CTskPhysicalImage::addUfsKeyTable
 *   - 0x1403f6630 (FUN_1403f6630): CTskPhysicalImage::addFbeMasterKey
 *   - 0x1403f6690 (FUN_1403f6690): CTskPhysicalImage::probeCryptoFooter (`0xD0B5B1C4` `"CRYPTO_FOOTER"`)
 *   - 0x1403f6950..0x1403f6a20   : Partition record constructors
 *   - 0x1403f6af0 (FUN_1403f6af0): CTskPhysicalImage::openFile (`"Empty path to physical image."`)
 *   - 0x1403f6e10..0x1403f7180   : `EMMC_BOOT` header skip & image reopen helpers
 *   - 0x1403f72e0 (FUN_1403f72e0): CTskPhysicalImage::loadPartitions (`"Failed to get image info."`,
 *                                  `"Cannot reopen physical with 4096 sector size"`,
 *                                  `"Failed to load any partition."`)
 *   - 0x1403f7a10 (FUN_1403f7a10): CTskPhysicalImage::tryMountPartition (`"EROFS not implemented"`)
 *   - 0x1403f91a0 (FUN_1403f91a0): GPT userdata & footer association
 *   - 0x1403fa160 (FUN_1403fa160): CTskPhysicalImage::parseSuperDynamicPartitions
 *                                  (`"Super partition processing was made for version 10.2"`)
 *   - 0x1403fb050..0x1403fbf70   : `"Single Partition"` fallback & volume normalizers
 *   - 0x1403fc0d0..0x140400580   : Boot/ramdisk discovery & A/B slot (`_a`) mount-point mappers
 *   - 0x140400590 (FUN_140400590): CTskPhysicalImage::parseFstabContent
 *   - 0x140401180..0x1404017a0   : `init.rc` & `build.prop` property extractors
 *   - 0x140401a30..0x140404e40   : Folded STL regex / map / string helpers & Spreadtrum/feature-phone probe
 */
#include "qunlocking/fs/physical_image_source.h"

#include <algorithm>
#include <cstring>

namespace filesystem_library {

namespace {

constexpr uint32_t EROFS_SUPER_MAGIC_V1 = 0xE0F5E1E2U;

#pragma pack(push, 1)
struct LpMetadataGeometryDisk {
    uint32_t magic;                     /* 0x616C4467 */
    uint32_t struct_size;
    uint8_t  checksum[32];
    uint32_t metadata_max_size;
    uint32_t metadata_slot_count;
    uint32_t logical_block_size;
};

struct LpMetadataTableDescriptor {
    uint32_t offset;
    uint32_t num_entries;
    uint32_t entry_size;
};

struct LpMetadataHeaderDisk {
    uint32_t                  magic;    /* 0x414C5030 */
    uint16_t                  major_version; /* 10 */
    uint16_t                  minor_version; /* 0..2 */
    uint32_t                  header_size;
    uint8_t                   header_checksum[32];
    uint32_t                  tables_size;
    uint8_t                   tables_checksum[32];
    LpMetadataTableDescriptor partitions;
    LpMetadataTableDescriptor extents;
    LpMetadataTableDescriptor groups;
    LpMetadataTableDescriptor block_devices;
};

struct LpMetadataPartitionDisk {
    char     name[36];
    uint32_t attributes;
    uint32_t first_extent_index;
    uint32_t num_extents;
    uint32_t group_index;
}; /* sizeof == 52 */

struct LpMetadataExtentDisk {
    uint64_t num_sectors;               /* in 512-byte sectors */
    uint32_t target_type;               /* 0 == LP_TARGET_TYPE_LINEAR */
    uint64_t target_data;               /* physical sector offset (512B units) */
    uint32_t target_source;             /* index into block_devices */
}; /* sizeof == 24 */

struct LpMetadataBlockDeviceDisk {
    uint64_t first_logical_sector;
    uint32_t alignment;
    uint32_t alignment_offset;
    uint64_t size;
    char     partition_name[36];
    uint32_t flags;
}; /* sizeof == 64 */
#pragma pack(pop)

QString inferDefaultMountPoint(const QString &partName)
{
    const QString lower = fs_str::toLower(partName);
    if (lower == QString::fromLatin1("userdata") ||
        lower == QString::fromLatin1("data") ||
        lower == QString::fromLatin1("datafs") ||
        lower == QString::fromLatin1("ums")) {
        return QString::fromLatin1("/data");
    }
    if (lower == QString::fromLatin1("system") ||
        lower == QString::fromLatin1("system_a") ||
        lower == QString::fromLatin1("factoryfs")) {
        return QString::fromLatin1("/system");
    }
    if (lower == QString::fromLatin1("vendor") ||
        lower == QString::fromLatin1("vendor_a")) {
        return QString::fromLatin1("/vendor");
    }
    if (lower == QString::fromLatin1("product") ||
        lower == QString::fromLatin1("product_a")) {
        return QString::fromLatin1("/product");
    }
    if (lower == QString::fromLatin1("metadata") ||
        lower == QString::fromLatin1("metadata_a")) {
        return QString::fromLatin1("/metadata");
    }
    if (lower == QString::fromLatin1("boot") ||
        lower == QString::fromLatin1("boot_a") ||
        lower == QString::fromLatin1("recovery")) {
        return QString::fromLatin1("/boot");
    }
    return QString::fromLatin1("/");
}

} // namespace

CTskPhysicalImage::CTskPhysicalImage()
    : m_keyring(std::make_shared<CFscryptKeyring>())
{}

CTskPhysicalImage::~CTskPhysicalImage()
{
    close();
}

void CTskPhysicalImage::close()
{
    m_partitions.clear();
    if (m_baseImage) {
        m_baseImage->close();
        m_baseImage.reset();
    }
}

/* [VA: 0x1403f6af0 | MOBILeditForensic.exe.c:646781 | FUN_1403f6af0] */
bool CTskPhysicalImage::openFile(const QString &imagePath, uint32_t preferredSectorSize)
{
    close();
    if (imagePath.isEmpty()) {
        qWarning() << "Empty path to physical image.";
        return false;
    }
    auto fileStream = std::make_shared<CFileDataStream>(imagePath);
    if (!fileStream->isOpen()) {
        qWarning() << "Failed to get image info.";
        return false;
    }
    return openStream(fileStream, imagePath, preferredSectorSize);
}

bool CTskPhysicalImage::openStream(std::shared_ptr<IDataStream> stream,
                                   const QString &virtualName,
                                   uint32_t preferredSectorSize)
{
    close();
    if (!stream || !stream->isOpen() || stream->size() == 0) {
        qWarning() << "Failed to get image info.";
        return false;
    }

    m_imagePath = virtualName;
    m_sectorSize = (preferredSectorSize != 0) ? preferredSectorSize : 512U;

    /* [VA: 0x1403f7180 | MOBILeditForensic.exe.c:647065 | FUN_1403f7180]
     * Skip optional MediaTek `"EMMC_BOOT"` dump header if present at byte 0 */
    uint8_t headProbe[16]{};
    uint64_t baseSkip = 0;
    if (stream->readAt(0, headProbe, sizeof(headProbe)) >= 9 &&
        std::memcmp(headProbe, "EMMC_BOOT", 9) == 0 &&
        stream->size() > 0x800ULL) {
        baseSkip = 0x800ULL;
    }

    auto rawBase = std::make_shared<CTskImgInfoBase>(std::move(stream), m_sectorSize);
    if (baseSkip > 0) {
        m_baseImage = std::make_shared<CTskImgInfo>(
            rawBase, baseSkip, rawBase->size() - baseSkip, m_sectorSize);
    } else {
        m_baseImage = rawBase;
    }

    return loadPartitions();
}

/* [VA: 0x1403f6690 | MOBILeditForensic.exe.c:646572 | FUN_1403f6690] */
void CTskPhysicalImage::probeCryptoFooter(std::shared_ptr<CTskImgInfoParent> view,
                                          uint64_t footerByteOffset,
                                          SVolumePartition &part)
{
    if (!view || !view->isOpen() || footerByteOffset + 4ULL > view->size()) {
        return;
    }
    uint32_t magic = 0;
    if (view->read(footerByteOffset, &magic, sizeof(magic), false) == 4 &&
        magic == ANDROID_CRYPTFS_FOOTER_MAGIC) {
        part.hasCryptoFooter = true;
        part.cryptoFooterOffset = footerByteOffset;
    }
}

/* [VA: 0x1403f7a10 | MOBILeditForensic.exe.c:647487 | FUN_1403f7a10] */
bool CTskPhysicalImage::tryMountPartition(SVolumePartition &part)
{
    if (!part.imageView || !part.imageView->isOpen()) {
        return false;
    }

    /* Probe EROFS superblock magic at +0x400 so we emit the exact diagnostic */
    if (part.imageView->size() >= 0x404ULL) {
        uint32_t sbMagic = 0;
        if (part.imageView->read(0x400ULL, &sbMagic, sizeof(sbMagic), true) == 4 &&
            sbMagic == EROFS_SUPER_MAGIC_V1) {
            qWarning() << "EROFS not implemented";
            part.fsType = QString::fromLatin1("erofs");
            return false;
        }
    }

    auto encFs = std::make_shared<CEncryptedFilesystem>(part.imageView, 0ULL, m_keyring);
    if (encFs->mount()) {
        part.filesystem = encFs;
        part.fsType = encFs->fsTypeName();
        return true;
    }

    part.fsType = QString::fromLatin1("raw");
    return false;
}

/* [VA: 0x1403fa160 | MOBILeditForensic.exe.c:649067 | FUN_1403fa160] */
bool CTskPhysicalImage::parseSuperDynamicPartitions(const SVolumePartition &superPart)
{
    if (!superPart.imageView || superPart.imageView->size() < 0x3000ULL) {
        return false;
    }

    LpMetadataGeometryDisk geom{};
    if (superPart.imageView->read(0x1000ULL, &geom, sizeof(geom), false) != sizeof(geom) ||
        geom.magic != LP_METADATA_GEOMETRY_MAGIC) {
        return false;
    }

    const uint64_t hdrOffset = 0x3000ULL;
    LpMetadataHeaderDisk hdr{};
    if (superPart.imageView->read(hdrOffset, &hdr, sizeof(hdr), false) != sizeof(hdr) ||
        hdr.magic != LP_METADATA_HEADER_MAGIC ||
        hdr.major_version != 10U) {
        return false;
    }
    if (hdr.minor_version > 2U) {
        qWarning() << "Super partition processing was made for version 10.2";
    }

    const uint64_t tablesBase = hdrOffset + hdr.header_size;
    if (hdr.tables_size > (64U * 1024U * 1024U) ||
        tablesBase < hdrOffset ||
        tablesBase + hdr.tables_size < tablesBase ||
        tablesBase + hdr.tables_size > superPart.imageView->size()) {
        return false;
    }

    std::vector<uint8_t> tables(hdr.tables_size, 0);
    if (superPart.imageView->read(tablesBase, tables.data(), tables.size(), false) !=
        static_cast<int64_t>(tables.size())) {
        return false;
    }

    uint64_t firstLogicalSector = 0;
    if (hdr.block_devices.num_entries > 0 &&
        hdr.block_devices.entry_size >= sizeof(LpMetadataBlockDeviceDisk) &&
        hdr.block_devices.offset + sizeof(LpMetadataBlockDeviceDisk) <= tables.size()) {
        LpMetadataBlockDeviceDisk bdev{};
        std::memcpy(&bdev, tables.data() + hdr.block_devices.offset, sizeof(bdev));
        firstLogicalSector = bdev.first_logical_sector;
        (void)firstLogicalSector;
    }

    bool addedAny = false;
    for (uint32_t i = 0; i < hdr.partitions.num_entries; ++i) {
        const size_t pOff = hdr.partitions.offset +
                            static_cast<size_t>(i) * hdr.partitions.entry_size;
        if (pOff + sizeof(LpMetadataPartitionDisk) > tables.size()) {
            break;
        }
        LpMetadataPartitionDisk lp{};
        std::memcpy(&lp, tables.data() + pOff, sizeof(lp));
        if (lp.num_extents == 0) {
            continue;
        }

        size_t nameLen = 0;
        while (nameLen < sizeof(lp.name) && lp.name[nameLen] != '\0') {
            ++nameLen;
        }
        const QString lpName = QString::fromUtf8(lp.name, static_cast<int>(nameLen));
        if (lpName.isEmpty()) {
            continue;
        }

        std::vector<SDmLinearExtent> dmExtents;
        uint64_t logicalCursor = 0;
        for (uint32_t e = 0; e < lp.num_extents; ++e) {
            if (e > UINT32_MAX - lp.first_extent_index) {
                break;
            }
            const uint32_t extIdx = lp.first_extent_index + e;
            if (extIdx >= hdr.extents.num_entries) {
                break;
            }
            const size_t eOff = hdr.extents.offset +
                                static_cast<size_t>(extIdx) * hdr.extents.entry_size;
            if (eOff + sizeof(LpMetadataExtentDisk) > tables.size()) {
                break;
            }
            LpMetadataExtentDisk ext{};
            std::memcpy(&ext, tables.data() + eOff, sizeof(ext));
            if (ext.num_sectors > (UINT64_MAX / 512ULL) || ext.target_data > (UINT64_MAX / 512ULL)) {
                break;
            }
            const uint64_t spanBytes = ext.num_sectors * 512ULL;
            if (UINT64_MAX - logicalCursor < spanBytes) {
                break;
            }
            if (ext.target_type == 0U && spanBytes > 0) {
                SDmLinearExtent dm;
                dm.logicalOffset = logicalCursor;
                dm.byteLength = spanBytes;
                dm.physicalOffset = ext.target_data * 512ULL;
                dmExtents.push_back(dm);
            }
            logicalCursor += spanBytes;
        }

        if (dmExtents.empty()) {
            continue;
        }

        SVolumePartition sub;
        sub.name = lpName;
        sub.mountPoint = inferDefaultMountPoint(lpName);
        sub.byteOffset = superPart.byteOffset;
        sub.byteLength = logicalCursor;
        sub.sectorSize = 512U;
        sub.isDynamicSuper = true;
        sub.imageView = std::make_shared<CTskImgInfoDm>(superPart.imageView, std::move(dmExtents), 512U);
        tryMountPartition(sub);
        m_partitions.push_back(std::move(sub));
        addedAny = true;
    }

    return addedAny;
}

/* [VA: 0x1403f72e0 | MOBILeditForensic.exe.c:647130 | FUN_1403f72e0] */
bool CTskPhysicalImage::loadPartitions()
{
    m_partitions.clear();
    if (!m_baseImage || !m_baseImage->isOpen()) {
        qWarning() << "Failed to get image info.";
        return false;
    }

    std::vector<tsk_min::SPartitionRecord> rawParts;
    uint32_t detectedSec = m_sectorSize;

    if (tsk_min::parsePartitionTable(*m_baseImage, rawParts, &detectedSec) && !rawParts.empty()) {
        m_sectorSize = detectedSec;
        std::vector<SVolumePartition> superCandidates;

        for (const auto &rec : rawParts) {
            SVolumePartition part;
            part.name = rec.name.isEmpty()
                ? QString::fromLatin1("part_%1").arg(static_cast<int64_t>(rec.index))
                : rec.name;
            part.mountPoint = inferDefaultMountPoint(part.name);
            part.byteOffset = rec.byteOffset;
            part.byteLength = rec.byteLength;
            part.sectorSize = rec.sectorSize;
            part.imageView = std::make_shared<CTskImgInfo>(
                m_baseImage, rec.byteOffset, rec.byteLength, rec.sectorSize);

            /* Check dedicated crypto/encrypt footer at byte 0 or trailing 16KB of userdata */
            probeCryptoFooter(part.imageView, 0ULL, part);
            if (!part.hasCryptoFooter && part.byteLength > 0x4000ULL) {
                probeCryptoFooter(part.imageView, part.byteLength - 0x4000ULL, part);
            }

            if (fs_str::toLower(part.name) == QString::fromLatin1("userdata") && m_keyring) {
                m_keyring->setPartitionStartLba(part.byteOffset / 512ULL);
            }

            if (fs_str::toLower(part.name) == QString::fromLatin1("super")) {
                superCandidates.push_back(part);
            } else {
                tryMountPartition(part);
            }
            m_partitions.push_back(std::move(part));
        }

        for (const auto &sp : superCandidates) {
            parseSuperDynamicPartitions(sp);
        }
    } else {
        /* [VA: 0x1403fbf70 | MOBILeditForensic.exe.c:650398 | FUN_1403fbf70]
         * Fallback: Single raw partition image (Ext4, F2FS, Boot/CPIO, or FDE-encrypted userdata) */
        SVolumePartition single;
        single.name = QString::fromLatin1("Single Partition");
        single.mountPoint = QString::fromLatin1("/");
        single.byteOffset = 0ULL;
        single.byteLength = m_baseImage->size();
        single.sectorSize = m_sectorSize;
        single.imageView = std::make_shared<CTskImgInfo>(
            m_baseImage, 0ULL, m_baseImage->size(), m_sectorSize);

        if (single.byteLength > 0x4000ULL) {
            probeCryptoFooter(single.imageView, single.byteLength - 0x4000ULL, single);
        }
        tryMountPartition(single);
        m_partitions.push_back(std::move(single));
    }

    if (m_partitions.empty()) {
        qWarning() << "Failed to load any partition.";
        return false;
    }
    return true;
}

SVolumePartition *CTskPhysicalImage::findPartition(const QString &nameOrMountPoint)
{
    if (nameOrMountPoint.isEmpty()) {
        return userdataPartition();
    }
    const QString needle = fs_str::toLower(nameOrMountPoint);
    for (auto &p : m_partitions) {
        if (fs_str::toLower(p.name) == needle || fs_str::toLower(p.mountPoint) == needle) {
            return &p;
        }
    }
    /* Match A/B suffixed partition names (`system` -> `system_a`) */
    const QString needleSlotA = fs_str::concat(needle, QString::fromLatin1("_a"));
    for (auto &p : m_partitions) {
        if (fs_str::toLower(p.name) == needleSlotA) {
            return &p;
        }
    }
    return nullptr;
}

const SVolumePartition *CTskPhysicalImage::findPartition(const QString &nameOrMountPoint) const
{
    return const_cast<CTskPhysicalImage *>(this)->findPartition(nameOrMountPoint);
}

SVolumePartition *CTskPhysicalImage::userdataPartition()
{
    for (auto &p : m_partitions) {
        const QString low = fs_str::toLower(p.name);
        if (low == QString::fromLatin1("userdata") || low == QString::fromLatin1("data")) {
            return &p;
        }
    }
    for (auto &p : m_partitions) {
        if (p.filesystem != nullptr) {
            return &p;
        }
    }
    return m_partitions.empty() ? nullptr : &m_partitions[0];
}

bool CTskPhysicalImage::attachBlockDecryptor(CBlockDecryptor *decryptor,
                                             const QString &partitionName)
{
    if (!m_baseImage || !m_baseImage->isOpen() || decryptor == nullptr) {
        return false;
    }

    SVolumePartition *target = findPartition(partitionName);
    if (target == nullptr) {
        return false;
    }

    const uint64_t usableLen = (target->hasCryptoFooter && target->cryptoFooterOffset > 0)
        ? target->cryptoFooterOffset
        : target->byteLength;

    target->fdeView = std::make_shared<CTskImgInfoFde>(
        m_baseImage, target->byteOffset, usableLen, decryptor);
    target->imageView = target->fdeView;
    return tryMountPartition(*target);
}

/* [VA: 0x1403f65e0 | MOBILeditForensic.exe.c:646538 | FUN_1403f65e0] */
void CTskPhysicalImage::addUfsKeyTable(const QByteArray &ufsTable)
{
    if (m_keyring) {
        m_keyring->setUfsKeyTable(ufsTable);
    }
    for (auto &p : m_partitions) {
        if (p.filesystem) {
            p.filesystem->addUfsKeyTable(ufsTable);
        }
    }
}

/* [VA: 0x1403f6630 | MOBILeditForensic.exe.c:646555 | FUN_1403f6630] */
void CTskPhysicalImage::addFbeMasterKey(const QByteArray &descriptor, const QByteArray &rawKey)
{
    bool handledByFs = false;
    for (auto &p : m_partitions) {
        if (p.filesystem) {
            p.filesystem->addFbeMasterKey(descriptor, rawKey);
            handledByFs = true;
        }
    }
    if (!handledByFs && m_keyring) {
        m_keyring->addMasterKey(descriptor, rawKey);
    }
}

QByteArray CTskPhysicalImage::addRawFbeMasterKey(const QByteArray &rawKey64,
                                                 const QByteArray &optionalV1Descriptor8)
{
    QByteArray v2Id;
    if (m_keyring) {
        v2Id = m_keyring->addRawMasterKey(rawKey64, optionalV1Descriptor8);
    }
    for (auto &p : m_partitions) {
        if (p.filesystem) {
            p.filesystem->reload();
        }
    }
    return v2Id;
}

void CTskPhysicalImage::setPartitionStartLba(uint64_t lba)
{
    if (m_keyring) {
        m_keyring->setPartitionStartLba(lba);
    }
    for (auto &p : m_partitions) {
        if (p.filesystem) {
            p.filesystem->reload();
        }
    }
}

/* [VA: 0x140400590 | MOBILeditForensic.exe.c:653390 | FUN_140400590] */
std::vector<SFstabMountRecord> CTskPhysicalImage::parseFstabContent(const QByteArray &fstabBytes)
{
    std::vector<SFstabMountRecord> out;
    if (fstabBytes.isEmpty()) {
        return out;
    }
    const std::string text(fstabBytes.constData(), static_cast<size_t>(fstabBytes.size()));
    const auto lines = fs_str::splitChar(fs_str::fromUtf8Std(text), '\n', true);

    for (const QString &rawLine : lines) {
        std::string line = fs_str::toUtf8Std(fs_str::trimmed(rawLine));
        if (line.empty() || line[0] == '#') {
            continue;
        }
        for (char &ch : line) {
            if (ch == '\t' || ch == '\r') {
                ch = ' ';
            }
        }
        const auto cols = fs_str::splitChar(fs_str::fromUtf8Std(line), ' ', true);
        if (cols.size() < 3U) {
            continue;
        }
        SFstabMountRecord rec;
        rec.blkDevice = cols[0];
        rec.mountPoint = cols[1];
        rec.fsType = cols[2];
        if (cols.size() >= 4U) {
            rec.mountFlags = cols[3];
        }
        if (cols.size() >= 5U) {
            rec.fsMgrFlags = cols[4];
        }
        out.push_back(std::move(rec));
    }
    return out;
}

/* [VA: 0x1404017a0 | MOBILeditForensic.exe.c:654261 | FUN_1404017a0] */
std::map<QString, QString> CTskPhysicalImage::parseBuildPropContent(const QByteArray &propBytes)
{
    std::map<QString, QString> props;
    if (propBytes.isEmpty()) {
        return props;
    }
    const std::string text(propBytes.constData(), static_cast<size_t>(propBytes.size()));
    const auto lines = fs_str::splitChar(fs_str::fromUtf8Std(text), '\n', true);

    for (const QString &rawLine : lines) {
        const std::string line = fs_str::toUtf8Std(fs_str::trimmed(rawLine));
        if (line.empty() || line[0] == '#') {
            continue;
        }
        const size_t eq = line.find('=');
        if (eq == std::string::npos || eq == 0) {
            continue;
        }
        const QString key = fs_str::trimmed(fs_str::fromUtf8Std(line.substr(0, eq)));
        const QString val = fs_str::trimmed(fs_str::fromUtf8Std(line.substr(eq + 1U)));
        if (!key.isEmpty()) {
            props[key] = val;
        }
    }
    return props;
}

} // namespace filesystem_library
