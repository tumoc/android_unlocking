/*
 * MiuiAppLockCracker.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\MiuiAppLockCracker.cpp
 * Nguồn tái tạo: ../src/11_logical_backups_and_live_adb_ref.c — 31 hàm của
 *   CMiuiPasswordCracker (Xiaomi MIUI AppLock password/pattern cracker):
 *   30 hàm mang marker `[VA: ... | line | FUN_id]` + 1 hàm REA-symbol
 *   (FUN_1403d7490 = CMiuiPasswordCracker::loadAccessControlKeys —
 *    structs.h §7, alias CMiuiPasswordCracker_loadAccessControlKeys,
 *    ev_bbb2b5fefe4f1bc5efa807b5230a4e615be055b86657a120ae71b6f40455615f).
 * Subsystem: Case 1 Logical Backup — Xiaomi MIUI AppLock: đếm/kiểm tra
 *   /data/system/access_control_password_type.key + access_control.key
 *   (SHA-1 20B vs hex 72B), salt đọc từ SQL locksettings
 *   (lockscreen.password_salt), GPU OpenCL (miuiAppLock.cl/utils.cl/sha.cl)
 *   + CPU verifier (pattern: byte-0x31; else: append salt + hash + memcmp).
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt
 *   được viết lại dạng C++ (RAII) nhưng giữ nguyên control flow, hằng số,
 *   literal và thứ tự vftable slot.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
 * ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1).
 * Bằng chứng layout: ../include/android_unlocking_structs.h §6/§7 +
 *   cpp/include/qunlocking/miui_password_cracker.h + cpassword_cracker.h
 *   (member offsets +0x0C/+0x10/+0x28..+0x40 + vft slot map).
 */

#include "qunlocking/miui_password_cracker.h"

#include <stdint.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT / OpenCL) ---- */

/* ext: MSVC CRT — operator delete thunk (d6f90/d6fc0/d70b0/d70c0 + giải
 * phóng heap MsvcStdString trong d86d0/d8820). */
void thunk_FUN_140e3676c(void *block);

/* ext: MSVC CRT — operator new (d80c0 cấp phát control block 0x48; d86d0
 * cấp phát buffer string). */
void *FUN_140e361a4(size_t size);

/* ext: MSVC CRT — noreturn assert (d86d0 big-alloc null guard). */
void _invalid_parameter_noinfo_noreturn(void);

/* ext: MSVC STL — vector destructor iterator (d7270 destroy 3 QString). */
void _eh_vector_destructor_iterator_(void *vec, size_t elemSize,
                                    size_t elemCount,
                                    void (*elemDtor)(long long));

/* ext: QList machinery (Qt5 QListData — d7270 dựng list 3 file .cl;
 * mirror AndroidBackupCracker.cpp:51-60). */
void QListData_realloc(QListData *list, int minimumSize);
                                       /* ext: QListData::realloc (Ghidra
                                        * render class-qualified) */
void FUN_1401108f0(QListData *list, int minimumSize);
                                       /* ext: QList grow — nhánh else của
                                        * capacity check trong d7270 */
void FUN_14010cec0(QListData *list, void *elemSlot);
                                       /* ext: QList append 1 phần tử */

/* ext: QString machinery — fromAscii_helper + copy-ctor + dtor +
 * destructor symbol `~QString_exref` (elem-dtor cho
 * _eh_vector_destructor_iterator_). Mirror PhysicalCracker.cpp:55-60 +
 * 199-202. */
QString *QString_fromAscii_helper(const char *text, int size);
extern void (*const QString_destructor_exref)(long long);
void QString_destruct(void *qStr);
void QString_copyConstruct(void *dstQStr, const void *srcQStr);

/* ext: QListData::at (d7180 — Ghidra render class-qualified). Mirror
 * PhysicalCracker.cpp:194-195. */
void **QListData_at(QListData *list, int i);

/* ext: QString::toLongLong (d7180) — Ghidra: QString::toLongLong(str, ok,
 * 10). INFERRED: chữ ký. */
int64_t QString_toLongLong(const QString *qStr, bool *ok, int base);

/* ext: QVariant::toString (d7180) — Ghidra: this = (QString *)
 * QVariant::toString(*ppvVar1); INFERRED: sret QString vào slot out
 * (local_res10), trả về cùng con trỏ. */
QString *QVariant_toString(const void *qVariantValue, QString *out);

/* ext: QByteArray::number (d7180) — Ghidra: pQVar3 = (QByteArray *)
 * QByteArray::number((__int64)local_res8, (int)_Var2); INFERRED: sret =
 * local_res8, value = _Var2 (Ghidra cast qua int; base implicit 10). */
QByteArray *QByteArray_number(QByteArray *out, int value);

/* ext: QByteArray::operator= (d7180/d7490) — Ghidra: QByteArray::operator=(dst,
 * src). INFERRED: chữ ký. */
void QByteArray_operatorAssign(QByteArray *dst, const QByteArray *src);

/* ext: QByteArray / QString / QDateTime / QListData / QCryptographicHash
 * helpers dùng trong d7490 / d7d70 / d80c0 / d8520 (Qt5 opaque stand-ins). */
void QByteArray_copyConstruct(void *dst, const void *src);
void QByteArray_destruct(void *ba);
void QByteArray_chop(QByteArray *ba, int n);
QByteArray *QByteArray_fromHex(const QByteArray *hexEncoded, QByteArray *out);
void QByteArray_append(QByteArray *dst, const QByteArray *src);
char *QByteArray_data(QByteArray *ba);
const char *QByteArray_constData(const QByteArray *ba);
char *QByteArray_begin(QByteArray *ba);
char *QByteArray_end(QByteArray *ba);
int QByteArray_size(const QByteArray *ba);
QString *QString_fromUtf8_ba(const QByteArray *utf8Bytes, QString *out);
QString *QString_toLower(const QString *src, QString *out);
bool QString_equalsLiteral(const QString *lhs, const char *rhs);
void QString_toUtf8(QString *str, QByteArray *out);
void QDateTime_destruct(void *dt);
void **QListData_begin(QListData *list);
void **QListData_end(QListData *list);
void *FUN_1403cd1c0(void *mapData, void *key);

/* ext: qdrvman::CByteArrayOutputStream::vftable (d7490 1727/1823). */
extern const void *const qdrvman_CByteArrayOutputStream_vftable;

/* ext: MsvcStdString append/resize n byte fill ch — defined in
 * AndroidBackupCracker.cpp (file scope, d2fd0); used by d8820. */
void FUN_1403d2fd0(MsvcStdString *str, uint64_t n, char ch);

/* ext: join 5 {data,size} spans — global decl cho d8820 (ngoài qunlocking). */
uint64_t FUN_1405db0c0(int count, const void *d3, uint64_t n3,
                       const void *d4, uint64_t n4, void *outData,
                       uint64_t outSize, const void *d5, uint64_t n5,
                       const void *d6, uint64_t n6, const void *d7,
                       uint64_t n7);
void FUN_1400e7ad0(void);
void FUN_1400eab20(void);

/* ext: .rdata literal PTR_143021428 (d8060 else-branch:
 * FUN_1402a5460(param_2, &PTR_143021428)) — byte object; mirror
 * PhysicalCracker.cpp:206. */
extern const char PTR_143021428;

/* ext: RTTI TypeDescriptor objects của <lambda_1>/<lambda_2> trong getSalt
 * (Ghidra backtick symbol `private:_bool___cdecl_qunlocking::
 * CMiuiPasswordCracker::getSalt(void)___ptr64'::__l3::<lambda_N>::
 * RTTI_Type_Descriptor` — d7250/d7260 trả &label). Mirror
 * candroid_device_cracker.h:52-53 + CFileBased.cpp:104. */
extern const TypeDescriptor getSaltLambda1RttiTypeDescriptor;
extern const TypeDescriptor getSaltLambda2RttiTypeDescriptor;

/* ext: FUN_140411ae0 — mở query machinery (d7350). Ghidra call-site:
 * puVar3 = FUN_140411ae0(param_1, &local_res10, &local_a8, param_4); ⇒ trả
 * undefined8*. Header miui_password_cracker.h khai báo bản void trong
 * qunlocking scope — đồng tồn tại theo scope (precedent
 * FUN_1405db0c0 / thunk_FUN_140e3676c); d7350 gọi qua `::` qualification. */
undefined8 *FUN_140411ae0(longlong *self, undefined8 **out,
                         void *pairCopy, uint64_t extra);

namespace qunlocking {

/* ext: Ghidra vftable symbols — d6dd0 ghi qunlocking::CGpuPasswordCracker::
 * vftable rồi qunlocking::CMiuiPasswordCracker::vftable; d6fc0 reset về
 * qunlocking::CPasswordCracker::vftable (Ghidra render class-qualified). */
extern const void *const CGpuPasswordCracker_vftable;
extern const void *const CMiuiPasswordCracker_vftable;
extern const void *const CPasswordCracker_vftable;

namespace {

/* Ghidra (dtor d6fc0; cùng idiom PhysicalCracker.cpp releaseMapDataRef —
 * copy từ AndroidBackupCracker.cpp:207-217): nhả map d-pointer @+0x20:
 *   ref = *(int32_t*)d;
 *   if (ref != 0) { if (ref == -1) → shared-null, skip free;
 *                   old = ref--; if (old != 1) skip free; }
 *   freeGpuContextMap(d);
 */
void releaseMapDataRef(void *mapData)
{
    int *ref = reinterpret_cast<int *>(mapData);
    if (*ref != 0) {
        if (*ref == -1)                 /* shared_null_exref sentinel */
            return;
        if (atomicDecAndTestOld(mapData, 0x00) != 1)
            return;
    }
    freeGpuContextMap(reinterpret_cast<QMapDataBase *>(mapData));
}

} // namespace

/* [VA: 0x1403d6dd0 | MOBILeditForensic.exe.c:623230 | FUN_1403d6dd0] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::CMiuiPasswordCracker —
 *                ctor: m_initialized@+0x08 = 0, vft := CGpuPasswordCracker::
 *                vftable, qword@+0x0C = 0 / int@+0x14 = 0 / byte@+0x18 = 1
 *                (base member init), m_gpuCtxMapData@+0x20 = shared_null_exref,
 *                vft := CMiuiPasswordCracker::vftable, source pair = 0 →
 *                copy pair {obj@+0x28, ctrl@+0x30} từ param_2 (atomic
 *                _Uses++), default-construct m_key@+0x38 / m_salt@+0x40,
 *                consume (release) source ctrl param_2[1].
 * Original unit: MiuiAppLockCracker.cpp (ctor — không có logger)
 * Ghidra thân hàm (param_1 = this : undefined8*; param_2 = sourcePair):
 *   1203: *(undefined1 *)(param_1 + 1) = 0;             — m_initialized@+0x08
 *   1204: *param_1 = qunlocking::CGpuPasswordCracker::vftable;
 *   1205-1207: qword@+0x0C = 0, int@+0x14 = 0, byte@+0x18 = 1;
 *   1208: param_1[4] = shared_null_exref;               — m_gpuCtxMapData@+0x20
 *   1209: *param_1 = qunlocking::CMiuiPasswordCracker::vftable;
 *   1210-1211: param_1[5]/[6] = 0;                      — source pair @+0x28/+0x30
 *   1212-1217: if (param_2[1] ≠ 0) { LOCK(); ++*(int*)(ctrl+8); UNLOCK(); }
 *   1218-1219: param_1[5] = *param_2; param_1[6] = param_2[1];
 *   1220-1221: QByteArray::QByteArray(param_1 + 7) / (param_1 + 8);
 *   1222-1239: release param_2[1] — ctrl pattern (_Uses--; old==1 → ctrl
 *     vft[0] destroy; _Weak--; old==1 → ctrl vft[1] dispose);
 *   1240/1242: return param_1 — ctor artifact (this trong register).
 * Similarity: base-init + copy-pair + consume idiom ≡ d34a0
 *   (CAndroidDeviceCracker ctor — CAndroidDeviceCracker.cpp:98-202).
 * ========================================================================== */
CMiuiPasswordCracker::CMiuiPasswordCracker(void *const *sourcePair)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 1203: m_initialized@+0x08 (byte) = 0. */
    m_initialized = 0;

