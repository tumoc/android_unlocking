/*
 * edl_dump/edl.cpp
 * Reconstructed Qualcomm EDL 9008/9006 session manager (`edl::CEdlSession`) and
 * C-compatible `edl_lib_*` public API (port discovery, Sahara -> Firehose XML ->
 * Streaming DLOAD negotiation, Sahara Command Mode HWID/Serial/OEM_PK_HASH/SBL queries,
 * GPT table inspection, and synchronous + asynchronous partition / full-disk dump).
 *
 * Original unit: c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\edl.cpp
 * Carved VA coverage ledger (100% of 0x1400dfc70..0x1400e2df0 accounted for):
 *   Domain functions reconstructed below:
 *     - 0x1400dfc70 (FUN_1400dfc70) : discoveredPortCache() thread-safe singleton vector<wstring>
 *     - 0x1400dfd90 (FUN_1400dfd90) : edl_lib_scan_ports
 *     - 0x1400dfe20 (FUN_1400dfe20) : edl_lib_get_port_name
 *     - 0x1400dff20 (FUN_1400dff20) : edl::CEdlSession::connectAndNegotiate (EdlDump_connectAndNegotiateProtocol)
 *     - 0x1400e0520 (FUN_1400e0520) : openPortAndNegotiate (EdlDump_openPortAndRun)
 *     - 0x1400e0800 (FUN_1400e0800) : edl::CEdlSession::~CEdlSession
 *     - 0x1400e0830 (FUN_1400e0830) : edl_lib_connect
 *     - 0x1400e0970 (FUN_1400e0970) : edl_lib_connect_with_programmer_file
 *     - 0x1400e0aa0 (FUN_1400e0aa0) : edl_lib_connect_from_memory
 *     - 0x1400e0b40 (FUN_1400e0b40) : edl_lib_upload_programmer_memory
 *     - 0x1400e0bd0 (FUN_1400e0bd0) : edl_lib_disconnect
 *     - 0x1400e0c10 (FUN_1400e0c10) : edl::CEdlSession scalar deleting destructor
 *     - 0x1400e0c50 (FUN_1400e0c50) : edl_lib_reset_device
 *     - 0x1400e0ca0 (FUN_1400e0ca0) : edl_lib_get_serial
 *     - 0x1400e0d10 (FUN_1400e0d10) : edl_lib_get_hwid
 *     - 0x1400e0d80 (FUN_1400e0d80) : edl_lib_get_msm_id
 *     - 0x1400e0db0 (FUN_1400e0db0) : edl_lib_get_oem_id
 *     - 0x1400e0de0 (FUN_1400e0de0) : edl_lib_get_model_id
 *     - 0x1400e0e10 (FUN_1400e0e10) : edl::CEdlSession::copyOemPkHash / edl_lib_get_oem_pk_hash
 *     - 0x1400e0e80 (FUN_1400e0e80) : edl_lib_get_sbl_version
 *     - 0x1400e0ef0 (FUN_1400e0ef0) : edl_lib_read_gpt
 *     - 0x1400e0fd0 (FUN_1400e0fd0) : edl_lib_get_partition_name
 *     - 0x1400e1110 (FUN_1400e1110) : edl_lib_get_partition_size
 *     - 0x1400e11e0 (FUN_1400e11e0) : edl_lib_read_dump_info
 *     - 0x1400e1230 (FUN_1400e1230) : edl_lib_get_dump_size
 *     - 0x1400e12b0 (FUN_1400e12b0) : edl_lib_download_partition_async (+ sync edl_lib_download_partition)
 *     - 0x1400e13d0 (FUN_1400e13d0) : runPartitionDownloadTask lambda body
 *     - 0x1400e1590 (FUN_1400e1590) : edl_lib_download_dump_async (+ sync edl_lib_download_dump)
 *     - (0x1400e16a0 is Protocol.cpp full-dump lambda body, documented in Protocol.cpp)
 *     - 0x1400e17f0 (FUN_1400e17f0) : edl_lib_get_task_status
 *     - 0x1400e18b0 (FUN_1400e18b0) : edl_lib_get_task_progress
 *     - 0x1400e18e0 (FUN_1400e18e0) : edl_lib_abort_task
 *     - 0x1400e1940 (FUN_1400e1940) : edl_lib_release_task
 *   Folded MSVC STL / PPL (`Concurrency::task<bool>`) / std::unique_ptr / std::this_thread helpers:
 *     - 0x1400dfd10..0x1400dfd40    : std::vector<std::wstring>::clear / at
 *     - 0x1400e14c0..0x1400e1510    : SEdlAsyncTask / Concurrency::task<bool> shared_ptr dtors
 *     - 0x1400e19d0..0x1400e1b20    : SEdlAsyncTask scalar deleting dtor & PPL task::is_done / get / wait
 *     - 0x1400e1b60..0x1400e1f60    : std::unique_ptr dtors, std::vector<wstring>/vector<uint8_t> assign/dtors
 *     - 0x1400e1f80                 : logger singleton init guard (`DAT_143676a10`)
 *     - 0x1400e2020                 : std::wstring_view(const wchar_t*) ctor
 *     - 0x1400e2090..0x1400e26b0    : Concurrency::details::_Task_impl<bool> state machine & vector range error
 *     - 0x1400e2720..0x1400e2810    : std::make_unique<sahara::CSahara> & unique_ptr::operator=
 *     - 0x1400e2860..0x1400e28f0    : std::this_thread::sleep_for(std::chrono::seconds(2))
 *     - 0x1400e29c0..0x1400e2d50    : std::make_unique<firehose::CFirehose> / <streaming_dload::CStreamingDload>
 *     - 0x1400e2d90..0x1400e2df0    : std::wstring(wstring_view) & make_unique<CFileProgrammerStream>
 */

