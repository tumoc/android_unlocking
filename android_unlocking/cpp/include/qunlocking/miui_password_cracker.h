/*
 * miui_password_cracker.h
 * Reconstructed C++ declarations for CMiuiPasswordCracker (Xiaomi MIUI AppLock
 * password/pattern cracker) + the MsvcStdString helper trio carved after it
 * (d8680 equality, d86d0 concat, d8820 five-span join).
 *
 * Layout evidence (src/11_logical_backups_and_live_adb_ref.c):
 *   d6dd0 (ctor):   byte@+0x08 = 0, then vft = CGpuPasswordCracker::vftable,
 *                   then base qword@+0x0C = 0 / int@+0x14 = 0 / byte@+0x18 = 1,
 *                   then m_gpuCtxMapData@+0x20 = shared_null_exref (Ghidra
 *                   symbol; its ref field reads -1 → the shared-null release
 *                   skip), then vft = CMiuiPasswordCracker::vftable; source
 *                   pair {obj@+0x28, ctrl@+0x30} copied from param_2 (atomic
 *                   _Uses++) and the source ctrl released at the end (move/
 *                   consume); QByteArray() m_key@+0x38, m_salt@+0x40.
 *   d7490 (loadAccessControlKeys — EVIDENCE: structs.h §7 alias
 *          CMiuiPasswordCracker_loadAccessControlKeys = FUN_1403d7490,
 *          ev_bbb2b5fefe4f1bc5...): reads/writes +0x0C (m_passwordType),
 *          +0x10 (=4 only for numeric), +0x38 (m_key), +0x40 (m_salt).
 *   d7460: key length by type: 1→0x14, 2→0xC, 4→0x14, else 0.
 *   d8060: kernel name by type: {1,2}→"miuiAppLockPassword", 4→
 *          "miuiAppLockPattern", else PTR_143021428.
 *   d80c0: setupGpuBuffers — 0x48-byte _Ref_count_obj2 block; cl_mem key
 *          buffer at block+0x40, salt buffer at block+0x38 (ext FUN_1403d4180).
 *   d8520: verify — pattern(4): each candidate byte -= 0x31; else append m_salt;
 *          QCryptographicHash::hash + size/content compare vs m_key.
 *   d6fc0: D0 — ~m_salt@+0x40, ~m_key@+0x38, release source ctrl@+0x30,
 *          release map@+0x20, vft reset, delete-if-flag.
 *
 * Original unit: qme\src\qunlocking\MiuiAppLockCracker.cpp
 */
#ifndef MOBILEDIT_QUNLOCKING_MIUI_PASSWORD_CRACKER_H
#define MOBILEDIT_QUNLOCKING_MIUI_PASSWORD_CRACKER_H

#include <stdint.h>
#include "qunlocking/cpassword_cracker.h"

namespace qunlocking {

/* ext: MSVC password-type encoding of the low dword at +0x0C (d7490):
 *   1 = "mixed", 2 = "numeric" (also sets +0x10 = 4), 4 = "pattern";
 *   anything else → qWarning "Failed to parse password type" (MiuiAppLockCracker.cpp:60). */
enum EMiuiPasswordType {
    MIUI_PASSWORD_TYPE_MIXED   = 1,
    MIUI_PASSWORD_TYPE_NUMERIC = 2,
    MIUI_PASSWORD_TYPE_PATTERN = 4
};

/* ext: OpenCL handles (shared with the backup unit; opaque in this TU). */
typedef void *cl_command_queue_t;
typedef void *cl_mem_t;

/* ============================================================================
 * CMiuiGpuCtx — object embedded in the 0x48-byte std::_Ref_count_obj2 control
 * block allocated by setupGpuBuffers (d80c0). Layout (block-relative):
 *   object+0x00 (block+0x10)  cl_command_queue
 *   object+0x08 (block+0x18) cl_mem[4]  — UNKNOWN writer (derive path)
 *   object+0x18 (block+0x28)  cl_mem salt buffer (written via ext FUN_1403d4180)
 *   object+0x20 (block+0x30)  cl_mem[2] — UNKNOWN
 *   object+0x28 (block+0x38) hmm — see note below
 *   object+0x30 (block+0x40)  cl_mem key buffer (clCreateBuffer RD_WRITE, size = m_key.size())
 * d70f0 (carved) = the block destructor: clReleaseMemObject for the six
 * cl_mem slots block+0x18..+0x40 (descending) + clReleaseCommandQueue block+0x10.
 * ============================================================================ */
struct CMiuiGpuCtx {
    cl_command_queue_t commandQueue;   /* +0x00 (block +0x10) */
    cl_mem_t           memSlot[6];      /* +0x08..+0x38 — [2]=salt (ext writer), [5]=key (block+0x40… see d80c0) */
    /* NOTE: d80c0 stores the salt buffer at block+0x38 (object+0x28, via
     * FUN_1403d4180) and the key buffer at block+0x40 (object+0x30). The six
     * released slots are block+0x18..+0x40 inclusive. */
};

/* ============================================================================
 * CMiuiPasswordCracker : CGpuPasswordCracker
 *
 * Full layout (base 0x20 + carved offsets):
 *   +0x0C  int32_t m_passwordType   (low dword of the base +0x0C qword;
 *          {1,2,4} — see EMiuiPasswordType)
 *   +0x10  int32_t m_numericExtra    (= 4 only when type == numeric; UNKNOWN)
 *   +0x20  void *m_gpuCtxMapData    (inherited from CGpuPasswordCracker)
 *   +0x28  void *m_sourceObject      (std::shared_ptr<qsources::CSource> object word)
 *   +0x30  void *m_sourceControl     (control-block word; _Uses at +0x08)
 *   +0x38  QByteArray m_key          (derived/expected key material)
 *   +0x40  QByteArray m_salt         (lockscreen.password_salt)
 * ============================================================================ */
class CMiuiPasswordCracker : public CGpuPasswordCracker {
public:
    /* d6fc0 — scalar deleting dtor (D0): ~m_salt@+0x40, ~m_key@+0x38,
     * release source ctrl@+0x30, release map@+0x20 (atomic-ref idiom +
     * freeGpuContextMap), vft := CPasswordCracker::vftable, operator delete
     * when flags & 1. Named member `scalarDeletingDtor(uint flags)` theo
     * precedent candroid_device_cracker.h:96-98 (d6c60); vft slot index
     * UNKNOWN. Complete dtor (D1) KHÔNG carve trong tập src. */
    virtual void scalarDeletingDtor(uint flags);