    /* Ghidra 1204: vft = qunlocking::CGpuPasswordCracker::vftable — base
     * ctor write (Ghidra merge base-ctor vào complete-object ctor;
     * precedent d34a0 927-933). */
    *vftSlot = CGpuPasswordCracker_vftable;

    /* Ghidra 1205-1207: base member init — m_reservedCounter@+0x0C (qword),
     * m_reservedFlag@+0x14 (dword), m_stateFlag@+0x18 (byte = 1). */
    m_reservedCounter = 0;
    m_reservedFlag = 0;
    m_stateFlag = 1;

    /* Ghidra 1208: m_gpuCtxMapData@+0x20 = shared_null_exref (sentinel
     * ref = -1 → release idiom skip free; cpassword_cracker.h:114-127). */
    m_gpuCtxMapData = shared_null_exref;

    /* Ghidra 1209: vft = qunlocking::CMiuiPasswordCracker::vftable. */
    *vftSlot = CMiuiPasswordCracker_vftable;

    /* Ghidra 1210-1211: source pair (+0x28/+0x30) = 0 trước khi copy. */
    m_sourceObject = nullptr;
    m_sourceControl = nullptr;

    /* Ghidra 1212-1217: copy control word — atomic _Uses++ khi ctrl ≠ 0
     * (LOCK(); ++*(int*)(ctrl+8); UNLOCK()). */
    if (sourcePair[1] != nullptr)
        atomicIncUses(sourcePair[1]);

    /* Ghidra 1218-1219: copy cặp {object, controlBlock}. */
    m_sourceObject = sourcePair[0];                 /* param_1[5] = *param_2 */
    m_sourceControl = sourcePair[1];                /* param_1[6] = param_2[1] */

    /* Ghidra 1220-1221: default-construct m_key@+0x38 / m_salt@+0x40
     * (class-qualified ctor call — precedent CryptContext.cpp:1420). */
    QByteArray::QByteArray(reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(this) + 0x38));    /* param_1 + 7 */
    QByteArray::QByteArray(reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(this) + 0x40));    /* param_1 + 8 */

    /* Ghidra 1222-1239: consume source ctrl — release param_2[1] (ctrl
     * pattern: _Uses--/vft[0]/_Weak--/vft[1]). */
    releaseSharedRef(sourcePair[1]);

    /* Ghidra 1240/1242: return param_1 — ctor artifact (this trong register). */
}

/* [VA: 0x1403d6ec0 | MOBILeditForensic.exe.c:623283 | FUN_1403d6ec0] */
/* ============================================================================
 * Reconstructed: resetSpanSlotThunk — INFERRED: thunk reset slot @+0x38:
 *                đọc con trỏ slot, gọi vft slot +0x20 (index 4) với
 *                (slot, slot != self), rồi null slot. Owner/slot semantics
 *                UNKNOWN (không thấy caller trong tập carved).
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : longlong*):
 *   1251: plVar1 = (longlong *)param_1[7];              — slot @+0x38
 *   1252-1255: if (plVar1 ≠ 0) { (**(code **)(*plVar1 + 0x20))(plVar1,
 *     plVar1 != param_1); param_1[7] = 0; }
 * Similarity: body byte-identical với d6ef0 (khác duy nhất FUN id).
 * ========================================================================== */
void resetSpanSlotThunk(longlong *self)
{
    longlong *slotValue = reinterpret_cast<longlong *>(self[7]); /* +0x38 (param_1[7]) */
    if (slotValue != nullptr) {
        /* Ghidra 1253: (**(code **)(*plVar1 + 0x20))(plVar1, plVar1 !=
         * param_1) — vft slot +0x20 (index 4). INFERRED: semantics UNKNOWN;
         * idiom mirror callVftSlot2WithFlag (cpassword_cracker.h:204-211). */
        void *vft = *reinterpret_cast<void **>(slotValue);   /* +0x00 */
        void (**slot4)(void *, int) =
            reinterpret_cast<void (**)(void *, int)>(
                reinterpret_cast<char *>(vft) + 0x20);
        (*slot4)(slotValue, slotValue != self);
        /* Ghidra 1254: param_1[7] = 0. */
        self[7] = 0;
    }
}

/* [VA: 0x1403d6ef0 | MOBILeditForensic.exe.c:623298 | FUN_1403d6ef0] */
/* ============================================================================
 * Reconstructed: resetSpanSlotThunkAlt — carve song song của d6ec0
 *                (resetSpanSlotThunk): body byte-identical, khác FUN id.
 *                INFERRED: tên + semantics — xem d6ec0 bên trên.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : longlong*):
 *   1265: plVar1 = (longlong *)param_1[7];              — slot @+0x38
 *   1266-1269: if (plVar1 ≠ 0) { (**(code **)(*plVar1 + 0x20))(plVar1,
 *     plVar1 != param_1); param_1[7] = 0; }
 * ========================================================================== */
void resetSpanSlotThunkAlt(longlong *self)
{
    longlong *slotValue = reinterpret_cast<longlong *>(self[7]); /* +0x38 (param_1[7]) */
    if (slotValue != nullptr) {
        /* Ghidra 1267: vft slot +0x20 (index 4) — idiom như d6ec0. */
        void *vft = *reinterpret_cast<void **>(slotValue);   /* +0x00 */
        void (**slot4)(void *, int) =
            reinterpret_cast<void (**)(void *, int)>(
                reinterpret_cast<char *>(vft) + 0x20);
        (*slot4)(slotValue, slotValue != self);
        self[7] = 0;
    }
}

/* [VA: 0x1403d6f20 | MOBILeditForensic.exe.c:623313 | FUN_1403d6f20] */
/* ============================================================================
 * Reconstructed: releaseSharedRefPairWord — release control word của cặp
 *                {object, controlBlock} nhận theo địa chỉ (pair[1]).
 *                ≡ d3680 (CAndroidDeviceCracker::releaseSharedRefPairWord —
 *                CAndroidDeviceCracker.cpp:219-222; body byte-identical).
 *                Miui header không có decl ⇒ free function trong
 *                qunlocking. INFERRED: tên.
 * Original unit: MiuiAppLockCracker.cpp (helper — không có logger)
 * Ghidra thân hàm (param_1 = địa chỉ pair, longlong):
 *   1283: plVar4 = *(longlong *)(param_1 + 8);          — pair[1] (ctrl word)
 *   1284-1301: if (plVar4 ≠ 0) { LOCK(); _Uses-- (ctrl+0x08); UNLOCK();
 *     old==1 → ctrl vft[0] destroy; _Weak-- (ctrl+0x0C); old==1 → ctrl
 *     vft[1] dispose; }
 * ========================================================================== */
void releaseSharedRefPairWord(void *const *pair)
{
    releaseSharedRef(reinterpret_cast<void *>(pair[1]));   /* ext helper */
}

/* [VA: 0x1403d6f90 | MOBILeditForensic.exe.c:623346 | FUN_1403d6f90] */
/* ============================================================================
 * Reconstructed: miuiRefCountObjDeletingDtorThunk — INFERRED: scalar-deleting-
 *                dtor thunk cho control block std::_Ref_count_obj2<>: reset
 *                vft về _Ref_count_obj2::vftable rồi operator delete nếu
 *                bit0 flag. Tên tiền tố `miui` tránh ODR với
 *                refCountObjDeletingDtorThunk (PhysicalCracker.cpp:435 —
 *                carve song song của cùng idiom d8b40).
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : undefined8*; param_2 : ulonglong — chỉ bit0
 *   được test):
 *   1309: *param_1 = std::_Ref_count_obj2<>::vftable;
 *   1310-1312: if ((param_2 & 1) ≠ 0) thunk_FUN_140e3676c(param_1);
 *   1313: return param_1;
 * ========================================================================== */
undefined8 *miuiRefCountObjDeletingDtorThunk(undefined8 *block, ulonglong flags)
{
    *reinterpret_cast<const void **>(block) = std__Ref_count_obj2_vftable;
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(block);                   /* ext: operator delete */
    return block;
}

/* [VA: 0x1403d6fc0 | MOBILeditForensic.exe.c:623358 | FUN_1403d6fc0] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::scalarDeletingDtor —
 *                scalar deleting dtor (D0): ~m_salt@+0x40, ~m_key@+0x38,
 *                release source ctrl@+0x30, release map@+0x20 (atomic-ref
 *                idiom + freeGpuContextMap), vft := CPasswordCracker::
 *                vftable, delete-if-flag.
 * Original unit: MiuiAppLockCracker.cpp (dtor thunk — không có logger)
 * Ghidra thân hàm (param_1 = this : undefined8*; param_2 : uint — chỉ bit0
 *   được test):
 *   1326: QByteArray::~QByteArray((QByteArray *)(param_1 + 8));   — ~m_salt
 *   1327: QByteArray::~QByteArray((QByteArray *)(param_1 + 7));   — ~m_key
 *   1328-1346: release param_1[6] (+0x30 source ctrl) — ctrl pattern
 *   1347-1356: release map d-pointer @+0x20 (ref idiom + FUN_1403d20c0)
 *   1358: *param_1 = qunlocking::CPasswordCracker::vftable;
 *   1359-1361: if ((param_2 & 1) ≠ 0) thunk_FUN_140e3676c(param_1);
 *   1362: return param_1 — render artifact của scalar-deleting-dtor thunk;
 *     header decl void (precedent d6c60 — CAndroidDeviceCracker.cpp:266-269).
 * Similarity: map-release idiom = releaseMapDataRef (copy
 *   AndroidBackupCracker.cpp:207-217 — d6fc0 được cpassword_cracker.h:165
 *   liệt kê trong release family "d34a0, d36d0, d6fc0, ddf00").
 * ========================================================================== */
void CMiuiPasswordCracker::scalarDeletingDtor(uint flags)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 1326: ~m_salt@+0x40 (param_1 + 8) — class-qualified dtor call
     * (precedent CryptContext.cpp:441-443). */
    reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(this) + 0x40)->~QByteArray();

    /* Ghidra 1327: ~m_key@+0x38 (param_1 + 7). */
    reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(this) + 0x38)->~QByteArray();

    /* Ghidra 1328-1346: release source control word (+0x30 = param_1[6]). */
    releaseSharedRef(m_sourceControl);

    /* Ghidra 1347-1356: release map d-pointer @+0x20 (ref@map+0x00;
     * -1 = shared-null sentinel → skip free). */
    releaseMapDataRef(m_gpuCtxMapData);

    /* Ghidra 1358: base dtor tail — vft reset. */
    *vftSlot = CPasswordCracker_vftable;

    /* Ghidra 1359-1361: delete-if-flag (ext operator delete thunk). */
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(this);
}

