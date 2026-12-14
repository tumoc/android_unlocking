/*
 * candroid_device_cracker.h
 * Reconstructed C++ declarations for CAndroidDeviceCracker (live-ADB /
 * device-source password cracker) — the "huawei" probe member (d6cf0) and the
 * shared-ref-pair release helper (d3680) live in this unit too.
 *
 * Layout evidence (src/11_logical_backups_and_live_adb_ref.c):
 *   d34a0 (ctor):  base field init (byte@+0x08=0, qword@+0x0C=0, int@+0x14=0,
 *          byte@+0x18=1), vft = CAndroidDeviceCracker::vftable; source pair
 *          {obj@+0x20, ctrl@+0x28} copied from param_2 (atomic _Uses++ on the
 *          control word), then the SOURCE control word is released at the end
 *          of the success path — move/consume semantics; +0x30/+0x38 = 0
 *          (device pair); +0x40 int = 1; +0x48 int = param_3[0]; +0x50
 *          QString = copy of the spec QString at spec+0x08 (Ghidra:
 *          param_3+2 with param_3 : undefined4*). Then ext FUN_140111d50
 *          (sourcePair, specQString, spec, param_4) + __RTDynamicCast →
 *          qsources::CDeviceSource; on success ext FUN_140bd48a0 extracts a
 *          {handle, controlBlock} pair moved into +0x30/+0x38 (old pair +
 *          temp pair released); the spec QString is destroyed; on failure
 *          throws std::string "Only device source is supported" via
 *          FUN_14010a2a0 + _CxxThrowException(&DAT_1434a1fe0).
 *   d36d0 (D1):    vft := CAndroidDeviceCracker::vftable FIRST (Ghidra's
 *          first statement), then ~QString@+0x50, release device ctrl@+0x38,
 *          release source ctrl@+0x28, vft := CPasswordCracker::vftable.
 *   d3680:         releaseSharedRefPair — reads pair[1] and runs the
 *          shared_ptr control-block release pattern.
 *   d6c60 (D0):    scalar deleting dtor — releases the control word at +0x28
 *          (source ctrl), vft reset to CPasswordCracker, delete-if-flag.
 *          UNKNOWN: body is a strict subset of d36d0 (D1) — the QString@+0x50
 *          and device-pair@+0x38 releases appear only in d36d0; d6c60 is
 *          byte-identical to ddff0 (CSmartSwitchBackupCracker D0), the
 *          sibling class with the same {source pair @+0x20/+0x28} shape.
 *   d6cf0:         "huawei" probe — ext FUN_140111d50(this+0x20, candidate,
 *          a3, a4), vendor literal "huawei" (fromAscii_helper, 6), mode flag
 *          {2}, ext FUN_14039b480/FUN_140bba4b0 query machinery, vft slot
 *          +0xa8 (index 21) call, release temp ctrl, ~QString, returns 0.
 *
 * Original unit: qme\src\qunlocking\CAndroidDeviceCracker.cpp
 */
#ifndef MOBILEDIT_QUNLOCKING_CANDROID_DEVICE_CRACKER_H
#define MOBILEDIT_QUNLOCKING_CANDROID_DEVICE_CRACKER_H

#include <stdint.h>
#include "qunlocking/cpassword_cracker.h"

