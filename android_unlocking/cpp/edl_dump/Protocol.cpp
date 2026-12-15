/*
 * edl_dump/Protocol.cpp
 * Reconstructed C++17 — Original compilation unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\Protocol.cpp
 * Source carved unit: ../src/12_edl_dump_qualcomm.c
 *   (VA 0x1400e16a0, 0x1400f49a0..0x1400f5c90)
 *
 * VA Accountability Ledger (100% of carved VAs in Protocol.cpp range):
 *   - 0x1400e16a0 (FUN_1400e16a0): PPL lambda body for CProtocol::downloadFullDump
 *   - 0x1400f49a0 (FUN_1400f49a0): protocol::CProtocol::~CProtocol (scalar deleting dtor)
 *   - 0x1400f49f0 (FUN_1400f49f0): Folded `m_partitions` vector dtor helper
 *   - 0x1400f4a80 (FUN_1400f4a80): protocol::CProtocol::ensureGptLoaded
 *   - 0x1400f4ad0 (FUN_1400f4ad0): protocol::CProtocol::readGptHeader
 *   - 0x1400f4d90 (FUN_1400f4d90): protocol::CProtocol::readGptEntries
 *   - 0x1400f4f40 (FUN_1400f4f40): protocol::CProtocol::partitionAt
 *   - 0x1400f4f80 (FUN_1400f4f80): protocol::CProtocol::partitionSizeInBytes
 *   - 0x1400f4fb0 (FUN_1400f4fb0): protocol::CProtocol::downloadPartition
 *   - 0x1400f5120 (FUN_1400f5120): protocol::CProtocol::downloadFullDump
 *   - 0x1400f51f0 (FUN_1400f51f0): protocol::CProtocol::totalDumpSizeInBytes
 *   - 0x1400f5240..0x1400f5c90 (FUN_1400f5240, FUN_1400f52b0, FUN_1400f5350, FUN_1400f53e0,
 *     FUN_1400f5400, FUN_1400f5470, FUN_1400f54f0, FUN_1400f5600, FUN_1400f5770,
 *     FUN_1400f57e0, FUN_1400f5800, FUN_1400f5920, FUN_1400f59a0, FUN_1400f5a10,
 *     FUN_1400f5aa0, FUN_1400f5b60, FUN_1400f5c90): Folded `std::vector<SGptPartitionEntry>`
 *     (128-byte element stride `<< 7`) resize/reallocate/at/memcpy_s helpers.
 */

#include "qunlocking/edl/edl_protocol.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace edl {

std::string formatPacketHexDump(const void *data, size_t size) {
    if (!data || size == 0) {
        return {};
    }
    static constexpr char kHex[] = "0123456789ABCDEF";
    const auto *bytes = static_cast<const uint8_t *>(data);
    const size_t cap = std::min<size_t>(size, 256);
    std::string out;
    out.reserve(cap * 3);
    for (size_t i = 0; i < cap; ++i) {
        if (i > 0) {
            out.push_back((i % 16 == 0) ? '\n' : ' ');
        }
        out.push_back(kHex[(bytes[i] >> 4) & 0x0F]);
        out.push_back(kHex[bytes[i] & 0x0F]);
    }
    return out;
}

/* ---- IProgrammerStream implementations ---- */
CMemoryProgrammerStream::CMemoryProgrammerStream(const void *data, size_t len) {
    if (data && len > 0) {
        const auto *b = static_cast<const uint8_t *>(data);
        m_data.assign(b, b + len);
    }
}

CMemoryProgrammerStream::CMemoryProgrammerStream(std::vector<uint8_t> data)
    : m_data(std::move(data)) {}

bool CMemoryProgrammerStream::seek(uint64_t offset) {
    if (offset > m_data.size()) {
        return false;
    }
    m_pos = static_cast<size_t>(offset);
    return true;
}

size_t CMemoryProgrammerStream::read(void *dst, size_t count) {
    if (!dst || count == 0 || m_pos >= m_data.size()) {
        return 0;
    }
    const size_t avail = std::min<size_t>(count, m_data.size() - m_pos);
    std::memcpy(dst, m_data.data() + m_pos, avail);
    m_pos += avail;
    return avail;
}