    /* d6dd0 — ctor: copies the source shared_ptr pair (atomic _Uses++ on the
     * control word) and default-constructs m_key/m_salt. */
    CMiuiPasswordCracker(void *const *sourcePair);

    /* d7490 — EVIDENCE: structs.h §7 alias CMiuiPasswordCracker_loadAccessControlKeys.
     * Parses /data/system/access_control_password_type.key then
     * /data/system/access_control.key. See the REA-style header at the definition. */
    uint64_t loadAccessControlKeys(uint64_t a2, uint64_t a3, uint64_t a4);

    /* d7350 — getSalt: SQL "SELECT value FROM 'locksettings' WHERE
     * name='lockscreen.password_salt';" through the source's query machinery
     * (ext FUN_140411ae0 / FUN_1405de890 + two _Func_impl_no_alloc callbacks
     * whose RTTI descriptors are d7250/d7260). Returns normalized bool
     * (CONCAT71 low byte = 1). a2/a3 unused; a4 = param_4 → FUN_140411ae0
     * extra arg. */
    uint64_t getSalt(uint64_t a2, uint64_t a3, uint64_t a4);

    /* d7d70 — lists /data/system (ext FUN_140596ab0 / FUN_140bbbdf0) and counts
     * entries named "access_control_password_type.key" + "access_control.key";
     * returns count == 2. Note: Ghidra param_1 is the source shared_ptr pair
     * {obj, ctrl} passed by value (its control word param_1[1] is released at
     * the tail — static / standalone probe taking a sourcePair copy). */
    static bool checkAccessControlFilesPresent(void *const *sourcePair, uint64_t a2, uint64_t a3, uint64_t a4);

    /* d7460 — expected key length: type 1→0x14, 2→0xC, 4→0x14, else 0. */
    int32_t getExpectedKeyLength() const;

    /* d8060 — selects the OpenCL kernel name into `out` (MsvcStdString):
     * {1,2} → "miuiAppLockPassword", 4 → "miuiAppLockPattern", else the static
     * string at PTR_143021428 (UNKNOWN content). */
    void selectKernelName(MsvcStdString *out);

    /* d7180 — query-result slot: m_salt = QByteArray::number(first row .toLongLong(10)).
     * INFERRED: param_1+0x08 holds the cracker `this` (capture block); the
     * assignment target is this+0x40 = m_salt. */
    static void setSaltFromFirstQueryValue(void *const *captureBlock, QListData *queryResults);

    /* d8520 — verify candidate: pattern(4) → each byte -= 0x31 (MSVC unrolled
     * the loop 64×); else candidateUtf8.append(m_salt); hash + compare m_key.
     * Returns 0 on match, 1 otherwise. */
    uint64_t verifyCandidate(QString *candidatePassword);

