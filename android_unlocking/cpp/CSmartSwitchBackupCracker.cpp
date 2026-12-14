/*
 * CSmartSwitchBackupCracker.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\CSmartSwitchBackupCracker.cpp
 * Nguồn tái tạo: ../src/11_logical_backups_and_live_adb_ref.c — 8 hàm cuối tệp
 *   (dòng 2643..2884):
 *   - CSmartSwitchBackupCracker (Samsung SmartSwitch backup unit):
 *       ddf00 (ctor), ddfb0 (scalar deleting dtor D0), de040 (stub returning 0),
 *       de050 ("smartswitch" vendor probe)
 *   - CUnlockingPackage (QObject + qutils::CSingleton<CUnlockingPackage>
 *     moc-generated meta function set carved in the same compilation unit):
 *       de130 (metaObject), de150 (qt_metacall), de1e0 (qt_metacast),
 *       de280 (qt_static_metacall)
 *   8 marker `[VA: 0x... | line | FUN_id]`; unit này KHÔNG có REA banner.
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt được
 *   viết lại dạng C++ (RAII) nhưng giữ nguyên control flow, hằng số, literal
 *   và thứ tự vftable slot.
 *
 * Unit này không có QMessageLogger (không FUN_1400e1f80 pair trong thân hàm
 * carved) ⇒ không có literal file logger.
 * Bằng chứng layout: ../include/android_unlocking_structs.h +
 *   cpp/include/qunlocking/smart_switch_backup_cracker.h + cpassword_cracker.h
 *   (member offsets +0x20..+0x28 + vft symbols + moc metaobject symbols).
 */

#include "qunlocking/smart_switch_backup_cracker.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT) ---- */

/* ext: MSVC CRT — operator delete thunk (ddfb0 delete-if-flag). */
void thunk_FUN_140e3676c(void *block);

/* ext: QString machinery — fromAscii_helper + copy-ctor + dtor
 * (de050 2752/2754/2776, de150 2808, de280 2875). Mirror
 * CAndroidDeviceCracker.cpp:39-41. */
QString *QString_fromAscii_helper(const char *text, int size);
void QString_copyConstruct(void *dstQStr, const void *srcQStr);
void QString_destruct(void *qStr);

namespace qunlocking {

/* ext: Ghidra vftable symbols — ddf00 ghi
 * qunlocking::CSmartSwitchBackupCracker::vftable; ddfb0 reset về
 * qunlocking::CPasswordCracker::vftable. */
extern const void *const CSmartSwitchBackupCracker_vftable;
extern const void *const CPasswordCracker_vftable;

/* [VA: 0x1403ddf00 | MOBILeditForensic.exe.c:627790 | FUN_1403ddf00] */
/* ============================================================================
 * Reconstructed: qunlocking::CSmartSwitchBackupCracker::CSmartSwitchBackupCracker
 *                — ctor: khởi tạo base fields (m_initialized@+0x08 = 0,
 *                m_reservedCounter@+0x0C = 0, m_reservedFlag@+0x14 = 0,
 *                m_stateFlag@+0x18 = 1), vft :=
 *                CSmartSwitchBackupCracker::vftable, zero source pair
 *                (+0x20/+0x28), copy pair từ param_2 (atomic _Uses++ trên
 *                ctrl word) rồi consume (release) control word param_2[1].
 * Original unit: CSmartSwitchBackupCracker.cpp (ctor — không có logger)
 * Ghidra thân hàm (param_1 = this : undefined8*; param_2 = sourcePair):
 *   2653-2656: base init (+0x08=0, +0x0C=0, +0x14=0, +0x18=1)
 *   2657: *param_1 = qunlocking::CSmartSwitchBackupCracker::vftable;
 *   2658-2659: param_1[4] = 0; param_1[5] = 0;
 *   2660-2667: if (param_2[1] != 0) atomic _Uses++; copy *param_2 / param_2[1];
 *   2668-2688: release param_2[1] (consume shared_ptr by-value parameter).
 * ========================================================================== */
CSmartSwitchBackupCracker::CSmartSwitchBackupCracker(void *const *sourcePair)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 2653-2656: base member init (CPasswordCracker). */
    m_initialized = 0;                             /* +0x08 (byte) */
    m_reservedCounter = 0;                         /* +0x0C (qword) */
    m_reservedFlag = 0;                            /* +0x14 (dword) */
    m_stateFlag = 1;                               /* +0x18 (byte) */

