/*
 * include/qunlocking/edl/edl_protocol.h
 * Reconstructed Qualcomm EDL (9008/9006) serial port wrapper, device autodetect,
 * programmer/output I/O streams, and base `protocol::CProtocol` GPT + partition reader.
 *
 * Original units:
 *   - qme\src\edl_dump\DeviceAutodetect.cpp (0x1400ecd60..0x1400eebb0)
 *   - qme\src\edl_dump\SerialPortImpl.cpp   (0x1400eecb0..0x1400ef4c0, 0x1400ffae0..0x140101320)
 *   - qme\src\edl_dump\Protocol.cpp         (0x1400e16a0, 0x1400f49a0..0x1400f5c90)
 */
#ifndef MOBILEDIT_QUNLOCKING_EDL_PROTOCOL_H
#define MOBILEDIT_QUNLOCKING_EDL_PROTOCOL_H

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

#include "../qt_ghidra_compat.h"
#include "../../../../include/android_unlocking_structs.h"
#include "../../../runtime/win32_serial_transport.h"

namespace autodetect {

struct SQualcommPortInfo {
    std::wstring portName;       /* e.g., L"COM5" */
    std::wstring registryDevice; /* e.g., L"\\Device\\QCUSB_COM5_1" */
    uint16_t     vid = 0x05C6;   /* Qualcomm VID */
    uint16_t     pid = 0x9008;   /* 0x9008 (QDLoader EDL) or 0x9006 (QHSUSB_DLOAD) */
};

/* [VA: 0x1400ecd60] Enumerates Qualcomm USB serial ports from HKLM\HARDWARE\DEVICEMAP\SERIALCOMM
 * (`\DEVICE\QCUSB_*`) and enriches VID/PID (`05C6:9008` / `05C6:9006`) from USB Enum registry. */
bool enumerateEdlPorts(std::vector<SQualcommPortInfo> &outPorts);
bool enumerateEdlPortNames(std::vector<std::wstring> &outPortNames);

} // namespace autodetect

namespace serial {

/* ============================================================================
 * CSerialPortImpl — Serial port wrapper (0x90 B in binary; delegates to
 * `edl::ISerialChannel` so both Win32 overlapped COM ports and deterministic
 * unit-test loopback channels work identically).
 *
 * Original layout (0x90 bytes, `FUN_1400ffae0` / `FUN_140100200`):
 *   +0x00  HANDLE       m_hComm
 *   +0x08  uint32_t     m_baudRate       (default 0x1C200 = 115200)
 *   +0x0C  uint8_t      m_byteSize       (default 8)
 *   +0x0D  uint8_t      m_parity         (0)
 *   +0x0E  uint8_t      m_stopBits       (0)
 *   +0x0F  uint8_t      m_xonXoff        (0)
 *   +0x10  uint8_t      m_dtrDsr         (0)
 *   +0x11  uint8_t      m_rtsCts         (0)
 *   +0x14  uint32_t     m_readTimeoutMs  (default 1000)
 *   +0x18  uint32_t     m_writeTimeoutMs (default 1000)
 *   +0x1C  uint32_t     m_readIntervalMs (0)
 *   +0x20  uint64_t     m_customFlow     (0)
 *   +0x28  uint8_t      m_enableRts      (1)
 *   +0x29  uint8_t      m_enableDtr      (1)
 *   +0x30  COMMTIMEOUTS m_savedTimeouts
 *   +0x48  OVERLAPPED   m_ovRead  (hEvent at +0x60)
 *   +0x68  OVERLAPPED   m_ovWrite (hEvent at +0x80)
 *   +0x88  bool         m_isOpen
 * ============================================================================ */
class CSerialPortImpl {
public:
    explicit CSerialPortImpl(const std::wstring &portName,
                             uint32_t baudRate = 115200,
                             uint32_t readTimeoutMs = 1000,
                             std::shared_ptr<edl::ISerialChannel> customChannel = nullptr);
    explicit CSerialPortImpl(std::shared_ptr<edl::ISerialChannel> customChannel);
    ~CSerialPortImpl();

    CSerialPortImpl(const CSerialPortImpl &) = delete;
    CSerialPortImpl &operator=(const CSerialPortImpl &) = delete;

    bool open(const std::wstring &portName);
    void close();
    bool isOpen() const noexcept;

