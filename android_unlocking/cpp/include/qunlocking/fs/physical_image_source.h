/*
 * include/qunlocking/fs/physical_image_source.h
 * Reconstructed C++17 declarations for `filesystem_library::CTskPhysicalImage`
 * (GPT / MBR / Android `super` LpMetadata / `CRYPTO_FOOTER` / fstab partition loader)
 * and `qunlocking::CPhysicalImageSource` (high-level physical image & partition
 * container attaching FDE block decryptors or FBE master keys + `CCryptContext`
 * factory, listing decrypted directories, and reading decrypted files).
 *
 * Original units:
 *   - PhysicalImageSource.cpp : 0x14039f3d0..0x1403b2fe0
 *   - tsk_physical.cpp        : 0x1403f40c0..0x140404e70
 */
#ifndef MOBILEDIT_QUNLOCKING_FS_PHYSICAL_IMAGE_SOURCE_H
#define MOBILEDIT_QUNLOCKING_FS_PHYSICAL_IMAGE_SOURCE_H

#include "qunlocking/fs/encrypted_filesystem.h"
#include "qunlocking/fs/f2fs_filesystem.h"
#include "qunlocking/fs/pi_databuffer.h"
#include "qunlocking/fs/tsk_filesystem.h"

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace filesystem_library {

/* Android cryptfs footer magic (`0xD0B5B1C4` == `-0x2f4a4e3c` in FUN_1403f6690) */
constexpr uint32_t ANDROID_CRYPTFS_FOOTER_MAGIC = 0xD0B5B1C4U;

/* Android Dynamic Partition (`super`) liblp constants (FUN_1403fa160) */
constexpr uint32_t LP_METADATA_GEOMETRY_MAGIC   = 0x616C4467U;
constexpr uint32_t LP_METADATA_HEADER_MAGIC     = 0x414C5030U;

struct SFstabMountRecord {
    QString blkDevice;
    QString mountPoint;
    QString fsType;
    QString mountFlags;
    QString fsMgrFlags;
};

struct SVolumePartition {
    QString                             name;           /* e.g. "userdata", "system", "boot" */
    QString                             mountPoint;     /* e.g. "/data", "/system", "/" */
    QString                             fsType;         /* "ext4", "f2fs", "ramdisk", "raw" */
    uint64_t                            byteOffset = 0;
    uint64_t                            byteLength = 0;
    uint32_t                            sectorSize = 512;
    bool                                isDynamicSuper = false;
    bool                                hasCryptoFooter = false;
    uint64_t                            cryptoFooterOffset = 0;
    std::shared_ptr<CTskImgInfoParent>  imageView;
    std::shared_ptr<CTskImgInfoFde>     fdeView;
    std::shared_ptr<IFileSystem>        filesystem;
};

/* ============================================================================
 * CTskPhysicalImage — Physical disk / multi-partition loader (`tsk_physical.cpp`)
 * Reconstructed from `0x1403f40c0..0x140404e70`
 * ============================================================================ */
class CTskPhysicalImage {
public:
    CTskPhysicalImage();
    ~CTskPhysicalImage();

    /* FUN_1403f6af0 — Open physical image from file path */
    bool openFile(const QString &imagePath, uint32_t preferredSectorSize = 512);

    /* Open physical image from an arbitrary IDataStream (memory or file) */
    bool openStream(std::shared_ptr<IDataStream> stream,
                    const QString &virtualName = QString::fromLatin1("memory.img"),
                    uint32_t preferredSectorSize = 512);

    void close();
    bool isOpen() const { return m_baseImage != nullptr && m_baseImage->isOpen(); }

    const std::vector<SVolumePartition> &partitions() const { return m_partitions; }
    SVolumePartition *findPartition(const QString &nameOrMountPoint);
    const SVolumePartition *findPartition(const QString &nameOrMountPoint) const;
    SVolumePartition *userdataPartition();

    /* Attach FDE block decryptor to `partitionName` (defaults to `"userdata"` or primary FS)
     * and mount / remount the decrypted filesystem! */
    bool attachBlockDecryptor(CBlockDecryptor *decryptor,
                              const QString &partitionName = QString());

    /* FUN_1403f65e0 — Propagate Huawei UFS key slot table to all mounted filesystems */
    void addUfsKeyTable(const QByteArray &ufsTable);

    /* FUN_1403f6630 — Propagate FBE master key (8B/16B descriptor + 64B key) to filesystems */
    void addFbeMasterKey(const QByteArray &descriptor, const QByteArray &rawKey);

    /* Convenience: register 64-byte raw FBE master key (auto-derives v2 identifier) */
    QByteArray addRawFbeMasterKey(const QByteArray &rawKey64,
                                  const QByteArray &optionalV1Descriptor8 = QByteArray());

    void setPartitionStartLba(uint64_t lba);

    std::shared_ptr<CFscryptKeyring> sharedKeyring() const { return m_keyring; }

    /* FUN_140400590 / FUN_140401180 — Parse Android fstab & init.rc texts */
    static std::vector<SFstabMountRecord> parseFstabContent(const QByteArray &fstabBytes);
    static std::map<QString, QString> parseBuildPropContent(const QByteArray &propBytes);

private:
    bool loadPartitions();                              /* FUN_1403f72e0 */
    void probeCryptoFooter(std::shared_ptr<CTskImgInfoParent> view,
                           uint64_t footerLba,
                           SVolumePartition &part);     /* FUN_1403f6690 */
    bool parseSuperDynamicPartitions(const SVolumePartition &superPart); /* FUN_1403fa160 */
    bool tryMountPartition(SVolumePartition &part);     /* FUN_1403f7a10 */

    QString                             m_imagePath;
    std::shared_ptr<CTskImgInfoParent>  m_baseImage;
    std::shared_ptr<CFscryptKeyring>    m_keyring;
    std::vector<SVolumePartition>       m_partitions;
    uint32_t                            m_sectorSize = 512;
};

} // namespace filesystem_library

