/*
 * include/qunlocking/edl/firehose_protocol.h
 * Reconstructed Qualcomm Firehose XML protocol (`<nop/>`, `<configure MemoryName="emmc/ufs" .../>`,
 * `<read SECTOR_SIZE_IN_BYTES="..." num_partition_sectors="..." physical_partition_number="..." start_sector="..."/>`,
 * `<power value="reset"/>`, `<sig TargetName="sig" size_in_bytes="256" verbose="1"/>` Xiaomi EDL authcode bypass,
 * and buffered raw sector streaming).
 *
 * Original unit: qme\src\edl_dump\FirehoseProtocol.cpp (0x1400f5dd0..0x1400f84d0)
 */
#ifndef MOBILEDIT_QUNLOCKING_EDL_FIREHOSE_PROTOCOL_H
#define MOBILEDIT_QUNLOCKING_EDL_FIREHOSE_PROTOCOL_H

#include <cstddef>
#include <cstdint>
#include <vector>
#include "edl_protocol.h"

namespace firehose {

inline constexpr uint32_t kDefaultFirehosePayloadSize = 0x100000U; /* 1 MiB */
inline constexpr int64_t  kFirehoseMaxSectorsPerRead  = 0x8000LL;  /* 32,768 sectors per <read/> */

/* Firehose status return codes from `readXmlStatusResponse` (`FUN_1400f7960`) */
enum EFirehoseStatus : int32_t {
    FirehoseStatusError     = -1,
    FirehoseStatusAck       = 0, /* `<response value="ACK" .../>` */
    FirehoseStatusNak       = 1, /* `<response value="NAK" .../>` (with adjusted MaxPayloadSizeToTargetInBytes / MemoryName) */
    FirehoseStatusRawStream = 2  /* Non-XML raw sector data waiting in m_rxBuffer (`param_3 & 2`) */
};

/* Firehose read mode flags (`FUN_1400f73f0`) */
enum EFirehoseReadMode : uint32_t {
    FirehoseReadRawBytes     = 0, /* Drain m_rxBuffer first, then direct serial read */
    FirehoseReadXmlBlocking  = 1, /* Read up to 3 packets until `</data>` is found */
    FirehoseReadXmlIfPresent = 2  /* Peek `<?xml`..`</data>` from m_rxBuffer without consuming raw sector bytes */
};

/* ============================================================================
 * SFirehoseConfig — Firehose `<configure .../>` parameters (`+0x238..+0x34B`, 0x114 B)
 * Initialized by `FUN_1400f5f60` / `FUN_1400f5dd0`:
 *   +0x00 (this+0x238): char     memoryName[8]    ("emmc" = 0x636d6d65)
 *   +0x08 (this+0x240): uint8_t  skipWrite        (0)
 *   +0x09 (this+0x241): uint8_t  skipStorageInit  (0)
 *   +0x0A (this+0x242): uint8_t  zlpAwareHost     (1; `0x100` word at +0x09 -> +0x09=0, +0x0A=1)
 *   +0x0C (this+0x244): int32_t  maxPayloadSizeToTargetInBytes (0x100000)
 *   +0x10 (this+0x248): int32_t  ackRawDataEveryNumPackets     (4)
 *   +0x14 (this+0x24C): char     targetName[256]  ("")
 * ============================================================================ */
struct SFirehoseConfig {
    char    memoryName[8];                    /* +0x00: "emmc" or "ufs" */
    uint8_t skipWrite;                        /* +0x08 */
    uint8_t skipStorageInit;                  /* +0x09 */
    uint8_t zlpAwareHost;                     /* +0x0A */
    uint8_t pad0B;                            /* +0x0B */
    int32_t maxPayloadSizeToTargetInBytes;    /* +0x0C: default 0x100000 */
    int32_t ackRawDataEveryNumPackets;        /* +0x10: default 4 */
    char    targetName[256];                  /* +0x14..+0x113 */