    /* Ghidra 2657: vft = qunlocking::CSmartSwitchBackupCracker::vftable. */
    *vftSlot = CSmartSwitchBackupCracker_vftable;

    /* Ghidra 2658-2659: zero source pair @+0x20/+0x28 before copying. */
    m_sourceObject = nullptr;                      /* +0x20 (param_1[4]) */
    m_sourceControl = nullptr;                     /* +0x28 (param_1[5]) */

    /* Ghidra 2660-2665: atomic _Uses++ (ctrl+0x08) when ctrl != nullptr. */
    if (sourcePair[1] != nullptr)
        atomicIncUses(sourcePair[1]);

    /* Ghidra 2666-2667: copy {object, controlBlock}. */
    m_sourceObject = sourcePair[0];
    m_sourceControl = sourcePair[1];

    /* Ghidra 2668-2688: consume sourcePair[1] control block. */
    releaseSharedRef(sourcePair[1]);
}

/* [VA: 0x1403ddfb0 | MOBILeditForensic.exe.c:627839 | FUN_1403ddfb0] */
/* ============================================================================
 * Reconstructed: qunlocking::CSmartSwitchBackupCracker::scalarDeletingDtor —
 *                scalar deleting dtor (D0): release source ctrl (+0x28),
 *                vft := CPasswordCracker::vftable, operator delete khi
 *                (flags & 1) != 0. Body byte-identical với d6c60
 *                (CAndroidDeviceCracker::scalarDeletingDtor —
 *                CAndroidDeviceCracker.cpp:276-289).
 * Original unit: CSmartSwitchBackupCracker.cpp (dtor thunk — không có logger)
 * Ghidra thân hàm (param_1 = this; param_2 : ulonglong — chỉ bit0 được test):
 *   2701-2719: release param_1[5] (+0x28 source ctrl) — ctrl pattern
 *   2720: *param_1 = qunlocking::CPasswordCracker::vftable;
 *   2721-2723: if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1);
 *   2724: return param_1;
 * ========================================================================== */
void CSmartSwitchBackupCracker::scalarDeletingDtor(uint flags)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 2701-2719: release source control word (+0x28 = param_1[5]). */
    releaseSharedRef(m_sourceControl);

    /* Ghidra 2720: base dtor tail — vft reset. */
    *vftSlot = CPasswordCracker_vftable;

    /* Ghidra 2721-2723: delete-if-flag. */
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(this);
}

/* [VA: 0x1403de040 | MOBILeditForensic.exe.c:627876 | FUN_1403de040] */
/* ============================================================================
 * Reconstructed: qunlocking::smartSwitchStubSlot — stub trả 0 (uint8_t).
 *                INFERRED: vft slot của CSmartSwitchBackupCracker (carved ngay
 *                giữa ddfb0 và de050); slot index UNKNOWN.
 * Original unit: CSmartSwitchBackupCracker.cpp (stub — không có logger)
 * Ghidra thân hàm verbatim:
 *   2728-2732: undefined1 FUN_1403de040(void) { return 0; }
 * ========================================================================== */
uint8_t smartSwitchStubSlot(void)
{
    return 0;
}

/* [VA: 0x1403de050 | MOBILeditForensic.exe.c:627884 | FUN_1403de050] */
/* ============================================================================
 * Reconstructed: qunlocking::CSmartSwitchBackupCracker::smartSwitchProbe —
 *                probe vendor "smartswitch": ext FUN_14016fa80(this+0x20,
 *                candidatePassword, a3, a4) → literal "smartswitch"
 *                (fromAscii_helper, 0xb) → copy QString → mode flag {2} →
 *                ext FUN_14039b480 build query params → ext FUN_140bba4b0
 *                query wrapper → vft slot +0xA8 (index 21) call → release
 *                temp ctrl → ~QString → return 0.
 *                Cấu trúc song song với CAndroidDeviceCracker::huaweiDeviceProbe
 *                (d6cf0 — CAndroidDeviceCracker.cpp:318-373), khác nguồn
 *                resolve (FUN_14016fa80 thay vì FUN_140111d50) và literal.
 * Original unit: CSmartSwitchBackupCracker.cpp (không có logger)
 * ========================================================================== */
