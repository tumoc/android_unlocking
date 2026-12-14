/*
 * cpassword_cracker.h
 * Reconstructed C++ class declarations for the shared password-cracker base
 * hierarchy used by the four unit-11 classes (CAndroidBackupCracker,
 * CAndroidDeviceCracker, CMiuiPasswordCracker, CSmartSwitchBackupCracker)
 * plus the shared shared_ptr / refcount helpers they all emit.
 *
 * Evidence (src/11_logical_backups_and_live_adb_ref.c):
 *   - vft reset symbol  qunlocking::CPasswordCracker::vftable  (d1f90/d6c60/
 *     d6fc0/d36d0/ddfb0 tails) → base class name + namespace.
 *   - vft reset symbol  qunlocking::CGpuPasswordCracker::vftable (d6dd0,
 *     written mid-ctor BEFORE qunlocking::CMiuiPasswordCracker::vftable)
 *     → inferred intermediate GPU base for the two GPU crackers.
 *   - vft symbols       qunlocking::CAndroidDeviceCracker::vftable (d34a0/d36d0),
 *                       qunlocking::CSmartSwitchBackupCracker::vftable (ddf00).
 *   - Base field-init pattern carved in EVERY deriving ctor (d34a0, d6dd0,
 *     ddf00): byte@+0x08 = 0, qword@+0x0C = 0, int@+0x14 = 0, byte@+0x18 = 1.
 *
 * Original units: qme\src\qunlocking\AndroidBackupCracker.cpp,
 *                 CAndroidDeviceCracker.cpp, MiuiAppLockCracker.cpp,
 *                 CSmartSwitchBackupCracker.cpp
 */
#ifndef MOBILEDIT_QUNLOCKING_CPASSWORD_CRACKER_H
#define MOBILEDIT_QUNLOCKING_CPASSWORD_CRACKER_H

#include <stdint.h>
#include "../../include/android_unlocking_structs.h"
#include "qunlocking/qt_ghidra_compat.h"

typedef struct TypeDescriptor TypeDescriptor;
struct QObject;      /* Qt5 QObject (opaque here — SmartSwitch meta unit) */
struct QMetaObject;  /* Qt5 QMetaObject (opaque here) */
struct QObjectData;  /* Qt5 QObjectPrivate (opaque here) */
struct QDateTime;    /* Qt5 QDateTime (opaque here — Miui file-stat machinery) */

/* ext: OpenCL 1.2 entry points carved into d2020/d2520/d70f0/d80c0/d8c50/d9e00
 * (real toolchain: <CL/cl.h>). Both int* and void** errcode overloads provided
 * to match Ghidra renderings across units 10 and 11. */
void *clCreateBuffer(void *context, int flags, int64_t size, void *hostPtr, void **errcode);
void *clCreateBuffer(void *context, int flags, int64_t size, void *hostPtr, int *errcode);
int   clSetKernelArg(void *kernel, uint argIndex, size_t argSize, const void *argValue);
int   clEnqueueWriteBuffer(void *queue, void *mem, int blocking, size_t offset,
                           size_t size, const void *ptr, uint numEvents,
                           const void **waitList, void **eventList);
int   clReleaseMemObject(void *mem);
int   clReleaseCommandQueue(void *queue);

/* ext: MSVC control-block vftables referenced by the carved thunks.
 * Ghidra symbols: std::_Ref_count_obj2<>::vftable (d2520/d80c0/d6f90) and
 * std::_Func_impl_no_alloc<>::vftable (d7080/d7090/d7220/d7230/d7350). */
extern const void *const std__Ref_count_obj2_vftable;
extern const void *const std__Func_impl_no_alloc_vftable;

