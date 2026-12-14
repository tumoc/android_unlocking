/*
 * CAndroidDeviceCracker.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\CAndroidDeviceCracker.cpp
 * Nguồn tái tạo: ../src/11_logical_backups_and_live_adb_ref.c — 5 hàm của
 *   CAndroidDeviceCracker (live-ADB / device-source password cracker):
 *   d34a0 (ctor), d3680 (release pair helper), d36d0 (complete dtor D1),
 *   d6c60 (scalar deleting dtor D0), d6cf0 ("huawei" probe) — 5 marker
 *   `[VA: ... | line | FUN_id]`; unit này KHÔNG có REA banner.
 * Subsystem: Case 1 Logical Backup — live ADB: resolve CSource từ source
 *   pair, __RTDynamicCast → qsources::CDeviceSource, probe thiết bị
 *   ("huawei" literal), release shared-pair helper.
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt được
 *   viết lại dạng C++ (RAII) nhưng giữ nguyên control flow, hằng số, literal
 *   và thứ tự vftable slot.
 *
 * Unit này không có QMessageLogger (không FUN_1400e1f80 pair trong thân hàm
 * carved) ⇒ không có literal file logger.
 * Bằng chứng layout: ../include/android_unlocking_structs.h +
 *   cpp/include/qunlocking/candroid_device_cracker.h + cpassword_cracker.h
 *   (member offsets +0x20..+0x50 + vft symbols).
 */

#include "qunlocking/candroid_device_cracker.h"

#include <stdint.h>

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT) ---- */

/* ext: MSVC CRT — operator delete thunk (d6c60 delete-if-flag). */
void thunk_FUN_140e3676c(void *block);

/* ext: QString machinery — fromAscii_helper + copy-ctor + dtor + literal ctor
 * (d34a0 948/1016/1019, d6cf0 1165/1167/1189). Mirror PhysicalCracker.cpp:
 * 55-56 (fromAscii_helper — Ghidra trả QTypedArrayData<>*, layout QString) +
 * 199-202 (QString::QString / ~QString copy-ctor/dtor). */
QString *QString_fromAscii_helper(const char *text, int size);
void QString_copyConstruct(void *dstQStr, const void *srcQStr);
void QString_destruct(void *qStr);
/* ext: QString(const char*) — Ghidra: QString::QString(dst, "literal")
 * (sret ctor từ C literal). INFERRED: tên. */
void QString_constructFromLiteral(void *dst, const char *text);