/* [VA: 0x1403d7080 | MOBILeditForensic.exe.c:623408 | FUN_1403d7080] */
/* ============================================================================
 * Reconstructed: emptyFuncImplVftThunk — INFERRED: ctor thunk cho
 *                std::_Func_impl_no_alloc<> KHÔNG capture: chỉ reset vft về
 *                _Func_impl_no_alloc::vftable. param_1 (undefined8) không
 *                được đọc — register noise (Ghidra).
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_2 : undefined8* — destination block):
 *   1369: *param_2 = std::_Func_impl_no_alloc<>::vftable;
 *   1370: return param_2;
 * Similarity: ≡ d7220 (khác duy nhất FUN id).
 * ========================================================================== */
undefined8 *emptyFuncImplVftThunk(undefined8 reservedNoise, undefined8 *implBlock)
{
    implBlock[0] = reinterpret_cast<ulonglong>(std__Func_impl_no_alloc_vftable);
    return implBlock;
}

/* [VA: 0x1403d7090 | MOBILeditForensic.exe.c:623417 | FUN_1403d7090] */
/* ============================================================================
 * Reconstructed: capturedFuncImplVftThunk — INFERRED: ctor thunk cho
 *                std::_Func_impl_no_alloc<> CÓ capture: reset vft + copy
 *                word capture tại (param_1 + 8) vào implBlock[1].
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : longlong — capture block address;
 *   param_2 : undefined8* — destination block):
 *   1377: *param_2 = std::_Func_impl_no_alloc<>::vftable;
 *   1378: param_2[1] = *(undefined8 *)(param_1 + 8);
 *   1379: return param_2;
 * Similarity: ≡ d7230 (khác duy nhất FUN id).
 * ========================================================================== */
undefined8 *capturedFuncImplVftThunk(longlong captureBlock,
                                     undefined8 *implBlock)
{
    implBlock[0] = reinterpret_cast<ulonglong>(std__Func_impl_no_alloc_vftable);
    implBlock[1] = static_cast<ulonglong>(
        reinterpret_cast<longlong *>(captureBlock)[1]);   /* param_1 + 8 */
    return implBlock;
}

/* [VA: 0x1403d70b0 | MOBILeditForensic.exe.c:623427 | FUN_1403d70b0] */
/* ============================================================================
 * Reconstructed: funcImplDeleteThunk — INFERRED: deleting thunk cho
 *                std::_Func_impl_no_alloc block: operator delete nếu flag
 *                byte param_2 ≠ 0.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : void*; param_2 : char):
 *   1386-1390: if (param_2 ≠ '\0') thunk_FUN_140e3676c(param_1); return;
 * Similarity: ≡ d70c0 (khác duy nhất FUN id).
 * ========================================================================== */
void funcImplDeleteThunk(void *block, char deletingFlag)
{
    if (deletingFlag != '\0')
        thunk_FUN_140e3676c(block);                   /* ext: operator delete */
}

/* [VA: 0x1403d70c0 | MOBILeditForensic.exe.c:623439 | FUN_1403d70c0] */
/* ============================================================================
 * Reconstructed: funcImplDeleteThunkB — carve song song của d70b0
 *                (funcImplDeleteThunk): body byte-identical, khác FUN id.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : void*; param_2 : char):
 *   1397-1401: if (param_2 ≠ '\0') thunk_FUN_140e3676c(param_1); return;
 * ========================================================================== */
void funcImplDeleteThunkB(void *block, char deletingFlag)
{
    if (deletingFlag != '\0')
        thunk_FUN_140e3676c(block);                   /* ext: operator delete */
}

/* [VA: 0x1403d70d0 | MOBILeditForensic.exe.c:623451 | FUN_1403d70d0] */
/* ============================================================================
 * Reconstructed: miuiSlot2DeletingDtorThunk — INFERRED: deleting-dtor thunk
 *                gọi vft slot [2] (+0x10) với flag 1; owner block UNKNOWN
 *                (≡ d2000 AndroidBackupCracker.cpp:285-290 —
 *                slot2DeletingDtorThunk; helper callVftSlot2WithFlag —
 *                cpassword_cracker.h:204-211. Tên tiền tố `miui` tránh
 *                trùng symbol qunlocking::slot2DeletingDtorThunk của
 *                Backup TU).
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : longlong*):
 *   1408: if (param_1 ≠ (longlong *)0x0) {
 *   1409-1410: WARNING: Could not recover jumptable at 0x0001403d70dd.
 *     Too many branches / Treating indirect jump as call
 *   1411: (**(code **)(*param_1 + 0x10))(param_1,1); } return;
 * ========================================================================== */
void miuiSlot2DeletingDtorThunk(longlong *block)
{
    // WARNING: Could not recover jumptable at 0x0001403d70dd. Too many branches
    // WARNING: Treating indirect jump as call
    callVftSlot2WithFlag(block);      /* ext helper — cpassword_cracker.h */
}

/* [VA: 0x1403d70f0 | MOBILeditForensic.exe.c:623465 | FUN_1403d70f0] */
/* ============================================================================
 * Reconstructed: miuiGpuCtxBlockDestroy — INFERRED: destroy object của
 *                control block 0x48 std::_Ref_count_obj2<CMiuiGpuCtx> cấp
 *                phát bởi d80c0: 6 slot cl_mem @block+0x18..+0x40
 *                (descending) + cl_command_queue @block+0x10. param_1 =
 *                control block (object CMiuiGpuCtx tại +0x10) — offsets
 *                BLOCK-relative (mirror d2020 releaseBackupGpuContextResources
 *                — AndroidBackupCracker.cpp:308-335).
 * Original unit: MiuiAppLockCracker.cpp (cleanup helper — không có logger)
 * Ghidra thân hàm (param_1 : longlong — control block address):
 *   6× `if (*(longlong *)(param_1 + off) != 0) clReleaseMemObject()`
 *     (off = 0x40,0x38,0x30,0x28,0x20,0x18 giảm dần) rồi
 *   `if (*(longlong *)(param_1 + 0x10) != 0) { clReleaseCommandQueue();
 *     return; }`. Ghidra drop tham số các lời call clRelease* — tái tạo
 *   theo slot tương ứng (precedent d2020/d8c50).
 * Layout: memSlot[5] = key buffer (block+0x40), memSlot[4] = salt buffer
 *   (block+0x38) — writer d80c0; memSlot[0..3] + commandQueue UNKNOWN
 *   writer (mirror d2020 comment).
 * ========================================================================== */
void miuiGpuCtxBlockDestroy(void *ctrlBlock)
{
    CMiuiGpuCtx *ctx = reinterpret_cast<CMiuiGpuCtx *>(
        reinterpret_cast<char *>(ctrlBlock) + 0x10);

    if (ctx->memSlot[5] != nullptr)        /* block+0x40 — key buffer (d80c0) */
        clReleaseMemObject(ctx->memSlot[5]);
    if (ctx->memSlot[4] != nullptr)        /* block+0x38 — salt buffer (d80c0) */
        clReleaseMemObject(ctx->memSlot[4]);
    if (ctx->memSlot[3] != nullptr)        /* block+0x30 — UNKNOWN writer */
        clReleaseMemObject(ctx->memSlot[3]);
    if (ctx->memSlot[2] != nullptr)        /* block+0x28 — UNKNOWN writer */
        clReleaseMemObject(ctx->memSlot[2]);
    if (ctx->memSlot[1] != nullptr)        /* block+0x20 — UNKNOWN writer */
        clReleaseMemObject(ctx->memSlot[1]);
    if (ctx->memSlot[0] != nullptr)        /* block+0x18 — UNKNOWN writer */
        clReleaseMemObject(ctx->memSlot[0]);
    if (ctx->commandQueue != nullptr)     /* block+0x10 — UNKNOWN writer */
        clReleaseCommandQueue(ctx->commandQueue);
}

/* [VA: 0x1403d7170 | MOBILeditForensic.exe.c:623495 | FUN_1403d7170] */
/* ============================================================================
 * Reconstructed: miuiNoOpStub — INFERRED: thunk rỗng (không có nội dung).
 *                Owner/caller UNKNOWN — không có call-site trong tập carved.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm:
 *   1447-1451: void FUN_1403d7170(void) { return; }  — body rỗng.
 * ========================================================================== */
void miuiNoOpStub(void)
{
    /* Ghidra 1447-1451: body rỗng (chỉ return). */
}

/* [VA: 0x1403d7180 | MOBILeditForensic.exe.c:623503 | FUN_1403d7180] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::setSaltFromFirstQueryValue
 *                — m_salt = QByteArray::number(firstRowValue.toLongLong(10)):
 *                slot 0 của queryResults (QListData) → QVariant::toString →
 *                QString::toLongLong(base 10) → QByteArray::number →
 *                operator= vào cracker `this` + 0x40 (= m_salt; `this` nằm
 *                tại captureBlock[1] = *(longlong *)(param_1 + 8)).
 * Original unit: MiuiAppLockCracker.cpp (static — không có logger)
 * Ghidra thân hàm (param_1 : longlong — capture block; param_2 :
 *   QListData* — query results):
 *   1464: ppvVar1 = QListData::at(param_2,0);
 *   1465: this = (QString *)QVariant::toString(*ppvVar1);
 *   1466: _Var2 = QString::toLongLong(this,(bool *)0x0,10);
 *   1467: pQVar3 = (QByteArray *)QByteArray::number((__int64)local_res8,
 *     (int)_Var2);
 *   1468: QByteArray::operator=((QByteArray *)(*(longlong *)(param_1 + 8)
 *     + 0x40), pQVar3);
 *   1469-1470: QByteArray::~QByteArray(local_res8); QString::~QString
 *     (local_res10);
 * INFERRED: `this` @1465 = &local_res10 (sret alias — ~QString(local_res10)
 *   xác nhận); QByteArray::number sret = local_res8; `*(longlong *)(param_1
 *   + 8)` = capture `this` của cracker (header miui_password_cracker.h
 *   d7180 note); +0x40 = m_salt slot.
 * ========================================================================== */
void CMiuiPasswordCracker::setSaltFromFirstQueryValue(
        void *const *captureBlock, QListData *queryResults)
{
    /* Ghidra locals: local_res8 (QByteArray sret — number), local_res10
     * (QString sret — toString). */
    QByteArray numberOut;                     /* Ghidra: local_res8 */
    QString toStringOut;                      /* Ghidra: local_res10 */

    /* Ghidra 1464: ppvVar1 = QListData::at(param_2,0) — địa chỉ slot phần
     * tử 0. */
    void **const rowSlot = QListData_at(queryResults, 0);

    /* Ghidra 1465: this = (QString *)QVariant::toString(*ppvVar1). */
    QString *const saltStr =
        QVariant_toString(*rowSlot, &toStringOut);

    /* Ghidra 1466: _Var2 = QString::toLongLong(this,(bool *)0x0,10). */
    const int64_t longValue =
        QString_toLongLong(saltStr, nullptr, 10);

    /* Ghidra 1467: pQVar3 = (QByteArray *)QByteArray::number((__int64)
     * local_res8,(int)_Var2). */
    QByteArray *const numbered =
        QByteArray_number(&numberOut, static_cast<int>(longValue));

    /* Ghidra 1468: QByteArray::operator= — đích = *(longlong *)(param_1 + 8)
     * + 0x40 = cracker `this` + 0x40 = m_salt. */
    longlong *const crackerThis =
        reinterpret_cast<longlong *>(const_cast<void *>(captureBlock[1]));
    QByteArray_operatorAssign(reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(crackerThis) + 0x40), numbered);

    /* Ghidra 1469-1470: ~QByteArray(local_res8) + ~QString(local_res10). */
    numberOut.~QByteArray();
    QString_destruct(&toStringOut);
}

