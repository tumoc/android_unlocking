/*
 * include/qunlocking/fs/pi_databuffer.h
 * Reconstructed C++17 declarations for physical image data streams, sector/block
 * decryptor interface (ABI-matched with BlockDecryptor.cpp), and lazy sector-aligned
 * data buffer `filesystem_library::CPhysicalImageDataBuffer`.
 *
 * Original unit: qme\src\qunlocking\fs\pi_databuffer.cpp (0x140404e80..0x140406530)
 */
#ifndef MOBILEDIT_QUNLOCKING_FS_PI_DATABUFFER_H
#define MOBILEDIT_QUNLOCKING_FS_PI_DATABUFFER_H

#include "qunlocking/qt_ghidra_compat.h"
#include "../../../../include/android_unlocking_structs.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace filesystem_library {

using FsPathList = std::vector<QString>;

namespace fs_str {

inline std::string toUtf8Std(const QString &s)
{
    const QByteArray ba = s.toUtf8();
    if (ba.isEmpty() || ba.constData() == nullptr) {
        return std::string();
    }
    return std::string(ba.constData(), static_cast<size_t>(ba.size()));
}

inline QString fromUtf8Std(const std::string &s)
{
    if (s.empty()) {
        return QString();
    }
    return QString::fromUtf8(s.data(), static_cast<int>(s.size()));
}

inline QString concat(const QString &a, const QString &b)
{
    QString out = a;
    out += b;
    return out;
}

inline QString toLower(const QString &s)
{
    std::string u = toUtf8Std(s);
    for (char &c : u) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return fromUtf8Std(u);
}

inline QString trimmed(const QString &s)
{
    const std::string u = toUtf8Std(s);
    size_t b = 0;
    while (b < u.size() && std::isspace(static_cast<unsigned char>(u[b]))) {
        ++b;
    }
    size_t e = u.size();
    while (e > b && std::isspace(static_cast<unsigned char>(u[e - 1U]))) {
        --e;
    }
    return fromUtf8Std(u.substr(b, e - b));
}

inline bool startsWith(const QString &s, const char *prefix)
{
    if (prefix == nullptr) {
        return false;
    }
    const std::string u = toUtf8Std(s);
    const size_t plen = std::strlen(prefix);
    return u.size() >= plen && std::memcmp(u.data(), prefix, plen) == 0;
}

inline bool startsWith(const QString &s, const QString &prefix)
{
    const std::string u = toUtf8Std(s);
    const std::string p = toUtf8Std(prefix);
    return u.size() >= p.size() && std::memcmp(u.data(), p.data(), p.size()) == 0;
}

inline bool endsWith(const QString &s, const char *suffix)
{
    if (suffix == nullptr) {
        return false;
    }
    const std::string u = toUtf8Std(s);
    const size_t slen = std::strlen(suffix);
    return u.size() >= slen && std::memcmp(u.data() + (u.size() - slen), suffix, slen) == 0;
}

inline std::vector<QString> splitChar(const QString &s, char delim, bool skipEmpty = true)
{
    const std::string u = toUtf8Std(s);
    std::vector<QString> out;
    size_t start = 0;
    while (start <= u.size()) {
        size_t pos = u.find(delim, start);
        if (pos == std::string::npos) {
            pos = u.size();
        }
        if (pos > start || !skipEmpty) {
            out.push_back(fromUtf8Std(u.substr(start, pos - start)));
        }
        if (pos == u.size()) {
            break;
        }
        start = pos + 1U;
    }
    return out;
}

inline std::vector<QString> splitPath(const QString &unixPath)
{
    const std::vector<QString> raw = splitChar(unixPath, '/', true);
    std::vector<QString> cleaned;
    for (const QString &seg : raw) {
        const std::string u = toUtf8Std(seg);
        if (u.empty() || u == ".") {
            continue;
        }
        if (u == "..") {
            if (!cleaned.empty()) {
                cleaned.pop_back();
            }
            continue;
        }
        cleaned.push_back(seg);
    }
    return cleaned;
}

inline QString fromUtf16LeUnits(const uint16_t *units, size_t maxUnits)
{
    std::string utf8;
    for (size_t i = 0; i < maxUnits && units[i] != 0; ++i) {
        uint32_t cp = units[i];
        if (cp >= 0xD800U && cp <= 0xDBFFU && (i + 1U) < maxUnits) {
            const uint32_t low = units[i + 1U];
            if (low >= 0xDC00U && low <= 0xDFFFU) {
                cp = 0x10000U + (((cp - 0xD800U) << 10) | (low - 0xDC00U));
                ++i;
            }
        }
        if (cp < 0x80U) {
            utf8.push_back(static_cast<char>(cp));
        } else if (cp < 0x800U) {
            utf8.push_back(static_cast<char>(0xC0U | (cp >> 6)));
            utf8.push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
        } else if (cp < 0x10000U) {
            utf8.push_back(static_cast<char>(0xE0U | (cp >> 12)));
            utf8.push_back(static_cast<char>(0x80U | ((cp >> 6) & 0x3FU)));
            utf8.push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
        } else {
            utf8.push_back(static_cast<char>(0xF0U | (cp >> 18)));
            utf8.push_back(static_cast<char>(0x80U | ((cp >> 12) & 0x3FU)));
            utf8.push_back(static_cast<char>(0x80U | ((cp >> 6) & 0x3FU)));
            utf8.push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
        }
    }
    return fromUtf8Std(utf8);
}

} // namespace fs_str

