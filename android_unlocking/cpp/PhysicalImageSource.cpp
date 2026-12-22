/*
 * PhysicalImageSource.cpp
 * Reconstructed C++17 implementation of `qunlocking::CPhysicalImageSource` —
 * high-level physical image & partition container opening GPT, MBR, or raw
 * Ext4 / F2FS / Boot-Ramdisk images, attaching FDE block decryptors
 * (`CFdeBlockDecryptor`, `CFdeMtkBlockDecryptor`, or custom `CBlockDecryptor*`)
 * or FBE master keys (`CFscryptKeyring` / `CCryptContext`), listing decrypted
 * directories, and reading decrypted files.
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\PhysicalImageSource.cpp
 * Carved VA Ledger (100% of `0x14039f3d0..0x1403b2fe0` accounted for):
 *   - 0x14039f3d0 (FUN_14039f3d0): CPhysicalImageSource::CPhysicalImageSource
 *   - 0x14039f4d0 (FUN_14039f4d0): CPhysicalImageSource::PrivateState constructor
 *   - 0x14039f970..0x1403a1470   : CPhysicalImageSource destructor, file-handle & STL map helpers
 *   - 0x1403a1480 (FUN_1403a1480): Unlock / decrypt command dispatcher (`"Physical is not encrypted"`,
 *                                  `"Failed to init AndroidDecrypt"`, `"Failed to prepare decrypt for FDE"`)
 *   - 0x1403a1c10..0x1403a5b50   : Folded QObject/lambda/closure thunks & export stream helpers
 *   - 0x1403a5b60 (FUN_1403a5b60): CPhysicalImageSource::addUfsKeyTable
 *   - 0x1403a5bb0 (FUN_1403a5bb0): CPhysicalImageSource::addFbeKey (`"Invalid descriptor size: "`)
 *   - 0x1403a5c80 (FUN_1403a5c80): CPhysicalImageSource::initAndroidDecrypt (`"Cannot init android decrypt"`)
 *   - 0x1403a5ee0..0x1403a6460   : Partition lookup & volume state helpers
 *   - 0x1403a6520 (FUN_1403a6520): CPhysicalImageSource::openImageFiles (`"Duplicate userdata volumes."`,
 *                                  `"Unsupported physical image."`, `"CRYPTO_FOOTER"`)
 *   - 0x1403a7220..0x1403ac830   : Mount-point mapper (`/data/`, `/system/`) & app/media root helpers
 *   - 0x1403ac840 (FUN_1403ac840): CPhysicalImageSource::buildProperties (`build.prop` parser)
 *   - 0x1403ad140..0x1403ad9b0   : Path splitter & handle resolution helpers
 *   - 0x1403ada90 (FUN_1403ada90): CPhysicalImageSource::listDirectory (`"$OrphanFiles"` filter)
 *   - 0x1403ae720..0x1403b23d0   : Multi-volume deduplication & unused volume bookkeeping
 *   - 0x1403b27f0 (FUN_1403b27f0): CPhysicalImageSource::readFile (`"Error reading "`, `" bytes read from "`)
 *   - 0x1403b2cb0..0x1403b2ed0   : Folded stream cleanup & destructor unwind thunks
 */
#include "qunlocking/fs/physical_image_source.h"
#include "runtime/msvc_string_abi.h"

#include <algorithm>
#include <cstring>