#include "qunlocking/edl/edl_api.h"

#include <chrono>
#include <cstring>
#include <cwchar>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace {

/* [VA: 0x1400dfc70 | MOBILeditForensic.exe.c:67487 | FUN_1400dfc70] */
struct SPortCacheState {
    std::mutex                mutex;
    std::vector<std::wstring> ports;
};

SPortCacheState &discoveredPortCache()
{
    static SPortCacheState s_cache;
    return s_cache;
}

inline edl::CEdlSession *asSession(EdlSessionHandle h) noexcept
{
    return reinterpret_cast<edl::CEdlSession *>(h);
}

inline edl::SEdlAsyncTask *asTask(EdlTaskHandle h) noexcept
{
    return reinterpret_cast<edl::SEdlAsyncTask *>(h);
}

std::string narrowPortNameForLog(const std::wstring &wname)
{
    std::string out;
    out.reserve(wname.size());
    for (wchar_t wc : wname) {
        out.push_back((wc >= 0 && wc < 0x80) ? static_cast<char>(wc) : '?');
    }
    return out;
}

/* [VA: 0x1400e0520 | MOBILeditForensic.exe.c:67831 | FUN_1400e0520] */
uint16_t openPortAndNegotiate(uint16_t portIndex,
                              edl::IProgrammerStream *programmer,
                              EdlSessionHandle *outSession)
{
    std::wstring portName;
    {
        SPortCacheState &cache = discoveredPortCache();
        std::lock_guard<std::mutex> lock(cache.mutex);
        if (static_cast<size_t>(portIndex) >= cache.ports.size()) {
            return edl::EdlResultInvalidPortIndex; /* 2 */
        }
        portName = cache.ports[portIndex];
    }

    if (!outSession) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    auto port = std::make_unique<serial::CSerialPort>(portName, 115200U, 1000U);
    auto session = std::make_unique<edl::CEdlSession>(std::move(port));
    edl::CEdlSession *rawSession = session.release();
    *outSession = reinterpret_cast<EdlSessionHandle>(rawSession);

    if (!rawSession->port() || !rawSession->port()->isOpen()) {
        qInfo() << "Failed to connect to device on port: " << narrowPortNameForLog(portName).c_str();
        return edl::EdlResultPortConnectFailed; /* 5 */
    }

    return rawSession->connectAndNegotiate(programmer);
}

