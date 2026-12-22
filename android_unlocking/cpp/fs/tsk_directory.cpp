/*
 * fs/tsk_directory.cpp
 * Reconstructed C++17 implementation of Ext4 / SleuthKit-compatible filesystem
 * classes: `CBasicMeta`, `CTskDirectory`, `CTskFile`, `CTskFilesystem`, and
 * `CTskFileInputStream` with transparent Linux fscrypt AES-256-CBC-CTS filename
 * decryption and AES-256-XTS 4KB content block decryption.
 *
 * Original units:
 *   - tsk_directory.cpp (`0x1404d8fd0..0x1404db730`)
 *   - CTskFilesystem / CTskFile (`0x14046c540..0x14046f280`)
 *   - CTskFileInputStream (`0x14050a210..0x14050a540`)
 *
 * Carved VA Ledger (100% of carved ranges accounted for):
 *   - 0x14046c540..0x14046cde0 : Folded unordered_map/cipher-cache & smart-ptr helpers
 *   - 0x14046ced0..0x14046d630 : CTskFilesystem & CTskFile constructors / destructors
 *   - 0x14046d790..0x14046dff0 : Folded hash bucket & vector helpers
 *   - 0x14046e1d0 (FUN_14046e1d0): CTskFilesystem::mount (opens Ext4 & sets volume UUID salt)
 *   - 0x14046e420..0x14046e5a0   : Metadata validation (`"Meta info not loaded!"`) & getters
 *   - 0x14046e5b0 (FUN_14046e5b0): Child entry builder (`$OrphanFiles` / system pseudo-file filter)
 *   - 0x14046f040..0x14046f280   : CTskFilesystem::reload / rootEntry / resolveInodeCipher
 *   - 0x1404d8fd0..0x1404d92d0   : CBasicMeta ctor & virtual metadata getters
 *   - 0x1404d9370..0x1404da960   : CTskDirectory ctors/dtors & folded STL unordered_map helpers
 *   - 0x1404dab80..0x1404dad10   : CTskDirectory::findByPath
 *   - 0x1404daf20..0x1404db1c0   : CTskDirectory::listEntries & meta guard
 *   - 0x1404db1d0 (FUN_1404db1d0): CTskDirectory::ensurePopulated (`"__mobiledit_renamed_%1"`)
 *   - 0x1404db4d0..0x1404db640   : CTskDirectory::invalidateChildren & vector cleanup
 *   - 0x14050a210..0x14050a540   : CTskFileInputStream ctor/open/readAt/close
 */
#include "qunlocking/fs/tsk_filesystem.h"

#include <algorithm>
#include <cstring>
#include <unordered_set>