namespace qunlocking {

/* ext: Ghidra vftable symbols — d34a0/d36d0 ghi
 * qunlocking::CAndroidDeviceCracker::vftable; d36d0/d6c60 reset về
 * qunlocking::CPasswordCracker::vftable (Ghidra render class-qualified). */
extern const void *const CAndroidDeviceCracker_vftable;
extern const void *const CPasswordCracker_vftable;

/* [VA: 0x1403d34a0 | MOBILeditForensic.exe.c:620735 | FUN_1403d34a0] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidDeviceCracker::CAndroidDeviceCracker —
 *                ctor: base member init + vft := CAndroidDeviceCracker::vftable
 *                + copy source pair {obj, ctrl} (atomic _Uses++), zero device
 *                pair, m_modeFlag = 1, m_specField = spec[0], copy-construct
 *                m_deviceName (+0x50) từ spec->name (+0x08), ext
 *                FUN_140111d50 resolve source + __RTDynamicCast →
 *                qsources::CDeviceSource; thành công: ext FUN_140bd48a0
 *                extract {handle, ctrl} → move vào +0x30/+0x38, release old
 *                device ctrl + consume source ctrl + ~QString(spec->name);
 *                thất bại: throw std::string "Only device source is
 *                supported" (ext FUN_14010a2a0 + _CxxThrowException).
 * Original unit: CAndroidDeviceCracker.cpp (không có logger)
 * Ghidra thân hàm (param_1 = this; param_2 = sourcePair; param_3 = spec
 *   (undefined4*); param_4 = specExtra):
 *   927-933: base init (m_initialized@+0x08 = 0, m_reservedCounter@+0x0C = 0,
 *     m_reservedFlag@+0x14 = 0, m_stateFlag@+0x18 = 1) + vft write +
 *     source pair = 0;
 *   934-941: copy source pair — atomic _Uses++ (ctrl+0x08) khi param_2[1]≠0
 *     (LOCK/UNLOCK), rồi param_1[4]/[5] = param_2[0]/[1];
 *   942-945: device pair (+0x30/+0x38) = 0; +0x40 = 1; +0x48 = *param_3;
 *   946-948: this = (QString *)(param_3 + 2) — specName = spec+0x08;
 *     QString::QString((QString *)(param_1 + 10), this) — copy-construct
 *     m_deviceName (+0x50) từ specName (pQVar7 = alias của specName);
 *   949-951: FUN_140111d50(sourcePair, specName, spec, specExtra) →
 *     __RTDynamicCast(lVar5, 0, &qsources::CSource::RTTI_Type_Descriptor,
 *     &qsources::CDeviceSource::RTTI_Type_Descriptor, 0);
 *   952-1017: thành công — FUN_140bd48a0(deviceSource, &local_70) extract
 *     cặp temp {obj@local_70, ctrl@local_68}; zero temp pair; move vào
 *     +0x30/+0x38 (đọc old ctrl trước khi overwrite); release old device
 *     ctrl (961-978); release local_68 (979-996); release source ctrl
 *     param_2[1] (997-1015 — consume); QString::~QString(specName) (1016);
 *     return param_1 (1017);
 *   1019-1022: thất bại — QString literal ctor (local_res20) +
 *     FUN_14010a2a0(local_50 sret std::string, local_res20) +
 *     _CxxThrowException(local_50, (ThrowInfo *)&DAT_1434a1fe0).
 * INFERRED: FUN_140bd48a0 trả &outPair (Ghidra dùng return value làm pair
 *   ptr ⇒ local_68 đã zero tại 957 ⇒ release 979-996 chết tĩnh — move-idiom;
 *   giữ verbatim). release old device ctrl (961-978) cũng chết tĩnh trong
 *   ctor (+0x38 = 0 tại 943). param_4 (specExtra) : undefined8 — truyền
 *   thẳng vào FUN_140111d50 (UNKNOWN semantics). Ghidra 1017 return param_1
 *   — ctor artifact (this trong register).
 * ========================================================================== */
CAndroidDeviceCracker::CAndroidDeviceCracker(void *const *sourcePair,
                                            const int32_t *spec,
                                            uint64_t specExtra)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 927-930: CPasswordCracker base member init (verbatim — xen giữa
     * các vft write vì Ghidra merge base-ctor vào complete-object ctor;
     * precedent PhysicalCracker.cpp:315-321). */
    m_initialized = 0;                             /* +0x08 (byte) */
    m_reservedCounter = 0;                         /* +0x0C (qword) */
    m_reservedFlag = 0;                            /* +0x14 (dword) */
    m_stateFlag = 1;                                /* +0x18 (byte) */

    /* Ghidra 931: vft = qunlocking::CAndroidDeviceCracker::vftable. */
    *vftSlot = CAndroidDeviceCracker_vftable;

    /* Ghidra 932-933: source pair = 0 trước khi copy. */
    m_sourceObject = nullptr;                       /* +0x20 (param_1[4]) */
    m_sourceControl = nullptr;                      /* +0x28 (param_1[5]) */

    /* Ghidra 934-939: copy control word — atomic _Uses++ khi ctrl ≠ 0
     * (LOCK(); ++*(int*)(ctrl+8); UNLOCK()). */
    if (sourcePair[1] != nullptr)
        atomicIncUses(sourcePair[1]);

    /* Ghidra 940-941: copy cặp {object, controlBlock}. */
    m_sourceObject = sourcePair[0];                 /* param_1[4] = *param_2 */
    m_sourceControl = sourcePair[1];                 /* param_1[5] = param_2[1] */

    /* Ghidra 942-945: device pair = 0; +0x40 = 1; +0x48 = spec[0]. */
    m_deviceObject = nullptr;                       /* +0x30 (param_1[6]) */
    m_deviceControl = nullptr;                      /* +0x38 (param_1[7]) */
    m_modeFlag = 1;                                  /* +0x40 */
    m_specField = *spec;                            /* +0x48 = *param_3 */

    /* Ghidra 946-948: specName = spec+0x08 (param_3 + 2 với param_3 :
     * undefined4*); copy-construct m_deviceName (+0x50 = param_1 + 10) từ
     * specName. */
    QString *const specName =
        reinterpret_cast<QString *>(
            const_cast<char *>(reinterpret_cast<const char *>(spec)) + 0x08);
    QString *const deviceName =
        reinterpret_cast<QString *>(reinterpret_cast<char *>(this) + 0x50);
    QString_copyConstruct(deviceName, specName);