namespace qunlocking {

/* ============================================================================
 * CPasswordCracker — abstract base of all four Case-1 crackers.
 *
 * Memory layout (carved base field-init pattern, identical in d34a0/d6dd0/ddf00):
 *   +0x00  const void *vftable
 *   +0x08  uint8_t  m_initialized        (= 0 in every carved ctor)
 *   +0x0C  uint64_t m_reservedCounter    (= 0; CMiuiPasswordCracker reuses the
 *          low dword as m_passwordType {1=mixed, 2=numeric, 4=pattern} — see
 *          d7460/d7490/d8060/d8520)
 *   +0x14  int32_t  m_reservedFlag       (= 0)
 *   +0x18  uint8_t  m_stateFlag          (= 1)
 *
 * vft slot map (from the carved scalar-deleting-dtor thunks d1f50/d1f90/
 * d6c60/d6fc0/ddfb0 — all end with `*this = CPasswordCracker::vftable` +
 * `if (flags & 1) operator delete(this)`):
 *   [0] +0x00  scalar deleting dtor (self, deletingFlag)
 * UNKNOWN: remaining vft slots (crack/verify entry points live in the
 * derived classes and were not carved with their vft indices).
 * ============================================================================ */
#pragma pack(push, 4)
class CPasswordCracker {
public:
    virtual ~CPasswordCracker();                    /* vft [0] +0x00 */
    virtual void scalarDeletingDtor(uint32_t flags);/* vft [1] +0x08 (d8b70 / d1f90 / d6c60 / d6fc0 / ddfb0) */

    /* ext: MSVC scalar-deleting-dtor flag test — Ghidra: (param_2 & 1) != 0. */
    static bool isScalarDeletingDtorFlag(uint flags) { return (flags & 1u) != 0u; }

    /* +0x00..+0x07: implicit __vfptr */
    union {
        uint8_t m_initialized;      /* +0x08 (units 11) */
        uint8_t m_baseFlag08;       /* +0x08 (unit 10 alias) */
    };
    /* +0x09..+0x0B: 3B alignment padding to 4-byte boundary +0x0C */
    union {
        uint64_t m_reservedCounter; /* +0x0C..+0x13 (unaligned qword zeroed in ctors) */
        uint64_t m_baseField0C;     /* +0x0C..+0x13 (unit 10 alias) */
        struct {
            int32_t m_passwordType; /* +0x0C (reused by CMiuiPasswordCracker: 1/2/4) */
            int32_t m_numericExtra; /* +0x10 (reused by CMiuiPasswordCracker: 4 for numeric) */
        };
    };
    union {
        int32_t  m_reservedFlag;    /* +0x14..+0x17 (units 11) */
        uint32_t m_baseField14;     /* +0x14..+0x17 (unit 10 alias) */
    };
    union {
        uint8_t  m_stateFlag;       /* +0x18 (units 11) */
        uint8_t  m_baseReady18;     /* +0x18 (unit 10 alias) */
    };
    uint8_t  m_basePad19[7];        /* +0x19..+0x1F -> sizeof(CPasswordCracker) == 0x20 */
};
#pragma pack(pop)

/* ============================================================================
 * CGpuPasswordCracker — intermediate base for all three GPU crackers:
 *   CPhysicalCracker (unit 10), CAndroidBackupCracker (unit 11),
 *   and CMiuiPasswordCracker (unit 11).
 *
 * Evidence:
 *   - d8930 (CPhysicalCracker ctor) & d6dd0 (CMiuiPasswordCracker ctor) write
 *     qunlocking::CGpuPasswordCracker::vftable + init +0x20 = shared_null_exref
 *     FIRST (inlined base ctor), then overwrite *this with the derived vftable
 *     (CPhysicalCracker::vftable / CMiuiPasswordCracker::vftable).
 *   - All three GPU crackers keep the refcounted GPU context map d-pointer at
 *     +0x20 and release it in their destructors via FUN_1403d20c0.
 * ============================================================================ */
class CGpuPasswordCracker : public CPasswordCracker {
public:
    virtual ~CGpuPasswordCracker();   /* vft [0] — d1f90 (map release + vft reset + delete) */

    /* FUN_1403d1f90 — scalar deleting dtor body (d1f90): release map @+0x20
     * (ref idiom + freeGpuContextMap), vft reset to CPasswordCracker::vftable,
     * operator delete when flags & 1. */
    void gpuPasswordCrackerDeletingDtor(uint32_t flags);

