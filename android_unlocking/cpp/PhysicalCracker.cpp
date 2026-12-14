/*
 * PhysicalCracker.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\PhysicalCracker.cpp
 * Nguồn tái tạo: ../src/10_physical_verifier_modes_ref.c — 23 hàm:
 *   21 hàm mang marker `[VA: ...]` + 2 hàm REA-symbol
 *   (FUN_1403d9e00 = CPhysicalCracker_setupGpuBuffersAndArgs,
 *    FUN_1403dcf60 = CPhysicalCracker_verifyCandidateCpu — structs.h §7).
 * Subsystem: Android *physical* password verifier — 9 brute-force modes
 *   (structs.h §6 EAndroidPhysicalVerifyMode): TEE Gatekeeper HMAC-SHA256,
 *   FBE synthetic scrypt, spblob AES-GCM, FDE scrypt / RSA-2048; GPU OpenCL
 *   kernel setup + CPU fallback verifier.
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt được
 *   viết lại dạng C++ (RAII) nhưng giữ nguyên control flow, hằng số, literal
 *   và thứ tự vftable slot.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
 * ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1).
 * Bằng chứng layout: ../include/android_unlocking_structs.h §6/§7 +
 *   cpp/include/qunlocking/PhysicalCracker.h (vft slot map + member offsets
 *   +0x20/+0x28/+0x30/+0x38/+0x40).
 */

#include "qunlocking/PhysicalCracker.h"

#include <stdint.h>
#include <string.h>

struct QListData;        /* Qt5 QList backing data (opaque here) */

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT / OpenCL) ---- */

/* ext: MSVC CRT — operator new/delete + size guards (idiom MSVC x64) */
void *FUN_140e361a4(size_t size);              /* ext: operator new */
void  thunk_FUN_140e3676c(void *block);        /* ext: operator delete */
void  FUN_1400e7ad0(void);                      /* ext: _invalid_parameter_noinfo_noreturn */

/* ext: MSVC STL — vector destructor iterator (FUN_1403d8de0 destroy 5 QString) */
void _eh_vector_destructor_iterator_(void *vec, size_t elemSize,
                                    size_t elemCount,
                                    void (*elemDtor)(long long));

/* ext: QList machinery (Qt5 QListData — FUN_1403d8de0 dựng list 5 file .cl) */
void QListData_realloc(QListData *list, int minimumSize);
                                       /* ext: QListData::realloc (Ghidra render
                                        * class-qualified `QListData::realloc`) */
void FUN_1401108f0(QListData *list, int minimumSize);
                                       /* ext: QList grow — nhánh else của
                                        * capacity check trong FUN_1403d8de0 */
void FUN_14010cec0(QListData *list, void *elemSlot);
                                       /* ext: QList append 1 phần tử */
QString *QString_fromAscii_helper(const char *text, int size);
                                       /* ext: QString::fromAscii_helper — Ghidra
                                        * trả QTypedArrayData<>* (layout QString) */
extern void (*const QString_destructor_exref)(long long);
                                       /* ext: destructor symbol `~QString_exref`
                                        * (elem-dtor cho _eh_vector_destructor_iterator_) */

/* ext: free GPU-context map backing store — FUN_1403d20c0 carved ở unit 11
 * (AndroidBackupCracker.cpp; xem cpassword_cracker.h freeGpuContextMap).
 * Release idiom: ref@map+0x00; -1 = shared-null sentinel → skip free. */
void FUN_1403d20c0(void *mapData);

/* ext: OpenCL 1.2 entry points (real toolchain: <CL/cl.h>) — FUN_1403d8c50 /
 * FUN_1403d9e00 / FUN_1403dbd20. Ghidra drop tham số một số lời gọi
 * clReleaseMemObject/clReleaseCommandQueue; tái tạo theo slot tương ứng. */
void *clCreateBuffer(void *context, int flags, int64_t size, void *hostPtr,
                    int *errcode);
int   clSetKernelArg(void *kernel, uint argIndex, size_t argSize,
                    const void *argValue);
int   clEnqueueWriteBuffer(void *queue, void *mem, int blocking, size_t offset,
                          size_t size, const void *ptr, uint numEvents,
                          const void **waitList, void **eventList);
int   clReleaseMemObject(void *mem);
int   clReleaseCommandQueue(void *queue);

/* ext: MSVC std::string grow+append slow path — FUN_140305a70 (FUN_1403d8d30).
 * Ghidra: FUN_140305a70(str, addSize, <local_res8 chưa init>, src, srcSize);
 * tham số 3 là register noise. */
MsvcStdString *FUN_140305a70(MsvcStdString *str, uint64_t addSize,
                            uint64_t reservedNoise, const char *src,
                            uint64_t srcSize);

/* ext: FUN_14019fd10 — giải shared_ptr slot (&m_teeObject @+0x28) → raw
 * object ptr. UNKNOWN: cơ chế (virtual get / control-block indirection) —
 * chỉ thấy call-site rải trong tập carved (unit 02/08/10). */
longlong *FUN_14019fd10(longlong *teeObjectSlot);

/* ext: FUN_1403a5c80 — raw object → verifier-map handle (map cho
 * FUN_1403ec310 tra cứu theo key int). UNKNOWN: chi tiết. */
longlong *FUN_1403a5c80(longlong *rawObject);

/* carved ở unit khác — FUN_1403ec310: travers QMap tree theo key int, trả
 * params* (struct mode/size/string của verifier). Định nghĩa:
 * 02_ree_tee_orchestrator.c:3215 `undefined * FUN_1403ec310(longlong*, uint)`. */
void *FUN_1403ec310(longlong *map, uint keyInt);

/* ext: FUN_140412dc0 — UNKNOWN: không carve; call-site duy nhất trong tệp
 * này: FUN_1403d9610 dòng 603 — FUN_140412dc0(this, cặp {m_teeObject,
 * m_teeCtrl} trên stack, keyIndex, param_4). */
void FUN_140412dc0(longlong *self, void *teePair, uint keyIndex, undefined8 p4);

/* ext: FUN_14030e3d0 — UNKNOWN: append/resize n byte fill ch. Ghidra render
 * (str, n, noise, n, ch); call-site khác: 11_logical...c:712 (ch = param_3),
 * FUN_1403dcf60:2685 (n = 0x92). INFERRED: append(n, ch) — nhất quán với
 * FUN_1403d9be0 (nhánh capacity-đủ set size = oldSize + n = 0x40). */
void FUN_14030e3d0(MsvcStdString *str, uint64_t n, uint64_t reservedNoise,
                   uint64_t n2, char ch);

/* ext: FUN_1405e1990 — UNKNOWN: không tham số, trả undefined8; các call-site
 * check `(char)uVar5 == '\0'` (d9be0:819-820, dcf60:2689/2844/2875). */
undefined8 FUN_1405e1990(void);

/* ext: OpenSSL digest — giữ nguyên tên (STYLE_GUIDE §5). SHA512 dùng ở
 * d9be0/dcf60; SHA256 dùng ở dc6d0/dc9f0/dcf60. */
unsigned char *SHA512(const unsigned char *d, size_t n, unsigned char *md);
unsigned char *SHA256(const unsigned char *d, size_t n, unsigned char *md);

/* ext: OpenSSL — EVP_sha256 + HMAC (dc6d0/dc9f0). Ghidra render
 * HMAC(evpMd, key, keyLen, data, dataLen, md, mdLen); return không đọc. */
const void *EVP_sha256();
unsigned char *HMAC(const void *evp_md, const void *key, int keyLen,
                   const unsigned char *data, int dataLen, unsigned char *md,
                   int *mdLen);

/* ext: FUN_1403d86d0 — key derive → MsvcStdString out (dc6d0/dc9f0).
 * Definicion: 11_logical_backups_and_live_adb_ref.c. Call-site:
 * FUN_1403d86d0(out, params+0x60, param_2). INFERRED: chữ ký. */
void *FUN_1403d86d0(MsvcStdString *out, const void *paramsPlus0x60,
                   const void *extra);

/* ext: FUN_1403d8680 — so sánh 2 string → low-byte bool (dcf60 mode 8:
 * 2996 d8680(&local_a8, params+0x140); check (char)lVar5 == 0). Definicion:
 * 11_logical_backups_and_live_adb_ref.c:2513 — size khác → low byte 0;
 * size bằng 0 → low byte 1; còn lại → (memcmp == 0). INFERRED: chữ ký. */
longlong FUN_1403d8680(MsvcStdString *a, const MsvcStdString *b);

/* ext: pair {data, size} cho FUN_1403d8820 — Ghidra render pair slot là
 * 2 word liên tiếp (*param = data, param[1] = size). */
struct StrSizePair {
    void    *data;      /* +0x00 */
    uint64_t size;      /* +0x08 */
};

/* ext: FUN_1403d8820 — join 5 cặp {data, size} → MsvcStdString out
 * (dcf60 mode 6: 2752-2753 — spblob AES-GCM). Definicion:
 * 11_logical_backups_and_live_adb_ref.c:2619 — reset out SSO {0,0,0,0xf}
 * + data[0] = 0, FUN_1403d2fd0(out, pair3->size, '\0'), FUN_1405db0c0
 * (mode, 5 cặp {data,size} + outBuf/outSize), FUN_1403d2fd0(out, return,
 * '\0'), trả out. INFERRED: tên. */
undefined8 *FUN_1403d8820(MsvcStdString *out, int mode, StrSizePair *pair3,
                          StrSizePair *pair4, StrSizePair *pair5,
                          StrSizePair *pair6, StrSizePair *pair7);

/* ext: FUN_1403d2fd0 — append n byte fill ch vào string (dcf60 mode 6:
 * 2729 FUN_1403d2fd0(&local_c8, 0x20, '\0')); định nghĩa: 11_logical. */
void FUN_1403d2fd0(MsvcStdString *str, uint64_t n, char ch);

/* ext: FUN_14036d7c0 — append/resize n byte fill ch (dcf60 mode 8: 2984/
 * 2990 — 3-arg variant). INFERRED: cùng họ FUN_14030e3d0/FUN_1403d2fd0. */
void FUN_14036d7c0(MsvcStdString *str, uint64_t n, char ch);

/* ext: FUN_1405e14a0 — UNKNOWN (dcf60 mode 8: 2978-2979). Ghidra:
 * uVar10 = FUN_1405e14a0(params+0x160, params+0x180, &local_108, &local_c8)
 * — RSA-2048 decrypt/verify → std108 (0x100 block); check (char)uVar10 == 0. */
undefined8 FUN_1405e14a0(void *paramsPlus0x160, void *paramsPlus0x180,
                         void *out108, void *outC8);

/* ext: FUN_1400f48a0 / FUN_1400f47c0 — cleanup MsvcStdString (dcf60 mode 8:
 * 2998/3034 f48a0(&local_a8); 3037 f47c0(&local_e8, data, cap) — variant
 * free KHÁC header-word idiom). INFERRED: chữ ký. */
void FUN_1400f48a0(MsvcStdString *str);
void FUN_1400f47c0(MsvcStdString *str, char *data, uint64_t cap);

/* ext: QString::toUtf8 (dcf60 case 2..8) — Ghidra: pQVar9 = (QByteArray *)
 * QString::toUtf8(param_2); QByteArray → local_res8 (sret). INFERRED. */
void QString_toUtf8(QString *str, QByteArray *out);

/* ext: QByteArray::toStdString (dcf60) — Ghidra: puVar11 =
 * (undefined8 *)QByteArray::toStdString(pQVar9); ghi vào stack MsvcStdString
 * (sret). INFERRED: out = buffer caller, trả con trỏ out. */
MsvcStdString *QByteArray_toStdString(QByteArray *ba, MsvcStdString *out);

/* ext: QList copy ctor — FUN_140109840 (dcc10 2383). Ghidra:
 * FUN_140109840(&local_30, param_4) — copy QListData (ref-counted). */
void FUN_140109840(QListData **outList, const QListData *srcList);

/* ext: QListData accessors (Ghidra class-qualified — dcc10). */
int    QListData_size(QListData *list);          /* Ghidra: QListData::size */
bool   QListData_isEmpty(QListData *list);       /* Ghidra: QListData::isEmpty */
void **QListData_at(QListData *list, int i);    /* Ghidra: QListData::at —
                                                 * địa chỉ slot phần tử */
void   QListData_remove(QListData *list, int i);/* Ghidra: QListData::remove */
void   QListData_dispose(QListData *list);      /* Ghidra: QListData::dispose */

/* ext: QString copy-ctor + dtor (Ghidra: QString::QString / ~QString —
 * dcc10 2393/2394/2411/2456/2483). */
void QString_copyConstruct(void *dstQStr, const void *srcQStr);
void QString_destruct(void *qStr);

/* ext: .rdata literal (Ghidra symbol PTR_143021428) — QString::
 * fromAscii_helper(&PTR_143021428, 0) = QString rỗng (dcc10 2391). */
extern const char PTR_143021428;

/* ext: FUN_1403d14d0 — fallback verifier (mode ∉ {2,3} hoặc list còn phần
 * tử length < 0xd); dcc10 2380/2415. INFERRED: chữ ký (trả param_2). */
int *FUN_1403d14d0(longlong *self, int *result, int p3, QListData *list);

namespace qunlocking {

/* ext: Ghidra vftable symbols — FUN_1403d8930 ghi cả 3 khi merge base-ctor;
 * FUN_1403d8aa0/d8b70 reset vft về CPasswordCracker::vftable ở cuối dtor.
 * Tên Ghidra gốc: qunlocking::<Class>::vftable. */
extern const void *const CPasswordCracker_vftable;
extern const void *const CPhysicalCracker_vftable;
extern const void *const CGpuPasswordCracker_vftable;

/* Note: std__Ref_count_obj2_vftable, shared_null_exref, atomicIncUses,
 * atomicDecAndTestOld, and releaseSharedRef are provided by
 * qunlocking/cpassword_cracker.h (included via PhysicalCracker.h). */

namespace {

/* Ghidra (dtor FUN_1403d8aa0/d8b70, +0x20): release map d-pointer:
 *   ref = *(int32_t*)d;
 *   if (ref != 0) { if (ref == -1) → shared-null, skip free;
 *                   old = ref--; if (old != 1) skip free; }
 *   FUN_1403d20c0(d);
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
    FUN_1403d20c0(mapData);
}

} // namespace

/* ============================================================================
 * [VA: 0x1403d8930 | MOBILeditForensic.exe.c:624705 | FUN_1403d8930]
 * Reconstructed: qunlocking::CPhysicalCracker::CPhysicalCracker
 *                (complete-object ctor — inlined base CGpuPasswordCracker::vftable
 *                 first, then derived CPhysicalCracker::vftable)
 * Original unit: PhysicalCracker.cpp (Ghidra gán vftable =
 *                qunlocking::CGpuPasswordCracker::vftable rồi
 *                qunlocking::CPhysicalCracker::vftable)
 * Evidence:      android_unlocking_structs.h §6/§7 + PhysicalCracker.h layout
 *
 * Ghidra thân hàm:
 *   byte@+0x08 = 0; *this = CGpuPasswordCracker::vftable;
 *   qword@+0x0C = 0; dword@+0x14 = 0; byte@+0x18 = 1  (base member init)
 *   +0x20 = shared_null_exref (map d-pointer); *this = CPhysicalCracker::vftable;
 *   +0x28/+0x30 = 0; copy cặp shared_ptr teePair (atomic _Uses++ khi ctrl != 0);
 *   +0x38 = init->mode; m_key(+0x40) = copy-construct init->key;
 *   release teePair temp; ~QString(init->key).
 * ============================================================================ */
CPhysicalCracker::CPhysicalCracker(void *const *teePair,
                                   GpuCrackerInit *init)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* CPasswordCracker base member init (Ghidra verbatim — xen giữa các vft
     * write vì Ghidra merge base-ctor vào complete-object ctor). */
    m_baseFlag08 = 0;                              /* +0x08 */
    *vftSlot = CGpuPasswordCracker_vftable;        /* compiler-set vftable */
    m_baseField0C = 0;                             /* +0x0c (qword) */
    m_baseField14 = 0;                             /* +0x14 (dword) */
    m_baseReady18 = 1;                             /* +0x18 */

    /* CPhysicalCracker member init: map d-pointer = shared-null sentinel. */
    m_mapData = shared_null_exref;                  /* +0x20 */

    *vftSlot = CPhysicalCracker_vftable;           /* base ctor — Ghidra symbol */
    m_teeObject = nullptr;                         /* +0x28 (param_1[5] = 0) */
    m_teeCtrl = nullptr;                           /* +0x30 (param_1[6] = 0) */

    /* copy std::shared_ptr teePair {object, controlBlock} — atomic _Uses++
     * khi control block != 0 (Ghidra: LOCK(); ++*(int*)(ctrl+8); UNLOCK()). */
    if (teePair[1] != nullptr)
        atomicIncUses(teePair[1]);
    m_teeObject = teePair[0];                      /* param_1[5] = *param_2 */
    m_teeCtrl = teePair[1];                        /* param_1[6] = param_2[1] */

    m_mode = init->mode;                           /* +0x38 = *param_3 */

    /* Ghidra: QString::QString((QString*)(param_1 + 8), (QString*)(param_3 + 2))
     * — copy-construct m_key (+0x40) từ init->key (+0x08 của aggregate). */
    m_key = init->key;

    /* Ghidra tail: release cặp temp param_2 (shared_ptr truyền by-value):
     * _Uses--; old==1 → ctrl vft[0] (destroy); _Weak--; old==1 → ctrl vft[1]
     * (dispose). */
    releaseSharedRef(teePair[1]);