    /* Ghidra 949-951: FUN_140111d50 resolve source (ext) → __RTDynamicCast
     * sang qsources::CDeviceSource (descriptor CSource → CDeviceSource). */
    void *resolvedSource = FUN_140111d50(
        const_cast<void *>(reinterpret_cast<const void *>(sourcePair)),
        specName,
        const_cast<void *>(reinterpret_cast<const void *>(spec)), /* param_3 */
        reinterpret_cast<void *>(specExtra));        /* param_4 — UNKNOWN */
    void *deviceSource = __RTDynamicCast(
        resolvedSource, 0,
        &qsources_CSource_RttiTypeDescriptor,
        &qsources_CDeviceSource_RttiTypeDescriptor, 0);

    if (deviceSource != nullptr) {                   /* Ghidra 952 */
        /* Ghidra 953: plVar6 = FUN_140bd48a0(lVar5, &local_70) — extract
         * {handle, ctrl} pair vào cặp temp local_70 (obj) / local_68 (ctrl);
         * Ghidra dùng return value làm pair ptr (INFERRED: trả &outPair). */
        void *tempPair[2];                          /* Ghidra: local_70/local_68 */
        void **pairPtr = static_cast<void **>(
            FUN_140bd48a0(deviceSource, tempPair));

        void *tempObj = pairPtr[0];                 /* Ghidra 954: lVar5 */
        void *tempCtrl = pairPtr[1];               /* Ghidra 955: lVar4 */
        pairPtr[0] = nullptr;                        /* Ghidra 956 */
        pairPtr[1] = nullptr;                        /* Ghidra 957 */

        /* Ghidra 958-960: move vào +0x30/+0x38 (đọc old ctrl trước khi
         * overwrite). */
        m_deviceObject = tempObj;                    /* param_1[6] = lVar5 */
        void *oldDeviceCtrl = m_deviceControl;      /* Ghidra 959 */
        m_deviceControl = tempCtrl;                   /* Ghidra 960: param_1[7] */

        /* Ghidra 961-978: release old device ctrl — chết tĩnh trong ctor
         * (+0x38 = 0 tại 943); giữ verbatim (move-assign shape). */
        releaseSharedRef(oldDeviceCtrl);

        /* Ghidra 979-996: release local_68 — slot đã zero tại 957 ⇒
         * null-guard skip; giữ verbatim (move-idiom). */
        releaseSharedRef(tempPair[1]);

        /* Ghidra 997-1015: consume source pair — release control word của
         * param_2 (shared_ptr truyền by-value bị move/consume). */
        releaseSharedRef(sourcePair[1]);

        /* Ghidra 1016: QString::~QString(this) — destroy specName (spec bị
         * ctor consume — INFERRED). */
        QString_destruct(specName);
        /* Ghidra 1017: return param_1 — ctor artifact (this trong register). */
        return;
    }

    /* Ghidra 1019-1022: throw std::string "Only device source is supported"
     * — QString literal ctor (local_res20) → FUN_14010a2a0 (local_50[5] sret
     * std::string) → _CxxThrowException(&DAT_1434a1fe0). WARNING: Subroutine
     * does not return. */
    QTypedArrayData *throwMsg[8];                   /* Ghidra: QString local_res20[8] */
    QString_constructFromLiteral(throwMsg, "Only device source is supported");
    void *throwStd[5];                              /* Ghidra: undefined8 local_50[5] */
    FUN_14010a2a0(throwStd, reinterpret_cast<const QString *>(throwMsg));
    _CxxThrowException(throwStd,
                      reinterpret_cast<const ThrowInfo *>(&DAT_1434a1fe0));
}

/* [VA: 0x1403d3680 | MOBILeditForensic.exe.c:620852 | FUN_1403d3680] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidDeviceCracker::releaseSharedRefPairWord —
 *                release control word của cặp {object, controlBlock} (pair[1]).
 *                INFERRED: tên.
 * Original unit: CAndroidDeviceCracker.cpp (helper — không có logger)
 * Ghidra thân hàm (param_1 = địa chỉ pair, longlong):
 *   1035: plVar4 = *(longlong *)(param_1 + 8);       — pair[1] (ctrl word)
 *   1036-1053: if (plVar4 ≠ 0) { LOCK(); _Uses-- (ctrl+0x08); UNLOCK();
 *     old==1 → ctrl vft[0] destroy; _Weak-- (ctrl+0x0C); old==1 → ctrl vft[1]
 *     dispose; }
 * Similarity: body byte-identical với d6f20 (Miui unit — cùng shape
 *   {source pair @+0x20/+0x28}); idiom đã fold vào releaseSharedRefPair
 *   (cpassword_cracker.h:190-193 — "carved as standalone FUNs d3680/d6f20").
 * ========================================================================== */