    /* +0x20: refcounted backing store of the per-device GPU context map
     * (Ghidra: QMapDataBase*, initialized to `shared_null_exref`). */
    union {
        void *m_gpuCtxMapData;   /* +0x20 (units 11: Backup & Miui) */
        void *m_mapData;         /* +0x20 (unit 10: PhysicalCracker alias) */
    };
};

/* ext: Qt shared-null sentinel for the GPU context map — Ghidra symbol
 * `shared_null_exref`, written to +0x20 by d6dd0; its ref field reads -1,
 * which the release idiom above tests to skip the free. */
extern void *const shared_null_exref;

/* ============================================================================
 * Shared helpers — folded from the repeated Ghidra idioms (§5).
 * ============================================================================ */

/* ext: MSVC interlocked increment — Ghidra: LOCK(); ++*(int*)(ctrl+0x08); UNLOCK()
 * (QAtomicInt _Uses++ when copying a std::shared_ptr). */
inline void atomicIncUses(void *ctrl)
{
    int *uses = reinterpret_cast<int *>(reinterpret_cast<char *>(ctrl) + 0x08);
    *uses = *uses + 1;
}

/* ext: MSVC interlocked decrement — Ghidra: LOCK(); old = *slot; *slot = old-1; UNLOCK().
 * Returns the OLD value (Ghidra compares old == 1). */
inline int atomicDecAndTestOld(void *ctrl, int offset)
{
    int *slot = reinterpret_cast<int *>(reinterpret_cast<char *>(ctrl) + offset);
    const int oldValue = *slot;
    *slot = oldValue - 1;
    return oldValue;
}

/* Vtable of a std::_Ref_count_obj2-style control block (Ghidra: ctrl vft[0]
 * = destroy object, ctrl vft[1] = dispose/deallocate block; _Weak counter at
 * ctrl+0x0C). Used by releaseSharedRef below. */
struct GpuCtrlBlockVtbl {
    void (*destroyObject)(void *ctrl);   /* [0] +0x00 */
    void (*disposeBlock)(void *ctrl);    /* [1] +0x08 */
};

/* ext: shared_ptr control-block release — the pattern carved ~20× in this file
 * (e.g. d34a0, d36d0, d6fc0, ddf00):
 *   ctrl = pair[1];
 *   if (ctrl != nullptr) {
 *       old = _Uses-- (ctrl+0x08);
 *       if (old == 1) { ctrl->vft[0](ctrl);            // destroy object
 *           oldWeak = _Weak-- (ctrl+0x0C);
 *           if (oldWeak == 1) ctrl->vft[1](ctrl);      // dispose block
 *       }
 *   }
 */
inline void releaseSharedRef(void *ctrl)
{
    if (ctrl == nullptr) return;
    if (atomicDecAndTestOld(ctrl, 0x08) == 1) {
        const GpuCtrlBlockVtbl *vft =
            reinterpret_cast<const GpuCtrlBlockVtbl *>(*reinterpret_cast<void **>(ctrl));
        vft->destroyObject(ctrl);
        if (atomicDecAndTestOld(ctrl, 0x0C) == 1)
            vft->disposeBlock(ctrl);
    }
}

/* ext: release the control word of a {object, controlBlock} shared_ptr pair
 * (carved as standalone FUNs d3680/d6f20 — identical bodies; Ghidra renders
 * them taking the pair address and reading pair[1]). */
inline void releaseSharedRefPair(void *const *pair)
{
    releaseSharedRef(reinterpret_cast<void *>(pair[1]));
}

/* ext: free the GPU context map backing store — carved FUN_1403d20c0
 * (implemented in AndroidBackupCracker.cpp; declared here because the
 * CGpuPasswordCracker D0 idiom in both backup and Miui units calls it). */
void freeGpuContextMap(struct QMapDataBase *mapData);

/* ext: deleting-dtor thunk family — Ghidra:
 *   if (block != nullptr) (**(code **)(*block + 0x10))(block, 1);
 * i.e. vft slot [2] called with flag 1 (carved twice: d2000, d70d0 — the
 * second in the Miui unit next to the _Func_impl_no_alloc ctors). */
inline void callVftSlot2WithFlag(void *block)
{
    if (block == nullptr) return;
    void *vft = *reinterpret_cast<void **>(block);
    void (**slot2)(void *, int) =
        reinterpret_cast<void (**)(void *, int)>(reinterpret_cast<char *>(vft) + 0x10);
    (*slot2)(block, 1);
}

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_CPASSWORD_CRACKER_H */