/* [VA: 0x1403d7200 | MOBILeditForensic.exe.c:623525 | FUN_1403d7200] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::addressOfKeySlot —
 *                address-of thunk trả về slot QByteArray của capture block.
 * Original unit: MiuiAppLockCracker.cpp (static thunk — không có logger)
 * Ghidra thân hàm verbatim (param_1 : longlong):
 *   1478: return param_1 + 8;
 * INFERRED (header miui_password_cracker.h): pointer semantics ×8 → +0x40 =
 *   slot QByteArray m_key của capture block; param_1 : longlong (Ghidra).
 * Similarity: ≡ d7210 (body byte-identical).
 * ========================================================================== */
int64_t CMiuiPasswordCracker::addressOfKeySlot(int64_t captureBlock)
{
    /* Ghidra 1478 verbatim: return param_1 + 8; — ×8 pointer semantics →
     * +0x40 (header note). */
    return captureBlock + 0x40;
}

/* [VA: 0x1403d7210 | MOBILeditForensic.exe.c:623533 | FUN_1403d7210] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::addressOfKeySlotAlt —
 *                carve song song của addressOfKeySlot (d7200): body
 *                byte-identical, khác FUN id.
 * Original unit: MiuiAppLockCracker.cpp (static thunk — không có logger)
 * Ghidra thân hàm verbatim (param_1 : longlong):
 *   1485: return param_1 + 8;
 * ========================================================================== */
int64_t CMiuiPasswordCracker::addressOfKeySlotAlt(int64_t captureBlock)
{
    return captureBlock + 0x40;
}

/* [VA: 0x1403d7220 | MOBILeditForensic.exe.c:623541 | FUN_1403d7220] */
/* ============================================================================
 * Reconstructed: emptyFuncImplVftThunkB — carve song song của d7080
 *                (emptyFuncImplVftThunk): body byte-identical, khác FUN id.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_2 : undefined8* — destination block):
 *   1492: *param_2 = std::_Func_impl_no_alloc<>::vftable;
 *   1493: return param_2;
 * ========================================================================== */
undefined8 *emptyFuncImplVftThunkB(undefined8 reservedNoise,
                                  undefined8 *implBlock)
{
    implBlock[0] = reinterpret_cast<ulonglong>(std__Func_impl_no_alloc_vftable);
    return implBlock;
}

/* [VA: 0x1403d7230 | MOBILeditForensic.exe.c:623550 | FUN_1403d7230] */
/* ============================================================================
 * Reconstructed: capturedFuncImplVftThunkB — carve song song của d7090
 *                (capturedFuncImplVftThunk): body byte-identical, khác
 *                FUN id.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm (param_1 : longlong — capture block address;
 *   param_2 : undefined8* — destination block):
 *   1500: *param_2 = std::_Func_impl_no_alloc<>::vftable;
 *   1501: param_2[1] = *(undefined8 *)(param_1 + 8);
 *   1502: return param_2;
 * ========================================================================== */
undefined8 *capturedFuncImplVftThunkB(longlong captureBlock,
                                      undefined8 *implBlock)
{
    implBlock[0] = reinterpret_cast<ulonglong>(std__Func_impl_no_alloc_vftable);
    implBlock[1] = static_cast<ulonglong>(
        reinterpret_cast<longlong *>(captureBlock)[1]);   /* param_1 + 8 */
    return implBlock;
}

/* [VA: 0x1403d7250 | MOBILeditForensic.exe.c:623560 | FUN_1403d7250] */
/* ============================================================================
 * Reconstructed: getSaltLambda1TypeDescriptor — trả RTTI TypeDescriptor của
 *                <lambda_1> trong getSalt (d7350) — callback FUN_1405de890
 *                (func1, tại &local_98). INFERRED: tên.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm verbatim:
 *   1509-1510: return &`private:_bool___cdecl_qunlocking::
 *     CMiuiPasswordCracker::getSalt(void)___ptr64'::__l3::<lambda_1>::
 *     RTTI_Type_Descriptor;
 * ========================================================================== */
TypeDescriptor *getSaltLambda1TypeDescriptor(void)
{
    return const_cast<TypeDescriptor *>(&getSaltLambda1RttiTypeDescriptor);
}

/* [VA: 0x1403d7260 | MOBILeditForensic.exe.c:623569 | FUN_1403d7260] */
/* ============================================================================
 * Reconstructed: getSaltLambda2TypeDescriptor — trả RTTI TypeDescriptor của
 *                <lambda_2> trong getSalt (d7350) — callback FUN_1405de890
 *                (func2, tại local_58). INFERRED: tên.
 * Original unit: MiuiAppLockCracker.cpp (thunk — không có logger)
 * Ghidra thân hàm verbatim:
 *   1517-1518: return &`private:_bool___cdecl_qunlocking::
 *     CMiuiPasswordCracker::getSalt(void)___ptr64'::__l3::<lambda_2>::
 *     RTTI_Type_Descriptor;
 * ========================================================================== */
TypeDescriptor *getSaltLambda2TypeDescriptor(void)
{
    return const_cast<TypeDescriptor *>(&getSaltLambda2RttiTypeDescriptor);
}

/* [VA: 0x1403d7270 | MOBILeditForensic.exe.c:623578 | FUN_1403d7270] */
/* ============================================================================
 * Reconstructed: buildMiuiShaderSourceList — dựng QList 3 QString tên file
 *                OpenCL kernel: "utils.cl", "sha.cl", "miuiAppLock.cl"
 *                (literal verbatim). INFERRED: danh sách source cho
 *                clCreateProgramWithSource — mirror buildBackupShaderSourceList
 *                (AndroidBackupCracker.cpp:409-448, N=5).
 * Original unit: MiuiAppLockCracker.cpp (không có logger)
 * Ghidra: FUN_1403d7270(undefined8 param_1, QListData *param_2) — param_1
 *   không được đọc (sret/register noise — precedent buildBackupShaderSourceList).
 *   Thân hàm: 3× QString::fromAscii_helper vào 3 slot stack liên tiếp
 *   (local_20/local_18/local_10, stride 8); out dptr = shared_null_exref;
 *   capacity check trên sentinel → QListData::realloc(out,3) hoặc
 *   FUN_1401108f0(out,3); do/while FUN_14010cec0 append từng slot tới
 *   sentinel stack; _eh_vector_destructor_iterator_(3 QString,
 *   ~QString_exref).
 * ========================================================================== */
QListData *buildMiuiShaderSourceList(QListData *outList)
{
    /* 3 kernel source files — literal verbatim (size = độ dài ASCII). */
    QTypedArrayData *files[3] = {
        QString_fromAscii_helper("utils.cl", 8),
        QString_fromAscii_helper("sha.cl", 6),
        QString_fromAscii_helper("miuiAppLock.cl", 0xe),
    };

    /* Ghidra 1534-1543: pcVar1 = shared_null_exref; *(code**)param_2 =
     * shared_null_exref; rồi capacity-check đọc trường của sentinel:
     *   if (*(int*)(pcVar1+4) < 3) { if (*(uint*)pcVar1 < 2)
     *       QListData::realloc(param_2,3); else FUN_1401108f0(param_2,3); }
     * UNKNOWN: semantics trường ref/alloc của QListData sentinel — giữ
     * nguyên cả hai nhánh + điều kiện như Ghidra (mirror d2130). */
    void *const sentinel = shared_null_exref;
    *reinterpret_cast<void **>(outList) = sentinel;
    if (*reinterpret_cast<int *>(reinterpret_cast<char *>(sentinel) + 4) < 3) {
        if (*reinterpret_cast<uint32_t *>(sentinel) < 2) {
            QListData_realloc(outList, 3);     /* Ghidra: QListData::realloc */
        }
        else {
            FUN_1401108f0(outList, 3);         /* ext: QList grow nhánh else */
        }
    }

    /* Ghidra 1544-1548: pQVar2 = (QString *)&local_20; do {
     * FUN_14010cec0(param_2,pQVar2); pQVar2 += 8; } while (pQVar2 !=
     * &stack0xfffffffffffffff8); — lặp đúng 3 lần trên 3 slot QString liên
     * tiếp ⇒ fold thành vòng for (mirror d2130 148-152). */
    for (int i = 0; i < 3; ++i)
        FUN_14010cec0(outList, &files[i]);

    /* Ghidra 1549: _eh_vector_destructor_iterator_(&local_20, 8, 3,
     * ~QString_exref) — destroy 3 QString tạm. */
    _eh_vector_destructor_iterator_(files, 8, 3, QString_destructor_exref);
    return outList;
}

/* [VA: 0x1403d7350 | MOBILeditForensic.exe.c:623611 | FUN_1403d7350] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::getSalt — đọc salt từ
 *                SQL "SELECT value FROM 'locksettings' WHERE
 *                name='lockscreen.password_salt';" qua query machinery
 *                (ext FUN_140411ae0 mở query với pair copy {+0x28,+0x30} +
 *                ext FUN_1405de890 chạy SQL với 2 callback
 *                _Func_impl_no_alloc — RTTI descriptors d7250/d7260).
 *                queryOut == 0 ⇒ trả (machinery & ~0xFF); ngược lại chạy
 *                SQL + deleting-dtor call vft[0](queryOut, 1) ⇒ trả
 *                CONCAT71(...,1) (low byte 1).
 * Original unit: MiuiAppLockCracker.cpp (không có logger)
 * Ghidra thân hàm (param_1 = this; param_2/param_3 KHÔNG dùng;
 *   param_4 = extra truyền FUN_140411ae0):
 *   1574-1579: if (*(longlong *)(param_1 + 0x30) ≠ 0) { LOCK();
 *     ++*(int*)(ctrl+8); UNLOCK(); } — atomic _Uses++ source ctrl;
 *   1580-1581: local_a8/uStack_a0 = {*(param_1+0x28), *(param_1+0x30)} —
 *     copy cặp source ra stack;
 *   1582: puVar3 = FUN_140411ae0(param_1,&local_res10,&local_a8,param_4);
 *   1583-1586: puVar2 = local_res10; local_res10 == 0 ⇒ uVar4 = puVar3 &
 *     ~0xFF;
 *   1588-1594: dựng 2 khối _Func_impl_no_alloc trên stack — block A
 *     {vft@local_98, capture this@local_90} + block B {vft@local_58[0]}
 *     + 4 con trỏ (local_res18/local_60 = &local_98; local_res20/local_20
 *     = local_58);
 *   1595-1597: local_res8 = QString::fromAscii_helper("SELECT value FROM
 *     'locksettings' WHERE name='lockscreen.password_salt';", 0x47);
 *   1598-1599: uVar5 = FUN_1405de890(puVar2,&local_res8,local_58,&local_98);
 *   1600-1602: if (local_res10 ≠ 0) uVar5 = (**(*local_res10))(local_res10,
 *     1);  — vft slot 0 với flag 1;
 *   1603: uVar4 = CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
 *   1605: return uVar4.
 * INFERRED: `if (local_res10 ≠ 0)` @1600 luôn đúng trong else-branch
 *   (Ghidra redundancy — giữ verbatim); CONCAT71(a,1) = (a & ~0xFF) | 1
 *   (precedent PhysicalCracker.cpp:2345-2349); 4 con trỏ stack block là
 *   write-only trong thân carved (Ghidra stack slots).
 * ========================================================================== */
