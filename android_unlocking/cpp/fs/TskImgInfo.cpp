/*
 * fs/TskImgInfo.cpp
 * Reconstructed C++17 implementation of `filesystem_library::CTskImgInfoBase`,
 * `CTskImgInfo`, `CTskImgInfoDm` (Android `super` device-mapper linear extents),
 * and `CTskImgInfoFde` (sector-aligned FDE / FBE-metadata block decryptor reader).
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\TskImgInfo.cpp
 * Carved VA Ledger (100% of `0x1403f19d0..0x1403f36d0` accounted for):
 *   - 0x1403f19d0 (FUN_1403f19d0): CTskImgInfo::CTskImgInfo (sub-partition view ctor)
 *   - 0x1403f1b70 (FUN_1403f1b70): CTskImgInfoDm::CTskImgInfoDm (DM linear extent ctor)
 *   - 0x1403f1ca0 (FUN_1403f1ca0): CTskImgInfoFde::CTskImgInfoFde (FDE sector reader ctor)
 *   - 0x1403f1df0..0x1403f2c90   : CTskImgInfoBase ctor, shared_ptr/vector boilerplate & dtors
 *   - 0x1403f2ca0..0x1403f2df0   : sectorSize / size / isOpen / close (`"Img is closed"` guards)
 *   - 0x1403f2e70..0x1403f2f60   : Folded DM extent lookup & vector helper thunks
 *   - 0x1403f3040 (FUN_1403f3040): CTskImgInfo::read
 *   - 0x1403f30c0 (FUN_1403f30c0): CTskImgInfoBase::read
 *   - 0x1403f3150 (FUN_1403f3150): CTskImgInfoParent closed-image read guard
 *   - 0x1403f31e0 (FUN_1403f31e0): CTskImgInfoDm::read
 *   - 0x1403f3370 (FUN_1403f3370): CTskImgInfoFde::read (sector-aligned CBlockDecryptor::decryptSector)
 *   - 0x1403f3680 (FUN_1403f3680): CTskImgInfoFde::setBlockDecryptor
 *   - 0x1403f36c0..0x1403f36d0   : CTskImgInfoFde::blockDecryptor & partitionOffset getters
 */
#include "qunlocking/fs/tsk_filesystem.h"

#include <algorithm>
#include <cstring>