/* [VA: 0x1400e13d0 | MOBILeditForensic.exe.c:68541 | FUN_1400e13d0] */
bool runPartitionDownloadTask(edl::CEdlSession *session,
                              const uint8_t *cancelFlag,
                              uint16_t partIndex,
                              std::wstring outputFilePath)
{
    if (!session || !session->protocol()) {
        return false;
    }
    protocol::CProtocol *proto = session->protocol();
    if (static_cast<size_t>(partIndex) >= proto->partitionCount()) {
        return false;
    }

    edl::CFileByteSink fileSink(outputFilePath);
    if (!fileSink.isOpen()) {
        return false;
    }

    const firehose::SGptPartitionEntry &entry = proto->partitionAt(partIndex);
    return proto->downloadPartition(cancelFlag, entry, fileSink);
}

/* [VA: 0x1400e16a0 | MOBILeditForensic.exe.c:68681 | FUN_1400e16a0] */
bool runFullDumpDownloadTask(edl::CEdlSession *session,
                             const uint8_t *cancelFlag,
                             std::wstring outputFilePath)
{
    if (!session || !session->protocol()) {
        return false;
    }
    edl::CFileByteSink fileSink(outputFilePath);
    if (!fileSink.isOpen()) {
        return false;
    }
    return session->protocol()->downloadFullDump(cancelFlag, fileSink);
}

} // anonymous namespace

namespace edl {

CEdlSession::CEdlSession(std::unique_ptr<serial::CSerialPort> port)
    : m_port(std::move(port)),
      m_protocol(nullptr),
      m_state(EEdlSessionState::Disconnected),
      m_skipSleepForTesting(false)
{
}

/* [VA: 0x1400e0800 | MOBILeditForensic.exe.c:67959 | FUN_1400e0800]
 * [VA: 0x1400e0c10 | MOBILeditForensic.exe.c:68151 | FUN_1400e0c10] */
CEdlSession::~CEdlSession()
{
    m_protocol.reset();
    m_port.reset();
}

/* [VA: 0x1400dff20 | MOBILeditForensic.exe.c:67620 | FUN_1400dff20] */
uint16_t CEdlSession::connectAndNegotiate(IProgrammerStream *programmer)
{
    if (m_state == EEdlSessionState::Disconnected) {
        auto saharaProto = std::make_unique<sahara::CSahara>(m_port.get());
        if (!saharaProto->probeMode()) {
            qInfo() << "Device not in sahara mode. Trying specific protocols...";
        } else {
            if (!programmer || programmer->size() == 0) {
                qInfo() << "No valid programmer provided.";
                m_state    = EEdlSessionState::SaharaCmdMode;
                m_protocol = std::move(saharaProto);
                return EdlResultNoProgrammerSaharaReady; /* 6 */
            }

            if (!saharaProto->uploadProgrammer(programmer)) {
                saharaProto->resetDevice();
                return EdlResultProgrammerUploadFailed; /* 7 */
            }

            if (!m_skipSleepForTesting) {
                std::this_thread::sleep_for(std::chrono::seconds(2));
            }
        }
    } else if (m_state == EEdlSessionState::SaharaCmdMode) {
        if (!m_protocol || !m_protocol->uploadProgrammer(programmer)) {
            if (m_protocol) {
                m_protocol->resetDevice();
            }
            return EdlResultProgrammerUploadFailed; /* 7 */
        }

        if (!m_skipSleepForTesting) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }

    /* Try Firehose XML protocol first (`<nop/>` -> `<configure .../>`) */
    auto firehoseProto = std::make_unique<firehose::CFirehose>(m_port.get());
    if (firehoseProto->probeMode()) {
        if (!firehoseProto->connectProtocol()) {
            qInfo() << "Failed to connect to firehose programmer.";
            firehoseProto->resetDevice();
            return EdlResultProtocolConnectFailed; /* 8 */
        }
        m_state    = EEdlSessionState::ProtocolActive;
        m_protocol = std::move(firehoseProto);
        return EdlResultOk; /* 0 */
    }

    qInfo() << "Device not in firehose mode.";
    firehoseProto.reset();

    /* Fall back to Qualcomm Streaming DLOAD over HDLC (`NOP 0x09` -> `Hello 0x01`) */
    auto dloadProto = std::make_unique<streaming_dload::CStreamingDload>(m_port.get());
    if (!dloadProto->probeMode()) {
        qInfo() << "Device not in streaming dload mode.";
        dloadProto.reset();
        qCritical() << "No available protocol matched!";
        return EdlResultNoProtocolMatched; /* 9 */
    }

    if (!dloadProto->connectProtocol()) {
        qInfo() << "Failed to connect to streaming dload protocol.";
        dloadProto->resetDevice();
        return EdlResultProtocolConnectFailed; /* 8 */
    }

    m_state    = EEdlSessionState::ProtocolActive;
    m_protocol = std::move(dloadProto);
    return EdlResultOk; /* 0 */
}

/* [VA: 0x1400e0e10 | MOBILeditForensic.exe.c:68288 | FUN_1400e0e10] */
uint16_t CEdlSession::copyOemPkHash(std::vector<uint8_t> &outHash) const
{
    if (m_state != EEdlSessionState::SaharaCmdMode) {
        return EdlResultInvalidHandleOrState; /* 4 */
    }
    const auto *saharaProto = dynamic_cast<const sahara::CSahara *>(m_protocol.get());
    if (!saharaProto) {
        return EdlResultInvalidHandleOrState;
    }
    outHash = saharaProto->deviceInfo().oemPkHash;
    return EdlResultOk;
}

} // namespace edl

