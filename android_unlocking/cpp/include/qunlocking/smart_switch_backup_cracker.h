/*
 * smart_switch_backup_cracker.h
 * Reconstructed C++ declarations for the Samsung SmartSwitch unit:
 *   - CSmartSwitchBackupCracker (ADB SmartSwitch backup cracker)
 *   - CUnlockingPackage (QObject wrapper whose moc-generated meta function
 *     set is carved in the same unit — metaObject / qt_metacall / qt_metacast /
 *     qt_static_metacall)
 *
 * Evidence (src/11_logical_backups_and_live_adb_ref.c):
 *   - ddf00 (ctor): base field-init pattern (byte@+0x08=0, qword@+0x0C=0,
 *     int@+0x14=0, byte@+0x18=1), vft = CSmartSwitchBackupCracker::vftable,
 *     source pair {obj@+0x20, ctrl@+0x28} copied from param_2 then the source
 *     control word is released (move/consume semantics).
 *   - ddfb0 (D0):   release the control word at +0x28, vft := CPasswordCracker,
 *                   operator delete when flags & 1 — byte-identical body to
 *                   d6c60 (CAndroidDeviceCracker D0); the two cracker classes
 *                   share the same {source pair @+0x20/+0x28} shape.
 *   - de040:       stub returning 0 (vft slot — UNKNOWN owner method).
 *   - de050:       "smartswitch" vendor probe — QString::fromAscii_helper
 *                  ("smartswitch", 0xb) + mode flag {2} + FUN_14039b480/
 *                  FUN_140bba4b0 query machinery + vft slot +0xa8 call;
 *                  structurally identical to d6cf0 ("huawei" probe).
 *   - de130/de150/de1e0/de280: the four-function moc meta set of
 *     CUnlockingPackage — metacast literals "qunlocking::CUnlockingPackage"
 *     (s_qunlocking__CUnlockingPackage_1434e81f8) and
 *     "qutils::CSingleton<CUnlockingPackage>" (CSingleton sub-object at
 *     this+0x10); metaObject falls back to &DAT_1434e8248 (staticMetaObject).
 *
 * Original unit: qme\src\qunlocking\CSmartSwitchBackupCracker.cpp
 */
#ifndef MOBILEDIT_QUNLOCKING_SMART_SWITCH_BACKUP_CRACKER_H
#define MOBILEDIT_QUNLOCKING_SMART_SWITCH_BACKUP_CRACKER_H

#include <stdint.h>
#include "qunlocking/cpassword_cracker.h"

namespace qunlocking {

/* ext: static meta object of CUnlockingPackage (Ghidra: &DAT_1434e8248,
 * fallback branch of de130 metaObject). */
extern const void *const DAT_1434e8248_staticMetaObject;

/* ext: the literal string at 0x1434e81f8 compared byte-by-byte in de1e0 —
 * folded to strcmp(param_2, "qunlocking::CUnlockingPackage") (Ghidra renders
 * the compare against the fixed literal via offset arithmetic). */
extern const char s_qunlocking__CUnlockingPackage_1434e81f8[];

/* Ghidra-rendered opaque Qt types (see cpassword_cracker.h for the shared
 * QObject/QMetaObject/QObjectData/QVariant forward declarations). */
struct QTypedArrayData;   /* Ghidra type of QString::fromAscii_helper result */

/* ============================================================================
 * CSmartSwitchBackupCracker : CPasswordCracker
 *
 * Full layout (base 0x20 + carved offsets):
 *   +0x20  void *m_sourceObject    (std::shared_ptr<qsources::CSource> object)
 *   +0x28  void *m_sourceControl   (control-block word; _Uses at +0x08)
 *
 * Ctor parameter `sourcePair` (Ghidra undefined8*[2]): [0] = object word,
 * [1] = control-block word. The ctor bumps _Uses, copies both words, then
 * releases the source control word — i.e. it consumes (moves) the pair.
 * ============================================================================ */
class CSmartSwitchBackupCracker : public CPasswordCracker {
public:
    /* ddf00 — ctor: consumes the source shared_ptr pair (move semantics:
     * _Uses++ then release of the source ctrl). */
    CSmartSwitchBackupCracker(void *const *sourcePair);

