/*
 * android_backup_cracker.h
 * Reconstructed C++ declarations for CAndroidBackupCracker (ADB .ab backup
 * PBKDF2 dual-salt verifier) and the two per-class GPU context structs whose
 * destructors are carved (d2020 backup / d70f0 Miui — the latter is declared
 * in miui_password_cracker.h).
 *
 * Layout evidence (src/11_logical_backups_and_live_adb_ref.c):
 *   d2270 (prepare):  writes +0x38/+0x40 (password span), +0x50/+0x58 (salt
 *                     span), +0x68/+0x70 (IV span), +0x80..+0x98 (MsvcStdString
 *                     blob), +0xA0 (iterations).
 *   d2240:            reads +0x38/+0x40/+0x50/+0x58/+0x90 (span ends + blob size).
 *   d2520 (setupGpuBuffers — EVIDENCE: structs.h §7 alias
 *             CAndroidBackupCracker_setupGpuBuffers = FUN_1403d2520,
 *             ev_38ee69143f7c6e85...): reads +0x38/+0x40/+0x50/+0x58/+0x68/
 *             +0x80..+0x98/+0xA0; allocates a 0x60-byte _Ref_count_obj2 block
 *             (vft@+0x00, _Uses@+0x08, _Weak@+0x0C, object@+0x10) holding the
 *             command queue + cl_mem buffers; stores 5 cl_mem at ctrl+0x38..+0x58.
 *   d3070 (verify):    PBKDF2-HMAC-SHA1 over +0x38 span + candidate, then
 *             ext FUN_1403d19c0 decrypt of the +0x80 blob with the +0x68 IV.
 *
 * Original unit: qme\src\qunlocking\AndroidBackupCracker.cpp
 */
#ifndef MOBILEDIT_QUNLOCKING_ANDROID_BACKUP_CRACKER_H
#define MOBILEDIT_QUNLOCKING_ANDROID_BACKUP_CRACKER_H

#include <stdint.h>
#include "qunlocking/cpassword_cracker.h"

namespace qunlocking {

/* ext: OpenCL handles (opaque in common_ghidra_types.h). */
typedef void *cl_command_queue_t;
typedef void *cl_mem_t;

/* ============================================================================
 * CAndroidBackupGpuCtx — the object embedded in the 0x60-byte
 * std::_Ref_count_obj2 control block allocated by setupGpuBuffers (d2520).
 *
 * Layout (Ghidra, d2020 destructor + d2520 stores; block-relative offsets):
 *   object+0x00 (block+0x10)  cl_command_queue
 *   object+0x08 (block+0x18) cl_mem[4]  — filled OUTSIDE the carved code
 *                            (UNKNOWN: ext FUN_1403cede0 deriveGpuBuffer or
 *                             the map-insert path)
 *   object+0x28 (block+0x38)  cl_mem A — derived password bytes (RD_ONLY)
 *   object+0x30 (block+0x40)  cl_mem B — 0x10-byte IV (RD_WRITE)
 *   object+0x38 (block+0x48)  cl_mem C — encrypted blob (RD_WRITE)
 *   object+0x40 (block+0x50)  cl_mem D — derived salt bytes (RD_ONLY)
 *   object+0x48 (block+0x58)  cl_mem E — deviceCount * stringSize * 3 (RD_ONLY)
 *
 * d2020 (carved) = the block/object destructor: clReleaseMemObject for the
 * nine cl_mem slots block+0x18..+0x58 (descending) + clReleaseCommandQueue
 * block+0x10.
 * ============================================================================ */
struct CAndroidBackupGpuCtx {
    cl_command_queue_t commandQueue;   /* +0x00 (block +0x10) */
    cl_mem_t           derivedMem[4];  /* +0x08..+0x20 — UNKNOWN writer */
    cl_mem_t           bufferA;        /* +0x28 (block +0x38) — derived password */
    cl_mem_t           bufferIv;        /* +0x30 (block +0x40) — 16-byte IV */
    cl_mem_t           bufferBlob;      /* +0x38 (block +0x48) — blob string */
    cl_mem_t           bufferD;        /* +0x40 (block +0x50) — derived salt */
    cl_mem_t           bufferE;        /* +0x48 (block +0x58) — 3*stringSize*deviceCount */
};

/* ============================================================================
 * CAndroidBackupCracker : CGpuPasswordCracker
 *
 * Full layout (base 0x20 + carved offsets):
 *   +0x20  void *m_gpuCtxMapData          (inherited from CGpuPasswordCracker)
 *   +0x28  void *m_backupReader            (passed BY ADDRESS to ext
 *          FUN_14016fb00 in d2270 — UNKNOWN type; not released by the carved
 *          D0 d1f50/d1f90, so non-owning or trivially destructible)
 *   +0x38  char *m_passwordSpanBegin       (span end at +0x40)
 *   +0x40  char *m_passwordSpanEnd
 *   +0x50  char *m_saltSpanBegin           (span end at +0x58)
 *   +0x58  char *m_saltSpanEnd
 *   +0x68  char *m_ivSpanBegin            (IV span, 0x10 bytes; end at +0x70)
 *   +0x70  char *m_ivSpanEnd
 *   +0x80  MsvcStdString m_blob           (encrypted payload; SSO ≤ 0xF,
 *          data@+0x80, size@+0x90, capacity@+0x98)
 *   +0xA0  int32_t m_iterations            (PBKDF2 iteration count)
 * ============================================================================ */
class CAndroidBackupCracker : public CGpuPasswordCracker {
public:
    /* d1f50 — scalar deleting dtor: ext FUN_1403d1c30(this) (complete dtor
     * body, carved elsewhere) + operator delete when flags & 1. */
    virtual ~CAndroidBackupCracker();