namespace qunlocking {

struct SPhysicalFsEntryInfo {
    QString                          name;
    QString                          fullPath;
    QString                          partitionName;
    filesystem_library::EFsEntryType type = filesystem_library::EFsEntryType::Unknown;
    uint64_t                         size = 0;
    int64_t                          mtime = 0;
    uint32_t                         mode = 0;
    uint32_t                         uid = 0;
    uint32_t                         gid = 0;
    uint64_t                         inode = 0;
    bool                             isEncrypted = false;
    QString                          symlinkTarget;
};

/* ============================================================================
 * CPhysicalImageSource — High-level Physical Image & Post-Unlock FS Container
 * Reconstructed from `PhysicalImageSource.cpp` (0x14039f3d0..0x1403b2fe0)
 * ============================================================================ */
class CPhysicalImageSource {
public:
    CPhysicalImageSource();                             /* FUN_14039f3d0 */
    virtual ~CPhysicalImageSource();                    /* FUN_14039fe40 */

    /* FUN_1403a6520 — Open one or more physical disk / partition images */
    bool openImageFile(const QString &filePath, uint32_t sectorSize = 512);
    bool openImageFiles(const std::vector<QString> &filePaths, uint32_t sectorSize = 512);

    /* Open directly from an in-memory buffer or IDataStream */
    bool openImageMemory(const void *data, size_t byteLen,
                         const QString &virtualName = QString::fromLatin1("memory.img"),
                         uint32_t sectorSize = 512);
    bool openImageMemory(const QByteArray &imageBytes,
                         const QString &virtualName = QString::fromLatin1("memory.img"),
                         uint32_t sectorSize = 512);
    bool openImageStream(std::shared_ptr<filesystem_library::IDataStream> stream,
                         const QString &virtualName = QString::fromLatin1("stream.img"),
                         uint32_t sectorSize = 512);

    void close();
    bool isOpen() const;

    /* Attach FDE sector decryptor (standard AOSP dm-crypt, MediaTek LBA, or custom callback) */
    bool attachFdeDecryptor(filesystem_library::CBlockDecryptor *decryptor,
                            const QString &partitionName = QString());
    bool attachFdeMasterKey(const QByteArray &rawDiskKey,
                            bool isMediaTekFde = false,
                            const QByteArray &mtkEssivPrefix = QByteArray(),
                            const QString &partitionName = QString());

    /* FUN_1403a5b60 — Set Huawei UFS key slot table (0x780 B) */
    void addUfsKeyTable(const QByteArray &ufsSlotTable);

    /* FUN_1403a5bb0 — Add FBE v1 key (8-byte descriptor + 64-byte master key) */
    void addFbeKey(const QByteArray &descriptor8, const QByteArray &rawMasterKey64);

    /* Add FBE v1/v2 raw 64-byte master key (auto-computes v2 16-byte HKDF identifier) */
    QByteArray addFbeRawMasterKey(const QByteArray &rawMasterKey64,
                                  const QByteArray &optionalDescriptor8 = QByteArray());

    void setPartitionStartLba(uint64_t lba);

    /* FUN_1403a5c80 — Initialize / validate Android decryption state across loaded volumes */
    bool initAndroidDecrypt();

    /* Partition & filesystem inspection */
    std::vector<QString> partitionNames() const;
    filesystem_library::SVolumePartition *findPartition(const QString &partitionOrMount);
    filesystem_library::IFileSystem *filesystemForPartition(const QString &partitionOrMount = QString());

    /* FUN_1403ada90 — List decrypted directory entries
     * Paths may be relative to userdata/default FS (e.g. `"/data/misc"` or `"/secret_dir"`)
     * or partition-prefixed (e.g. `"userdata:/secret_dir"` or `"/system/build.prop"`). */
    std::vector<SPhysicalFsEntryInfo> listDirectory(const QString &path = QString::fromLatin1("/"),
                                                    const QString &partitionName = QString());

    /* FUN_1403b27f0 — Read decrypted file contents into QByteArray or stream */
    bool readFile(const QString &path,
                  QByteArray &outBytes,
                  const QString &partitionName = QString());
    QByteArray readFile(const QString &path,
                        const QString &partitionName = QString(),
                        bool *outOk = nullptr);
    std::shared_ptr<filesystem_library::IDataStream> openFileStream(
        const QString &path,
        const QString &partitionName = QString());

    /* FUN_1403ac840 — Extract & parse `build.prop` properties from system/vendor/ramdisk */
    const std::map<QString, QString> &buildProperties();

private:
    filesystem_library::IFsEntry *resolvePathToEntry(const QString &path,
                                                     const QString &partitionName,
                                                     QString *outResolvedPartName = nullptr);

    struct PrivateState;
    std::unique_ptr<PrivateState> m_d;
};

} // namespace qunlocking

#endif // MOBILEDIT_QUNLOCKING_FS_PHYSICAL_IMAGE_SOURCE_H