CFileProgrammerStream::CFileProgrammerStream(const std::wstring &filePath) {
    if (!filePath.empty()) {
        m_fp = _wfopen(filePath.c_str(), L"rb");
        if (m_fp) {
            _fseeki64(m_fp, 0, SEEK_END);
            const int64_t endPos = _ftelli64(m_fp);
            if (endPos > 0) {
                m_size = static_cast<size_t>(endPos);
            }
            _fseeki64(m_fp, 0, SEEK_SET);
        }
    }
}

CFileProgrammerStream::~CFileProgrammerStream() {
    if (m_fp) {
        std::fclose(m_fp);
        m_fp = nullptr;
    }
}

bool CFileProgrammerStream::seek(uint64_t offset) {
    if (!m_fp || offset > m_size) {
        return false;
    }
    return _fseeki64(m_fp, static_cast<int64_t>(offset), SEEK_SET) == 0;
}

size_t CFileProgrammerStream::read(void *dst, size_t count) {
    if (!m_fp || !dst || count == 0) {
        return 0;
    }
    return std::fread(dst, 1, count, m_fp);
}

/* ---- IOutputByteSink implementations ---- */
CMemoryBufferSink::CMemoryBufferSink(void *dst, size_t capacity)
    : m_dst(static_cast<uint8_t *>(dst)), m_capacity(capacity) {}

bool CMemoryBufferSink::writeBytes(const void *data, size_t len) {
    if (len == 0) {
        return true;
    }
    if (!m_dst || !data) {
        return false;
    }
    if (m_written >= m_capacity) {
        return true; /* Extra sector tail beyond fixed 512B/16KB GPT struct is safely discarded */
    }
    const size_t toCopy = std::min<size_t>(len, m_capacity - m_written);
    std::memcpy(m_dst + m_written, data, toCopy);
    m_written += toCopy;
    return true;
}

bool CVectorByteSink::writeBytes(const void *data, size_t len) {
    if (len == 0) {
        return true;
    }
    if (!data) {
        return false;
    }
    const auto *b = static_cast<const uint8_t *>(data);
    m_target.insert(m_target.end(), b, b + len);
    return true;
}

CFileByteSink::CFileByteSink(const std::wstring &filePath) {
    if (!filePath.empty()) {
        m_fp = _wfopen(filePath.c_str(), L"wb");
    }
}

CFileByteSink::~CFileByteSink() {
    if (m_fp) {
        std::fclose(m_fp);
        m_fp = nullptr;
    }
}

bool CFileByteSink::writeBytes(const void *data, size_t len) {
    if (len == 0) {
        return true;
    }
    if (!m_fp || !data) {
        return false;
    }
    return std::fwrite(data, 1, len, m_fp) == len;
}

} // namespace edl