/* ============================================================================
 * CBlockDecryptor — ABI-exact declaration matching BlockDecryptor.cpp
 *   +0x00: vftable (slot 0 = decryptSector(void *sectorBuf, uint64_t sectorIndex))
 *   +0x08: uint64_t      m_sectorSize       (0x200 FDE / 0x1000 FBE metadata)
 *   +0x10: int64_t       m_mtkPartitionLba  (MediaTek physical partition start LBA)
 *   +0x18: MsvcStdString m_masterKey        (0x20 B raw disk/metadata key)
 * ============================================================================ */
class CBlockDecryptor {
public:
    virtual void decryptSector(void *sectorBuf, uint64_t sectorIndex) = 0;

    uint64_t getSectorSize() const;                       /* FUN_140469540 */
    void setPartitionByteOffset(uint64_t byteOffset);     /* FUN_140469ac0 */

protected:
    uint64_t      m_sectorSize = 0x200ULL;
    int64_t       m_mtkPartitionLba = 0;
    MsvcStdString m_masterKey{};
};

/* Concrete block decryptors reconstructed in BlockDecryptor.cpp */
class CFbeMetadataBlockDecryptor : public CBlockDecryptor {
public:
    explicit CFbeMetadataBlockDecryptor(MsvcStdString *masterKey); /* FUN_140468df0 */
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override; /* FUN_140469550 */
private:
    MsvcStdString m_zeroBuffer{};
};

class CFdeBlockDecryptor : public CBlockDecryptor {
public:
    explicit CFdeBlockDecryptor(MsvcStdString *masterKey); /* FUN_140468fa0 */
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override; /* FUN_140469650 */
protected:
    CFdeBlockDecryptor() = default;
    MsvcStdString m_essivSha256Key{};
    MsvcStdString m_extraBuffer{};
};

class CFdeMtkBlockDecryptor : public CFdeBlockDecryptor {
public:
    CFdeMtkBlockDecryptor(MsvcStdString *essivPrefix, MsvcStdString *masterKey); /* FUN_140469180 */
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override; /* FUN_140469880 */
};

/* Callback-backed CBlockDecryptor adapter for custom sector decryption hooks */
using SectorDecryptCallback =
    std::function<void(void *sectorBuf, uint64_t sectorIndex, uint64_t sectorSize)>;

class CCallbackBlockDecryptor : public CBlockDecryptor {
public:
    CCallbackBlockDecryptor(uint64_t sectorSize, SectorDecryptCallback cb)
        : m_callback(std::move(cb))
    {
        m_sectorSize = (sectorSize != 0) ? sectorSize : 0x200ULL;
        m_mtkPartitionLba = 0;
        std::memset(&m_masterKey, 0, sizeof(m_masterKey));
        m_masterKey.capacity = 0xFULL;
    }

