/*
 * PhysicalCracker.h
 * Reconstructed C++ class declarations for the Android *physical* password
 * verifier family (GPU OpenCL + CPU fallback paths).
 * Derived via REA (rea-agents@6.7.0 + Ghidra 12.1.4) from MOBILeditForensic.exe
 * (v9.8.0.34378) — see ../include/android_unlocking_structs.h §6/§7 for the
 * evidence-backed mode enum + symbol aliases.
 *
 * Original unit: qme\src\qunlocking\PhysicalCracker.cpp
 *
 * Class hierarchy (EVIDENCE: Ghidra vftable symbols written by the ctor/dtor
 * cluster FUN_1403d8930 / FUN_1403d8aa0 / FUN_1403d8b70 — in C++, inlined base
 * constructors write their vftables FIRST and the derived constructor overwrites
 * `*this` LAST):
 *
 *   CPasswordCracker                      (base, 0x20 B — qunlocking::CPasswordCracker::vftable)
 *     └─ CGpuPasswordCracker              (+0x20 map d-ptr, 0x28 B — qunlocking::CGpuPasswordCracker::vftable)
 *          └─ CPhysicalCracker            (+0x28..+0x47, 0x48 B — qunlocking::CPhysicalCracker::vftable)
 *
 * vftable slot map (EVIDENCE: FUN_1403dcc10 calls `(*(*param_1 + 0x10))(...)`):
 *   [0] +0x00  dtor(self, flags)
 *   [1] +0x08  scalar-deleting dtor(self, flags)   (FUN_1403d8b70)
 *   [2] +0x10  verifyCandidate(self, candidate, a, b) -> int
 *              (INFERRED: dispatches to the GPU kernel path or, on CPU,
 *               CPhysicalCracker::verifyCandidateCpu = FUN_1403dcf60)
 *
 * Layout of CPhysicalCracker is proven by the destructor FUN_1403d8aa0 /
 * FUN_1403d8b70 which destroy, in order: QString@+0x40, shared_ptr pair
 * @+0x28/+0x30 (atomic _Uses/_Weak), map d-pointer @+0x20 (FUN_1403d20c0).
 */
#ifndef MOBILEDIT_QUNLOCKING_PHYSICAL_CRACKER_H
#define MOBILEDIT_QUNLOCKING_PHYSICAL_CRACKER_H

#include <stdint.h>
#include "qunlocking/cpassword_cracker.h"

namespace qunlocking {

/* ============================================================================
 * GpuCrackerInit — aggregate khởi tạo physical GPU cracker.
 * EVIDENCE: FUN_1403d8930 đọc `*(int32_t *)param_3` = mode (+0x00) và
 *   copy-construct QString từ `(char *)param_3 + 0x08` (Ghidra render
 *   `param_3 + 2` với param_3 là undefined4*), rồi `QString::~QString(param_3+2)`
 *   ở cuối hàm ⇒ aggregate {mode, key} truyền by-pointer và bị ctor consume.
 * ============================================================================ */
struct GpuCrackerInit {
    int32_t mode;      /* +0x00 — EAndroidPhysicalVerifyMode (structs.h §6) */
    char    pad_[4];   /* +0x04 — padding tới slot QString (+0x08) */
    QString key;       /* +0x08 — lookup key (QString::toInt base 10) */
};

/* ============================================================================
 * CPhysicalCracker : public CGpuPasswordCracker — Android physical-dump verifier
 * (Modes 2..9). Inherits CPasswordCracker (+0x00..+0x1F) and
 * CGpuPasswordCracker::m_mapData / m_gpuCtxMapData (+0x20..+0x27) from
 * cpassword_cracker.h (eliminating duplicate ODR base definitions).
 *
 * Memory layout (sizeof == 0x48, proven by ctor FUN_1403d8930 & dtor FUN_1403d8aa0):
 *   +0x00  const vftable *              (inherited CPasswordCracker)
 *   +0x08..+0x1F  base fields           (inherited CPasswordCracker)
 *   +0x20  void *m_mapData              (inherited CGpuPasswordCracker; alias m_gpuCtxMapData)
 *   +0x28  void *m_teeObject           ┐ std::shared_ptr (atomic _Uses@+0x08,
 *   +0x30  void *m_teeCtrl             ┘ _Weak@+0x0c) — AndroidDecrypt provider
 *   +0x38  int32_t m_mode               EAndroidPhysicalVerifyMode (+4B pad @+0x3C)
 *   +0x40  QString m_key                lookup key (8B QString d-pointer)
 * ============================================================================ */
class CPhysicalCracker : public CGpuPasswordCracker {
public:
    /* FUN_1403d8930 — complete-object ctor (base CGpuPasswordCracker::vftable
     * + m_mapData@+0x20 initialized first, then *this = CPhysicalCracker::vftable
     * + m_teeObject/m_teeCtrl/m_mode/m_key@+0x28..+0x40). */
    CPhysicalCracker(void *const *teePair, GpuCrackerInit *init);

    /* vft [0] +0x00 — FUN_1403d8aa0 */
    virtual ~CPhysicalCracker();

    /* vft [2] +0x10 — called by tryCandidates (FUN_1403dcc10) */
    virtual int verifyCandidate(QString *candidate, int arg3, int arg4);

    /* ---- REA-evidenced aliases (structs.h §7) ---- */
    int setupGpuBuffersAndArgs(int mode);       /* FUN_1403d9e00 */
    int verifyCandidateCpu(QString *candidate); /* FUN_1403dcf60 */

    /* FUN_1403d8b70 — vft [1] scalar deleting dtor body. */
    void physicalCrackerDeletingDtor(uint32_t flags);

    void   *m_teeObject;   /* +0x28 */
    void   *m_teeCtrl;     /* +0x30 */
    int32_t m_mode;        /* +0x38 (+4B pad @+0x3C) */
    QString m_key;         /* +0x40 */
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_PHYSICAL_CRACKER_H */
