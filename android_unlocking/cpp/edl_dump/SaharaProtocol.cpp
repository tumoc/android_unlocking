/*
 * edl_dump/SaharaProtocol.cpp
 * Reconstructed C++17 — Original compilation unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\SaharaProtocol.cpp
 * Source carved unit: ../src/12_edl_dump_qualcomm.c (VA 0x1400ef620..0x1400f4930)
 *
 * VA Accountability Ledger (100% of carved VAs in SaharaProtocol.cpp range):
 *   - 0x1400ef620 (FUN_1400ef620): sahara::CSahara::~CSahara (scalar deleting dtor)
 *   - 0x1400ef6e0..0x1400ef740 (FUN_1400ef6e0, FUN_1400ef740): CSahara non-deleting dtor & vector cleanup
 *   - 0x1400ef7e0 (FUN_1400ef7e0): sahara::CSahara::probeMode (`SaharaProtocol_handshakeAndUpload` alias)
 *   - 0x1400f01a0 (FUN_1400f01a0): sahara::CSahara::connectProtocol (vft [2], logs "Not available.")
 *   - 0x1400f0200 (FUN_1400f0200): sahara::CSahara::uploadProgrammer (vft [3])
 *   - 0x1400f02a0 (FUN_1400f02a0): sahara::CSahara::resetDevice (vft [4], Sahara Reset 0x07 -> 0x08)
 *   - 0x1400f0610 (FUN_1400f0610): sahara::CSahara::getSectorSize (vft [5], logs "Not available.")
 *   - 0x1400f0670 (FUN_1400f0670): sahara::CSahara::readSectors (vft [6], logs "Not available.")
 *   - 0x1400f06d0 (FUN_1400f06d0): sahara::CSahara::handshakeHello
 *   - 0x1400f0ba0 (FUN_1400f0ba0): sahara::CSahara::switchMode
 *   - 0x1400f0fa0 (FUN_1400f0fa0): sahara::CSahara::pblCommandModeFallbackHack
 *   - 0x1400f11f0 (FUN_1400f11f0): sahara::CSahara::executeClientCommand
 *   - 0x1400f18c0 (FUN_1400f18c0): sahara::CSahara::streamProgrammerImage
 *   - 0x1400f2980 (FUN_1400f2980): sahara::CSahara::validateResponsePacket
 *   - 0x1400f2a90..0x1400f4930 (FUN_1400f2a90, FUN_1400f2ad0, FUN_1400f2bf0, FUN_1400f2c80,
 *     FUN_1400f2d30, FUN_1400f2e20, FUN_1400f2ec0, FUN_1400f2f50, FUN_1400f2fe0, FUN_1400f30a0,
 *     FUN_1400f3150, FUN_1400f31b0, FUN_1400f3250, FUN_1400f32c0, FUN_1400f3310, FUN_1400f33a0,
 *     FUN_1400f3430, FUN_1400f35e0, FUN_1400f3750, FUN_1400f37b0, FUN_1400f3840, FUN_1400f38f0,
 *     FUN_1400f3a50, FUN_1400f3ad0, FUN_1400f3b30, FUN_1400f3b80, FUN_1400f3c10, FUN_1400f3c60,
 *     FUN_1400f3cb0, FUN_1400f3cf0, FUN_1400f3d20, FUN_1400f3d90, FUN_1400f3da0, FUN_1400f3dc0,
 *     FUN_1400f3df0, FUN_1400f3f50, FUN_1400f3fa0, FUN_1400f4050, FUN_1400f4140, FUN_1400f4160,
 *     FUN_1400f4190, FUN_1400f4200, FUN_1400f4280, FUN_1400f4310, FUN_1400f4410, FUN_1400f4470,
 *     FUN_1400f44e0, FUN_1400f4510, FUN_1400f45a0, FUN_1400f4600, FUN_1400f4690, FUN_1400f4780,
 *     FUN_1400f47c0, FUN_1400f4840, FUN_1400f48a0, FUN_1400f4930):
 *     Folded MSVC `std::vector<uint32_t>`, `std::vector<uint64_t>`, `std::vector<uint8_t>`,
 *     `std::this_thread::sleep_for` (`FUN_1400f2f50`), `memcpy_s` (`FUN_1400f3fa0`), and
 *     `std::string` helpers into clean RAII C++17.
 */