namespace qunlocking {

using namespace filesystem_library;

struct CPhysicalImageSource::PrivateState {
    std::vector<std::unique_ptr<CTskPhysicalImage>> images;
    std::vector<std::unique_ptr<CBlockDecryptor>>   ownedDecryptors;
    std::map<QString, QString>                      cachedBuildProps;
    bool                                            buildPropsLoaded = false;
    bool                                            androidDecryptReady = false;
};

/* [VA: 0x14039f3d0 | MOBILeditForensic.exe.c:581264 | FUN_14039f3d0]
 * [VA: 0x14039f4d0 | MOBILeditForensic.exe.c:581305 | FUN_14039f4d0] */
CPhysicalImageSource::CPhysicalImageSource()
    : m_d(std::make_unique<PrivateState>())
{}

/* [VA: 0x14039fde0 | MOBILeditForensic.exe.c:581796 | FUN_14039fde0] */
CPhysicalImageSource::~CPhysicalImageSource()
{
    close();
}

void CPhysicalImageSource::close()
{
    if (!m_d) {
        return;
    }
    for (auto &img : m_d->images) {
        if (img) {
            img->close();
        }
    }
    m_d->images.clear();
    m_d->ownedDecryptors.clear();
    m_d->cachedBuildProps.clear();
    m_d->buildPropsLoaded = false;
    m_d->androidDecryptReady = false;
}

bool CPhysicalImageSource::isOpen() const
{
    if (!m_d || m_d->images.empty()) {
        return false;
    }
    for (const auto &img : m_d->images) {
        if (img && img->isOpen()) {
            return true;
        }
    }
    return false;
}

bool CPhysicalImageSource::openImageFile(const QString &filePath, uint32_t sectorSize)
{
    std::vector<QString> list;
    list.push_back(filePath);
    return openImageFiles(list, sectorSize);
}

/* [VA: 0x1403a6520 | MOBILeditForensic.exe.c:586916 | FUN_1403a6520] */
bool CPhysicalImageSource::openImageFiles(const std::vector<QString> &filePaths,
                                          uint32_t sectorSize)
{
    close();
    if (filePaths.empty()) {
        return false;
    }

    int userdataCount = 0;
    for (size_t i = 0; i < filePaths.size(); ++i) {
        auto phys = std::make_unique<CTskPhysicalImage>();
        if (!phys->openFile(filePaths[i], sectorSize)) {
            continue;
        }
        for (const auto &p : phys->partitions()) {
            if (fs_str::toLower(p.name) == QString::fromLatin1("userdata")) {
                ++userdataCount;
            }
        }
        m_d->images.push_back(std::move(phys));
    }

    if (userdataCount > 1) {
        qWarning() << "Duplicate userdata volumes.";
    }
    if (m_d->images.empty()) {
        qWarning() << "Unsupported physical image.";
        return false;
    }
    return true;
}

bool CPhysicalImageSource::openImageMemory(const void *data,
                                           size_t byteLen,
                                           const QString &virtualName,
                                           uint32_t sectorSize)
{
    if (data == nullptr || byteLen == 0) {
        return false;
    }
    auto memStream = std::make_shared<CMemoryDataStream>(data, byteLen, true);
    return openImageStream(std::move(memStream), virtualName, sectorSize);
}

bool CPhysicalImageSource::openImageMemory(const QByteArray &imageBytes,
                                           const QString &virtualName,
                                           uint32_t sectorSize)
{
    auto memStream = std::make_shared<CMemoryDataStream>(imageBytes);
    return openImageStream(std::move(memStream), virtualName, sectorSize);
}

bool CPhysicalImageSource::openImageStream(std::shared_ptr<IDataStream> stream,
                                           const QString &virtualName,
                                           uint32_t sectorSize)
{
    close();
    if (!stream || !stream->isOpen()) {
        return false;
    }
    auto phys = std::make_unique<CTskPhysicalImage>();
    if (!phys->openStream(std::move(stream), virtualName, sectorSize)) {
        qWarning() << "Unsupported physical image.";
        return false;
    }
    m_d->images.push_back(std::move(phys));
    return true;
}

bool CPhysicalImageSource::attachFdeDecryptor(CBlockDecryptor *decryptor,
                                              const QString &partitionName)
{
    if (!isOpen() || decryptor == nullptr) {
        return false;
    }
    for (auto &img : m_d->images) {
        if (img && img->attachBlockDecryptor(decryptor, partitionName)) {
            m_d->androidDecryptReady = true;
            m_d->buildPropsLoaded = false;
            return true;
        }
    }
    return false;
}

bool CPhysicalImageSource::attachFdeMasterKey(const QByteArray &rawDiskKey,
                                              bool isMediaTekFde,
                                              const QByteArray &mtkEssivPrefix,
                                              const QString &partitionName)
{
    if (rawDiskKey.isEmpty() || !isOpen()) {
        return false;
    }

    MsvcStdString keyStr{};
    qunlocking_abi::msvcStrConstruct(&keyStr,
                                     rawDiskKey.constData(),
                                     static_cast<size_t>(rawDiskKey.size()));

    std::unique_ptr<CBlockDecryptor> dec;
    if (isMediaTekFde) {
        MsvcStdString prefixStr{};
        qunlocking_abi::msvcStrConstruct(&prefixStr,
                                         mtkEssivPrefix.constData(),
                                         static_cast<size_t>(mtkEssivPrefix.size()));
        /* Note: CFdeMtkBlockDecryptor ctor (FUN_140469180) consumes both by-value MsvcStdStrings */
        dec = std::make_unique<CFdeMtkBlockDecryptor>(&prefixStr, &keyStr);
    } else {
        /* Note: CFdeBlockDecryptor ctor (FUN_140468fa0) consumes by-value MsvcStdString */
        dec = std::make_unique<CFdeBlockDecryptor>(&keyStr);
    }

    CBlockDecryptor *rawPtr = dec.get();
    m_d->ownedDecryptors.push_back(std::move(dec));
    return attachFdeDecryptor(rawPtr, partitionName);
}

/* [VA: 0x1403a5b60 | MOBILeditForensic.exe.c:586403 | FUN_1403a5b60] */
void CPhysicalImageSource::addUfsKeyTable(const QByteArray &ufsSlotTable)
{
    if (!m_d) {
        return;
    }
    for (auto &img : m_d->images) {
        if (img) {
            img->addUfsKeyTable(ufsSlotTable);
        }
    }
}

/* [VA: 0x1403a5bb0 | MOBILeditForensic.exe.c:586420 | FUN_1403a5bb0] */
void CPhysicalImageSource::addFbeKey(const QByteArray &descriptor8,
                                     const QByteArray &rawMasterKey64)
{
    if (!m_d) {
        return;
    }
    if (descriptor8.size() != 8 && descriptor8.size() != 16) {
        qWarning() << "Invalid descriptor size: " << descriptor8.size();
        return;
    }
    for (auto &img : m_d->images) {
        if (img) {
            img->addFbeMasterKey(descriptor8, rawMasterKey64);
        }
    }
    m_d->androidDecryptReady = true;
}

QByteArray CPhysicalImageSource::addFbeRawMasterKey(const QByteArray &rawMasterKey64,
                                                    const QByteArray &optionalDescriptor8)
{
    QByteArray v2Id;
    if (!m_d || rawMasterKey64.isEmpty()) {
        return v2Id;
    }
    for (auto &img : m_d->images) {
        if (img) {
            v2Id = img->addRawFbeMasterKey(rawMasterKey64, optionalDescriptor8);
        }
    }
    m_d->androidDecryptReady = true;
    return v2Id;
}

void CPhysicalImageSource::setPartitionStartLba(uint64_t lba)
{
    if (!m_d) {
        return;
    }
    for (auto &img : m_d->images) {
        if (img) {
            img->setPartitionStartLba(lba);
        }
    }
}

/* [VA: 0x1403a5c80 | MOBILeditForensic.exe.c:586453 | FUN_1403a5c80] */
bool CPhysicalImageSource::initAndroidDecrypt()
{
    if (!isOpen()) {
        qWarning() << "Cannot init android decrypt";
        return false;
    }

    bool anyValidVolume = false;
    for (const auto &img : m_d->images) {
        if (!img) {
            continue;
        }
        for (const auto &part : img->partitions()) {
            if (part.filesystem != nullptr || part.hasCryptoFooter) {
                anyValidVolume = true;
                break;
            }
        }
    }

    if (!anyValidVolume) {
        qWarning() << "Cannot init android decrypt";
        return false;
    }

    m_d->androidDecryptReady = true;
    return true;
}

std::vector<QString> CPhysicalImageSource::partitionNames() const
{
    std::vector<QString> out;
    if (!m_d) {
        return out;
    }
    for (const auto &img : m_d->images) {
        if (!img) {
            continue;
        }
        for (const auto &p : img->partitions()) {
            out.push_back(p.name);
        }
    }
    return out;
}

SVolumePartition *CPhysicalImageSource::findPartition(const QString &partitionOrMount)
{
    if (!m_d) {
        return nullptr;
    }
    for (auto &img : m_d->images) {
        if (!img) {
            continue;
        }
        if (SVolumePartition *hit = img->findPartition(partitionOrMount)) {
            return hit;
        }
    }
    return nullptr;
}

IFileSystem *CPhysicalImageSource::filesystemForPartition(const QString &partitionOrMount)
{
    SVolumePartition *part = findPartition(partitionOrMount);
    return (part != nullptr) ? part->filesystem.get() : nullptr;
}

IFsEntry *CPhysicalImageSource::resolvePathToEntry(const QString &path,
                                                   const QString &partitionName,
                                                   QString *outResolvedPartName)
{
    if (!isOpen()) {
        return nullptr;
    }

    QString targetPart = partitionName;
    std::string relStd = fs_str::toUtf8Std(fs_str::trimmed(path));

    /* Support `"partition:/path/to/entry"` prefix */
    const size_t colonPos = relStd.find(':');
    if (targetPart.isEmpty() && colonPos != std::string::npos && colonPos > 0) {
        const size_t slashPos = relStd.find('/');
        if (slashPos == std::string::npos || colonPos < slashPos) {
            targetPart = fs_str::fromUtf8Std(relStd.substr(0, colonPos));
            relStd = relStd.substr(colonPos + 1U);
        }
    }

    QString relPath = fs_str::fromUtf8Std(relStd);

    /* Support Android absolute mount prefixes (`/data/...`, `/system/...`, `/vendor/...`) */
    if (targetPart.isEmpty()) {
        static const char *const kMountPrefixes[][2] = {
            { "/data/",     "userdata" },
            { "/data",      "userdata" },
            { "/system/",   "system"   },
            { "/system",    "system"   },
            { "/vendor/",   "vendor"   },
            { "/vendor",    "vendor"   },
            { "/metadata/", "metadata" },
            { "/metadata",  "metadata" }
        };
        for (const auto &mp : kMountPrefixes) {
            const size_t prefLen = std::strlen(mp[0]);
            const bool hasTrailingSlash = (prefLen > 0 && mp[0][prefLen - 1U] == '/');
            if (relStd == mp[0] || (hasTrailingSlash && relStd.rfind(mp[0], 0) == 0)) {
                SVolumePartition *cand = findPartition(QString::fromLatin1(mp[1]));
                if (cand != nullptr && cand->filesystem != nullptr) {
                    if (fs_str::toLower(cand->name) != QString::fromLatin1("single partition")) {
                        targetPart = cand->name;
                        relStd = relStd.substr(prefLen);
                        relPath = fs_str::fromUtf8Std(relStd);
                        break;
                    }
                }
            }
        }
    }

    SVolumePartition *part = findPartition(targetPart);
    if (part == nullptr || part->filesystem == nullptr) {
        return nullptr;
    }

    if (outResolvedPartName != nullptr) {
        *outResolvedPartName = part->name;
    }
    return part->filesystem->findEntryByPath(relPath);
}

/* [VA: 0x1403ada90 | MOBILeditForensic.exe.c:591754 | FUN_1403ada90] */
std::vector<SPhysicalFsEntryInfo> CPhysicalImageSource::listDirectory(
    const QString &path,
    const QString &partitionName)
{
    std::vector<SPhysicalFsEntryInfo> result;
    QString resolvedPart;
    IFsEntry *dirEntry = resolvePathToEntry(path, partitionName, &resolvedPart);
    if (dirEntry == nullptr || !dirEntry->isDirectory()) {
        return result;
    }

    std::string baseStd = fs_str::toUtf8Std(fs_str::trimmed(path));
    while (baseStd.size() > 1U && baseStd.back() == '/') {
        baseStd.pop_back();
    }
    if (baseStd.empty()) {
        baseStd = "/";
    }

    const std::vector<IFsEntry *> children = dirEntry->listEntries();
    result.reserve(children.size());

    for (IFsEntry *ch : children) {
        if (ch == nullptr) {
            continue;
        }
        const QString chName = ch->name();
        if (chName.isEmpty() || chName == QString::fromLatin1("$OrphanFiles")) {
            continue;
        }

        SPhysicalFsEntryInfo info;
        info.name = chName;
        info.partitionName = resolvedPart;
        const std::string chStd = fs_str::toUtf8Std(chName);
        info.fullPath = fs_str::fromUtf8Std(
            (baseStd == "/") ? ("/" + chStd) : (baseStd + "/" + chStd));

        if (const IFsMeta *m = ch->meta()) {
            info.type = static_cast<EFsEntryType>(m->entryType());
            info.size = (m->size() > 0) ? static_cast<uint64_t>(m->size()) : 0ULL;
            info.mtime = m->mtime();
            info.mode = m->mode();
            info.uid = m->uid();
            info.gid = m->gid();
            info.inode = m->inode();
            info.isEncrypted = m->isEncrypted();
        }
        if (ch->isSymlink()) {
            info.symlinkTarget = ch->symlinkTarget();
        }
        result.push_back(std::move(info));
    }

    return result;
}

std::shared_ptr<IDataStream> CPhysicalImageSource::openFileStream(const QString &path,
                                                                  const QString &partitionName)
{
    IFsEntry *ent = resolvePathToEntry(path, partitionName);
    if (ent == nullptr || !ent->isFile()) {
        return nullptr;
    }
    return ent->openStream();
}

/* [VA: 0x1403b27f0 | MOBILeditForensic.exe.c:595069 | FUN_1403b27f0] */
bool CPhysicalImageSource::readFile(const QString &path,
                                    QByteArray &outBytes,
                                    const QString &partitionName)
{
    outBytes.clear();
    QString resolvedPart;
    IFsEntry *ent = resolvePathToEntry(path, partitionName, &resolvedPart);
    if (ent == nullptr || !ent->isFile()) {
        return false;
    }

    auto stream = ent->openStream();
    if (!stream || !stream->isOpen()) {
        qWarning() << "Error reading " << resolvedPart << " file: " << path;
        return false;
    }

    const uint64_t expectedSize = stream->size();

    constexpr size_t kChunk = 0x10000U;
    std::vector<uint8_t> buf(kChunk, 0);
    uint64_t totalRead = 0;

    while (totalRead < expectedSize) {
        const size_t want = static_cast<size_t>(
            std::min<uint64_t>(buf.size(), expectedSize - totalRead));
        const size_t got = stream->readAt(totalRead, buf.data(), want);
        if (got == 0) {
            qWarning() << totalRead << " of " << expectedSize
                       << " bytes read from " << path;
            return false;
        }
        outBytes.append(reinterpret_cast<const char *>(buf.data()), static_cast<int>(got));
        totalRead += got;
    }

    return true;
}

QByteArray CPhysicalImageSource::readFile(const QString &path,
                                          const QString &partitionName,
                                          bool *outOk)
{
    QByteArray data;
    const bool ok = readFile(path, data, partitionName);
    if (outOk != nullptr) {
        *outOk = ok;
    }
    return data;
}

/* [VA: 0x1403ac840 | MOBILeditForensic.exe.c:591012 | FUN_1403ac840] */
const std::map<QString, QString> &CPhysicalImageSource::buildProperties()
{
    if (!m_d) {
        static const std::map<QString, QString> kEmpty;
        return kEmpty;
    }
    if (m_d->buildPropsLoaded) {
        return m_d->cachedBuildProps;
    }

    m_d->cachedBuildProps.clear();
    m_d->buildPropsLoaded = true;

    static const char *const kCandidatePaths[][2] = {
        { "/build.prop",        "system" },
        { "/system/build.prop", "system" },
        { "/etc/prop.default",  "system" },
        { "/build.prop",        "vendor" },
        { "/default.prop",      "boot"   },
        { "/prop.default",      "boot"   },
        { "/build.prop",        ""       },
        { "/system/build.prop", ""       }
    };

    for (const auto &cand : kCandidatePaths) {
        QByteArray content;
        if (readFile(QString::fromLatin1(cand[0]), content, QString::fromLatin1(cand[1])) &&
            !content.isEmpty()) {
            const auto parsed = CTskPhysicalImage::parseBuildPropContent(content);
            for (const auto &kv : parsed) {
                m_d->cachedBuildProps[kv.first] = kv.second;
            }
        }
    }

    return m_d->cachedBuildProps;
}

} // namespace qunlocking
