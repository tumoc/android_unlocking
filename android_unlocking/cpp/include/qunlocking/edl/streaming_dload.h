/*
 * include/qunlocking/edl/streaming_dload.h
 * Reconstructed Qualcomm Streaming DLOAD protocol over HDLC (`"QCOM fast download protocol host"`,
 * Hello `0x01`/`0x02`, Read `0x03`/`0x04`, Nop `0x09`/`0x0A`, Reset `0x0B`/`0x0C`,
 * Error `0x0D`, Log `0x0E`, Close `0x15`/`0x16`, SecurityMode `0x17`/`0x18`,
 * OpenMultiImage `0x1B` mode `0x21` / `0x1C`).
 *
 * Original unit: qme\src\edl_dump\StreamingDloadProtocol.cpp (0x1400fd3d0..0x1400ff240)
 */
#ifndef MOBILEDIT_QUNLOCKING_EDL_STREAMING_DLOAD_H
#define MOBILEDIT_QUNLOCKING_EDL_STREAMING_DLOAD_H

#include <cstddef>
#include <cstdint>
#include <vector>
#include "hdlc_protocol.h"

namespace streaming_dload {

inline constexpr size_t kStreamingDloadBufferSize = 0x808; /* 2056 bytes */

enum EStreamingDloadCmd : uint8_t {
    DloadCmdHelloReq        = 0x01,
    DloadCmdHelloResp       = 0x02,
    DloadCmdReadReq         = 0x03,
    DloadCmdReadResp        = 0x04,
    DloadCmdNopReq          = 0x09,
    DloadCmdNopResp         = 0x0A,
    DloadCmdResetReq        = 0x0B,
    DloadCmdResetResp       = 0x0C,
    DloadCmdErrorResp       = 0x0D,
    DloadCmdLogResp         = 0x0E,
    DloadCmdCloseReq        = 0x15,
    DloadCmdCloseResp       = 0x16,
    DloadCmdSecurityModeReq = 0x17,
    DloadCmdSecurityModeResp= 0x18,
    DloadCmdOpenMultiReq    = 0x1B,
    DloadCmdOpenMultiResp   = 0x1C
};

/* Feature bits negotiated in Hello (`0x1F` sent by host; bit 0 = uncompressed, bit 3 = multi-image) */
inline constexpr uint8_t kDloadFeatureUncompressed = 0x01;
inline constexpr uint8_t kDloadFeatureMultiImage   = 0x08;
inline constexpr uint8_t kDloadMultiImageEmmcUser  = 0x21;

struct SStreamingDloadHelloConfig {
    char    magic[32];         /* +0x00 (this+0x238): "QCOM fast download protocol host" */
    uint8_t padText[224];      /* +0x20..+0xFF */
    uint8_t maxVersion;        /* +0x100 (this+0x338): 0x05 */
    uint8_t compatibleVersion; /* +0x101 (this+0x339): 0x02 (`0x0205` LE word) */