    ~CCallbackBlockDecryptor() = default;

    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override
    {
        if (m_callback && sectorBuf != nullptr) {
            m_callback(sectorBuf,
                       static_cast<uint64_t>(m_mtkPartitionLba) + sectorIndex,
                       m_sectorSize);
        }
    }

private:
    SectorDecryptCallback m_callback;
};

/* ============================================================================
 * IDataStream — Random-access + sequential byte stream abstraction
 * Replaces Qt QIODevice / qutils::IInputStream dependencies without external SDKs.
 * ============================================================================ */
class IDataStream {
public:
    virtual ~IDataStream() = default;

    virtual bool isOpen() const = 0;
    virtual uint64_t size() const = 0;

    /* Stateless random-access read at `offset`; returns bytes read (0 on EOF/error). */
    virtual size_t readAt(uint64_t offset, void *buf, size_t len) = 0;

    /* Sequential cursor helpers built on readAt() by default. */
    virtual uint64_t tell() const { return m_cursor; }
    virtual bool seek(uint64_t pos)
    {
        m_cursor = pos;
        return true;
    }
    virtual size_t read(void *buf, size_t len)
    {
        const size_t got = readAt(m_cursor, buf, len);
        m_cursor += got;
        return got;
    }
    virtual void close() {}

    QByteArray readAll(size_t maxBytes = 0x10000000ULL)
    {
        const uint64_t total = size();
        const uint64_t rem = (total > m_cursor) ? (total - m_cursor) : 0ULL;
        const size_t toRead = static_cast<size_t>((rem < maxBytes) ? rem : maxBytes);
        QByteArray out(static_cast<int>(toRead), '\0');
        if (toRead == 0) {
            return QByteArray();
        }
        const size_t got = read(out.data(), toRead);
        if (got < toRead) {
            out.resize(static_cast<int>(got));
        }
        return out;
    }

protected:
    uint64_t m_cursor = 0;
};

/* In-memory IDataStream (owned vector/QByteArray or non-owning raw view) */
class CMemoryDataStream : public IDataStream {
public:
    CMemoryDataStream() = default;

    explicit CMemoryDataStream(std::vector<uint8_t> data)
        : m_owned(std::move(data)),
          m_viewPtr(m_owned.data()),
          m_viewLen(m_owned.size()),
          m_open(true)
    {}

    explicit CMemoryDataStream(const QByteArray &bytes)
        : m_owned(reinterpret_cast<const uint8_t *>(bytes.constData()),
                  reinterpret_cast<const uint8_t *>(bytes.constData()) + bytes.size()),
          m_viewPtr(m_owned.data()),
          m_viewLen(m_owned.size()),
          m_open(true)
    {}

    CMemoryDataStream(const void *ptr, size_t len, bool copyData = false)
    {
        if (copyData && ptr != nullptr && len > 0) {
            const auto *b = static_cast<const uint8_t *>(ptr);
            m_owned.assign(b, b + len);
            m_viewPtr = m_owned.data();
            m_viewLen = m_owned.size();
        } else {
            m_viewPtr = static_cast<const uint8_t *>(ptr);
            m_viewLen = (ptr != nullptr) ? len : 0;
        }
        m_open = (m_viewPtr != nullptr || m_viewLen == 0);
    }

    bool isOpen() const override { return m_open; }
    uint64_t size() const override { return static_cast<uint64_t>(m_viewLen); }
    void close() override { m_open = false; }

    size_t readAt(uint64_t offset, void *buf, size_t len) override
    {
        if (!m_open || buf == nullptr || len == 0 || offset >= m_viewLen) {
            return 0;
        }
        const uint64_t avail = m_viewLen - offset;
        const size_t n = static_cast<size_t>((avail < len) ? avail : len);
        std::memcpy(buf, m_viewPtr + static_cast<size_t>(offset), n);
        return n;
    }

private:
    std::vector<uint8_t> m_owned;
    const uint8_t       *m_viewPtr = nullptr;
    size_t               m_viewLen = 0;
    bool                 m_open = false;
};

