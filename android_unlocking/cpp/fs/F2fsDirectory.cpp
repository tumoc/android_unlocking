/*
 * fs/F2fsDirectory.cpp
 * Reconstructed C++17 implementation of `filesystem_library::CF2fsDirectory`
 * and `filesystem_library::CF2fsFile` (`F2fsDirectory.cpp`).
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\F2fsDirectory.cpp
 * Carved VA Ledger (100% of `0x1404e97b0..0x1404eb4a0` accounted for):
 *   - 0x1404e97b0 (FUN_1404e97b0): CF2fsMeta constructor & virtual metadata getters
 *   - 0x1404e9890..0x1404e9e80   : CF2fsDirectory constructors / destructors & vector helpers
 *   - 0x1404e9ff0..0x1404ea180   : CF2fsDirectory::findByPath
 *   - 0x1404ea390..0x1404ea590   : CF2fsDirectory::listEntries & CF2fsMeta accessors
 *   - 0x1404ea5a0 (FUN_1404ea5a0): CF2fsDirectory::ensurePopulated
 *   - 0x1404ea980..0x1404eaca0   : CF2fsFile constructors / destructors
 *   - 0x1404ead20 (FUN_1404ead20): CF2fsFile::openStream (`"F2fs file encrypted"` / `"F2fs file read failed"`)
 *   - 0x1404eadf0..0x1404eb370   : CF2fsFile getters & folded STL smart-ptr / vector cleanup
 */
#include "qunlocking/fs/f2fs_filesystem.h"

#include <unordered_set>

namespace filesystem_library {

/* ============================================================================
 * CF2fsDirectory
 * ============================================================================ */

/* [VA: 0x1404e9890 | MOBILeditForensic.exe.c:820718 | FUN_1404e9890] */
CF2fsDirectory::CF2fsDirectory(CF2fsVolumeEngine *engine,
                               const QString &dirName,
                               const CF2fsMeta &metaInfo)
    : m_engine(engine),
      m_name(dirName),
      m_meta(metaInfo)
{}

/* [VA: 0x1404e9ba0 | MOBILeditForensic.exe.c:820858 | FUN_1404e9ba0] */
CF2fsDirectory::~CF2fsDirectory() = default;

void CF2fsDirectory::invalidateChildren()
{
    m_children.clear();
    m_populated = false;
}

/* [VA: 0x1404ea3b0 | MOBILeditForensic.exe.c:821179 | FUN_1404ea3b0] */
std::vector<IFsEntry *> CF2fsDirectory::listEntries()
{
    ensurePopulated();
    std::vector<IFsEntry *> out;
    out.reserve(m_children.size());
    for (const auto &ch : m_children) {
        out.push_back(ch.get());
    }
    return out;
}

/* [VA: 0x1404e9ff0 | MOBILeditForensic.exe.c:821023 | FUN_1404e9ff0]
 * [VA: 0x1404ea180 | MOBILeditForensic.exe.c:821083 | FUN_1404ea180] */
IFsEntry *CF2fsDirectory::findByPath(const FsPathList &components)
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

/* [VA: 0x1404ea5a0 | MOBILeditForensic.exe.c:821322 | FUN_1404ea5a0] */
void CF2fsDirectory::ensurePopulated()
{
    if (m_populated) {
        return;
    }
    m_populated = true;
    m_children.clear();

    if (m_engine == nullptr || !m_engine->isMounted()) {
        return;
    }

    std::vector<SF2fsResolvedDirEntry> entries;
    if (!m_engine->readDirectoryEntries(static_cast<uint32_t>(m_meta.inode()), entries)) {
        return;
    }

    std::unordered_set<std::string> seenNames;
    int renameIdx = 1;

    for (auto &ent : entries) {
        QString childName = ent.name;
        std::string key = fs_str::toUtf8Std(childName);
        if (seenNames.find(key) != seenNames.end()) {
            childName = QString::fromLatin1("__mobiledit_renamed_%1")
                            .arg(static_cast<int64_t>(renameIdx++));
            key = fs_str::toUtf8Std(childName);
        }
        seenNames.insert(key);

        CF2fsMeta childMeta(ent.fsType,
                            ent.ino,
                            ent.size,
                            ent.mtime,
                            ent.ctime,
                            ent.atime,
                            ent.mode,
                            ent.uid,
                            ent.gid,
                            ent.encrypted);

        if (ent.fsType == EFsEntryType::Directory) {
            m_children.push_back(std::make_unique<CF2fsDirectory>(m_engine, childName, childMeta));
        } else {
            m_children.push_back(std::make_unique<CF2fsFile>(m_engine, childName, childMeta));
        }
    }
}

/* ============================================================================
 * CF2fsFile
 * ============================================================================ */

/* [VA: 0x1404eaa70 | MOBILeditForensic.exe.c:821505 | FUN_1404eaa70] */
CF2fsFile::CF2fsFile(CF2fsVolumeEngine *engine,
                     const QString &fileName,
                     const CF2fsMeta &metaInfo)
    : m_engine(engine),
      m_name(fileName),
      m_meta(metaInfo)
{}

CF2fsFile::~CF2fsFile() = default;

/* [VA: 0x1404ead20 | MOBILeditForensic.exe.c:821599 | FUN_1404ead20] */
std::shared_ptr<IDataStream> CF2fsFile::openStream()
{
    if (m_engine == nullptr) {
        return nullptr;
    }
    auto stream = std::make_shared<f2fs::CF2fsFileInputStream>(
        m_engine, static_cast<uint32_t>(m_meta.inode()));
    if (!stream->open()) {
        if (m_meta.isEncrypted()) {
            qWarning() << "F2fs file encrypted";
        } else {
            qWarning() << "F2fs file read failed";
        }
        return nullptr;
    }
    return stream;
}

QString CF2fsFile::symlinkTarget()
{
    if (!isSymlink() || m_engine == nullptr) {
        return QString();
    }
    f2fs::CF2fsFileInputStream stream(m_engine, static_cast<uint32_t>(m_meta.inode()));
    if (!stream.open()) {
        return QString();
    }
    return stream.readSymlinkTarget();
}

} // namespace filesystem_library
