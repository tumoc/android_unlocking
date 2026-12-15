/*
 * include/qunlocking/edl/sahara_protocol.h
 * Reconstructed Qualcomm Sahara v2/v3 protocol (Hello/HelloResp, Command Mode:
 * Read Serial 0x01, MSM HWID 0x02, OEM PK Hash 0x03, SBL SW Version 0x07,
 * Switch Mode 0x0C, ReadData 0x03 / ReadData64 0x12, EndImageTx 0x04, Done 0x05 / DoneResp 0x06,
 * Reset 0x07 / ResetResp 0x08).
 *
 * Original unit: qme\src\edl_dump\SaharaProtocol.cpp (0x1400ef620..0x1400f2980)
 */
#ifndef MOBILEDIT_QUNLOCKING_EDL_SAHARA_PROTOCOL_H
#define MOBILEDIT_QUNLOCKING_EDL_SAHARA_PROTOCOL_H

#include <cstddef>
#include <cstdint>
#include <vector>
#include "edl_protocol.h"

namespace sahara {

/* Sahara Packet Command IDs */
enum ESaharaCmd : uint32_t {
    SaharaCmdNone             = 0x00,
    SaharaCmdHelloReq         = 0x01, /* 48 bytes */
    SaharaCmdHelloResp        = 0x02, /* 48 bytes */
    SaharaCmdReadData         = 0x03, /* 20 bytes (32-bit offset/len) */
    SaharaCmdEndImageTx       = 0x04, /* 16 bytes */
    SaharaCmdDoneReq          = 0x05, /* 8 bytes */
    SaharaCmdDoneResp         = 0x06, /* 12 bytes */
    SaharaCmdResetReq         = 0x07, /* 8 bytes */
    SaharaCmdResetResp        = 0x08, /* 12 bytes */
    SaharaCmdMemoryDebug      = 0x09,
    SaharaCmdMemoryRead       = 0x0A,
    SaharaCmdCmdReady         = 0x0B, /* 8 bytes */
    SaharaCmdSwitchMode       = 0x0C, /* 12 bytes */
    SaharaCmdExecuteReq       = 0x0D, /* 12 bytes */
    SaharaCmdExecuteResp      = 0x0E, /* 16 bytes */
    SaharaCmdExecuteData      = 0x0F, /* 12 bytes */
    SaharaCmdMemoryDebug64    = 0x10,
    SaharaCmdMemoryRead64     = 0x11,
    SaharaCmdReadData64       = 0x12  /* 32 bytes (64-bit offset/len) */
};

/* Sahara Operational Modes (`SSaharaHelloPacket::mode`) */
enum ESaharaMode : uint32_t {
    SaharaModeImageTxPending  = 0x00,
    SaharaModeImageTxComplete = 0x01,
    SaharaModeMemoryDebug     = 0x02,
    SaharaModeCommand         = 0x03
};

/* Sahara Client Execute Command IDs (`SaharaCmdExecuteReq` / `FUN_1400f11f0`) */
enum ESaharaClientCmd : uint32_t {
    SaharaClientCmdSerialNum       = 0x01, /* 32-bit serial number */
    SaharaClientCmdMsmHwId         = 0x02, /* 64-bit HWID (MSM_ID[32] | OEM_ID[16] | MODEL_ID[16]) */
    SaharaClientCmdOemPkHash       = 0x03, /* SHA-256 (32B) or SHA-384 (48B) or SHA-1 (20B) root cert hash */
    SaharaClientCmdSblSwVersion    = 0x07  /* 32-bit SBL1 software version */
};

#pragma pack(push, 1)
struct SSaharaPacketHeader {
    uint32_t command; /* +0x00: ESaharaCmd */
    uint32_t length;  /* +0x04: Total packet size in bytes including header */
};

struct SSaharaHelloReq {
    SSaharaPacketHeader header;             /* +0x00: cmd=1, len=0x30 */
    uint32_t            version;            /* +0x08: typically 2 */
    uint32_t            versionSupported;   /* +0x0C: typically 1 */
    uint32_t            cmdPacketLength;    /* +0x10 */
    uint32_t            mode;               /* +0x14: ESaharaMode */
    uint32_t            reserved[6];        /* +0x18..+0x2F */
};

struct SSaharaHelloResp {
    SSaharaPacketHeader header;             /* +0x00: cmd=2, len=0x30 */
    uint32_t            version;            /* +0x08: 2 */
    uint32_t            versionSupported;   /* +0x0C: 1 */
    uint32_t            status;             /* +0x10: 0 (success) */
    uint32_t            mode;               /* +0x14: requested ESaharaMode */
    uint32_t            reserved[6];        /* +0x18..+0x2F */
};

struct SSaharaReadDataBody {
    uint32_t imageId;    /* +0x08 */
    uint32_t dataOffset; /* +0x0C */
    uint32_t dataLength; /* +0x10 */
};

struct SSaharaReadData64Body {
    uint64_t imageId;    /* +0x08 */
    uint64_t dataOffset; /* +0x10 */
    uint64_t dataLength; /* +0x18 */
};

struct SSaharaEndImageTxBody {
    uint32_t imageId;    /* +0x08 */
    uint32_t status;     /* +0x0C: 0 == SaharaStatusSuccess */
};

struct SSaharaDoneResp {
    SSaharaPacketHeader header;          /* +0x00: cmd=6, len=0x0C */
    uint32_t            imageTxStatus;   /* +0x08: 0 == pending/complete success */
};

struct SSaharaSwitchModePacket {
    SSaharaPacketHeader header; /* +0x00: cmd=0x0C, len=0x0C */
    uint32_t            mode;   /* +0x08: target ESaharaMode */
};

struct SSaharaExecuteReqPacket {
    SSaharaPacketHeader header;    /* +0x00: cmd=0x0D or 0x0F, len=0x0C */
    uint32_t            clientCmd; /* +0x08: ESaharaClientCmd */
};

struct SSaharaExecuteRespPacket {
    SSaharaPacketHeader header;    /* +0x00: cmd=0x0E, len=0x10 */
    uint32_t            clientCmd; /* +0x08 */
    uint32_t            respLen;   /* +0x0C */
};
#pragma pack(pop)

static_assert(sizeof(SSaharaPacketHeader) == 8, "SSaharaPacketHeader must be 8 bytes");
static_assert(sizeof(SSaharaHelloReq) == 0x30, "SSaharaHelloReq must be 48 bytes");
static_assert(sizeof(SSaharaHelloResp) == 0x30, "SSaharaHelloResp must be 48 bytes");

/* Extracted device hardware identity from Sahara Command Mode (`+0x238..+0x264` in CSahara) */
struct SSaharaDeviceInfo {
    uint32_t             serial      = 0; /* +0x238 (`FUN_1400e0ca0`) */
    uint64_t             hwid        = 0; /* +0x240 (`FUN_1400e0d10`: [63:32]=msmId, [31:16]=oemId, [15:0]=modelId) */
    std::vector<uint8_t> oemPkHash;       /* +0x248..+0x25F (`FUN_1400e0e10`: deduplicated 48/32/20B hash) */
    uint32_t             sblVersion  = 0; /* +0x260 (`FUN_1400e0e80`) */