/* ============================================================================
 * C-Compatible `edl_lib_*` Public Interface
 * ============================================================================ */
extern "C" {

/* [VA: 0x1400dfd90 | MOBILeditForensic.exe.c:67540 | FUN_1400dfd90] */
uint16_t edl_lib_scan_ports(uint16_t *outPortCount)
{
    if (outPortCount) {
        *outPortCount = 0;
    }

    SPortCacheState &cache = discoveredPortCache();
    std::lock_guard<std::mutex> lock(cache.mutex);
    cache.ports.clear();

    if (!autodetect::enumerateEdlPortNames(cache.ports)) {
        return edl::EdlResultGeneralError; /* 1 */
    }

    if (outPortCount) {
        *outPortCount = static_cast<uint16_t>(cache.ports.size());
    }
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400dfe20 | MOBILeditForensic.exe.c:67566 | FUN_1400dfe20] */
uint16_t edl_lib_get_port_name(uint16_t portIndex, wchar_t *outNameBuf, uint64_t *inOutCharLen)
{
    std::wstring portName;
    {
        SPortCacheState &cache = discoveredPortCache();
        std::lock_guard<std::mutex> lock(cache.mutex);
        if (static_cast<size_t>(portIndex) >= cache.ports.size()) {
            return edl::EdlResultInvalidPortIndex; /* 2 */
        }
        portName = cache.ports[portIndex];
    }

    const uint64_t nameLen = static_cast<uint64_t>(portName.size());
    if (inOutCharLen) {
        if (outNameBuf && nameLen <= *inOutCharLen) {
            if (nameLen > 0) {
                std::memcpy(outNameBuf, portName.data(), static_cast<size_t>(nameLen) * sizeof(wchar_t));
            }
            if (nameLen < *inOutCharLen) {
                outNameBuf[nameLen] = L'\0';
            }
            *inOutCharLen = nameLen;
            return edl::EdlResultOk; /* 0 */
        }
        *inOutCharLen = nameLen;
    }
    return edl::EdlResultBufferTooSmall; /* 3 */
}

/* [VA: 0x1400e0830 | MOBILeditForensic.exe.c:67974 | FUN_1400e0830] */
uint16_t edl_lib_connect(uint16_t portIndex,
                         const wchar_t *programmerPath,
                         EdlSessionHandle *outSession)
{
    std::unique_ptr<edl::IProgrammerStream> progStream;
    if (programmerPath && programmerPath[0] != L'\0') {
        progStream = std::make_unique<edl::CFileProgrammerStream>(std::wstring(programmerPath));
    }
    return openPortAndNegotiate(portIndex, progStream.get(), outSession);
}

/* [VA: 0x1400e0970 | MOBILeditForensic.exe.c:68035 | FUN_1400e0970] */
uint16_t edl_lib_connect_with_programmer_file(EdlSessionHandle sessionHandle,
                                              const wchar_t *programmerPath)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    std::unique_ptr<edl::IProgrammerStream> progStream;
    if (programmerPath && programmerPath[0] != L'\0') {
        progStream = std::make_unique<edl::CFileProgrammerStream>(std::wstring(programmerPath));
    }
    return session->connectAndNegotiate(progStream.get());
}