    SFirehoseConfig() noexcept; /* FUN_1400f5f60 */
};

/* ============================================================================
 * firehose::CFirehose — Qualcomm Firehose XML Partition Reader (0x390 B)
 *
 * Memory layout (`FUN_1400e29c0` / `FUN_1400f5dd0`):
 *   +0x000..+0x237  protocol::CProtocol base (0x238 B)
 *   +0x238..+0x34B  SFirehoseConfig      m_config
 *   +0x34C          int32_t              m_activeMaxPayloadSize (0x100000, updated on NAK)
 *   +0x350..+0x367  std::vector<uint8_t> m_workBuffer (1 MiB scratch buffer for XML & raw sector chunks)
 *   +0x368..+0x37F  std::vector<uint8_t> m_rxBuffer   (1 MiB lookahead ring/buffer)
 *   +0x380          uint8_t             *m_rxReadPtr  (current unread cursor inside m_rxBuffer)
 *   +0x388          size_t               m_rxAvailable(remaining unread bytes in m_rxBuffer)
 * ============================================================================ */
class CFirehose : public protocol::CProtocol {
public:
    explicit CFirehose(serial::CSerialPort *port = nullptr); /* FUN_1400f5dd0 */
    ~CFirehose() override;                                   /* FUN_1400f5fc0 / FUN_1400f60d0 */

    /* protocol::CProtocol overrides */
    bool     probeMode() override;                                    /* vft [1] FUN_1400f61c0 (<nop/>) */
    bool     connectProtocol() override;                              /* vft [2] FUN_1400f6370 */
    bool     uploadProgrammer(edl::IProgrammerStream *prog) override; /* vft [3] FUN_1400f63e0 ("Not available.") */
    bool     resetDevice() override;                                  /* vft [4] FUN_1400f6440 (<power value="reset"/>) */
    uint32_t getSectorSize() const override;                          /* vft [5] FUN_1400f6520 ("ufs"->4096, "emmc"->512) */
    int64_t  readSectors(const uint8_t *cancelFlag,
                         edl::IOutputByteSink *sink,
                         int64_t startSector,
                         int64_t numSectors,
                         uint8_t physicalPartition) override;         /* vft [6] FUN_1400f65d0 */

    /* Internal Firehose XML operations */
    int64_t readSectorChunk(edl::IOutputByteSink *sink,
                            int64_t startSector,
                            uint64_t numSectors,
                            uint8_t physicalPartition);               /* FUN_1400f66f0 */
    bool    sendConfigure(SFirehoseConfig *cfg);                      /* FUN_1400f6bf0 */
    size_t  readBufferedData(uint8_t *dst, size_t maxLen, uint32_t modeFlags); /* FUN_1400f73f0 */
    int32_t readXmlStatusResponse(SFirehoseConfig *cfg, uint32_t readModeFlags); /* FUN_1400f7960 (FirehoseProtocol_configureAndRead) */
    bool    sendXiaomiAuthCode();                                     /* FUN_1400f84d0 */

    SFirehoseConfig &config() noexcept { return m_config; }
    const SFirehoseConfig &config() const noexcept { return m_config; }
    int32_t activeMaxPayloadSize() const noexcept { return m_activeMaxPayloadSize; }

    /* Allows tests to disable retry backoff sleep */
    void setSkipRetrySleepForTesting(bool skip) noexcept { m_skipSleepForTesting = skip; }

private:
    SFirehoseConfig      m_config;                                           /* +0x238..+0x34B */
    int32_t              m_activeMaxPayloadSize = kDefaultFirehosePayloadSize; /* +0x34C */
    std::vector<uint8_t> m_workBuffer;                                       /* +0x350..+0x367 */
    std::vector<uint8_t> m_rxBuffer;                                         /* +0x368..+0x37F */
    size_t               m_rxReadOffset         = 0;                         /* +0x380 (offset into m_rxBuffer) */
    size_t               m_rxAvailable          = 0;                         /* +0x388 */
    bool                 m_skipSleepForTesting  = false;
};

} // namespace firehose

#endif /* MOBILEDIT_QUNLOCKING_EDL_FIREHOSE_PROTOCOL_H */