uint64_t CSmartSwitchBackupCracker::smartSwitchProbe(
        QString *candidatePassword, uint64_t a3, uint64_t a4)
{
    /* Ghidra 2751: FUN_14016fa80(this+0x20 = &m_sourceObject, candidate, a3, a4). */
    void *resolvedSource = FUN_14016fa80(
        static_cast<void *>(&m_sourceObject),
        candidatePassword,
        reinterpret_cast<void *>(a3),
        reinterpret_cast<void *>(a4));

    /* Ghidra 2752: local_res8 = QString::fromAscii_helper("smartswitch", 0xb). */
    QString *localRes8 = QString_fromAscii_helper("smartswitch", 0xb);

    /* Ghidra 2753-2754: mode flag block local_28[0] = 2 + QString copy. */
    int32_t local28[2];                           /* Ghidra: int local_28[2] */
    local28[0] = 2;
    QTypedArrayData *local20[8];                  /* Ghidra: QString local_20[8] */
    QString_copyConstruct(local20, &localRes8);

    /* Ghidra 2755: FUN_14039b480(local_38, candidatePassword, local_28). */
    QTypedArrayData *local38[16];                 /* Ghidra: QString local_38[16] */
    void *params = FUN_14039b480(local38, candidatePassword, local28);

    /* Ghidra 2756: FUN_140bba4b0(lVar4, &local_18, 0x10, pQVar5). */
    undefined8 local18 = 0;                       /* Ghidra: undefined8 local_18 */
    longlong *local10 = nullptr;                  /* Ghidra: longlong *local_10 */
    void *queryResult = FUN_140bba4b0(resolvedSource, &local18, 0x10, params);

    /* Ghidra 2757: (**(code **)(*(longlong *)*puVar6 + 0xa8))() — vft +0xA8. */
    void *inner = *reinterpret_cast<void **>(queryResult);
    void **innerVft = *reinterpret_cast<void ***>(inner);
    void (*slotA8)(void) =
        reinterpret_cast<void (*)(void)>(innerVft[21]);     /* vft + 0xA8 */
    slotA8();

    /* Ghidra 2758-2775: release local_10 (ctrl pattern). */
    releaseSharedRef(local10);

    /* Ghidra 2776-2777: QString::~QString(&local_res8); return 0. */
    QString_destruct(&localRes8);
    return 0;
}

/* [VA: 0x1403de130 | MOBILeditForensic.exe.c:627931 | FUN_1403de130] */
/* ============================================================================
 * Reconstructed: qunlocking::CUnlockingPackage::metaObject — moc-generated
 *                QObject::metaObject() override: nếu d_ptr (+0x08) có
 *                metaObject động tại +0x28 != 0 thì gọi
 *                QObjectData::dynamicMetaObject(d_ptr); ngược lại trả
 *                &DAT_1434e8248 (CUnlockingPackage::staticMetaObject).
 * Original unit: CSmartSwitchBackupCracker.cpp (moc meta — không có logger)
 * ========================================================================== */
const void *CUnlockingPackage::metaObject() const
{
    QObjectData *const d = d_ptr;                 /* *(QObjectData **)(this + 8) */
    const int64_t dynamicMetaSlot = *reinterpret_cast<const int64_t *>(
        reinterpret_cast<const char *>(d) + 0x28);
    if (dynamicMetaSlot != 0) {
        // WARNING: Could not recover jumptable at 0x0001403de13b. Too many branches
        // WARNING: Treating indirect jump as call
        return QObjectData_dynamicMetaObject(d);
    }
    return &DAT_1434e8248_staticMetaObject;
}

/* [VA: 0x1403de150 | MOBILeditForensic.exe.c:627947 | FUN_1403de150] */
/* ============================================================================
 * Reconstructed: qunlocking::CUnlockingPackage::qtMetacall — moc-generated
 *                qt_metacall(QMetaObject::Call, int, void**): gọi
 *                QObject::qt_metacall trước; khi id >= 0:
 *                  - call == 0 (InvokeMetaMethod): id == 0 → copy QString từ
 *                    args[1] rồi gọi FUN_140393580(this, qstr); id == 1 →
 *                    FUN_140393560(this);
 *                  - call == 0xC (RegisterMethodArgumentMetaType): nếu id < 2
 *                    ghi *(int32_t*)args[0] = -1; nếu call != 0xC trả sớm id;
 *                cuối cùng id -= 2.
 * Original unit: CSmartSwitchBackupCracker.cpp (moc meta — không có logger)
 * ========================================================================== */