void CAndroidDeviceCracker::releaseSharedRefPairWord(void *const *pair)
{
    releaseSharedRefPair(pair);      /* ext helper — cpassword_cracker.h */
}

/* [VA: 0x1403d36d0 | MOBILeditForensic.exe.c:620885 | FUN_1403d36d0] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidDeviceCracker::~CAndroidDeviceCracker —
 *                complete dtor (D1): vft := own vftable TRƯỚC, ~QString
 *                m_deviceName (+0x50), release device ctrl (+0x38), release
 *                source ctrl (+0x28), vft := CPasswordCracker::vftable.
 * Original unit: CAndroidDeviceCracker.cpp (complete dtor — không có logger)
 * Ghidra thân hàm:
 *   1067: *param_1 = qunlocking::CAndroidDeviceCracker::vftable;
 *   1068: QString::~QString((QString *)(param_1 + 10));   — m_deviceName @+0x50
 *   1069-1087: release param_1[7] (+0x38 device ctrl) — ctrl pattern
 *   1088-1106: release param_1[5] (+0x28 source ctrl) — ctrl pattern
 *   1107: *param_1 = qunlocking::CPasswordCracker::vftable;  — base dtor tail
 * ========================================================================== */
CAndroidDeviceCracker::~CAndroidDeviceCracker()
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 1067: vft := own vftable (statement ĐẦU hàm — complete dtor). */
    *vftSlot = CAndroidDeviceCracker_vftable;

    /* Ghidra 1068: ~QString(m_deviceName @+0x50 = param_1 + 10). */
    QString_destruct(reinterpret_cast<char *>(this) + 0x50);

    /* Ghidra 1069-1087: release device control word (+0x38 = param_1[7]). */
    releaseSharedRef(m_deviceControl);

    /* Ghidra 1088-1106: release source control word (+0x28 = param_1[5]). */
    releaseSharedRef(m_sourceControl);

    /* Ghidra 1107: base dtor tail — vft reset. */
    *vftSlot = CPasswordCracker_vftable;
}

/* [VA: 0x1403d6c60 | MOBILeditForensic.exe.c:623146 | FUN_1403d6c60] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidDeviceCracker::scalarDeletingDtor —
 *                scalar deleting dtor (D0): release source ctrl (+0x28),
 *                vft := CPasswordCracker::vftable, delete-if-flag.
 * Original unit: CAndroidDeviceCracker.cpp (dtor thunk — không có logger)
 * Ghidra thân hàm (param_2 : ulonglong — chỉ bit 0 được test):
 *   1121-1139: release param_1[5] (+0x28 source ctrl) — ctrl pattern
 *   1140: *param_1 = qunlocking::CPasswordCracker::vftable;
 *   1141-1143: if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1);
 *   1144: return param_1;  — render artifact của scalar-deleting-dtor thunk
 *     (this trả về trong register); header decl void.
 * Similarity/UNKNOWN: body là strict subset của d36d0 (D1) — QString@+0x50 và
 *   device-pair@+0x38 releases chỉ có trong D1; d6c60 byte-identical với
 *   ddff0 (CSmartSwitchBackupCracker D0 — sibling class cùng shape
 *   {source pair @+0x20/+0x28}). Vft slot index UNKNOWN (cpassword_cracker.h
 *   label vft [0]).
 * ========================================================================== */
void CAndroidDeviceCracker::scalarDeletingDtor(uint flags)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 1121-1139: release source control word (+0x28 = param_1[5]). */
    releaseSharedRef(m_sourceControl);

    /* Ghidra 1140: base dtor tail — vft reset. */
    *vftSlot = CPasswordCracker_vftable;

    /* Ghidra 1141-1143: delete-if-flag (ext operator delete thunk). */
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(this);
}