    /* ddfb0 — scalar deleting dtor (D0): release ctrl@+0x28, vft reset to
     * CPasswordCracker, operator delete when flags & 1. Named member
     * `scalarDeletingDtor(uint flags)` theo precedent candroid_device_cracker.h
     * (d6c60) + miui_password_cracker.h (d6fc0). */
    virtual void scalarDeletingDtor(uint flags);

    /* de050 — "smartswitch" vendor probe. Mirrors CAndroidDeviceCracker's
     * "huawei" probe (d6cf0) but goes through the backup-side source accessor
     * ext FUN_14016fa80 instead of FUN_140111d50. Returns 0 (Ghidra tail).
     * INFERRED name from the literal; vft slot index UNKNOWN. */
    uint64_t smartSwitchProbe(QString *candidatePassword, uint64_t a3, uint64_t a4);

    void *m_sourceObject;    /* +0x20 */
    void *m_sourceControl;   /* +0x28 */
};

/* ext: de040 stub — returns 0 (uint8_t). UNKNOWN owner (vft slot of the
 * SmartSwitch cracker or of CUnlockingPackage; carved between ddfb0 and
 * de050). */
uint8_t smartSwitchStubSlot(void);

/* ============================================================================
 * CUnlockingPackage — QObject wrapper in the same unit. Its moc-generated
 * meta function set is carved as de130/de150/de1e0/de280.
 *
 * Layout evidence:
 *   +0x00  const void *vftable           (QObject primary base)
 *   +0x08  QObjectData *d_ptr             (de130 reads *(QObject**)(this+8))
 *   +0x10  qutils::CSingleton<CUnlockingPackage> sub-object — de1e0 returns
 *          (QObject*)((char*)this + 0x10) for that metacast name.
 * Derivation: QObject base (d_ptr@+0x08); the CSingleton<CUnlockingPackage>
 * base placement at +0x10 is carved but its own declaration is UNKNOWN.
 * ============================================================================ */
class CUnlockingPackage {
public:
    /* de130 — QObject::metaObject() (virtual): if d_ptr->field@+0x28 != 0 →
     * QObjectData::dynamicMetaObject(d_ptr); else the static meta object
     * &DAT_1434e8248. Virtual keyword places __vfptr at +0x00 and d_ptr at +0x08. */
    virtual const void *metaObject() const;
    virtual void *qtMetacast(const char *className);            /* de1e0 */
    virtual int qtMetacall(int call, int id, void **args);      /* de150 */

    /* de280 — qt_static_metacall(self, _c, _id, _a) */
    static void qtStaticMetacall(longlong self, int call, int id, longlong args);

    /* +0x00: implicit __vfptr (QObject primary base) */
    QObjectData *d_ptr;                  /* +0x08 */
    uint8_t      m_singletonBase[0x08];  /* +0x10: qutils::CSingleton<CUnlockingPackage> sub-object */
};

/* ext prototypes used by CSmartSwitchBackupCracker.cpp (not carved here). */
void  *FUN_14016fa80(void *sourcePair, void *a2, void *a3, void *a4);
        /* ext: backup-side source accessor (de050; cf. FUN_140111d50 device side) */
void   *FUN_14039b480(void *outParams, const QString *password, const int *modeFlags);
        /* ext: build query params block (shared with d6cf0/d34a0 machinery) */
void   *FUN_140bba4b0(void *sourceHandle, void *outObj, int reserved, void *params);
        /* ext: run device/source query — returns {obj, ctrl} pair object word */
void    FUN_140393580(longlong self, QString *value);   /* ext: package slot 0 target */
void    FUN_140393560(longlong self);                   /* ext: package slot 1 target */
int     QObject_qt_metacall(QObject *self, int call, int id, void **args);
                                                    /* ext: QObject::qt_metacall */
void   *QObject_qt_metacast(QObject *self, const char *className);
                                                    /* ext: QObject::qt_metacast */
void   *QObjectData_dynamicMetaObject(QObjectData *d);
                                                    /* ext: QObjectData::dynamicMetaObject */

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_SMART_SWITCH_BACKUP_CRACKER_H */