    bool applyCommSettings();
    void setTimeouts(uint32_t readTimeoutMs, uint32_t writeTimeoutMs);
    uint32_t readTimeoutMs() const noexcept { return m_cfg.readTimeoutMs; }
    uint32_t writeTimeoutMs() const noexcept { return m_cfg.writeTimeoutMs; }

    /* FUN_140100aa0 / FUN_1400ffcf0 */
    uint32_t read(void *dst, size_t maxBytes, uint32_t tempTimeoutMs = 0);

    /* FUN_140100c90 / FUN_1400ffd80 / FUN_1400eef10 */
    size_t write(const void *src, size_t numBytes, uint32_t tempTimeoutMs = 0);

    /* FUN_1400ffe10 / FUN_1400eefa0 */
    void purgeAndDrain();

    std::shared_ptr<edl::ISerialChannel> channel() const noexcept { return m_channel; }

private:
    edl::SSerialConfig                   m_cfg;
    std::shared_ptr<edl::ISerialChannel> m_channel;
};

/* Pimpl wrapper matching `*session == CSerialPortImpl*` indirection in `FUN_1400e0520` / `FUN_1400eee70` */
class CSerialPort {
public:
    explicit CSerialPort(const std::wstring &portName,
                         uint32_t baudRate = 115200,
                         uint32_t readTimeoutMs = 1000,
                         std::shared_ptr<edl::ISerialChannel> customChannel = nullptr);
    explicit CSerialPort(std::unique_ptr<CSerialPortImpl> impl);
    ~CSerialPort();

    bool isOpen() const noexcept;
    void setDefault500msTimeouts(); /* FUN_1400eee70 */
    void purge();                   /* FUN_1400eefa0 */
    uint32_t read(void *dst, size_t maxBytes, uint32_t tempTimeoutMs = 0);
    size_t write(const void *src, size_t numBytes, uint32_t tempTimeoutMs = 0);

    CSerialPortImpl *impl() const noexcept { return m_impl.get(); }

private:
    std::unique_ptr<CSerialPortImpl> m_impl;
};

} // namespace serial

namespace edl {

/* Hex dump formatter stand-in for `FUN_14036e150` / `FUN_14036ded0` used in protocol trace logs */
std::string formatPacketHexDump(const void *data, size_t size);

/* Abstract stream for Sahara programmer binary (`FUN_140360aa0` file / `FUN_14124ef70` memory) */
class IProgrammerStream {
public:
    virtual ~IProgrammerStream() = default;
    virtual size_t size() const = 0;         /* FUN_14036b2f0 */
    virtual bool seek(uint64_t offset) = 0;  /* FUN_14036b260 */
    virtual size_t read(void *dst, size_t count) = 0; /* FUN_14036a460 */
};

class CMemoryProgrammerStream : public IProgrammerStream {
public:
    CMemoryProgrammerStream(const void *data, size_t len);
    explicit CMemoryProgrammerStream(std::vector<uint8_t> data);

    size_t size() const override { return m_data.size(); }
    bool seek(uint64_t offset) override;
    size_t read(void *dst, size_t count) override;

private:
    std::vector<uint8_t> m_data;
    size_t               m_pos = 0;
};

class CFileProgrammerStream : public IProgrammerStream {
public:
    explicit CFileProgrammerStream(const std::wstring &filePath);
    ~CFileProgrammerStream() override;

    bool isValid() const noexcept { return m_fp != nullptr && m_size > 0; }
    size_t size() const override { return m_size; }
    bool seek(uint64_t offset) override;
    size_t read(void *dst, size_t count) override;

private:
    std::FILE *m_fp   = nullptr;
    size_t     m_size = 0;
};

/* Abstract output sink for partition / raw dump writes (`FUN_14124f760` memory / `FUN_14124e790` file / `FUN_14124f900` write) */
class IOutputByteSink {
public:
    virtual ~IOutputByteSink() = default;
    virtual bool writeBytes(const void *data, size_t len) = 0;
};

class CMemoryBufferSink : public IOutputByteSink {
public:
    CMemoryBufferSink(void *dst, size_t capacity);
    bool writeBytes(const void *data, size_t len) override;
    size_t bytesWritten() const noexcept { return m_written; }

private:
    uint8_t *m_dst      = nullptr;
    size_t   m_capacity = 0;
    size_t   m_written  = 0;
};

class CVectorByteSink : public IOutputByteSink {
public:
    explicit CVectorByteSink(std::vector<uint8_t> &target) : m_target(target) {}
    bool writeBytes(const void *data, size_t len) override;

private:
    std::vector<uint8_t> &m_target;
};

class CFileByteSink : public IOutputByteSink {
public:
    explicit CFileByteSink(const std::wstring &filePath);
    ~CFileByteSink() override;