/* [VA: 0x1400e0aa0 | MOBILeditForensic.exe.c:68096 | FUN_1400e0aa0] */
uint16_t edl_lib_connect_from_memory(uint16_t portIndex,
                                     const void *programmerData,
                                     uint32_t programmerSize,
                                     EdlSessionHandle *outSession)
{
    edl::CMemoryProgrammerStream memStream(programmerData, programmerSize);
    return openPortAndNegotiate(portIndex, &memStream, outSession);
}

/* [VA: 0x1400e0b40 | MOBILeditForensic.exe.c:68115 | FUN_1400e0b40] */
uint16_t edl_lib_upload_programmer_memory(EdlSessionHandle sessionHandle,
                                          const void *programmerData,
                                          uint32_t programmerSize)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }
    edl::CMemoryProgrammerStream memStream(programmerData, programmerSize);
    return session->connectAndNegotiate(&memStream);
}

/* [VA: 0x1400e0bd0 | MOBILeditForensic.exe.c:68133 | FUN_1400e0bd0] */
uint16_t edl_lib_disconnect(EdlSessionHandle sessionHandle)
{
    delete asSession(sessionHandle);
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e0c50 | MOBILeditForensic.exe.c:68167 | FUN_1400e0c50] */
uint16_t edl_lib_reset_device(EdlSessionHandle sessionHandle)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive || !session->protocol()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }
    return session->protocol()->resetDevice()
               ? edl::EdlResultOk
               : edl::EdlResultGeneralError;
}

/* [VA: 0x1400e0ca0 | MOBILeditForensic.exe.c:68191 | FUN_1400e0ca0] */
uint16_t edl_lib_get_serial(EdlSessionHandle sessionHandle, uint32_t *outSerial)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::SaharaCmdMode) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }
    const auto *saharaProto = dynamic_cast<const sahara::CSahara *>(session->protocol());
    if (!saharaProto) {
        return edl::EdlResultInvalidHandleOrState;
    }
    if (outSerial) {
        *outSerial = saharaProto->deviceInfo().serial;
    }
    return edl::EdlResultOk;
}

/* [VA: 0x1400e0d10 | MOBILeditForensic.exe.c:68217 | FUN_1400e0d10] */
uint16_t edl_lib_get_hwid(EdlSessionHandle sessionHandle, uint64_t *outHwid)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::SaharaCmdMode) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }
    const auto *saharaProto = dynamic_cast<const sahara::CSahara *>(session->protocol());
    if (!saharaProto) {
        return edl::EdlResultInvalidHandleOrState;
    }
    if (outHwid) {
        *outHwid = saharaProto->deviceInfo().hwid;
    }
    return edl::EdlResultOk;
}

/* [VA: 0x1400e0d80 | MOBILeditForensic.exe.c:68243 | FUN_1400e0d80] */
uint16_t edl_lib_get_msm_id(EdlSessionHandle sessionHandle, uint32_t *outMsmId)
{
    uint64_t hwid = 0;
    const uint16_t rc = edl_lib_get_hwid(sessionHandle, &hwid);
    if (rc == edl::EdlResultOk && outMsmId) {
        *outMsmId = static_cast<uint32_t>(hwid >> 32);
    }
    return rc;
}