int CUnlockingPackage::qtMetacall(int call, int id, void **args)
{
    int methodId = QObject_qt_metacall(
        reinterpret_cast<QObject *>(this), call, id, args);
    if (-1 < methodId) {
        if (call == 0) {
            if (methodId < 2) {
                if (methodId == 0) {
                    QTypedArrayData *argStr[16];  /* Ghidra: QString local_18[16] */
                    QString_copyConstruct(argStr, args[1]);
                    FUN_140393580(reinterpret_cast<longlong>(this),
                                  reinterpret_cast<QString *>(argStr));
                }
                else if (methodId == 1) {
                    FUN_140393560(reinterpret_cast<longlong>(this));
                }
            }
        }
        else {
            if (call != 0xc)
                return methodId;
            if (methodId < 2)
                *static_cast<uint32_t *>(args[0]) = 0xFFFFFFFFU;
        }
        methodId -= 2;
    }
    return methodId;
}

/* [VA: 0x1403de1e0 | MOBILeditForensic.exe.c:627982 | FUN_1403de1e0] */
/* ============================================================================
 * Reconstructed: qunlocking::CUnlockingPackage::qtMetacast — moc-generated
 *                qt_metacast(const char*):
 *                  - className == nullptr → nullptr;
 *                  - khớp byte-by-byte với s_qunlocking__CUnlockingPackage_1434e81f8
 *                    ("qunlocking::CUnlockingPackage") → this;
 *                  - strcmp(className, "qutils::CSingleton<CUnlockingPackage>") == 0
 *                    → (this != nullptr) ? (char*)this + 0x10 : nullptr;
 *                  - còn lại → QObject::qt_metacast(this, className).
 * Original unit: CSmartSwitchBackupCracker.cpp (moc meta — không có logger)
 * ========================================================================== */
void *CUnlockingPackage::qtMetacast(const char *className)
{
    if (className == nullptr)
        return nullptr;

    /* Ghidra 2842-2851: inline strcmp loop against
     * s_qunlocking__CUnlockingPackage_1434e81f8 ("qunlocking::CUnlockingPackage"). */
    const char *cursor = className;
    char lhsCh;
    char rhsCh;
    do {
        lhsCh = *cursor;
        rhsCh = s_qunlocking__CUnlockingPackage_1434e81f8[cursor - className];
        if (lhsCh != rhsCh)
            break;
        ++cursor;
    } while (rhsCh != '\0');
    if (lhsCh == rhsCh)
        return this;

    /* Ghidra 2852-2859: secondary base qutils::CSingleton<CUnlockingPackage> @+0x10. */
    if (strcmp(className, "qutils::CSingleton<CUnlockingPackage>") == 0) {
        if (this == nullptr)
            return nullptr;
        return reinterpret_cast<char *>(this) + 0x10;
    }

    // WARNING: Could not recover jumptable at 0x0001403de270. Too many branches
    // WARNING: Treating indirect jump as call
    return QObject_qt_metacast(reinterpret_cast<QObject *>(this), className);
}

/* [VA: 0x1403de280 | MOBILeditForensic.exe.c:628020 | FUN_1403de280] */
/* ============================================================================
 * Reconstructed: qunlocking::CUnlockingPackage::qtStaticMetacall —
 *                moc-generated qt_static_metacall(QObject*, Call, int, void**):
 *                khi call == 0 (InvokeMetaMethod):
 *                  - id == 0 → copy QString từ *(QString**)(args + 8) rồi gọi
 *                    FUN_140393580(self, qstr);
 *                  - id == 1 → FUN_140393560(self).
 * Original unit: CSmartSwitchBackupCracker.cpp (moc meta — không có logger)
 * ========================================================================== */
void CUnlockingPackage::qtStaticMetacall(longlong self, int call, int id,
                                         longlong args)
{
    if (call == 0) {
        if (id == 0) {
            QTypedArrayData *argStr[16];          /* Ghidra: QString local_18[16] */
            const QString *srcStr = *reinterpret_cast<const QString *const *>(
                args + 8);
            QString_copyConstruct(argStr, srcStr);
            FUN_140393580(self, reinterpret_cast<QString *>(argStr));
        }
        else if (id == 1) {
            FUN_140393560(self);
            return;
        }
    }
}

} // namespace qunlocking