    bool isOpen() const noexcept { return m_fp != nullptr; }
    bool writeBytes(const void *data, size_t len) override;

private:
    std::FILE *m_fp = nullptr;
};

} // namespace edl

namespace firehose {

/* Standard 128-byte EFI GPT Partition Entry (`Protocol.cpp` `FUN_1400f4d90` / `FUN_1400f4fb0`) */
#pragma pack(push, 1)
struct SGptPartitionEntry {
    uint8_t  typeGuid[16];       /* +0x00 */
    uint8_t  uniqueGuid[16];     /* +0x10 */
    uint64_t startingLba;        /* +0x20 */
    uint64_t endingLba;          /* +0x28 */
    uint64_t attributes;         /* +0x30 */
    char16_t partitionName[36];  /* +0x38..+0x7F (UTF-16LE, 36 code units = 72 bytes) */
};
#pragma pack(pop)
static_assert(sizeof(SGptPartitionEntry) == 0x80, "SGptPartitionEntry must be 128 bytes");

/* 512-byte EFI GPT Header Sector (`EFI PART` = `0x5452415020494645ULL` at +0x00) */
#pragma pack(push, 1)
struct SGptHeaderSector {
    uint64_t signature;          /* +0x00: 0x5452415020494645ULL ("EFI PART") */
    uint32_t revision;           /* +0x08 */
    uint32_t headerSize;         /* +0x0C */
    uint32_t headerCrc32;        /* +0x10 */
    uint32_t reserved0;          /* +0x14 */
    uint64_t currentLba;         /* +0x18 */
    uint64_t backupLba;          /* +0x20: total disk LBA reference (`param_1[7]` = +0x38 in CProtocol!) */
    uint64_t firstUsableLba;     /* +0x28 */
    uint64_t lastUsableLba;      /* +0x30 */
    uint8_t  diskGuid[16];       /* +0x38 */
    uint64_t partitionEntriesLba;/* +0x48 */
    uint32_t numPartitionEntries;/* +0x50 */
    uint32_t sizeOfPartitionEntry;/* +0x54 */
    uint32_t partitionArrayCrc32;/* +0x58 */
    uint8_t  reservedPad[420];   /* +0x5C..+0x1FF */
};
#pragma pack(pop)
static_assert(sizeof(SGptHeaderSector) == 0x200, "SGptHeaderSector must be 512 bytes");

} // namespace firehose

namespace protocol {

inline constexpr uint64_t kEfiGptHeaderMagic = 0x5452415020494645ULL; /* "EFI PART" */

/* ============================================================================
 * protocol::CProtocol — Base polymorphic EDL protocol class (0x238 B)
 *
 * Vftable layout (verified across `edl.cpp`, `Protocol.cpp`, `SaharaProtocol.cpp`,
 * `FirehoseProtocol.cpp`, `StreamingDloadProtocol.cpp`):
 *   [0] +0x00  ~CProtocol()                              (FUN_1400f49a0)
 *   [1] +0x08  bool probeMode()                          (Sahara: FUN_1400ef7e0, Firehose: FUN_1400f61c0, Dload: FUN_1400fd7d0)
 *   [2] +0x10  bool connectProtocol()                    (Sahara: FUN_1400f01a0, Firehose: FUN_1400f6370, Dload: FUN_1400fd6e0)
 *   [3] +0x18  bool uploadProgrammer(stream)             (Sahara: FUN_1400f0200, Firehose: FUN_1400f63e0, Dload: FUN_1400fdac0)
 *   [4] +0x20  bool resetDevice()                        (Sahara: FUN_1400f02a0, Firehose: FUN_1400f6440, Dload: FUN_1400fdb20)
 *   [5] +0x28  uint32_t getSectorSize() const            (Sahara: FUN_1400f0610, Firehose: FUN_1400f6520, Dload: FUN_1400fdde0)
 *   [6] +0x30  int64_t readSectors(cancelFlag, sink, startSector, numSectors, physPart)
 *                                                        (Sahara: FUN_1400f0670, Firehose: FUN_1400f65d0, Dload: FUN_1400fdee0)
 *
 * Memory layout (0x238 bytes):
 *   +0x000  vftable
 *   +0x008  serial::CSerialPort *m_port
 *   +0x010  bool m_gptHeaderLoaded
 *   +0x011  bool m_gptEntriesLoaded
 *   +0x018  firehose::SGptHeaderSector m_gptHeader (0x200 B: +0x18..+0x217; `m_gptHeader.backupLba` is at +0x38 == `param_1[7]`!)
 *   +0x218  std::vector<firehose::SGptPartitionEntry> m_partitions (+0x218..+0x22F)
 *   +0x230  uint64_t m_progressBytes
 * ============================================================================ */
class CProtocol {
public:
    explicit CProtocol(serial::CSerialPort *port = nullptr);
    virtual ~CProtocol();                                                /* vft [0] +0x00 */