/* [VA: 0x1400e0db0 | MOBILeditForensic.exe.c:68258 | FUN_1400e0db0] */
uint16_t edl_lib_get_oem_id(EdlSessionHandle sessionHandle, uint16_t *outOemId)
{
    uint64_t hwid = 0;
    const uint16_t rc = edl_lib_get_hwid(sessionHandle, &hwid);
    if (rc == edl::EdlResultOk && outOemId) {
        *outOemId = static_cast<uint16_t>((hwid >> 16) & 0xFFFFU);
    }
    return rc;
}

/* [VA: 0x1400e0de0 | MOBILeditForensic.exe.c:68273 | FUN_1400e0de0] */
uint16_t edl_lib_get_model_id(EdlSessionHandle sessionHandle, uint16_t *outModelId)
{
    uint64_t hwid = 0;
    const uint16_t rc = edl_lib_get_hwid(sessionHandle, &hwid);
    if (rc == edl::EdlResultOk && outModelId) {
        *outModelId = static_cast<uint16_t>(hwid & 0xFFFFU);
    }
    return rc;
}

/* [VA: 0x1400e0e10 | MOBILeditForensic.exe.c:68288 | FUN_1400e0e10] */
uint16_t edl_lib_get_oem_pk_hash(EdlSessionHandle sessionHandle,
                                 uint8_t *outBuf,
                                 uint64_t *inOutLen)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }
    std::vector<uint8_t> pkHash;
    const uint16_t rc = session->copyOemPkHash(pkHash);
    if (rc != edl::EdlResultOk) {
        return rc;
    }

    const uint64_t hashLen = static_cast<uint64_t>(pkHash.size());
    if (!inOutLen) {
        return edl::EdlResultBufferTooSmall; /* 3 */
    }
    if (!outBuf || *inOutLen < hashLen) {
        *inOutLen = hashLen;
        return edl::EdlResultBufferTooSmall; /* 3 */
    }
    if (hashLen > 0) {
        std::memcpy(outBuf, pkHash.data(), static_cast<size_t>(hashLen));
    }
    *inOutLen = hashLen;
    return edl::EdlResultOk;
}

/* [VA: 0x1400e0e80 | MOBILeditForensic.exe.c:68312 | FUN_1400e0e80] */
uint16_t edl_lib_get_sbl_version(EdlSessionHandle sessionHandle, uint32_t *outSblVersion)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::SaharaCmdMode) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }
    const auto *saharaProto = dynamic_cast<const sahara::CSahara *>(session->protocol());
    if (!saharaProto) {
        return edl::EdlResultInvalidHandleOrState;
    }
    if (outSblVersion) {
        *outSblVersion = saharaProto->deviceInfo().sblVersion;
    }
    return edl::EdlResultOk;
}

/* [VA: 0x1400e0ef0 | MOBILeditForensic.exe.c:68338 | FUN_1400e0ef0] */
uint16_t edl_lib_read_gpt(EdlSessionHandle sessionHandle, uint16_t *outPartitionCount)
{
    if (outPartitionCount) {
        *outPartitionCount = 0;
    }
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive || !session->protocol()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    protocol::CProtocol *proto = session->protocol();
    if (!proto->ensureGptLoaded(/*headerOnly=*/false)) {
        return edl::EdlResultGeneralError; /* 1 */
    }

    if (outPartitionCount) {
        *outPartitionCount = static_cast<uint16_t>(proto->partitionCount());
    }
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e0fd0 | MOBILeditForensic.exe.c:68366 | FUN_1400e0fd0] */
uint16_t edl_lib_get_partition_name(EdlSessionHandle sessionHandle,
                                    uint16_t partIndex,
                                    wchar_t *outNameBuf,
                                    uint64_t *inOutCharLen)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive || !session->protocol()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    protocol::CProtocol *proto = session->protocol();
    if (static_cast<size_t>(partIndex) >= proto->partitionCount()) {
        return edl::EdlResultInvalidPortIndex; /* 2: index out of range */
    }

    const firehose::SGptPartitionEntry &entry = proto->partitionAt(partIndex);
    size_t nameLen = 0;
    while (nameLen < 36 && entry.partitionName[nameLen] != 0) {
        ++nameLen;
    }

    if (outNameBuf && inOutCharLen && nameLen <= *inOutCharLen) {
        if (nameLen > 0) {
            std::memcpy(outNameBuf, entry.partitionName, nameLen * sizeof(wchar_t));
        }
        if (nameLen < *inOutCharLen) {
            outNameBuf[nameLen] = L'\0';
        }
        *inOutCharLen = static_cast<uint64_t>(nameLen);
        return edl::EdlResultOk; /* 0 */
    }
    if (inOutCharLen) {
        *inOutCharLen = static_cast<uint64_t>(nameLen);
    }
    return edl::EdlResultBufferTooSmall; /* 3 */
}