namespace filesystem_library {

/* ============================================================================
 * CTskImgInfoBase
 * ============================================================================ */

/* [VA: 0x1403f2260 | MOBILeditForensic.exe.c:642937 | FUN_1403f2260] */
CTskImgInfoBase::CTskImgInfoBase(std::shared_ptr<IDataStream> stream, uint32_t sectorSize)
    : m_stream(std::move(stream)),
      m_sectorSize(sectorSize != 0 ? sectorSize : 512U),
      m_closed(!m_stream || !m_stream->isOpen())
{}

CTskImgInfoBase::CTskImgInfoBase(const QString &imagePath, uint32_t sectorSize)
    : m_stream(std::make_shared<CFileDataStream>(imagePath)),
      m_sectorSize(sectorSize != 0 ? sectorSize : 512U),
      m_closed(!m_stream || !m_stream->isOpen())
{}

/* [VA: 0x1403f20a0 | MOBILeditForensic.exe.c:642846 | FUN_1403f20a0] */
CTskImgInfoBase::~CTskImgInfoBase()
{
    close();
}

bool CTskImgInfoBase::isOpen() const
{
    return !m_closed && m_stream != nullptr && m_stream->isOpen();
}

void CTskImgInfoBase::close()
{
    m_closed = true;
    if (m_stream) {
        m_stream->close();
    }
}

/* [VA: 0x1403f2cf0 | MOBILeditForensic.exe.c:643535 | FUN_1403f2cf0] */
uint64_t CTskImgInfoBase::size() const
{
    if (!isOpen()) {
        qWarning() << "Img is closed";
        return 0;
    }
    return m_stream->size();
}

/* [VA: 0x1403f30c0 | MOBILeditForensic.exe.c:643729 | FUN_1403f30c0] */
int64_t CTskImgInfoBase::read(uint64_t byteOffset, void *buf, size_t len, bool /*decrypt*/)
{
    if (!isOpen()) {
        qWarning() << "Img is closed";
        return -1;
    }
    if (buf == nullptr || len == 0) {
        return 0;
    }
    return static_cast<int64_t>(m_stream->readAt(byteOffset, buf, len));
}

/* ============================================================================
 * CTskImgInfo (Sub-partition / slice view)
 * ============================================================================ */

/* [VA: 0x1403f19d0 | MOBILeditForensic.exe.c:642432 | FUN_1403f19d0] */
CTskImgInfo::CTskImgInfo(std::shared_ptr<CTskImgInfoParent> parent,
                         uint64_t byteOffset,
                         uint64_t byteLength,
                         uint32_t sectorSizeOverride)
    : m_parent(std::move(parent)),
      m_byteOffset(byteOffset),
      m_byteLength(byteLength),
      m_sectorSize(sectorSizeOverride)
{
    if (m_parent && m_parent->isOpen()) {
        if (m_sectorSize == 0) {
            m_sectorSize = m_parent->sectorSize();
        }
        const uint64_t parentSz = m_parent->size();
        if (m_byteLength == 0 && parentSz > m_byteOffset) {
            m_byteLength = parentSz - m_byteOffset;
        }
        m_closed = false;
    } else {
        if (m_sectorSize == 0) {
            m_sectorSize = 512U;
        }
        m_closed = true;
    }
}

/* [VA: 0x1403f2030 | MOBILeditForensic.exe.c:642811 | FUN_1403f2030] */
CTskImgInfo::~CTskImgInfo() = default;

bool CTskImgInfo::isOpen() const
{
    return !m_closed && m_parent != nullptr && m_parent->isOpen();
}

void CTskImgInfo::close()
{
    m_closed = true;
}

/* [VA: 0x1403f2d70 | MOBILeditForensic.exe.c:643561 | FUN_1403f2d70] */
uint64_t CTskImgInfo::size() const
{
    if (!isOpen()) {
        qWarning() << "Img is closed";
        return 0;
    }
    return m_byteLength;
}

/* [VA: 0x1403f2ca0 | MOBILeditForensic.exe.c:643499 | FUN_1403f2ca0] */
uint32_t CTskImgInfo::sectorSize() const
{
    return (m_sectorSize != 0) ? m_sectorSize : (m_parent ? m_parent->sectorSize() : 512U);
}

/* [VA: 0x1403f3040 | MOBILeditForensic.exe.c:643701 | FUN_1403f3040] */
int64_t CTskImgInfo::read(uint64_t byteOffset, void *buf, size_t len, bool decrypt)
{
    if (!isOpen()) {
        qWarning() << "Img is closed";
        return -1;
    }
    if (buf == nullptr || len == 0 || byteOffset >= m_byteLength) {
        return 0;
    }
    const size_t clamped = static_cast<size_t>(
        std::min<uint64_t>(len, m_byteLength - byteOffset));
    return m_parent->read(m_byteOffset + byteOffset, buf, clamped, decrypt);
}

/* ============================================================================
 * CTskImgInfoDm (Device-Mapper linear extent concatenation)
 * ============================================================================ */

/* [VA: 0x1403f1b70 | MOBILeditForensic.exe.c:642523 | FUN_1403f1b70] */
CTskImgInfoDm::CTskImgInfoDm(std::shared_ptr<CTskImgInfoParent> parent,
                             std::vector<SDmLinearExtent> extents,
                             uint32_t sectorSizeOverride)
    : m_parent(std::move(parent)),
      m_extents(std::move(extents)),
      m_sectorSize(sectorSizeOverride)
{
    std::sort(m_extents.begin(), m_extents.end(),
              [](const SDmLinearExtent &a, const SDmLinearExtent &b) {
                  return a.logicalOffset < b.logicalOffset;
              });
    m_totalSize = 0;
    for (const auto &ext : m_extents) {
        const uint64_t endOff = ext.logicalOffset + ext.byteLength;
        if (endOff > m_totalSize) {
            m_totalSize = endOff;
        }
    }
    if (m_sectorSize == 0) {
        m_sectorSize = m_parent ? m_parent->sectorSize() : 512U;
    }
    m_closed = (!m_parent || !m_parent->isOpen());
}

CTskImgInfoDm::~CTskImgInfoDm() = default;

bool CTskImgInfoDm::isOpen() const
{
    return !m_closed && m_parent != nullptr && m_parent->isOpen();
}

void CTskImgInfoDm::close()
{
    m_closed = true;
}

uint32_t CTskImgInfoDm::sectorSize() const
{
    return (m_sectorSize != 0) ? m_sectorSize : (m_parent ? m_parent->sectorSize() : 512U);
}

/* [VA: 0x1403f31e0 | MOBILeditForensic.exe.c:643782 | FUN_1403f31e0] */
int64_t CTskImgInfoDm::read(uint64_t byteOffset, void *buf, size_t len, bool decrypt)
{
    if (!isOpen()) {
        qWarning() << "Img is closed";
        return -1;
    }
    if (buf == nullptr || len == 0 || byteOffset >= m_totalSize) {
        return 0;
    }

    const size_t clamped = static_cast<size_t>(
        std::min<uint64_t>(len, m_totalSize - byteOffset));
    uint8_t *dst = static_cast<uint8_t *>(buf);
    size_t done = 0;

    while (done < clamped) {
        const uint64_t curLog = byteOffset + done;
        const size_t rem = clamped - done;

        const SDmLinearExtent *hit = nullptr;
        uint64_t nextExtentStart = m_totalSize;

        for (const auto &ext : m_extents) {
            if (curLog >= ext.logicalOffset && curLog < ext.logicalOffset + ext.byteLength) {
                hit = &ext;
                break;
            }
            if (ext.logicalOffset > curLog && ext.logicalOffset < nextExtentStart) {
                nextExtentStart = ext.logicalOffset;
            }
        }

        if (hit == nullptr) {
            /* Unmapped zero hole inside DM table */
            const size_t zeroSpan = static_cast<size_t>(
                std::min<uint64_t>(rem, nextExtentStart - curLog));
            if (zeroSpan == 0) {
                break;
            }
            std::memset(dst + done, 0, zeroSpan);
            done += zeroSpan;
            continue;
        }

        const uint64_t inExtOff = curLog - hit->logicalOffset;
        const size_t chunk = static_cast<size_t>(
            std::min<uint64_t>(rem, hit->byteLength - inExtOff));
        const int64_t got = m_parent->read(hit->physicalOffset + inExtOff,
                                           dst + done,
                                           chunk,
                                           decrypt);
        if (got <= 0) {
            break;
        }
        done += static_cast<size_t>(got);
        if (static_cast<size_t>(got) < chunk) {
            break;
        }
    }

    return static_cast<int64_t>(done);
}

/* ============================================================================
 * CTskImgInfoFde (Sector-aligned FDE / FBE-metadata decrypting reader)
 * ============================================================================ */

/* [VA: 0x1403f1ca0 | MOBILeditForensic.exe.c:642589 | FUN_1403f1ca0] */
CTskImgInfoFde::CTskImgInfoFde(std::shared_ptr<CTskImgInfoParent> parent,
                               uint64_t partitionByteOffset,
                               uint64_t partitionByteLength,
                               CBlockDecryptor *decryptor)
    : CTskImgInfo(std::move(parent), partitionByteOffset, partitionByteLength, 0)
{
    setBlockDecryptor(decryptor);
}

CTskImgInfoFde::~CTskImgInfoFde() = default;

/* [VA: 0x1403f3680 | MOBILeditForensic.exe.c:643956 | FUN_1403f3680] */
void CTskImgInfoFde::setBlockDecryptor(CBlockDecryptor *decryptor)
{
    m_decryptor = decryptor;
    if (m_decryptor != nullptr) {
        const uint64_t decSec = m_decryptor->getSectorSize();
        if (decSec != 0) {
            m_sectorSize = static_cast<uint32_t>(decSec);
        }
        m_decryptor->setPartitionByteOffset(m_byteOffset);
    }
}

/* [VA: 0x1403f3370 | MOBILeditForensic.exe.c:643856 | FUN_1403f3370] */
int64_t CTskImgInfoFde::read(uint64_t byteOffset, void *buf, size_t len, bool decrypt)
{
    if (!isOpen()) {
        qWarning() << "Img is closed";
        return -1;
    }
    if (buf == nullptr || len == 0 || byteOffset >= m_byteLength) {
        return 0;
    }

    const size_t clamped = static_cast<size_t>(
        std::min<uint64_t>(len, m_byteLength - byteOffset));

    if (!decrypt || m_decryptor == nullptr) {
        return m_parent->read(m_byteOffset + byteOffset, buf, clamped, false);
    }

    const uint64_t secSize = (m_decryptor->getSectorSize() != 0)
        ? m_decryptor->getSectorSize()
        : 512ULL;
    const uint64_t firstSec = byteOffset / secSize;
    const uint64_t lastSec = (byteOffset + clamped - 1ULL) / secSize;

    std::vector<uint8_t> secBuf(static_cast<size_t>(secSize), 0);
    uint8_t *dst = static_cast<uint8_t *>(buf);
    size_t totalCopied = 0;

    for (uint64_t secIdx = firstSec; secIdx <= lastSec; ++secIdx) {
        const uint64_t secRelByte = secIdx * secSize;
        const int64_t rawGot = m_parent->read(
            m_byteOffset + secRelByte, secBuf.data(), static_cast<size_t>(secSize), false);
        if (rawGot <= 0) {
            break;
        }
        if (static_cast<uint64_t>(rawGot) < secSize) {
            std::memset(secBuf.data() + rawGot, 0, static_cast<size_t>(secSize) - static_cast<size_t>(rawGot));
        }

        m_decryptor->decryptSector(secBuf.data(), secIdx);

        const uint64_t inSecStart = (secIdx == firstSec) ? (byteOffset - secRelByte) : 0ULL;
        const uint64_t avail = (static_cast<uint64_t>(rawGot) > inSecStart)
            ? (static_cast<uint64_t>(rawGot) - inSecStart)
            : 0ULL;
        if (avail == 0) {
            break;
        }
        const size_t toCopy = static_cast<size_t>(
            std::min<uint64_t>(avail, clamped - totalCopied));
        std::memcpy(dst + totalCopied, secBuf.data() + static_cast<size_t>(inSecStart), toCopy);
        totalCopied += toCopy;
        if (static_cast<uint64_t>(rawGot) < secSize) {
            break;
        }
    }

    return static_cast<int64_t>(totalCopied);
}

} // namespace filesystem_library