    virtual bool     probeMode() = 0;                                    /* vft [1] +0x08 */
    virtual bool     connectProtocol() = 0;                              /* vft [2] +0x10 */
    virtual bool     uploadProgrammer(edl::IProgrammerStream *prog) = 0; /* vft [3] +0x18 */
    virtual bool     resetDevice() = 0;                                  /* vft [4] +0x20 */
    virtual uint32_t getSectorSize() const = 0;                          /* vft [5] +0x28 */
    virtual int64_t  readSectors(const uint8_t *cancelFlag,
                                 edl::IOutputByteSink *sink,
                                 int64_t startSector,
                                 int64_t numSectors,
                                 uint8_t physicalPartition) = 0;         /* vft [6] +0x30 */

    /* Domain GPT & dump methods (`Protocol.cpp` `FUN_1400f4a80..0x1400f51f0`) */
    bool ensureGptLoaded(bool headerOnly = false);                       /* FUN_1400f4a80 */
    bool readGptHeader();                                                /* FUN_1400f4ad0 */
    bool readGptEntries();                                               /* FUN_1400f4d90 */

    const firehose::SGptPartitionEntry &partitionAt(size_t index) const; /* FUN_1400f4f40 */
    size_t partitionCount() const noexcept { return m_partitions.size(); }
    int64_t partitionSizeInBytes(const firehose::SGptPartitionEntry &entry) const; /* FUN_1400f4f80 */

    bool downloadPartition(const uint8_t *cancelFlag,
                           const firehose::SGptPartitionEntry &entry,
                           edl::IOutputByteSink &sink);                  /* FUN_1400f4fb0 */
    bool downloadFullDump(const uint8_t *cancelFlag,
                          edl::IOutputByteSink &sink);                   /* FUN_1400f5120 / FUN_1400e16a0 */
    int64_t totalDumpSizeInBytes() const;                                /* FUN_1400f51f0 */

    bool isGptHeaderLoaded() const noexcept { return m_gptHeaderLoaded; }
    bool isGptEntriesLoaded() const noexcept { return m_gptEntriesLoaded; }
    const firehose::SGptHeaderSector &gptHeader() const noexcept { return m_gptHeader; }
    const std::vector<firehose::SGptPartitionEntry> &partitions() const noexcept { return m_partitions; }

    uint64_t progressBytes() const noexcept { return m_progressBytes; }
    void resetProgress() noexcept { m_progressBytes = 0; }
    serial::CSerialPort *serialPort() const noexcept { return m_port; }

protected:
    serial::CSerialPort                       *m_port             = nullptr; /* +0x008 */
    bool                                       m_gptHeaderLoaded  = false;   /* +0x010 */
    bool                                       m_gptEntriesLoaded = false;   /* +0x011 */
    firehose::SGptHeaderSector                 m_gptHeader        = {};      /* +0x018..+0x217 */
    std::vector<firehose::SGptPartitionEntry>  m_partitions;                 /* +0x218..+0x22F */
    uint64_t                                   m_progressBytes    = 0;       /* +0x230 */
};

} // namespace protocol

#endif /* MOBILEDIT_QUNLOCKING_EDL_PROTOCOL_H */
