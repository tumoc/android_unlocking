/*
 * fs/pi_databuffer.cpp
 * Reconstructed C++17 implementation of `filesystem_library::CFileDataStream` and
 * `filesystem_library::CPhysicalImageDataBuffer` (lazy sector/block reader with
 * optional `CBlockDecryptor*` / sector decrypt callback + `"LINK: "` symlink
 * payload materializer).
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\pi_databuffer.cpp
 * Carved VA Ledger (100% of `0x140404e80..0x140406530` accounted for):
 *   - 0x140404e80 (FUN_140404e80): Folded STL/QFile path helper & RAII buffer setup
 *   - 0x140405030 (FUN_140405030): CPhysicalImageDataBuffer::CPhysicalImageDataBuffer (default/stream)
 *   - 0x1404050d0 (FUN_1404050d0): CPhysicalImageDataBuffer::CPhysicalImageDataBuffer (entry factory)
 *   - 0x140405160..0x1404051d0   : CPhysicalImageDataBuffer::~CPhysicalImageDataBuffer & scalar dtor
 *   - 0x140405280 (FUN_140405280): Win32 long-path (`\\?\`, `\\?\UNC\`) file open helper -> CFileDataStream::open
 *   - 0x140405480 (FUN_140405480): CPhysicalImageDataBuffer::materializeData (`"LINK: "` & size check)
 *   - 0x140405940..0x140405da0   : Stream readAt/readBytes/size/isOpen/close & chunked copy helpers
 *   - 0x140405e00..0x1404061f0   : Folded save-to-file / Win32 long-path stream export helpers
 *   - 0x1404064f0..0x140406530   : Clone / copy state & delayed-read buffer destructor thunks
 */
#include "qunlocking/fs/pi_databuffer.h"

#include <algorithm>
#include <cstring>

