/*
 * fs/F2fsFileInputStream.cpp
 * Reconstructed C++17 implementation of `filesystem_library::f2fs::CF2fsFileInputStream`
 * — 4KB logical block mapper (inline data, direct `i_addr[]`, direct/indirect/double-indirect
 * `i_nid[5]`), sparse hole zero-fill, AES-256-XTS content block decryption, and
 * AES-256-CBC-CTS encrypted symlink target decryption.
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\F2fsFileInputStream.cpp
 * Carved VA Ledger (100% of `0x14050a940..0x14050bcb0` accounted for):
 *   - 0x14050a940 (FUN_14050a940): CF2fsFileInputStream::CF2fsFileInputStream
 *   - 0x14050a9a0..0x14050acf0   : Folded QHash/block-map & dtor helpers
 *   - 0x14050ad30 (FUN_14050ad30): CF2fsFileInputStream::loadInodeAndBuildMap (`"Encrypted file"`)
 *   - 0x14050afa0 (FUN_14050afa0): CF2fsFileInputStream::traverseNodeTree (`0x2B` / `0x35` / `0x43`)
 *   - 0x14050b1d0 (FUN_14050b1d0): Inode validation (`"Fs is null"`, `"Invalid nat entry"`,
 *                                  `"Invalid node block"`, `"Not a regular file nor link"`)
 *   - 0x14050b460..0x14050b570   : Folded stream state & hash cleanup helpers
 *   - 0x14050b580 (FUN_14050b580): CF2fsFileInputStream::open
 *   - 0x14050b680 (FUN_14050b680): CF2fsFileInputStream::readAt (multi-block cursor dispatch)
 *   - 0x14050b7c0 (FUN_14050b7c0): CF2fsFileInputStream::readLogicalBlock4K (`"Failed decrypting block: "`,
 *                                  `"Symlink data too large: "`, `"Failed decrypting symlink"`)
 *   - 0x14050bc80..0x14050bcb0   : CF2fsFileInputStream::size / close
 */
#include "qunlocking/fs/f2fs_filesystem.h"

#include <algorithm>
#include <cstring>