uint64_t CMiuiPasswordCracker::getSalt(uint64_t a2, uint64_t a3, uint64_t a4)
{
    /* Ghidra 1574-1579: atomic _Uses++ trên source ctrl (+0x30) khi ≠ 0
     * (LOCK(); ++*(int*)(ctrl+8); UNLOCK()). */
    if (m_sourceControl != nullptr)
        atomicIncUses(m_sourceControl);

    /* Ghidra 1580-1581: copy cặp {obj@+0x28, ctrl@+0x30} ra stack
     * (local_a8/uStack_a0). */
    longlong pairCopy[2];
    pairCopy[0] = reinterpret_cast<longlong>(m_sourceObject);
    pairCopy[1] = reinterpret_cast<longlong>(m_sourceControl);

    /* Ghidra 1582: puVar3 = FUN_140411ae0(param_1,&local_res10,&local_a8,
     * param_4); — mở query machinery; queryOut = local_res10. */
    undefined8 *queryOut = nullptr;
    undefined8 *const machinery = ::FUN_140411ae0(
        reinterpret_cast<longlong *>(this), &queryOut, pairCopy, a4);

    /* Ghidra 1583: puVar2 = local_res10. */
    undefined8 *const puVar2 = queryOut;

    ulonglong uVar4;
    if (queryOut == nullptr) {
        /* Ghidra 1585: uVar4 = (ulonglong)puVar3 & 0xffffffffffffff00 —
         * mask low byte (address noise). */
        uVar4 = reinterpret_cast<ulonglong>(machinery) & 0xFFFFFFFFFFFFFF00ULL;
    }
    else {
        /* Ghidra 1588-1594 (thứ tự ghi verbatim): dựng 2 khối
         * std::_Func_impl_no_alloc<> trên stack. */
        undefined8 funcBlockA[2];                   /* Ghidra: local_98/local_90 */
        undefined8 funcBlockB[8];                   /* Ghidra: local_58[7] */
        undefined8 *localRes18 = &funcBlockA[0];    /* Ghidra: local_res18 = &local_98 */
        funcBlockA[0] = reinterpret_cast<ulonglong>(
            std__Func_impl_no_alloc_vftable);       /* Ghidra: local_98 = vftable */
        undefined8 *localRes60 = &funcBlockA[0];    /* Ghidra: local_60 = &local_98 */
        undefined8 *localRes20 = funcBlockB;        /* Ghidra: local_res20 = local_58 */
        funcBlockB[0] = reinterpret_cast<ulonglong>(
            std__Func_impl_no_alloc_vftable);      /* Ghidra: local_58[0] = vftable */
        undefined8 *localRes20B = funcBlockB;       /* Ghidra: local_20 = local_58 */
        funcBlockA[1] = reinterpret_cast<ulonglong>(this);  /* Ghidra: local_90 = param_1 — capture this */

        /* Ghidra 1595-1597: SQL literal verbatim (size 0x47 = 71). */
        QTypedArrayData *sqlStr = QString_fromAscii_helper(
            "SELECT value FROM 'locksettings' WHERE name='lockscreen.password_salt';",
            0x47);

        /* Ghidra 1598-1599: uVar5 = FUN_1405de890(puVar2,&local_res8,
         * local_58,&local_98) — chạy SQL với 2 callback (block B, block A). */
        undefined8 uVar5 = FUN_1405de890(reinterpret_cast<void *>(puVar2),
                                         reinterpret_cast<const QString *>(&sqlStr),
                                         funcBlockB, funcBlockA);

        /* Ghidra 1600-1602: if (local_res10 ≠ 0) uVar5 = (**(*local_res10))
         * (local_res10,1) — deleting-dtor call qua vft slot 0. */
        if (queryOut != nullptr) {
            typedef undefined8 (*Vft0Fn)(void *, int);
            Vft0Fn vft0 = reinterpret_cast<Vft0Fn>(
                *reinterpret_cast<void **>(queryOut));
            uVar5 = vft0(queryOut, 1);
        }

        /* Ghidra 1603: uVar4 = CONCAT71((int7)((ulonglong)uVar5 >> 8),1)
         * = (uVar5 & ~0xFF) | 1 — low byte = 1; upper 7 byte = address
         * noise (precedent PhysicalCracker.cpp:2345-2349). */
        uVar4 = (uVar5 & 0xFFFFFFFFFFFFFF00ULL) | 0x1;
    }

    /* Ghidra 1605: return uVar4. */
    return uVar4;
}

/* [VA: 0x1403d7460 | MOBILeditForensic.exe.c:623667 | FUN_1403d7460] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::getExpectedKeyLength —
 *                độ dài key theo password type: 1→0x14 (SHA-1), 2→0xC,
 *                4→0x14, khác→0. INFERRED: tên (header).
 * Original unit: MiuiAppLockCracker.cpp (không có logger)
 * Ghidra thân hàm verbatim (param_1 = this; đọc *(int *)(param_1 + 0xc) =
 *   m_passwordType):
 *   1614-1623: iVar1 = *(int *)(param_1 + 0xc); if (iVar1 != 1) { if
 *     (iVar1 == 2) return 0xc; if (iVar1 != 4) return 0; } return 0x14;
 *   — giữ nguyên grouping lồng nhau của Ghidra.
 * ========================================================================== */