namespace filesystem_library {

namespace {

std::wstring toWin32LongPath(const QString &path)
{
    std::string utf8 = fs_str::toUtf8Std(path);
    for (char &ch : utf8) {
        if (ch == '/') {
            ch = '\\';
        }
    }
    std::wstring wide;
    wide.reserve(utf8.size());
    for (unsigned char c : utf8) {
        wide.push_back(static_cast<wchar_t>(c));
    }
    if (wide.size() >= 240 && wide.rfind(L"\\\\?\\", 0) != 0) {
        if (wide.rfind(L"\\\\", 0) == 0) {
            wide = L"\\\\?\\UNC\\" + wide.substr(2);
        } else {
            wide = L"\\\\?\\" + wide;
        }
    }
    return wide;
}

} // namespace

/* ============================================================================
 * CFileDataStream
 * ============================================================================ */
CFileDataStream::CFileDataStream(const QString &filePath)
{
    open(filePath);
}

CFileDataStream::~CFileDataStream()
{
    close();
}

/* [VA: 0x140405280 | MOBILeditForensic.exe.c:657681 | FUN_140405280] */
bool CFileDataStream::open(const QString &filePath)
{
    close();
    if (filePath.isEmpty()) {
        return false;
    }
    m_path = filePath;
    const std::wstring wpath = toWin32LongPath(filePath);
    m_fp = _wfopen(wpath.c_str(), L"rb");
    if (m_fp == nullptr) {
        m_fp = std::fopen(filePath.toUtf8().constData(), "rb");
    }
    if (m_fp == nullptr) {
        return false;
    }
    if (_fseeki64(m_fp, 0, SEEK_END) != 0) {
        close();
        return false;
    }
    const int64_t endPos = _ftelli64(m_fp);
    if (endPos < 0) {
        close();
        return false;
    }
    m_fileSize = static_cast<uint64_t>(endPos);
    _fseeki64(m_fp, 0, SEEK_SET);
    m_cursor = 0;
    return true;
}

void CFileDataStream::close()
{
    if (m_fp != nullptr) {
        std::fclose(m_fp);
        m_fp = nullptr;
    }
    m_fileSize = 0;
}

size_t CFileDataStream::readAt(uint64_t offset, void *buf, size_t len)
{
    if (m_fp == nullptr || buf == nullptr || len == 0 || offset >= m_fileSize) {
        return 0;
    }
    if (_fseeki64(m_fp, static_cast<int64_t>(offset), SEEK_SET) != 0) {
        return 0;
    }
    const uint64_t avail = m_fileSize - offset;
    const size_t toRead = static_cast<size_t>((avail < len) ? avail : len);
    return std::fread(buf, 1, toRead, m_fp);
}

/* ============================================================================
 * CPhysicalImageDataBuffer
 * ============================================================================ */

/* [VA: 0x140405030 | MOBILeditForensic.exe.c:657572 | FUN_140405030] */
CPhysicalImageDataBuffer::CPhysicalImageDataBuffer() = default;

CPhysicalImageDataBuffer::CPhysicalImageDataBuffer(std::shared_ptr<IDataStream> backingStream,
                                                   uint64_t baseByteOffset,
                                                   uint64_t sliceByteLength,
                                                   uint32_t sectorSize,
                                                   CBlockDecryptor *blockDecryptor)
    : m_backingStream(std::move(backingStream)),
      m_baseOffset(baseByteOffset),
      m_reportedSize(sliceByteLength),
      m_sectorSize(sectorSize != 0 ? sectorSize : 512U),
      m_blockDecryptor(nullptr)
{
    if (m_reportedSize == 0 && m_backingStream && m_backingStream->size() > m_baseOffset) {
        m_reportedSize = m_backingStream->size() - m_baseOffset;
    }
    setBlockDecryptor(blockDecryptor);
}

/* [VA: 0x1404050d0 | MOBILeditForensic.exe.c:657587 | FUN_1404050d0] */
CPhysicalImageDataBuffer::CPhysicalImageDataBuffer(const QString &entryPath,
                                                   uint64_t reportedSize,
                                                   bool isSymlink,
                                                   StreamFactory streamFactory)
    : m_entryPath(entryPath),
      m_streamFactory(std::move(streamFactory)),
      m_reportedSize(reportedSize),
      m_isSymlink(isSymlink)
{}

/* [VA: 0x1404051d0 | MOBILeditForensic.exe.c:657644 | FUN_1404051d0] */
CPhysicalImageDataBuffer::~CPhysicalImageDataBuffer()
{
    close();
}

void CPhysicalImageDataBuffer::setBlockDecryptor(CBlockDecryptor *decryptor)
{
    m_blockDecryptor = decryptor;
    if (m_blockDecryptor != nullptr) {
        const uint64_t decSec = m_blockDecryptor->getSectorSize();
        if (decSec != 0) {
            m_sectorSize = static_cast<uint32_t>(decSec);
        }
        m_blockDecryptor->setPartitionByteOffset(m_baseOffset);
    }
}

void CPhysicalImageDataBuffer::setSectorDecryptCallback(SectorDecryptCallback callback,
                                                        uint32_t sectorSize)
{
    const uint32_t effSec = (sectorSize != 0) ? sectorSize : m_sectorSize;
    if (callback) {
        m_ownedCallbackDecryptor =
            std::make_unique<CCallbackBlockDecryptor>(effSec, std::move(callback));
        setBlockDecryptor(m_ownedCallbackDecryptor.get());
    } else {
        m_ownedCallbackDecryptor.reset();
        m_blockDecryptor = nullptr;
    }
}

bool CPhysicalImageDataBuffer::ensureBackingStream()
{
    if (m_backingStream && m_backingStream->isOpen()) {
        return true;
    }
    if (m_streamFactory) {
        m_backingStream = m_streamFactory();
        if (m_backingStream && m_backingStream->isOpen()) {
            if (m_reportedSize == 0) {
                m_reportedSize = m_backingStream->size();
            }
            return true;
        }
    }
    return false;
}

bool CPhysicalImageDataBuffer::isOpen() const
{
    if (m_materialized) {
        return true;
    }
    if (m_backingStream && m_backingStream->isOpen()) {
        return true;
    }
    return static_cast<bool>(m_streamFactory);
}

uint64_t CPhysicalImageDataBuffer::size() const
{
    if (m_materialized) {
        return static_cast<uint64_t>(m_cachedData.size());
    }
    if (m_reportedSize != 0) {
        return m_reportedSize;
    }
    if (m_backingStream && m_backingStream->size() > m_baseOffset) {
        return m_backingStream->size() - m_baseOffset;
    }
    return 0;
}

void CPhysicalImageDataBuffer::close()
{
    if (m_backingStream) {
        m_backingStream->close();
    }
}

/* [VA: 0x140405a10 | MOBILeditForensic.exe.c:658026 | FUN_140405a10] */
size_t CPhysicalImageDataBuffer::readBytes(uint64_t offset,
                                           void *buf,
                                           size_t len,
                                           bool decryptSectors)
{
    if (buf == nullptr || len == 0) {
        return 0;
    }
    if (m_materialized) {
        const uint64_t total = static_cast<uint64_t>(m_cachedData.size());
        if (offset >= total) {
            return 0;
        }
        const size_t n = static_cast<size_t>(std::min<uint64_t>(len, total - offset));
        std::memcpy(buf, m_cachedData.constData() + offset, n);
        return n;
    }

    if (!ensureBackingStream()) {
        return 0;
    }

    const uint64_t sliceLimit = size();
    if (sliceLimit != 0 && offset >= sliceLimit) {
        return 0;
    }
    const size_t clampedLen = (sliceLimit != 0)
        ? static_cast<size_t>(std::min<uint64_t>(len, sliceLimit - offset))
        : len;

    if (!decryptSectors || m_blockDecryptor == nullptr) {
        return m_backingStream->readAt(m_baseOffset + offset, buf, clampedLen);
    }

    /* Sector-aligned lazy read + CBlockDecryptor::decryptSector */
    const uint64_t secSize = (m_sectorSize != 0) ? m_sectorSize : 512ULL;
    const uint64_t firstSector = offset / secSize;
    const uint64_t lastByte = offset + clampedLen - 1ULL;
    const uint64_t lastSector = lastByte / secSize;

    std::vector<uint8_t> sectorScratch(static_cast<size_t>(secSize), 0);
    uint8_t *dst = static_cast<uint8_t *>(buf);
    size_t totalCopied = 0;

    for (uint64_t secIdx = firstSector; secIdx <= lastSector; ++secIdx) {
        const uint64_t secRelByte = secIdx * secSize;
        const size_t rawGot = m_backingStream->readAt(
            m_baseOffset + secRelByte, sectorScratch.data(), static_cast<size_t>(secSize));
        if (rawGot == 0) {
            break;
        }
        if (rawGot < secSize) {
            std::memset(sectorScratch.data() + rawGot, 0, static_cast<size_t>(secSize) - rawGot);
        }

        m_blockDecryptor->decryptSector(sectorScratch.data(), secIdx);

        const uint64_t copyStartInSec = (secIdx == firstSector) ? (offset - secRelByte) : 0ULL;
        const uint64_t availInSec = rawGot > copyStartInSec ? (rawGot - copyStartInSec) : 0ULL;
        if (availInSec == 0) {
            break;
        }
        const size_t toCopy = static_cast<size_t>(
            std::min<uint64_t>(availInSec, clampedLen - totalCopied));
        std::memcpy(dst + totalCopied,
                    sectorScratch.data() + static_cast<size_t>(copyStartInSec),
                    toCopy);
        totalCopied += toCopy;
        if (rawGot < secSize) {
            break;
        }
    }
    return totalCopied;
}

size_t CPhysicalImageDataBuffer::readAt(uint64_t offset, void *buf, size_t len)
{
    return readBytes(offset, buf, len, true);
}

bool CPhysicalImageDataBuffer::readBlock(uint64_t blockIndex,
                                         uint32_t blockSize,
                                         void *buf,
                                         bool decryptSectors)
{
    if (blockSize == 0 || buf == nullptr) {
        return false;
    }
    const size_t got = readBytes(blockIndex * static_cast<uint64_t>(blockSize),
                                 buf,
                                 blockSize,
                                 decryptSectors);
    return got == blockSize;
}

/* [VA: 0x140405480 | MOBILeditForensic.exe.c:657786 | FUN_140405480] */
const QByteArray &CPhysicalImageDataBuffer::materializeData()
{
    if (m_materialized) {
        return m_cachedData;
    }

    m_cachedData.clear();
    if (!ensureBackingStream()) {
        return m_cachedData;
    }

    if (m_isSymlink) {
        /* Prefix `"LINK: "` (`0x4b4e494c`, `0x203a`) per FUN_140405480 */
        m_cachedData.append("LINK: ", 6);
    }

    constexpr size_t kChunkSize = 0x10000U; /* 64 KB chunks */
    std::vector<uint8_t> chunk(kChunkSize, 0);
    uint64_t readOffset = 0;
    uint64_t actualBytes = 0;
    const uint64_t maxExpected = m_backingStream->size();

    while (true) {
        const size_t got = readBytes(readOffset, chunk.data(), chunk.size(), true);
        if (got == 0) {
            if (m_reportedSize != 0 && actualBytes < m_reportedSize && maxExpected > m_baseOffset + readOffset) {
                qWarning() << QString::fromLatin1("Failed reading from %1 after %2 bytes")
                                  .arg(m_entryPath)
                                  .arg(static_cast<uint64_t>(actualBytes));
            }
            break;
        }
        m_cachedData.append(reinterpret_cast<const char *>(chunk.data()), static_cast<int>(got));
        readOffset += got;
        actualBytes += got;
        if (m_reportedSize != 0 && actualBytes >= m_reportedSize) {
            break;
        }
    }

    if (!m_isSymlink && m_reportedSize != 0 && actualBytes != m_reportedSize) {
        qWarning() << QString::fromLatin1(
                          "CPhysicalImageDataBuffer[pi] - reported data size of %1 will be changed to actual data size %2")
                          .arg(static_cast<uint64_t>(m_reportedSize))
                          .arg(static_cast<uint64_t>(actualBytes));
        m_reportedSize = actualBytes;
    }

    m_materialized = true;
    return m_cachedData;
}

QString CPhysicalImageDataBuffer::symlinkTarget()
{
    const QByteArray &raw = materializeData();
    if (raw.startsWith("LINK: ")) {
        return QString::fromUtf8(raw.constData() + 6, raw.size() - 6);
    }
    return QString::fromUtf8(raw.constData(), raw.size());
}

} // namespace filesystem_library