namespace filesystem_library {
namespace f2fs {

/* [VA: 0x14050a940 | MOBILeditForensic.exe.c:843666 | FUN_14050a940] */
CF2fsFileInputStream::CF2fsFileInputStream(CF2fsVolumeEngine *engine, uint32_t ino)
    : m_engine(engine),
      m_ino(ino)
{}

/* [VA: 0x14050ac60 | MOBILeditForensic.exe.c:843852 | FUN_14050ac60] */
CF2fsFileInputStream::~CF2fsFileInputStream()
{
    close();
}

void CF2fsFileInputStream::close()
{
    m_isOpen = false;
}

/* [VA: 0x14050afa0 | MOBILeditForensic.exe.c:844049 | FUN_14050afa0] */
void CF2fsFileInputStream::traverseNodeTree(int nodeType, uint32_t nid, uint64_t &logicalBlkIdx)
{
    const uint64_t maxLogicalBlks = (m_fileSize + F2FS_BLKSIZE - 1ULL) / F2FS_BLKSIZE;
    if (logicalBlkIdx >= maxLogicalBlks) {
        return;
    }

    /* nodeType codes from FUN_14050ad30 / FUN_14050afa0:
     *   0x2B = direct node (1018 block addresses)
     *   0x35 = single-indirect node (1018 direct node NIDs)
     *   0x43 = double-indirect node (1018 single-indirect node NIDs) */
    if (nid == 0) {
        if (nodeType == 0x2B) {
            logicalBlkIdx += DEF_ADDRS_PER_BLOCK;
        } else if (nodeType == 0x35) {
            logicalBlkIdx += static_cast<uint64_t>(NIDS_PER_BLOCK) * DEF_ADDRS_PER_BLOCK;
        } else if (nodeType == 0x43) {
            logicalBlkIdx += static_cast<uint64_t>(NIDS_PER_BLOCK) * NIDS_PER_BLOCK * DEF_ADDRS_PER_BLOCK;
        }
        return;
    }

    if (nodeType == 0x2B) {
        F2fsDirectNode dn{};
        if (!m_engine->readNodeByNid(nid, &dn)) {
            qWarning() << "Read failed.";
            logicalBlkIdx += DEF_ADDRS_PER_BLOCK;
            return;
        }
        for (uint32_t i = 0; i < DEF_ADDRS_PER_BLOCK && logicalBlkIdx < maxLogicalBlks; ++i) {
            const uint32_t addr = dn.addr[i];
            if (addr != 0 && addr != 0xFFFFFFFFU) {
                m_blockAddrMap[logicalBlkIdx] = addr;
            }
            ++logicalBlkIdx;
        }
        return;
    }

    F2fsIndirectNode ind{};
    if (!m_engine->readNodeByNid(nid, &ind)) {
        qWarning() << "Read failed.";
        return;
    }

    const int childType = (nodeType == 0x43) ? 0x35 : 0x2B;
    for (uint32_t i = 0; i < NIDS_PER_BLOCK && logicalBlkIdx < maxLogicalBlks; ++i) {
        traverseNodeTree(childType, ind.nid[i], logicalBlkIdx);
    }
}

/* [VA: 0x14050b1d0 | MOBILeditForensic.exe.c:844136 | FUN_14050b1d0]
 * [VA: 0x14050ad30 | MOBILeditForensic.exe.c:843917 | FUN_14050ad30] */
bool CF2fsFileInputStream::loadInodeAndBuildMap()
{
    m_blockAddrMap.clear();
    m_inlineData.clear();
    m_cipher.reset();

    if (m_engine == nullptr || !m_engine->isMounted()) {
        qWarning() << "Fs is null";
        return false;
    }

    F2fsNatEntry nat{};
    if (!m_engine->lookupNatEntry(m_ino, nat)) {
        qWarning() << "Invalid nat entry";
        return false;
    }

    F2fsInode inode{};
    if (!m_engine->readBlock(nat.block_addr, &inode, true)) {
        qWarning() << "Read failed.";
        return false;
    }

    if (inode.footer.nid != m_ino || inode.footer.ino != m_ino) {
        qWarning() << "Invalid node block";
        return false;
    }

    const uint16_t fmt = inode.i_mode & 0xF000U;
    if (fmt != 0x8000U && fmt != 0xA000U) {
        qWarning() << "Not a regular file nor link";
        return false;
    }

    m_isSymlink = (fmt == 0xA000U);
    m_isEncrypted = (inode.i_advise & FADVISE_ENCRYPT_BIT) != 0;
    m_isInlineData = (inode.i_inline & F2FS_INLINE_DATA) != 0;
    m_fileSize = inode.i_size;

    if (m_isEncrypted) {
        m_cipher = m_engine->resolveInodeCipher(m_ino, &inode);
        if (!m_cipher || !m_cipher->isValid()) {
            qWarning() << "Encrypted file";
            return false;
        }
    }

    if (m_isInlineData) {
        const uint32_t inlOff = CF2fsVolumeEngine::inlineDataOffset(inode);
        const uint32_t maxInl = CF2fsVolumeEngine::maxInlineDataBytes(inode);
        const size_t copyBytes = static_cast<size_t>(
            std::min<uint64_t>(m_fileSize,
                               (inlOff + maxInl <= sizeof(F2fsInode)) ? maxInl : 0U));
        const auto *rawInode = reinterpret_cast<const uint8_t *>(&inode);
        m_inlineData.assign(rawInode + inlOff, rawInode + inlOff + copyBytes);
        return true;
    }

    uint64_t logicalBlk = 0;
    const uint32_t directAddrs = CF2fsVolumeEngine::addrsPerInode(inode);
    const uint32_t extraWords = CF2fsVolumeEngine::extraIsizeBytes(inode) >> 2;
    const uint64_t maxLogicalBlks = (m_fileSize + F2FS_BLKSIZE - 1ULL) / F2FS_BLKSIZE;

    for (uint32_t i = 0;
         i < directAddrs && (extraWords + i) < DEF_ADDRS_PER_INODE && logicalBlk < maxLogicalBlks;
         ++i) {
        const uint32_t addr = inode.i_addr[extraWords + i];
        if (addr != 0 && addr != 0xFFFFFFFFU) {
            m_blockAddrMap[logicalBlk] = addr;
        }
        ++logicalBlk;
    }

    for (int n = 0; n < 5 && logicalBlk < maxLogicalBlks; ++n) {
        const int nodeType = (n < 2) ? 0x2B : ((n < 4) ? 0x35 : 0x43);
        traverseNodeTree(nodeType, inode.i_nid[n], logicalBlk);
    }

    return true;
}

/* [VA: 0x14050b580 | MOBILeditForensic.exe.c:844296 | FUN_14050b580] */
bool CF2fsFileInputStream::open()
{
    m_isOpen = false;
    if (!loadInodeAndBuildMap()) {
        return false;
    }
    m_cursor = 0;
    m_isOpen = true;

    if (m_isSymlink && m_isEncrypted) {
        const QByteArray utf8 = readSymlinkTarget().toUtf8();
        m_fileSize = static_cast<uint64_t>(utf8.size());
    }
    return true;
}

/* [VA: 0x14050b7c0 | MOBILeditForensic.exe.c:844426 | FUN_14050b7c0] */
bool CF2fsFileInputStream::readLogicalBlock4K(uint64_t logicalBlkIdx,
                                              uint8_t outBlock4096[F2FS_BLKSIZE],
                                              size_t &outValidBytes)
{
    std::memset(outBlock4096, 0, F2FS_BLKSIZE);
    outValidBytes = F2FS_BLKSIZE;

    if (!m_isOpen) {
        return false;
    }

    if (m_isInlineData) {
        if (logicalBlkIdx != 0) {
            outValidBytes = 0;
            return false;
        }
        const size_t n = std::min<size_t>(m_inlineData.size(), F2FS_BLKSIZE);
        if (n > 0) {
            std::memcpy(outBlock4096, m_inlineData.data(), n);
        }
        outValidBytes = n;
        return true;
    }

    auto it = m_blockAddrMap.find(logicalBlkIdx);
    if (it == m_blockAddrMap.end() || it->second == 0) {
        /* Sparse hole -> 4096 zero bytes */
        return true;
    }

    uint8_t rawDiskBlk[F2FS_BLKSIZE]{};
    if (!m_engine->readBlock(it->second, rawDiskBlk, true)) {
        return false;
    }

    if (!m_isEncrypted) {
        std::memcpy(outBlock4096, rawDiskBlk, F2FS_BLKSIZE);
        return true;
    }

    if (!m_cipher) {
        return false;
    }

    if (m_isSymlink) {
        /* Encrypted symlink payload: 2-byte LE ciphertext length + AES-256-CBC-CTS ciphertext */
        uint16_t symCipherLen = 0;
        std::memcpy(&symCipherLen, rawDiskBlk, sizeof(symCipherLen));
        if (symCipherLen == 0 || static_cast<size_t>(symCipherLen) + 2U > F2FS_BLKSIZE) {
            qWarning() << "Symlink data too large: " << symCipherLen << " / " << F2FS_BLKSIZE;
            return false;
        }
        QByteArray plainSym;
        if (!m_cipher->decryptFilename(rawDiskBlk + 2U, symCipherLen, plainSym)) {
            qWarning() << "Failed decrypting symlink";
            return false;
        }
        const size_t copyLen = std::min<size_t>(static_cast<size_t>(plainSym.size()), F2FS_BLKSIZE);
        std::memcpy(outBlock4096, plainSym.constData(), copyLen);
        outValidBytes = copyLen;
        return true;
    }

    if (!m_cipher->decryptContentBlock(rawDiskBlk,
                                       F2FS_BLKSIZE,
                                       logicalBlkIdx * F2FS_BLKSIZE,
                                       logicalBlkIdx,
                                       outBlock4096)) {
        qWarning() << "Failed decrypting block: " << static_cast<uint64_t>(logicalBlkIdx);
        return false;
    }

    return true;
}

QString CF2fsFileInputStream::readSymlinkTarget()
{
    if (!m_isOpen || !m_isSymlink) {
        return QString();
    }
    uint8_t blk[F2FS_BLKSIZE]{};
    size_t validBytes = 0;
    if (!readLogicalBlock4K(0, blk, validBytes)) {
        return QString();
    }
    const size_t len = m_isEncrypted
        ? validBytes
        : static_cast<size_t>(std::min<uint64_t>(m_fileSize, validBytes));
    return QString::fromUtf8(reinterpret_cast<const char *>(blk), static_cast<int>(len));
}

/* [VA: 0x14050b680 | MOBILeditForensic.exe.c:844367 | FUN_14050b680] */
size_t CF2fsFileInputStream::readAt(uint64_t offset, void *buf, size_t len)
{
    if (!m_isOpen || buf == nullptr || len == 0 || offset >= m_fileSize) {
        return 0;
    }

    const size_t clamped = static_cast<size_t>(std::min<uint64_t>(len, m_fileSize - offset));
    uint8_t *dst = static_cast<uint8_t *>(buf);
    size_t totalCopied = 0;
    uint8_t blkBuf[F2FS_BLKSIZE]{};

    while (totalCopied < clamped) {
        const uint64_t curPos = offset + totalCopied;
        const uint64_t lblk = curPos / F2FS_BLKSIZE;
        const size_t inBlkOff = static_cast<size_t>(curPos % F2FS_BLKSIZE);

        size_t validBytes = 0;
        if (!readLogicalBlock4K(lblk, blkBuf, validBytes) || validBytes <= inBlkOff) {
            break;
        }

        const size_t avail = validBytes - inBlkOff;
        const size_t toCopy = std::min<size_t>(avail, clamped - totalCopied);
        std::memcpy(dst + totalCopied, blkBuf + inBlkOff, toCopy);
        totalCopied += toCopy;
    }

    return totalCopied;
}

} // namespace f2fs
} // namespace filesystem_library
