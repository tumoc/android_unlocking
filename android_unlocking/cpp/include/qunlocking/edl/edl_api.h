/*
 * include/qunlocking/edl/edl_api.h
 * Reconstructed `edl::CEdlSession` session manager, async task token (`edl::SEdlAsyncTask`),
 * and C-compatible `edl_lib_*` API (`edl_lib_connect`, `edl_lib_download_partition`,
 * `edl_lib_download_dump`, Sahara HWID/Serial/PKHash/SBL queries, GPT inspection,
 * progress/status/abort/release).
 *
 * Original unit: qme\src\edl_dump\edl.cpp (0x1400dfc70..0x1400e2df0)
 */
#ifndef MOBILEDIT_QUNLOCKING_EDL_API_H
#define MOBILEDIT_QUNLOCKING_EDL_API_H

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <future>
#include <memory>
#include <string>
#include <vector>

#include "edl_protocol.h"
#include "sahara_protocol.h"
#include "firehose_protocol.h"
#include "streaming_dload.h"

namespace edl {

/* Return codes matching `edl.cpp` (`FUN_1400dfd90..0x1400e1940`) and `EdlSource.cpp` (`FUN_1403c7ca0`) */
enum EEdlResult : uint16_t {
    EdlResultOk                     = 0,
    EdlResultGeneralError           = 1,
    EdlResultInvalidPortIndex       = 2,
    EdlResultBufferTooSmall         = 3,
    EdlResultInvalidHandleOrState   = 4,
    EdlResultPortConnectFailed      = 5,
    EdlResultNoProgrammerSaharaReady= 6, /* Sahara Command Mode read Serial/HWID/PKHash/SBL; waiting for programmer! */
    EdlResultProgrammerUploadFailed = 7,
    EdlResultProtocolConnectFailed  = 8,
    EdlResultNoProtocolMatched      = 9
};

/* Session protocol state at `session + 0x10` (`param_1[2]` in `FUN_1400dff20`) */
enum class EEdlSessionState : int32_t {
    Disconnected     = 0,
    SaharaCmdMode    = 1, /* `m_protocol` is `sahara::CSahara` holding HWID/Serial/OEM_PK_HASH/SBL */
    ProtocolActive   = 2  /* `m_protocol` is `firehose::CFirehose` or `streaming_dload::CStreamingDload` */
};

/* Async download status returned by `edl_lib_get_task_status` (`FUN_1400e17f0`) */
enum EEdlTaskStatus : uint16_t {
    EdlTaskRunning   = 0,
    EdlTaskFailed    = 1,
    EdlTaskSucceeded = 2,
    EdlTaskAborted   = 3
};

/* ============================================================================
 * CEdlSession — 0x18-byte session object allocated by `FUN_1400e0520`:
 *   +0x00  std::unique_ptr<serial::CSerialPort> m_port
 *   +0x08  std::unique_ptr<protocol::CProtocol> m_protocol
 *   +0x10  EEdlSessionState                     m_state (0, 1, or 2)
 * ============================================================================ */
class CEdlSession {
public:
    explicit CEdlSession(std::unique_ptr<serial::CSerialPort> port);
    ~CEdlSession(); /* FUN_1400e0800 / FUN_1400e0c10 */

    CEdlSession(const CEdlSession &) = delete;
    CEdlSession &operator=(const CEdlSession &) = delete;

    /* [VA: 0x1400dff20] Negotiates Sahara -> Firehose XML -> Streaming DLOAD */
    uint16_t connectAndNegotiate(IProgrammerStream *programmer);

    serial::CSerialPort *port() const noexcept { return m_port.get(); }
    protocol::CProtocol *protocol() const noexcept { return m_protocol.get(); }
    EEdlSessionState state() const noexcept { return m_state; }

    void setSkipPostUploadSleepForTesting(bool skip) noexcept { m_skipSleepForTesting = skip; }

    /* Convenience C++ helper for Sahara OEM_PK_HASH std::vector (`FUN_1400e0e10`) */
    uint16_t copyOemPkHash(std::vector<uint8_t> &outHash) const;

private:
    std::unique_ptr<serial::CSerialPort> m_port;                /* +0x00 */
    std::unique_ptr<protocol::CProtocol> m_protocol;            /* +0x08 */
    EEdlSessionState                     m_state = EEdlSessionState::Disconnected; /* +0x10 */
    bool                                 m_skipSleepForTesting = false;
};

/* ============================================================================
 * SEdlAsyncTask — 0x28-byte async download token (`FUN_1400e12b0` / `FUN_1400e1590`):
 *   +0x00  CEdlSession             *session
 *   +0x08  uint16_t                 status (`EEdlTaskStatus`: 0=running, 1=failed, 2=succeeded, 3=aborted)
 *   +0x10  std::unique_ptr<uint8_t> cancelFlag (`*cancelFlag = 1` on abort)
 *   +0x18  std::shared_future<bool> taskFuture (replaces PPL `Concurrency::task<bool>`)
 * ============================================================================ */
struct SEdlAsyncTask {
    CEdlSession             *session    = nullptr;        /* +0x00 */
    uint16_t                 status     = EdlTaskRunning; /* +0x08 */
    std::unique_ptr<uint8_t> cancelFlag;                  /* +0x10 */
    std::shared_future<bool> future;                      /* +0x18 */
};

} // namespace edl