/* [VA: 0x1400e1110 | MOBILeditForensic.exe.c:68426 | FUN_1400e1110] */
uint16_t edl_lib_get_partition_size(EdlSessionHandle sessionHandle,
                                    uint16_t partIndex,
                                    int64_t *outSizeInBytes)
{
    if (outSizeInBytes) {
        *outSizeInBytes = 0;
    }
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive || !session->protocol()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    protocol::CProtocol *proto = session->protocol();
    if (static_cast<size_t>(partIndex) >= proto->partitionCount()) {
        return edl::EdlResultInvalidPortIndex; /* 2: index out of range */
    }

    if (outSizeInBytes) {
        *outSizeInBytes = proto->partitionSizeInBytes(proto->partitionAt(partIndex));
    }
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e11e0 | MOBILeditForensic.exe.c:68455 | FUN_1400e11e0] */
uint16_t edl_lib_read_dump_info(EdlSessionHandle sessionHandle)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive || !session->protocol()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    if (!session->protocol()->ensureGptLoaded(/*headerOnly=*/true)) {
        return edl::EdlResultGeneralError; /* 1 */
    }
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e1230 | MOBILeditForensic.exe.c:68472 | FUN_1400e1230] */
uint16_t edl_lib_get_dump_size(EdlSessionHandle sessionHandle, int64_t *outSizeInBytes)
{
    if (outSizeInBytes) {
        *outSizeInBytes = 0;
    }
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive || !session->protocol()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    if (outSizeInBytes) {
        *outSizeInBytes = session->protocol()->totalDumpSizeInBytes();
    }
    return edl::EdlResultOk; /* 0 */
}

/* Synchronous partition download helper wrapping `FUN_1400e13d0` */
uint16_t edl_lib_download_partition(EdlSessionHandle sessionHandle,
                                    uint16_t partIndex,
                                    const wchar_t *outputFilePath)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive ||
        !session->protocol() || !outputFilePath) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    session->protocol()->resetProgress();
    const uint8_t cancelFlag = 0;
    const bool ok = runPartitionDownloadTask(
        session, &cancelFlag, partIndex, std::wstring(outputFilePath));
    return ok ? edl::EdlResultOk : edl::EdlResultGeneralError;
}

/* Synchronous full-disk dump helper wrapping `FUN_1400e16a0` */
uint16_t edl_lib_download_dump(EdlSessionHandle sessionHandle,
                               const wchar_t *outputFilePath)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive ||
        !session->protocol() || !outputFilePath) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    session->protocol()->resetProgress();
    const uint8_t cancelFlag = 0;
    const bool ok = runFullDumpDownloadTask(
        session, &cancelFlag, std::wstring(outputFilePath));
    return ok ? edl::EdlResultOk : edl::EdlResultGeneralError;
}

