/*
 * fs/TskImageInfoInputStream.cpp
 * Reconstructed C++17 implementation of `filesystem_library::CTskImageInfoInputStream`
 * (4096-byte filesystem block reader over `CTskImgInfoParent` or `IDataStream`).
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\TskImageInfoInputStream.cpp
 * Carved VA Ledger (100% of `0x14046f740..0x14046f8f0` accounted for):
 *   - 0x14046f740 (FUN_14046f740): CTskImageInfoInputStream::CTskImageInfoInputStream & dtor
 *   - 0x14046f7d0 (FUN_14046f7d0): CTskImageInfoInputStream::readBlock4K (`"Reading after end of partition"`)
 */
#include "qunlocking/fs/f2fs_filesystem.h"
#include "qunlocking/fs/tsk_filesystem.h"

namespace filesystem_library {

/* [VA: 0x14046f740 | MOBILeditForensic.exe.c:737710 | FUN_14046f740] */
CTskImageInfoInputStream::CTskImageInfoInputStream(std::shared_ptr<CTskImgInfoParent> imgInfo,
                                                   uint64_t partitionByteOffset)
    : m_imgInfo(std::move(imgInfo)),
      m_partitionOffset(partitionByteOffset)
{}

CTskImageInfoInputStream::CTskImageInfoInputStream(std::shared_ptr<IDataStream> rawStream,
                                                   uint64_t partitionByteOffset)
    : m_rawStream(std::move(rawStream)),
      m_partitionOffset(partitionByteOffset)
{}

CTskImageInfoInputStream::~CTskImageInfoInputStream() = default;

uint64_t CTskImageInfoInputStream::partitionSize() const
{
    uint64_t backingSize = 0;
    if (m_imgInfo && m_imgInfo->isOpen()) {
        backingSize = m_imgInfo->size();
    } else if (m_rawStream && m_rawStream->isOpen()) {
        backingSize = m_rawStream->size();
    }
    return (backingSize > m_partitionOffset) ? (backingSize - m_partitionOffset) : 0ULL;
}

/* [VA: 0x14046f7d0 | MOBILeditForensic.exe.c:737755 | FUN_14046f7d0] */
bool CTskImageInfoInputStream::readBlock4K(void *outBuf4096, uint64_t blockIdx, bool decrypt)
{
    if (outBuf4096 == nullptr) {
        return false;
    }

    const uint64_t byteOffset = m_partitionOffset + blockIdx * F2FS_BLKSIZE;
    if (m_imgInfo) {
        if (!m_imgInfo->isOpen()) {
            return false;
        }
        if (byteOffset + F2FS_BLKSIZE > m_imgInfo->size()) {
            qWarning() << "Reading after end of partition";
            return false;
        }
        return m_imgInfo->read(byteOffset, outBuf4096, F2FS_BLKSIZE, decrypt) ==
               static_cast<int64_t>(F2FS_BLKSIZE);
    }

    if (m_rawStream) {
        if (!m_rawStream->isOpen()) {
            return false;
        }
        if (byteOffset + F2FS_BLKSIZE > m_rawStream->size()) {
            qWarning() << "Reading after end of partition";
            return false;
        }
        return m_rawStream->readAt(byteOffset, outBuf4096, F2FS_BLKSIZE) == F2FS_BLKSIZE;
    }

    return false;
}

} // namespace filesystem_library