int32_t CMiuiPasswordCracker::getExpectedKeyLength() const
{
    /* Ghidra 1614: iVar1 = *(int *)(param_1 + 0xc) — m_passwordType. */
    const int32_t passwordType = m_passwordType;

    /* Ghidra 1615-1623 verbatim grouping: type 2 → 0xc; type ∉ {1,2,4} → 0;
     * còn lại (1 hoặc 4) → 0x14. */
    if (passwordType != 1) {
        if (passwordType == 2)
            return 0xc;
        if (passwordType != 4)
            return 0;
    }
    return 0x14;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CMiuiPasswordCracker::loadAccessControlKeys (VA: 0x1403d7490)
 * Original Unit : MiuiAppLockCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:623686
 * REA Evidence  : ev_bbb2b5fefe4f1bc5efa807b5230a4e615be055b86657a120ae71b6f40455615f
 * Role          : Xiaomi MIUI AppLock access_control.key parser (20B SHA-1 pattern vs 72B hex + lockscreen.password_salt)
 * ========================================================================== */
uint64_t CMiuiPasswordCracker::loadAccessControlKeys(uint64_t a2, uint64_t a3,
                                                     uint64_t a4)
{
    /* Ghidra 1680-1689: open "/data/system/access_control_password_type.key"
     * (length 0x2d) via source pair (+0x28), resolve entry into typeEntry
     * (local_b0[3] + control word local_98). */
    void *sourceHandle = FUN_140111d50(
        static_cast<void *>(&m_sourceObject),
        reinterpret_cast<void *>(a2),
        reinterpret_cast<void *>(a3),
        reinterpret_cast<void *>(a4));
    QTypedArrayData *typePath = QString_fromAscii_helper(
        "/data/system/access_control_password_type.key", 0x2d);
    longlong pathHandle = 0;                     /* Ghidra: local_e0 */
    void *openedTypePath = FUN_14059d840(
        &pathHandle, reinterpret_cast<const QString *>(&typePath));
    int errSlot = 0;                             /* Ghidra: local_res8 */
    longlong typeEntry[3] = {0, 0, 0};           /* Ghidra: local_b0[3] */
    longlong *typeEntryCtrl = nullptr;           /* Ghidra: local_98 */
    QTypedArrayData *typeReadStr = nullptr;      /* Ghidra: local_d8 */
    FUN_140bbc330(sourceHandle, typeEntry, &errSlot, openedTypePath);
    QString_destruct(&typeReadStr);
    FUN_14010aaa0(&pathHandle);
    QString_destruct(&typePath);

    /* Ghidra 1690-1703: stat entry (FUN_140bbb500, flag '\x01') — check size
     * qword at statResult+0x20, then clean up stat struct fields. */
    void *statSource = FUN_140111d50(
        static_cast<void *>(&m_sourceObject), typeEntry, &errSlot,
        openedTypePath);
    uint64_t normFlag =
        (reinterpret_cast<uint64_t>(openedTypePath) & 0xFFFFFFFFFFFFFF00ULL) | 0x1;
    QTypedArrayData *statName[8];                /* Ghidra: local_70 */
    undefined8 statDt1[1];                       /* Ghidra: local_68 */
    undefined8 statDt2[1];                       /* Ghidra: local_60 */
    undefined8 statDt3[2];                       /* Ghidra: local_58 */
    QByteArray statBytes;                        /* Ghidra: local_48 */
    void *statPair[2] = {nullptr, nullptr};      /* Ghidra: local_38[2] */
    void *statRes = FUN_140bbb500(statSource, statName, typeEntry, '\x01');
    const int64_t typeFileSize = *reinterpret_cast<int64_t *>(
        reinterpret_cast<char *>(statRes) + 0x20);
    void *statInner = (statPair[0] != nullptr)
        ? *reinterpret_cast<void **>(
              reinterpret_cast<char *>(statPair[0]) + 8)
        : nullptr;
    FUN_14014ff90(statPair, statPair, statInner);
    thunk_FUN_140e3676c(statPair[0]);
    QByteArray_destruct(&statBytes);
    QDateTime_destruct(statDt3);
    QDateTime_destruct(statDt2);
    QDateTime_destruct(statDt1);
    QString_destruct(statName);

    if (typeFileSize == 0) {
        /* Ghidra 1703-1725: empty file → release local_98, return low byte 0. */
        releaseSharedRef(typeEntryCtrl);
        return 0;
    }

    /* Ghidra 1726-1751: CByteArrayOutputStream (local_d0 + QByteArray local_b8)
     * reads access_control_password_type.key via FUN_140bbca10 + vft +0xA8. */
    const void *typeStream[3] = {nullptr, nullptr, nullptr}; /* local_d0 */
    FUN_140301020(typeStream);
    typeStream[0] = qdrvman_CByteArrayOutputStream_vftable;
    QByteArray typeBuffer;                       /* Ghidra: local_b8 */
    new (&typeBuffer) QByteArray();

    void *readSource1 = FUN_140111d50(
        static_cast<void *>(&m_sourceObject),
        reinterpret_cast<void *>(0x40ULL), statInner,
        reinterpret_cast<void *>(normFlag));
    QByteArray streamSlot1;                      /* Ghidra: local_110 */
    longlong *streamCtrl1 = nullptr;             /* Ghidra: local_108 */
    void *streamTask1 = FUN_140bbca10(
        readSource1, &streamSlot1, typeEntry, typeStream);
    {
        void *inner = *reinterpret_cast<void **>(streamTask1);
        void **innerVft = *reinterpret_cast<void ***>(inner);
        void (*slotA8)(void) =
            reinterpret_cast<void (*)(void)>(innerVft[21]); /* +0xA8 */
        slotA8();
    }
    releaseSharedRef(streamCtrl1);

    /* Ghidra 1752-1756: QString::fromUtf8(copy of local_b8).toLower(). */
    QByteArray typeBytesCopy;                    /* Ghidra: local_118 */
    QByteArray_copyConstruct(&typeBytesCopy, &typeBuffer);
    QString utf8Temp;                            /* Ghidra: local_110 */
    QString *utf8Ptr = QString_fromUtf8_ba(&typeBytesCopy, &utf8Temp);
    QString lowerTypeStr;                        /* Ghidra: local_res18 */
    QString_toLower(utf8Ptr, &lowerTypeStr);
    QString_destruct(&utf8Temp);
    QByteArray_destruct(&typeBytesCopy);

    /* Ghidra 1757-1808: dispatch "mixed" → 1, "numeric" → 2 (+0x10 = 4),
     * "pattern" → 4; else qWarning line 0x3c (60). */
    const char *matchedLiteral = "mixed";
    if (QString_equalsLiteral(&lowerTypeStr, "mixed")) {
        m_passwordType = MIUI_PASSWORD_TYPE_MIXED;      /* +0x0C = 1 */
    }
    else {
        matchedLiteral = "numeric";
        if (QString_equalsLiteral(&lowerTypeStr, "numeric")) {
            m_passwordType = MIUI_PASSWORD_TYPE_NUMERIC; /* +0x0C = 2 */
            m_numericExtra = 4;                          /* +0x10 = 4 */
        }
        else {
            matchedLiteral = "pattern";
            if (!QString_equalsLiteral(&lowerTypeStr, "pattern")) {
                /* QMessageLogger — MiuiAppLockCracker.cpp:60 (0x3c), QtMsgType 2 */
                qWarning() << "Failed to parse password type";
                QString_destruct(&lowerTypeStr);
                QByteArray_destruct(&typeBuffer);
                const uint64_t tailNoise = FUN_140301040(typeStream);
                releaseSharedRef(typeEntryCtrl);
                return tailNoise & 0xFFFFFFFFFFFFFF00ULL;
            }
            m_passwordType = MIUI_PASSWORD_TYPE_PATTERN; /* +0x0C = 4 */
        }
    }
    QString_destruct(&lowerTypeStr);
    QByteArray_destruct(&typeBuffer);
    FUN_140301040(typeStream);

    /* Ghidra 1812-1821: open "/data/system/access_control.key" (length 0x1f)
     * into keyEntry (local_90[3] + control word local_78). */
    void *keyOpenSource = FUN_140111d50(
        static_cast<void *>(&m_sourceObject),
        const_cast<char *>(matchedLiteral), typeEntry, typeStream);
    QTypedArrayData *keyPath = QString_fromAscii_helper(
        "/data/system/access_control.key", 0x1f);
    longlong keyPathHandle = 0;                  /* Ghidra: local_110 */
    void *openedKeyPath = FUN_14059d840(
        &keyPathHandle, reinterpret_cast<const QString *>(&keyPath));
    int keyErrSlot = 0;                          /* Ghidra: local_res18 */
    longlong keyEntry[3] = {0, 0, 0};            /* Ghidra: local_90[3] */
    longlong *keyEntryCtrl = nullptr;            /* Ghidra: local_78 */
    QTypedArrayData *keyReadStr = nullptr;       /* Ghidra: local_108 */
    FUN_140bbc330(keyOpenSource, keyEntry, &keyErrSlot, openedKeyPath);
    QString_destruct(&keyReadStr);
    FUN_14010aaa0(&keyPathHandle);
    QString_destruct(&keyPath);

    /* Ghidra 1822-1847: CByteArrayOutputStream (local_100 + QByteArray local_e8)
     * reads access_control.key via FUN_140bbca10 + vft +0xA8. */
    const void *keyStream[3] = {nullptr, nullptr, nullptr}; /* local_100 */
    FUN_140301020(keyStream);
    keyStream[0] = qdrvman_CByteArrayOutputStream_vftable;
    QByteArray keyBuffer;                        /* Ghidra: local_e8 */
    new (&keyBuffer) QByteArray();

    void *readSource2 = FUN_140111d50(
        static_cast<void *>(&m_sourceObject), keyEntry, &keyErrSlot,
        openedKeyPath);
    longlong streamSlot2 = 0;                    /* Ghidra: local_e0 */
    longlong *streamCtrl2 = nullptr;             /* Ghidra: local_d8 */
    void *streamTask2 = FUN_140bbca10(
        readSource2, &streamSlot2, keyEntry, keyStream);
    {
        void *inner = *reinterpret_cast<void **>(streamTask2);
        void **innerVft = *reinterpret_cast<void ***>(inner);
        void (*slotA8)(void) =
            reinterpret_cast<void (*)(void)>(innerVft[21]); /* +0xA8 */
        slotA8();
    }
    releaseSharedRef(streamCtrl2);

    QByteArray *const memberKeySlot = reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(this) + 0x38);

    if (m_passwordType == MIUI_PASSWORD_TYPE_PATTERN) {
        /* Ghidra 1848-1905: pattern (type 4) — raw 20-byte (0x14) SHA-1 digest. */
        QByteArray rawKeyCopy;                   /* Ghidra: local_res8 */
        QByteArray_copyConstruct(&rawKeyCopy, &keyBuffer);
        QByteArray_operatorAssign(memberKeySlot, &rawKeyCopy);
        QByteArray_destruct(&rawKeyCopy);

        const int keyLen = QByteArray_size(memberKeySlot);
        if (keyLen != 0x14) {
            /* QMessageLogger — MiuiAppLockCracker.cpp:71 (0x47), QtMsgType 2 */
            qWarning() << "Unexpected length of the key: " << keyLen;
            QByteArray_destruct(&keyBuffer);
            const uint64_t tailNoise = FUN_140301040(keyStream);
            releaseSharedRef(keyEntryCtrl);
            releaseSharedRef(typeEntryCtrl);
            return tailNoise & 0xFFFFFFFFFFFFFF00ULL;
        }
    }
    else {
        /* Ghidra 1908-2024: password/PIN — 72-byte (0x48) hex blob, chop(0x20)
         * → 40 hex chars → fromHex (20B) into m_key@+0x38, then getSalt (d7350). */
        QByteArray hexKeyCopy;                   /* Ghidra: local_res8 */
        QByteArray_copyConstruct(&hexKeyCopy, &keyBuffer);
        const int hexLen = QByteArray_size(&hexKeyCopy);
        if (hexLen != 0x48) {
            /* QMessageLogger — MiuiAppLockCracker.cpp:77 (0x4d), QtMsgType 2 */
            qWarning() << "Unexpected length of the key: " << hexLen;
            QByteArray_destruct(&hexKeyCopy);
            QByteArray_destruct(&keyBuffer);
            const uint64_t tailNoise = FUN_140301040(keyStream);
            releaseSharedRef(keyEntryCtrl);
            releaseSharedRef(typeEntryCtrl);
            return tailNoise & 0xFFFFFFFFFFFFFF00ULL;
        }
        QByteArray_chop(&hexKeyCopy, 0x20);
        QByteArray decodedKey;                   /* Ghidra: local_res18 */
        QByteArray *decodedPtr = QByteArray_fromHex(&hexKeyCopy, &decodedKey);
        QByteArray_operatorAssign(memberKeySlot, decodedPtr);
        QByteArray_destruct(&decodedKey);

        const uint64_t saltStatus = getSalt(
            reinterpret_cast<uint64_t>(decodedPtr),
            reinterpret_cast<uint64_t>(keyEntry),
            reinterpret_cast<uint64_t>(keyStream));
        if (static_cast<char>(saltStatus) == '\0') {
            /* QMessageLogger — MiuiAppLockCracker.cpp:84 (0x54), QtMsgType 2 */
            qWarning() << "Failed to read salt";
            QByteArray_destruct(&hexKeyCopy);
            QByteArray_destruct(&keyBuffer);
            const uint64_t tailNoise = FUN_140301040(keyStream);
            releaseSharedRef(keyEntryCtrl);
            releaseSharedRef(typeEntryCtrl);
            return tailNoise & 0xFFFFFFFFFFFFFF00ULL;
        }
        QByteArray_destruct(&hexKeyCopy);
    }

    /* Ghidra 2025-2066: normal cleanup + return CONCAT71(..., 1). */
    QByteArray_destruct(&keyBuffer);
    const uint64_t tailNoise = FUN_140301040(keyStream);
    releaseSharedRef(keyEntryCtrl);
    releaseSharedRef(typeEntryCtrl);
    return (tailNoise & 0xFFFFFFFFFFFFFF00ULL) | 0x1;
}

/* [VA: 0x1403d7d70 | MOBILeditForensic.exe.c:624124 | FUN_1403d7d70] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::checkAccessControlFilesPresent
 *                — liệt kê "/data/system" (ext FUN_140596ab0 / FUN_140bbbdf0),
 *                duyệt QList kết quả, stat từng mục (FUN_140bbb500) lấy tên
 *                tệp và đếm hai tệp "access_control_password_type.key" và
 *                "access_control.key"; trả count == 2. Cuối hàm nhả QList
 *                data (FUN_14015be10) và consume control word param_1[1].
 * Original unit: MiuiAppLockCracker.cpp (không có logger)
 * ========================================================================== */
bool CMiuiPasswordCracker::checkAccessControlFilesPresent(
        void *const *sourcePair, uint64_t a2, uint64_t a3, uint64_t a4)
{
    int foundCount = 0;                          /* Ghidra: iVar13 */
    void *listData = shared_null_exref;          /* Ghidra: local_res18 */

    /* Ghidra 2101-2128: open "/data/system" (0xc) and run directory listing. */
    void *sourceHandle = FUN_140111d50(
        const_cast<void **>(sourcePair),
        reinterpret_cast<void *>(a2),
        reinterpret_cast<void *>(a3),
        reinterpret_cast<void *>(a4));
    QTypedArrayData *dirPath = QString_fromAscii_helper("/data/system", 0xc);
    undefined8 dirHandleSlot = 0;                /* Ghidra: local_98[8] */
    void *dirListObj = FUN_140596ab0(
        &dirHandleSlot, reinterpret_cast<const QString *>(&dirPath));
    int countSlot = 0;                           /* Ghidra: local_res10._0_4_ */
    char nameOutBuf[8] = {0};                    /* Ghidra: local_90[8] */
    longlong *dirTaskCtrl = nullptr;             /* Ghidra: local_88 */
    void *dirTask = FUN_140bbbdf0(
        sourceHandle, nameOutBuf, &countSlot, dirListObj, 0, &listData, 0);
    {
        void *inner = *reinterpret_cast<void **>(dirTask);
        void **innerVft = *reinterpret_cast<void ***>(inner);
        void (*slotA8)(void) =
            reinterpret_cast<void (*)(void)>(innerVft[21]); /* +0xA8 */
        slotA8();
    }
    releaseSharedRef(dirTaskCtrl);
    FUN_14010aaa0(&dirHandleSlot);
    QString_destruct(&dirPath);

    /* Ghidra 2129-2138: QList detach checks before begin()/end(). */
    QListData *const entriesList = reinterpret_cast<QListData *>(&listData);
    if (1u < *reinterpret_cast<uint32_t *>(listData)) {
        const uint32_t allocCount = *reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(listData) + 4);
        FUN_14015c320(entriesList, allocCount);
    }
    void **it = QListData_begin(entriesList);
    if (1u < *reinterpret_cast<uint32_t *>(listData)) {
        const uint32_t allocCount = *reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(listData) + 4);
        FUN_14015c320(entriesList, allocCount);
    }
    void **const itEnd = QListData_end(entriesList);

    /* Ghidra 2139-2165: stat each directory entry and match target names. */
    void *noiseArg2 = nameOutBuf;
    void *noiseArg3 = &countSlot;
    void *noiseArg4 = dirListObj;
    for (; it != itEnd; ++it) {
        void *entryItem = *it;
        void *entrySource = FUN_140111d50(
            const_cast<void **>(sourcePair), noiseArg2, noiseArg3, noiseArg4);
        noiseArg4 = reinterpret_cast<void *>(
            (reinterpret_cast<uint64_t>(noiseArg4) & 0xFFFFFFFFFFFFFF00ULL) | 0x1);

        QTypedArrayData *statName[8];            /* Ghidra: local_80 */
        undefined8 statDt1[1];                   /* Ghidra: local_78 */
        undefined8 statDt2[1];                   /* Ghidra: local_70 */
        undefined8 statDt3[2];                   /* Ghidra: local_68 */
        QByteArray statBytes;                    /* Ghidra: local_58 */
        void *statPair[3] = {nullptr, nullptr, nullptr}; /* Ghidra: local_48 */

        QString *entryNamePtr = static_cast<QString *>(
            FUN_140bbb500(entrySource, statName, entryItem, '\x01'));
        QString entryName;                       /* Ghidra: local_res10 */
        QString_copyConstruct(&entryName, entryNamePtr);

        void *statInner = (statPair[0] != nullptr)
            ? *reinterpret_cast<void **>(
                  reinterpret_cast<char *>(statPair[0]) + 8)
            : nullptr;
        noiseArg3 = statInner;
        FUN_14014ff90(statPair, statPair, statInner);
        thunk_FUN_140e3676c(statPair[0]);
        QByteArray_destruct(&statBytes);
        QDateTime_destruct(statDt3);
        QDateTime_destruct(statDt2);
        QDateTime_destruct(statDt1);
        QString_destruct(statName);

        noiseArg2 = const_cast<char *>("access_control_password_type.key");
        if (QString_equalsLiteral(&entryName,
                                  "access_control_password_type.key")) {
            ++foundCount;
        }
        else {
            noiseArg2 = const_cast<char *>("access_control.key");
            if (QString_equalsLiteral(&entryName, "access_control.key"))
                ++foundCount;
        }
        QString_destruct(&entryName);
    }

    /* Ghidra 2166-2175: QList backing-data refcount release. */
    const int refVal = *reinterpret_cast<int *>(listData);
    bool shouldFreeList = true;
    if (refVal != 0) {
        if (refVal == -1) {
            shouldFreeList = false;
        }
        else if (atomicDecAndTestOld(listData, 0x00) != 1) {
            shouldFreeList = false;
        }
    }
    if (shouldFreeList)
        FUN_14015be10(&listData, listData);

    /* Ghidra 2176-2195: consume sourcePair[1] control block + return count==2. */
    releaseSharedRef(sourcePair[1]);
    return foundCount == 2;
}