/* [VA: 0x1400e12b0 | MOBILeditForensic.exe.c:68499 | FUN_1400e12b0] */
uint16_t edl_lib_download_partition_async(EdlSessionHandle sessionHandle,
                                          uint16_t partIndex,
                                          const wchar_t *outputFilePath,
                                          EdlTaskHandle *outTask)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive ||
        !session->protocol() || !outputFilePath || !outTask) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    session->protocol()->resetProgress();
    auto task = std::make_unique<edl::SEdlAsyncTask>();
    task->session    = session;
    task->status     = edl::EdlTaskRunning; /* 0 */
    task->cancelFlag = std::make_unique<uint8_t>(0);

    const uint8_t *rawCancel = task->cancelFlag.get();
    std::wstring pathCopy(outputFilePath);

    task->future = std::async(
        std::launch::async,
        [session, rawCancel, partIndex, pathCopy]() -> bool {
            return runPartitionDownloadTask(session, rawCancel, partIndex, pathCopy);
        }).share();

    *outTask = reinterpret_cast<EdlTaskHandle>(task.release());
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e1590 | MOBILeditForensic.exe.c:68642 | FUN_1400e1590] */
uint16_t edl_lib_download_dump_async(EdlSessionHandle sessionHandle,
                                     const wchar_t *outputFilePath,
                                     EdlTaskHandle *outTask)
{
    edl::CEdlSession *session = asSession(sessionHandle);
    if (!session || session->state() != edl::EEdlSessionState::ProtocolActive ||
        !session->protocol() || !outputFilePath || !outTask) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    session->protocol()->resetProgress();
    auto task = std::make_unique<edl::SEdlAsyncTask>();
    task->session    = session;
    task->status     = edl::EdlTaskRunning; /* 0 */
    task->cancelFlag = std::make_unique<uint8_t>(0);

    const uint8_t *rawCancel = task->cancelFlag.get();
    std::wstring pathCopy(outputFilePath);

    task->future = std::async(
        std::launch::async,
        [session, rawCancel, pathCopy]() -> bool {
            return runFullDumpDownloadTask(session, rawCancel, pathCopy);
        }).share();

    *outTask = reinterpret_cast<EdlTaskHandle>(task.release());
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e17f0 | MOBILeditForensic.exe.c:68732 | FUN_1400e17f0] */
uint16_t edl_lib_get_task_status(EdlTaskHandle taskHandle, uint16_t *outStatus)
{
    edl::SEdlAsyncTask *task = asTask(taskHandle);
    if (!task || !task->future.valid()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    if (task->future.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        const bool ok = task->future.get();
        if (ok) {
            task->status = edl::EdlTaskSucceeded; /* 2 */
        } else if (task->status == edl::EdlTaskRunning) {
            task->status = edl::EdlTaskFailed; /* 1 */
        }
    }

    if (outStatus) {
        *outStatus = task->status;
    }
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e18b0 | MOBILeditForensic.exe.c:68777 | FUN_1400e18b0] */
uint16_t edl_lib_get_task_progress(EdlTaskHandle taskHandle, uint64_t *outBytesTransferred)
{
    edl::SEdlAsyncTask *task = asTask(taskHandle);
    if (!task || !task->session || !task->session->protocol()) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    if (outBytesTransferred) {
        *outBytesTransferred = task->session->protocol()->progressBytes();
    }
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e18e0 | MOBILeditForensic.exe.c:68796 | FUN_1400e18e0] */
uint16_t edl_lib_abort_task(EdlTaskHandle taskHandle)
{
    edl::SEdlAsyncTask *task = asTask(taskHandle);
    if (!task) {
        return edl::EdlResultInvalidHandleOrState; /* 4 */
    }

    if (task->cancelFlag) {
        *task->cancelFlag = 1;
    }
    task->status = edl::EdlTaskAborted; /* 3 */

    if (task->future.valid()) {
        task->future.wait();
    }
    if (task->session && task->session->port()) {
        task->session->port()->purge();
    }
    return edl::EdlResultOk; /* 0 */
}

/* [VA: 0x1400e1940 | MOBILeditForensic.exe.c:68815 | FUN_1400e1940] */
uint16_t edl_lib_release_task(EdlTaskHandle taskHandle)
{
    edl::SEdlAsyncTask *task = asTask(taskHandle);
    if (task) {
        if (task->future.valid()) {
            task->future.wait();
        }
        delete task;
    }
    return edl::EdlResultOk; /* 0 */
}

} /* extern "C" */