    /* Ghidra: QString::~QString((QString *)(param_3 + 2)) — destroy key tạm
     * của aggregate init (INFERRED: init bị ctor consume). */
    init->key.~QString();
}

/* ============================================================================
 * [VA: 0x1403d8a10 | MOBILeditForensic.exe.c:624758 | FUN_1403d8a10]
 * Reconstructed: destroyHmacKeyBlockPair — destroy cặp QByteArray {ipad, opad}
 *                tại +0x00 / +0x08. INFERRED: key-block pair do
 *                FUN_1403d8ef0 / FUN_1403d9210 dựng (out[0]/out[1] tại
 *                param_2 / param_2+8 — xem §d8ef0 bên dưới).
 * Original unit: PhysicalCracker.cpp (§4.2: không có logger — dtor helper)
 * Ghidra: QByteArray::~QByteArray(param_1 + 8); QByteArray::~QByteArray(param_1);
 *   (thứ tự: second rồi first — giữ nguyên).
 * ============================================================================ */
void destroyHmacKeyBlockPair(void *pair)
{
    QByteArray *second = reinterpret_cast<QByteArray *>(
        reinterpret_cast<char *>(pair) + 8);       /* param_1 + 8 */
    QByteArray *first = reinterpret_cast<QByteArray *>(pair);

    second->~QByteArray();                          /* Ghidra verbatim */
    // WARNING: Could not recover jumptable at 0x0001403d8a2b. Too many branches
    // WARNING: Treating indirect jump as call
    first->~QByteArray();                           /* Ghidra verbatim */
}

/* ============================================================================
 * [VA: 0x1403d8a50 | MOBILeditForensic.exe.c:624770 | FUN_1403d8a50]
 * Reconstructed: releaseSharedPairControl — nhả control block của cặp
 *                shared_ptr {object, controlBlock} nhận theo địa chỉ
 *                (Ghidra: param_1 = địa chỉ pair, đọc pair[1] = ctrl).
 *                INFERRED: release cho temp pair dùng ở các call-site ngoài
 *                tập carved (ctor/dtor trong tệp này inline cùng idiom).
 * Original unit: PhysicalCracker.cpp (§4.2: không có logger)
 * ============================================================================ */
void releaseSharedPairControl(void *const *pair)
{
    /* Ghidra: plVar4 = *(longlong **)(param_1 + 8) — control block = pair[1] */
    releaseSharedRef(pair[1]);
}

/* ============================================================================
 * [VA: 0x1403d8aa0 | MOBILeditForensic.exe.c:624803 | FUN_1403d8aa0]
 * Reconstructed: qunlocking::CPhysicalCracker::~CPhysicalCracker (vft [0] +0x00)
 * Original unit: PhysicalCracker.cpp (Ghidra reset vft =
 *                qunlocking::CPhysicalCracker::vftable rồi
 *                qunlocking::CPasswordCracker::vftable)
 * Evidence:      PhysicalCracker.h layout (+0x20 map / +0x28..+0x30 shared_ptr /
 *                +0x40 QString) — thứ tự destroy là bằng chứng layout.
 *
 * Ghidra thân hàm:
 *   *this = CPhysicalCracker::vftable;
 *   QString::~QString(+0x40); release ctrl pair[+0x30] (atomic _Uses/_Weak);
 *   release map d-pointer @+0x20 (ref idiom + FUN_1403d20c0);
 *   *this = CPasswordCracker::vftable (base dtor tail).
 * ============================================================================ */
CPhysicalCracker::~CPhysicalCracker()
{
    const void **vftSlot = reinterpret_cast<const void **>(this);

    *vftSlot = CPhysicalCracker_vftable;          /* Ghidra: *param_1 = ... */

    /* Ghidra: QString::~QString((QString *)(param_1 + 8)) — m_key @+0x40 */
    m_key.~QString();

    /* Ghidra: plVar4 = (longlong *)param_1[6] = m_teeCtrl @+0x30 — release
     * control block (idiom atomic _Uses/_Weak trong releaseSharedRef). */
    releaseSharedRef(m_teeCtrl);

    /* Ghidra: piVar2 = (int *)param_1[4] = m_mapData @+0x20 — release map
     * d-pointer (ref@+0x00; -1 = shared-null → FUN_1403d20c0). */
    releaseMapDataRef(m_mapData);

    *vftSlot = CPasswordCracker_vftable;          /* base dtor tail */
}

/* ============================================================================
 * [VA: 0x1403d8b40 | MOBILeditForensic.exe.c:624850 | FUN_1403d8b40]
 * Reconstructed: refCountObjDeletingDtorThunk — INFERRED: scalar-deleting-dtor
 *                thunk cho control block std::_Ref_count_obj2<>: reset vft về
 *                _Ref_count_obj2::vftable rồi operator delete nếu flag bit0.
 *                Không thấy caller trong tập carved — giữ nguyên thân hàm.
 * Original unit: PhysicalCracker.cpp (§4.2/§4.3: thunk không có logger)
 * Ghidra: *param_1 = std::_Ref_count_obj2<>::vftable;
 *         if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1); return param_1;
 * ============================================================================ */
void *refCountObjDeletingDtorThunk(void *block, uint64_t flags)
{
    *reinterpret_cast<const void **>(block) = std__Ref_count_obj2_vftable;
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(block);               /* ext: operator delete */
    return block;
}

/* ============================================================================
 * [VA: 0x1403d8b70 | MOBILeditForensic.exe.c:624862 | FUN_1403d8b70]
 * Reconstructed: qunlocking::CPhysicalCracker::physicalCrackerDeletingDtor
 *                (vft [1] +0x08 — scalar deleting dtor body)
 * Original unit: PhysicalCracker.cpp (§4.3: dtor thunk không có logger)
 * Evidence:      PhysicalCracker.h vft slot map ([1] = scalar deleting dtor;
 *                tail `if (flags & 1) operator delete(this)`).
 * Ghidra: thân hàm giống hệt ~CPhysicalCracker (FUN_1403d8aa0) cộng thêm
 *   `if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1);` ở cuối.
 * ============================================================================ */
void CPhysicalCracker::physicalCrackerDeletingDtor(uint32_t flags)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);

    *vftSlot = CPhysicalCracker_vftable;

    m_key.~QString();                             /* Ghidra: QString::~QString */
    releaseSharedRef(m_teeCtrl);                   /* +0x30 */
    releaseMapDataRef(m_mapData);                  /* +0x20 */

    *vftSlot = CPasswordCracker_vftable;          /* base dtor tail */

    /* Ghidra: if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1) */
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(this);                /* ext: operator delete */
}

/* ============================================================================
 * [VA: 0x1403d8c30 | MOBILeditForensic.exe.c:624912 | FUN_1403d8c30]
 * Reconstructed: callVftSlot2DeletingThunk — INFERRED: gọi vft slot [2] (+0x10)
 *                với flag 1 (deleting-dtor thunk family — cùng idiom d2000/d70d0
 *                ở unit 11, xem cpassword_cracker.h callVftSlot2WithFlag).
 * Original unit: PhysicalCracker.cpp (§4.3: thunk không có logger)
 * Ghidra: if (param_1 != 0) (**(code **)(*param_1 + 0x10))(param_1, 1);
 * ============================================================================ */
void callVftSlot2DeletingThunk(void *block)
{
    if (block == nullptr)
        return;

    // WARNING: Could not recover jumptable at 0x0001403d8c3d. Too many branches
    // WARNING: Treating indirect jump as call
    void *vft = *reinterpret_cast<void **>(block);
    void (**slot2)(void *, int) = reinterpret_cast<void (**)(void *, int)>(
        reinterpret_cast<char *>(vft) + 0x10);
    (*slot2)(block, 1);
}

/* ============================================================================
 * [VA: 0x1403d8c50 | MOBILeditForensic.exe.c:624926 | FUN_1403d8c50]
 * Reconstructed: releaseGpuContextResources — nhả tài nguyên OpenCL của
 *                GPU-context object: 13 slot cl_mem @+0x18..+0x78 (descending)
 *                + cl_command_queue @+0x10. INFERRED: destructor tài nguyên
 *                của object GPU-context được lưu trong map @+0x20 (slot
 *                {object, controlBlock} do FUN_1403d9e00/FUN_1403cd1c0 dựng).
 * Original unit: PhysicalCracker.cpp (§4.2: không có logger — cleanup helper)
 * Ghidra: 14 lần `if (*(longlong*)(param_1 + off) != 0) clReleaseMemObject()`
 *   (off = 0x78,0x70,...,0x18 giảm dần) rồi `if (+0x10 != 0)
 *   clReleaseCommandQueue(); return;`. Ghidra drop tham số các lời gọi
 *   clRelease* — suy theo slot tại mỗi offset.
 * ============================================================================ */
void releaseGpuContextResources(void *gpuContext)
{
    char *base = reinterpret_cast<char *>(gpuContext);
    void **slotAt;

#define RELEASE_CL_MEM(off)                                       \
    slotAt = reinterpret_cast<void **>(base + (off));             \
    if (*slotAt != nullptr)                                        \
        clReleaseMemObject(*slotAt);            /* Ghidra drop arg */

    RELEASE_CL_MEM(0x78)
    RELEASE_CL_MEM(0x70)
    RELEASE_CL_MEM(0x68)
    RELEASE_CL_MEM(0x60)
    RELEASE_CL_MEM(0x58)
    RELEASE_CL_MEM(0x50)
    RELEASE_CL_MEM(0x48)
    RELEASE_CL_MEM(0x40)
    RELEASE_CL_MEM(0x38)
    RELEASE_CL_MEM(0x30)
    RELEASE_CL_MEM(0x28)
    RELEASE_CL_MEM(0x20)
    RELEASE_CL_MEM(0x18)

#undef RELEASE_CL_MEM

    slotAt = reinterpret_cast<void **>(base + 0x10);
    if (*slotAt != nullptr) {
        clReleaseCommandQueue(*slotAt);           /* Ghidra drop arg */
        return;
    }
}

/* ============================================================================
 * [VA: 0x1403d8d30 | MOBILeditForensic.exe.c:624977 | FUN_1403d8d30]
 * Reconstructed: msvcStringAppend — MSVC std::string::append(const std::string&)
 *                trên layout MsvcStdString (common_ghidra_types.h):
 *                +0x00 data (SSO inline khi capacity ≤ 0xF), +0x10 size,
 *                +0x18 capacity. Fast path inline (còn chỗ) + slow path
 *                FUN_140305a70 (grow + append).
 * Original unit: PhysicalCracker.cpp (§4.2: không có logger — string helper)
 * Evidence:      call-site FUN_1403dcf60 mode 6 (dòng 2686): append string
 *                params+0xC0 vào local_e8 — đúng ngữ nghĩa append(string).
 * ============================================================================ */
MsvcStdString *msvcStringAppend(MsvcStdString *dst, const MsvcStdString *src)
{
    /* Ghidra: _Size = param_2[2] — size nguồn. */
    const uint64_t addSize = src->size;

    /* Ghidra: if (0xf < (ulonglong)param_2[3]) param_2 = *param_2 —
     * data nguồn = heap_ptr khi capacity > 0xF, ngược lại inline_buf (SSO). */
    const char *srcData = (src->capacity > 0xF)
                        ? src->u.heap_ptr
                        : src->u.inline_buf;

    /* Ghidra: lVar1 = param_1[2] — size đích hiện tại. */
    const uint64_t oldSize = dst->size;

    /* Ghidra: if (_Size <= (ulonglong)(param_1[3] - lVar1)) — còn chỗ trong
     * buffer hiện tại (capacity - size ≥ addSize). */
    if (addSize <= dst->capacity - oldSize) {
        dst->size = addSize + oldSize;            /* param_1[2] = _Size + lVar1 */
        char *dstData = (dst->capacity > 0xF)
                      ? dst->u.heap_ptr            /* param_1[3] > 0xF → *param_1 */
                      : dst->u.inline_buf;
        memmove(dstData + oldSize, srcData, static_cast<size_t>(addSize));
        dstData[oldSize + addSize] = '\0';        /* NUL terminate */
        return dst;
    }

    /* Slow path — grow rồi append (Ghidra: FUN_140305a70(param_1,_Size,
     * (ulonglong)local_res8,param_2,_Size); local_res8 = register noise). */
    return FUN_140305a70(dst, addSize, 0, srcData, addSize);
}

/* ============================================================================
 * [VA: 0x1403d8de0 | MOBILeditForensic.exe.c:625006 | FUN_1403d8de0]
 * Reconstructed: buildKernelSourceList — dựng QList 5 QString tên file OpenCL
 *                kernel: "utils.cl", "sha.cl", "pbkdf2.cl", "scrypt.cl",
 *                "androidPhysical.cl" (literal verbatim). INFERRED: danh sách
 *                source cho clCreateProgramWithSource trong FUN_1403d9e00
 *                (GPU program path).
 * Original unit: PhysicalCracker.cpp (§4.2: không có logger)
 * Ghidra: FUN_1403d8de0(undefined8 param_1, QListData *param_2) — param_1
 *   không được đọc (sret/register noise). Thân hàm: 5× QString::fromAscii_helper
 *   vào 5 slot stack liên tiếp (local_30..local_10, stride 8); out dptr =
 *   shared_null_exref; capacity check trên sentinel → QListData::realloc(out,5)
 *   hoặc FUN_1401108f0(out,5); do/while FUN_14010cec0 append từng slot tới
 *   sentinel stack; _eh_vector_destructor_iterator_(5 QString, ~QString_exref).
 * ============================================================================ */
QListData *buildKernelSourceList(QListData *outList)
{
    /* 5 kernel source files — literal verbatim (size = độ dài ASCII). */
    QTypedArrayData *files[5] = {
        QString_fromAscii_helper("utils.cl", 8),
        QString_fromAscii_helper("sha.cl", 6),
        QString_fromAscii_helper("pbkdf2.cl", 9),
        QString_fromAscii_helper("scrypt.cl", 9),
        QString_fromAscii_helper("androidPhysical.cl", 0x12),
    };

    /* Ghidra: pcVar1 = shared_null_exref; *(code**)param_2 = shared_null_exref;
     * rồi capacity-check đọc trường của sentinel:
     *   if (*(int*)(pcVar1+4) < 5) { if (*(uint*)pcVar1 < 2)
     *       QListData::realloc(param_2,5); else FUN_1401108f0(param_2,5); }
     * UNKNOWN: semantics trường ref/alloc của QListData sentinel — giữ nguyên
     * cả hai nhánh + điều kiện như Ghidra. */
    void *const sentinel = shared_null_exref;
    *reinterpret_cast<void **>(outList) = sentinel;
    if (*reinterpret_cast<int *>(reinterpret_cast<char *>(sentinel) + 4) < 5) {
        if (*reinterpret_cast<uint32_t *>(sentinel) < 2) {
            QListData_realloc(outList, 5);         /* Ghidra: QListData::realloc */
        }
        else {
            FUN_1401108f0(outList, 5);             /* ext: QList grow nhánh else */
        }
    }

    /* Ghidra: pQVar2 = (QString*)&local_30; do { FUN_14010cec0(param_2,pQVar2);
     * pQVar2 += 8; } while (pQVar2 != &stack0xfffffffffffffff8);
     * — lặp đúng 5 lần trên 5 slot QString liên tiếp ⇒ fold thành vòng for. */
    for (int i = 0; i < 5; ++i)
        FUN_14010cec0(outList, &files[i]);

    /* Ghidra: _eh_vector_destructor_iterator_(&local_30, 8, 5, ~QString_exref)
     * — destroy 5 QString tạm. */
    _eh_vector_destructor_iterator_(files, 8, 5, QString_destructor_exref);
    return outList;
}

namespace {

/* INFERRED helper đọc trường params* (kết quả FUN_1403ec310) theo byte-offset.
 * Ghidra render `*(longlong *)(puVar4 + k)` với puVar4 là undefined4*
 * (offset byte = 4k) hoặc `*(ulonglong *)(puVar6 + k)` với puVar6 = undefined*. */
int64_t paramsI64(const char *params, int byteOffset)
{
    return *reinterpret_cast<const int64_t *>(params + byteOffset);
}

int32_t paramsI32(const char *params, int byteOffset)
{
    return *reinterpret_cast<const int32_t *>(params + byteOffset);
}

/* ext: QCryptographicHash::hash wrapper — Ghidra render nhánh else (379-381):
 * AVar3 = fromStdString(key); hash(local_48, (Algorithm)AVar3); keyBlock =
 * digest. Slot dữ liệu (local_48, không thấy init) bị gấp vào tham số
 * Algorithm — cùng idiom hashRotDigest (AndroidDecryptPlatform.cpp:55-62).
 * UNKNOWN: digest. INFERRED: SHA512 — keyBlock sau chuẩn hoá phải đủ 0x40
 * byte cho vòng XOR 0x5c/0x36 bên dưới. */
QByteArray hashHmacKeyDigest(const QByteArray &keyBytes)
{
    /* UNKNOWN: QCryptographicHash::hash(keyBytes, <Algorithm>) */
    return keyBytes;
}

} // namespace

/* ============================================================================
 * [VA: 0x1403d8ef0 | MOBILeditForensic.exe.c:625043 | FUN_1403d8ef0]
 * Reconstructed: buildHmacKeyBlockPair — dựng cặp key-block HMAC {ipad, opad}:
 *                chuẩn hoá key về 0x40 byte (zero-pad nếu size < 0x41, nếu
 *                không hash), XOR 0x5c/0x36, append key/pad, pad bội 4, rồi
 *                repeat `repeat` lần vào out[0]/out[1].
 *                INFERRED: tên + chữ ký; param_1 = this (đọc +0x28 m_teeObject,
 *                +0x40 m_key — Ghidra render param_1 là longlong scalar).
 * Original unit: PhysicalCracker.cpp
 * Evidence:      call-site FUN_1403d9e00 — dòng 1011 (padSize 0xc), 1155
 *                (0x20), 1344 (0x40); local_88 = cặp QByteArray out,
 *                local_res8 = số lần lặp. Hằng 0x5c/0x36 = ipad/opad HMAC.
 * ============================================================================ */
