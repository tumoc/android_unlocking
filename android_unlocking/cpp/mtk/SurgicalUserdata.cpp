/*
 * mtk/SurgicalUserdata.cpp
 * Full C++17 port of `surgical_userdata.py` (Ext4 & F2FS NTFS Sparse Extractor).
 */
#include "qunlocking/mtk/surgical_userdata.h"

#if defined(_WIN32)
#  include <windows.h>
#  include <winioctl.h>
#endif

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

namespace qunlocking {
namespace mtk {

namespace {

static constexpr uint16_t kExt4SuperMagic          = 0xEF53U;
static constexpr uint32_t kExt4ExtentsFl           = 0x00080000U;
static constexpr uint32_t kExt4InlineDataFl        = 0x10000000U;
static constexpr uint16_t kExt4ExtMagic            = 0xF30AU;

static constexpr uint32_t kF2fsSuperMagic          = 0xF2F52010U;
static constexpr uint32_t kF2fsBlkSize             = 4096U;
static constexpr uint8_t  kF2fsInlineXattr         = 0x01U;
static constexpr uint8_t  kF2fsInlineData          = 0x02U;
static constexpr uint8_t  kF2fsInlineDentry        = 0x04U;
static constexpr uint8_t  kF2fsExtraAttr           = 0x20U;
static constexpr uint32_t kNatEntryPerBlock        = 455U;
static constexpr uint32_t kNrDentryInBlock         = 214U;
static constexpr uint32_t kSizeOfDentryBitmap      = 27U;
static constexpr uint32_t kSizeOfReserved          = 3U;
static constexpr uint32_t kDefAddrsPerInode        = 923U;
static constexpr uint32_t kDefAddrsPerBlock        = 1018U;
static constexpr uint32_t kDefaultInlineXattrAddrs = 50U;

static constexpr uint64_t kMaxSurgicalFileBytes    = 16ULL * 1024ULL * 1024ULL;
static constexpr uint64_t kWindowSize              = 0x10000ULL; /* 64 KB */
static constexpr uint64_t kSubReadStep             = 0x2000ULL;  /* 8 KB Windows-safe URB */

uint16_t rdLe16(const uint8_t *p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

uint32_t rdLe32(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

uint64_t rdLe64(const uint8_t *p) {
    return static_cast<uint64_t>(rdLe32(p)) |
           (static_cast<uint64_t>(rdLe32(p + 4)) << 32);
}

bool isPlainAscii(const std::string &s) {
    for (unsigned char c : s) {
        if (c < 0x20U || c >= 0x7FU) return false;
    }
    return true;
}

bool isMiscSubdirAllowed(const std::string &name) {
    return name == "vold" || name == "keystore" || name == "gatekeeper" ||
           name == "installd" || name == "apexdata";
}

bool isSystemEntryPrefixAllowed(const std::string &name) {
    static const char *const kPrefixes[] = {
        "locksettings.db",
        "gatekeeper.",
        "password",
        "gesture.key",
        "password.key",
        "device_policies",
        "users",
        "recoverablekeystore"
    };
    for (const char *p : kPrefixes) {
        if (name.rfind(p, 0) == 0) return true;
    }
    return false;
}

bool isTargetRootDirFull(const std::string &name) {
    return name == "unencrypted" || name == "misc_de" ||
           name == "system_de" || name == "vendor_de";
}

/* ============================================================================
 * Cross-platform Sparse File Wrapper (Win32 Native HANDLE for NTFS Sparse)
 * ============================================================================ */
class CSparseOutputFile {
public:
    ~CSparseOutputFile() { close(); }

    bool open(const std::string &path, uint64_t logicalSize, bool resumeExisting, bool &outIsSparse) {
        close();
        outIsSparse = false;
        m_logicalSize = logicalSize;

        std::filesystem::path fsPath = std::filesystem::u8path(path);
        std::error_code ec;
        if (fsPath.has_parent_path()) {
            std::filesystem::create_directories(fsPath.parent_path(), ec);
        }

#if defined(_WIN32)
        const DWORD creation = resumeExisting ? OPEN_ALWAYS : CREATE_ALWAYS;
        m_handle = CreateFileW(
            fsPath.c_str(),
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ,
            nullptr,
            creation,
            FILE_ATTRIBUTE_NORMAL,
            nullptr);
        if (m_handle == INVALID_HANDLE_VALUE) {
            return false;
        }

        DWORD bytesReturned = 0;
        if (DeviceIoControl(m_handle, FSCTL_SET_SPARSE, nullptr, 0, nullptr, 0, &bytesReturned, nullptr)) {
            outIsSparse = true;
        }

        LARGE_INTEGER curSize = {};
        GetFileSizeEx(m_handle, &curSize);
        if (!resumeExisting || static_cast<uint64_t>(curSize.QuadPart) < logicalSize) {
            LARGE_INTEGER target = {};
            target.QuadPart = static_cast<LONGLONG>(logicalSize);
            if (!SetFilePointerEx(m_handle, target, nullptr, FILE_BEGIN) || !SetEndOfFile(m_handle)) {
                close();
                return false;
            }
        }
        return true;
#else
        m_fp = std::fopen(path.c_str(), resumeExisting ? "r+b" : "w+b");
        if (!m_fp) return false;
        if (!resumeExisting && logicalSize > 0) {
            std::fseek(m_fp, static_cast<long>(logicalSize - 1), SEEK_SET);
            const uint8_t z = 0;
            std::fwrite(&z, 1, 1, m_fp);
            std::fflush(m_fp);
        }
        return true;
#endif
    }

    void close() {
#if defined(_WIN32)
        if (m_handle != INVALID_HANDLE_VALUE) {
            FlushFileBuffers(m_handle);
            CloseHandle(m_handle);
            m_handle = INVALID_HANDLE_VALUE;
        }
#else
        if (m_fp) {
            std::fflush(m_fp);
            std::fclose(m_fp);
            m_fp = nullptr;
        }
#endif
    }

    void flush() {
#if defined(_WIN32)
        if (m_handle != INVALID_HANDLE_VALUE) {
            FlushFileBuffers(m_handle);
        }
#else
        if (m_fp) std::fflush(m_fp);
#endif
    }

    bool writeAt(uint64_t offset, const uint8_t *data, size_t len) {
        if (len == 0) return true;
#if defined(_WIN32)
        if (m_handle == INVALID_HANDLE_VALUE) return false;
        LARGE_INTEGER li = {};
        li.QuadPart = static_cast<LONGLONG>(offset);
        if (!SetFilePointerEx(m_handle, li, nullptr, FILE_BEGIN)) return false;
        size_t writtenTotal = 0;
        while (writtenTotal < len) {
            const DWORD chunk = static_cast<DWORD>((std::min)(len - writtenTotal, static_cast<size_t>(0x1000000U)));
            DWORD written = 0;
            if (!WriteFile(m_handle, data + writtenTotal, chunk, &written, nullptr) || written == 0) {
                return false;
            }
            writtenTotal += written;
        }
        return true;
#else
        if (!m_fp) return false;
        if (std::fseek(m_fp, static_cast<long>(offset), SEEK_SET) != 0) return false;
        return std::fwrite(data, 1, len, m_fp) == len;
#endif
    }

    bool readAt(uint64_t offset, uint8_t *outBuf, size_t len) {
        if (len == 0) return true;
#if defined(_WIN32)
        if (m_handle == INVALID_HANDLE_VALUE) return false;
        LARGE_INTEGER li = {};
        li.QuadPart = static_cast<LONGLONG>(offset);
        if (!SetFilePointerEx(m_handle, li, nullptr, FILE_BEGIN)) return false;
        size_t readTotal = 0;
        while (readTotal < len) {
            const DWORD chunk = static_cast<DWORD>((std::min)(len - readTotal, static_cast<size_t>(0x1000000U)));
            DWORD got = 0;
            if (!ReadFile(m_handle, outBuf + readTotal, chunk, &got, nullptr) || got == 0) {
                return false;
            }
            readTotal += got;
        }
        return true;
#else
        if (!m_fp) return false;
        if (std::fseek(m_fp, static_cast<long>(offset), SEEK_SET) != 0) return false;
        return std::fread(outBuf, 1, len, m_fp) == len;
#endif
    }

    std::unordered_set<uint64_t> queryAllocatedWindows(uint64_t windowSize) {
        std::unordered_set<uint64_t> populated;
#if defined(_WIN32)
        if (m_handle == INVALID_HANDLE_VALUE || m_logicalSize == 0 || windowSize == 0) {
            return populated;
        }
        std::vector<FILE_ALLOCATED_RANGE_BUFFER> outRanges(4096);
        uint64_t curOffset = 0;
        while (curOffset < m_logicalSize) {
            FILE_ALLOCATED_RANGE_BUFFER queryBuf = {};
            queryBuf.FileOffset.QuadPart = static_cast<LONGLONG>(curOffset);
            queryBuf.Length.QuadPart = static_cast<LONGLONG>(m_logicalSize - curOffset);
            DWORD bytesRet = 0;
            SetLastError(0);
            const BOOL ok = DeviceIoControl(
                m_handle,
                FSCTL_QUERY_ALLOCATED_RANGES,
                &queryBuf,
                sizeof(queryBuf),
                outRanges.data(),
                static_cast<DWORD>(outRanges.size() * sizeof(FILE_ALLOCATED_RANGE_BUFFER)),
                &bytesRet,
                nullptr);
            const DWORD err = GetLastError();
            if (!ok && err != ERROR_MORE_DATA) {
                break;
            }
            const size_t count = bytesRet / sizeof(FILE_ALLOCATED_RANGE_BUFFER);
            if (count == 0) break;

            uint64_t lastEnd = curOffset;
            for (size_t i = 0; i < count; ++i) {
                const int64_t rOffSigned = outRanges[i].FileOffset.QuadPart;
                const int64_t rLenSigned = outRanges[i].Length.QuadPart;
                if (rOffSigned < 0 || rLenSigned <= 0) continue;
                const uint64_t rOff = static_cast<uint64_t>(rOffSigned);
                const uint64_t rLen = static_cast<uint64_t>(rLenSigned);
                const uint64_t rEnd = rOff + rLen;
                if (rEnd > lastEnd) lastEnd = rEnd;
                if (rLen > 256ULL * 1024ULL * 1024ULL) continue;

                const uint64_t wStart = ((rOff + windowSize - 1ULL) / windowSize) * windowSize;
                const uint64_t wEnd = (rEnd / windowSize) * windowSize;
                for (uint64_t w = wStart; w < wEnd; w += windowSize) {
                    populated.insert(w);
                }
            }
            if (ok || err != ERROR_MORE_DATA || lastEnd <= curOffset) {
                break;
            }
            curOffset = lastEnd;
        }
#else
        (void)windowSize;
#endif
        return populated;
    }

private:
#if defined(_WIN32)
    HANDLE   m_handle = INVALID_HANDLE_VALUE;
#else
    FILE    *m_fp = nullptr;
#endif
    uint64_t m_logicalSize = 0;
};

/* ============================================================================
 * 64 KB Aligned Block Window Cache with 8 KB Safe Sub-Reads & Sparse Persistence
 * ============================================================================ */
class CSurgicalBlockWindowCache {
public:
    CSurgicalBlockWindowCache(uint64_t partSize,
                              const SurgicalBlockReadFn &readFn,
                              CSparseOutputFile &sparseFile,
                              const SurgicalKickWdtFn &kickWdtFn,
                              uint64_t windowSize,
                              std::unordered_set<uint64_t> preexistingWindows)
        : m_partSize(partSize)
        , m_readFn(readFn)
        , m_sparseFile(sparseFile)
        , m_kickWdtFn(kickWdtFn)
        , m_windowSize(windowSize)
        , m_diskWindows(std::move(preexistingWindows))
        , m_lastWdtTp(std::chrono::steady_clock::now()) {}

    bool fetchRange(uint64_t relOffset, uint64_t byteLen, std::vector<uint8_t> &out) {
        out.clear();
        if (byteLen == 0 || relOffset >= m_partSize) {
            return true;
        }
        if (relOffset + byteLen > m_partSize) {
            byteLen = m_partSize - relOffset;
        }

        const uint64_t startWin = (relOffset / m_windowSize) * m_windowSize;
        const uint64_t endOff = relOffset + byteLen;
        const uint64_t endWin = ((endOff + m_windowSize - 1ULL) / m_windowSize) * m_windowSize;

        uint64_t cur = startWin;
        while (cur < endWin) {
            if (hasWindow(cur)) {
                if (m_fetchedWindows.find(cur) == m_fetchedWindows.end()) {
                    ++m_reusedDiskWindows;
                }
                cur += m_windowSize;
                continue;
            }
            uint64_t runEnd = cur + m_windowSize;
            while (runEnd < endWin && !hasWindow(runEnd) && (runEnd - cur) < 0x4000ULL) {
                runEnd += m_windowSize;
            }
            const uint64_t actualEnd = (std::min)(runEnd, m_partSize);
            const uint64_t toRead = actualEnd - cur;
            std::vector<uint8_t> raw;
            if (!readWithRetry(cur, toRead, raw) || raw.size() < toRead) {
                m_sparseFile.flush();
                return false;
            }
            if (!m_sparseFile.writeAt(cur, raw.data(), raw.size())) {
                return false;
            }
            m_totalReadBytes += raw.size();
            if ((m_readCalls % 5ULL) == 0ULL) {
                m_sparseFile.flush();
            }
            ++m_readCalls;

            uint64_t pos = 0;
            for (uint64_t w = cur; w < actualEnd; w += m_windowSize) {
                const size_t chunkLen = static_cast<size_t>((std::min)(m_windowSize, actualEnd - w));
                if (m_fetchedWindows.size() > 1024U) {
                    m_fetchedWindows.clear();
                }
                m_fetchedWindows[w] = std::vector<uint8_t>(
                    raw.begin() + static_cast<std::ptrdiff_t>(pos),
                    raw.begin() + static_cast<std::ptrdiff_t>(pos + chunkLen));
                m_diskWindows.insert(w);
                pos += m_windowSize;
            }
            cur = runEnd;
        }

        out.reserve(static_cast<size_t>(byteLen));
        cur = startWin;
        while (cur < endWin) {
            const std::vector<uint8_t> *winPtr = nullptr;
            std::vector<uint8_t> diskBuf;
            auto it = m_fetchedWindows.find(cur);
            if (it != m_fetchedWindows.end()) {
                winPtr = &it->second;
            } else {
                const size_t readSz = static_cast<size_t>((std::min)(m_windowSize, m_partSize - cur));
                diskBuf.resize(readSz);
                if (!m_sparseFile.readAt(cur, diskBuf.data(), readSz)) {
                    return false;
                }
                winPtr = &diskBuf;
            }
            const uint64_t lo = (relOffset > cur) ? (relOffset - cur) : 0ULL;
            const uint64_t hi = (std::min)(static_cast<uint64_t>(winPtr->size()), endOff - cur);
            if (hi > lo) {
                out.insert(out.end(),
                           winPtr->begin() + static_cast<std::ptrdiff_t>(lo),
                           winPtr->begin() + static_cast<std::ptrdiff_t>(hi));
            }
            cur += m_windowSize;
        }
        if (out.size() > byteLen) {
            out.resize(static_cast<size_t>(byteLen));
        }
        return true;
    }

    uint64_t totalReadBytes() const { return m_totalReadBytes; }
    uint64_t readCalls() const { return m_readCalls; }
    uint64_t reusedDiskWindows() const { return m_reusedDiskWindows; }

private:
    bool hasWindow(uint64_t winOff) const {
        return m_fetchedWindows.find(winOff) != m_fetchedWindows.end() ||
               m_diskWindows.find(winOff) != m_diskWindows.end();
    }

    void maybeKickWdt() {
        if (!m_kickWdtFn) return;
        const auto now = std::chrono::steady_clock::now();
        const double dt = std::chrono::duration<double>(now - m_lastWdtTp).count();
        if (dt >= 0.8) {
            m_kickWdtFn();
            m_lastWdtTp = now;
        }
    }

    bool readSingleWithRetry(uint64_t offset, uint64_t length, std::vector<uint8_t> &out) {
        for (int attempt = 0; attempt < 3; ++attempt) {
            maybeKickWdt();
            out.clear();
            if (m_readFn(offset, length, out) && out.size() >= length) {
                out.resize(static_cast<size_t>(length));
                return true;
            }
#if defined(_WIN32)
            if (attempt + 1 < 3) Sleep(50);
#endif
        }
        return false;
    }

    bool readWithRetry(uint64_t offset, uint64_t length, std::vector<uint8_t> &out) {
        if (length <= kSubReadStep) {
            return readSingleWithRetry(offset, length, out);
        }
        out.clear();
        out.reserve(static_cast<size_t>(length));
        uint64_t pos = 0;
        while (pos < length) {
            const uint64_t step = (std::min)(kSubReadStep, length - pos);
            std::vector<uint8_t> part;
            if (!readSingleWithRetry(offset + pos, step, part)) {
                return false;
            }
            out.insert(out.end(), part.begin(), part.end());
            pos += step;
        }
        return true;
    }

    uint64_t                                             m_partSize = 0;
    SurgicalBlockReadFn                                  m_readFn;
    CSparseOutputFile                                   &m_sparseFile;
    SurgicalKickWdtFn                                    m_kickWdtFn;
    uint64_t                                             m_windowSize = kWindowSize;
    std::unordered_map<uint64_t, std::vector<uint8_t>>   m_fetchedWindows;
    std::unordered_set<uint64_t>                         m_diskWindows;
    uint64_t                                             m_totalReadBytes = 0;
    uint64_t                                             m_readCalls = 0;
    uint64_t                                             m_reusedDiskWindows = 0;
    std::chrono::steady_clock::time_point                m_lastWdtTp;
};

/* ============================================================================
 * EXT4 Surgical Walker
 * ============================================================================ */
struct SDirEntry {
    uint32_t    ino = 0;
    uint8_t     ftype = 0;
    std::string name;
};

class CExt4SurgicalWalker {
public:
    CExt4SurgicalWalker(CSurgicalBlockWindowCache &cache, const std::vector<uint8_t> &hdr, const SurgicalLogFn &logFn)
        : m_cache(cache), m_logFn(logFn) {
        const uint8_t *sb = hdr.data() + 0x400;
        m_inodesCount = rdLe32(sb + 0x00);
        const uint32_t blocksLo = rdLe32(sb + 0x04);
        const uint32_t logBlockSize = rdLe32(sb + 0x18);
        m_blockSize = 1024U << logBlockSize;
        m_blocksPerGroup = rdLe32(sb + 0x20);
        m_inodesPerGroup = rdLe32(sb + 0x28);
        m_inodeSize = rdLe16(sb + 0x58);
        if (m_inodeSize == 0) m_inodeSize = 256;
        m_featureIncompat = rdLe32(sb + 0x60);
        const uint16_t sDescSize = rdLe16(sb + 0xFE);
        m_is64Bit = ((m_featureIncompat & 0x80U) != 0) && (sDescSize >= 64);
        m_descSize = m_is64Bit ? sDescSize : 32U;
        const uint64_t blocksHi = m_is64Bit ? static_cast<uint64_t>(rdLe32(sb + 0x150)) : 0ULL;
        m_totalBlocks = (blocksHi << 32) | static_cast<uint64_t>(blocksLo);
        m_groupCount = (m_blocksPerGroup > 0) ? ((m_totalBlocks + m_blocksPerGroup - 1ULL) / m_blocksPerGroup) : 0ULL;
    }

    bool init() {
        if (m_blockSize < 1024 || m_blocksPerGroup == 0 || m_inodesPerGroup == 0 || m_groupCount == 0) {
            return false;
        }
        const uint64_t gdtStart = (m_blockSize > 1024) ? m_blockSize : 2048ULL;
        const uint64_t gdtBytes = m_groupCount * m_descSize;
        return m_cache.fetchRange(gdtStart, gdtBytes, m_gdt);
    }

    void walkTree(uint32_t ino, int depth = 0, const std::string &filterMode = "full") {
        if (m_visited.count(ino) || depth > 12) return;
        if (filterMode == "key_only" && depth > 8) return;
        m_visited.insert(ino);

        std::vector<uint8_t> rawIno;
        if (!readInode(ino, rawIno) || rawIno.size() < 128) return;

        const uint16_t iMode = rdLe16(rawIno.data() + 0x00);
        const bool isDir = ((iMode & 0xF000U) == 0x4000U);
        if (!isDir) {
            uint64_t fileCap = kMaxSurgicalFileBytes;
            if (filterMode == "key_only") fileCap = 2ULL * 1024ULL * 1024ULL;
            else if (filterMode == "system_small") fileCap = 512ULL * 1024ULL;

            const uint64_t sizeLo = rdLe32(rawIno.data() + 0x04);
            const uint64_t sizeHi = ((iMode & 0xF000U) == 0x8000U) ? rdLe32(rawIno.data() + 0x6C) : 0ULL;
            const uint64_t iSize = (sizeHi << 32) | sizeLo;
            if (iSize <= fileCap) {
                std::vector<uint8_t> payload;
                if (!readInodePayload(rawIno, fileCap, payload)) {
                    if (filterMode == "system_small" && m_logFn) {
                        m_logFn("[SURGICAL-EXT4] Skipping unreadable /system file ino=" + std::to_string(ino));
                    }
                }
            }
            ++m_capturedFiles;
            return;
        }

        ++m_capturedDirs;
        const uint32_t iFlags = rdLe32(rawIno.data() + 0x20);
        std::vector<uint8_t> dirData;
        if (!readInodePayload(rawIno, 4ULL * 1024ULL * 1024ULL, dirData)) return;

        std::vector<SDirEntry> entries;
        if ((iFlags & kExt4InlineDataFl) && dirData.size() >= 4) {
            parseDirEntries(dirData.data() + 4, dirData.size() - 4, entries);
        } else {
            parseDirEntries(dirData.data(), dirData.size(), entries);
        }

        for (const auto &e : entries) {
            if (depth == 0) {
                if (e.name == "unencrypted" || e.name == "system_de" || e.name == "vendor_de") {
                    if (m_logFn) m_logFn("[SURGICAL-EXT4] Extracting tree /" + e.name + " (ino=" + std::to_string(e.ino) + ")");
                    walkTree(e.ino, depth + 1, "full");
                } else if (e.name == "misc_de") {
                    if (m_logFn) m_logFn("[SURGICAL-EXT4] Extracting /misc_de (ino=" + std::to_string(e.ino) + ")");
                    walkTree(e.ino, depth + 1, "key_only");
                } else if (e.name == "misc") {
                    if (m_logFn) m_logFn("[SURGICAL-EXT4] Extracting /misc (ino=" + std::to_string(e.ino) + ")");
                    walkTree(e.ino, depth + 1, "misc");
                } else if (e.name == "system") {
                    if (m_logFn) m_logFn("[SURGICAL-EXT4] Extracting /system (ino=" + std::to_string(e.ino) + ")");
                    walkTree(e.ino, depth + 1, "system");
                } else {
                    std::vector<uint8_t> dummy;
                    readInode(e.ino, dummy);
                }
            } else if (depth == 1 && filterMode == "misc") {
                const bool plain = isPlainAscii(e.name);
                if (!plain || isMiscSubdirAllowed(e.name) || e.ftype != 2) {
                    walkTree(e.ino, depth + 1, "key_only");
                } else {
                    std::vector<uint8_t> dummy;
                    readInode(e.ino, dummy);
                }
            } else if (depth == 1 && filterMode == "system") {
                const bool plain = isPlainAscii(e.name);
                if (e.ftype != 2) {
                    walkTree(e.ino, depth + 1, "system_small");
                } else if (plain && isSystemEntryPrefixAllowed(e.name)) {
                    walkTree(e.ino, depth + 1, "system_small");
                } else {
                    std::vector<uint8_t> dummy;
                    readInode(e.ino, dummy);
                }
            } else {
                walkTree(e.ino, depth + 1, filterMode);
            }
        }
    }

    uint32_t capturedDirs() const { return m_capturedDirs; }
    uint32_t capturedFiles() const { return m_capturedFiles; }

private:
    uint64_t inodeTableBlock(uint64_t groupIdx) const {
        const size_t off = static_cast<size_t>(groupIdx * m_descSize);
        if (off + 12 > m_gdt.size()) return 0;
        const uint64_t lo = rdLe32(m_gdt.data() + off + 8);
        const uint64_t hi = (m_is64Bit && off + 0x2C <= m_gdt.size()) ? rdLe32(m_gdt.data() + off + 0x28) : 0ULL;
        return (hi << 32) | lo;
    }

    bool readInode(uint32_t ino, std::vector<uint8_t> &outIno) {
        outIno.clear();
        if (ino == 0 || ino > m_inodesCount) return false;
        const uint64_t grp = (ino - 1U) / m_inodesPerGroup;
        const uint64_t idx = (ino - 1U) % m_inodesPerGroup;
        const size_t gdOff = static_cast<size_t>(grp * m_descSize);
        if (gdOff + 12 <= m_gdt.size()) {
            uint64_t blkBmp = rdLe32(m_gdt.data() + gdOff + 0);
            uint64_t inoBmp = rdLe32(m_gdt.data() + gdOff + 4);
            if (m_is64Bit && gdOff + 0x28 <= m_gdt.size()) {
                blkBmp |= static_cast<uint64_t>(rdLe32(m_gdt.data() + gdOff + 0x20)) << 32;
                inoBmp |= static_cast<uint64_t>(rdLe32(m_gdt.data() + gdOff + 0x24)) << 32;
            }
            std::vector<uint8_t> tmp;
            if (blkBmp > 0 && blkBmp < m_totalBlocks) m_cache.fetchRange(blkBmp * m_blockSize, m_blockSize, tmp);
            if (inoBmp > 0 && inoBmp < m_totalBlocks) m_cache.fetchRange(inoBmp * m_blockSize, m_blockSize, tmp);
        }

        const uint64_t itBlk = inodeTableBlock(grp);
        const uint64_t byteOff = itBlk * m_blockSize + idx * m_inodeSize;
        if (!m_cache.fetchRange(byteOff, m_inodeSize, outIno) || outIno.size() < 128) {
            return false;
        }

        /* Preserve external xattr block (`i_file_acl_lo` / `i_file_acl_hi`) for fscrypt context */
        const uint64_t aclLo = rdLe32(outIno.data() + 0x68);
        const uint64_t aclHi = m_is64Bit ? static_cast<uint64_t>(rdLe16(outIno.data() + 0x76)) : 0ULL;
        const uint64_t aclBlk = (aclHi << 32) | aclLo;
        if (aclBlk > 0 && aclBlk < m_totalBlocks) {
            std::vector<uint8_t> tmp;
            m_cache.fetchRange(aclBlk * m_blockSize, m_blockSize, tmp);
        }
        return true;
    }

    void collectExtentBlocks(const uint8_t *extBuf, size_t extLen, uint64_t maxBytes,
                             std::vector<std::pair<uint64_t, uint64_t>> &outRanges, uint64_t &curBytes) {
        if (!extBuf || extLen < 12) return;
        const uint16_t magic = rdLe16(extBuf + 0);
        const uint16_t entries = rdLe16(extBuf + 2);
        const uint16_t depth = rdLe16(extBuf + 6);
        if (magic != kExt4ExtMagic) return;

        if (depth == 0) {
            for (uint16_t i = 0; i < entries; ++i) {
                const size_t off = 12U + static_cast<size_t>(i) * 12U;
                if (off + 12 > extLen) break;
                const uint16_t eeLen = rdLe16(extBuf + off + 4);
                const uint16_t eeStartHi = rdLe16(extBuf + off + 6);
                const uint32_t eeStartLo = rdLe32(extBuf + off + 8);
                const uint32_t actualLen = eeLen & 0x7FFFU;
                if (actualLen == 0) continue;
                const uint64_t pblk = (static_cast<uint64_t>(eeStartHi) << 32) | eeStartLo;
                if (pblk > 0 && pblk < m_totalBlocks) {
                    uint64_t byteCnt = static_cast<uint64_t>(actualLen) * m_blockSize;
                    if (curBytes + byteCnt > maxBytes) {
                        byteCnt = (std::max)(static_cast<uint64_t>(m_blockSize), maxBytes - curBytes);
                    }
                    outRanges.push_back({ pblk * m_blockSize, byteCnt });
                    curBytes += byteCnt;
                    if (curBytes >= maxBytes) return;
                }
            }
        } else {
            for (uint16_t i = 0; i < entries; ++i) {
                const size_t off = 12U + static_cast<size_t>(i) * 12U;
                if (off + 12 > extLen) break;
                const uint32_t leafLo = rdLe32(extBuf + off + 4);
                const uint16_t leafHi = rdLe16(extBuf + off + 8);
                const uint64_t idxBlk = (static_cast<uint64_t>(leafHi) << 32) | leafLo;
                if (idxBlk > 0 && idxBlk < m_totalBlocks) {
                    std::vector<uint8_t> childBuf;
                    if (m_cache.fetchRange(idxBlk * m_blockSize, m_blockSize, childBuf)) {
                        collectExtentBlocks(childBuf.data(), childBuf.size(), maxBytes, outRanges, curBytes);
                        if (curBytes >= maxBytes) return;
                    }
                }
            }
        }
    }

    bool readInodePayload(const std::vector<uint8_t> &rawIno, uint64_t maxBytes, std::vector<uint8_t> &out) {
        out.clear();
        if (rawIno.size() < 128) return false;
        const uint16_t iMode = rdLe16(rawIno.data() + 0x00);
        const uint64_t sizeLo = rdLe32(rawIno.data() + 0x04);
        const uint64_t sizeHi = ((iMode & 0xF000U) == 0x8000U) ? rdLe32(rawIno.data() + 0x6C) : 0ULL;
        const uint64_t iSize = (sizeHi << 32) | sizeLo;
        const uint32_t iFlags = rdLe32(rawIno.data() + 0x20);
        const uint64_t cap = (std::min)(iSize, maxBytes);

        if ((iMode & 0xF000U) == 0xA000U && iSize < 60 && !(iFlags & kExt4ExtentsFl)) {
            out.assign(rawIno.begin() + 0x28, rawIno.begin() + 0x28 + static_cast<std::ptrdiff_t>(iSize));
            return true;
        }

        if (iFlags & kExt4InlineDataFl) {
            const size_t firstPart = static_cast<size_t>((std::min)(static_cast<uint64_t>(60), cap));
            out.assign(rawIno.begin() + 0x28, rawIno.begin() + 0x28 + static_cast<std::ptrdiff_t>(firstPart));
            if (cap > 60 && rawIno.size() > 132) {
                const uint16_t extraIsize = rdLe16(rawIno.data() + 0x80);
                const size_t inlineOff = 128U + extraIsize;
                if (inlineOff + 4 <= rawIno.size() && rdLe32(rawIno.data() + inlineOff) == 0xEA020000U) {
                    size_t pos = inlineOff + 4;
                    const size_t base = pos;
                    while (pos + 16 <= rawIno.size()) {
                        const uint8_t nLen = rawIno[pos];
                        const uint8_t nIdx = rawIno[pos + 1];
                        const uint16_t vOffs = rdLe16(rawIno.data() + pos + 2);
                        const uint32_t vInum = rdLe32(rawIno.data() + pos + 4);
                        const uint32_t vSz = rdLe32(rawIno.data() + pos + 8);
                        if (nLen == 0 && nIdx == 0 && vOffs == 0 && vInum == 0) break;
                        if (pos + 16 + nLen <= rawIno.size() && nIdx == 7 && nLen == 4 &&
                            std::memcmp(rawIno.data() + pos + 16, "data", 4) == 0 &&
                            vInum == 0 && base + vOffs + vSz <= rawIno.size()) {
                            out.insert(out.end(),
                                       rawIno.begin() + static_cast<std::ptrdiff_t>(base + vOffs),
                                       rawIno.begin() + static_cast<std::ptrdiff_t>(base + vOffs + vSz));
                            break;
                        }
                        pos += (16U + nLen + 3U) & ~3U;
                    }
                }
            }
            if (out.size() > cap) out.resize(static_cast<size_t>(cap));
            return true;
        }

        std::vector<std::pair<uint64_t, uint64_t>> ranges;
        uint64_t curBytes = 0;
        if (iFlags & kExt4ExtentsFl) {
            collectExtentBlocks(rawIno.data() + 0x28, 60, (std::max)(cap, static_cast<uint64_t>(m_blockSize)),
                                ranges, curBytes);
        } else {
            for (int i = 0; i < 12; ++i) {
                const uint32_t blk = rdLe32(rawIno.data() + 0x28 + i * 4);
                if (blk > 0 && blk < m_totalBlocks) {
                    ranges.push_back({ static_cast<uint64_t>(blk) * m_blockSize, m_blockSize });
                }
            }
        }

        for (const auto &r : ranges) {
            std::vector<uint8_t> chunk;
            if (!m_cache.fetchRange(r.first, r.second, chunk)) return false;
            if (out.size() < cap) {
                const size_t need = static_cast<size_t>((std::min)(static_cast<uint64_t>(chunk.size()), cap - out.size()));
                out.insert(out.end(), chunk.begin(), chunk.begin() + static_cast<std::ptrdiff_t>(need));
            }
        }
        return true;
    }

    static void parseDirEntries(const uint8_t *dirBytes, size_t limit, std::vector<SDirEntry> &out) {
        size_t pos = 0;
        while (pos + 8 <= limit) {
            const uint32_t ino = rdLe32(dirBytes + pos);
            const uint16_t recLen = rdLe16(dirBytes + pos + 4);
            const uint8_t nameLen = dirBytes[pos + 6];
            const uint8_t ftype = dirBytes[pos + 7];
            if (recLen < 8 || pos + recLen > limit) break;
            if (ino != 0 && nameLen > 0 && pos + 8 + nameLen <= pos + recLen) {
                std::string name(reinterpret_cast<const char *>(dirBytes + pos + 8), nameLen);
                if (name != "." && name != "..") {
                    out.push_back({ ino, ftype, std::move(name) });
                }
            }
            pos += recLen;
        }
    }

    CSurgicalBlockWindowCache   &m_cache;
    SurgicalLogFn                m_logFn;
    uint32_t                     m_inodesCount = 0;
    uint32_t                     m_blockSize = 4096;
    uint32_t                     m_blocksPerGroup = 0;
    uint32_t                     m_inodesPerGroup = 0;
    uint16_t                     m_inodeSize = 256;
    uint32_t                     m_featureIncompat = 0;
    bool                         m_is64Bit = false;
    uint32_t                     m_descSize = 32;
    uint64_t                     m_totalBlocks = 0;
    uint64_t                     m_groupCount = 0;
    std::vector<uint8_t>         m_gdt;
    std::unordered_set<uint32_t> m_visited;
    uint32_t                     m_capturedDirs = 0;
    uint32_t                     m_capturedFiles = 0;
};

/* ============================================================================
 * F2FS Surgical Walker
 * ============================================================================ */
class CF2fsSurgicalWalker {
public:
    CF2fsSurgicalWalker(CSurgicalBlockWindowCache &cache, const std::vector<uint8_t> &hdr, const SurgicalLogFn &logFn)
        : m_cache(cache), m_logFn(logFn) {
        const uint8_t *sb = hdr.data() + 0x400;
        const uint32_t logBlocksPerSeg = rdLe32(sb + 0x14);
        m_blocksPerSeg = (logBlocksPerSeg < 20) ? (1U << logBlocksPerSeg) : 512U;
        m_blockCount = rdLe64(sb + 0x24);
        m_segCountCkpt = rdLe32(sb + 0x34);
        m_segCountSit = rdLe32(sb + 0x38);
        m_segCountNat = rdLe32(sb + 0x3C);
        m_cpBlkaddr = rdLe32(sb + 0x4C);
        m_sitBlkaddr = rdLe32(sb + 0x50);
        m_natBlkaddr = rdLe32(sb + 0x54);
        m_ssaBlkaddr = rdLe32(sb + 0x58);
        m_mainBlkaddr = rdLe32(sb + 0x5C);
        m_rootIno = rdLe32(sb + 0x60);
    }

    bool init() {
        if (m_blockCount == 0 || m_blocksPerSeg == 0) return false;
        const uint64_t metaEndBlk = static_cast<uint64_t>(m_natBlkaddr) +
                                    static_cast<uint64_t>(m_segCountNat) * m_blocksPerSeg;
        if (m_logFn) {
            m_logFn("[SURGICAL-F2FS] Caching F2FS Checkpoint/SIT/NAT region (" +
                    std::to_string((metaEndBlk * 4ULL) / 1024ULL) + " MB)...");
        }
        std::vector<uint8_t> metaTmp;
        if (!m_cache.fetchRange(0, metaEndBlk * kF2fsBlkSize, metaTmp)) return false;

        std::vector<uint8_t> cp0, cp1;
        if (!m_cache.fetchRange(static_cast<uint64_t>(m_cpBlkaddr) * kF2fsBlkSize, kF2fsBlkSize, cp0) ||
            cp0.size() < kF2fsBlkSize) {
            return false;
        }
        m_cache.fetchRange(static_cast<uint64_t>(m_cpBlkaddr + m_blocksPerSeg) * kF2fsBlkSize, kF2fsBlkSize, cp1);

        const uint64_t v0 = rdLe64(cp0.data());
        const uint64_t v1 = (cp1.size() >= 8) ? rdLe64(cp1.data()) : 0ULL;
        const bool useCp0 = (cp1.size() < kF2fsBlkSize) || (v0 >= v1);
        const uint32_t activeCpBlk = useCp0 ? m_cpBlkaddr : (m_cpBlkaddr + m_blocksPerSeg);
        const std::vector<uint8_t> &cp = useCp0 ? cp0 : cp1;

        const uint32_t sitBmpSz = rdLe32(cp.data() + 0x9C);
        const uint32_t natBmpSz = rdLe32(cp.data() + 0xA0);
        const uint32_t ckptFlags = rdLe32(cp.data() + 0x84);
        const size_t bmpBase = 0xC0U + ((ckptFlags & 0x400U) ? 4U : 0U);
        if (bmpBase + sitBmpSz + natBmpSz <= cp.size()) {
            m_natBitmap.assign(cp.begin() + static_cast<std::ptrdiff_t>(bmpBase + sitBmpSz),
                               cp.begin() + static_cast<std::ptrdiff_t>(bmpBase + sitBmpSz + natBmpSz));
        }

        const uint32_t cpPackStartSum = rdLe32(cp.data() + 0x8C);
        if (cpPackStartSum > 0 && (ckptFlags & 0x04U)) {
            std::vector<uint8_t> sumBlk;
            if (m_cache.fetchRange(static_cast<uint64_t>(activeCpBlk + cpPackStartSum) * kF2fsBlkSize,
                                   kF2fsBlkSize, sumBlk) && sumBlk.size() >= 2) {
                const uint16_t nNats = (std::min)(rdLe16(sumBlk.data()), static_cast<uint16_t>(300));
                for (uint16_t i = 0; i < nNats; ++i) {
                    const size_t off = 2U + static_cast<size_t>(i) * 13U;
                    if (off + 13 <= sumBlk.size()) {
                        const uint32_t nid = rdLe32(sumBlk.data() + off);
                        const uint32_t blkAddr = rdLe32(sumBlk.data() + off + 9);
                        m_natJournal[nid] = blkAddr;
                    }
                }
            }
        }
        return true;
    }

    uint32_t rootIno() const { return m_rootIno; }

    void walkTree(uint32_t ino, int depth = 0, const std::string &filterMode = "full") {
        if (m_visited.count(ino) || depth > 12) return;
        if (filterMode == "key_only" && depth > 8) return;
        m_visited.insert(ino);

        std::vector<uint8_t> nodeBuf;
        if (!readNode(ino, nodeBuf) || nodeBuf.size() < kF2fsBlkSize) return;

        const uint16_t iMode = rdLe16(nodeBuf.data() + 0x00);
        const bool isDir = ((iMode & 0xF000U) == 0x4000U);
        if (!isDir) {
            std::vector<uint8_t> payload;
            readInodeData(nodeBuf, kMaxSurgicalFileBytes, payload);
            ++m_capturedFiles;
            return;
        }

        ++m_capturedDirs;
        std::vector<SDirEntry> entries;
        parseDirEntries(nodeBuf, entries);

        for (const auto &e : entries) {
            if (depth == 0) {
                if (isTargetRootDirFull(e.name)) {
                    if (m_logFn) m_logFn("[SURGICAL-F2FS] Extracting tree /" + e.name + " (ino=" + std::to_string(e.ino) + ")");
                    walkTree(e.ino, depth + 1, "full");
                } else if (e.name == "misc") {
                    if (m_logFn) m_logFn("[SURGICAL-F2FS] Extracting filtered /misc (ino=" + std::to_string(e.ino) + ")");
                    walkTree(e.ino, depth + 1, "misc");
                } else if (e.name == "system") {
                    if (m_logFn) m_logFn("[SURGICAL-F2FS] Extracting filtered /system (ino=" + std::to_string(e.ino) + ")");
                    walkTree(e.ino, depth + 1, "system");
                } else {
                    std::vector<uint8_t> dummy;
                    readNode(e.ino, dummy);
                }
            } else if (depth == 1 && filterMode == "misc") {
                if (isMiscSubdirAllowed(e.name) || e.ftype != 2) {
                    walkTree(e.ino, depth + 1, "full");
                } else {
                    std::vector<uint8_t> dummy;
                    readNode(e.ino, dummy);
                }
            } else if (depth == 1 && filterMode == "system") {
                if (isSystemEntryPrefixAllowed(e.name)) {
                    walkTree(e.ino, depth + 1, "full");
                } else {
                    std::vector<uint8_t> dummy;
                    readNode(e.ino, dummy);
                }
            } else {
                walkTree(e.ino, depth + 1, "full");
            }
        }
    }

    uint32_t capturedDirs() const { return m_capturedDirs; }
    uint32_t capturedFiles() const { return m_capturedFiles; }

private:
    uint32_t resolveNidBlkaddr(uint32_t nid) {
        if (nid == 0) return 0;
        auto jit = m_natJournal.find(nid);
        if (jit != m_natJournal.end()) return jit->second;

        const uint32_t blkIdx = nid / kNatEntryPerBlock;
        const uint32_t entryIdx = nid % kNatEntryPerBlock;
        const uint32_t segIdx = blkIdx / m_blocksPerSeg;
        const uint32_t segOff = blkIdx % m_blocksPerSeg;
        const uint32_t halfSegs = m_segCountNat / 2U;
        bool useSecond = false;
        const size_t byteI = blkIdx / 8U;
        const uint32_t bitI = blkIdx % 8U;
        if (byteI < m_natBitmap.size() && ((m_natBitmap[byteI] & (1U << bitI)) != 0)) {
            useSecond = true;
        }
        const uint32_t physSeg = segIdx + (useSecond ? halfSegs : 0U);
        const uint64_t natPhysBlk = static_cast<uint64_t>(m_natBlkaddr) +
                                    static_cast<uint64_t>(physSeg) * m_blocksPerSeg + segOff;
        std::vector<uint8_t> natBuf;
        if (!m_cache.fetchRange(natPhysBlk * kF2fsBlkSize, kF2fsBlkSize, natBuf)) return 0;
        const size_t off = static_cast<size_t>(entryIdx) * 9U;
        if (off + 9 > natBuf.size()) return 0;
        return rdLe32(natBuf.data() + off + 5);
    }

    bool readNode(uint32_t nid, std::vector<uint8_t> &outBuf) {
        outBuf.clear();
        const uint32_t blk = resolveNidBlkaddr(nid);
        if (blk == 0 || blk >= m_blockCount) return false;
        return m_cache.fetchRange(static_cast<uint64_t>(blk) * kF2fsBlkSize, kF2fsBlkSize, outBuf);
    }

    bool readInodeData(const std::vector<uint8_t> &nodeBuf, uint64_t maxBytes, std::vector<uint8_t> &out) {
        out.clear();
        if (nodeBuf.size() < kF2fsBlkSize) return false;
        const uint8_t iInline = nodeBuf[3];
        const uint64_t iSize = rdLe64(nodeBuf.data() + 0x10);
        const uint32_t xattrNid = rdLe32(nodeBuf.data() + 0x4C);
        if (xattrNid > 0) {
            std::vector<uint8_t> dummy;
            readNode(xattrNid, dummy);
        }

        const uint16_t extraIsize = (iInline & kF2fsExtraAttr) ? rdLe16(nodeBuf.data() + 0x168) : 0U;
        const uint32_t inlineXattrAddrs = (iInline & kF2fsInlineXattr) ? kDefaultInlineXattrAddrs : 0U;
        const size_t addrStart = 0x168U + extraIsize;
        const int addrCount = static_cast<int>(kDefAddrsPerInode) - static_cast<int>(extraIsize / 4U) -
                              static_cast<int>(inlineXattrAddrs);
        const uint64_t cap = (std::min)(iSize, maxBytes);

        if (iInline & kF2fsInlineData) {
            const size_t inlinePos = addrStart + 4U;
            if (inlinePos < nodeBuf.size()) {
                const size_t avail = (std::min)(static_cast<size_t>(cap), nodeBuf.size() - inlinePos);
                out.assign(nodeBuf.begin() + static_cast<std::ptrdiff_t>(inlinePos),
                           nodeBuf.begin() + static_cast<std::ptrdiff_t>(inlinePos + avail));
            }
            return true;
        }

        for (int i = 0; i < addrCount && out.size() < cap; ++i) {
            const size_t pos = addrStart + static_cast<size_t>(i) * 4U;
            if (pos + 4 > nodeBuf.size()) break;
            const uint32_t blk = rdLe32(nodeBuf.data() + pos);
            if (blk > 0 && blk < m_blockCount && blk != 0xFFFFFFFFU) {
                std::vector<uint8_t> chunk;
                if (m_cache.fetchRange(static_cast<uint64_t>(blk) * kF2fsBlkSize, kF2fsBlkSize, chunk)) {
                    out.insert(out.end(), chunk.begin(), chunk.end());
                }
            }
        }

        /* Direct node pointers i_nid[0], i_nid[1] */
        for (int n = 0; n < 2 && out.size() < cap; ++n) {
            const uint32_t dnid = rdLe32(nodeBuf.data() + 0xFD4 + n * 4);
            if (dnid == 0) continue;
            std::vector<uint8_t> dnode;
            if (!readNode(dnid, dnode) || dnode.size() < kF2fsBlkSize) continue;
            for (uint32_t j = 0; j < kDefAddrsPerBlock && out.size() < cap; ++j) {
                const uint32_t blk = rdLe32(dnode.data() + j * 4);
                if (blk > 0 && blk < m_blockCount && blk != 0xFFFFFFFFU) {
                    std::vector<uint8_t> chunk;
                    if (m_cache.fetchRange(static_cast<uint64_t>(blk) * kF2fsBlkSize, kF2fsBlkSize, chunk)) {
                        out.insert(out.end(), chunk.begin(), chunk.end());
                    }
                }
            }
        }

        if (out.size() > cap) out.resize(static_cast<size_t>(cap));
        return true;
    }

    static void parseDentryPack(const uint8_t *bitmap, const uint8_t *dentries,
                                const uint8_t *names, size_t namesLen, uint32_t nrSlots,
                                std::vector<SDirEntry> &out) {
        uint32_t slot = 0;
        while (slot < nrSlots) {
            if ((bitmap[slot / 8U] & (1U << (slot % 8U))) == 0) {
                ++slot;
                continue;
            }
            const size_t dOff = static_cast<size_t>(slot) * 11U;
            const uint32_t ino = rdLe32(dentries + dOff + 4);
            const uint16_t nameLen = rdLe16(dentries + dOff + 8);
            const uint8_t ftype = dentries[dOff + 10];
            const uint32_t slotsUsed = (std::max)(1U, static_cast<uint32_t>((nameLen + 7U) / 8U));
            if (ino > 0 && nameLen > 0 && nameLen <= 255) {
                const size_t nOff = static_cast<size_t>(slot) * 8U;
                if (nOff + nameLen <= namesLen) {
                    std::string name(reinterpret_cast<const char *>(names + nOff), nameLen);
                    if (name != "." && name != "..") {
                        out.push_back({ ino, ftype, std::move(name) });
                    }
                }
            }
            slot += slotsUsed;
        }
    }

    void parseDirEntries(const std::vector<uint8_t> &nodeBuf, std::vector<SDirEntry> &out) {
        const uint8_t iInline = nodeBuf[3];
        const uint16_t extraIsize = (iInline & kF2fsExtraAttr) ? rdLe16(nodeBuf.data() + 0x168) : 0U;
        const size_t inlineXattrBytes = (iInline & kF2fsInlineXattr) ? (kDefaultInlineXattrAddrs * 4U) : 0U;
        if (iInline & kF2fsInlineDentry) {
            const size_t start = 0x168U + extraIsize;
            const size_t end = 0xFD4U - inlineXattrBytes;
            if (end <= start || end > nodeBuf.size()) return;
            const size_t areaLen = end - start;
            const uint32_t nrInline = static_cast<uint32_t>((areaLen * 8U) / ((11U + 8U) * 8U + 1U));
            const size_t bmpSz = (nrInline + 7U) / 8U;
            const size_t usedBytes = bmpSz + static_cast<size_t>(nrInline) * 19U;
            const size_t rsvdSz = (areaLen > usedBytes) ? (areaLen - usedBytes) : 0U;
            const size_t dStart = bmpSz + rsvdSz;
            const size_t nStart = dStart + static_cast<size_t>(nrInline) * 11U;
            if (nStart <= areaLen) {
                parseDentryPack(nodeBuf.data() + start,
                                nodeBuf.data() + start + dStart,
                                nodeBuf.data() + start + nStart,
                                areaLen - nStart,
                                nrInline,
                                out);
            }
            return;
        }

        std::vector<uint8_t> dirBytes;
        if (!readInodeData(nodeBuf, 4ULL * 1024ULL * 1024ULL, dirBytes)) return;
        for (size_t off = 0; off + kF2fsBlkSize <= dirBytes.size(); off += kF2fsBlkSize) {
            const uint8_t *blk = dirBytes.data() + off;
            const size_t dStart = kSizeOfDentryBitmap + kSizeOfReserved;
            const size_t nStart = dStart + static_cast<size_t>(kNrDentryInBlock) * 11U;
            parseDentryPack(blk, blk + dStart, blk + nStart, kF2fsBlkSize - nStart, kNrDentryInBlock, out);
        }
    }

    CSurgicalBlockWindowCache          &m_cache;
    SurgicalLogFn                       m_logFn;
    uint32_t                            m_blocksPerSeg = 512;
    uint64_t                            m_blockCount = 0;
    uint32_t                            m_segCountCkpt = 0;
    uint32_t                            m_segCountSit = 0;
    uint32_t                            m_segCountNat = 0;
    uint32_t                            m_cpBlkaddr = 0;
    uint32_t                            m_sitBlkaddr = 0;
    uint32_t                            m_natBlkaddr = 0;
    uint32_t                            m_ssaBlkaddr = 0;
    uint32_t                            m_mainBlkaddr = 0;
    uint32_t                            m_rootIno = 3;
    std::vector<uint8_t>                m_natBitmap;
    std::unordered_map<uint32_t, uint32_t> m_natJournal;
    std::unordered_set<uint32_t>        m_visited;
    uint32_t                            m_capturedDirs = 0;
    uint32_t                            m_capturedFiles = 0;
};

} // namespace

/* ============================================================================
 * Public Entrypoints
 * ============================================================================ */
bool dumpSurgicalUserdataFromReader(
    uint64_t partSize,
    const std::string &outFilename,
    const SurgicalBlockReadFn &readFn,
    SSurgicalExtractStats *outStats,
    const SurgicalLogFn &infoFn,
    const SurgicalKickWdtFn &kickWdtFn) {
    const auto t0 = std::chrono::steady_clock::now();
    SSurgicalExtractStats stats;
    stats.logicalSize = partSize;

    auto logMsg = [&](const std::string &msg) {
        if (infoFn) {
            infoFn(msg);
        } else {
            std::printf("%s\n", msg.c_str());
            std::fflush(stdout);
        }
    };

    if (partSize < 0x1000 || !readFn) {
        stats.errorMessage = "Invalid partition size or null block reader";
        if (outStats) *outStats = stats;
        return false;
    }

    std::filesystem::path outPath = std::filesystem::u8path(outFilename);
    std::error_code ec;
    const bool resumeExisting = std::filesystem::is_regular_file(outPath, ec) &&
                                std::filesystem::file_size(outPath, ec) == partSize;

    CSparseOutputFile sparseFile;
    if (!sparseFile.open(outFilename, partSize, resumeExisting, stats.ntfsSparse)) {
        stats.errorMessage = "Failed to open sparse output file: " + outFilename;
        if (outStats) *outStats = stats;
        return false;
    }

    std::unordered_set<uint64_t> preWindows;
    if (resumeExisting) {
        preWindows = sparseFile.queryAllocatedWindows(kWindowSize);
    }
    stats.resumedWindows = preWindows.size();

    {
        char buf[512];
        std::snprintf(buf, sizeof(buf),
                      "[SURGICAL-CPP] Sparse userdata image: logical=%.2f GB, ntfs_sparse=%d, resumed_windows=%llu -> %s",
                      static_cast<double>(partSize) / (1024.0 * 1024.0 * 1024.0),
                      stats.ntfsSparse ? 1 : 0,
                      static_cast<unsigned long long>(stats.resumedWindows),
                      outFilename.c_str());
        logMsg(buf);
    }

    CSurgicalBlockWindowCache cache(partSize, readFn, sparseFile, kickWdtFn, kWindowSize, std::move(preWindows));

    const uint64_t hdrLen = (std::min)(4ULL * 1024ULL * 1024ULL, partSize);
    std::vector<uint8_t> hdr;
    if (!cache.fetchRange(0, hdrLen, hdr) || hdr.size() < 0x1000) {
        stats.errorMessage = "Unable to read userdata superblock header";
        if (outStats) *outStats = stats;
        return false;
    }

    const uint16_t ext4Magic = rdLe16(hdr.data() + 0x438);
    const uint32_t f2fsMagic = rdLe32(hdr.data() + 0x400);

    if (ext4Magic == kExt4SuperMagic) {
        stats.filesystemType = "ext4";
        logMsg("[SURGICAL-CPP] Detected Ext4 (0xEF53) userdata filesystem");
        CExt4SurgicalWalker walker(cache, hdr, logMsg);
        if (!walker.init()) {
            stats.errorMessage = "Failed to initialize Ext4 surgical walker";
            if (outStats) *outStats = stats;
            return false;
        }
        walker.walkTree(2U, 0, "full");
        stats.capturedDirs = walker.capturedDirs();
        stats.capturedFiles = walker.capturedFiles();
    } else if (f2fsMagic == kF2fsSuperMagic) {
        stats.filesystemType = "f2fs";
        logMsg("[SURGICAL-CPP] Detected F2FS (0xF2F52010) userdata filesystem");
        CF2fsSurgicalWalker walker(cache, hdr, logMsg);
        if (!walker.init()) {
            stats.errorMessage = "Failed to initialize F2FS surgical walker";
            if (outStats) *outStats = stats;
            return false;
        }
        walker.walkTree(walker.rootIno(), 0, "full");
        stats.capturedDirs = walker.capturedDirs();
        stats.capturedFiles = walker.capturedFiles();
    } else {
        char buf[192];
        std::snprintf(buf, sizeof(buf),
                      "Unsupported or FDE userdata magic (ext4=0x%04x, f2fs=0x%08x)",
                      ext4Magic, f2fsMagic);
        stats.errorMessage = buf;
        if (outStats) *outStats = stats;
        return false;
    }

    sparseFile.flush();
    stats.totalReadBytes = cache.totalReadBytes();
    stats.readCalls = cache.readCalls();
    stats.reusedDiskWindows = cache.reusedDiskWindows();
    stats.elapsedSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();

    {
        char buf[512];
        std::snprintf(buf, sizeof(buf),
                      "[SURGICAL-CPP] Completed in %.2fs! Dirs=%u, Files=%u, Read=%.2f MB (%llu calls, %llu resumed)",
                      stats.elapsedSeconds,
                      stats.capturedDirs,
                      stats.capturedFiles,
                      static_cast<double>(stats.totalReadBytes) / (1024.0 * 1024.0),
                      static_cast<unsigned long long>(stats.readCalls),
                      static_cast<unsigned long long>(stats.resumedWindows));
        logMsg(buf);
    }

    if (outStats) *outStats = stats;
    return true;
}

bool dumpSurgicalUserdataFromFile(
    const std::string &inImagePath,
    const std::string &outSparsePath,
    SSurgicalExtractStats *outStats,
    const SurgicalLogFn &infoFn) {
    std::filesystem::path inPath = std::filesystem::u8path(inImagePath);
    std::error_code ec;
    if (!std::filesystem::is_regular_file(inPath, ec)) {
        if (outStats) outStats->errorMessage = "Input image does not exist: " + inImagePath;
        return false;
    }
    const uint64_t partSize = std::filesystem::file_size(inPath, ec);
    std::ifstream ifs(inPath, std::ios::binary);
    if (!ifs.is_open()) {
        if (outStats) outStats->errorMessage = "Failed to open input image: " + inImagePath;
        return false;
    }

    auto readFn = [&](uint64_t relOffset, uint64_t byteLen, std::vector<uint8_t> &outData) -> bool {
        if (relOffset + byteLen > partSize) return false;
        outData.resize(static_cast<size_t>(byteLen));
        ifs.clear();
        ifs.seekg(static_cast<std::streamoff>(relOffset), std::ios::beg);
        ifs.read(reinterpret_cast<char *>(outData.data()), static_cast<std::streamsize>(byteLen));
        return static_cast<uint64_t>(ifs.gcount()) == byteLen;
    };

    return dumpSurgicalUserdataFromReader(partSize, outSparsePath, readFn, outStats, infoFn);
}

bool dumpSurgicalUserdataMtk(
    CMtkXflashSession &session,
    const SMtkGptPartition &part,
    const std::string &outSparsePath,
    SSurgicalExtractStats *outStats,
    const SurgicalLogFn &infoFn,
    uint32_t storageType,
    uint32_t partType) {
    auto readFn = [&](uint64_t relOffset, uint64_t byteLen, std::vector<uint8_t> &outData) -> bool {
        return session.readFlashToBuffer(
            part.byteOffset + relOffset,
            byteLen,
            outData,
            storageType,
            partType);
    };
    return dumpSurgicalUserdataFromReader(part.byteSize, outSparsePath, readFn, outStats, infoFn);
}

} // namespace mtk
} // namespace qunlocking