    /* FUN_1403d1f50 — scalar deleting dtor body (vft [1] INFERRED: tail
     * `if (flags & 1) operator delete` khớp PhysicalCracker.h precedent
     * [1] +0x08; slot index chính thức UNKNOWN). */
    void androidBackupCrackerDeletingDtor(uint32_t flags);

    /* d2270 — parse backup metadata into the member spans/blob/iterations.
     * Returns false when the parse produced nothing or any span is empty /
     * iterations <= 0. */
    uint64_t prepareFromBackup(uint64_t a2, uint64_t a3, uint64_t a4);

    /* d2240 — 3*blobSize + saltSpanSize + passwordSpanSize + 0x94.
     * INFERRED: total GPU upload size estimate (buffer E alone is
     * deviceCount*blobSize*3 in d2520; the +0x94 constant is unexplained). */
    int64_t computeGpuUploadSize() const;

    /* d2520 — EVIDENCE: structs.h §7 alias CAndroidBackupCracker_setupGpuBuffers.
     * See the REA-style header at the definition. */
    uint64_t setupGpuBuffers(int deviceIndex);

    /* d3070 — PBKDF2 dual-salt CPU verification of a candidate password.
     * Returns 0 on match, 1 otherwise. */
    uint64_t verifyCandidate(QString *candidatePassword);

    /* Inherited: CPasswordCracker (+0x00..+0x1F), CGpuPasswordCracker::m_gpuCtxMapData (+0x20) */
    char         *m_backupReader;        /* +0x28 — UNKNOWN type (shared_ptr object word) */
    void         *m_backupReaderCtrl;    /* +0x30 — pair second word / pad to +0x38 */
    char         *m_passwordSpanBegin;   /* +0x38 */
    char         *m_passwordSpanEnd;     /* +0x40 */
    char         *m_passwordSpanCap;     /* +0x48 (std::vector cap_end) */
    char         *m_saltSpanBegin;       /* +0x50 */
    char         *m_saltSpanEnd;         /* +0x58 */
    char         *m_saltSpanCap;         /* +0x60 (std::vector cap_end) */
    char         *m_ivSpanBegin;         /* +0x68 */
    char         *m_ivSpanEnd;           /* +0x70 */
    char         *m_ivSpanCap;           /* +0x78 (std::vector cap_end) */
    MsvcStdString m_blob;                /* +0x80..+0x9F */
    int32_t       m_iterations;          /* +0xA0 */
};

/* ext prototypes used by AndroidBackupCracker.cpp (not carved in this file). */
void   FUN_1403d1c30(void *self);                 /* ext: complete dtor body (called by D0 d1f50) */
void  *FUN_140e361a4(size_t size);                /* ext: operator new thunk */
void   FUN_140e3676c(void *block);                 /* ext: operator delete thunk */
void   FUN_1403cd1c0(void *mapData, void *key);    /* ext: GPU ctx map lookup (returns node/value ptr) */
bool   FUN_1403d08d0(void *self, int deviceIndex); /* ext: backup prepare/validate (true = proceed) */
void   FUN_1403cede0(void *self, void *outQba, const void *dataQba, uint algoId);
                                                    /* ext: derive GPU buffer bytes */
void  *FUN_14016fb00(void *reader, uint64_t a2, uint64_t a3, uint64_t a4);
                                                    /* ext: open/read backup source */
void   FUN_140c8bb50(void *handle, void **outStruct); /* ext: parse backup metadata struct */
void   FUN_1400e1e10(void *dst, const void *src);   /* ext: copy 2-word span pair */
void   FUN_1403d19c0(void *out, int flags, const void *blob, const void *key,
                     const void *iv, int reserved); /* ext: decrypt blob → SSO string */
void   FUN_140366230(void *outWstr, const char *begin, const char *end, uint64_t size);
                                                    /* ext: UTF-8 bytes → std::wstring (SSO cap 7) */
void   FUN_140312950(void *outStr, const void *wstr); /* ext: std::wstring → std::string (UTF-8) */
void   FUN_1400e7ad0(void);                        /* ext: _invalid_parameter guard */
void   FUN_1400eab20(void);                        /* ext: _invalid_parameter guard */
void   FUN_14030e3d0(void *str, uint64_t delta, void *slot, uint64_t fill, char ch);
                                                    /* ext: MsvcStdString realloc+fill (d2fd0 tail) */
int    PKCS5_PBKDF2_HMAC(const char *pass, int passLen, const char *salt, int saltLen,
                         int iterations, const void *md, int keyLen, void *out);
                                                    /* ext: OpenSSL 1.1 */
const void *EVP_sha1(void);                         /* ext: OpenSSL 1.1 */

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_ANDROID_BACKUP_CRACKER_H */