/* [VA: 0x1403d8060 | MOBILeditForensic.exe.c:624254 | FUN_1403d8060] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::selectKernelName — chọn tên
 *                OpenCL kernel theo m_passwordType (+0x0C): {1, 2} →
 *                "miuiAppLockPassword", 4 → "miuiAppLockPattern", khác →
 *                &PTR_143021428 (chuỗi rỗng tĩnh).
 * Original unit: MiuiAppLockCracker.cpp (không có logger)
 * ========================================================================== */
void CMiuiPasswordCracker::selectKernelName(MsvcStdString *out)
{
    const int32_t passwordType = m_passwordType; /* +0x0C */
    if ((passwordType != 1) && (passwordType != 2)) {
        if (passwordType != 4) {
            FUN_1402a5460(out, &PTR_143021428);
            return;
        }
        FUN_1402a5460(out, "miuiAppLockPattern");
        return;
    }
    FUN_1402a5460(out, "miuiAppLockPassword");
}

/* [VA: 0x1403d80c0 | MOBILeditForensic.exe.c:624274 | FUN_1403d80c0] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::setupGpuBuffers — cấp phát
 *                control block 0x48 std::_Ref_count_obj2<CMiuiGpuCtx> (object
 *                tại block+0x10), đăng ký vào m_gpuCtxMapData (+0x20) theo
 *                deviceIndex, gọi FUN_1403d08d0; tạo cl_mem cho m_key (+0x38)
 *                tại block+0x40 (arg 4) + clEnqueueWriteBuffer, và nếu
 *                m_passwordType ∈ {1, 2} tạo thêm cl_mem cho m_salt (+0x40)
 *                tại block+0x38 (arg 5, lưu qua FUN_1403d4180) +
 *                clEnqueueWriteBuffer; 4 nhánh lỗi log qWarning "openCL fail: ".
 * Original unit: MiuiAppLockCracker.cpp (QMessageLogger lines 173, 174, 178, 179)
 * ========================================================================== */
uint64_t CMiuiPasswordCracker::setupGpuBuffers(int deviceIndex)
{
    /* Ghidra 2238-2261: allocate 0x48-byte _Ref_count_obj2<CMiuiGpuCtx> block. */
    longlong *ctrl = nullptr;                    /* Ghidra: plVar11 */
    int mapKey[2];                               /* Ghidra: local_res10[2] */
    mapKey[0] = deviceIndex;

    longlong *allocBlock =
        static_cast<longlong *>(FUN_140e361a4(0x48));
    if (allocBlock != nullptr) {
        allocBlock[0] = 0;
        allocBlock[1] = 0;
        *reinterpret_cast<uint32_t *>(allocBlock + 1) = 1;           /* _Uses */
        *reinterpret_cast<uint32_t *>(
            reinterpret_cast<char *>(allocBlock) + 0x0C) = 1;        /* _Weak */
        allocBlock[0] =
            reinterpret_cast<longlong>(std__Ref_count_obj2_vftable);
        memset(allocBlock + 2, 0, 7 * sizeof(longlong)); /* slots [2..8] = 0 */
        ctrl = allocBlock;
    }

    /* Ghidra 2262-2291: object at ctrl+0x10 (plVar1 = plVar11 + 2); store pair
     * {obj@+0x18, ctrl@+0x20} into GPU map entry and release old ctrl. */
    CMiuiGpuCtx *ctx = reinterpret_cast<CMiuiGpuCtx *>(ctrl + 2);
    char *mapEntry = static_cast<char *>(
        ::FUN_1403cd1c0(m_gpuCtxMapData, mapKey));
    if (ctrl != nullptr)
        atomicIncUses(ctrl);
    *reinterpret_cast<void **>(mapEntry + 0x18) = ctx;
    void *oldCtrl = *reinterpret_cast<void **>(mapEntry + 0x20);
    *reinterpret_cast<void **>(mapEntry + 0x20) = ctrl;
    releaseSharedRef(oldCtrl);

    uint64_t result = 0;
    if (FUN_1403d08d0(this, deviceIndex)) {
        QByteArray *const keyBa = reinterpret_cast<QByteArray *>(
            reinterpret_cast<char *>(this) + 0x38);
        QByteArray *const saltBa = reinterpret_cast<QByteArray *>(
            reinterpret_cast<char *>(this) + 0x40);

        /* Ghidra 2294-2308: clCreateBuffer(RD_WRITE=4) for m_key → block+0x40
         * (ctx->memSlot[5] = plVar11 + 8), with dead stack-sentinel guard. */
        const int keySize = QByteArray_size(keyBa);
        void **ctxLookup1 = static_cast<void **>(
            ::FUN_1403cd1c0(m_gpuCtxMapData, mapKey));
        void *createErr = nullptr;
        void *keyMem = clCreateBuffer(
            ctxLookup1[0], 4, static_cast<int64_t>(keySize), nullptr,
            &createErr);
        void *deadSentinel = nullptr;            /* Ghidra: local_58 */
        void **keySlot = &ctx->memSlot[5];       /* block+0x40 = plVar11 + 8 */
        if (reinterpret_cast<void *>(keySlot) ==
            reinterpret_cast<void *>(&deadSentinel)) {
            if (keyMem != nullptr)
                clReleaseMemObject(keyMem);
        }
        else {
            if (*keySlot != nullptr)
                clReleaseMemObject(*keySlot);
            *keySlot = keyMem;
        }

        /* Ghidra 2309-2315: kernel arg 4 = key buffer + enqueue m_key data. */
        char *entryForKeyArg = static_cast<char *>(
            ::FUN_1403cd1c0(m_gpuCtxMapData, mapKey));
        int clErr = clSetKernelArg(
            *reinterpret_cast<void **>(entryForKeyArg + 0x08), 4, 8, keySlot);
        if (clErr == 0) {
            char *keyPtr = QByteArray_data(keyBa);
            clErr = clEnqueueWriteBuffer(
                ctx->commandQueue, *keySlot, 1, 0,
                static_cast<size_t>(QByteArray_size(keyBa)), keyPtr,
                0, nullptr, nullptr);
            if (clErr == 0) {
                /* Ghidra 2317: if (1 < (uint)(m_passwordType - 1)) → done (1).
                 * Only types 1 (mixed) and 2 (numeric) upload m_salt. */
                if (1u < static_cast<uint32_t>(m_passwordType) - 1u) {
                    result = 1;
                    releaseSharedRef(ctrl);
                    return result;
                }

                /* Ghidra 2322-2336: clCreateBuffer(RD_WRITE=4) for m_salt →
                 * block+0x38 (ctx->memSlot[4] = plVar11 + 7) via FUN_1403d4180,
                 * kernel arg 5, clEnqueueWriteBuffer. */
                const int saltSize = QByteArray_size(saltBa);
                void **ctxLookup2 = static_cast<void **>(
                    ::FUN_1403cd1c0(m_gpuCtxMapData, mapKey));
                void *saltCreateSlot = nullptr;
                saltCreateSlot = clCreateBuffer(
                    ctxLookup2[0], 4, static_cast<int64_t>(saltSize), nullptr,
                    &saltCreateSlot);
                void **saltSlot = &ctx->memSlot[4]; /* block+0x38 = plVar11+7 */
                FUN_1403d4180(saltSlot, &saltCreateSlot);
                if (saltCreateSlot != nullptr)
                    clReleaseMemObject(saltCreateSlot);

                char *entryForSaltArg = static_cast<char *>(
                    ::FUN_1403cd1c0(m_gpuCtxMapData, mapKey));
                clErr = clSetKernelArg(
                    *reinterpret_cast<void **>(entryForSaltArg + 0x08), 5, 8,
                    saltSlot);
                if (clErr == 0) {
                    char *saltPtr = QByteArray_data(saltBa);
                    clErr = clEnqueueWriteBuffer(
                        ctx->commandQueue, *saltSlot, 1, 0,
                        static_cast<size_t>(QByteArray_size(saltBa)), saltPtr,
                        0, nullptr, nullptr);
                    if (clErr == 0) {
                        result = 1;
                        releaseSharedRef(ctrl);
                        return result;
                    }
                    /* QMessageLogger — MiuiAppLockCracker.cpp:179 (0xb3), QtMsgType 2 */
                    qWarning() << "openCL fail: " << clErr;
                }
                else {
                    /* QMessageLogger — MiuiAppLockCracker.cpp:178 (0xb2), QtMsgType 2 */
                    qWarning() << "openCL fail: " << clErr;
                }
            }
            else {
                /* QMessageLogger — MiuiAppLockCracker.cpp:174 (0xae), QtMsgType 2 */
                qWarning() << "openCL fail: " << clErr;
            }
        }
        else {
            /* QMessageLogger — MiuiAppLockCracker.cpp:173 (0xad), QtMsgType 2 */
            qWarning() << "openCL fail: " << clErr;
        }
    }

    /* Ghidra 2375-2394: release local ref on control block and return result. */
    releaseSharedRef(ctrl);
    return result;
}