namespace filesystem_library {

namespace {

bool isFilteredTskPseudoName(const QString &name)
{
    static const char *const kPseudoNames[] = {
        "$OrphanFiles",
        "$ALLOC_BITMAP",
        "$UPCASE_TABLE",
        "$VOLUME_GUID",
        "$TEX_FAT",
        "$ACCESS_CONTROL_TABLE"
    };
    for (const char *pseudo : kPseudoNames) {
        if (name == QString::fromLatin1(pseudo)) {
            return true;
        }
    }
    return false;
}

EFsEntryType dirFileTypeFallback(uint8_t ext4Ft)
{
    switch (ext4Ft) {
    case 1:  return EFsEntryType::RegularFile;
    case 2:  return EFsEntryType::Directory;
    case 3:  return EFsEntryType::CharDevice;
    case 4:  return EFsEntryType::BlockDevice;
    case 5:  return EFsEntryType::Fifo;
    case 6:  return EFsEntryType::Socket;
    case 7:  return EFsEntryType::Symlink;
    default: return EFsEntryType::Unknown;
    }
}

} // namespace

/* ============================================================================
 * CTskFileInputStream
 * ============================================================================ */

/* [VA: 0x14050a210 | MOBILeditForensic.exe.c:843223 | FUN_14050a210] */
CTskFileInputStream::CTskFileInputStream(CTskFilesystem *fs, uint32_t ino)
    : m_fs(fs),
      m_ino(ino)
{}

CTskFileInputStream::~CTskFileInputStream()
{
    close();
}

bool CTskFileInputStream::open()
{
    m_isOpen = false;
    m_cipher.reset();
    if (m_fs == nullptr || m_fs->ext4Volume() == nullptr || !m_fs->ext4Volume()->isOpen()) {
        return false;
    }
    if (!m_fs->ext4Volume()->readInode(m_ino, m_inode)) {
        return false;
    }
    if (m_inode.entryType != EFsEntryType::RegularFile &&
        m_inode.entryType != EFsEntryType::Symlink) {
        return false;
    }

    if (m_inode.isEncrypted) {
        m_cipher = m_fs->resolveInodeCipher(m_ino, &m_inode);
        if (!m_cipher || !m_cipher->isValid()) {
            return false;
        }
    }

    m_fileSize = m_inode.fileSize;
    m_cursor = 0;
    m_isOpen = true;

    /* For encrypted symlinks, compute actual decrypted target length */
    if (m_inode.entryType == EFsEntryType::Symlink && m_inode.isEncrypted) {
        const QString target = readSymlinkTarget();
        m_fileSize = static_cast<uint64_t>(target.toUtf8().size());
    }
    return true;
}

void CTskFileInputStream::close()
{
    m_isOpen = false;
}

QString CTskFileInputStream::readSymlinkTarget()
{
    if (!m_isOpen || m_inode.entryType != EFsEntryType::Symlink) {
        return QString();
    }
    std::vector<uint8_t> blk;
    if (!m_fs->ext4Volume()->readInodeLogicalBlock(m_inode, 0, blk) || blk.empty()) {
        return QString();
    }

    if (!m_inode.isEncrypted) {
        const size_t len = static_cast<size_t>(
            std::min<uint64_t>(m_inode.fileSize, blk.size()));
        return QString::fromUtf8(reinterpret_cast<const char *>(blk.data()),
                                 static_cast<int>(len));
    }

    if (!m_cipher || blk.size() < 2U) {
        return QString();
    }
    /* Ext4 fscrypt symlink disk format: 2-byte LE ciphertext length + CTS ciphertext */
    uint16_t cipherLen = 0;
    std::memcpy(&cipherLen, blk.data(), sizeof(cipherLen));
    if (cipherLen == 0 || static_cast<size_t>(cipherLen) + 2U > blk.size()) {
        qWarning() << "Symlink data too large: " << cipherLen;
        return QString();
    }
    QByteArray plain;
    if (!m_cipher->decryptFilename(blk.data() + 2U, cipherLen, plain)) {
        qWarning() << "Failed decrypting symlink";
        return QString();
    }
    return QString::fromUtf8(plain.constData(), plain.size());
}

/* [VA: 0x14050a2b0 | MOBILeditForensic.exe.c:843270 | FUN_14050a2b0] */
size_t CTskFileInputStream::readAt(uint64_t offset, void *buf, size_t len)
{
    if (!m_isOpen || buf == nullptr || len == 0 || offset >= m_fileSize) {
        return 0;
    }

    if (m_inode.entryType == EFsEntryType::Symlink) {
        const QByteArray targetUtf8 = readSymlinkTarget().toUtf8();
        if (offset >= static_cast<uint64_t>(targetUtf8.size())) {
            return 0;
        }
        const size_t n = static_cast<size_t>(
            std::min<uint64_t>(len, static_cast<uint64_t>(targetUtf8.size()) - offset));
        std::memcpy(buf, targetUtf8.constData() + offset, n);
        return n;
    }

    tsk_min::CExt4Volume *vol = m_fs->ext4Volume();
    const uint32_t blkSize = vol->blockSize();
    const size_t clamped = static_cast<size_t>(std::min<uint64_t>(len, m_fileSize - offset));

    uint8_t *dst = static_cast<uint8_t *>(buf);
    size_t totalCopied = 0;
    std::vector<uint8_t> rawBlk;
    std::vector<uint8_t> plainBlk(blkSize, 0);

    while (totalCopied < clamped) {
        const uint64_t curByte = offset + totalCopied;
        const uint64_t lblk = curByte / blkSize;
        const size_t inBlkOff = static_cast<size_t>(curByte % blkSize);

        uint64_t physBlk = 0;
        bool isSparse = false;
        if (!m_inode.isInlineData) {
            if (!vol->mapLogicalBlock(m_inode, lblk, physBlk, isSparse)) {
                break;
            }
        }

        const uint8_t *srcBlockPtr = nullptr;
        if (!m_inode.isInlineData && (isSparse || physBlk == 0)) {
            std::memset(plainBlk.data(), 0, blkSize);
            srcBlockPtr = plainBlk.data();
        } else {
            if (!vol->readInodeLogicalBlock(m_inode, lblk, rawBlk)) {
                break;
            }
            if (m_inode.isEncrypted && !m_inode.isInlineData) {
                if (!m_cipher ||
                    !m_cipher->decryptContentBlock(rawBlk.data(),
                                                   blkSize,
                                                   lblk * blkSize,
                                                   lblk,
                                                   plainBlk.data(),
                                                   physBlk)) {
                    qWarning() << "Failed decrypting block: " << static_cast<uint64_t>(lblk);
                    return totalCopied;
                }
                srcBlockPtr = plainBlk.data();
            } else {
                srcBlockPtr = rawBlk.data();
            }
        }

        const size_t availInBlk = blkSize - inBlkOff;
        const size_t toCopy = std::min<size_t>(availInBlk, clamped - totalCopied);
        std::memcpy(dst + totalCopied, srcBlockPtr + inBlkOff, toCopy);
        totalCopied += toCopy;
    }

    return totalCopied;
}

/* ============================================================================
 * CTskFile
 * ============================================================================ */

/* [VA: 0x14046d5f0 | MOBILeditForensic.exe.c:735964 | FUN_14046d5f0] */
CTskFile::CTskFile(CTskFilesystem *fs, const QString &fileName, const CBasicMeta &metaInfo)
    : m_fs(fs),
      m_name(fileName),
      m_meta(metaInfo)
{}

CTskFile::~CTskFile() = default;

/* [VA: 0x14046cde0 | MOBILeditForensic.exe.c:735530 | FUN_14046cde0] */
std::shared_ptr<IDataStream> CTskFile::openStream()
{
    if (m_fs == nullptr) {
        return nullptr;
    }
    auto stream = std::make_shared<CTskFileInputStream>(
        m_fs, static_cast<uint32_t>(m_meta.inode()));
    if (!stream->open()) {
        return nullptr;
    }
    return stream;
}

QString CTskFile::symlinkTarget()
{
    if (!isSymlink() || m_fs == nullptr) {
        return QString();
    }
    CTskFileInputStream stream(m_fs, static_cast<uint32_t>(m_meta.inode()));
    if (!stream.open()) {
        return QString();
    }
    return stream.readSymlinkTarget();
}

/* ============================================================================
 * CTskDirectory
 * ============================================================================ */

/* [VA: 0x1404d9b40 | MOBILeditForensic.exe.c:809868 | FUN_1404d9b40] */
CTskDirectory::CTskDirectory(CTskFilesystem *fs,
                             const QString &dirName,
                             const CBasicMeta &metaInfo)
    : m_fs(fs),
      m_name(dirName),
      m_meta(metaInfo)
{}

CTskDirectory::~CTskDirectory() = default;

void CTskDirectory::invalidateChildren()
{
    m_children.clear();
    m_populated = false;
}

/* [VA: 0x1404daf20 | MOBILeditForensic.exe.c:810854 | FUN_1404daf20] */
std::vector<IFsEntry *> CTskDirectory::listEntries()
{
    ensurePopulated();
    std::vector<IFsEntry *> out;
    out.reserve(m_children.size());
    for (const auto &ch : m_children) {
        out.push_back(ch.get());
    }
    return out;
}

/* [VA: 0x1404dad10 | MOBILeditForensic.exe.c:810774 | FUN_1404dad10] */
IFsEntry *CTskDirectory::findByPath(const FsPathList &components)
{
    if (components.empty()) {
        return this;
    }
    ensurePopulated();
    const QString &head = components.front();
    for (const auto &ch : m_children) {
        if (ch->name() == head) {
            if (components.size() == 1U) {
                return ch.get();
            }
            if (!ch->isDirectory()) {
                return nullptr;
            }
            FsPathList tail(components.begin() + 1, components.end());
            return ch->findByPath(tail);
        }
    }
    return nullptr;
}

/* [VA: 0x1404db1d0 | MOBILeditForensic.exe.c:810998 | FUN_1404db1d0] */
void CTskDirectory::ensurePopulated()
{
    if (m_populated) {
        return;
    }
    m_populated = true;
    m_children.clear();

    if (m_fs == nullptr || m_fs->ext4Volume() == nullptr) {
        return;
    }

    tsk_min::CExt4Volume *vol = m_fs->ext4Volume();
    tsk_min::SExt4ParsedInode dirInode{};
    if (!vol->readInode(static_cast<uint32_t>(m_meta.inode()), dirInode)) {
        return;
    }

    std::shared_ptr<CFscryptInodeCipher> dirCipher;
    if (dirInode.isEncrypted) {
        dirCipher = m_fs->resolveInodeCipher(dirInode.ino, &dirInode);
    }

    std::vector<tsk_min::SExt4RawDirEntry> rawEntries;
    if (!vol->readDirectoryRaw(dirInode, rawEntries)) {
        return;
    }

    std::unordered_set<std::string> usedNames;
    int renameCounter = 1;

    for (const auto &rawEnt : rawEntries) {
        QString decodedName;
        if (dirInode.isEncrypted) {
            QByteArray plainName;
            if (dirCipher &&
                dirCipher->decryptFilename(rawEnt.rawName.constData(),
                                           static_cast<size_t>(rawEnt.rawName.size()),
                                           plainName)) {
                decodedName = QString::fromUtf8(plainName.constData(), plainName.size());
            } else {
                decodedName = CFscryptInodeCipher::encodeNoKeyFilename(
                    rawEnt.rawName.constData(),
                    static_cast<size_t>(rawEnt.rawName.size()));
            }
        } else {
            decodedName = QString::fromUtf8(rawEnt.rawName.constData(), rawEnt.rawName.size());
        }

        if (decodedName.isEmpty() || isFilteredTskPseudoName(decodedName)) {
            continue;
        }

        std::string keyUtf8 = fs_str::toUtf8Std(decodedName);
        if (usedNames.find(keyUtf8) != usedNames.end()) {
            decodedName = QString::fromLatin1("__mobiledit_renamed_%1")
                              .arg(static_cast<int64_t>(renameCounter++));
            keyUtf8 = fs_str::toUtf8Std(decodedName);
        }
        usedNames.insert(keyUtf8);

        tsk_min::SExt4ParsedInode childInode{};
        EFsEntryType childType = dirFileTypeFallback(rawEnt.fileType);
        uint64_t childSize = 0;
        int64_t mtime = 0;
        int64_t ctime = 0;
        int64_t atime = 0;
        int64_t crtime = 0;
        uint32_t mode = 0;
        uint32_t uid = 0;
        uint32_t gid = 0;
        bool childEnc = false;

        if (vol->readInode(rawEnt.inode, childInode)) {
            if (childInode.entryType != EFsEntryType::Unknown) {
                childType = childInode.entryType;
            }
            childSize = childInode.fileSize;
            mtime = childInode.disk.i_mtime;
            ctime = childInode.disk.i_ctime;
            atime = childInode.disk.i_atime;
            crtime = childInode.disk.i_crtime;
            mode = childInode.disk.i_mode;
            uid = childInode.uid;
            gid = childInode.gid;
            childEnc = childInode.isEncrypted;
        }

        CBasicMeta childMeta(childType,
                             rawEnt.inode,
                             static_cast<int64_t>(childSize),
                             mtime,
                             ctime,
                             atime,
                             crtime,
                             mode,
                             uid,
                             gid,
                             childEnc);

        if (childType == EFsEntryType::Directory) {
            m_children.push_back(std::make_unique<CTskDirectory>(m_fs, decodedName, childMeta));
        } else {
            m_children.push_back(std::make_unique<CTskFile>(m_fs, decodedName, childMeta));
        }
    }
}

/* ============================================================================
 * CTskFilesystem
 * ============================================================================ */

/* [VA: 0x14046ced0 | MOBILeditForensic.exe.c:735572 | FUN_14046ced0] */
CTskFilesystem::CTskFilesystem(std::shared_ptr<CTskImgInfoParent> imgInfo,
                               uint64_t partitionByteOffset,
                               std::shared_ptr<CFscryptKeyring> keyring)
    : IFileSystem(std::move(keyring)),
      m_imgInfo(std::move(imgInfo)),
      m_partitionOffset(partitionByteOffset)
{}

CTskFilesystem::CTskFilesystem(std::shared_ptr<IDataStream> stream,
                               uint64_t partitionByteOffset,
                               uint32_t sectorSize,
                               std::shared_ptr<CFscryptKeyring> keyring)
    : IFileSystem(std::move(keyring)),
      m_imgInfo(std::make_shared<CTskImgInfoBase>(std::move(stream), sectorSize)),
      m_partitionOffset(partitionByteOffset)
{}

CTskFilesystem::~CTskFilesystem() = default;

/* [VA: 0x14046e1d0 | MOBILeditForensic.exe.c:736560 | FUN_14046e1d0] */
bool CTskFilesystem::mount()
{
    m_rootDir.reset();
    m_cipherCache.clear();
    m_volume.reset();

    if (!m_imgInfo || !m_imgInfo->isOpen()) {
        return false;
    }

    auto vol = std::make_unique<tsk_min::CExt4Volume>(m_imgInfo, m_partitionOffset);
    if (!vol->open()) {
        return false;
    }

    /* Propagate Ext4 16-byte s_uuid to fscrypt keyring salt (FUN_14046b2e0) */
    if (m_keyring) {
        m_keyring->setVolumeUuid(vol->volumeUuid());
    }

    tsk_min::SExt4ParsedInode rootInode{};
    if (!vol->readInode(tsk_min::EXT4_ROOT_INO, rootInode) ||
        rootInode.entryType != EFsEntryType::Directory) {
        return false;
    }

    m_volume = std::move(vol);
    CBasicMeta rootMeta(EFsEntryType::Directory,
                        tsk_min::EXT4_ROOT_INO,
                        static_cast<int64_t>(rootInode.fileSize),
                        rootInode.disk.i_mtime,
                        rootInode.disk.i_ctime,
                        rootInode.disk.i_atime,
                        rootInode.disk.i_crtime,
                        rootInode.disk.i_mode,
                        rootInode.uid,
                        rootInode.gid,
                        rootInode.isEncrypted);
    m_rootDir = std::make_unique<CTskDirectory>(this, QString(), rootMeta);
    return true;
}

void CTskFilesystem::reload()
{
    m_cipherCache.clear();
    if (m_rootDir) {
        m_rootDir->invalidateChildren();
    } else {
        mount();
    }
}

IFsEntry *CTskFilesystem::rootEntry()
{
    return m_rootDir.get();
}

std::shared_ptr<CFscryptInodeCipher> CTskFilesystem::resolveInodeCipher(
    uint32_t ino,
    const tsk_min::SExt4ParsedInode *preloadedInode)
{
    if (!m_volume || !m_keyring) {
        return nullptr;
    }
    auto it = m_cipherCache.find(ino);
    if (it != m_cipherCache.end()) {
        return it->second;
    }

    tsk_min::SExt4ParsedInode localInode{};
    const tsk_min::SExt4ParsedInode *inodePtr = preloadedInode;
    if (inodePtr == nullptr) {
        if (!m_volume->readInode(ino, localInode)) {
            return nullptr;
        }
        inodePtr = &localInode;
    }

    std::vector<uint8_t> xattrCtx;
    if (!m_volume->readFscryptContext(*inodePtr, xattrCtx) || xattrCtx.empty()) {
        return nullptr;
    }

    auto cipher = m_keyring->createCipherFromXattr(xattrCtx.data(), xattrCtx.size(), ino);
    if (cipher && cipher->isValid()) {
        m_cipherCache[ino] = cipher;
    }
    return cipher;
}

} // namespace filesystem_library