    /* d80c0 — setupGpuBuffers: cấp phát block điều khiển
     * std::_Ref_count_obj2<CMiuiGpuCtx> (0x48 byte, object tại block+0x10);
     * clCreateBuffer m_key → block+0x40, m_salt (chỉ type ∈ {1,2}) →
     * block+0x38; clSetKernelArg arg4/arg5 + clEnqueueWriteBuffer; 4×
     * qWarning "openCL fail: "<<err. Mirror android_backup_cracker.h:104-106
     * (d2520 setupGpuBuffers). */
    uint64_t setupGpuBuffers(int deviceIndex);

    /* d7200/d7210 — identical address-of thunks returning param_1+0x40
     * (the m_key QByteArray slot of a capture block; Ghidra render
     * `return param_1 + 8;` với param_1 : longlong — ×8 byte stride). */
    static int64_t addressOfKeySlot(int64_t captureBlock);       /* d7200 */
    static int64_t addressOfKeySlotAlt(int64_t captureBlock);    /* d7210 — identical body */

    /* Note: m_passwordType (+0x0C) and m_numericExtra (+0x10) live in the
     * CPasswordCracker base union (+0x0C..+0x13); m_gpuCtxMapData (+0x20)
     * lives in CGpuPasswordCracker. */
    void       *m_sourceObject;    /* +0x28 */
    void       *m_sourceControl;   /* +0x30 */
    QByteArray *m_key;             /* +0x38 (8B QByteArray d-pointer slot) */
    QByteArray *m_salt;            /* +0x40 (8B QByteArray d-pointer slot; sizeof = 0x48) */
};

/* ext prototypes used by MiuiAppLockCracker.cpp (not carved in this file). */
void  *FUN_140e361a4(size_t size);                 /* ext: operator new thunk */
void   FUN_140e3676c(void *block);                 /* ext: operator delete thunk */
void   FUN_1403cd1c0(void *mapData, void *key);    /* ext: GPU ctx map lookup */
bool   FUN_1403d08d0(void *self, int deviceIndex); /* ext: GPU prepare/validate */
void  *FUN_1403d4180(void *dst, void **src);       /* ext: move/store salt cl_mem handle */
void  *FUN_140111d50(void *pair, void *a, void *b, void *c); /* ext: source open/resolve */
void  *FUN_14059d840(void *out, const QString *path);          /* ext: file open/read by path */
void   FUN_14010aaa0(void *handle);                /* ext: close file handle */
void   FUN_140bbc330(void *pair, void *out, void *slot, void *handle); /* ext: read file → QString slot */
void  *FUN_140bbb500(void *pair, void *out, void *slot, char flag);    /* ext: stat/read entry */
void   FUN_14014ff90(void *dst, void *src, void *ctrl);       /* ext: shared-pair move/release */
void   FUN_140301020(void *out);                   /* ext: CByteArrayOutputStream ctor */
uint64_t FUN_140301040(void *stream);              /* ext: CByteArrayOutputStream dtor/toByteArray */
void  *FUN_140bbca10(void *pair, void *out, void *slot, void *stream); /* ext: stream read */
void  *FUN_140596ab0(void *out, const QString *path);        /* ext: list directory */
void   FUN_14015c320(void *list, uint count);      /* ext: QList grow/shrink helper */
void  *FUN_140bbbdf0(void *pair, void *nameOut, void *countSlot, void *list,
                     int reserved, void **out, int reserved2); /* ext: directory listing */
void   FUN_14015be10(void *list, void *self);      /* ext: QList data release */
void  *FUN_140411ae0(void *self, void **out, void *pairCopy, uint64_t extra); /* ext: open query machinery */
uint64_t FUN_1405de890(void *query, const QString *sql, void *func2, void *func1); /* ext: run SQL with callbacks */
void   FUN_1402a5460(MsvcStdString *out, const char *literal); /* ext: MsvcStdString::assign(const char*) */
uint64_t FUN_1405db0c0(int count, const void *d3, uint64_t n3, const void *d4, uint64_t n4,
                       void *outData, uint64_t outSize, const void *d5, uint64_t n5,
                       const void *d6, uint64_t n6, const void *d7, uint64_t n7);
                                                    /* ext: join 5 {data,size} spans */
void  *FUN_14039b480(void *out, const QString *password, const int *modeFlags); /* ext: build query params */
void  *FUN_140bba4b0(void *handle, void *out, int reserved, void *params);      /* ext: device query wrapper */
void   FUN_1400e7ad0(void);                        /* ext: _invalid_parameter guard */
void   FUN_1400eab20(void);                        /* ext: _invalid_parameter guard */
void   FUN_1400e1f80(void);                         /* ext: QMessageLogger ctor */
void  *FUN_140565240(void *logger, void *stream, int type, const char *file, int line);
                                                    /* ext: qWarning(2)/qCritical(3) stream */

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MIUI_PASSWORD_CRACKER_H */