/* [VA: 0x1403d6cf0 | MOBILeditForensic.exe.c:623183 | FUN_1403d6cf0] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidDeviceCracker::huaweiDeviceProbe — probe
 *                thiết bị "huawei": ext FUN_140111d50(this+0x20, candidate,
 *                a3, a4) → literal "huawei" (fromAscii_helper, 6) → copy
 *                QString → mode flag {2} → ext FUN_14039b480 build query
 *                params → ext FUN_140bba4b0 device query → vft slot +0xA8
 *                call → release temp ctrl → ~QString → return 0.
 * Original unit: CAndroidDeviceCracker.cpp (không có logger)
 * Ghidra thân hàm (param_1 = this : longlong; param_2 = candidate;
 *   param_3/param_4 = a3/a4):
 *   1164: lVar4 = FUN_140111d50((longlong *)(param_1 + 0x20), param_2,
 *     param_3, param_4);
 *   1165: local_res8 = QString::fromAscii_helper("huawei", 6);
 *   1166: local_28[0] = 2;                         — mode flag block
 *   1167: QString::QString(local_20, (QString *)&local_res8);
 *   1168: pQVar5 = FUN_14039b480(local_38, param_2, local_28);
 *   1169: puVar6 = FUN_140bba4b0(lVar4, &local_18, 0x10, pQVar5);
 *   1170: (**(code **)(*(longlong *)*puVar6 + 0xa8))();   — vft slot +0xA8
 *   1171-1188: release local_10 (ctrl pattern)
 *   1189: QString::~QString((QString *)&local_res8);
 *   1190: return 0;
 * INFERRED: tên huaweiDeviceProbe từ literal "huawei" (header decl). Vft slot
 *   index 21 (+0xA8) UNKNOWN. local_10 không bị ghi trong thân carved —
 *   INFERRED: vft slot call (@1170, args trong register) ghi local_10.
 *   Mirror CSmartSwitchBackupCracker "smartswitch" probe (de050).
 * ========================================================================== */
uint64_t CAndroidDeviceCracker::huaweiDeviceProbe(QString *password,
                                                  uint64_t a3,
                                                  uint64_t a4)
{
    /* Ghidra 1164: FUN_140111d50(this+0x20 = &m_sourceObject, candidate,
     * a3, a4) — resolve source qua pair đã lưu. */
    void *resolvedSource = FUN_140111d50(
        static_cast<void *>(&m_sourceObject),
        password,
        reinterpret_cast<void *>(a3),
        reinterpret_cast<void *>(a4));

    /* Ghidra 1165: local_res8 = QString::fromAscii_helper("huawei", 6) —
     * literal verbatim; Ghidra type QTypedArrayData<>* (layout QString —
     * precedent d2130). */
    QTypedArrayData *localRes8 = QString_fromAscii_helper("huawei", 6);

    /* Ghidra 1166-1167: mode flag block local_28[0] = 2 (chỉ [0] được ghi —
     * [1] uninitialized, giữ verbatim); copy-construct local_20 từ slot
     * helper result (Ghidra cast (QString*)&local_res8 — truyền address của
     * slot; artifact). */
    int32_t local28[2];                           /* Ghidra: int local_28[2] */
    local28[0] = 2;
    QTypedArrayData *local20[8];                    /* Ghidra: QString local_20[8] */
    QString_copyConstruct(local20, &localRes8);

    /* Ghidra 1168: FUN_14039b480(local_38, candidate, modeFlags) — build
     * query params (local_38 = QString[16] buffer out; trả params block). */
    QTypedArrayData *local38[16];                   /* Ghidra: QString local_38[16] */
    void *params = FUN_14039b480(local38, password, local28);

    /* Ghidra 1169: FUN_140bba4b0(handle, &local_18, 0x10, params) — device
     * query wrapper; trả query result. */
    undefined8 local18;                           /* Ghidra: undefined8 local_18 */
    void *queryResult = FUN_140bba4b0(resolvedSource, &local18, 0x10, params);

    /* Ghidra 1170: (**(code **)(*(longlong *)*puVar6 + 0xa8))() — vft slot
     * +0xA8 (index 21) qua inner = *puVar6 (object) → vft = *inner; args
     * trong register (Ghidra không render). */
    void *inner = *reinterpret_cast<void **>(queryResult);
    void **innerVft = *reinterpret_cast<void ***>(inner);
    void (*slotA8)(void) =
        reinterpret_cast<void (*)(void)>(innerVft[21]);   /* vft + 0xA8 */
    slotA8();

    /* Ghidra 1171-1188: release local_10 (ctrl pattern) — local_10 không bị
     * ghi trong thân carved; INFERRED vft slot call ghi qua register. */
    undefined8 local10;                           /* Ghidra: undefined8 local_10 */
    releaseSharedRef(reinterpret_cast<void *>(local10));

    /* Ghidra 1189: ~QString(&local_res8) — destroy helper result. */
    QString_destruct(&localRes8);

    /* Ghidra 1190: return 0. */
    return 0;
}

} // namespace qunlocking