/* ============================================================================
 * C-Compatible `edl_lib_*` Public Interface (`edl.cpp` exports)
 * ============================================================================ */
extern "C" {

typedef struct EdlSessionOpaque *EdlSessionHandle;
typedef struct EdlTaskOpaque    *EdlTaskHandle;

/* Port discovery (`FUN_1400dfd90`, `FUN_1400dfe20`) */
uint16_t edl_lib_scan_ports(uint16_t *outPortCount);
uint16_t edl_lib_get_port_name(uint16_t portIndex, wchar_t *outNameBuf, uint64_t *inOutCharLen);

/* Connection & programmer upload (`FUN_1400e0830`, `FUN_1400e0970`, `FUN_1400e0aa0`, `FUN_1400e0b40`) */
uint16_t edl_lib_connect(uint16_t portIndex, const wchar_t *programmerPath, EdlSessionHandle *outSession);
uint16_t edl_lib_connect_with_programmer_file(EdlSessionHandle session, const wchar_t *programmerPath);
uint16_t edl_lib_connect_from_memory(uint16_t portIndex, const void *programmerData, uint32_t programmerSize, EdlSessionHandle *outSession);
uint16_t edl_lib_upload_programmer_memory(EdlSessionHandle session, const void *programmerData, uint32_t programmerSize);

/* Session lifecycle & device reset (`FUN_1400e0bd0`, `FUN_1400e0c50`) */
uint16_t edl_lib_disconnect(EdlSessionHandle session);
uint16_t edl_lib_reset_device(EdlSessionHandle session);

/* Sahara Command Mode device identity getters (`FUN_1400e0ca0..0x1400e0e80`) */
uint16_t edl_lib_get_serial(EdlSessionHandle session, uint32_t *outSerial);
uint16_t edl_lib_get_hwid(EdlSessionHandle session, uint64_t *outHwid);
uint16_t edl_lib_get_msm_id(EdlSessionHandle session, uint32_t *outMsmId);
uint16_t edl_lib_get_oem_id(EdlSessionHandle session, uint16_t *outOemId);
uint16_t edl_lib_get_model_id(EdlSessionHandle session, uint16_t *outModelId);
uint16_t edl_lib_get_oem_pk_hash(EdlSessionHandle session, uint8_t *outBuf, uint64_t *inOutLen);
uint16_t edl_lib_get_sbl_version(EdlSessionHandle session, uint32_t *outSblVersion);

/* GPT & storage geometry (`FUN_1400e0ef0..0x1400e1230`) */
uint16_t edl_lib_read_gpt(EdlSessionHandle session, uint16_t *outPartitionCount);
uint16_t edl_lib_get_partition_name(EdlSessionHandle session, uint16_t partIndex, wchar_t *outNameBuf, uint64_t *inOutCharLen);
uint16_t edl_lib_get_partition_size(EdlSessionHandle session, uint16_t partIndex, int64_t *outSizeInBytes);
uint16_t edl_lib_read_dump_info(EdlSessionHandle session);
uint16_t edl_lib_get_dump_size(EdlSessionHandle session, int64_t *outSizeInBytes);

/* Synchronous & Asynchronous Partition / Full-Disk Dump (`FUN_1400e12b0..0x1400e1940`) */
uint16_t edl_lib_download_partition(EdlSessionHandle session, uint16_t partIndex, const wchar_t *outputFilePath);
uint16_t edl_lib_download_dump(EdlSessionHandle session, const wchar_t *outputFilePath);

uint16_t edl_lib_download_partition_async(EdlSessionHandle session, uint16_t partIndex, const wchar_t *outputFilePath, EdlTaskHandle *outTask);
uint16_t edl_lib_download_dump_async(EdlSessionHandle session, const wchar_t *outputFilePath, EdlTaskHandle *outTask);
uint16_t edl_lib_get_task_status(EdlTaskHandle task, uint16_t *outStatus);
uint16_t edl_lib_get_task_progress(EdlTaskHandle task, uint64_t *outBytesTransferred);
uint16_t edl_lib_abort_task(EdlTaskHandle task);
uint16_t edl_lib_release_task(EdlTaskHandle task);

} /* extern "C" */

#endif /* MOBILEDIT_QUNLOCKING_EDL_API_H */