    SStreamingDloadHelloConfig() noexcept; /* FUN_1400fd500 */
};

/* ============================================================================
 * streaming_dload::CStreamingDload — Qualcomm Streaming DLOAD Reader (0x368 B)
 *
 * Vftable slot order (note slots [1] & [2] in binary `StreamingDloadProtocol.cpp`!):
 *   [0] +0x00  ~CStreamingDload()                        (FUN_1400fd580)
 *   [1] +0x08  bool probeMode()                          (FUN_1400fd7d0: sends NOP 0x09 + 4-byte rand ID, expects 0x0A)
 *   [2] +0x10  bool connectProtocol()                    (FUN_1400fd6e0: Hello -> SecurityMode(0) -> OpenMulti(0x21))
 *   [3] +0x18  bool uploadProgrammer(prog)               (FUN_1400fdac0: "Not implemented.")
 *   [4] +0x20  bool resetDevice()                        (FUN_1400fdb20: CloseMulti -> Reset 0x0B -> 0x0C)
 *   [5] +0x28  uint32_t getSectorSize() const            (FUN_1400fdde0: "ufs"->4096, "emmc"->512)
 *   [6] +0x30  int64_t readSectors(...)                  (FUN_1400fdee0: Read 0x03 chunks up to maxBlockSize/0x400)
 *
 * Memory layout (`FUN_1400e2bf0` / `FUN_1400fd3d0`, 0x368 B):
 *   +0x000..+0x237  hdlc::CHdlcSerialProtocol base (0x238 B)
 *   +0x238..+0x339  SStreamingDloadHelloConfig m_helloCfg ("QCOM fast download protocol host", ver 5/2)
 *   +0x33C          bool     m_helloNegotiated
 *   +0x33E          uint8_t  m_openMultiMode (0 when closed, 0x21 when open)
 *   +0x340          uint32_t m_maxBlockSize  (default 0x400 = 1024, updated from HelloResp+0x23)
 *   +0x344          char     m_memoryName[8] (default "emmc")
 *   +0x34C          uint8_t  m_featureBits   (negotiated feature bits from HelloResp tail)
 *   +0x350..+0x367  std::vector<uint8_t> m_ioBuffer (0x808 B)
 * ============================================================================ */
class CStreamingDload : public hdlc::CHdlcSerialProtocol {
public:
    explicit CStreamingDload(serial::CSerialPort *port = nullptr); /* FUN_1400fd3d0 */
    ~CStreamingDload() override;                                   /* FUN_1400fd580 / FUN_1400fd640 */

    /* protocol::CProtocol overrides */
    bool     probeMode() override;                                    /* vft [1] FUN_1400fd7d0 */
    bool     connectProtocol() override;                              /* vft [2] FUN_1400fd6e0 */
    bool     uploadProgrammer(edl::IProgrammerStream *prog) override; /* vft [3] FUN_1400fdac0 */
    bool     resetDevice() override;                                  /* vft [4] FUN_1400fdb20 */
    uint32_t getSectorSize() const override;                          /* vft [5] FUN_1400fdde0 */
    int64_t  readSectors(const uint8_t *cancelFlag,
                         edl::IOutputByteSink *sink,
                         int64_t startSector,
                         int64_t numSectors,
                         uint8_t physicalPartition) override;         /* vft [6] FUN_1400fdee0 */

    /* Internal Streaming DLOAD commands */
    bool sendHelloHandshake();   /* FUN_1400fe450 */
    bool sendOpenMultiImage();   /* FUN_1400fe9e0 */
    void closeMultiImageIfOpen();/* FUN_1400fecb0 */
    bool sendSecurityMode();     /* FUN_1400fef80 */

    static bool validateResponse(uint8_t expectedCmd,
                                 const uint8_t *data,
                                 size_t len); /* FUN_1400ff240 */

    uint32_t maxBlockSize() const noexcept { return m_maxBlockSize; }
    uint8_t  featureBits() const noexcept { return m_featureBits; }
    uint8_t  openMultiMode() const noexcept { return m_openMultiMode; }

private:
    SStreamingDloadHelloConfig m_helloCfg;                            /* +0x238..+0x339 */
    bool                       m_helloNegotiated = false;             /* +0x33C */
    uint8_t                    m_openMultiMode   = 0;                 /* +0x33E */
    uint32_t                   m_maxBlockSize    = 0x400;             /* +0x340 */
    char                       m_memoryName[8]   = {'e','m','m','c',0,0,0,0}; /* +0x344 */
    uint8_t                    m_featureBits     = 0;                 /* +0x34C */
    std::vector<uint8_t>       m_ioBuffer;                            /* +0x350..+0x367 (0x808 B) */
};

} // namespace streaming_dload

#endif /* MOBILEDIT_QUNLOCKING_EDL_STREAMING_DLOAD_H */