namespace qunlocking {

/* qsources RTTI symbols carved in d34a0 — Ghidra labels
 *   qsources::CSource::RTTI_Type_Descriptor / qsources::CDeviceSource::RTTI_Type_Descriptor
 *   (TypeDescriptor objects; call sites pass &label — Ghidra render
 *   `&qsources::CSource::RTTI_Type_Descriptor`). */
extern const TypeDescriptor qsources_CSource_RttiTypeDescriptor;
extern const TypeDescriptor qsources_CDeviceSource_RttiTypeDescriptor;

/* ext: MSVC RTTI dynamic cast — Ghidra: __RTDynamicCast(src, 0, fromDesc, toDesc, 0). */
void *__RTDynamicCast(void *src, int reserved,
                      const void *fromDescriptor, const void *toDescriptor, int unknown);

/* ext: MSVC throw machinery — Ghidra: _CxxThrowException(exceptionObject,
 * (ThrowInfo *)&DAT_1434a1fe0) — std::string throw info; label Ghidra là
 * `undefined DAT_1434a1fe0` (byte object → &label cast sang ThrowInfo*). */
typedef struct ThrowInfo ThrowInfo;
extern const unsigned char DAT_1434a1fe0;
void _CxxThrowException(void *exceptionObject, const ThrowInfo *throwInfo); /* noreturn */

/* ============================================================================
 * CAndroidDeviceCracker : CPasswordCracker
 *
 * Full layout (base 0x20 + carved offsets):
 *   +0x20  void *m_sourceObject    (std::shared_ptr<qsources::CSource> object)
 *   +0x28  void *m_sourceControl   (control-block word; _Uses at +0x08)
 *   +0x30  void *m_deviceObject    (std::shared_ptr device pair — object word;
 *          produced by ext FUN_140bd48a0 from the dynamic_cast result)
 *   +0x38  void *m_deviceControl   (control-block word)
 *   +0x40  int32_t m_modeFlag       (= 1 in the carved ctor)
 *   +0x48  int32_t m_specField      (= param_3[0] in the carved ctor)
 *   +0x50  QString m_deviceName     (copy-constructed from the spec QString at
 *          spec+0x08 — Ghidra: param_3+2 with param_3 : undefined4*)
 *
 * Ctor parameter `spec` (Ghidra undefined4*): +0x00 int32 (→ m_specField),
 * +0x08 QString (→ m_deviceName; Ghidra: param_3+2 with 4-byte element
 * stride). The ctor also CONSUMES the source pair (releases param_2[1] on
 * the success path) and destroys the spec QString before returning.
 * ============================================================================ */
class CAndroidDeviceCracker : public CPasswordCracker {
public:
    /* d34a0 — ctor. Throws std::string("Only device source is supported")
     * (via FUN_14010a2a0 + _CxxThrowException) when the resolved source is
     * not a qsources::CDeviceSource. */
    CAndroidDeviceCracker(void *const *sourcePair, const int32_t *spec, uint64_t specExtra);

    /* d36d0 — complete dtor (D1): vft := own vftable first, ~QString@+0x50,
     * release device ctrl@+0x38, release source ctrl@+0x28, vft := base. */
    virtual ~CAndroidDeviceCracker();

    /* d6c60 — scalar deleting dtor (D0): release source ctrl@+0x28 + vft
     * reset + delete-if-flag. UNKNOWN: subset of D1 — see file header. */
    virtual void scalarDeletingDtor(uint flags);

    /* d6cf0 — "huawei" device probe. INFERRED name from the literal; the vft
     * slot index is UNKNOWN. Mirrors CSmartSwitchBackupCracker's "smartswitch"
     * probe (de050): mode flag {2}, params block, vft slot +0xa8 call,
     * release temp ctrl, ~QString, returns 0. */
    uint64_t huaweiDeviceProbe(QString *password, uint64_t a3, uint64_t a4);

    /* d3680 — release the control word of a {object, controlBlock} pair
     * (standalone helper carved in this unit; identical body to d6f20 in the
     * Miui unit). */
    static void releaseSharedRefPairWord(void *const *pair);

    void   *m_sourceObject;    /* +0x20 */
    void   *m_sourceControl;   /* +0x28 */
    void   *m_deviceObject;    /* +0x30 */
    void   *m_deviceControl;   /* +0x38 */
    int32_t m_modeFlag;        /* +0x40 */
    int32_t m_pad44;           /* +0x44 (padding to +0x48) */
    int32_t m_specField;       /* +0x48 (+4B pad @+0x4C) */
    QString m_deviceName;      /* +0x50..+0x57 (8B QString d-pointer) */
};

/* ext prototypes used by CAndroidDeviceCracker.cpp (not carved in this file). */
void  *FUN_140111d50(void *pair, void *a, void *b, void *c); /* ext: source open/resolve → CSource* */
void  *FUN_140bd48a0(void *deviceSource, void *outPair);      /* ext: extract {handle, ctrl} pair —
                                                     Ghidra dùng return value
                                                     làm pair ptr (INFERRED:
                                                     trả &outPair) */
void  *FUN_14039b480(void *out, const QString *password, const int *modeFlags); /* ext: build query params */
void  *FUN_140bba4b0(void *handle, void *out, int reserved, void *params);      /* ext: device query wrapper */
void  *FUN_14010a2a0(void *outStdString, const QString *message); /* ext: QString → std::string */
void   FUN_140e3676c(void *block);                            /* ext: operator delete thunk */

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_CANDROID_DEVICE_CRACKER_H */