/* [VA: 0x1403d8520 | MOBILeditForensic.exe.c:624455 | FUN_1403d8520] */
/* ============================================================================
 * Reconstructed: qunlocking::CMiuiPasswordCracker::verifyCandidate — CPU
 *                verifier: chuyển candidate sang UTF-8; nếu pattern (type 4)
 *                trừ 0x31 ('1') trên từng byte (MSVC auto-unroll 64× + tail
 *                loop); ngược lại append m_salt (+0x40); tính
 *                QCryptographicHash::hash rồi so sánh độ dài + memcmp với
 *                m_key (+0x38). Trả 0 khi khớp, 1 khi không khớp.
 * Original unit: MiuiAppLockCracker.cpp (không có logger)
 * ========================================================================== */
uint64_t CMiuiPasswordCracker::verifyCandidate(QString *candidatePassword)
{
    QByteArray candidateBytes;                   /* Ghidra: local_res8 */
    QString_toUtf8(candidatePassword, &candidateBytes);

    uint64_t verifyResult = 0;                   /* Ghidra: uVar6 = 0 */
    if (m_passwordType == MIUI_PASSWORD_TYPE_PATTERN) {
        /* Ghidra 2413-2493: subtract 0x31 from each byte — faithful 64×
         * unrolled bulk loop (0x40-byte chunks when span > 0x3f) + tail loop. */
        char *cur = QByteArray_begin(&candidateBytes);
        char *const end = QByteArray_end(&candidateBytes);
        uint64_t spanLen = static_cast<uint64_t>(end - cur);
        if (end < cur)
            spanLen = 0;
        if ((spanLen != 0) && (0x3fULL < spanLen)) {
            uint64_t done = 0;
            const uint64_t bulkEnd = spanLen & 0xFFFFFFFFFFFFFFC0ULL;
            do {
                for (int k = 0; k < 0x40; ++k)   /* Ghidra 2422-2485: 64× unroll */
                    cur[k] = static_cast<char>(cur[k] - 0x31);
                cur += 0x40;
                done += 0x40;
            } while (done != bulkEnd);
        }
        for (; cur != end; ++cur)
            *cur = static_cast<char>(*cur - 0x31);
    }
    else {
        /* Ghidra 2495: candidateBytes.append(m_salt @+0x40). */
        const QByteArray *saltBa = reinterpret_cast<const QByteArray *>(
            reinterpret_cast<const char *>(this) + 0x40);
        QByteArray_append(&candidateBytes, saltBa);
    }

    /* Ghidra 2497-2509: QCryptographicHash::hash (SHA-1 in MIUI AppLock; Ghidra
     * elides Algorithm enum register) + length & memcmp against m_key (+0x38). */
    QByteArray digest;                           /* Ghidra: local_18 */
    QCryptographicHash::hash(&digest, &candidateBytes, 0 /* UNKNOWN: Algorithm (SHA-1) */);

    const QByteArray *keyBa = reinterpret_cast<const QByteArray *>(
        reinterpret_cast<const char *>(this) + 0x38);
    const int digestLen = QByteArray_size(&digest);
    bool matched = false;
    if (digestLen == QByteArray_size(keyBa)) {
        const char *expectedData = QByteArray_constData(keyBa);
        const char *actualData = QByteArray_constData(&digest);
        if (memcmp(actualData, expectedData, static_cast<size_t>(digestLen)) == 0)
            matched = true;
    }
    if (!matched)
        verifyResult = 1;

    QByteArray_destruct(&digest);
    QByteArray_destruct(&candidateBytes);
    return verifyResult;
}

} // namespace qunlocking

/* ---- MsvcStdString helper trio carved at file scope (NGOÀI qunlocking —
 * khớp ext decl tại PhysicalCracker.cpp:132-156, tương tự FUN_1403d2fd0 ở
 * AndroidBackupCracker.cpp:1235). ---- */

namespace {

struct MiuiStrSizePair {
    void    *data;      /* +0x00 */
    uint64_t size;      /* +0x08 */
};

} // namespace

/* [VA: 0x1403d8680 | MOBILeditForensic.exe.c:624571 | FUN_1403d8680] */
/* ============================================================================
 * Reconstructed: FUN_1403d8680 — so sánh bằng hai MsvcStdString (operator==):
 *                SSO-resolve data (capacity > 0xF → heap_ptr, else inline_buf);
 *                khác size → low byte 0; size == 0 → low byte 1; còn lại →
 *                memcmp(aData, bData, size) == 0 ở low byte. File scope theo
 *                PhysicalCracker.cpp:139.
 * Original unit: MiuiAppLockCracker.cpp (helper string — không có logger)
 * ========================================================================== */
longlong FUN_1403d8680(MsvcStdString *a, const MsvcStdString *b)
{
    const char *bData = (0xFULL < b->capacity) ? b->u.heap_ptr : b->u.inline_buf;
    const size_t aSize = static_cast<size_t>(a->size);
    const char *aData = (0xFULL < a->capacity) ? a->u.heap_ptr : a->u.inline_buf;

    const uint64_t highNoise = b->size & 0xFFFFFFFFFFFFFF00ULL;
    if (aSize != static_cast<size_t>(b->size))
        return static_cast<longlong>(highNoise);
    if (aSize == 0)
        return static_cast<longlong>(highNoise | 0x1ULL);

    const int cmp = memcmp(aData, bData, aSize);
    return static_cast<longlong>(cmp == 0 ? 1 : 0);
}

/* [VA: 0x1403d86d0 | MOBILeditForensic.exe.c:624601 | FUN_1403d86d0] */
/* ============================================================================
 * Reconstructed: FUN_1403d86d0 — nối hai MsvcStdString (`out = lhs + rhs`):
 *                kiểm tra tràn độ dài `0x7fffffffffffffff - lhsSize < rhsSize`
 *                (→ FUN_1400e7ad0), SSO-resolve hai nguồn, cấp phát inline
 *                (< 0x10, cap 0xF) hoặc heap (`(total | 0xF)` min 0x16, big
 *                32-byte-aligned path khi `cap + 1 > 0xFFF`), memcpy hai nửa +
 *                NUL-terminate, trả `out`. File scope theo PhysicalCracker.cpp:132.
 * Original unit: MiuiAppLockCracker.cpp (helper string — không có logger)
 * ========================================================================== */
void *FUN_1403d86d0(MsvcStdString *out, const void *lhsRaw, const void *rhsRaw)
{
    const MsvcStdString *lhs = static_cast<const MsvcStdString *>(lhsRaw);
    const MsvcStdString *rhs = static_cast<const MsvcStdString *>(rhsRaw);

    const uint64_t rhsSize = rhs->size;
    const uint64_t lhsSize = lhs->size;
    if (0x7FFFFFFFFFFFFFFFULL - lhsSize < rhsSize) {
        // WARNING: Subroutine does not return
        /* ext: MSVC std::string max_size length_error guard */
        ::FUN_1400e7ad0();
    }

    const char *lhsData =
        (0xFULL < lhs->capacity) ? lhs->u.heap_ptr : lhs->u.inline_buf;
    const char *rhsData =
        (0xFULL < rhs->capacity) ? rhs->u.heap_ptr : rhs->u.inline_buf;

    memset(out->u.inline_buf, 0, sizeof(out->u.inline_buf));
    const uint64_t totalSize = lhsSize + rhsSize;
    out->size = 0;
    uint64_t cap = 0xFULL;
    out->capacity = 0;
    char *dst = out->u.inline_buf;

    if (totalSize >= 0x10ULL) {
        char *heapBuf = nullptr;
        cap = totalSize | 0xFULL;
        if (cap < 0x8000000000000000ULL) {
            if (cap < 0x16ULL)
                cap = 0x16ULL;
            const uint64_t allocBytes = cap + 1ULL;
            if (allocBytes != 0ULL) {
                if (0xFFFULL < allocBytes) {
                    const uint64_t bigBytes = cap + 0x28ULL;
                    if (bigBytes <= allocBytes) {
                        // WARNING: Subroutine does not return
                        /* ext: MSVC big-alloc overflow guard */
                        ::FUN_1400eab20();
                    }
                    void *raw = ::FUN_140e361a4(static_cast<size_t>(bigBytes));
                    if (raw == nullptr) {
                        // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                    }
                    heapBuf = reinterpret_cast<char *>(
                        (reinterpret_cast<uintptr_t>(raw) + 0x27ULL) &
                        ~static_cast<uintptr_t>(0x1FULL));
                    reinterpret_cast<void **>(heapBuf)[-1] = raw;
                }
                else {
                    heapBuf = static_cast<char *>(
                        ::FUN_140e361a4(static_cast<size_t>(allocBytes)));
                }
            }
        }
        else {
            cap = 0x7FFFFFFFFFFFFFFFULL;
            const size_t maxBigBytes = static_cast<size_t>(0x8000000000000027ULL);
            void *raw = ::FUN_140e361a4(maxBigBytes);
            if (raw == nullptr) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            heapBuf = reinterpret_cast<char *>(
                (reinterpret_cast<uintptr_t>(raw) + 0x27ULL) &
                ~static_cast<uintptr_t>(0x1FULL));
            reinterpret_cast<void **>(heapBuf)[-1] = raw;
        }
        out->u.heap_ptr = heapBuf;
        dst = heapBuf;
    }

    out->size = totalSize;
    out->capacity = cap;
    memcpy(dst, lhsData, static_cast<size_t>(lhsSize));
    memcpy(dst + lhsSize, rhsData, static_cast<size_t>(rhsSize));
    dst[totalSize] = '\0';
    return out;
}

/* [VA: 0x1403d8820 | MOBILeditForensic.exe.c:624678 | FUN_1403d8820] */
/* ============================================================================
 * Reconstructed: FUN_1403d8820 — join 5 cặp {data, size} vào MsvcStdString `out`:
 *                khởi tạo SSO rỗng {0, 0, size=0, cap=0xF, buf[0]=0},
 *                resize(pair3->size, '\0') qua FUN_1403d2fd0, gọi
 *                FUN_1405db0c0(mode, pair3, pair4, outBuf, outSize, pair5,
 *                pair6, pair7), rồi resize(writtenLen, '\0') và trả `out`.
 *                File scope theo PhysicalCracker.cpp:154.
 * Original unit: MiuiAppLockCracker.cpp (helper string — không có logger)
 * ========================================================================== */
undefined8 *FUN_1403d8820(MsvcStdString *out, int mode, void *pair3Raw,
                          void *pair4Raw, void *pair5Raw, void *pair6Raw,
                          void *pair7Raw)
{
    const MiuiStrSizePair *pair3 = static_cast<const MiuiStrSizePair *>(pair3Raw);
    const MiuiStrSizePair *pair4 = static_cast<const MiuiStrSizePair *>(pair4Raw);
    const MiuiStrSizePair *pair5 = static_cast<const MiuiStrSizePair *>(pair5Raw);
    const MiuiStrSizePair *pair6 = static_cast<const MiuiStrSizePair *>(pair6Raw);
    const MiuiStrSizePair *pair7 = static_cast<const MiuiStrSizePair *>(pair7Raw);

    memset(out->u.inline_buf, 0, sizeof(out->u.inline_buf));
    out->size = 0;
    out->capacity = 0xFULL;
    out->u.inline_buf[0] = '\0';

    FUN_1403d2fd0(out, pair3->size, '\0');
    char *outBuf =
        (0xFULL < out->capacity) ? out->u.heap_ptr : out->u.inline_buf;

    const uint64_t finalLen = ::FUN_1405db0c0(
        mode,
        pair3->data, pair3->size,
        pair4->data, pair4->size,
        outBuf, out->size,
        pair5->data, pair5->size,
        pair6->data, pair6->size,
        pair7->data, pair7->size);
    FUN_1403d2fd0(out, finalLen, '\0');
    return reinterpret_cast<undefined8 *>(out);
}