#include "qunlocking/edl/sahara_protocol.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <thread>
#include <vector>

namespace sahara {

CSahara::CSahara(serial::CSerialPort *port)
    : protocol::CProtocol(port) {}

/* [VA: 0x1400ef620 | MOBILeditForensic.exe.c:78733 | FUN_1400ef620]
 * [VA: 0x1400ef740 | MOBILeditForensic.exe.c:78790 | FUN_1400ef740]
 * Reconstructed: sahara::CSahara::~CSahara
 * Original unit: SaharaProtocol.cpp
 */
CSahara::~CSahara() = default;

/* [VA: 0x1400f2980 | MOBILeditForensic.exe.c:80782 | FUN_1400f2980]
 * Reconstructed: sahara::CSahara::validateResponsePacket
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0x18c, 0x195)
 */
bool CSahara::validateResponsePacket(uint32_t expectedCmd,
                                     const void *packetData,
                                     size_t packetLen) {
    if (packetLen == 0 || !packetData) {
        qDebug() << "No data to validate"; // SaharaProtocol.cpp:396
        return false;
    }

    uint32_t cmd = 0;
    std::memcpy(&cmd, packetData, std::min<size_t>(sizeof(cmd), packetLen));

    /* Check for unexpected Sahara EndImageTx (cmd == 4, len == 0x10, status != 0) error packet */
    if (cmd == SaharaCmdEndImageTx && packetLen == 0x10U) {
        uint32_t errStatus = 0;
        std::memcpy(&errStatus, static_cast<const uint8_t *>(packetData) + 12, sizeof(errStatus));
        if (errStatus != 0) {
            qCritical() << "Error response: " << errStatus; // SaharaProtocol.cpp:405
            return false;
        }
    }

    if (expectedCmd != 0 && cmd != expectedCmd) {
        return expectedCmd == SaharaCmdReadData; /* Binary `param_2 == 3` allows ReadData64 (0x12) */
    }
    return true;
}

/* [VA: 0x1400ef7e0 | MOBILeditForensic.exe.c:78819 | FUN_1400ef7e0]
 * Reconstructed: sahara::CSahara::probeMode
 *                (EVIDENCE: structs.h §7 alias SaharaProtocol_handshakeAndUpload)
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0x18, 0x1a, 0x21, 0x29, 0x31, 0x3d)
 *
 * Handshakes into Sahara Command Mode (`mode = 3`), waits for `SaharaCmdCmdReady (0x0B)`,
 * extracts Serial (`0x01`), MSM HWID (`0x02`), deduplicated OEM PK Hash (`0x03` — checks
 * repeated 48-byte SHA-384, 32-byte SHA-256, or 20-byte SHA-1 chains!), and SBL Version (`0x07`),
 * then switches device back to Image Transfer Pending (`mode = 0`) via `switchMode(0, true)`.
 */
bool CSahara::probeMode() {
    if (!m_port) {
        return false;
    }

    if (!handshakeHello(/*readHelloFirst=*/true, SaharaModeCommand)) {
        return false;
    }

    uint32_t cmdReadyBuf[4] = {};
    const size_t bytesRead = m_port->read(cmdReadyBuf, sizeof(cmdReadyBuf));
    qDebug() << "Packet read:\n" << edl::formatPacketHexDump(cmdReadyBuf, bytesRead).c_str(); // SaharaProtocol.cpp:24

    if (!validateResponsePacket(SaharaCmdCmdReady, cmdReadyBuf, bytesRead) ||
        cmdReadyBuf[0] != SaharaCmdCmdReady) {
        qCritical() << "Unexpected response for command mode."; // SaharaProtocol.cpp:26
        return false;
    }

    /* 1. Client Command 0x01: Serial Number (`uint32_t`) */
    std::vector<uint32_t> serialWords(0x40, 0);
    size_t serialBytes = executeClientCommand(SaharaClientCmdSerialNum,
                                              serialWords.data(),
                                              serialWords.size() * sizeof(uint32_t));
    serialWords.resize(serialBytes / sizeof(uint32_t));
    qInfo() << "Serial: "
            << edl::formatPacketHexDump(serialWords.data(), serialWords.size() * sizeof(uint32_t)).c_str(); // SaharaProtocol.cpp:33
    if (!serialWords.empty()) {
        m_deviceInfo.serial = serialWords[0];
    }

    /* 2. Client Command 0x02: MSM HWID (`uint64_t` array; binary checks `1 < uVar8` or non-empty) */
    std::vector<uint64_t> msmQwords(0x20, 0);
    size_t msmBytes = executeClientCommand(SaharaClientCmdMsmHwId,
                                           msmQwords.data(),
                                           msmQwords.size() * sizeof(uint64_t));
    const size_t msmCount = msmBytes / sizeof(uint64_t);
    msmQwords.resize(msmCount);
    qInfo() << "MSM: "
            << edl::formatPacketHexDump(msmQwords.data(), msmCount * sizeof(uint64_t)).c_str(); // SaharaProtocol.cpp:41
    if (!msmQwords.empty()) {
        /* Note: binary checks `1 < uVar8` when device returns multiple HWID slots, or slot[0] on 8-byte response */
        m_deviceInfo.hwid = msmQwords[0];
    }

    /* 3. Client Command 0x03: OEM PK Hash (deduplicates repeated multi-slot hashes of 0x30 / 0x20 / 0x14 bytes!) */
    std::vector<uint8_t> pkHashBuf(0x100, 0);
    size_t pkHashBytes = executeClientCommand(SaharaClientCmdOemPkHash,
                                              pkHashBuf.data(),
                                              pkHashBuf.size());
    pkHashBuf.resize(pkHashBytes);
    qInfo() << "OEM PK Hash: "
            << edl::formatPacketHexDump(pkHashBuf.data(), pkHashBuf.size()).c_str(); // SaharaProtocol.cpp:49

    static constexpr size_t kCandidateHashSizes[3] = { 0x30U, 0x20U, 0x14U }; /* SHA-384 (48), SHA-256 (32), SHA-1 (20) */
    for (size_t candLen : kCandidateHashSizes) {
        if (pkHashBuf.size() >= candLen * 2 &&
            std::memcmp(pkHashBuf.data(), pkHashBuf.data() + candLen, candLen) == 0) {
            pkHashBuf.resize(candLen);
            break;
        }
    }
    m_deviceInfo.oemPkHash = std::move(pkHashBuf);

    /* 4. Client Command 0x07: SBL1 Software Version (`uint32_t`) */
    std::vector<uint32_t> sblWords(0x40, 0);
    size_t sblBytes = executeClientCommand(SaharaClientCmdSblSwVersion,
                                           sblWords.data(),
                                           sblWords.size() * sizeof(uint32_t));
    sblWords.resize(sblBytes / sizeof(uint32_t));
    qInfo() << "SBL Version: "
            << edl::formatPacketHexDump(sblWords.data(), sblWords.size() * sizeof(uint32_t)).c_str(); // SaharaProtocol.cpp:61
    if (!sblWords.empty()) {
        m_deviceInfo.sblVersion = sblWords[0];
    }

    /* Switch from Command Mode back to Image Transfer Pending (`mode = 0`, `expectHelloAndReply = true`) */
    return switchMode(SaharaModeImageTxPending, /*expectHelloAndReply=*/true);
}

/* [VA: 0x1400f01a0 | MOBILeditForensic.exe.c:79216 | FUN_1400f01a0]
 * Reconstructed: sahara::CSahara::connectProtocol (vft slot [2])
 * Original unit: SaharaProtocol.cpp (QMessageLogger line 0x4a)
 */
bool CSahara::connectProtocol() {
    qCritical() << "Not available."; // SaharaProtocol.cpp:74
    return false;
}

/* [VA: 0x1400f0200 | MOBILeditForensic.exe.c:79237 | FUN_1400f0200]
 * Reconstructed: sahara::CSahara::uploadProgrammer (vft slot [3])
 * Original unit: SaharaProtocol.cpp (QMessageLogger line 0x51)
 */
bool CSahara::uploadProgrammer(edl::IProgrammerStream *prog) {
    if (prog && prog->size() != 0) {
        return streamProgrammerImage(*prog);
    }
    qCritical() << "No valid programmer provided."; // SaharaProtocol.cpp:81
    return false;
}

/* [VA: 0x1400f02a0 | MOBILeditForensic.exe.c:79266 | FUN_1400f02a0]
 * Reconstructed: sahara::CSahara::resetDevice (vft slot [4])
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0x5d, 0x60, 0x66, 0x68)
 */
bool CSahara::resetDevice() {
    if (!m_port) {
        return false;
    }

    const SSaharaPacketHeader resetReq{ SaharaCmdResetReq, 8U };
    qDebug() << "Packet write:\n"
             << edl::formatPacketHexDump(&resetReq, sizeof(resetReq)).c_str(); // SaharaProtocol.cpp:93

    if (m_port->write(&resetReq, sizeof(resetReq)) != sizeof(resetReq)) {
        qCritical() << "Failed to write reset request."; // SaharaProtocol.cpp:96
        return false;
    }

    uint32_t resetResp[3] = {};
    const size_t bytesRead = m_port->read(resetResp, sizeof(resetResp));
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(resetResp, bytesRead).c_str(); // SaharaProtocol.cpp:102

    if (validateResponsePacket(SaharaCmdResetResp, resetResp, bytesRead) &&
        resetResp[0] == SaharaCmdResetResp) {
        return true;
    }

    qCritical() << "Invalid reset request response"; // SaharaProtocol.cpp:104
    return false;
}

/* [VA: 0x1400f0610 | MOBILeditForensic.exe.c:79394 | FUN_1400f0610]
 * Reconstructed: sahara::CSahara::getSectorSize (vft slot [5])
 * Original unit: SaharaProtocol.cpp (QMessageLogger line 0x76)
 */
uint32_t CSahara::getSectorSize() const {
    qCritical() << "Not available."; // SaharaProtocol.cpp:118
    return 0;
}

/* [VA: 0x1400f0670 | MOBILeditForensic.exe.c:79414 | FUN_1400f0670]
 * Reconstructed: sahara::CSahara::readSectors (vft slot [6])
 * Original unit: SaharaProtocol.cpp (QMessageLogger line 0x7d)
 */
int64_t CSahara::readSectors(const uint8_t * /*cancelFlag*/,
                             edl::IOutputByteSink * /*sink*/,
                             int64_t /*startSector*/,
                             int64_t /*numSectors*/,
                             uint8_t /*physicalPartition*/) {
    qCritical() << "Not available."; // SaharaProtocol.cpp:125
    return 0;
}

/* [VA: 0x1400f06d0 | MOBILeditForensic.exe.c:79434 | FUN_1400f06d0]
 * Reconstructed: sahara::CSahara::handshakeHello
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0x87, 0x8a, 0x8d, 0x92, 0xa2, 0xa5)
 */
bool CSahara::handshakeHello(bool readHelloFirst, uint32_t targetMode) {
    if (!m_port) {
        return false;
    }

    if (!readHelloFirst) {
        m_port->purge();
    } else {
        SSaharaHelloReq helloReq = {};
        /* Read 48-byte Hello request with 10ms quick probe timeout (`*(puVar5 + 0x14) = 10`) */
        const size_t bytesRead = m_port->read(&helloReq, sizeof(helloReq), /*tempTimeoutMs=*/10);
        qDebug() << "Packet read:\n"
                 << edl::formatPacketHexDump(&helloReq, bytesRead).c_str(); // SaharaProtocol.cpp:135

        const bool validHello = validateResponsePacket(SaharaCmdHelloReq, &helloReq, bytesRead) &&
                                (helloReq.header.command == SaharaCmdHelloReq);
        if (validHello) {
            if (helloReq.mode != SaharaModeImageTxPending) {
                qCritical() << "Device is not in expected mode: " << helloReq.mode; // SaharaProtocol.cpp:146
            }
        } else {
            qWarning() << "No valid hello request."; // SaharaProtocol.cpp:138
            if (!pblCommandModeFallbackHack()) {
                qCritical() << "Did not received hello packet."; // SaharaProtocol.cpp:141
                return false;
            }
        }
    }

    SSaharaHelloResp helloResp = {};
    helloResp.header.command   = SaharaCmdHelloResp;
    helloResp.header.length    = sizeof(SSaharaHelloResp); /* 0x30 */
    helloResp.version          = 2;
    helloResp.versionSupported = 1;
    helloResp.status           = 0;
    helloResp.mode             = targetMode;

    qDebug() << "Packet write:\n"
             << edl::formatPacketHexDump(&helloResp, sizeof(helloResp)).c_str(); // SaharaProtocol.cpp:162

    const size_t written = m_port->write(&helloResp, sizeof(helloResp), /*tempTimeoutMs=*/2000);
    if (written == sizeof(helloResp)) {
        return true;
    }

    qCritical() << "Failed to write hello response."; // SaharaProtocol.cpp:165
    return false;
}

/* [VA: 0x1400f0ba0 | MOBILeditForensic.exe.c:79634 | FUN_1400f0ba0]
 * Reconstructed: sahara::CSahara::switchMode
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0xb4, 0xb7, 0xbe, 0xc5, 0xcd)
 *
 * Note: In `FUN_1400f0ba0`, `local_158 = 0x0C` (SaharaCmdSwitchMode), `local_154 = 0x0C`
 * (8-byte `uint64_t` sets `length = 0x0C` and `mode = 0x00` — `SaharaModeImageTxPending`,
 * or `targetMode` if non-zero!).
 */
bool CSahara::switchMode(uint32_t targetMode, bool expectHelloAndReply) {
    if (!m_port) {
        return false;
    }

    SSaharaSwitchModePacket switchPkt = {};
    switchPkt.header.command = SaharaCmdSwitchMode; /* 0x0C */
    switchPkt.header.length  = sizeof(SSaharaSwitchModePacket); /* 0x0C */
    switchPkt.mode           = targetMode;

    qDebug() << "Packet write:\n"
             << edl::formatPacketHexDump(&switchPkt, sizeof(switchPkt)).c_str(); // SaharaProtocol.cpp:180

    if (m_port->write(&switchPkt, sizeof(switchPkt)) != sizeof(switchPkt)) {
        qCritical() << "Failed to send packet."; // SaharaProtocol.cpp:183
        return false;
    }

    uint8_t respBuf[0x100] = {};
    const size_t bytesRead = m_port->read(respBuf, sizeof(respBuf));
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(respBuf, bytesRead).c_str(); // SaharaProtocol.cpp:190

    if (bytesRead != 0) {
        if (expectHelloAndReply) {
            SSaharaHelloReq helloPkt = {};
            if (bytesRead <= sizeof(helloPkt)) {
                std::memcpy(&helloPkt, respBuf, bytesRead);
            }
            if (validateResponsePacket(SaharaCmdHelloReq, respBuf, bytesRead) &&
                helloPkt.header.command == SaharaCmdHelloReq) {
                return handshakeHello(/*readHelloFirst=*/false, SaharaModeImageTxPending);
            }
            qCritical() << "Did not received hello packet."; // SaharaProtocol.cpp:197
            return false;
        }
        qInfo() << "Unprocessed packet received."; // SaharaProtocol.cpp:205
        (void)validateResponsePacket(0, respBuf, bytesRead);
    } else if (expectHelloAndReply) {
        qCritical() << "Did not received hello packet."; // SaharaProtocol.cpp:197
        return false;
    }

    return true;
}

/* [VA: 0x1400f0fa0 | MOBILeditForensic.exe.c:79796 | FUN_1400f0fa0]
 * Reconstructed: sahara::CSahara::pblCommandModeFallbackHack
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0xdf, 0xe5)
 *
 * When the device already sent its initial Hello before the host opened the COM port,
 * sends an unsolicited HelloResp(CommandMode=3), checks for CmdReady (0x0B) or empty read,
 * and issues SwitchMode(0, false) to force PBL to re-emit a fresh Hello packet!
 */
bool CSahara::pblCommandModeFallbackHack() {
    if (!m_port) {
        return false;
    }
    if (!handshakeHello(/*readHelloFirst=*/false, SaharaModeCommand)) {
        return false;
    }

    uint32_t probeBuf[4] = {};
    const size_t bytesRead = m_port->read(probeBuf, sizeof(probeBuf), /*tempTimeoutMs=*/10);
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(probeBuf, bytesRead).c_str(); // SaharaProtocol.cpp:223

    if (bytesRead == 0 ||
        (validateResponsePacket(SaharaCmdCmdReady, probeBuf, bytesRead) &&
         probeBuf[0] == SaharaCmdCmdReady)) {
        return switchMode(SaharaModeImageTxPending, /*expectHelloAndReply=*/false);
    }

    qCritical() << "Pbl hack failed."; // SaharaProtocol.cpp:229
    return false;
}

/* [VA: 0x1400f11f0 | MOBILeditForensic.exe.c:79900 | FUN_1400f11f0]
 * Reconstructed: sahara::CSahara::executeClientCommand
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0xef, 0xf5, 0xf8, 0xfe, 0x106, 0x109, 0x10f, 0x114)
 */
size_t CSahara::executeClientCommand(uint32_t clientCmd, void *outBuf, size_t maxOutBytes) {
    if (!m_port) {
        return 0;
    }

    /* Exact binary typo preserved: "Requesting cliend command: " */
    qInfo() << "Requesting cliend command: " << clientCmd; // SaharaProtocol.cpp:239

    const SSaharaExecuteReqPacket execReq{
        { SaharaCmdExecuteReq, sizeof(SSaharaExecuteReqPacket) },
        clientCmd
    };
    qDebug() << "Packet write:\n"
             << edl::formatPacketHexDump(&execReq, sizeof(execReq)).c_str(); // SaharaProtocol.cpp:245

    if (m_port->write(&execReq, sizeof(execReq)) != sizeof(execReq)) {
        qCritical() << "Failed to send packet."; // SaharaProtocol.cpp:248
        return 0;
    }

    SSaharaExecuteRespPacket execResp = {};
    const size_t respBytes = m_port->read(&execResp, sizeof(execResp));
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(&execResp, respBytes).c_str(); // SaharaProtocol.cpp:254

    if (!validateResponsePacket(SaharaCmdExecuteResp, &execResp, respBytes) ||
        execResp.header.command != SaharaCmdExecuteResp) {
        return 0;
    }

    if (execResp.respLen == 0) {
        qWarning() << "No data?"; // SaharaProtocol.cpp:276
        return 0;
    }

    const SSaharaExecuteReqPacket dataReq{
        { SaharaCmdExecuteData, sizeof(SSaharaExecuteReqPacket) },
        clientCmd
    };
    qDebug() << "Packet write:\n"
             << edl::formatPacketHexDump(&dataReq, sizeof(dataReq)).c_str(); // SaharaProtocol.cpp:262

    if (m_port->write(&dataReq, sizeof(dataReq)) != sizeof(dataReq)) {
        qCritical() << "Failed to send packet."; // SaharaProtocol.cpp:265
        return 0;
    }

    std::vector<uint8_t> payload(execResp.respLen, 0);
    const size_t payloadRead = m_port->read(payload.data(), payload.size());
    qDebug() << "Packet read:\n"
             << edl::formatPacketHexDump(payload.data(), payloadRead).c_str(); // SaharaProtocol.cpp:271

    if (outBuf && maxOutBytes > 0 && payloadRead > 0) {
        std::memcpy(outBuf, payload.data(), std::min<size_t>(maxOutBytes, payloadRead));
    }
    return payloadRead;
}

/* [VA: 0x1400f18c0 | MOBILeditForensic.exe.c:80169 | FUN_1400f18c0]
 * Reconstructed: sahara::CSahara::streamProgrammerImage
 * Original unit: SaharaProtocol.cpp (QMessageLogger lines 0x11c, 0x124, 0x12d, 0x12f,
 *   0x139, 0x13b, 0x146, 0x14e, 0x154, 0x159, 0x162, 0x164, 0x16d, 0x170, 0x176, 0x178, 0x181)
 */
bool CSahara::streamProgrammerImage(edl::IProgrammerStream &prog) {
    if (!m_port) {
        return false;
    }

    qInfo() << "Writing programmer to device."; // SaharaProtocol.cpp:284

    std::vector<uint8_t> chunkBuf(0x2000, 0);

    while (true) {
        SSaharaPacketHeader hdr = {};
        const size_t hdrRead = m_port->read(&hdr, sizeof(hdr));
        qDebug() << "Packet header read:\n"
                 << edl::formatPacketHexDump(&hdr, hdrRead).c_str(); // SaharaProtocol.cpp:292

        uint64_t dataOffset = 0;
        uint64_t dataLength = 0;

        if (hdr.command == SaharaCmdReadData64) { /* 0x12 */
            SSaharaReadData64Body body64 = {};
            const size_t bodyRead = m_port->read(&body64, sizeof(body64));
            qDebug() << "Packet body read:\n"
                     << edl::formatPacketHexDump(&body64, bodyRead).c_str(); // SaharaProtocol.cpp:301

            if (bodyRead != sizeof(body64)) {
                if (bodyRead == 0) {
                    qDebug() << "No data to validate"; // SaharaProtocol.cpp:396
                }
                qCritical() << "Failed to read data packet body."; // SaharaProtocol.cpp:303
                return false;
            }
            dataOffset = body64.dataOffset;
            dataLength = body64.dataLength;
        } else if (hdr.command == SaharaCmdReadData) { /* 0x03 */
            SSaharaReadDataBody body32 = {};
            const size_t bodyRead = m_port->read(&body32, sizeof(body32));
            qDebug() << "Packet body read:\n"
                     << edl::formatPacketHexDump(&body32, bodyRead).c_str(); // SaharaProtocol.cpp:313

            if (bodyRead != sizeof(body32)) {
                if (bodyRead == 0) {
                    qDebug() << "No data to validate"; // SaharaProtocol.cpp:396
                }
                qCritical() << "Failed to read data packet body."; // SaharaProtocol.cpp:315
                return false;
            }
            dataOffset = body32.dataOffset;
            dataLength = body32.dataLength;
        } else if (hdr.command == SaharaCmdEndImageTx) { /* 0x04 */
            SSaharaEndImageTxBody endBody = {};
            const size_t bodyRead = m_port->read(&endBody, sizeof(endBody));
            qDebug() << "Packet body read:\n"
                     << edl::formatPacketHexDump(&endBody, bodyRead).c_str(); // SaharaProtocol.cpp:354

            if (bodyRead != sizeof(endBody)) {
                qCritical() << "Invalid end transfer packet."; // SaharaProtocol.cpp:356
                return false;
            }
            if (endBody.status != 0) {
                qCritical() << "Error response: " << endBody.status; // SaharaProtocol.cpp:405
                qCritical() << "Invalid end transfer packet."; // SaharaProtocol.cpp:356
                return false;
            }

            /* Send Sahara Done Request (cmd = 5, length = 8 -> `0x800000005ULL`) */
            const SSaharaPacketHeader doneReq{ SaharaCmdDoneReq, 8U };
            qDebug() << "Packet write:\n"
                     << edl::formatPacketHexDump(&doneReq, sizeof(doneReq)).c_str(); // SaharaProtocol.cpp:365

            if (m_port->write(&doneReq, sizeof(doneReq)) != sizeof(doneReq)) {
                qCritical() << "Failed to write done request."; // SaharaProtocol.cpp:368
                return false;
            }

            SSaharaDoneResp doneResp = {};
            const size_t doneRead = m_port->read(&doneResp, sizeof(doneResp));
            qDebug() << "Packet read:\n"
                     << edl::formatPacketHexDump(&doneResp, doneRead).c_str(); // SaharaProtocol.cpp:374

            if (!validateResponsePacket(SaharaCmdDoneResp, &doneResp, doneRead) ||
                doneResp.header.command != SaharaCmdDoneResp) {
                qCritical() << "Invalid done request response"; // SaharaProtocol.cpp:376
                return false;
            }
            if (doneResp.imageTxStatus != 0) {
                /* Note: In some Qualcomm chipsets 0 == PENDING / 1 == COMPLETE, but binary
                 * checks `if (local_d0[2] != 0)` -> logs `"done response status: "` and fails! */
                qCritical() << "done response status: " << doneResp.imageTxStatus; // SaharaProtocol.cpp:385
                return false;
            }

            /* Set port read/write timeouts to 500ms and wait 500ms (`0x1F4`) for Firehose boot */
            m_port->setDefault500msTimeouts();
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            return true;
        } else {
            qCritical() << "Unexpected packet!"; // SaharaProtocol.cpp:345
            m_port->purge();
            return false;
        }

        /* Stream requested slice `[dataOffset .. dataOffset + dataLength)` from programmer */
        if (!prog.seek(dataOffset)) {
            qCritical() << "Failed to update programmer pointer offset."; // SaharaProtocol.cpp:326
            return false;
        }

        if (chunkBuf.size() < dataLength) {
            chunkBuf.resize(static_cast<size_t>(dataLength));
        }

        const size_t fromFile = prog.read(chunkBuf.data(), static_cast<size_t>(dataLength));
        if (fromFile != static_cast<size_t>(dataLength)) {
            qCritical() << "Failed to read data from flash programmer file."; // SaharaProtocol.cpp:334
            return false;
        }

        const size_t written = m_port->write(chunkBuf.data(), fromFile);
        if (written != fromFile) {
            qCritical() << "Failed to write data to device."; // SaharaProtocol.cpp:340
            return false;
        }
    }
}

} // namespace sahara