    uint32_t msmId() const noexcept   { return static_cast<uint32_t>(hwid >> 32); }
    uint16_t oemId() const noexcept   { return static_cast<uint16_t>((hwid >> 16) & 0xFFFFU); }
    uint16_t modelId() const noexcept { return static_cast<uint16_t>(hwid & 0xFFFFU); }
};

/* ============================================================================
 * sahara::CSahara — Sahara v2/v3 Command Mode & Programmer Uploader (0x268 B)
 *
 * Memory layout (`FUN_1400e2760` / `FUN_1400ef620`):
 *   +0x000..+0x237  protocol::CProtocol base (0x238 B)
 *   +0x238          uint32_t             m_serial
 *   +0x240          uint64_t             m_hwid
 *   +0x248..+0x25F  std::vector<uint8_t> m_oemPkHash
 *   +0x260          uint32_t             m_sblVersion
 * ============================================================================ */
class CSahara : public protocol::CProtocol {
public:
    explicit CSahara(serial::CSerialPort *port = nullptr);
    ~CSahara() override; /* FUN_1400ef620 */

    /* protocol::CProtocol overrides */
    bool     probeMode() override;                                    /* vft [1] FUN_1400ef7e0 (SaharaProtocol_handshakeAndUpload) */
    bool     connectProtocol() override;                              /* vft [2] FUN_1400f01a0 ("Not available.") */
    bool     uploadProgrammer(edl::IProgrammerStream *prog) override; /* vft [3] FUN_1400f0200 */
    bool     resetDevice() override;                                  /* vft [4] FUN_1400f02a0 */
    uint32_t getSectorSize() const override;                          /* vft [5] FUN_1400f0610 ("Not available.") */
    int64_t  readSectors(const uint8_t *cancelFlag,
                         edl::IOutputByteSink *sink,
                         int64_t startSector,
                         int64_t numSectors,
                         uint8_t physicalPartition) override;         /* vft [6] FUN_1400f0670 ("Not available.") */

    /* Internal Sahara protocol steps */
    bool   handshakeHello(bool readHelloFirst, uint32_t targetMode);  /* FUN_1400f06d0 */
    bool   switchMode(uint32_t targetMode, bool expectHelloAndReply); /* FUN_1400f0ba0 */
    bool   pblCommandModeFallbackHack();                              /* FUN_1400f0fa0 */
    size_t executeClientCommand(uint32_t clientCmd, void *outBuf, size_t maxOutBytes); /* FUN_1400f11f0 */
    bool   streamProgrammerImage(edl::IProgrammerStream &prog);       /* FUN_1400f18c0 */

    static bool validateResponsePacket(uint32_t expectedCmd,
                                       const void *packetData,
                                       size_t packetLen);             /* FUN_1400f2980 */

    const SSaharaDeviceInfo &deviceInfo() const noexcept { return m_deviceInfo; }

private:
    SSaharaDeviceInfo m_deviceInfo; /* +0x238..+0x264 */
};

} // namespace sahara

#endif /* MOBILEDIT_QUNLOCKING_EDL_SAHARA_PROTOCOL_H */