QByteArray *buildHmacKeyBlockPair(CPhysicalCracker *self, QByteArray *outPair,
                                 uint repeat, int padSize)
{
    /* ---- prologue tra cứu (Ghidra 362-369) ---- */
    uint64_t repeatU = repeat;               /* uVar10 = (ulonglong)param_3 */
    /* Ghidra 364: local_res10 = param_2 — dead store: slot local_res10 được
     * default-construct lại làm opad accumulator ở dòng 396 (ghi đè). */

    longlong *teeRaw = FUN_14019fd10(reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *map = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    char *params = reinterpret_cast<char *>(FUN_1403ec310(map, keyIndex));

    /* INFERRED: slot basic_string local_40 ≈ HMAC key string tại params+0x40
     * (ptr@+0x40, size@+0x50, cap@+0x58 — đồng dạng params-string ở dc6d0/
     * dc9f0). Ghidra không thấy init slot ⇒ giữ nguyên lời gọi
     * fromStdString theo từng call-site 371/379/403/409. */
    MsvcStdString *keyString = reinterpret_cast<MsvcStdString *>(params + 0x40);

    /* ---- chuẩn hoá key về 0x40 byte (Ghidra 370-384) ---- */
    QByteArray keyBlock;                     /* Ghidra: local_res8 */
    if (static_cast<uint64_t>(paramsI64(params, 0x50)) < 0x41) {
        /* key < 0x41 byte → zero-pad tới 0x40 */
        keyBlock = QByteArray::fromStdString(*keyString);         /* Ghidra 371-372 */
        QByteArray nulPad(static_cast<int>(0x40 - keyBlock.size()), '\0');
                                              /* Ghidra 374-375: QByteArray(
                                               * local_40, 0x40-size, '\0') */
        keyBlock.append(nulPad);               /* Ghidra 376 */
        /* Ghidra 373/384: ~QByteArray(local_40) — RAII */
    }
    else {
        /* key ≥ 0x41 byte → hash (Ghidra 379-381) */
        keyBlock = hashHmacKeyDigest(QByteArray::fromStdString(*keyString));
        /* Ghidra 382: ~QByteArray(local_48) — RAII */
    }

    /* ---- ipad block (Ghidra 385-395) ---- */
    QByteArray ipad;                        /* Ghidra: local_60 */
    for (int i = 0; i < 0x40; ++i) {
        /* Ghidra: QByteRef = operator[](keyBlock, idx); append(char ^ 0x5c).
         * UNKNOWN: Ghidra render index là (int)local_40 (slot confusion với
         * string slot); counter thật là iVar9 → fold về i. */
        ipad.append(static_cast<char>(keyBlock[i] ^ 0x5c));
    }
    QByteArray nul32(0x20, '\0');            /* Ghidra 393: QByteArray(local_40, 0x20,'\0') */
    ipad.append(nul32);                      /* Ghidra 394 */
    /* Ghidra 395: ~QByteArray(local_40) — RAII */

    /* ---- opad block (Ghidra 396-420) ---- */
    QByteArray opad;                          /* Ghidra: &local_res10 —
                                              * default-ctor ghi đè dead store */
    for (int i = 0; i < 0x40; ++i)           /* Ghidra 397-402: ^ 0x36 */
        opad.append(static_cast<char>(keyBlock[i] ^ 0x36));

    opad.append(QByteArray::fromStdString(*keyString));  /* Ghidra 403-404 */
    /* Ghidra 405: ~QByteArray(local_40) — RAII */
    QByteArray padBlock(padSize, '\0');       /* Ghidra 406-408: QByteArray(
                                              * local_40, param_4, '\0') */
    opad.append(padBlock);                   /* Ghidra 407 */
    /* Ghidra 408: ~QByteArray(local_40) — RAII */
    opad.append(QByteArray::fromStdString(*keyString));  /* Ghidra 409-410 */
    /* Ghidra 411: ~QByteArray(local_40) — RAII */

    /* Ghidra verbatim 412-420: pad bội 4 — idiom size & 0x80000003 + sign-fix
     * (uVar2 = (uVar2 - 1 | ~3) + 1 khi (int)uVar2 < 0), append NUL(4-uVar2)
     * khi uVar2 != 0. */
    uint32_t uVar2 = static_cast<uint32_t>(opad.size()) & 0x80000003;
    if (static_cast<int32_t>(uVar2) < 0)
        uVar2 = (uVar2 - 1 | 0xFFFFFFFC) + 1;
    if (uVar2 != 0) {
        QByteArray alignPad(static_cast<int>(4 - uVar2), '\0');
        opad.append(alignPad);                   /* Ghidra 417-418 */
        /* Ghidra 419: ~QByteArray(local_40) — RAII */
    }

    /* ---- repeat vào out pair (Ghidra 421-431) ---- */
    QByteArray out0;                        /* Ghidra: local_50 */
    QByteArray out1;                        /* Ghidra: local_58 */
    if (0 < static_cast<int32_t>(repeat)) {
        do {
            out0.append(ipad);
            out1.append(opad);
            --repeatU;                          /* uVar10 = uVar10 - 1 */
        } while (repeatU != 0);
    }
    outPair[0] = out0;   /* Ghidra 430: QByteArray::QByteArray(param_2, local_50) */
    outPair[1] = out1;   /* Ghidra 431: QByteArray::QByteArray(param_2 + 8, local_58) */
    /* Ghidra 432-436: ~local_58/~local_50/~opad/~ipad/~keyBlock — RAII */
    return outPair;
}

/* ============================================================================
 * [VA: 0x1403d9210 | MOBILeditForensic.exe.c:625145 | FUN_1403d9210]
 * Reconstructed: buildRepeatedKeyBlock — key-block = keyBytes + NUL(padSize)
 *                + pad bội 4, repeat `repeat` lần vào *out (một QByteArray).
 *                INFERRED: tên + chữ ký; param_1 = this (đọc +0x28/+0x40).
 * Original unit: PhysicalCracker.cpp
 * Evidence:      call-site FUN_1403d9e00 — dòng 1149 (padSize 0xc), 1484
 *                (0x40); local_res18 = out; local_res8 = số lần lặp.
 *                Idiom align-4 giống FUN_1403d8ef0 nhưng dùng insert(size,..).
 * ============================================================================ */
QByteArray *buildRepeatedKeyBlock(CPhysicalCracker *self, QByteArray *out,
                                 uint repeat, int padSize)
{
    uint64_t repeatU = repeat;              /* uVar6 = (ulonglong)param_3 */
    /* Ghidra 457: local_res10 = param_2 — dead store (slot không đọc lại). */

    longlong *teeRaw = FUN_14019fd10(reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *map = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    /* Ghidra 461: kết quả FUN_1403ec310 không được đọc trong render.
     * INFERRED: slot basic_string local_28 (không thấy init) ≈ HMAC key
     * string tại params+0x40 — cùng idiom FUN_1403d8ef0. */
    char *params = reinterpret_cast<char *>(FUN_1403ec310(map, keyIndex));
    MsvcStdString *keyString = reinterpret_cast<MsvcStdString *>(params + 0x40);

    QByteArray padBlock(padSize, '\0');               /* Ghidra 462: local_20 */
    QByteArray keyBytes = QByteArray::fromStdString(*keyString); /* Ghidra 463 */
    QByteArray keyBlock(keyBytes);                    /* Ghidra 464: local_30 */
    keyBlock.append(padBlock);                         /* Ghidra 465 */
    /* Ghidra 466: QByteArray(&local_res8, pQVar4) — copy vào slot keyBlock;
     * Ghidra 467-469: ~local_30/~local_28/~local_20 — RAII. */

    /* Ghidra verbatim 470-476: pad bội 4 (idiom giống FUN_1403d8ef0) — ở đây
     * insert tại position = size (tương đương append). */
    uint32_t uVar1 = static_cast<uint32_t>(keyBlock.size()) & 0x80000003;
    if (static_cast<int32_t>(uVar1) < 0)
        uVar1 = (uVar1 - 1 | 0xFFFFFFFC) + 1;
    if (uVar1 != 0)
        keyBlock.append(QByteArray(static_cast<int>(4 - uVar1), '\0'));

    *out = QByteArray();                               /* Ghidra 477:
                                                       * QByteArray::QByteArray(param_2) */
    if (0 < static_cast<int32_t>(repeat)) {
        do {
            out->append(keyBlock);                     /* Ghidra 480 */
            --repeatU;
        } while (repeatU != 0);
    }
    /* Ghidra 484: ~QByteArray(&local_res8) — RAII */
    return out;
}

/* ============================================================================
 * [VA: 0x1403d9370 | MOBILeditForensic.exe.c:625194 | FUN_1403d9370]
 * Reconstructed: computeGpuBufferSize — ước lượng kích thước buffer GPU theo
 *                mode: công thức X = params[0x30] + 0xC4 +
 *                (params[0x08] + params[0x18] + 1) * params[0x10] * 0x80;
 *                mode 2/3/4/5/7 trả size, mode 0/6/8/9/unknown → qWarning
 *                + return 1. INFERRED: tên; không có call-site trong tập
 *                carved; mode-set {2,3,4,5,7} trùng dc4f0 (GPU-supported) và
 *                dbd20/d9e00 (GPU kernel path).
 * Original unit: PhysicalCracker.cpp (QMessageLogger lines 0x168=360,
 *                0x16e=366, 0x172=370, 0x176=374, 0x17a=378 — QtMsgType 2)
 * Evidence:      Ghidra 499-505: FUN_14019fd10/FUN_1403a5c80/toInt/FUN_1403ec310
 *                + công thức X; puVar4 = undefined4* nên offset byte = 4k.
 * ============================================================================ */
longlong computeGpuBufferSize(CPhysicalCracker *self)
{
    longlong *teeRaw = FUN_14019fd10(reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *map = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    char *params = reinterpret_cast<char *>(FUN_1403ec310(map, keyIndex));

    /* Ghidra verbatim 503-505:
     * lVar2 = *(longlong*)(puVar4+0xc) + 0xc4
     *       + (*(longlong*)(puVar4+2) + *(longlong*)(puVar4+6) + 1)
     *       * *(longlong*)(puVar4+4) * 0x80; */
    const int64_t x = paramsI64(params, 0x30) + 0xC4 +
        (paramsI64(params, 0x08) + paramsI64(params, 0x18) + 1) *
        paramsI64(params, 0x10) * 0x80;

    switch (paramsI32(params, 0x00)) {        /* switch(*puVar4) — mode */
    case 0:
        /* QMessageLogger — PhysicalCracker.cpp:374 (QtMsgType 2) */
        qWarning() << "Unsupported brute force option";
        break;
    case 2:
        return paramsI64(params, 0x70) + 0xC0;
    case 3:
        return paramsI64(params, 0x70) + 0xE0 + paramsI64(params, 0x90);
    case 4:
        return paramsI64(params, 0x70) + 0xF4 + x;
    case 5:
        return paramsI64(params, 0x90) + 0x114 + paramsI64(params, 0x70) + x;
    case 6:
        /* QMessageLogger — PhysicalCracker.cpp:360 (QtMsgType 2) */
        qWarning() << "FbeSyntheticWithoutGatekeeper is not supported";
        break;
    case 7:
        return x + 0x14;
    case 8:
        /* QMessageLogger — PhysicalCracker.cpp:366 (QtMsgType 2) */
        qWarning() << "FdeScryptKeymaster is not supported";
        break;
    case 9:
        /* QMessageLogger — PhysicalCracker.cpp:370 (QtMsgType 2) */
        qWarning() << "FdePbkdf2 is not supported";
        /* Ghidra: case 9 không có break — rơi xuống tail dưới. */
        /* fallthrough */
    default:
        /* Ghidra render default có bản copy tail inline (520-524) — cùng idiom. */
        /* QMessageLogger — PhysicalCracker.cpp:378 (QtMsgType 2) */
        qWarning() << "Unknown brute force option";
        /* Ghidra tail verbatim 557-561:
         *   if (local_res8 == 0) return 1;
         *   (**(code **)*local_res8)(local_res8, 1);  // vft[0] + flag 1
         *   return 1;
         * — release logger stream object (QTextStream); folded vào
         * QMessageLogger temporary (RAII). */
        return 1;
    }
    /* Ghidra tail verbatim 557-561 (case 0/6/8/9 break tới đây):
     * if (local_res8 == 0) return 1;
     * (**(code **)*local_res8)(local_res8, 1);  // vft[0] + flag 1 — release
     * logger stream; folded vào QMessageLogger temporary (RAII). */
    return 1;
}

/* ============================================================================
 * [VA: 0x1403d9610 | MOBILeditForensic.exe.c:625271 | FUN_1403d9610]
 * Reconstructed: initBruteForceParams — nếu map handle == 0 → qWarning
 *                "No AndroidDecrypt"; nếu không: tra params theo
 *                m_key.toUInt(10); mode != 1 → atomic _Uses++ trên m_teeCtrl
 *                + copy cặp shared_ptr + FUN_140412dc0 + dịch flags word
 *                params+0x04 → this+0x0C (m_baseField0C); switch mode:
 *                1..8 → return 1; 0/9/unknown → qWarning.
 *                INFERRED: tên; không có call-site trong tập carved.
 * Original unit: PhysicalCracker.cpp (QMessageLogger lines 0x38=56, 0x4f=79,
 *                0x53=83, 0x57=87 — QtMsgType 2)
 * ============================================================================ */
ulonglong initBruteForceParams(CPhysicalCracker *self, undefined8 param_2,
                              undefined8 param_3, undefined8 param_4)
{
    /* Ghidra 580-582: lVar4 = FUN_1403a5c80(FUN_14019fd10(&m_teeObject));
     * if (lVar4 == 0) → "No AndroidDecrypt". */
    longlong *teeMap = FUN_1403a5c80(
        FUN_14019fd10(reinterpret_cast<longlong *>(&self->m_teeObject)));

    if (teeMap == nullptr) {
        /* QMessageLogger — PhysicalCracker.cpp:56 (QtMsgType 2) */
        qWarning() << "No AndroidDecrypt";
        /* Ghidra 587: pQVar6 = QTextStream::operator<<(...) — folded vào
         * qWarning() (xem tail). */
    }
    else {
        /* Ghidra 590-593: toUInt + tra cứu lại map/params (idiom lặp). */
        const uint32_t keyIndex = self->m_key.toUInt(nullptr, 10);
        teeMap = FUN_1403a5c80(
            FUN_14019fd10(reinterpret_cast<longlong *>(&self->m_teeObject)));
        int32_t *params = reinterpret_cast<int32_t *>(
            FUN_1403ec310(teeMap, keyIndex));

        if (params[0] != 1) {
            /* Ghidra 595-600: LOCK/UNLOCK quanh ++*(int*)(m_teeCtrl+8) —
             * atomic _Uses++ khi copy std::shared_ptr. */
            if (self->m_teeCtrl != nullptr)
                atomicIncUses(self->m_teeCtrl);

            /* Ghidra 601-603: copy cặp {m_teeObject, m_teeCtrl} vào 2 slot
             * stack liên tiếp (local_18/uStack_10) rồi FUN_140412dc0
             * (this, &pair, keyIndex, param_4). */
            void *teePair[2] = { self->m_teeObject, self->m_teeCtrl };
            FUN_140412dc0(reinterpret_cast<longlong *>(self), teePair,
                         keyIndex, param_4);

            /* Ghidra 604-618: dịch flags word params+0x04 (piVar8[1]) rồi
             * ghi dword vào this+0x0C (m_baseField0C). */
            const uint32_t flags = static_cast<uint32_t>(params[1]);
            uint32_t outFlags;
            if (flags == 0xE) {
                outFlags = 0;
            }
            else {
                uint32_t uVar2 = flags & 2 | 1;
                if ((flags & 4) == 0)
                    uVar2 = flags & 2;
                uint32_t uVar3 = uVar2 | 4;
                /* Ghidra: (*(byte *)(piVar8 + 1) & 8) == 0 — bit 3 flags. */
                if ((static_cast<uint8_t>(flags) & 8) == 0)
                    uVar3 = uVar2;
                outFlags = uVar3;
            }
            *reinterpret_cast<uint32_t *>(
                reinterpret_cast<char *>(self) + 0x0C) = outFlags;
        }
        switch (params[0]) {
        case 0:
            /* QMessageLogger — PhysicalCracker.cpp:83 (QtMsgType 2) */
            qWarning() << "Cannot init brute force params";
            break;
        case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8:
            /* Ghidra: return CONCAT71((int7)(int3)((uint)*piVar8 >> 8), 1) —
             * mode ≤ 8 ⇒ (mode >> 8) = 0 ⇒ trả 1 (idiom
             * AndroidDecryptTrustlet.cpp:200 "CONCAT71(...,1) — true"). */
            return 1;
        case 9:
            /* QMessageLogger — PhysicalCracker.cpp:79 (QtMsgType 2) */
            qWarning() << "FdePbkdf2 is not supported";
            break;
        default:
            /* QMessageLogger — PhysicalCracker.cpp:87 (QtMsgType 2) */
            qWarning() << "Unknown brute force option";
            break;   /* Ghidra: default không có break — case cuối switch */
        }
    }
    /* Ghidra tail 652-655 verbatim:
     *   if (local_res8 != 0) pQVar6 = (**(code **)*local_res8)(local_res8,1);
     *     — vft[0] release logger stream (flag 1);
     *   return (ulonglong)pQVar6 & 0xffffffffffffff00;
     * Folded: local_res8/pQVar6 là logger-stream artifact của cặp
     * FUN_1400e1f80/FUN_140565240 (đã gấp vào qWarning, RAII); đường folded
     * không còn stream ptr ⇒ trả 0. UNKNOWN: Ghidra cũng không init pQVar6
     * trên đường "No AndroidDecrypt" — giá trị trả là upper-bits noise. */
    return 0;
}

namespace {

/* ext: dựng MsvcStdString heap từ literal — Ghidra verbatim idiom (case
 * 2..6/8 FUN_1403d9850): reset 4 word {0,0,0,0} → FUN_140e361a4(blockSize)
 * → heap_ptr = block → size = len → capacity = blockSize-1 (0x1f/0x2f) →
 * builtin_strncpy(data, lit, len). */
MsvcStdString *msvcStringFromLiteral(MsvcStdString *out, const char *lit,
                                     int len, uint64_t blockSize)
{
    memset(out->u.inline_buf, 0, sizeof(out->u.inline_buf));
                                                /* Ghidra: *param_2 = 0;
                                                 * param_2[1] = 0 */
    out->size = 0;                             /* Ghidra: param_2[2] = 0 */
    out->capacity = 0;                         /* Ghidra: param_2[3] = 0 */
    out->u.heap_ptr = static_cast<char *>(FUN_140e361a4(blockSize));
    out->size = static_cast<uint64_t>(len);
    out->capacity = blockSize - 1;
    strncpy(out->u.heap_ptr, lit, static_cast<size_t>(len));
    return out;
}

} // namespace

/* ============================================================================
 * [VA: 0x1403d9850 | MOBILeditForensic.exe.c:625366 | FUN_1403d9850]
 * Reconstructed: selectKernelName — chọn tên kernel theo mode, ghi vào out
 *                (MsvcStdString): mode 2..6/8 → heap string literal;
 *                mode 7 → inline SSO "testFdeScrypt"; mode 0/9/unknown →
 *                qWarning + empty SSO string {0, 0, size 0, cap 0xf}.
 *                INFERRED: tên; param_2 = sret out (Ghidra undefined8* —
 *                layout MsvcStdString: data@+0x00, size@+0x10, cap@+0x18).
 * Original unit: PhysicalCracker.cpp (QMessageLogger lines 0x146=326,
 *                0x14a=330, 0x14e=334 — QtMsgType 2)
 * ============================================================================ */
MsvcStdString *selectKernelName(CPhysicalCracker *self, MsvcStdString *out)
{
    longlong *teeRaw = FUN_14019fd10(reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *map = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    char *params = reinterpret_cast<char *>(FUN_1403ec310(map, keyIndex));

    switch (paramsI32(params, 0x00)) {          /* switch(*puVar4) — mode */
    case 0:
        /* QMessageLogger — PhysicalCracker.cpp:330 (QtMsgType 2) */
        qWarning() << "Unsupported brute force option";
        break;                        /* Ghidra: goto LAB_1403d9b6d (tail) */
    case 2:
        msvcStringFromLiteral(out, "testFbeNonSynthetic", 0x13, 0x20);
        return out;
    case 3:
        msvcStringFromLiteral(out, "testFbeNonSynthetic2", 0x14, 0x20);
        return out;
    case 4:
        msvcStringFromLiteral(out, "testFbeSynthetic", 0x10, 0x20);
        return out;
    case 5:
        msvcStringFromLiteral(out, "testFbeSynthetic2", 0x11, 0x20);
        return out;
    case 6:
        msvcStringFromLiteral(out, "testFbeSyntheticWithoutGatekeeper",
                             0x21, 0x30);
        return out;
    case 7: {
        /* Ghidra verbatim 745-752: inline SSO — "testFdeScrypt"
         * (13 = 0xd byte): pack LE qword/dword + 't' + NUL; size 0xd,
         * capacity 0xf (SSO — không cấp phát heap). */
        out->u.heap_ptr = nullptr;               /* Ghidra: *param_2 = 0 */
        memset(out->u.inline_buf + 8, 0, 8);     /* Ghidra: param_2[1] = 0 */
        out->size = 0xd;                        /* Ghidra: param_2[2] = 0xd */
        out->capacity = 0xf;                     /* Ghidra: param_2[3] = 0xf */
        *reinterpret_cast<uint64_t *>(out->u.inline_buf) = 0x5365644674736574ULL;
                                                 /* "testFdeS" → "testFdeSc" */
        *reinterpret_cast<uint32_t *>(out->u.inline_buf + 8) = 0x70797263;
                                                 /* "crypt" */
        out->u.inline_buf[0xc] = static_cast<char>(0x74);   /* 't' */
        out->u.inline_buf[0xd] = '\0';           /* NUL terminate */
        return out;
    }
    case 8:
        msvcStringFromLiteral(out, "testFdeScryptKeymaster", 0x16, 0x20);
        return out;
    case 9:
        /* QMessageLogger — PhysicalCracker.cpp:326 (QtMsgType 2) */
        qWarning() << "FdePbkdf2 is not supported";
        break;                        /* Ghidra: case 9 rơi vào LAB_1403d9b6d */
    default:
        /* QMessageLogger — PhysicalCracker.cpp:334 (QtMsgType 2) */
        qWarning() << "Unknown brute force option";
        break;                        /* Ghidra: goto LAB_1403d9b6d (tail) */
    }

    /* Ghidra LAB_1403d9b6d (771-779): release logger stream
     * (if local_res8 != 0 → vft[0](local_res8,1)) — folded vào QMessageLogger
     * (RAII); reset out về empty SSO string. */
    memset(out->u.inline_buf, 0, sizeof(out->u.inline_buf));
                                                /* Ghidra: *param_2 = 0;
                                                 * param_2[1] = 0 */
    out->size = 0;                             /* Ghidra: param_2[2] = 0 */
    out->capacity = 0xf;                        /* Ghidra: param_2[3] = 0xf */
    out->u.inline_buf[0] = '\0';                 /* Ghidra 779 — đã covered
                                                 * bởi memset, giữ verbatim. */
    return out;
}

namespace {

/* ext: giải phóng block heap của MsvcStdString — mirror idiom
 * AndroidDecryptPlatform.cpp:86-103: block > 0xFFF dùng header word tại
 * data-8 (sanity 0x1F → _invalid_parameter_noinfo); block nhỏ free thẳng.
 * Ghidra tail FUN_1403d9be0 (861-870) đúng idiom này. */
void freeMsvcStringBlock(MsvcStdString *str)
{
    if (str->capacity > 0xF && str->u.heap_ptr != nullptr) {
        char *data = str->u.heap_ptr;
        if (0xFFF < str->capacity + 1) {
            void **headerSlot = reinterpret_cast<void **>(data - 8);
            void *headerWord = *headerSlot;
            const uint64_t gap = static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(data) - 8 -
                reinterpret_cast<uintptr_t>(headerWord));
            if (gap > 0x1F)
                FUN_1400e7ad0();        /* ext: _invalid_parameter_noinfo */
            thunk_FUN_140e3676c(headerWord);
        }
        else {
            thunk_FUN_140e3676c(data);
        }
    }
}

} // namespace

/* ============================================================================
 * [VA: 0x1403d9be0 | MOBILeditForensic.exe.c:625493 | FUN_1403d9be0]
 * Reconstructed: deriveUserGkAuthDigest — dựng prefix literal
 *                "user-gk-authentication" (heap block 0x20, size 0x16) +
 *                append 0x8a NUL, chuẩn hoá out về size 0x40 (SHA512 digest
 *                size), rồi SHA512(prefix) → out. Nếu FUN_1405e1990() trả
 *                char '\0' → out rỗng (size 0, NUL data[0]).
 *                INFERRED: tên; call-site FUN_1403dcf60 dòng 2611/2649
 *                (mode 4/5 — derived key; out.size == 0 → no-match path).
 * Original unit: PhysicalCracker.cpp (§4.2: không có logger)
 * Evidence:      Ghidra 805-817: pack LE 0x2d6b672d72657375 ("user-gk-"),
 *                0x69746e6568747561 ("authentica"), 0x69746163 ("cati"),
 *                'o','n' tại +0x14/+0x15, NUL tại +0x16; size 0x16,
 *                capacity 0x1f, block FUN_140e361a4(0x20).
 * ============================================================================ */
void deriveUserGkAuthDigest(CPhysicalCracker *self, MsvcStdString *out)
{
    /* Ghidra 801-804: prologue tra cứu — kết quả FUN_1403ec310 không được
     * đọc trong render (UNKNOWN: dead prologue / Ghidra miss). */
    longlong *teeRaw = FUN_14019fd10(reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *map = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    FUN_1403ec310(map, keyIndex);

    /* Ghidra 805-817: heap string "user-gk-authentication". */
    MsvcStdString prefix;
    memset(prefix.u.inline_buf, 0, sizeof(prefix.u.inline_buf));
                                                /* Ghidra 805-806: local_28 = 0;
                                                 * uStack_20 = 0 */
    prefix.size = 0;                           /* Ghidra 807: local_18 = 0 */
    prefix.capacity = 0;                       /* Ghidra 808: local_10 = 0 */
    prefix.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
                                                /* Ghidra 809 */
    prefix.size = 0x16;                        /* Ghidra 810: = 22 */
    prefix.capacity = 0x1f;                    /* Ghidra 811: = 31 */
    memcpy(prefix.u.heap_ptr, "user-gk-", 8);  /* Ghidra 812: 0x2d6b672d72657375 */
    memcpy(prefix.u.heap_ptr + 8, "authentica", 8);
                                                /* Ghidra 813: 0x69746e6568747561 */
    memcpy(prefix.u.heap_ptr + 16, "cati", 4); /* Ghidra 814: 0x69746163 */
    prefix.u.heap_ptr[0x14] = 'o';             /* Ghidra 815 */
    prefix.u.heap_ptr[0x15] = 'n';             /* Ghidra 816 */
    prefix.u.heap_ptr[0x16] = '\0';            /* Ghidra 817 */

    /* Ghidra 818: FUN_14030e3d0(&prefix, 0x8a, noise, 0x8a, '\0') —
     * INFERRED: append(0x8a, '\0') ⇒ size = 0x16 + 0x8a = 0xA0. */
    FUN_14030e3d0(&prefix, 0x8A, 0, 0x8A, '\0');

    /* Ghidra 819-826: FUN_1405e1990() ext — char thấp == '\0' → out rỗng. */
    if (static_cast<char>(FUN_1405e1990()) == '\0') {
        out->size = 0;                         /* Ghidra 821 */
        char *outData = (out->capacity > 0xF) ? out->u.heap_ptr
                                              : out->u.inline_buf;
        outData[0] = '\0';                     /* Ghidra 822-825 */
    }
    else {
        /* Ghidra 828-851: chuẩn hoá out về size = 0x40 (SHA512 digest size)
         * + NUL tại data[0x40]. */
        const uint64_t oldSize = out->size;     /* Ghidra 828: uVar1 */
        if (oldSize < 0x40) {
            const uint64_t fill = 0x40 - oldSize;   /* Ghidra 830: _Size */
            if (out->capacity - oldSize < fill) {
                /* Ghidra 831-832: capacity không đủ → grow + fill NUL. */
                FUN_14030e3d0(out, fill, 0, fill, '\0');
            }
            else {
                /* Ghidra 835-841: size = 0x40; memset fill NUL; NUL cuối. */
                out->size = 0x40;
                char *d = (out->capacity > 0xF) ? out->u.heap_ptr
                                               : out->u.inline_buf;
                memset(d + oldSize, 0, static_cast<size_t>(fill));
                d[oldSize + fill] = '\0';
            }
        }
        else {
            /* Ghidra 845-850: out.size ≥ 0x40 → size = 0x40; NUL tại
             * data[0x40] (Ghidra: plVar4 + 8 với plVar4 là longlong* =
             * +0x40 byte). */
            out->size = 0x40;
            char *d = (out->capacity > 0xF) ? out->u.heap_ptr
                                           : out->u.inline_buf;
            d[0x40] = '\0';
        }
        /* Ghidra 852-859: resolve data prefix (cap > 0xF → heap_ptr) rồi
         * SHA512(data, size, out) — Ghidra truyền param_2 (string object)
         * làm md buffer; digest 0x40 byte đã được chuẩn hoá phía trên. */
        char *prefixData = (prefix.capacity > 0xF) ? prefix.u.heap_ptr
                                                   : prefix.u.inline_buf;
        SHA512(reinterpret_cast<const unsigned char *>(prefixData),
               static_cast<size_t>(prefix.size),
               reinterpret_cast<unsigned char *>(out));
    }

    /* Ghidra 861-870: free heap block prefix — idiom MSVC:
     * cap > 0xF → if (cap+1 > 0xFFF) header word tại data-8
     * (sanity gap > 0x1F → _invalid_parameter_noinfo) else free thẳng. */
    freeMsvcStringBlock(&prefix);
}

/* ext: FUN_1403cd1c0 — UNKNOWN: không carve; lookup-or-insert map value theo
 * key (m_mapData +0x20). Call-site: FUN_1403d9e00/FUN_1403dbd20 (tệp này) +
 * 11_logical_backups...c (nhiều). INFERRED: findInsert kiểu QHash — trả
 * value*; value layout xem GpuValue dưới. */
void *FUN_1403cd1c0(void *mapData, void *key);

/* ext: FUN_1403d4180 — UNKNOWN: store cl_mem* vào holder slot. INFERRED:
 * store + retain — call-site release reference tạm ngay sau khi store
 * (d9e00: 1027-1030, 1034-1037, 1172-1175, ...). */
void FUN_1403d4180(void **dstSlot, void **src);

/* ext: FUN_1403d08d0 — UNKNOWN: gate "GPU supported" (d9e00:981 — Ghidra
 * check (char)uVar7 != 0 trước khi vào switch; call-site khác:
 * 11_logical...c:397). */
undefined8 FUN_1403d08d0(longlong *self, int deviceIdx);

/* ext: clCreateBuffer — Ghidra render 5 tham số đa số; riêng 4 call-site
 * FUN_1403d9e00 (1026/1171/1359/1506) render thêm arg6 (MsvcStdString*:
 * &local_68 scratch hoặc params+0x80). UNKNOWN vai trò arg6 (host_ptr?
 * user_data?) → bản 6 tham số qua clCreateBufferEx6. */
void *clCreateBufferEx6(void *context, int flags, int64_t size, void *hostPtr,
                       int *errcode, void *arg6);

/* fwd: FUN_1403dbd20 — INFERRED tên: setupScryptGpuBuffers (định nghĩa ở
 * chunk dưới — Ghidra 1769 `undefined8 FUN_1403dbd20(longlong, int)`);
 * d9e00 gọi tại 1337/1482/1680 cho cases 4/5/7 (gate: (char)ret != 0). */
undefined8 setupScryptGpuBuffers(CPhysicalCracker *self, int deviceIdx);

namespace {

/* ext layout: map value — FUN_1403cd1c0 trả về (Ghidra lVar6/puVar12):
 *   +0x00 void *context   cl_context (clCreateBuffer arg1 = *puVar12)
 *   +0x08 void *kernel    cl_kernel (clSetKernelArg arg1 = *(lVar6 + 8);
 *                         Ghidra re-lookup value trước MỖI clSetKernelArg —
 *                         các lookup trả cùng value ⇒ fold về value2)
 *   +0x10 int32_t repeat  INFERRED: repeat count (Ghidra 984 đọc value+0x10;
 *                         cases 2..5 truyền (uint)local_res8 = repeat vào
 *                         buildHmacKeyBlockPair/buildRepeatedKeyBlock)
 *   +0x18 void *obj       shared_ptr object (= ctrl+0x10 — stored object)
 *   +0x20 void *ctrl      shared_ptr control block */
struct GpuValue {
    void   *context;   /* +0x00 */
    void   *kernel;    /* +0x08 */
    int32_t repeat;    /* +0x10 */
    int32_t pad14;     /* +0x14 */
    void   *obj;       /* +0x18 */
    void   *ctrl;      /* +0x20 */
};

/* GPU holder — stored object của control block 0x80 (make_shared-style;
 * Ghidra plVar14 = control block; plVar1 = plVar14 + 2 = ctrl+0x10 =
 * holder). Các slot cl_mem (Ghidra plVar14+7/+8/+9/+0xe/+0xf = ctrl
 * +0x38/+0x40/+0x48/+0x70/+0x78):
 *   holder+0x00 void *queue      cl_command_queue (*plVar1 — enqueue arg1)
 *   holder+0x28 void *sigBuf     hmac-signature buffer (plVar14+7)
 *   holder+0x30 void *ipadBuf     ipad key-block buffer (plVar14+8)
 *   holder+0x38 void *opadBuf     opad key-block buffer (plVar14+9)
 *   holder+0x60 void *ikeyBuf     scrypted-ikey buffer (plVar14+0xe — case 7)
 *   holder+0x68 void *repeatBuf   repeated-key-block buffer (plVar14+0xf) */
struct GpuHolder {
    void *queue;        /* +0x00 */
    char  pad08[0x20];  /* +0x08..+0x27 (zeroed — Ghidra 921-948) */
    void *sigBuf;      /* +0x28 */
    void *ipadBuf;     /* +0x30 */
    void *opadBuf;     /* +0x38 */
    void *blockBuf;     /* +0x40 — dbd20: repeated scrypt block (flags 1) */
    void *scryptBuf1;   /* +0x48 — dbd20: scrypt scratch 1 (flags 0x201) */
    void *scryptBuf2;   /* +0x50 — dbd20: scrypt scratch 2 (flags 0x201) */
    void *scryptBuf3;   /* +0x58 — dbd20: scrypt scratch 3 (flags 0x201) */
    void *ikeyBuf;     /* +0x60 */
    void *repeatBuf;   /* +0x68 */
};

/* ext: resolve MsvcStdString data ptr — Ghidra idiom lặp (d9e00 1082-1085,
 * 1269-1272, 1415-1418, 1604-1607): plVar8 = str; if (cap > 0xF) → *str
 * (heap ptr); else inline buffer. */
const char *msvcStringData(const MsvcStdString *str)
{
    return (str->capacity > 0xF) ? str->u.heap_ptr : str->u.inline_buf;
}

/* ext: idiom create+store+release — Ghidra lặp 15 lần trong FUN_1403d9e00
 * (1025-1030, 1031-1037, 1038-1044, 1169-1175, 1176-1181, 1182-1188,
 * 1189-1195, 1358-1363, 1364-1370, 1371-1377, 1504-1510, 1511-1516,
 * 1517-1523, 1524-1530, 1682-1687):
 *   value = cd1c0(m_mapData, mapKey);
 *   mem = clCreateBuffer[value->context](flags, size, 0, &err[, arg6]);
 *   FUN_1403d4180(slot, &mem);      — store cl_mem vào holder slot
 *   if (mem) clReleaseMemObject(mem); — release reference tạm (Ghidra drop arg)
 * INFERRED: d4180 = store + retain (call-site giữ reference rồi release). */
void createGpuBuffer(void *mapData, int *mapKey, int flags, int64_t size,
                    void **slot, void *arg6)
{
    GpuValue *value = reinterpret_cast<GpuValue *>(
        FUN_1403cd1c0(mapData, mapKey));
    int createErr = 0;               /* Ghidra: err slot &local_res8 */
    void *mem = (arg6 != nullptr)
        ? clCreateBufferEx6(value->context, flags, size, nullptr, &createErr,
                           arg6)
        : clCreateBuffer(value->context, flags, size, nullptr, &createErr);
    FUN_1403d4180(slot, &mem);       /* ext: store cl_mem vào holder slot */
    if (mem != nullptr)
        clReleaseMemObject(mem);      /* Ghidra: drop arg */
}

/* ext: idiom "release old + store new" (dbd20 1854-1865, 1870-1881,
 * 1886-1897, 1901-1912) — KHÁC createGpuBuffer (d4180 = store+retain).
 * Ghidra: if (slot == sentinel) → release mem (không store); else →
 * release old slot + store mem (không retain mem mới). Sentinel =
 * &local_70/&local_68/&local_60/&local_58 (4 stack slot liên tiếp, aligned
 * holder+0x40..0x58) — UNKNOWN semantics (heap slot ≠ stack sentinel →
 * nhánh if chết trong thực tế); giữ verbatim control flow. */
void storeClMemSlot(void **slot, void *sentinel, void *mem)
{
    if (reinterpret_cast<void *>(slot) == sentinel) {
        if (mem != nullptr)
            clReleaseMemObject(mem);
    } else {
        if (*slot != nullptr)
            clReleaseMemObject(*slot);   /* Ghidra 1862: drop arg */
        *slot = mem;
    }
}

/* ext: idiom tạo buffer + storeClMemSlot (dbd20) — mirror createGpuBuffer
 * nhưng replace-semantics (storeClMemSlot, không d4180+release). */
void createScryptBuffer(void *mapData, int *mapKey, int flags, int64_t size,
                        void **slot, void *sentinel)
{
    GpuValue *v = reinterpret_cast<GpuValue *>(
        FUN_1403cd1c0(mapData, mapKey));
    int createErr = 0;                   /* Ghidra: err slot &local_res8 */
    void *mem = clCreateBuffer(v->context, flags, size, nullptr, &createErr);
    storeClMemSlot(slot, sentinel, mem);
}

} // namespace

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CPhysicalCracker::setupGpuBuffersAndArgs
 *   (VA: 0x1403d9e00)
 * Original Unit : PhysicalCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:625584
 * REA Evidence  : ev_f811974f91f6b8398c5060cd9633082e0d7e2ffd02df936f3d93e191c12ebb45
 * Role          : Configures OpenCL buffers/args for GPU-supported physical
 *                 modes (2, 3, 4, 5, 7) and rejects CPU-only modes (6, 8)
 * Reconstructed: setupGpuBuffersAndArgs — cấp phát control block 0x80
 *                (make_shared-style std::_Ref_count_obj2<>) chứa GPU holder
 *                {queue, sigBuf, ipadBuf, opadBuf, ikeyBuf, repeatBuf},
 *                store {obj, ctrl} vào map value (cd1c0 lookup-or-insert,
 *                release ctrl cũ), gate FUN_1403d08d0, rồi switch mode:
 *                2/3/4/5 → buildHmacKeyBlockPair (+ buildRepeatedKeyBlock
 *                cho 3/5) + createGpuBuffer + clSetKernelArg +
 *                clEnqueueWriteBuffer (lỗi → "openCL fail: " << err);
 *                4/5/7 → setupScryptGpuBuffers (dbd20) trước (fail → 0);
 *                7 → buffer scrypted ikey (gate params+0x150 == 0x20);
 *                0/6/8/9/default → qWarning. Trả 1 khi setup thành công,
 *                0 ngược lại. INFERRED: tên + chữ ký (param_1 = this,
 *                param_2 = deviceIdx làm map key).
 * Evidence:      structs.h §7 CPhysicalCracker_setupGpuBuffersAndArgs =
 *                FUN_1403d9e00; call-site buildHmacKeyBlockPair 1011/1155/
 *                1344, buildRepeatedKeyBlock 1149/1484; QMessageLogger
 *                units 396..537 (QtMsgType 2); selectKernelName mode-set
 *                {2..9} khớp kernel names (d9850).
 * ======================================================================== */
undefined8 setupGpuBuffersAndArgs(CPhysicalCracker *self, int deviceIdx)
{
    /* Ghidra 912-913: plVar14 = 0; local_res10[0] = param_2 — map key. */
    longlong *ctrl = nullptr;                 /* plVar14 */
    int mapKey[2];
    mapKey[0] = deviceIdx;
    /* Ghidra: local_res10[1] không init — UNKNOWN (Ghidra key struct 8 byte;
     * FUN_1403cd1c0 nhận con trỏ key). */

    /* Ghidra 914-950: make_shared-style — FUN_140e361a4(0x80):
     *   +0x00 vftable = std::_Ref_count_obj2<>::vftable (920)
     *   +0x08 _Uses = 1 (918), +0x0C _Weak = 1 (919)
     *   +0x10.. stored object (GpuHolder) zeroed (921-948 — Ghidra render
     *   lặp indices 2..0xf hai lần; một bản là artifact). */
    ctrl = reinterpret_cast<longlong *>(FUN_140e361a4(0x80));
    if (ctrl != nullptr) {
        ctrl[0] = 0;                           /* Ghidra 916 */
        ctrl[1] = 0;                           /* Ghidra 917 */
        *reinterpret_cast<int32_t *>(ctrl + 1) = 1;
                                                 /* Ghidra 918: _Uses = 1 */
        *reinterpret_cast<int32_t *>(
            reinterpret_cast<char *>(ctrl) + 0x0C) = 1;
                                                 /* Ghidra 919: _Weak = 1 */
        ctrl[0] = reinterpret_cast<longlong>(std__Ref_count_obj2_vftable);
                                                 /* Ghidra 920 */
        memset(reinterpret_cast<char *>(ctrl) + 0x10, 0, 0x70);
                                                 /* Ghidra 921-948: zero
                                                  * stored object */
    }

    /* Ghidra 951-953: plVar1 = plVar14 + 2 = ctrl+0x10 (stored object —
     * tính cả khi ctrl = 0 ⇒ 0x10, noise); local_78/local_70 = {plVar1,
     * plVar14} — dead stores (không đọc lại trong render). */
    GpuHolder *holder = reinterpret_cast<GpuHolder *>(
        reinterpret_cast<char *>(ctrl) + 0x10);

    /* Ghidra 954: lookup-or-insert map value theo key {deviceIdx, ?}. */
    GpuValue *value = reinterpret_cast<GpuValue *>(
        FUN_1403cd1c0(self->m_mapData, mapKey));

    /* Ghidra 955-959: LOCK/UNLOCK ++_Uses(ctrl) — shared_ptr copy ref. */
    if (ctrl != nullptr)
        atomicIncUses(ctrl);

    /* Ghidra 960-962: value->obj = ctrl+0x10; value->ctrl = ctrl (cũ →
     * release bên dưới). */
    value->obj = holder;
    void *oldCtrl = value->ctrl;
    value->ctrl = ctrl;

    /* Ghidra 963-979: release control block cũ — _Uses-- (old==1 → ctrl
     * vft[0] destroy object; _Weak-- (old==1 → vft[1] dispose block))
     * = releaseSharedRef. */
    releaseSharedRef(oldCtrl);

    /* Ghidra 981-982: uVar7 = FUN_1403d08d0(self, deviceIdx) — gate;
     * (char)uVar7 == 0 → bỏ qua switch, result = 0 (LAB_1403dbc93). */
    undefined8 result = 0;                    /* Ghidra: uVar7 */
    const undefined8 gateResult = FUN_1403d08d0(
        reinterpret_cast<longlong *>(self), deviceIdx);
    if (static_cast<char>(gateResult) != '\0') {
        /* Ghidra 983-988: re-lookup value; repeat = dword value+0x10
         * (CONCAT44 idiom: local_res8 = CONCAT44(local_res8._4_4_,
         * value+0x10) — giữ upper 4 byte noise, lower = value+0x10; các
         * case 2..5 dùng (uint)local_res8 làm repeat). Tra params theo
         * m_key.toInt(10). */
        GpuValue *value2 = reinterpret_cast<GpuValue *>(
            FUN_1403cd1c0(self->m_mapData, mapKey));
        const uint32_t repeatCount = static_cast<uint32_t>(value2->repeat);

        longlong *teeRaw = FUN_14019fd10(
            reinterpret_cast<longlong *>(&self->m_teeObject));
        longlong *teeMap = FUN_1403a5c80(teeRaw);
        const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
        char *params = reinterpret_cast<char *>(
            FUN_1403ec310(teeMap, keyIndex));

        switch (paramsI32(params, 0x00)) {    /* switch(*puVar9) — mode */
        case 0:
            /* QMessageLogger — PhysicalCracker.cpp:533 (QtMsgType 2) */
            qWarning() << "Unsupported brute force option";
            break;                          /* Ghidra 990-996 */
        case 2: {
            /* Ghidra 1004-1146: testFbeNonSynthetic — HMAC sig + ipad/opad.
             */
            if (paramsI64(params, 0xB0) != 0x20) {
                /* QMessageLogger — PhysicalCracker.cpp:396 (QtMsgType 2) */
                qWarning() << "Invalid hmac signature size: "
                          << paramsI64(params, 0xB0);
                break;
            }
            /* Ghidra 1006-1010: MsvcStdString scratch (local_68/uStack_60/
             * local_58/uStack_50) — empty SSO string (data=0, size=0,
             * cap=0xF); ppvVar15 = &scratch — arg6 clCreateBufferEx6
             * (UNKNOWN). */
            MsvcStdString scratch;
            memset(scratch.u.inline_buf, 0, sizeof(scratch.u.inline_buf));
            scratch.size = 0;
            scratch.capacity = 0xF;

            /* Ghidra: &local_88 — pair QByteArray out {ipad, opad}; out[1]
             * tại byte +8 (d8ef0:431 `QByteArray::QByteArray(param_2 + 8,
             * local_58)`). */
            QByteArray keyPair[2];
            buildHmacKeyBlockPair(self, keyPair, repeatCount, 0xC);
                                                 /* Ghidra 1011: padSize 0xc */
            /* Ghidra 1012-1024: destroy scratch — free idiom chết (cap =
             * 0xF) + reset size/cap + mask noise. */
            freeMsvcStringBlock(&scratch);

            /* Ghidra 1025-1030: sig buffer 0x20, flags 4, arg6 = &scratch. */
            createGpuBuffer(self->m_mapData, mapKey, 4, 0x20,
                           &holder->sigBuf, &scratch);
            /* Ghidra 1031-1037: ipad buffer (flags 1, size = keyPair[0]
             * .size — `*(int *)(local_88 + 4)`). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair[0].size()),
                           &holder->ipadBuf, nullptr);
            /* Ghidra 1038-1044: opad buffer (flags 1, size = keyPair[1]
             * .size — `*(int *)(local_80 + 4)`). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair[1].size()),
                           &holder->opadBuf, nullptr);

            /* Ghidra 1045-1121: clSetKernelArg 4..7 + clEnqueueWriteBuffer
             * ×3; lỗi → "openCL fail: " << err (unit 406..413); thành công
             * → result = 1. Ghidra: `if (iVar5 == 0) {...} else {logger
             * 406; LAB_1403da4df: release + uVar7 = 0}` — do/while(0) fold
             * các goto LAB_1403da4df (release logger đã gấp vào qWarning). */
            const int32_t argSize70 = paramsI32(params, 0x70);
            /* Ghidra 1071-1072: CONCAT44(noise, puVar9[0x1c]) — clSetKernelArg
             * đọc 4 byte tại &local_res8 = lower dword = params+0x70. */
            int openCLErr = clSetKernelArg(value2->kernel, 4, 8,
                                           &holder->sigBuf);
            if (openCLErr == 0) {
                do {
                    openCLErr = clSetKernelArg(value2->kernel, 5, 8,
                                              &holder->ipadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:407
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 6, 8,
                                              &holder->opadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:408
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 7, 4,
                                              &argSize70);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:409
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1082-1087: enqueue hmac sig (string params+0xa0,
                     * size params+0xb0) vào sigBuf; queue = *plVar1 =
                     * holder->queue. */
                    MsvcStdString *sigString =
                        reinterpret_cast<MsvcStdString *>(params + 0xA0);
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->sigBuf, 1, 0,
                        paramsI64(params, 0xB0), msvcStringData(sigString),
                        0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:411
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1097-1099: enqueue ipad (QByteArray::data
                     * (local_88)). */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->ipadBuf, 1, 0,
                        static_cast<size_t>(keyPair[0].size()),
                        keyPair[0].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:412
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1109-1111: enqueue opad (QByteArray::data
                     * (local_80)). */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->opadBuf, 1, 0,
                        static_cast<size_t>(keyPair[1].size()),
                        keyPair[1].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:413
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    result = 1;              /* Ghidra 1121: uVar7 = 1 */
                } while (false);
            }
            else {
                /* QMessageLogger — PhysicalCracker.cpp:406 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                /* Ghidra 1130-1134 LAB_1403da4df: release logger stream
                 * (folded — RAII) + uVar7 = 0 (result đã 0). */
            }
            /* Ghidra 1136-1138: ~QByteArray(local_80), ~QByteArray(local_88)
             * — RAII; goto LAB_1403dbc95 (result giữ nguyên). */
            break;
        }
        case 3: {
            /* Ghidra 1147-1334: testFbeNonSynthetic2 — repeated key block +
             * HMAC sig + ipad/opad. */
            if (paramsI64(params, 0xB0) != 0x20) {
                /* QMessageLogger — PhysicalCracker.cpp:419 (QtMsgType 2) */
                qWarning() << "Invalid hmac signature size: "
                          << paramsI64(params, 0xB0);
                break;
            }
            QByteArray repeatBlock;           /* Ghidra: local_res18 */
            buildRepeatedKeyBlock(self, &repeatBlock, repeatCount, 0xC);
                                                 /* Ghidra 1149: padSize 0xc */
            /* Ghidra 1150-1153: scratch — empty SSO string (như case 2). */
            MsvcStdString scratch;
            memset(scratch.u.inline_buf, 0, sizeof(scratch.u.inline_buf));
            scratch.size = 0;
            scratch.capacity = 0xF;
            /* Ghidra 1154: puVar16 = puVar9 + 0x20 = params+0x80 — arg6. */
            MsvcStdString *paramsString80 =
                reinterpret_cast<MsvcStdString *>(params + 0x80);
            QByteArray keyPair[2];           /* Ghidra: &local_88 */
            buildHmacKeyBlockPair(self, keyPair, repeatCount, 0x20);
                                                 /* Ghidra 1155: padSize 0x20
                                                     (pair tại &local_88) */
            /* Ghidra 1156-1168: destroy scratch — idiom chết (cap = 0xF). */
            freeMsvcStringBlock(&scratch);

            /* Ghidra 1169-1175: repeat buffer (flags 1, size =
             * repeatBlock.size, arg6 = params+0x80) → holder+0xf. */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(repeatBlock.size()),
                           &holder->repeatBuf, paramsString80);
            /* Ghidra 1176-1181: sig buffer 0x20 (flags 4, 5-arg). */
            createGpuBuffer(self->m_mapData, mapKey, 4, 0x20,
                           &holder->sigBuf, nullptr);
            /* Ghidra 1182-1188: ipad buffer (flags 1, size = keyPair[0]
             * .size). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair[0].size()),
                           &holder->ipadBuf, nullptr);
            /* Ghidra 1189-1195: opad buffer (flags 1, size = keyPair[1]
             * .size). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair[1].size()),
                           &holder->opadBuf, nullptr);

            /* Ghidra 1196-1308: clSetKernelArg 4..9 + clEnqueueWriteBuffer
             * ×4; lỗi → "openCL fail: " << err (unit 431..441); thành công
             * → result = 1 (Ghidra 1308). do/while(0) fold các goto
             * LAB_1403dac42 (1317-1321: release + uVar7 = 0). */
            const int32_t argSize70 = paramsI32(params, 0x70);
            /* Ghidra 1245-1246: CONCAT44(noise, puVar9[0x24] + 0x60) —
             * arg 4 byte = (params+0x90) + 0x60. */
            const int32_t argSize90Plus0x60 = paramsI32(params, 0x90) + 0x60;
            int openCLErr = clSetKernelArg(value2->kernel, 4, 8,
                                          &holder->repeatBuf);
            if (openCLErr == 0) {
                do {
                    openCLErr = clSetKernelArg(value2->kernel, 5, 4,
                                              &argSize70);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:432
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 6, 8,
                                              &holder->sigBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:433
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 7, 8,
                                              &holder->ipadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:434
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 8, 8,
                                              &holder->opadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:435
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 9, 4,
                                              &argSize90Plus0x60);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:436
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1256-1259: enqueue repeatBlock → repeatBuf. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->repeatBuf, 1, 0,
                        static_cast<size_t>(repeatBlock.size()),
                        repeatBlock.constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:438
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1269-1274: enqueue hmac sig → sigBuf. */
                    MsvcStdString *sigString =
                        reinterpret_cast<MsvcStdString *>(params + 0xA0);
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->sigBuf, 1, 0,
                        paramsI64(params, 0xB0), msvcStringData(sigString),
                        0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:439
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1284-1286: enqueue ipad. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->ipadBuf, 1, 0,
                        static_cast<size_t>(keyPair[0].size()),
                        keyPair[0].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:440
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1296-1298: enqueue opad. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->opadBuf, 1, 0,
                        static_cast<size_t>(keyPair[1].size()),
                        keyPair[1].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:441
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    result = 1;              /* Ghidra 1308 */
                } while (false);
            }
            else {
                /* QMessageLogger — PhysicalCracker.cpp:431 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                /* Ghidra 1317-1321 LAB_1403dac42: release (folded) +
                 * uVar7 = 0. */
            }
            /* Ghidra 1323-1326: ~QByteArray(local_80/88/local_res18) —
             * RAII; goto LAB_1403dbc95. */
            break;
        }
        case 4: {
            /* Ghidra 1335-1479: testFbeSynthetic — scrypt setup trước +
             * HMAC sig + ipad/opad (args 0xc..0xf). */
            if (paramsI64(params, 0xB0) != 0x20) {
                /* QMessageLogger — PhysicalCracker.cpp:447 (QtMsgType 2) */
                qWarning() << "Invalid hmac signature size: "
                          << paramsI64(params, 0xB0);
                break;
            }
            /* Ghidra 1337-1338: uVar7 = FUN_1403dbd20(self, deviceIdx) —
             * scrypt GPU setup; (char)uVar7 == 0 → goto LAB_1403dbc93
             * (result = 0). */
            if (static_cast<char>(
                    setupScryptGpuBuffers(self, deviceIdx)) == '\0')
                break;
            /* Ghidra 1339-1343: scratch — empty SSO string; ppvVar15 =
             * &scratch (arg6). */
            MsvcStdString scratch;
            memset(scratch.u.inline_buf, 0, sizeof(scratch.u.inline_buf));
            scratch.size = 0;
            scratch.capacity = 0xF;

            QByteArray keyPair4[2];           /* Ghidra: &local_88 */
            buildHmacKeyBlockPair(self, keyPair4, repeatCount, 0x40);
                                                 /* Ghidra 1344: padSize 0x40 */
            /* Ghidra 1345-1357: destroy scratch — idiom chết (cap = 0xF). */
            freeMsvcStringBlock(&scratch);

            /* Ghidra 1358-1363: sig buffer 0x20 (flags 4, arg6 = &scratch). */
            createGpuBuffer(self->m_mapData, mapKey, 4, 0x20,
                           &holder->sigBuf, &scratch);
            /* Ghidra 1364-1370: ipad buffer (flags 1, size = keyPair4[0]
             * .size). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair4[0].size()),
                           &holder->ipadBuf, nullptr);
            /* Ghidra 1371-1377: opad buffer (flags 1, size = keyPair4[1]
             * .size). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair4[1].size()),
                           &holder->opadBuf, nullptr);

            /* Ghidra 1378-1454: clSetKernelArg 0xc..0xf + enqueue ×3; lỗi →
             * "openCL fail: " << err (unit 460..467); thành công → result =
             * 1 (1454). do/while(0) fold goto LAB_1403db1dc (1463-1467). */
            const int32_t argSize70 = paramsI32(params, 0x70);
            int openCLErr = clSetKernelArg(value2->kernel, 0xc, 8,
                                          &holder->sigBuf);
            if (openCLErr == 0) {
                do {
                    openCLErr = clSetKernelArg(value2->kernel, 0xd, 8,
                                              &holder->ipadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:461
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 0xe, 8,
                                              &holder->opadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:462
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 0xf, 4,
                                              &argSize70);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:463
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1415-1420: enqueue hmac sig → sigBuf. */
                    MsvcStdString *sigString =
                        reinterpret_cast<MsvcStdString *>(params + 0xA0);
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->sigBuf, 1, 0,
                        paramsI64(params, 0xB0), msvcStringData(sigString),
                        0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:465
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1430-1432: enqueue ipad. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->ipadBuf, 1, 0,
                        static_cast<size_t>(keyPair4[0].size()),
                        keyPair4[0].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:466
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1442-1444: enqueue opad. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->opadBuf, 1, 0,
                        static_cast<size_t>(keyPair4[1].size()),
                        keyPair4[1].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:467
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    result = 1;              /* Ghidra 1454 */
                } while (false);
            }
            else {
                /* QMessageLogger — PhysicalCracker.cpp:460 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                /* Ghidra 1463-1467 LAB_1403db1dc: release (folded) +
                 * uVar7 = 0. */
            }
            /* Ghidra 1469-1471: ~QByteArray(local_80/88) — RAII; goto
             * LAB_1403dbc95. */
            break;
        }
        case 5: {
            /* Ghidra 1480-1669: testFbeSynthetic2 — scrypt setup + repeated
             * key block + HMAC sig + ipad/opad (args 0xc..0x11). */
            if (paramsI64(params, 0xB0) != 0x20) {
                /* QMessageLogger — PhysicalCracker.cpp:473 (QtMsgType 2) */
                qWarning() << "Invalid hmac signature size: "
                          << paramsI64(params, 0xB0);
                break;
            }
            /* Ghidra 1482-1483: dbd20 gate (như case 4). */
            if (static_cast<char>(
                    setupScryptGpuBuffers(self, deviceIdx)) == '\0')
                break;
            QByteArray repeatBlock;           /* Ghidra: local_res18 */
            buildRepeatedKeyBlock(self, &repeatBlock, repeatCount, 0x40);
                                                 /* Ghidra 1484: padSize 0x40 */
            /* Ghidra 1485-1489: scratch — empty SSO; puVar16 = params+0x80
             * (arg6). */
            MsvcStdString scratch;
            memset(scratch.u.inline_buf, 0, sizeof(scratch.u.inline_buf));
            scratch.size = 0;
            scratch.capacity = 0xF;
            MsvcStdString *paramsString80 =
                reinterpret_cast<MsvcStdString *>(params + 0x80);
            QByteArray keyPair[2];           /* Ghidra: &local_88 */
            buildHmacKeyBlockPair(self, keyPair, repeatCount, 0x20);
                                                 /* Ghidra 1490: padSize 0x20 */
            /* Ghidra 1491-1503: destroy scratch — idiom chết (cap = 0xF). */
            freeMsvcStringBlock(&scratch);

            /* Ghidra 1504-1510: repeat buffer (flags 1, size =
             * repeatBlock.size, arg6 = params+0x80) → holder+0xf. */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(repeatBlock.size()),
                           &holder->repeatBuf, paramsString80);
            /* Ghidra 1511-1516: sig buffer 0x20 (flags 4, 5-arg). */
            createGpuBuffer(self->m_mapData, mapKey, 4, 0x20,
                           &holder->sigBuf, nullptr);
            /* Ghidra 1517-1523: ipad buffer (flags 1, size = keyPair[0]
             * .size). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair[0].size()),
                           &holder->ipadBuf, nullptr);
            /* Ghidra 1524-1530: opad buffer (flags 1, size = keyPair[1]
             * .size). */
            createGpuBuffer(self->m_mapData, mapKey, 1,
                           static_cast<int64_t>(keyPair[1].size()),
                           &holder->opadBuf, nullptr);

            /* Ghidra 1531-1643: clSetKernelArg 0xc..0x11 + enqueue ×4; lỗi
             * → "openCL fail: " << err (unit 488..498); thành công → result
             * = 1 (1643). do/while(0) fold goto LAB_1403db955 (1652-1656). */
            const int32_t argSize70 = paramsI32(params, 0x70);
            const int32_t argSize90Plus0x60 = paramsI32(params, 0x90) + 0x60;
            int openCLErr = clSetKernelArg(value2->kernel, 0xc, 8,
                                          &holder->repeatBuf);
            if (openCLErr == 0) {
                do {
                    openCLErr = clSetKernelArg(value2->kernel, 0xd, 4,
                                              &argSize70);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:489
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 0xe, 8,
                                              &holder->sigBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:490
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 0xf, 8,
                                              &holder->ipadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:491
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 0x10, 8,
                                              &holder->opadBuf);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:492
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    openCLErr = clSetKernelArg(value2->kernel, 0x11, 4,
                                              &argSize90Plus0x60);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:493
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1591-1594: enqueue repeatBlock → repeatBuf. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->repeatBuf, 1, 0,
                        static_cast<size_t>(repeatBlock.size()),
                        repeatBlock.constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:495
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1604-1609: enqueue hmac sig → sigBuf. */
                    MsvcStdString *sigString =
                        reinterpret_cast<MsvcStdString *>(params + 0xA0);
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->sigBuf, 1, 0,
                        paramsI64(params, 0xB0), msvcStringData(sigString),
                        0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:496
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1619-1621: enqueue ipad. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->ipadBuf, 1, 0,
                        static_cast<size_t>(keyPair[0].size()),
                        keyPair[0].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:497
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    /* Ghidra 1631-1633: enqueue opad. */
                    openCLErr = clEnqueueWriteBuffer(
                        holder->queue, holder->opadBuf, 1, 0,
                        static_cast<size_t>(keyPair[1].size()),
                        keyPair[1].constData(), 0, nullptr, nullptr);
                    if (openCLErr != 0) {
                        /* QMessageLogger — PhysicalCracker.cpp:498
                         * (QtMsgType 2) */
                        qWarning() << "openCL fail: " << openCLErr;
                        break;
                    }
                    result = 1;              /* Ghidra 1643 */
                } while (false);
            }
            else {
                /* QMessageLogger — PhysicalCracker.cpp:488 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                /* Ghidra 1652-1656 LAB_1403db955: release (folded) +
                 * uVar7 = 0. */
            }
            /* Ghidra 1658-1661: ~QByteArray(local_80/88/local_res18) —
             * RAII; goto LAB_1403dbc95. */
            break;
        }
        case 6:
            /* QMessageLogger — PhysicalCracker.cpp:504 (QtMsgType 2) */
            qWarning() << "FbeSyntheticWithoutGatekeeper is not supported";
            break;                          /* Ghidra 1670-1677 */
        case 7: {
            /* Ghidra 1678-1725: testFdeScrypt — buffer scrypted ikey +
             * arg 0xc + enqueue. */
            if (paramsI64(params, 0x150) != 0x20) {
                /* QMessageLogger — PhysicalCracker.cpp:508 (QtMsgType 2) */
                qWarning() << "Invalid scrypted ikey size: "
                          << paramsI64(params, 0x150);
                break;
            }
            /* Ghidra 1680-1681: dbd20 gate (như case 4). */
            if (static_cast<char>(
                    setupScryptGpuBuffers(self, deviceIdx)) == '\0')
                break;
            /* Ghidra 1682-1687: ikey buffer 0x20 (flags 4, 5-arg) →
             * holder+0xe. */
            createGpuBuffer(self->m_mapData, mapKey, 4, 0x20,
                           &holder->ikeyBuf, nullptr);
            int openCLErr = clSetKernelArg(value2->kernel, 0xc, 8,
                                          &holder->ikeyBuf);
            if (openCLErr == 0) {
                /* Ghidra 1691-1696: enqueue scrypted ikey (string params
                 * +0x140, cap@+0x158; size params+0x150) → ikeyBuf. */
                MsvcStdString *ikeyString =
                    reinterpret_cast<MsvcStdString *>(params + 0x140);
                openCLErr = clEnqueueWriteBuffer(
                    holder->queue, holder->ikeyBuf, 1, 0,
                    paramsI64(params, 0x150), msvcStringData(ikeyString),
                    0, nullptr, nullptr);
                if (openCLErr == 0) {
                    result = 1;              /* Ghidra 1698-1699: goto
                                              * LAB_1403dbc95 */
                }
                else {
                    /* QMessageLogger — PhysicalCracker.cpp:519
                     * (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                }
            }
            else {
                /* QMessageLogger — PhysicalCracker.cpp:517 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
            }
            break;
        }
        case 8:
            /* QMessageLogger — PhysicalCracker.cpp:525 (QtMsgType 2) */
            qWarning() << "FdeScryptKeymaster is not supported";
            break;                          /* Ghidra 1726-1732 */
        case 9:
            /* QMessageLogger — PhysicalCracker.cpp:529 (QtMsgType 2) */
            qWarning() << "FdePbkdf2 is not supported";
            /* Ghidra 1733-1739: case 9 không có break — rơi vào tail 1740;
             * fold: break. */
            break;
        default:
            /* QMessageLogger — PhysicalCracker.cpp:537 (QtMsgType 2) */
            qWarning() << "Unknown brute force option";
            break;                          /* Ghidra 997-1003 */
        }

        /* Ghidra 1740-1742: if (local_res8 != 0) (**(code **)*local_res8)
         * (local_res8,1) — release logger stream (flag 1) của qWarning cuối
         * — folded vào qWarning (RAII). */
    }

    /* Ghidra LAB_1403dbc93 (1744-1745): uVar7 = 0 — result đã init 0 và
     * chỉ các path thành công set result = 1 (goto LAB_1403dbc95 bỏ qua
     * dbc93) ⇒ gán này冗余 với init. */
    /* Ghidra LAB_1403dbc95 (1746-1764): release control block cục bộ —
     * _Uses-- (old==1 → ctrl vft[0] destroy; _Weak-- (old==1 → vft[1]
     * dispose)) = releaseSharedRef(ctrl). Map value giữ reference qua
     * value->ctrl (đã inc tại 955-959). */
    releaseSharedRef(ctrl);

    return result;                         /* Ghidra 1765: return uVar7 */
}

/* ============================================================================
 * [VA: 0x1403dbd20 | MOBILeditForensic.exe.c:626473 | FUN_1403dbd20]
 * Reconstructed: setupScryptGpuBuffers — dựng repeated scrypt block
 *                (QByteArray(0x40,'\0') + fromStdString(local_80)
 *                + QByteArray(4,'\0'), pad bội 4, repeat `repeat` lần),
 *                tạo 4 GPU buffer (blockBuf flags 1 @holder+0x40;
 *                scryptBuf1/2/3 flags 0x201 @holder+0x48/0x50/0x58 với size
 *                theo params+0x08/0x10/0x18), clSetKernelArg args 4..11,
 *                clEnqueueWriteBuffer blockBuf. Lỗi → "openCL fail: " << err
 *                (unit 599..606, 608); thành công → 1. INFERRED: tên + chữ
 *                ký (param_1 = this, param_2 = deviceIdx làm map key).
 * Original unit: PhysicalCracker.cpp
 * Evidence:      call-site FUN_1403d9e00 — 1337/1482/1680 (cases 4/5/7,
 *                gate (char)ret != 0); struct GpuValue/GpuHolder; QMessageLogger
 *                units 599..608 (QtMsgType 2); idiom storeClMemSlot với
 *                sentinel &local_70/68/60/58 (Ghidra 1802-1805).
 * ============================================================================ */
undefined8 setupScryptGpuBuffers(CPhysicalCracker *self, int deviceIdx)
{
    /* Ghidra 1807-1808: plVar1 = m_mapData (+0x20); local_res10[0] = param_2
     * — map key (deviceIdx). local_res10[1] không init — UNKNOWN (như d9e00). */
    int mapKey[2];
    mapKey[0] = deviceIdx;

    /* Ghidra 1809-1811: value = cd1c0(m_mapData, key); puVar14 = value->obj
     * (+0x18) = GPU holder (ctrl+0x10); local_90 = holder. */
    GpuValue *value = reinterpret_cast<GpuValue *>(
        FUN_1403cd1c0(self->m_mapData, mapKey));
    GpuHolder *holder = reinterpret_cast<GpuHolder *>(value->obj);

    /* Ghidra 1812-1814: uVar3 = value->repeat (+0x10); lVar21 = (int)repeat.
     * Ghidra re-lookup value — trả cùng value ⇒ fold về value2. */
    GpuValue *value2 = reinterpret_cast<GpuValue *>(
        FUN_1403cd1c0(self->m_mapData, mapKey));
    const uint32_t repeatCount = static_cast<uint32_t>(value2->repeat);

    /* Ghidra 1815-1818: params theo m_key.toInt(10). */
    longlong *teeRaw = FUN_14019fd10(
        reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *teeMap = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    char *params = reinterpret_cast<char *>(FUN_1403ec310(teeMap, keyIndex));

    /* Ghidra 1802-1805: sentinel locals — CHỈ dùng cho address comparison
     * trong storeClMemSlot (UNKNOWN semantics; heap slot ≠ stack sentinel
     * → nhánh if chết). Giữ verbatim control flow. */
    longlong sentinel70;                    /* Ghidra: &local_70 */
    longlong sentinel68;                    /* Ghidra: &local_68 */
    longlong sentinel60;                    /* Ghidra: &local_60 */
    QByteArray sentinel58[3];                /* Ghidra: local_58 → &local_58 */

    /* Ghidra 1819-1833: local_res20 = QByteArray(0x40,'\0')
     *              + fromStdString(local_80) + QByteArray(4,'\0').
     * local_80 = basic_string<> (Ghidra 1800) — KHÔNG thấy init trong render;
     * 1832 ~QByteArray(local_80) (Ghidra type confusion). INFERRED: empty SSO
     * string (default-constructed); fromStdString → QByteArray rỗng. */
    MsvcStdString local_80;
    memset(local_80.u.inline_buf, 0, sizeof(local_80.u.inline_buf));
    local_80.size = 0;
    local_80.capacity = 0xF;
    QByteArray block;                                      // local_res20
    block = QByteArray(0x40, '\0');                         /* Ghidra 1821 */
    block.append(QByteArray::fromStdString(local_80));       /* Ghidra 1823 */
    block.append(QByteArray(4, '\0'));                      /* Ghidra 1827 */

    /* Ghidra 1834-1842: pad bội 4 (idiom & 0x80000003 — giống
     * buildRepeatedKeyBlock; 4-r zero bytes). */
    uint32_t rem = static_cast<uint32_t>(block.size()) & 0x80000003;
    if (static_cast<int32_t>(rem) < 0)
        rem = (rem - 1 | 0xFFFFFFFC) + 1;
    if (rem != 0)
        block.append(QByteArray(static_cast<int>(4 - rem), '\0'));

    /* Ghidra 1843-1850: local_res18 = block repeat repeatCount lần. */
    QByteArray repeated;                                    // local_res18
    if (0 < static_cast<int32_t>(repeatCount)) {
        uint64_t i = repeatCount;
        do {
            repeated.append(block);
            --i;
        } while (i != 0);
    }

    /* Ghidra 1851: iVar6 = repeated.size. */
    const int32_t repeatedSize = static_cast<int32_t>(repeated.size());

    /* Ghidra 1852-1865: buffer 0 — clCreateBuffer(ctx, flags 1, repeatedSize)
     * → holder+0x40 (plVar8 = puVar14+8). Store-or-release sentinel &local_70. */
    createScryptBuffer(self->m_mapData, mapKey, 1, repeatedSize,
                       &holder->blockBuf, &sentinel70);
    /* Ghidra 1866-1869: buffer 1 — flags 0x201, size
     * (params[0x10]*params[0x18]+1)*repeat*0x80 → holder+0x48 (sentinel 68). */
    const int64_t size1 = (paramsI64(params, 0x10) * paramsI64(params, 0x18) + 1)
                         * static_cast<int64_t>(repeatCount) * 0x80;
    createScryptBuffer(self->m_mapData, mapKey, 0x201, size1,
                       &holder->scryptBuf1, &sentinel68);
    /* Ghidra 1882-1885: buffer 2 — flags 0x201, size
     * repeat*params[0x10]*params[0x08]*0x80 → holder+0x50 (sentinel 60). */
    const int64_t size2 = static_cast<int64_t>(repeatCount)
                         * paramsI64(params, 0x10) * paramsI64(params, 0x08) * 0x80;
    createScryptBuffer(self->m_mapData, mapKey, 0x201, size2,
                       &holder->scryptBuf2, &sentinel60);
    /* Ghidra 1898-1900: buffer 3 — flags 0x201, size repeat*params[0x10]*0x80
     * → holder+0x58 (plVar19 = local_90+0xb; sentinel local_58). */
    const int64_t size3 = static_cast<int64_t>(repeatCount)
                         * paramsI64(params, 0x10) * 0x80;
    createScryptBuffer(self->m_mapData, mapKey, 0x201, size3,
                       &holder->scryptBuf3, sentinel58);

    /* Ghidra 1913-1939: clSetKernelArg args 4..11; kernel = value->kernel
     * (+0x08; Ghidra re-lookup mỗi lần — fold về valueK). Args 4/9/10/11 =
     * slot addresses (plVar8/plVar2/plVar20/plVar19); args 5..8 = params+0x30
     * (i32) / params+0x08/0x10/0x18 (i64). Lỗi → "openCL fail: " << err
     * (unit 599..606); enqueue lỗi → 608; thành công → result = 1 (goto
     * LAB_1403dc4c1). do/while(0) fold các goto. */
    GpuValue *valueK = reinterpret_cast<GpuValue *>(
        FUN_1403cd1c0(self->m_mapData, mapKey));
    void *kernel = valueK->kernel;
    /* Ghidra 1917: CONCAT44(noise, *(int32*)(params+0x30)) — clSetKernelArg
     * đọc 4 byte tại &local_res8 = lower dword = params+0x30. */
    const int32_t argValue5 = paramsI32(params, 0x30);
    const int64_t argValue6 = paramsI64(params, 0x08);
    const int64_t argValue7 = paramsI64(params, 0x10);
    const int64_t argValue8 = paramsI64(params, 0x18);
    undefined8 result = 0;                    /* Ghidra: uVar18 */
    int openCLErr = clSetKernelArg(kernel, 4, 8, &holder->blockBuf);
    if (openCLErr == 0) {
        do {
            openCLErr = clSetKernelArg(kernel, 5, 4, &argValue5);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:600 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            openCLErr = clSetKernelArg(kernel, 6, 8, &argValue6);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:601 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            openCLErr = clSetKernelArg(kernel, 7, 8, &argValue7);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:602 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            openCLErr = clSetKernelArg(kernel, 8, 8, &argValue8);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:603 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            openCLErr = clSetKernelArg(kernel, 9, 8, &holder->scryptBuf1);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:604 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            openCLErr = clSetKernelArg(kernel, 10, 8, &holder->scryptBuf2);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:605 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            openCLErr = clSetKernelArg(kernel, 11, 8, &holder->scryptBuf3);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:606 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            /* Ghidra 1941-1944: enqueue repeated block → blockBuf; queue =
             * *local_90 = holder->queue; size = repeated.size; ptr = data. */
            openCLErr = clEnqueueWriteBuffer(
                holder->queue, holder->blockBuf, 1, 0,
                static_cast<size_t>(repeatedSize), repeated.constData(),
                0, nullptr, nullptr);
            if (openCLErr != 0) {
                /* QMessageLogger — PhysicalCracker.cpp:608 (QtMsgType 2) */
                qWarning() << "openCL fail: " << openCLErr;
                break;
            }
            result = 1;                      /* Ghidra 1946: uVar18 = 1 */
        } while (false);
    }
    else {
        /* QMessageLogger — PhysicalCracker.cpp:599 (QtMsgType 2) */
        qWarning() << "openCL fail: " << openCLErr;
        /* Ghidra 2027-2030: release logger stream (folded — RAII) +
         * uVar18 = 0 (result đã 0). */
    }

    /* Ghidra 2031-2034 LAB_1403dc4c1: ~QByteArray(local_res18/20) — RAII
     * (block/repeated destruct tại scope end); return uVar18. */
    return result;
}

/* ============================================================================
 * [VA: 0x1403dc4f0 | MOBILeditForensic.exe.c:626743 | FUN_1403dc4f0]
 * Reconstructed: isGpuModeSupported — predicate GPU: mode 2/3/4/5/7 → true
 *                (low byte 1); mode 0/6/8/9/default → qWarning + false.
 *                INFERRED: tên + chữ ký (param_1 = this); trả ulonglong với
 *                low byte = bool, upper byte = address noise (Ghidra CONCAT71
 *                / mask idiom).
 * Original unit: PhysicalCracker.cpp
 * Evidence:      mode-set {2,3,4,5,7} khớp setupGpuBuffersAndArgs (d9e00) +
 *                selectKernelName (d9850); QMessageLogger units 106/110/114/
 *                118/122 (QtMsgType 2); Ghidra 2073 CONCAT71 / 2099 mask.
 * ============================================================================ */
ulonglong isGpuModeSupported(CPhysicalCracker *self)
{
    longlong *teeRaw = FUN_14019fd10(
        reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *teeMap = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    undefined4 *params = reinterpret_cast<undefined4 *>(
        FUN_1403ec310(teeMap, keyIndex));
    switch (*reinterpret_cast<int32_t *>(params)) {    /* mode = *puVar4 */
    case 0:
        /* QMessageLogger — PhysicalCracker.cpp:118 (QtMsgType 2) */
        qWarning() << "Unsupported brute force option";
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        /* Ghidra 2073: return CONCAT71((int7)((ulonglong)puVar4 >> 8), 1)
         * = (puVar4 & ~0xFF) | 1 — low byte = 1 (true); upper 7 byte =
         * address noise. INFERRED: predicate bool qua low byte. */
        return (reinterpret_cast<ulonglong>(params) & 0xFFFFFFFFFFFFFF00ULL)
               | 0x1;
    case 6:
        /* QMessageLogger — PhysicalCracker.cpp:106 (QtMsgType 2) */
        qWarning() << "FbeSyntheticWithoutGatekeeper is not supported";
        break;
    case 8:
        /* QMessageLogger — PhysicalCracker.cpp:110 (QtMsgType 2) */
        qWarning() << "FdeScryptKeymaster is not supported";
        break;
    case 9:
        /* QMessageLogger — PhysicalCracker.cpp:114 (QtMsgType 2) */
        qWarning() << "FdePbkdf2 is not supported";
        break;
    default:
        /* QMessageLogger — PhysicalCracker.cpp:122 (QtMsgType 2) */
        qWarning() << "Unknown brute force option";
        break;
    }
    /* Ghidra 2096-2099: release logger stream (fold — RAII) + return
     * (ulonglong)pQVar6 & 0xffffffffffffff00 — pQVar6 = vft[0](stream,1)
     * (void → 0); mask low byte → 0 (false). */
    return 0;
}

/* ============================================================================
 * [VA: 0x1403dc6d0 | MOBILeditForensic.exe.c:626809 | FUN_1403dc6d0]
 * Reconstructed: verifyHmacMode3 — derive key (d86d0(params+0x60, param_2))
 *                → SHA256 → append params+0x80 string → HMAC-SHA256(key =
 *                params+0x40) → so memcmp với params+0xA0 string. INFERRED:
 *                tên; param_2 = candidate (MsvcStdString* từ toStdString,
 *                truyền cho d86d0). Mode 3 — KHÁC dc9f0 (mode 2, không
 *                SHA256/append).
 * Original unit: PhysicalCracker.cpp
 * Evidence:      call-site FUN_1403dcf60:2588 (mode 3, invert); d86d0 =
 *                11_logical; EVP_sha256/HMAC; SSO idiom msvcStringData;
 *                free+reset idiom (freeMsvcStringBlock); params+0x80 string
 *                (size@+0x90, cap@+0x98), key params+0x40 (size@+0x50,
 *                cap@+0x58), expect params+0xA0 (size@+0xB0, cap@+0xB8).
 * ============================================================================ */
bool verifyHmacMode3(CPhysicalCracker *self, undefined8 *param2)
{
    longlong *teeRaw = FUN_14019fd10(
        reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *teeMap = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    undefined *params = reinterpret_cast<undefined *>(
        FUN_1403ec310(teeMap, keyIndex));

    /* Ghidra 2137: d86d0(out = derivedKey, params+0x60, param_2) — derive
     * key; d86d0 khởi tạo derivedKey (data/size/cap). */
    MsvcStdString derivedKey;                       // local_48/local_38/local_30
    FUN_1403d86d0(&derivedKey, params + 0x60, param2);

    /* Ghidra 2138-2154: digest = SHA256(derivedKey) — heap 0x30, size 0x20,
     * cap 0x2f, zeroed. */
    MsvcStdString digest;                           // local_88/uStack_80/local_78/local_70
    digest.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x30));
    digest.size = 0x20;
    digest.capacity = 0x2F;
    memset(digest.u.heap_ptr, 0, 0x20);             /* Ghidra 2145-2149 */
    SHA256(reinterpret_cast<const unsigned char *>(msvcStringData(&derivedKey)),
          derivedKey.size,
          reinterpret_cast<unsigned char *>(digest.u.heap_ptr));

    /* Ghidra 2155-2172: append params+0x80 string vào digest — capacity check
     * (cap-size < appendSize → FUN_140305a70 grow+append; else memmove
     * inline + NUL). */
    MsvcStdString *appendStr = reinterpret_cast<MsvcStdString *>(params + 0x80);
    const char *appendData = msvcStringData(appendStr);
    const uint64_t appendSize = appendStr->size;
    if (digest.capacity - digest.size < appendSize) {
        /* Ghidra 2161: arg3 = (byte)local_res8[0] — register noise (proto
         * FUN_140305a70 reservedNoise). */
        FUN_140305a70(&digest, appendSize, 0, appendData, appendSize);
    } else {
        char *dst = const_cast<char *>(msvcStringData(&digest)) + digest.size;
        digest.size = appendSize + digest.size;
        memmove(dst, appendData, appendSize);
        dst[appendSize] = '\0';
    }

    /* Ghidra 2173-2195: hmacOut = HMAC-SHA256(key = params+0x40, digest) —
     * heap 0x30, size 0x20, cap 0x2f, zeroed; EVP_sha256; mdLen = local_res8. */
    MsvcStdString hmacOut;                          // local_68/local_60/local_58/local_50
    hmacOut.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x30));
    hmacOut.size = 0x20;
    hmacOut.capacity = 0x2F;
    memset(hmacOut.u.heap_ptr, 0, 0x20);
    int mdLen = 0;                                  /* Ghidra: local_res8 */
    MsvcStdString *keyStr = reinterpret_cast<MsvcStdString *>(params + 0x40);
    HMAC(EVP_sha256(),
         msvcStringData(keyStr), static_cast<int>(keyStr->size),
         reinterpret_cast<const unsigned char *>(msvcStringData(&digest)),
         static_cast<int>(digest.size),
         reinterpret_cast<unsigned char *>(hmacOut.u.heap_ptr), &mdLen);

    /* Ghidra 2196-2217: compare hmacOut vs params+0xA0 string (SSO-aware,
     * size@+0xB0): sizes equal → (size==0 || memcmp==0). */
    MsvcStdString *expectStr = reinterpret_cast<MsvcStdString *>(params + 0xA0);
    bool bVar13;
    if (hmacOut.size == expectStr->size) {
        if (hmacOut.size == 0)
            bVar13 = true;
        else
            bVar13 = memcmp(msvcStringData(&hmacOut), msvcStringData(expectStr),
                           hmacOut.size) == 0;
    } else {
        bVar13 = false;
    }

    /* Ghidra 2218-2253: free + reset heap blocks hmacOut/digest/derivedKey
     * (freeMsvcStringBlock; Ghidra reset size 0, cap 0xF, data &= ~0xFF —
     * noise mask; fold: free only). */
    freeMsvcStringBlock(&hmacOut);
    freeMsvcStringBlock(&digest);
    freeMsvcStringBlock(&derivedKey);
    return bVar13;
}

/* ============================================================================
 * [VA: 0x1403dc9f0 | MOBILeditForensic.exe.c:626965 | FUN_1403dc9f0]
 * Reconstructed: verifyHmacMode2 — derive key (d86d0(params+0x60, param_2))
 *                → HMAC-SHA256(key = params+0x40, derivedKey) trực tiếp (KHÔNG
 *                SHA256/append — khác mode 3) → so memcmp với params+0xA0.
 *                INFERRED: tên; param_2 = candidate (MsvcStdString*).
 * Original unit: PhysicalCracker.cpp
 * Evidence:      call-site FUN_1403dcf60:2566 (mode 2, invert); dc6d0 = mode 3;
 *                EVP_sha256/HMAC; SSO idiom msvcStringData; freeMsvcStringBlock.
 * ============================================================================ */
bool verifyHmacMode2(CPhysicalCracker *self, undefined8 *param2)
{
    longlong *teeRaw = FUN_14019fd10(
        reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *teeMap = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    undefined *params = reinterpret_cast<undefined *>(
        FUN_1403ec310(teeMap, keyIndex));

    /* Ghidra 2287: d86d0(out = derivedKey, params+0x60, param_2). */
    MsvcStdString derivedKey;                       // local_38/local_28/local_20
    FUN_1403d86d0(&derivedKey, params + 0x60, param2);

    /* Ghidra 2288-2309: hmacOut = HMAC-SHA256(key = params+0x40, derivedKey)
     * — heap 0x30, size 0x20, cap 0x2f, zeroed. */
    MsvcStdString hmacOut;                          // local_58/local_50/local_48/local_40
    hmacOut.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x30));
    hmacOut.size = 0x20;
    hmacOut.capacity = 0x2F;
    memset(hmacOut.u.heap_ptr, 0, 0x20);            /* Ghidra 2288-2297 */
    int mdLen = 0;                                  /* Ghidra: local_res8 */
    MsvcStdString *keyStr = reinterpret_cast<MsvcStdString *>(params + 0x40);
    HMAC(EVP_sha256(),
         msvcStringData(keyStr), static_cast<int>(keyStr->size),
         reinterpret_cast<const unsigned char *>(msvcStringData(&derivedKey)),
         static_cast<int>(derivedKey.size),
         reinterpret_cast<unsigned char *>(hmacOut.u.heap_ptr), &mdLen);

    /* Ghidra 2310-2331: compare hmacOut vs params+0xA0 (size@+0xB0). */
    MsvcStdString *expectStr = reinterpret_cast<MsvcStdString *>(params + 0xA0);
    bool bVar12;
    if (hmacOut.size == expectStr->size) {
        if (hmacOut.size == 0)
            bVar12 = true;
        else
            bVar12 = memcmp(msvcStringData(&hmacOut), msvcStringData(expectStr),
                           hmacOut.size) == 0;
    } else {
        bVar12 = false;
    }

    /* Ghidra 2332-2353: free hmacOut + derivedKey heap blocks. */
    freeMsvcStringBlock(&hmacOut);
    freeMsvcStringBlock(&derivedKey);
    return bVar12;
}

/* ---- dcc10 helpers: QListData layout + release idiom (Ghidra 2372-2412) ---- */
namespace {

/* ext: QListData layout — Ghidra types Data/QString opaque ⇒ byte
 * arithmetic. Element slot i = base + (i+2)*8 (header 4×uint32 @ +0x00..
 * +0x0f; array @ +0x10; element = 8-byte QString d-pointer). */
struct QListDataRaw {
    uint32_t ref;      /* +0x00 — ref count (0xFFFFFFFF = FreeList sentinel) */
    uint32_t field04;  /* +0x04 — arg FUN_1401108f0 (detach guard); UNKNOWN */
    uint32_t begin;    /* +0x08 — index begin */
    uint32_t end;      /* +0x0c — index end */
};

/* ext: MSVC interlocked decrement (LOCK/UNLOCK fold) — trả old value. */
uint32_t listAtomicDecRef(uint32_t *refSlot)
{
    uint32_t old = *refSlot;
    *refSlot = old - 1;
    return old;
}

/* ext: detach guard (Ghidra 2439-2441 ×4) — ref > 1 → FUN_1401108f0(list,
 * field04) (QList copy-on-write grow; field04 UNKNOWN). */
void listDetachGuard(QListData *listData)
{
    QListDataRaw *list = reinterpret_cast<QListDataRaw *>(listData);
    if (1 < list->ref)
        FUN_1401108f0(listData, static_cast<int>(list->field04));
}

/* ext: destroy QString elements [begin, end) — Ghidra 2407-2412 (idiom
 * lặp 3×): slot từ element(end) giảm 8 byte/step tới element(begin). */
void destroyListQStringRange(QListDataRaw *list)
{
    char *slot = reinterpret_cast<char *>(list) + (list->end + 2) * 8;
    const char *stop =
        reinterpret_cast<char *>(list) + (list->begin + 2) * 8;
    while (slot != stop) {
        slot -= 8;
        QString_destruct(slot);            /* ext: ~QString */
    }
}

/* ext: release idiom QListData copy (Ghidra 2395-2412, 2416-2433,
 * 2457-2474): ref != 0 → { ref == -1 → false (FreeList); atomicDec;
 * old != 1 → false (still shared) }; ref == 0 / old == 1 → destroy
 * elements → true. Caller: false → return (skip dispose); true → dispose. */
bool releaseListDataCopy(QListData *listData)
{
    QListDataRaw *list = reinterpret_cast<QListDataRaw *>(listData);
    if (list->ref != 0) {
        if (list->ref == 0xFFFFFFFF)
            return false;                  /* Ghidra: FreeList sentinel */
        const uint32_t old = listAtomicDecRef(&list->ref);
        if (old != 1)
            return false;                  /* Ghidra: still shared → skip */
    }
    destroyListQStringRange(list);
    return true;
}

} // namespace

/* ============================================================================
 * [VA: 0x1403dcc10 | MOBILeditForensic.exe.c:627067 | FUN_1403dcc10]
 * Reconstructed: tryCandidateList — mode 2/3: copy danh sách ứng viên,
 *                duyệt ngược (iVar4 = size-1 → 0), lọc length ≥ 0xd, gọi
 *                vft[2](self, elemSlot, 0, 0) (header: verifyCandidate);
 *                result != 1 → ghi status + copy ứng viên vào output QString
 *                (result+8); result == 1 → destroy + remove; hết list →
 *                status 1 + QString rỗng; còn phần tử (length < 0xd) →
 *                fallback FUN_1403d14d0. Mode ∉ {2,3} → fallback ngay.
 *                INFERRED: tên + chữ ký.
 * Original unit: PhysicalCracker.cpp
 * Evidence:      header CPhysicalCracker:89-91 (vft[2] = verifyCandidate);
 *                Ghidra 2375-2486; QList copy idiom ×3 (releaseListDataCopy);
 *                detach guard ×4; QListData layout ref/begin/end + array
 *                @ +0x10; PTR_143021428 = QString rỗng (fromAscii_helper).
 * ============================================================================ */
int *tryCandidateList(CPhysicalCracker *self, int *result, int p3,
                      QListData *candidates)
{
    /* Ghidra 2375-2378: params theo m_key. */
    longlong *teeRaw = FUN_14019fd10(
        reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *teeMap = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    int *params = reinterpret_cast<int *>(
        FUN_1403ec310(teeMap, keyIndex));

    /* Ghidra 2379-2382: (uint)(*params - 2) > 1 → mode ∉ {2,3} → fallback
     * FUN_1403d14d0(this, result, p3, candidates); return param_2. */
    if (1U < static_cast<uint32_t>(*params) - 2U) {
        FUN_1403d14d0(reinterpret_cast<longlong *>(self), result, p3,
                      candidates);
        return result;
    }

    /* Ghidra 2383-2384: listCopy = copy of candidates (FUN_140109840 —
     * ref-counted); iVar4 = size. */
    QListData *listCopy = nullptr;
    FUN_140109840(&listCopy, candidates);
    int iVar4 = QListData_size(listCopy);

    /* Ghidra 2385-2486: do/while(true) — duyệt ngược. */
    for (;;) {
        for (;;) {
            iVar4 -= 1;
            if (iVar4 < 0) {
                /* Ghidra 2389-2413: list rỗng → status 1 + QString rỗng. */
                if (QListData_isEmpty(listCopy)) {
                    /* Ghidra 2391-2394: QString rỗng (fromAscii_helper
                     * (&PTR_143021428, 0)); *result = 1; copy → result+8;
                     * ~QString(temp). */
                    QString *emptyStr =
                        QString_fromAscii_helper(
                            reinterpret_cast<const char *>(&PTR_143021428), 0);
                    *result = 1;
                    QString_copyConstruct(reinterpret_cast<char *>(result) + 8,
                                         &emptyStr);
                    QString_destruct(&emptyStr);
                    /* Ghidra 2395-2412: release idiom. */
                    if (!releaseListDataCopy(listCopy))
                        return result;          /* Ghidra 2397/2404 */
                }
                else {
                    /* Ghidra 2415: fallback FUN_1403d14d0 trên list copy. */
                    FUN_1403d14d0(reinterpret_cast<longlong *>(self), result,
                                 p3, listCopy);
                    /* Ghidra 2416-2433: release idiom. */
                    if (!releaseListDataCopy(listCopy))
                        return result;          /* Ghidra 2418/2425 */
                }
                /* Ghidra 2435-2437 LAB_1403dcf32: dispose + return. */
                QListData_dispose(listCopy);
                return result;
            }
            /* Ghidra 2439-2442: detach guard + at(list, iVar4). */
            listDetachGuard(listCopy);
            void **elemSlot =
                reinterpret_cast<void **>(QListData_at(listCopy, iVar4));
            /* Ghidra 2443: filter — *(uint)(*slot + 4) < 0xd → next (loop
             * trong). INFERRED: +4 = length field of element data
             * (QArrayData-style); giữ ứng viên length ≥ 13 = 0xd. */
            QTypedArrayData *elemData =
                *reinterpret_cast<QTypedArrayData **>(elemSlot);
            const uint32_t elemLen = *reinterpret_cast<uint32_t *>(
                reinterpret_cast<char *>(elemData) + 4);
            if (elemLen < 0xd)
                continue;
            break;
        }
        /* Ghidra 2444-2449: pcVar1 = vft[2] (*param_1 + 0x10); guard + at
         * lại (2445-2448); (*pcVar1)(self, elemSlot, 0, 0). */
        struct VerifyVtbl {
            void *slot0;
            void *slot1;
            int (*verifyCandidate)(CPhysicalCracker *, void **, int, int);
        };
        const VerifyVtbl *vft =
            *reinterpret_cast<const VerifyVtbl *const *>(self);
        listDetachGuard(listCopy);              /* Ghidra 2445-2447 */
        void **elemSlot2 =
            reinterpret_cast<void **>(QListData_at(listCopy, iVar4));
        const int iVar5 =
            vft->verifyCandidate(self, elemSlot2, 0, 0);   /* Ghidra 2449 */
        if (iVar5 != 1) {
            /* Ghidra 2450-2456: winner → *result = iVar5; QString copy
             * (element → result+8). */
            listDetachGuard(listCopy);          /* Ghidra 2451-2453 */
            void **winSlot =
                reinterpret_cast<void **>(QListData_at(listCopy, iVar4));
            *result = iVar5;
            QString_copyConstruct(reinterpret_cast<char *>(result) + 8,
                                  winSlot);
            /* Ghidra 2457-2474: release idiom. */
            if (!releaseListDataCopy(listCopy))
                return result;                  /* Ghidra 2459/2466 */
            /* Ghidra 2475 → LAB_1403dcf32: dispose + return. */
            QListData_dispose(listCopy);
            return result;
        }
        /* Ghidra 2477-2485: result == 1 → size re-check; if (iVar4 < size)
         * → ~QString(element) + remove(list, iVar4). */
        const int iVar5b = QListData_size(listCopy);
        if (iVar4 < iVar5b) {
            listDetachGuard(listCopy);          /* Ghidra 2479-2481 */
            void **rmSlot =
                reinterpret_cast<void **>(QListData_at(listCopy, iVar4));
            QString_destruct(rmSlot);
            QListData_remove(listCopy, iVar4);
        }
        /* Ghidra 2486: } while(true) — loop. */
    }
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CPhysicalCracker::verifyCandidateCpu
 *   (VA: 0x1403dcf60)
 * Original Unit : PhysicalCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:627199
 * REA Evidence  : ev_5dc319ff47681c6a0570dd719c4ce4f768d06c517d035388934b280dbea06a4d
 * Role          : CPU verifier for all Android physical modes including Mode 6
 *                 (spblob AES-GCM without Gatekeeper) & Mode 8 (FDE RSA-2048)
 * Reconstructed: verifyCandidateCpu — CPU verifier theo mode (switch(*params)):
 *                0/default/9 → qWarning (units 231/235/227); 2 → verifyHmacMode2
 *                (invert); 3 → verifyHmacMode3 (invert); 4/5 →
 *                deriveUserGkAuthDigest (size 0 → 3) + verifyHmacMode2/3;
 *                6 → spblob: "application-id" + 0x92 NUL + value@params+0xC0
 *                → SHA512 → resize 0x20 → d8820 join 5 cặp (rỗng → 1, khác
 *                → 0); 7 → so khối zero 0x20 với params+0x140; 8 → FDE RSA:
 *                e14a0 decrypt + d6d7c0 buffer 0x10/0x20 NUL + d8680 so với
 *                params+0x140 (f48a0/f47c0 cleanup); tail → 3. Trả 0 match /
 *                1 no-match / 3 unsupported. INFERRED: tên + chữ ký.
 * Evidence:      structs.h §7 CPhysicalCracker_verifyCandidateCpu =
 *                FUN_1403dcf60; PhysicalCracker.h:100-103 (member decl);
 *                QMessageLogger units 0xe3=227/0xe7=231/0xeb=235 (QtMsgType
 *                2); dc6d0/dc9f0 = verifier mode 3/2; d8820/d8680/d2fd0/
 *                d6d7c0/e14a0/f48a0/f47c0 = ext (11_logical + CRT/Qt).
 * ======================================================================== */
// WARNING: Type propagation algorithm not settling

undefined8 verifyCandidateCpu(CPhysicalCracker *self, QString *param2)
{
    /* Ghidra 2543-2547: prologue — params theo m_key. */
    undefined8 uVar14 = 0;
    longlong *teeRaw = FUN_14019fd10(
        reinterpret_cast<longlong *>(&self->m_teeObject));
    longlong *teeMap = FUN_1403a5c80(teeRaw);
    const uint32_t keyIndex = self->m_key.toInt(nullptr, 10);
    undefined4 *params = reinterpret_cast<undefined4 *>(
        FUN_1403ec310(teeMap, keyIndex));

    /* Ghidra locals stack REUSED across cases (switch arms):
     * std1 = local_108/uStack_100/local_f8/uStack_f0 (toStdString slot
     * case 2..5; output d8820 case 6; khối zero case 7/8);
     * std2 = local_e8/uStack_e0/local_d8/uStack_d0;
     * std3 = local_c8/uStack_c0/local_b8/uStack_b0 (toStdString slot
     * case 7); std4 = local_a8/local_a0/local_98/uStack_90 (toStdString
     * slot case 6); std5 = local_88/local_80/local_78/uStack_70
     * (toStdString slot case 8); qbaTemp = local_res8 (QByteArray sret). */
    QByteArray qbaTemp;
    MsvcStdString std1;
    MsvcStdString std2;
    MsvcStdString std3;
    MsvcStdString std4;
    MsvcStdString std5;

    switch (*params) {                            /* Ghidra 2548: switch(*puVar7) */
    case 0:
        /* QMessageLogger — PhysicalCracker.cpp:231 (QtMsgType 2) */
        qWarning() << "Unsupported brute force option";
        break;
    default:
        /* QMessageLogger — PhysicalCracker.cpp:235 (QtMsgType 2) */
        qWarning() << "Unknown brute force option";
        break;
    case 2: {
        /* Ghidra 2564-2566: toUtf8 → toStdString (slot std1) → dc9f0. */
        QString_toUtf8(param2, &qbaTemp);
        MsvcStdString *stdPtr = QByteArray_toStdString(&qbaTemp, &std1);
        const bool bVar2 =
            verifyHmacMode2(self, reinterpret_cast<undefined8 *>(stdPtr));
        freeMsvcStringBlock(&std1);                /* Ghidra 2567-2579 */
        qbaTemp.~QByteArray();                     /* Ghidra 2580 */
        return bVar2 ? 0 : 1;                      /* Ghidra 2581-2584 */
    }
    case 3: {
        /* Ghidra 2586-2588: mirror case 2 với dc6d0. */
        QString_toUtf8(param2, &qbaTemp);
        MsvcStdString *stdPtr = QByteArray_toStdString(&qbaTemp, &std1);
        const bool bVar2 =
            verifyHmacMode3(self, reinterpret_cast<undefined8 *>(stdPtr));
        freeMsvcStringBlock(&std1);                /* Ghidra 2589-2601 */
        qbaTemp.~QByteArray();                     /* Ghidra 2602 */
        return bVar2 ? 0 : 1;                      /* Ghidra 2603-2606 */
    }
    case 4: {
        /* Ghidra 2608-2611: toUtf8 → toStdString (slot std1) → ~QByteArray
         * → deriveUserGkAuthDigest(self, &std1) ghi đè std1. */
        QString_toUtf8(param2, &qbaTemp);
        QByteArray_toStdString(&qbaTemp, &std1);
        qbaTemp.~QByteArray();                      /* Ghidra 2610 */
        deriveUserGkAuthDigest(self, &std1);        /* Ghidra 2611 */
        if (std1.size == 0) {                      /* Ghidra 2612: local_f8 == 0 */
            uVar14 = 3;
        }
        else {
            const bool bVar2 =
                verifyHmacMode2(self, reinterpret_cast<undefined8 *>(&std1));
            if (!bVar2) {
                /* Ghidra 2617-2629: free std1 → return 1. */
                freeMsvcStringBlock(&std1);
                return 1;
            }
        }
        /* Ghidra 2632-2641: free std1 → return uVar14 (0 match / 3 gate). */
        freeMsvcStringBlock(&std1);
        return uVar14;
    }
    case 5: {
        /* Ghidra 2646-2649: mirror case 4 với dc6d0. */
        QString_toUtf8(param2, &qbaTemp);
        QByteArray_toStdString(&qbaTemp, &std1);
        qbaTemp.~QByteArray();                      /* Ghidra 2648 */
        deriveUserGkAuthDigest(self, &std1);        /* Ghidra 2649 */
        if (std1.size == 0) {                      /* Ghidra 2650: local_f8 == 0 */
            uVar14 = 3;
        }
        else {
            const bool bVar2 =
                verifyHmacMode3(self, reinterpret_cast<undefined8 *>(&std1));
            if (!bVar2) {
                /* Ghidra 2655-2665: free std1 → return 1. */
                freeMsvcStringBlock(&std1);
                return 1;
            }
        }
        /* Ghidra 2667-2676: free std1 → return uVar14 (0 match / 3 gate). */
        freeMsvcStringBlock(&std1);
        return uVar14;
    }
    case 6: {
        /* Ghidra 2681-2684: std2 = SSO literal "application-id" (size 0xe,
         * cap 0xf; word0 = "applicat" LE, word1 = "ion-id" LE — 2 byte cao
         * của word1 = 0 → NUL tại index 14). */
        std2.size = 0xe;
        std2.capacity = 0xf;
        *reinterpret_cast<uint64_t *>(std2.u.inline_buf) =
            0x746163696c707061ULL;
        *reinterpret_cast<uint64_t *>(std2.u.inline_buf + 8) =
            0x64692d6e6f69ULL;
        /* Ghidra 2685: append 0x92 NUL — INFERRED: append(n, ch) như d9be0.
         * Ghidra arg3 = (byte)local_res8 — register noise (chưa init). */
        FUN_14030e3d0(&std2, 0x92, 0, 0x92, '\0');
        /* Ghidra 2686: append value@params+0xC0 (msvcStringAppend). */
        msvcStringAppend(&std2,
                        reinterpret_cast<const MsvcStdString *>(params + 0x30));
        /* Ghidra 2687-2688: toUtf8 → toStdString (slot std4). */
        QString_toUtf8(param2, &qbaTemp);
        QByteArray_toStdString(&qbaTemp, &std4);
        undefined8 uVar10;
        uVar10 = FUN_1405e1990();                   /* Ghidra 2689 */
        freeMsvcStringBlock(&std4);                 /* Ghidra 2690-2702 */
        qbaTemp.~QByteArray();                      /* Ghidra 2703 */
        if (static_cast<char>(uVar10) == '\0') {    /* Ghidra 2704 */
            uVar14 = 3;
        }
        else {
            /* Ghidra 2708-2714: std3 = heap 0x50, size 0x40, cap 0x4f
             * (reset {0,0,0,0} tại 2708-2711 = dead stores — fold). */
            std3.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x50));
            std3.size = 0x40;
            std3.capacity = 0x4F;
            memset(std3.u.heap_ptr, 0, 0x40);    /* Ghidra 2715-2722: 8 word */
            std3.u.heap_ptr[0x40] = '\0';               /* Ghidra 2723 */
            /* Ghidra 2724-2728: SHA512(data(&std2), size(&std2), md) —
             * Ghidra drop arg md; buffer đích = std3.u.heap_ptr (vừa
             * zero-fill 0x40 = SHA512 digest size). */
            const char *std2Data = (std2.capacity > 0xF) ? std2.u.heap_ptr
                                                        : std2.u.inline_buf;
            SHA512(reinterpret_cast<const unsigned char *>(std2Data),
                   static_cast<size_t>(std2.size),
                   reinterpret_cast<unsigned char *>(std3.u.heap_ptr));
            /* Ghidra 2729: d2fd0 resize std3 về size 0x20 + NUL (truncate
             * SHA512 digest xuống nửa đầu — spblob dùng 0x20 byte). */
            FUN_1403d2fd0(&std3, 0x20, '\0');
            /* Ghidra 2730-2751: resolve 5 cặp {data, size} — thứ tự
             * verbatim; pair slot = 2 word liên tiếp (StrSizePair). */
            StrSizePair pairZero;                     /* Ghidra 2730-2731 */
            pairZero.data = nullptr;
            pairZero.size = 0;
            MsvcStdString *sP120 =                   /* Ghidra 2732-2736 */
                reinterpret_cast<MsvcStdString *>(params + 0x48);
            StrSizePair pairP120;
            pairP120.data = const_cast<char *>(msvcStringData(sP120));
            pairP120.size = sP120->size;
            MsvcStdString *sPE0 =                    /* Ghidra 2737-2741 */
                reinterpret_cast<MsvcStdString *>(params + 0x38);
            StrSizePair pairPE0;
            pairPE0.data = const_cast<char *>(msvcStringData(sPE0));
            pairPE0.size = sPE0->size;
            StrSizePair pairStd3;                     /* Ghidra 2742-2746 */
            pairStd3.data = const_cast<char *>(msvcStringData(&std3));
            pairStd3.size = std3.size;
            MsvcStdString *sP100 =                   /* Ghidra 2747-2751 */
                reinterpret_cast<MsvcStdString *>(params + 0x40);
            StrSizePair pairP100;
            pairP100.data = const_cast<char *>(msvcStringData(sP100));
            pairP100.size = sP100->size;
            /* Ghidra 2752-2753: join → std1 (d8820 tự reset std1 nội bộ). */
            FUN_1403d8820(&std1, 0, &pairP100, &pairStd3, &pairPE0,
                          &pairP120, &pairZero);
            if (std1.size == 0) {                    /* Ghidra 2754 */
                freeMsvcStringBlock(&std1);     /* Ghidra 2755-2765 */
                freeMsvcStringBlock(&std3);     /* Ghidra 2766-2776 */
                freeMsvcStringBlock(&std2);     /* Ghidra 2777-2785 */
                return 1;
            }
            freeMsvcStringBlock(&std1);         /* Ghidra 2787-2800 */
            freeMsvcStringBlock(&std3);         /* Ghidra 2801-2816 */
        }
        /* Ghidra 2818-2827: shared free std2 → return uVar14 (0/3). */
        freeMsvcStringBlock(&std2);
        return uVar14;
    }
    case 7: {
        /* Ghidra 2832-2841: std1 = heap 0x20, size 0x10, cap 0x1f, zero-fill
         * 0x10 + NUL@0x10 (reset {0,0,0,0} = dead stores — fold). */
        std1.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x20));
        std1.size = 0x10;
        std1.capacity = 0x1f;
        memset(std1.u.heap_ptr, 0, 0x10);        /* Ghidra 2839-2840 */
        std1.u.heap_ptr[0x10] = '\0';                   /* Ghidra 2841 */
        /* Ghidra 2842-2843: toUtf8 → toStdString (slot std3). */
        QString_toUtf8(param2, &qbaTemp);
        QByteArray_toStdString(&qbaTemp, &std3);
        undefined8 uVar10;
        uVar10 = FUN_1405e1990();                   /* Ghidra 2844 */
        freeMsvcStringBlock(&std3);                 /* Ghidra 2845-2857 */
        qbaTemp.~QByteArray();                      /* Ghidra 2858 */
        if (static_cast<char>(uVar10) == '\0') {   /* Ghidra 2859 */
            uVar14 = 3;
        }
        else {
            /* Ghidra 2863-2874: std2 = heap 0x30, size 0x20, cap 0x2f,
             * zero-fill 0x20 + NUL@0x20. */
            std2.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x30));
            std2.size = 0x20;
            std2.capacity = 0x2f;
            memset(std2.u.heap_ptr, 0, 0x20);    /* Ghidra 2870-2873 */
            std2.u.heap_ptr[0x20] = '\0';               /* Ghidra 2874 */
            uVar10 = FUN_1405e1990();                   /* Ghidra 2875 */
            /* Ghidra 2876-2877: uVar1 = uStack_d0; pppppppuVar8 = local_e8
             * — register copy của cap/data cho free path; fold (std2 không
             * đổi giữa save và free). */
            if (static_cast<char>(uVar10) == '\0') { /* Ghidra 2878 */
                uVar14 = 3;
            }
            else {
                /* Ghidra 2882-2891: expected = params+0x140; compare
                 * std2 (khối zero) với expected: size khác → mismatch;
                 * size == 0 → match; còn lại memcmp(std2data, expdata,
                 * std2.size). */
                MsvcStdString *expectStr =
                    reinterpret_cast<MsvcStdString *>(params + 0x50);
                const char *expectData = msvcStringData(expectStr);
                const char *std2Data = (std2.capacity > 0xF)
                                         ? std2.u.heap_ptr : std2.u.inline_buf;
                const bool mismatch =
                    (std2.size != expectStr->size) ||
                    (std2.size != 0 &&
                     memcmp(std2Data, expectData, std2.size) != 0);
                if (mismatch) {
                    freeMsvcStringBlock(&std2); /* Ghidra 2892-2902 */
                    freeMsvcStringBlock(&std1); /* Ghidra 2903-2910 */
                    return 1;
                }
            }
            freeMsvcStringBlock(&std2);          /* Ghidra 2914-2927 */
        }
        /* Ghidra 2929-2938: free std1 → return uVar14 (0 match / 3 gate). */
        freeMsvcStringBlock(&std1);
        return uVar14;
    }
    case 8: {
        /* Ghidra 2943-2952: std1 = heap 0x110, size 0x100, cap 0x10f,
         * memset 0x100 + NUL@0x100 (reset {0,0,0,0} = dead stores — fold). */
        std1.u.heap_ptr = static_cast<char *>(FUN_140e361a4(0x110));
        std1.size = 0x100;
        std1.capacity = 0x10f;
        memset(std1.u.heap_ptr, 0, 0x100);              /* Ghidra 2951 */
        std1.u.heap_ptr[0x100] = '\0';                    /* Ghidra 2952 */
        /* Ghidra 2953-2954: toUtf8 → toStdString (slot std5). */
        QString_toUtf8(param2, &qbaTemp);
        QByteArray_toStdString(&qbaTemp, &std5);
        undefined8 uVar10;
        uVar10 = FUN_1405e1990();                        /* Ghidra 2955 */
        freeMsvcStringBlock(&std5);                      /* Ghidra 2956-2968 */
        qbaTemp.~QByteArray();                           /* Ghidra 2969 */
        if (static_cast<char>(uVar10) == '\0') {     /* Ghidra 2970 */
            uVar14 = 3;
        }
        else {
            /* Ghidra 2974-2977: std3 = SSO empty {0, 0, 0, 0xf}. */
            *reinterpret_cast<uint64_t *>(std3.u.inline_buf + 8) = 0;
            std3.size = 0;
            std3.capacity = 0xf;
            std3.u.heap_ptr = nullptr;
            /* Ghidra 2978-2979: e14a0(params+0x160, params+0x180, &std1,
             * &std3) — RSA-2048 decrypt/verify → std1 (khối 0x100). */
            uVar10 = FUN_1405e14a0(
                reinterpret_cast<void *>(params + 0x58),
                reinterpret_cast<void *>(params + 0x60), &std1, &std3);
            if (static_cast<char>(uVar10) == '\0') { /* Ghidra 2980 */
                uVar14 = 3;
            }
            else {
                /* Ghidra 2984: append 0x10 NUL vào std2 — std2 CHƯA init
                 * trước lời gọi này (stack reuse across cases) — UNKNOWN. */
                FUN_14036d7c0(&std2, 0x10, '\0');
                uVar10 = FUN_1405e1990();                  /* Ghidra 2985 */
                if (static_cast<char>(uVar10) == '\0') {  /* Ghidra 2986 */
                    uVar14 = 3;
                }
                else {
                    /* Ghidra 2990: append 0x20 NUL vào std4 — std4 cũng
                     * chưa init — UNKNOWN. */
                    FUN_14036d7c0(&std4, 0x20, '\0');
                    uVar10 = FUN_1405e1990();               /* Ghidra 2991 */
                    if (static_cast<char>(uVar10) == '\0') {/* Ghidra 2992 */
                        uVar14 = 3;
                    }
                    else {
                        /* Ghidra 2996: d8680 so std4 (0x20 NUL) với
                         * params+0x140 — low byte 0 = mismatch. */
                        const longlong lVar5 = FUN_1403d8680(
                            &std4,
                            reinterpret_cast<const MsvcStdString *>(
                                params + 0x50));
                        if (static_cast<char>(lVar5) == '\0') {
                            /* Ghidra 2997-3031: mismatch path. */
                            FUN_1400f48a0(&std4);        /* Ghidra 2998 */
                            freeMsvcStringBlock(&std2);  /* Ghidra 2999-3011 */
                            freeMsvcStringBlock(&std3);  /* Ghidra 3012-3022 */
                            freeMsvcStringBlock(&std1);  /* Ghidra 3023-3030 */
                            return 1;
                        }
                    }
                    FUN_1400f48a0(&std4);                  /* Ghidra 3034 */
                }
                /* Ghidra 3036-3041: free std2 qua FUN_1400f47c0 (variant
                 * free — truyền data word + capacity, KHÁC header-word
                 * idiom); reset SSO {size=0, cap=0xf, data &= ~0xff} —
                 * fold: giữ call verbatim, reset chết (std2 không đọc lại). */
                if (std2.capacity > 0xF) {
                    FUN_1400f47c0(&std2, std2.u.heap_ptr, std2.capacity);
                }
            }
            freeMsvcStringBlock(&std3);                /* Ghidra 3043-3056 */
        }
        /* Ghidra 3058-3067: free std1 → return uVar14 (0 match / 3 gate). */
        freeMsvcStringBlock(&std1);
        return uVar14;
    }
    case 9:
        /* QMessageLogger — PhysicalCracker.cpp:227 (QtMsgType 2) */
        qWarning() << "FdePbkdf2 is not supported";
        break;         /* Ghidra: case 9 không có break — rơi xuống tail. */
    }

    /* Ghidra 3078-3082: release logger stream (if puVar11 != 0 →
     * vft[0](puVar11, 1)) — folded vào QMessageLogger temporary (RAII);
     * return 3. */
    return 3;
}

} // namespace qunlocking