/* 64-bit file-backed IDataStream (_fseeki64 / _ftelli64) */
class CFileDataStream : public IDataStream {
public:
    CFileDataStream() = default;
    explicit CFileDataStream(const QString &filePath);
    ~CFileDataStream() override;

    bool open(const QString &filePath);
    bool isOpen() const override { return m_fp != nullptr; }
    uint64_t size() const override { return m_fileSize; }
    void close() override;
    size_t readAt(uint64_t offset, void *buf, size_t len) override;

    const QString &filePath() const { return m_path; }

private:
    QString       m_path;
    std::FILE    *m_fp = nullptr;
    uint64_t      m_fileSize = 0;
};

/* ============================================================================
 * CPhysicalImageDataBuffer — Lazy sector/block reader & file data buffer
 * Reconstructed from `pi_databuffer.cpp` (0x140404e80..0x140406530):
 *   - Supports lazy sub-range / sector-aligned reading from an `IDataStream`
 *   - Supports optional `CBlockDecryptor *` or `SectorDecryptCallback` for
 *     on-the-fly 512B/4096B sector decryption
 *   - Preserves symlink `"LINK: "` (`0x4b4e494c`, `0x203a`) prefix parsing,
 *     reported-vs-actual size reconciliation warning, and chunked stream reads.
 * ============================================================================ */
class CPhysicalImageDataBuffer : public IDataStream {
public:
    using StreamFactory = std::function<std::shared_ptr<IDataStream>()>;

    CPhysicalImageDataBuffer();

    /* Construct over a backing stream + partition/slice byte range + optional decryptor */
    CPhysicalImageDataBuffer(std::shared_ptr<IDataStream> backingStream,
                             uint64_t baseByteOffset = 0,
                             uint64_t sliceByteLength = 0,
                             uint32_t sectorSize = 512,
                             CBlockDecryptor *blockDecryptor = nullptr);

    /* Construct over a lazy entry stream factory (matching FUN_140405030) */
    CPhysicalImageDataBuffer(const QString &entryPath,
                             uint64_t reportedSize,
                             bool isSymlink,
                             StreamFactory streamFactory);

    ~CPhysicalImageDataBuffer() override;

    void setBlockDecryptor(CBlockDecryptor *decryptor);
    void setSectorDecryptCallback(SectorDecryptCallback callback, uint32_t sectorSize = 512);

    CBlockDecryptor *blockDecryptor() const { return m_blockDecryptor; }
    uint32_t sectorSize() const { return m_sectorSize; }
    uint64_t baseOffset() const { return m_baseOffset; }
    const QString &entryPath() const { return m_entryPath; }
    bool isSymlinkPayload() const { return m_isSymlink; }

    /* IDataStream interface */
    bool isOpen() const override;
    uint64_t size() const override;
    size_t readAt(uint64_t offset, void *buf, size_t len) override;
    void close() override;

    /* Read with explicit raw vs decrypted control */
    size_t readBytes(uint64_t offset, void *buf, size_t len, bool decryptSectors);
    bool readBlock(uint64_t blockIndex, uint32_t blockSize, void *buf, bool decryptSectors = true);

    /* Materialize full file/symlink payload (`"LINK: "` prefix handling per FUN_140405480) */
    const QByteArray &materializeData();
    QString symlinkTarget();

private:
    bool ensureBackingStream();

    QString                                   m_entryPath;
    std::shared_ptr<IDataStream>              m_backingStream;
    StreamFactory                             m_streamFactory;
    uint64_t                                  m_baseOffset = 0;
    uint64_t                                  m_reportedSize = 0;
    uint32_t                                  m_sectorSize = 512;
    bool                                      m_isSymlink = false;
    bool                                      m_materialized = false;
    CBlockDecryptor                          *m_blockDecryptor = nullptr;
    std::unique_ptr<CCallbackBlockDecryptor>  m_ownedCallbackDecryptor;
    QByteArray                                m_cachedData;
};

} // namespace filesystem_library

#endif // MOBILEDIT_QUNLOCKING_FS_PI_DATABUFFER_H