namespace protocol {

namespace {

std::string utf16PartitionNameToUtf8(const char16_t name[36]) {
    std::string out;
    for (size_t i = 0; i < 36 && name[i] != 0; ++i) {
        const uint16_t ch = static_cast<uint16_t>(name[i]);
        if (ch < 0x80U) {
            out.push_back(static_cast<char>(ch));
        } else if (ch < 0x800U) {
            out.push_back(static_cast<char>(0xC0U | (ch >> 6)));
            out.push_back(static_cast<char>(0x80U | (ch & 0x3FU)));
        } else {
            out.push_back(static_cast<char>(0xE0U | (ch >> 12)));
            out.push_back(static_cast<char>(0x80U | ((ch >> 6) & 0x3FU)));
            out.push_back(static_cast<char>(0x80U | (ch & 0x3FU)));
        }
    }
    return out;
}

} // namespace

CProtocol::CProtocol(serial::CSerialPort *port)
    : m_port(port) {}

/* [VA: 0x1400f49a0 | MOBILeditForensic.exe.c:82302 | FUN_1400f49a0]
 * Reconstructed: protocol::CProtocol::~CProtocol
 * Original unit: Protocol.cpp
 */
CProtocol::~CProtocol() {
    m_port = nullptr;
}

/* [VA: 0x1400f4a80 | MOBILeditForensic.exe.c:82341 | FUN_1400f4a80]
 * Reconstructed: protocol::CProtocol::ensureGptLoaded
 * Original unit: Protocol.cpp
 */
bool CProtocol::ensureGptLoaded(bool headerOnly) {
    if (m_gptHeaderLoaded && (headerOnly || m_gptEntriesLoaded)) {
        return true;
    }
    if (!readGptHeader()) {
        return false;
    }
    if (!headerOnly) {
        return readGptEntries();
    }
    return true;
}

/* [VA: 0x1400f4ad0 | MOBILeditForensic.exe.c:82360 | FUN_1400f4ad0]
 * Reconstructed: protocol::CProtocol::readGptHeader
 * Original unit: Protocol.cpp (QMessageLogger lines 0x28, 0x2e)
 *
 * Reads LBA 1 (`startSector = 1, numSectors = 1, physicalPartition = 0`) of size `getSectorSize()`,
 * copies first 512 bytes into `m_gptHeader`, and validates `EFI PART` (`0x5452415020494645ULL`).
 */
bool CProtocol::readGptHeader() {
    if (m_gptHeaderLoaded) {
        return true;
    }

    const uint32_t sectorSize = getSectorSize();
    if (sectorSize < sizeof(firehose::SGptHeaderSector)) {
        qCritical() << "Not enough bytes read."; // Protocol.cpp:40
        return false;
    }

    std::vector<uint8_t> sectorBuf(sectorSize, 0);
    edl::CMemoryBufferSink sink(sectorBuf.data(), sectorBuf.size());
    const uint8_t cancelFlag = 0;

    const int64_t bytesRead = readSectors(&cancelFlag, &sink, /*startSector=*/1, /*numSectors=*/1, /*physPart=*/0);
    if (bytesRead != static_cast<int64_t>(sectorSize)) {
        qCritical() << "Not enough bytes read."; // Protocol.cpp:40
        return false;
    }

    std::memcpy(&m_gptHeader, sectorBuf.data(), sizeof(firehose::SGptHeaderSector));
    if (m_gptHeader.signature != kEfiGptHeaderMagic) {
        qCritical() << "Invalid gpt header magic."; // Protocol.cpp:46
        return false;
    }

    m_gptHeaderLoaded = true;
    return true;
}

/* [VA: 0x1400f4d90 | MOBILeditForensic.exe.c:82507 | FUN_1400f4d90]
 * Reconstructed: protocol::CProtocol::readGptEntries
 * Original unit: Protocol.cpp (QMessageLogger line 0x45)
 *
 * Resizes `m_partitions` to 128 entries (`0x80 * 0x80 == 0x4000 == 16,384` bytes),
 * reads 32 sectors (`0x20` sectors * `sectorSize`) starting at LBA 2 (`startSector = 2`)
 * into `m_partitions.data()`. Note: on 4096B UFS sectors, `32 * 4096` is read by Firehose/DLOAD
 * while the first 16,384 bytes populate the 128 GPT partition entries.
 */
bool CProtocol::readGptEntries() {
    if (!m_gptHeaderLoaded) {
        return false;
    }
    if (m_gptEntriesLoaded) {
        return true;
    }

    const uint32_t sectorSize = getSectorSize();
    m_partitions.assign(128, firehose::SGptPartitionEntry{});

    const size_t totalReadBytes = static_cast<size_t>(sectorSize) * 32U;
    std::vector<uint8_t> rawEntriesBuf(std::max<size_t>(totalReadBytes, m_partitions.size() * sizeof(firehose::SGptPartitionEntry)), 0);
    edl::CMemoryBufferSink sink(rawEntriesBuf.data(), totalReadBytes);
    const uint8_t cancelFlag = 0;

    const int64_t bytesRead = readSectors(&cancelFlag, &sink, /*startSector=*/2, /*numSectors=*/0x20, /*physPart=*/0);
    if (bytesRead != static_cast<int64_t>(totalReadBytes)) {
        qCritical() << "Not enough bytes read."; // Protocol.cpp:69
        return false;
    }

    std::memcpy(m_partitions.data(), rawEntriesBuf.data(),
                m_partitions.size() * sizeof(firehose::SGptPartitionEntry));
    m_gptEntriesLoaded = true;
    return true;
}

/* [VA: 0x1400f4f40 | MOBILeditForensic.exe.c:82579 | FUN_1400f4f40]
 * Reconstructed: protocol::CProtocol::partitionAt
 * Original unit: Protocol.cpp
 */
const firehose::SGptPartitionEntry &CProtocol::partitionAt(size_t index) const {
    if (index >= m_partitions.size()) {
        throw std::out_of_range("invalid vector subscript");
    }
    return m_partitions[index];
}

/* [VA: 0x1400f4f80 | MOBILeditForensic.exe.c:82591 | FUN_1400f4f80]
 * Reconstructed: protocol::CProtocol::partitionSizeInBytes
 * Original unit: Protocol.cpp
 */
int64_t CProtocol::partitionSizeInBytes(const firehose::SGptPartitionEntry &entry) const {
    if (entry.startingLba == 0 && entry.endingLba == 0) {
        return 0;
    }
    const uint32_t sectorSize = getSectorSize();
    return static_cast<int64_t>((entry.endingLba - entry.startingLba + 1ULL) * static_cast<uint64_t>(sectorSize));
}

/* [VA: 0x1400f4fb0 | MOBILeditForensic.exe.c:82602 | FUN_1400f4fb0]
 * Reconstructed: protocol::CProtocol::downloadPartition
 * Original unit: Protocol.cpp (QMessageLogger lines 0x67, 0x6b, 0x71)
 */
bool CProtocol::downloadPartition(const uint8_t *cancelFlag,
                                  const firehose::SGptPartitionEntry &entry,
                                  edl::IOutputByteSink &sink) {
    m_progressBytes = 0;
    if (entry.startingLba == 0) {
        qInfo() << "Not valid partition entry."; // Protocol.cpp:103
        return false;
    }

    qInfo() << "Reading partiton: " << utf16PartitionNameToUtf8(entry.partitionName).c_str(); // Protocol.cpp:107

    const uint32_t sectorSize = getSectorSize();
    const int64_t numSectors = static_cast<int64_t>((entry.endingLba - entry.startingLba) + 1ULL);
    const uint8_t zeroCancel = 0;
    const int64_t bytesRead = readSectors(cancelFlag ? cancelFlag : &zeroCancel,
                                          &sink,
                                          static_cast<int64_t>(entry.startingLba),
                                          numSectors,
                                          /*physicalPartition=*/0);
    if (bytesRead == static_cast<int64_t>(static_cast<uint64_t>(sectorSize) * static_cast<uint64_t>(numSectors))) {
        return true;
    }

    qCritical() << "Failed to read whole partition."; // Protocol.cpp:113
    return false;
}

/* [VA: 0x1400f5120 | MOBILeditForensic.exe.c:82651 | FUN_1400f5120]
 * [VA: 0x1400e16a0 | MOBILeditForensic.exe.c:68681 | FUN_1400e16a0]
 * Reconstructed: protocol::CProtocol::downloadFullDump
 * Original unit: Protocol.cpp (QMessageLogger line 0x81)
 *
 * Note: `param_1[7]` (+0x38) in `CProtocol` is `m_gptHeader.backupLba` (total LBA count to backup GPT).
 */
bool CProtocol::downloadFullDump(const uint8_t *cancelFlag,
                                 edl::IOutputByteSink &sink) {
    m_progressBytes = 0;
    if (!m_gptHeaderLoaded) {
        return false;
    }

    const int64_t totalSectors = static_cast<int64_t>(m_gptHeader.backupLba);
    const uint8_t zeroCancel = 0;
    const int64_t bytesRead = readSectors(cancelFlag ? cancelFlag : &zeroCancel,
                                          &sink,
                                          /*startSector=*/0,
                                          totalSectors,
                                          /*physicalPartition=*/0);
    const uint32_t sectorSize = getSectorSize();
    if (bytesRead == static_cast<int64_t>(static_cast<uint64_t>(sectorSize) * static_cast<uint64_t>(totalSectors))) {
        return true;
    }

    qCritical() << "Failed to read whole dump."; // Protocol.cpp:129
    return false;
}

/* [VA: 0x1400f51f0 | MOBILeditForensic.exe.c:82683 | FUN_1400f51f0]
 * Reconstructed: protocol::CProtocol::totalDumpSizeInBytes
 * Original unit: Protocol.cpp
 */
int64_t CProtocol::totalDumpSizeInBytes() const {
    if (!m_gptHeaderLoaded) {
        return 0;
    }
    const uint32_t sectorSize = getSectorSize();
    return static_cast<int64_t>(static_cast<uint64_t>(sectorSize) * m_gptHeader.backupLba);
}

} // namespace protocol
