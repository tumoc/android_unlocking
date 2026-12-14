/*
 * AndroidBackupCracker.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidBackupCracker.cpp
 * Nguồn tái tạo: ../src/11_logical_backups_and_live_adb_ref.c — 11 hàm của
 *   CAndroidBackupCracker (ADB .ab backup PBKDF2 dual-salt verifier):
 *   10 hàm mang marker `[VA: ... | line | FUN_id]` + 1 hàm REA-symbol
 *   (FUN_1403d2520 = CAndroidBackupCracker::setupGpuBuffers — structs.h §7,
 *    alias CAndroidBackupCracker_setupGpuBuffers,
 *    ev_38ee69143f7c6e8524b8869cf83cbf80aafc9d1dd990f68c297088412ea07a44).
 * Subsystem: Case 1 Logical Backup — ADB .ab backup: parse metadata (password/
 *   salt/IV spans + encrypted blob + PBKDF2 iterations), derive GPU OpenCL
 *   buffers (androidBackup.cl), CPU verify PBKDF2-HMAC-SHA1 dual-salt.
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt được
 *   viết lại dạng C++ (RAII) nhưng giữ nguyên control flow, hằng số, literal
 *   và thứ tự vftable slot.
 *
 * Mã QtMsgType trong các literal QMessageLogger: 2 = qWarning, 3 = qCritical.
 * Literal file trong mọi QMessageLogger:
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
 * ⇒ mọi hàm có logger thuộc unit này (STYLE_GUIDE §4.1).
 * Bằng chứng layout: ../include/android_unlocking_structs.h §6/§7 +
 *   cpp/include/qunlocking/android_backup_cracker.h + cpassword_cracker.h
 *   (member offsets +0x20..+0xA0 + vft slot map).
 */

#include "qunlocking/android_backup_cracker.h"

#include <stdint.h>
#include <string.h>

struct QListNodeDummy;    /* placeholder — QListData/QMapDataBase đã fwd trong
                          * cpassword_cracker.h */
struct QMapNodeBase;      /* Qt5 QMap tree node (opaque here) */

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT / OpenCL) ---- */

/* ext: MSVC CRT — operator new/delete + size guards (idiom MSVC x64).
 * (android_backup_cracker.h còn khai báo bản qunlocking:: của FUN_140e361a4/
 * FUN_140e3676c cho các method — cùng symbol Ghidra.) */
void *FUN_140e361a4(size_t size);               /* ext: operator new */
void  thunk_FUN_140e3676c(void *block);         /* ext: operator delete */
void  _invalid_parameter_noinfo_noreturn(void);/* ext: MSVC noreturn assert */

/* ext: MSVC STL — vector destructor iterator (d2130 destroy 5 QString) */
void _eh_vector_destructor_iterator_(void *vec, size_t elemSize,
                                    size_t elemCount,
                                    void (*elemDtor)(long long));

/* ext: QList machinery (Qt5 QListData — d2130 dựng list 5 file .cl;
 * mirror PhysicalCracker.cpp:46-60) */
void QListData_realloc(QListData *list, int minimumSize);
                                       /* ext: QListData::realloc (Ghidra render
                                        * class-qualified `QListData::realloc`) */
void FUN_1401108f0(QListData *list, int minimumSize);
                                       /* ext: QList grow — nhánh else của
                                        * capacity check trong d2130 */
void FUN_14010cec0(QListData *list, void *elemSlot);
                                       /* ext: QList append 1 phần tử */
QString *QString_fromAscii_helper(const char *text, int size);
                                       /* ext: QString::fromAscii_helper — Ghidra
                                        * trả QTypedArrayData<>* (layout QString) */
extern void (*const QString_destructor_exref)(long long);
                                       /* ext: destructor symbol `~QString_exref`
                                        * (elem-dtor cho _eh_vector_destructor_iterator_) */

/* ext: QMap machinery (d20c0 freeGpuContextMap — precedent
 * AndroidDecrypt.cpp:94-113) */
void   QMapDataBase_freeTree(QMapDataBase *data, QMapNodeBase *node,
                            int nodeSize);
                                       /* Ghidra: QMapDataBase::freeTree(data,
                                        * node, nodeSize) — class-qualified */
void   QMapDataBase_freeData(QMapDataBase *data);
                                       /* Ghidra: QMapDataBase::freeData(data) */
void   FUN_1403cd100(void *valueSlot);
                                       /* ext: destroy value của node (+0x20) —
                                        * definition KHÔNG carve trong src
                                        * (chỉ call-site d20c0). */
void   FUN_14039bba0(void *node);
                                       /* ext: destroy node chain — definition
                                        * KHÔNG carve; INFERRED recursive
                                        * left/right child dtor. */

/* ext: destroy backup metadata struct (d2270 tail — FUN_1403d1df0(meta);
 * definition không carve trong tập src). */
void   FUN_1403d1df0(void *meta);

/* ext: MsvcStdString grow+append slow path (d2fd0 tail) — Ghidra render
 * (str, delta, noise, delta, ch); tham số 3 là register noise. Mirror
 * PhysicalCracker.cpp:106-111. */
void   FUN_14030e3d0(MsvcStdString *str, uint64_t n, uint64_t reservedNoise,
                    uint64_t n2, char ch);

/* ext: QString::toUtf8 (d3070) — Ghidra: QString::toUtf8(param_2) → local_e8
 * (sret slot). INFERRED: chữ ký. Mirror PhysicalCracker.cpp:178-180. */
void   QString_toUtf8(QString *str, QByteArray *out);
void  *FUN_1403cd1c0(void *mapData, void *key);

namespace qunlocking {

/* ext: Ghidra vftable symbol — d1f90 reset vft về qunlocking::CPasswordCracker::vftable
 * (Ghidra render class-qualified `qunlocking::CPasswordCracker::vftable`). */
extern const void *const CPasswordCracker_vftable;

namespace {

/* ext layout: map value — FUN_1403cd1c0 trả về (Ghidra lVar6/puVar9 trong
 * d2520): cùng layout GPU context map của CGpuPasswordCracker. Copy từ
 * PhysicalCracker.cpp:1265-1272 (GpuValue):
 *   +0x00 void *context   cl_context (clCreateBuffer arg1 = *puVar9)
 *   +0x08 void *kernel    cl_kernel (clSetKernelArg arg1 = *(lVar6 + 8);
 *                         Ghidra re-lookup value trước MỖI clSetKernelArg —
 *                         các lookup trả cùng value ⇒ fold về value2)
 *   +0x10 int32_t repeat  INFERRED: repeat count (d2520: uVar3 = *(uint*)(
 *                         value+0x10) — algoId cho FUN_1403cede0 + multiplier
 *                         bufferE)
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

/* ext: resolve MsvcStdString data ptr — Ghidra idiom lặp (d2520 619-622,
 * d3070 790-792/836-839): data = (capacity > 0xF) ? heap_ptr : inline_buf.
 * Mirror PhysicalCracker.cpp:1301-1304. */
const char *msvcStringData(const MsvcStdString *str)
{
    return (str->capacity > 0xF) ? str->u.heap_ptr : str->u.inline_buf;
}

/* ext: giải phóng block heap của MsvcStdString — Ghidra pattern (d2270
 * 249-257, d3070 849-859/863-872/880-888/892-901): capacity > 0xF ⇒ nếu
 * capacity+1 > 0xFFF thì free header word tại data-8 (kèm sanity check
 * 0x1F → _invalid_parameter_noinfo_noreturn), ngược lại free thẳng data.
 * Mirror AndroidDecryptTrustlet.cpp:114-131. */
void freeMsvcStringHeapBlock(MsvcStdString *str)
{
    if (str->capacity > 0xF && str->u.heap_ptr != nullptr) {
        char *data = str->u.heap_ptr;
        if (0xFFF < str->capacity + 1) {
            void **headerSlot = reinterpret_cast<void **>(data - 8);
            void *headerWord = *headerSlot;
            const uint64_t gap = static_cast<uint64_t>(
                reinterpret_cast<uintptr_t>(data) - 8 -
                reinterpret_cast<uintptr_t>(headerWord));
            if (gap > 0x1F) _invalid_parameter_noinfo_noreturn();
            thunk_FUN_140e3676c(headerWord);
        }
        else {
            thunk_FUN_140e3676c(data);
        }
    }
}

/* ext: idiom "release old + store new" (d2520 ×5) — copy từ
 * PhysicalCracker.cpp:1337-1347 (storeClMemSlot). Ghidra sentinel =
 * &local_88/&local_80/&local_78/&local_70/&local_68 (5 stack slot liên tiếp,
 * stack mirror của holder+0x38..0x58) — heap slot ≠ stack sentinel ⇒ nhánh
 * if chết trong thực tế; giữ verbatim control flow. */
void storeClMemSlot(void **slot, void *sentinel, void *mem)
{
    if (reinterpret_cast<void *>(slot) == sentinel) {
        if (mem != nullptr)
            clReleaseMemObject(mem);
    } else {
        if (*slot != nullptr)
            clReleaseMemObject(*slot);   /* Ghidra: drop arg */
        *slot = mem;
    }
}

/* ext: idiom create+store của d2520 (5 lần — bufferA/Iv/Blob/D/E): mirror
 * createGpuBuffer (PhysicalCracker.cpp:1315-1328) nhưng replace-semantics
 * (storeClMemSlot) + errcode không đọc (Ghidra reuse slot &local_res18/
 * &local_res8 — stack noise; giá trị err không được kiểm tra). */
void createBackupClMem(void *mapData, void *mapKey, int flags, int64_t size,
                      void **slot, void *sentinel)
{
    GpuValue *value = reinterpret_cast<GpuValue *>(
        ::FUN_1403cd1c0(mapData, mapKey));
    void *createErr = nullptr;             /* Ghidra: err slot &local_res18 */
    void *mem = clCreateBuffer(value->context, flags, size, nullptr,
                               &createErr);
    storeClMemSlot(slot, sentinel, mem);
}

/* ext: pair {data, size} cho FUN_1403d19c0 (d3070 — Ghidra render pair slot
 * là 2 word liên tiếp trên stack: local_50/local_48 (key), local_40/
 * local_38 (blob), local_60/local_58 (IV)). Mirror PhysicalCracker.cpp:143-146. */
struct StrSizePair {
    void    *data;      /* +0x00 */
    uint64_t size;      /* +0x08 */
};

/* Ghidra (dtor d1f90; cùng idiom PhysicalCracker.cpp:279-289
 * releaseMapDataRef): nhả map d-pointer @+0x20:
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

/* [VA: 0x1403d1f50 | MOBILeditForensic.exe.c:619832 | FUN_1403d1f50] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidBackupCracker::androidBackupCrackerDeletingDtor
 *                (scalar deleting dtor; vft [1] INFERRED — tail delete-if-flag
 *                khớp PhysicalCracker.h precedent [1] +0x08; slot UNKNOWN)
 * Original unit: AndroidBackupCracker.cpp (dtor thunk không có logger)
 * Ghidra: FUN_1403d1c30(param_1);                 — ext: complete dtor body
 *                                                    (definition KHÔNG carve
 *                                                    trong tập src)
 *         if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1);  — operator delete
 *         return param_1;
 * ============================================================================ */
void CAndroidBackupCracker::androidBackupCrackerDeletingDtor(uint32_t flags)
{
    FUN_1403d1c30(this);                     /* ext: complete dtor body */

    /* Ghidra 16-18: if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1) */
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(this);           /* ext: operator delete */
}

/* [VA: 0x1403d1f90 | MOBILeditForensic.exe.c:619844 | FUN_1403d1f90] */
/* ============================================================================
 * Reconstructed: qunlocking::CGpuPasswordCracker::gpuPasswordCrackerDeletingDtor
 *                (scalar deleting dtor — d1f90; cpassword_cracker.h label vft
 *                [0], tail delete-if-flag theo PhysicalCracker.h vft [1]
 *                precedent — slot index UNKNOWN)
 * Original unit: AndroidBackupCracker.cpp (dtor thunk không có logger)
 * Ghidra thân hàm:
 *   piVar2 = (int *)param_1[4] (= m_gpuCtxMapData @+0x20);
 *   if (*piVar2 != 0) { if (*piVar2 == -1) → skip free;
 *       LOCK(); old = *piVar2; *piVar2 = old-1; UNLOCK();
 *       if (old != 1) → skip free; }
 *   FUN_1403d20c0(param_1[4]);               — freeGpuContextMap
 *   *param_1 = qunlocking::CPasswordCracker::vftable;   — base dtor tail
 *   if ((param_2 & 1) != 0) thunk_FUN_140e3676c(param_1); return param_1;
 * ============================================================================ */
void CGpuPasswordCracker::gpuPasswordCrackerDeletingDtor(uint32_t flags)
{
    const void **vftSlot = reinterpret_cast<const void **>(this);   /* +0x00 */

    /* Ghidra 29-38: release map d-pointer @+0x20 — releaseMapDataRef idiom
     * (ref@map+0x00; -1 = shared-null → skip free; atomicDec old==1 →
     * FUN_1403d20c0 = freeGpuContextMap). */
    releaseMapDataRef(m_gpuCtxMapData);

    /* Ghidra 40: base dtor tail — vft reset. */
    *vftSlot = CPasswordCracker_vftable;

    /* Ghidra 41-43. */
    if ((flags & 1) != 0)
        thunk_FUN_140e3676c(this);           /* ext: operator delete */
}

/* [VA: 0x1403d2000 | MOBILeditForensic.exe.c:619870 | FUN_1403d2000] */
/* ============================================================================
 * Reconstructed: slot2DeletingDtorThunk — INFERRED: deleting-dtor thunk gọi
 *                vft slot [2] (+0x10) với flag 1; owner block UNKNOWN
 *                (cùng idiom d70d0 ở Miui unit + d8c30 ở PhysicalCracker.cpp;
 *                helper callVftSlot2WithFlag — cpassword_cracker.h).
 * Original unit: AndroidBackupCracker.cpp (thunk không có logger)
 * Ghidra: if (param_1 != (longlong *)0x0)
 *         (**(code **)(*param_1 + 0x10))(param_1, 1); return;
 * ============================================================================ */
void slot2DeletingDtorThunk(void *block)
{
    // WARNING: Could not recover jumptable at 0x0001403d200d. Too many branches
    // WARNING: Treating indirect jump as call
    callVftSlot2WithFlag(block);      /* ext helper — cpassword_cracker.h */
}

/* [VA: 0x1403d2020 | MOBILeditForensic.exe.c:619884 | FUN_1403d2020] */
/* ============================================================================
 * Reconstructed: releaseBackupGpuContextResources — INFERRED: destroy object
 *                của control block 0x60 (std::_Ref_count_obj2<> cấp phát bởi
 *                d2520): 9 slot cl_mem @block+0x18..+0x58 (descending) +
 *                cl_command_queue @block+0x10. param_1 = control block
 *                (object CAndroidBackupGpuCtx tại +0x10) — offsets BLOCK-
 *                relative (khác d8c50 releaseGpuContextResources object-
 *                relative ở PhysicalCracker.cpp).
 * Original unit: AndroidBackupCracker.cpp (cleanup helper — không có logger)
 * Ghidra: 9× `if (*(longlong *)(param_1 + off) != 0) clReleaseMemObject()`
 *   (off = 0x58,0x50,0x48,0x40,0x38,0x30,0x28,0x20,0x18 giảm dần) rồi
 *   `if (*(longlong *)(param_1 + 0x10) != 0) clReleaseCommandQueue(); return;`.
 *   Ghidra drop tham số các lời call clRelease* — tái tạo theo slot tương
 *   ứng (precedent d8c50).
 * ============================================================================ */
void releaseBackupGpuContextResources(void *ctrlBlock)
{
    /* param_1 = control block; object tại block+0x10 (holder = plVar14 + 2
     * trong d2520). */
    CAndroidBackupGpuCtx *ctx = reinterpret_cast<CAndroidBackupGpuCtx *>(
        reinterpret_cast<char *>(ctrlBlock) + 0x10);

    if (ctx->bufferE != nullptr)        /* block+0x58 */
        clReleaseMemObject(ctx->bufferE);
    if (ctx->bufferD != nullptr)        /* block+0x50 */
        clReleaseMemObject(ctx->bufferD);
    if (ctx->bufferBlob != nullptr)     /* block+0x48 */
        clReleaseMemObject(ctx->bufferBlob);
    if (ctx->bufferIv != nullptr)       /* block+0x40 */
        clReleaseMemObject(ctx->bufferIv);
    if (ctx->bufferA != nullptr)        /* block+0x38 */
        clReleaseMemObject(ctx->bufferA);
    if (ctx->derivedMem[3] != nullptr)  /* block+0x30 — UNKNOWN writer */
        clReleaseMemObject(ctx->derivedMem[3]);
    if (ctx->derivedMem[2] != nullptr)  /* block+0x28 — UNKNOWN writer */
        clReleaseMemObject(ctx->derivedMem[2]);
    if (ctx->derivedMem[1] != nullptr)  /* block+0x20 — UNKNOWN writer */
        clReleaseMemObject(ctx->derivedMem[1]);
    if (ctx->derivedMem[0] != nullptr)  /* block+0x18 — UNKNOWN writer */
        clReleaseMemObject(ctx->derivedMem[0]);
    if (ctx->commandQueue != nullptr)   /* block+0x10 — UNKNOWN writer */
        clReleaseCommandQueue(ctx->commandQueue);
}

/* [VA: 0x1403d20c0 | MOBILeditForensic.exe.c:619923 | FUN_1403d20c0] */
/* ============================================================================
 * Reconstructed: qunlocking::freeGpuContextMap — free GPU context map backing
 *                store. Name chốt bởi cpassword_cracker.h:192 (decl) +
 *                PhysicalCracker.cpp:62-65 (ext decl FUN_1403d20c0 + gọi
 *                trong release idiom d8aa0/d8b70/d1f90/d6fc0). Alias shim
 *                file-scope FUN_1403d20c0 forward sang đây (xem cuối tệp).
 * Original unit: AndroidBackupCracker.cpp (map free helper — không có logger)
 * Ghidra thân hàm:
 *   lVar1 = *(longlong *)(param_1 + 0x10);          — root node
 *   if (lVar1 != 0) {
 *       FUN_1403cd100((longlong *)(lVar1 + 0x20));   — value dtor (ext)
 *       if (*(lVar1 + 8) != 0) FUN_14039bba0(*(lVar1 + 8));    — left child
 *       if (*(lVar1 + 0x10) != 0) FUN_14039bba0(*(lVar1 + 0x10)); — right child
 *       QMapDataBase::freeTree(param_1, root, 8);
 *   }
 *   QMapDataBase::freeData(param_1);                — chạy cả khi root = 0
 * ============================================================================ */
void freeGpuContextMap(QMapDataBase *mapData)
{
    /* Ghidra 104: lVar1 = *(longlong *)(param_1 + 0x10) — root node tại
     * mapData+0x10 (opaque struct → arithmetic BYTE, precedent
     * AndroidDecrypt.cpp:1911/1930). */
    longlong *root = reinterpret_cast<longlong *>(
        *reinterpret_cast<undefined8 *>(
            reinterpret_cast<char *>(mapData) + 0x10));
    if (root != nullptr) {
        /* Ghidra 106: FUN_1403cd100(root+0x20) — destroy value của root node
         * (ext — definition KHÔNG carve trong src, chỉ call-site). */
        FUN_1403cd100(reinterpret_cast<void *>(
            reinterpret_cast<char *>(root) + 0x20));

        /* Ghidra 107-112: left (+0x08) / right (+0x10) child — FUN_14039bba0
         * (ext — definition không carve; INFERRED recursive node-chain dtor). */
        void *left = *reinterpret_cast<void **>(
            reinterpret_cast<char *>(root) + 0x08);
        if (left != nullptr)
            FUN_14039bba0(left);
        void *right = *reinterpret_cast<void **>(
            reinterpret_cast<char *>(root) + 0x10);
        if (right != nullptr)
            FUN_14039bba0(right);

        /* Ghidra 113: QMapDataBase::freeTree(param_1, *(QMapNodeBase**)(
         * param_1 + 0x10), 8) — node size 8 (ext name theo precedent
         * AndroidDecrypt.cpp:2808). */
        QMapDataBase_freeTree(mapData,
                              reinterpret_cast<QMapNodeBase *>(root), 8);
    }

    /* Ghidra 115-117: WARNING: Could not recover jumptable at
     * 0x0001403d211b. Too many branches — QMapDataBase::freeData(param_1)
     * (indirect tail-call; ext name theo precedent AndroidDecrypt.cpp:2810). */
    QMapDataBase_freeData(mapData);
}

/* [VA: 0x1403d2130 | MOBILeditForensic.exe.c:619947 | FUN_1403d2130] */
/* ============================================================================
 * Reconstructed: buildBackupShaderSourceList — dựng QList 5 QString tên file
 *                OpenCL kernel: "utils.cl", "sha.cl", "aes.cl", "pbkdf2.cl",
 *                "androidBackup.cl" (literal verbatim). INFERRED: danh sách
 *                source cho clCreateProgramWithSource — mirror
 *                buildKernelSourceList (PhysicalCracker.cpp:594-632).
 * Original unit: AndroidBackupCracker.cpp (không có logger)
 * Ghidra: FUN_1403d2130(undefined8 param_1, QListData *param_2) — param_1
 *   không được đọc (sret/register noise — precedent buildKernelSourceList).
 *   Thân hàm: 5× QString::fromAscii_helper vào 5 slot stack liên tiếp
 *   (local_30..local_10, stride 8); out dptr = shared_null_exref; capacity
 *   check trên sentinel → QListData::realloc(out,5) hoặc FUN_1401108f0(out,5);
 *   do/while FUN_14010cec0 append từng slot tới sentinel stack;
 *   _eh_vector_destructor_iterator_(5 QString, ~QString_exref).
 * ============================================================================ */
QListData *buildBackupShaderSourceList(QListData *outList)
{
    /* 5 kernel source files — literal verbatim (size = độ dài ASCII). */
    QTypedArrayData *files[5] = {
        QString_fromAscii_helper("utils.cl", 8),
        QString_fromAscii_helper("sha.cl", 6),
        QString_fromAscii_helper("aes.cl", 6),
        QString_fromAscii_helper("pbkdf2.cl", 9),
        QString_fromAscii_helper("androidBackup.cl", 0x10),
    };

    /* Ghidra 138-147: pcVar1 = shared_null_exref; *(code**)param_2 =
     * shared_null_exref; rồi capacity-check đọc trường của sentinel:
     *   if (*(int*)(pcVar1+4) < 5) { if (*(uint*)pcVar1 < 2)
     *       QListData::realloc(param_2,5); else FUN_1401108f0(param_2,5); }
     * UNKNOWN: semantics trường ref/alloc của QListData sentinel — giữ nguyên
     * cả hai nhánh + điều kiện như Ghidra (precedent buildKernelSourceList). */
    void *const sentinel = shared_null_exref;
    *reinterpret_cast<void **>(outList) = sentinel;
    if (*reinterpret_cast<int *>(reinterpret_cast<char *>(sentinel) + 4) < 5) {
        if (*reinterpret_cast<uint32_t *>(sentinel) < 2) {
            QListData_realloc(outList, 5);     /* Ghidra: QListData::realloc */
        }
        else {
            FUN_1401108f0(outList, 5);         /* ext: QList grow nhánh else */
        }
    }

    /* Ghidra 148-152: pQVar2 = (QString *)&local_30; do {
     * FUN_14010cec0(param_2,pQVar2); pQVar2 += 8; } while (pQVar2 !=
     * &stack0xfffffffffffffff8); — lặp đúng 5 lần trên 5 slot QString liên
     * tiếp ⇒ fold thành vòng for. */
    for (int i = 0; i < 5; ++i)
        FUN_14010cec0(outList, &files[i]);

    /* Ghidra 153: _eh_vector_destructor_iterator_(&local_30, 8, 5,
     * ~QString_exref) — destroy 5 QString tạm. */
    _eh_vector_destructor_iterator_(files, 8, 5, QString_destructor_exref);
    return outList;
}

/* [VA: 0x1403d2240 | MOBILeditForensic.exe.c:619984 | FUN_1403d2240] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidBackupCracker::computeGpuUploadSize —
 *                3*blobSize + saltSpanSize + passwordSpanSize + 0x94.
 *                INFERRED: tên + tổng ước lượng GPU upload size (buffer E
 *                riêng = repeatCount*blobSize*3 trong d2520; hằng +0x94
 *                unexplained — header android_backup_cracker.h).
 * Original unit: AndroidBackupCracker.cpp (không có logger)
 * Ghidra verbatim grouping: `(((blobSize*3 + saltEnd) + passEnd) - saltBegin)
 *   - passBegin + 0x94` — giữ nguyên thứ tự phép (mỗi offset đọc con trỏ/
 *   size làm integer).
 * ============================================================================ */
int64_t CAndroidBackupCracker::computeGpuUploadSize() const
{
    /* Ghidra 161-163: các offset +0x38/+0x40/+0x50/+0x58 = span begin/end,
     * +0x90 = m_blob.size — đọc raw làm longlong. */
    const int64_t passwordSpanBegin =
        reinterpret_cast<int64_t>(m_passwordSpanBegin);
    const int64_t passwordSpanEnd =
        reinterpret_cast<int64_t>(m_passwordSpanEnd);
    const int64_t saltSpanBegin =
        reinterpret_cast<int64_t>(m_saltSpanBegin);
    const int64_t saltSpanEnd =
        reinterpret_cast<int64_t>(m_saltSpanEnd);
    const int64_t blobSize = static_cast<int64_t>(m_blob.size);

    /* Ghidra 161-163 verbatim: (((*+0x90 * 3 + *+0x58) + *+0x40) - *+0x50)
     * - *+0x38 + 0x94. */
    return (((blobSize * 3 + saltSpanEnd) + passwordSpanEnd) -
            saltSpanBegin) - passwordSpanBegin + 0x94;
}

/* [VA: 0x1403d2270 | MOBILeditForensic.exe.c:619994 | FUN_1403d2270] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidBackupCracker::prepareFromBackup — mở
 *                backup source (ext FUN_14016fb00/m_backupReader @+0x28),
 *                parse metadata (ext FUN_140c8bb50 → meta struct), copy 3
 *                span pair (password/salt/IV) vào members, dựng MsvcStdString
 *                blob từ meta[9..10], move-assign vào m_blob, đọc iterations
 *                từ meta[0xc]. Trả 1 khi iterations > 0 && blob non-empty &&
 *                cả 3 span khác rỗng; 0 ngược lại. INFERRED: tên.
 * Original unit: AndroidBackupCracker.cpp (không có logger)
 * Ghidra thân hàm (meta = local_res8, ulonglong* — 13+ word):
 *   meta[0]/[1]   → +0x38/+0x40 (password span)   — FUN_1400e1e10 copy pair
 *   meta[3]/[4]    → +0x50/+0x58 (salt span)
 *   meta[6]/[7]    → +0x68/+0x70 (IV span)
 *   blob span [meta[9], meta[10]) → string build (SSO < 0x10: cap 0xF; else
 *   cap = size|0xF min 0x16, alloc(cap+1) hoặc big-path alloc(cap+0x28) +
 *   căn (raw+0x27)&~0x1F, raw tại data-8) → move-assign m_blob (+0x80);
 *   meta[0xc] → m_iterations (+0xA0).
 *   Return: iterations>0 && blobSize≠0 && saltBegin≠saltEnd &&
 *           ivBegin≠ivEnd && passBegin≠passEnd → 1 else 0.
 *   Tail: FUN_1403d1df0(meta) + operator delete(meta).
 * ============================================================================ */
uint64_t CAndroidBackupCracker::prepareFromBackup(uint64_t a2, uint64_t a3,
                                                 uint64_t a4)
{
    /* Ghidra 186: lVar3 = FUN_14016fb00(param_1 + 0x28 = m_backupReader,
     * param_2, param_3, param_4) — handle backup source (ext). */
    void *handle = FUN_14016fb00(m_backupReader, a2, a3, a4);

    /* Ghidra 187-188: FUN_140c8bb50(handle, &local_res8) — parse metadata
     * struct (ext). */
    uint64_t *meta = nullptr;                       /* Ghidra: local_res8 */
    FUN_140c8bb50(handle, reinterpret_cast<void **>(&meta));

    if (meta == nullptr)                            /* Ghidra 189 */
        return 0;                                   /* Ghidra 289-295: uVar10 = 0 */

    /* Ghidra 190-192: FUN_1400e1e10 copy 3 span pair (ext — copy 2-word
     * {begin, end}). */
    FUN_1400e1e10(m_passwordSpanBegin, meta);       /* +0x38 ← meta[0]/[1] */
    FUN_1400e1e10(m_saltSpanBegin, meta + 3);       /* +0x50 ← meta[3]/[4] */
    FUN_1400e1e10(m_ivSpanBegin, meta + 6);         /* +0x68 ← meta[6]/[7] */

    /* Ghidra 194-195: blob span [meta[9], meta[10]). */
    const char *blobBegin = reinterpret_cast<const char *>(meta[9]);
    const uint64_t blobSize =
        meta[10] - reinterpret_cast<uint64_t>(blobBegin);

    /* Ghidra 196-197: stack MsvcStdString local_48/uStack_40/local_38/
     * uStack_30 — SSO empty init (data=0, +8 word=0, size=0, cap=0xF). */
    MsvcStdString blobStr;
    memset(blobStr.u.inline_buf, 0, sizeof(blobStr.u.inline_buf));
    blobStr.size = 0;
    blobStr.capacity = 0xF;

    /* Ghidra 198-201: size guard — 0x7fffffffffffffff < size →
     * FUN_1400e7ad0() (ext: _invalid_parameter guard; "Subroutine does not
     * return"). */
    if (0x7FFFFFFFFFFFFFFFULL < blobSize)
        FUN_1400e7ad0();

    char *blobData;
    uint64_t blobCap;
    if (blobSize < 0x10) {
        /* Ghidra 202-208: SSO path — memcpy inline + NUL, cap = 0xF. */
        blobData = blobStr.u.inline_buf;
        blobStr.size = blobSize;
        blobStr.capacity = 0xF;
        memcpy(blobData, blobBegin, blobSize);
        blobData[blobSize] = '\0';
        blobCap = 0xF;
    } else {
        /* Ghidra 209-246: heap path — cap = size|0xF (min 0x16),
         * alloc(cap+1) hoặc big-path alloc(cap+0x28) + căn
         * (raw+0x27)&~0x1F, raw tại data-8 — mirror allocateAlignedBlobBlock
         * (AndroidDecrypt.cpp:303-321). */
        uint64_t cap = blobSize | 0xF;
        uint64_t allocSize;
        if (cap >= 0x8000000000000000ULL) {
            /* Ghidra 231-234: puVar4 = &DAT_8000000000000027 — Ghidra
             * symbolize immediate 0x8000000000000027 (2^63|0x27, overflow
             * guard size); cap = 2^63-1; rơi vào big-path alloc. */
            allocSize = 0x8000000000000027ULL;
            cap = 0x7FFFFFFFFFFFFFFFULL;
            goto bigAllocPath;
        }
        if (cap < 0x16)
            cap = 0x16;                            /* Ghidra 212-214 */
        allocSize = cap + 1;                      /* Ghidra 215: puVar1 */
        if (allocSize == 0) {
            blobData = nullptr;                   /* Ghidra 216-218 — dead:
                                                   * cap ≥ 0x16 ⇒ ≠ 0 */
            goto storeBuilt;
        }
        if (0xFFF < allocSize) {
            /* Ghidra 220-227: big path — alloc(cap+0x28), overflow guard
             * FUN_1400eab20 (ext: _Xlength_error, noreturn). */
            const uint64_t bigSize = cap + 0x28;   /* Ghidra: puVar4 */
            if (bigSize <= cap + 1)                /* Ghidra: puVar4 <= puVar1 */
                FUN_1400eab20();
            allocSize = bigSize;
            goto bigAllocPath;
        }
        blobData = static_cast<char *>(            /* Ghidra 228 */
            FUN_140e361a4(static_cast<size_t>(allocSize)));
        goto storeBuilt;
    bigAllocPath:
        /* Ghidra LAB_1403d235c (234-239): alloc + căn chỉnh 0x20, raw header
         * tại data-8; alloc == 0 → LAB_1403d2484 (_invalid_parameter). */
        {
            char *raw = static_cast<char *>(
                FUN_140e361a4(static_cast<size_t>(allocSize)));
            if (raw == nullptr)
                _invalid_parameter_noinfo_noreturn();   /* Ghidra LAB_1403d2484 */
            blobData = reinterpret_cast<char *>(
                (reinterpret_cast<uintptr_t>(raw) + 0x27) &
                ~static_cast<uintptr_t>(0x1F));
            *reinterpret_cast<void **>(blobData - 8) = raw;
        }
    storeBuilt:
        /* Ghidra 240-245: data/size/capacity + memcpy + NUL. */
        blobStr.u.heap_ptr = blobData;
        blobStr.size = blobSize;
        blobStr.capacity = cap;
        memcpy(blobData, blobBegin, blobSize);
        blobData[blobSize] = '\0';
        blobCap = cap;
    }

    /* Ghidra 247-278: move-assign vào m_blob (+0x80) — mirror
     * AndroidDecryptTrustlet.cpp:180-199: free heap cũ khi cap > 0xF (guard
     * 0xfff<cap+1 && 0x1F<(data-8-raw)); copy 4 word; nguồn → {data &=
     * ~0xFF, cap = 0xF}; nhánh free cuối dead. */
    MsvcStdString *out = &m_blob;
    if (out != &blobStr) {
        if (out->capacity > 0xF)                  /* Ghidra 249-257 */
            freeMsvcStringHeapBlock(out);
        out->size = 0;                            /* Ghidra 258 — redundant
                                                   * (ghi đè tại 262) */
        out->capacity = 0xF;                       /* Ghidra 259 — redundant
                                                   * (ghi đè tại 263) */
        out->u.heap_ptr = blobData;                /* Ghidra 260: *ppvVar2 */
        memset(out->u.inline_buf, 0, 8);           /* Ghidra 261: +0x08 word =
                                                   * uStack_40 = 0 */
        out->size = blobStr.size;                  /* Ghidra 262 */
        out->capacity = blobStr.capacity;          /* Ghidra 263 */
        blobStr.capacity = 0xF;                    /* Ghidra 264: uVar9 = 0xf */
        blobStr.u.heap_ptr = reinterpret_cast<char *>(
            reinterpret_cast<uintptr_t>(blobStr.u.heap_ptr) &
            ~static_cast<uintptr_t>(0xFF));        /* Ghidra 265: data &= ~0xff */
    }
    if (blobStr.capacity > 0xF)                    /* Ghidra 267-278 — dead
                                                   * sau move (cap == 0xF) */
        freeMsvcStringHeapBlock(&blobStr);
    (void)blobCap;                                /* Ghidra 242: uStack_30 —
                                                   * chỉ dùng trong move-assign */

    /* Ghidra 279-280: m_iterations = (int)meta[0xc]. */
    m_iterations = static_cast<int32_t>(meta[0xC]);

    /* Ghidra 281-287: return condition verbatim — iterations > 0 &&
     * blobSize ≠ 0 && cả 3 span khác rỗng → 1; else 0 (289). */
    const uint64_t result =
        ((static_cast<int32_t>(meta[0xC]) > 0) &&
         (m_blob.size != 0) &&
         (m_saltSpanBegin != m_saltSpanEnd) &&
         (m_ivSpanBegin != m_ivSpanEnd) &&
         (m_passwordSpanBegin != m_passwordSpanEnd)) ? 1 : 0;

    /* Ghidra LAB_1403d24d2 (291-294): destroy + free meta (ext
     * FUN_1403d1df0 — definition không carve). */
    FUN_1403d1df0(meta);
    thunk_FUN_140e3676c(meta);
    return result;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CAndroidBackupCracker::setupGpuBuffers (VA: 0x1403d2520)
 * Original Unit : AndroidBackupCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:620127
 * REA Evidence  : ev_38ee69143f7c6e8524b8869cf83cbf80aafc9d1dd990f68c297088412ea07a44
 * Role          : ADB .ab backup PBKDF2 dual-salt pad precomputation & androidBackup.cl OpenCL buffer setup
 * Reconstructed: setupGpuBuffers — cấp phát control block 0x60 make_shared-
 *                style (std::_Ref_count_obj2<>) chứa GPU holder
 *                {commandQueue, derivedMem[4], bufferA/Iv/Blob/D/E}, store
 *                {obj, ctrl} vào map value (cd1c0 lookup-or-insert, release
 *                ctrl cũ), gate FUN_1403d08d0; nếu IV span == 0x10: derive
 *                pass/salt bytes (2× FUN_1403cede0, algoId = repeat count),
 *                5× clCreateBuffer + storeClMemSlot, 9× clSetKernelArg (slot
 *                4..0xc) + 4× clEnqueueWriteBuffer (lỗi → "openCL fail: "
 *                << err → result 0); ngược lại "Invalid iv size: " << size.
 *                Trả 1 khi setup thành công, 0 ngược lại. INFERRED: tên + chữ
 *                ký (param_1 = this, param_2 = deviceIndex làm map key).
 * Evidence:      structs.h §7 CAndroidBackupCracker_setupGpuBuffers =
 *                FUN_1403d2520; QMessageLogger units 106/116..124/126..129
 *                (QtMsgType 2); mirror CPhysicalCracker::setupGpuBuffersAndArgs
 *                (d9e00 — PhysicalCracker.cpp:1363-2117).
 * ========================================================================== */
uint64_t CAndroidBackupCracker::setupGpuBuffers(int deviceIndex)
{
    /* Ghidra 336-337: plVar14 = 0; local_res10[0] = param_2 — map key. */
    longlong *ctrl = nullptr;                 /* Ghidra: plVar14 */
    int mapKey[2];
    mapKey[0] = deviceIndex;
    /* Ghidra: local_res10[1] không init — UNKNOWN (key struct 8 byte;
     * FUN_1403cd1c0 nhận con trỏ key). */

    /* Ghidra 338-366: make_shared-style — FUN_140e361a4(0x60):
     *   +0x00 vftable = std::_Ref_count_obj2<>::vftable (344)
     *   +0x08 _Uses = 1 (342), +0x0C _Weak = 1 (343)
     *   +0x10.. stored object (CAndroidBackupGpuCtx, 0x50 byte) zeroed
     *   (345-364 — Ghidra render lặp indices 2..0xb HAI lần; một bản là
     *   artifact, mirror d9e00 PhysicalCracker.cpp:1399-1417). */
    ctrl = reinterpret_cast<longlong *>(FUN_140e361a4(0x60));
    if (ctrl != nullptr) {
        ctrl[0] = 0;                           /* Ghidra 340 */
        ctrl[1] = 0;                           /* Ghidra 341 */
        *reinterpret_cast<int32_t *>(ctrl + 1) = 1;
                                                 /* Ghidra 342: _Uses = 1 */
        *reinterpret_cast<int32_t *>(
            reinterpret_cast<char *>(ctrl) + 0x0C) = 1;
                                                 /* Ghidra 343: _Weak = 1 */
        ctrl[0] = reinterpret_cast<longlong>(std__Ref_count_obj2_vftable);
                                                 /* Ghidra 344 */
        memset(reinterpret_cast<char *>(ctrl) + 0x10, 0, 0x50);
                                                 /* Ghidra 345-364: zero
                                                  * stored object (×2 — artifact) */
    }

    /* Ghidra 365-369: plVar14 = local_res8 (block); plVar1 = plVar14 + 2 =
     * ctrl+0x10 (stored object — tính cả khi ctrl = 0 ⇒ 0x10, noise);
     * local_60/local_58 = {plVar1, plVar14} — dead stores (mirror d9e00
     * PhysicalCracker.cpp:1420-1424). */
    CAndroidBackupGpuCtx *ctx = reinterpret_cast<CAndroidBackupGpuCtx *>(
        reinterpret_cast<char *>(ctrl) + 0x10);

    /* Ghidra 370: lookup-or-insert map value theo key {deviceIndex, ?}. */
    GpuValue *value = reinterpret_cast<GpuValue *>(
        ::FUN_1403cd1c0(m_gpuCtxMapData, mapKey));

    /* Ghidra 371-375: LOCK/UNLOCK ++_Uses(ctrl) — shared_ptr copy ref. */
    if (ctrl != nullptr)
        atomicIncUses(ctrl);

    /* Ghidra 376-396: value->obj = ctx (plVar1); value->ctrl = ctrl
     * (plVar14); release control block cũ — _Uses-- (old==1 → ctrl vft[0]
     * destroy object; _Weak-- (old==1 → vft[1] dispose block)) =
     * releaseSharedRef. */
    value->obj = ctx;
    void *oldCtrl = value->ctrl;
    value->ctrl = ctrl;
    releaseSharedRef(oldCtrl);

    /* Ghidra 397-401: gate — uVar7 = FUN_1403d08d0(this, deviceIndex);
     * (char)uVar7 == 0 → result = 0, nhảy thẳng tail LAB_1403d2f84 (~QByteArray
     * chưa construct — derivedPass/derivedSalt nằm trong scope dưới). */
    undefined8 result = 0;                     /* Ghidra: uVar7 */
    if (FUN_1403d08d0(reinterpret_cast<longlong *>(this), deviceIndex)) {
        /* Ghidra 402-404: re-lookup value; repeat = dword value+0x10
         * (CONCAT44 idiom: local_res8 = CONCAT44(local_res8._4_4_, uVar3) —
         * upper 4 byte noise, lower = repeat; Ghidra 477 giải nén
         * (int)local_res8 = repeat làm multiplier bufferE). */
        GpuValue *value2 = reinterpret_cast<GpuValue *>(
            ::FUN_1403cd1c0(m_gpuCtxMapData, mapKey));
        const uint32_t repeatCount = static_cast<uint32_t>(value2->repeat);

        /* Ghidra 405-410: QByteArray tạm từ password span (local_res18 — sret)
         * + FUN_1403cede0(self, out=&local_98, data, algoId=repeat) derive
         * password bytes → local_98. */
        QByteArray derivedPass;                /* Ghidra: local_98 — sret output */
        {
            QByteArray passSpanBytes(
                m_passwordSpanBegin,
                static_cast<int>(m_passwordSpanEnd - m_passwordSpanBegin));
                                                 /* Ghidra 405-408: local_res18;
                                                   * size = *(int*)(param_1+0x40) -
                                                   * *(int*)(param_1+0x38) */
            FUN_1403cede0(this, &derivedPass, &passSpanBytes, repeatCount);
                                                 /* Ghidra 409 */
        }                                       /* Ghidra 410:
                                                 * ~QByteArray(local_res18) — RAII */

        /* Ghidra 411-416: QByteArray tạm từ salt span (local_90) +
         * FUN_1403cede0 derive salt bytes → local_res20. */
        QByteArray derivedSalt;                /* Ghidra: local_res20 — sret output */
        {
            QByteArray saltSpanBytes(
                m_saltSpanBegin,
                static_cast<int>(m_saltSpanEnd - m_saltSpanBegin));
                                                 /* Ghidra 411-414: local_90 */
            FUN_1403cede0(this, &derivedSalt, &saltSpanBytes, repeatCount);
                                                 /* Ghidra 415 */
        }                                       /* Ghidra 416:
                                                 * ~QByteArray(local_90) — RAII */

        /* Ghidra 417: IV span size == 0x10? (m_ivSpanEnd - m_ivSpanBegin). */
        const int64_t ivSpanSize =
            reinterpret_cast<int64_t>(m_ivSpanEnd) -
            reinterpret_cast<int64_t>(m_ivSpanBegin);
        if (ivSpanSize == 0x10) {
            /* Ghidra 419-491: 5× clCreateBuffer + storeClMemSlot — mỗi buffer
             * một lần FUN_1403cd1c0 re-lookup (gộp trong createBackupClMem);
             * err slot = &local_res18 (A/Iv/Blob/D) / &local_res8 (E) — stack
             * noise, errcode không đọc. Sentinel = 5 stack slot liên tiếp
             * &local_88/&local_80/&local_78/&local_70/&local_68 (Ghidra) —
             * heap slot ≠ stack sentinel ⇒ nhánh if chết; giữ verbatim
             * (mirror PhysicalCracker.cpp:1330-1336). */
            longlong deadSentinel[5];
            createBackupClMem(m_gpuCtxMapData, mapKey, 1,
                             static_cast<int64_t>(derivedPass.size()),
                             &ctx->bufferA, &deadSentinel[0]);
                                                 /* Ghidra 419-432: bufferA —
                                                  * RD_ONLY, size = derivedPass.size
                                                  * (*(int*)(local_98+4)) */
            createBackupClMem(m_gpuCtxMapData, mapKey, 4, 0x10,
                             &ctx->bufferIv, &deadSentinel[1]);
                                                 /* Ghidra 433-446: bufferIv —
                                                  * RD_WRITE, size 0x10 */
            createBackupClMem(m_gpuCtxMapData, mapKey, 4,
                             static_cast<int64_t>(m_blob.size),
                             &ctx->bufferBlob, &deadSentinel[2]);
                                                 /* Ghidra 447-461: bufferBlob —
                                                  * RD_WRITE, size = m_blob.size
                                                  * (+0x90) */
            createBackupClMem(m_gpuCtxMapData, mapKey, 1,
                             static_cast<int64_t>(derivedSalt.size()),
                             &ctx->bufferD, &deadSentinel[3]);
                                                 /* Ghidra 462-476: bufferD —
                                                  * RD_ONLY, size =
                                                  * derivedSalt.size
                                                  * (*(int*)(local_res20+4)) */
            createBackupClMem(m_gpuCtxMapData, mapKey, 1,
                             static_cast<int64_t>(repeatCount) *
                             static_cast<int64_t>(m_blob.size) * 3,
                             &ctx->bufferE, &deadSentinel[4]);
                                                 /* Ghidra 477-491: bufferE —
                                                  * RD_ONLY, size = repeat ×
                                                  * blobSize × 3 (lVar11*lVar6*3) */

            /* Ghidra 492-596: 9× clSetKernelArg (slot 4..0xc) + Ghidra
             * 597-645: 4× clEnqueueWriteBuffer; lỗi → "openCL fail: " << err
             * (unit 116..124 + 126..129) → goto LAB_1403d2f55 (result = 0).
             * Mỗi clSetKernelArg được FUN_1403cd1c0 re-lookup trước — trả cùng
             * value ⇒ fold về value2 (mirror GpuValue layout comment
             * PhysicalCracker.cpp:1257-1259). do/while(0) fold = chuỗi goto
             * (release logger gấp vào qWarning RAII — mirror d9e00
             * PhysicalCracker.cpp:1514-1597). */
            const int32_t argPassSpanSize =
                static_cast<int32_t>(m_passwordSpanEnd - m_passwordSpanBegin);
                                                 /* Ghidra 503-505: pack lower
                                                  * local_res8 = passSpanSize */
            const int32_t argIterations = m_iterations;
                                                 /* Ghidra 516-517: pack lower =
                                                  * *(undefined4*)(param_1+0xa0) */
            const int32_t argBlobSize =
                static_cast<int32_t>(m_blob.size);
                                                 /* Ghidra 550-551: pack lower =
                                                  * *(undefined4*)(param_1+0x90) */
            const int32_t argSaltSpanSize =
                static_cast<int32_t>(m_saltSpanEnd - m_saltSpanBegin);
                                                 /* Ghidra 573-575: pack lower =
                                                  * saltSpanSize */
            int openCLErr = 0;
            do {
                openCLErr = clSetKernelArg(value2->kernel, 4, 8, &ctx->bufferA);
                                                 /* Ghidra 492-493: arg4 =
                                                  * &bufferA (plVar14+7 — slot
                                                  * ptr, size 8) */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:116 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;                        /* Ghidra 501 → LAB_1403d2f55 */
                }
                openCLErr = clSetKernelArg(value2->kernel, 5, 4, &argPassSpanSize);
                                                 /* Ghidra 503-506 */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:117 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                openCLErr = clSetKernelArg(value2->kernel, 6, 4, &argIterations);
                                                 /* Ghidra 516-518 */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:118 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                openCLErr = clSetKernelArg(value2->kernel, 7, 8, &ctx->bufferIv);
                                                 /* Ghidra 528-529: arg7 =
                                                  * &bufferIv (plVar14+8) */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:119 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                openCLErr = clSetKernelArg(value2->kernel, 8, 8, &ctx->bufferBlob);
                                                 /* Ghidra 539-540: arg8 =
                                                  * &bufferBlob (plVar14+9) */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:120 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                openCLErr = clSetKernelArg(value2->kernel, 9, 4, &argBlobSize);
                                                 /* Ghidra 550-552 */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:121 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                openCLErr = clSetKernelArg(value2->kernel, 10, 8, &ctx->bufferD);
                                                 /* Ghidra 562-563: arg10 =
                                                  * plVar4 — vẫn giữ plVar14+10
                                                  * = &bufferD */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:122 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                openCLErr = clSetKernelArg(value2->kernel, 11, 4, &argSaltSpanSize);
                                                 /* Ghidra 573-576 */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:123 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                openCLErr = clSetKernelArg(value2->kernel, 12, 8, &ctx->bufferE);
                                                 /* Ghidra 586-587: arg0xc =
                                                  * &bufferE (plVar14+0xb) */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:124 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                /* Ghidra 597-608: enqueue derivedPass → bufferA (queue =
                 * *plVar1 = ctx->commandQueue — UNKNOWN writer, zeroed khi
                 * alloc; derivedMem[4] cũng vậy). */
                openCLErr = clEnqueueWriteBuffer(
                    ctx->commandQueue, ctx->bufferA, 1, 0,
                    static_cast<size_t>(derivedPass.size()),
                    derivedPass.constData(), 0, nullptr, nullptr);
                                                 /* Ghidra 598-599: size =
                                                  * (longlong)*(int*)(local_98+4),
                                                  * ptr = QByteArray::data(local_98) */
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:126 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                /* Ghidra 609-618: enqueue IV span (0x10 byte tại m_ivSpanBegin)
                 * → bufferIv. */
                openCLErr = clEnqueueWriteBuffer(
                    ctx->commandQueue, ctx->bufferIv, 1, 0, 0x10,
                    m_ivSpanBegin, 0, nullptr, nullptr);
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:127 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                /* Ghidra 619-633: enqueue blob (SSO-resolve m_blob data —
                 * mirror msvcStringData) → bufferBlob. */
                openCLErr = clEnqueueWriteBuffer(
                    ctx->commandQueue, ctx->bufferBlob, 1, 0,
                    static_cast<size_t>(m_blob.size),
                    msvcStringData(&m_blob), 0, nullptr, nullptr);
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:128 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                /* Ghidra 634-645: enqueue derivedSalt → bufferD (*plVar4 =
                 * plVar14+10). */
                openCLErr = clEnqueueWriteBuffer(
                    ctx->commandQueue, ctx->bufferD, 1, 0,
                    static_cast<size_t>(derivedSalt.size()),
                    derivedSalt.constData(), 0, nullptr, nullptr);
                if (openCLErr != 0) {
                    /* QMessageLogger — AndroidBackupCracker.cpp:129 (QtMsgType 2) */
                    qWarning() << "openCL fail: " << openCLErr;
                    break;
                }
                result = 1;                      /* Ghidra 646: uVar7 = 1 */
            } while (false);
        }
        else {
            /* QMessageLogger — AndroidBackupCracker.cpp:106 (QtMsgType 2) */
            qWarning() << "Invalid iv size: " << ivSpanSize;
                                                 /* Ghidra 648-654 */
            /* Ghidra 655-659 LAB_1403d2f55: release logger stream (gấp vào
             * qWarning — RAII) + uVar7 = 0 (result đã 0). */
        }
        /* Ghidra 661-662: ~QByteArray(local_res20), ~QByteArray(local_98) —
         * RAII: scope kết thúc tại đây; các goto lỗi LAB_1403d2f55 cũng rơi
         * xuống đây trước tail. */
    }

    /* Ghidra 663-682 LAB_1403d2f84: release control block — _Uses-- (old==1 →
     * ctrl vft[0] destroy object = releaseBackupGpuContextResources path);
     * _Weak-- (old==1 → vft[1] dispose block) = releaseSharedRef. */
    releaseSharedRef(ctrl);
    return result;
}

/* [VA: 0x1403d3070 | MOBILeditForensic.exe.c:620541 | FUN_1403d3070] */
/* ============================================================================
 * Reconstructed: qunlocking::CAndroidBackupCracker::verifyCandidate — PBKDF2
 *                dual-salt CPU verification of a candidate password.
 *                (1) PBKDF2-HMAC-SHA1(candidateUtf8, passwordSpan,
 *                m_iterations) → derivedKey (heap 0x30, zero 0x21 byte).
 *                (2) ext FUN_1403d19c0 decrypt m_blob (key = derivedKey,
 *                IV = ivSpan) → decrypted; TLV parse: len1@0, len2@len1+1,
 *                payload2 = data+len1+2 (len2 byte), len3 slot =
 *                payload2+len2, payload3 = slot+1.
 *                (3) payload2 → wstring (ext FUN_140366230) → converted
 *                (ext FUN_140312950, UTF-8); PBKDF2-HMAC-SHA1(converted,
 *                saltSpan, m_iterations) → _Buf1 (0x20); match = len3 == 0x20
 *                && memcmp(_Buf1, payload3, 0x20) == 0 → return 0, else 1.
 * Original unit: AndroidBackupCracker.cpp (không có logger)
 * Ghidra: PBKDF2#1 778-786 (pass = QByteArray::data(local_e8) → constData;
 *   salt = passwordSpan; iters = *(param_1+0xA0) — CONCAT44 upper = noise
 *   uVar17); pairs 787-798 (key/blob SSO-resolve qua cap; IV = raw span
 *   pair); decrypt 801; TLV 803-816 (bounds: len1+2, len1+1+len2+2,
 *   len1+1+len2+2+len3 ≤ size); wstring 817-828 (cap SSO 7 — wchar_t);
 *   match 843-845; free+reset tail 846-904 theo thứ tự _Buf1 → converted →
 *   wstring → decrypted → derivedKey → ~QByteArray (905, RAII).
 * INFERRED: tên verifyCandidate (header decl) + chữ ký (QString* candidate).
 *   Các free/reset cuối hàm là Ghidra render destructor inline của local
 *   string (locals chết tại return) — giữ verbatim; reset `data &= ~0xFF`
 *   (904) / `data &= ~0xFFFF` (875) là Ghidra artifact "reset về inline
 *   buffer". Nhánh 821 (pbVar11 == pbVar15) tĩnh chết: len2 ≠ 0 đã check
 *   @813 ⇒ len3Slot = payload2 + len2 ≠ payload2.
 * ========================================================================== */
uint64_t CAndroidBackupCracker::verifyCandidate(QString *candidatePassword)
{
    /* Ghidra 763: uVar17 = (in_stack_fffffffffffffef8 >> 0x20) — upper word
     * của stack slot sret (noise; dùng lại CONCAT44 tại 785). */

    /* Ghidra 764: QString::toUtf8(param_2) → local_e8 (sret). */
    QByteArray candidateUtf8;                     /* Ghidra: local_e8 */
    QString_toUtf8(candidatePassword, &candidateUtf8);

    /* Ghidra 765-768: derivedKey init rỗng — {data = 0, +0x08 word = 0,
     * size = 0, capacity = 0}. */
    MsvcStdString derivedKey;                     /* Ghidra: local_e0/d8/d0/c8 */
    derivedKey.u.heap_ptr = nullptr;               /* Ghidra 765: local_e0 = 0 */
    memset(derivedKey.u.inline_buf + 8, 0, 8);     /* Ghidra 766: uStack_d8 = 0 */
    derivedKey.size = 0;                           /* Ghidra 767: local_d0 = 0 */
    derivedKey.capacity = 0;                      /* Ghidra 768: local_c8 = 0 */

    /* Ghidra 769-777: alloc 0x30 → derivedKey = {heap, size = 0x20,
     * capacity = 0x2f}; zero 0x21 byte (4× qword + 1 byte @+0x20). */
    char *derivedKeyHeap = static_cast<char *>(    /* Ghidra 769: ppppuVar6 */
        FUN_140e361a4(0x30));
    derivedKey.size = 0x20;                       /* Ghidra 770: local_d0 */
    derivedKey.capacity = 0x2F;                    /* Ghidra 771: local_c8 */
    memset(derivedKeyHeap, 0, 0x21);                /* Ghidra 772-776 */
    derivedKey.u.heap_ptr = derivedKeyHeap;        /* Ghidra 777: local_e0 */

    /* Ghidra 778-786: PBKDF2#1 — pass = candidateUtf8, salt = passwordSpan,
     * iters = m_iterations, EVP_sha1, keyLen 0x20 → derivedKey. */
    const void *sha1Md = EVP_sha1();               /* Ghidra 778: uVar7 */
    const int passLen = candidateUtf8.size();      /* Ghidra 783: uVar4 =
                                                     * *(local_e8+4) */
    const int saltLenPass =
        static_cast<int32_t>(m_passwordSpanEnd - m_passwordSpanBegin); /* Ghidra 780-781/785:
                                                     * iVar12 - iVar3 */
    PKCS5_PBKDF2_HMAC(candidateUtf8.constData(), passLen,
                      m_passwordSpanBegin,          /* Ghidra 782: uVar13 */
                      saltLenPass,
                      m_iterations,                 /* Ghidra 779/785: uVar18 =
                                                     * *(param_1+0xA0);
                                                     * CONCAT44(uVar17, uVar18)
                                                     * — upper = noise */
                      sha1Md, 0x20, derivedKeyHeap);

    /* Ghidra 787-798: 3 pair {data, size} cho FUN_1403d19c0 — IV = raw span
     * pair; key/blob SSO-resolve (cap > 0xF ⇒ heap, else inline buffer). */
    StrSizePair ivPair;                           /* Ghidra: local_60/local_58 */
    ivPair.data = m_ivSpanBegin;                  /* Ghidra 787 */
    ivPair.size = reinterpret_cast<uint64_t>(m_ivSpanEnd) -
                  reinterpret_cast<uint64_t>(m_ivSpanBegin);
                                                     /* Ghidra 788 */
    StrSizePair keyPair;                          /* Ghidra: local_50/local_48 */
    keyPair.data = const_cast<char *>(msvcStringData(&derivedKey));
                                                     /* Ghidra 789-792 */
    keyPair.size = derivedKey.size;               /* Ghidra 793: local_48 */
    StrSizePair blobPair;                         /* Ghidra: local_40/local_38 */
    blobPair.data = const_cast<char *>(msvcStringData(&m_blob));
                                                     /* Ghidra 794-797 */
    blobPair.size = m_blob.size;                  /* Ghidra 798 */

    /* Ghidra 799-800: plVar16 = &local_60 (IV pair); uVar13 = 1 — default
     * result (no match). */
    uint64_t result = 1;

    /* Ghidra 801: FUN_1403d19c0(&local_a0, 1, &local_40, &local_50,
     * plVar16, 0) — decrypt m_blob → decrypted (SSO string; callee ghi
     * data/size/cap). */
    MsvcStdString decrypted;                       /* Ghidra: local_a0/98/90/88 */
    FUN_1403d19c0(&decrypted, 1, &blobPair, &keyPair, &ivPair, 0);

    /* Ghidra 802: uVar18 = upper 32 của &local_60 — noise (dùng lại tại 842).
     * Ghidra 803-807: pbVar14/pbVar11 = SSO-resolve decrypted data. */
    const char *decData = msvcStringData(&decrypted);

    /* Ghidra 808-816: TLV parse — len1@0, len2@len1+1, payload2 =
     * data+len1+2, len3 slot = payload2+len2, payload3 = slot+1. */
    const uint8_t len1 = static_cast<uint8_t>(decData[0]);
                                                     /* Ghidra 808: bVar1 */
    if (len1 != 0 && len1 + 2 <= decrypted.size) { /* Ghidra 809 */
        const uint8_t len2 =
            static_cast<uint8_t>(decData[len1 + 1]); /* Ghidra 810: bVar2 */
        const char *payload2 = decData + len1 + 2; /* Ghidra 811: pbVar11 */
        const int tlvOff = len1 + 1 + len2;        /* Ghidra 812: iVar12 */
        if (len2 != 0 && tlvOff + 2 <= decrypted.size) {  /* Ghidra 813 */
            const char *len3Slot = payload2 + len2;  /* Ghidra 814: pbVar15 */
            const uint8_t len3 =
                static_cast<uint8_t>(len3Slot[0]);   /* Ghidra 815: bVar1 */
            if (len3 != 0 &&
                tlvOff + 2 + len3 <= decrypted.size) { /* Ghidra 816 */
                /* Ghidra 817-828: wstring init {0,0,0,0} → FUN_140366230
                 * (payload2, len2) — UTF-8 → std::wstring (SSO cap 7). */
                MsvcStdString wstr;                /* Ghidra: local_c0/b8/b0/a8
                                                     * — UTF-16: capacity đếm
                                                     * wchar_t (SSO 7) */
                wstr.u.heap_ptr = nullptr;           /* Ghidra 817: local_c0 */
                memset(wstr.u.inline_buf + 8, 0, 8);  /* Ghidra 818: uStack_b8 */
                wstr.size = 0;                       /* Ghidra 819: local_b0 */
                wstr.capacity = 0;                    /* Ghidra 820: uStack_a8 */
                if (payload2 == len3Slot) {          /* Ghidra 821 — DEAD:
                                                     * len2 ≠ 0 @813 */
                    wstr.size = 0;                    /* Ghidra 822 */
                    wstr.capacity = 7;                /* Ghidra 823: wstring SSO */
                    wstr.u.heap_ptr = nullptr;        /* Ghidra 824 */
                } else {
                    FUN_140366230(&wstr, payload2, len3Slot, len2);
                                                     /* Ghidra 827 */
                }

                /* Ghidra 829: FUN_140312950(local_80, &local_c0) — converted
                 * = std::string từ wstring (UTF-8; callee ghi data/size/cap). */
                MsvcStdString converted;            /* Ghidra: local_80/78/70/68 */
                FUN_140312950(&converted, &wstr);

                /* Ghidra 830-834: _Buf1 = alloc(0x20), zero 0x20 byte
                 * (4× qword store). */
                char *derivedKey2 = static_cast<char *>(
                    FUN_140e361a4(0x20));            /* Ghidra: _Buf1 */
                memset(derivedKey2, 0, 0x20);

                /* Ghidra 835-842: PBKDF2#2 — pass = converted (SSO-resolve
                 * puVar9 836-839), salt = saltSpan, iters = m_iterations
                 * (CONCAT44 upper = noise uVar18), EVP_sha1 (re-call 835),
                 * keyLen 0x20 → _Buf1. */
                const char *convertedData =
                    msvcStringData(&converted);      /* Ghidra 836-839 */
                const void *sha1Md2 = EVP_sha1();    /* Ghidra 835: uVar7 */
                PKCS5_PBKDF2_HMAC(
                    convertedData,
                    static_cast<int32_t>(converted.size),
                                                     /* Ghidra 840: local_70 &
                                                       * 0xffffffff */
                    m_saltSpanBegin,                  /* Ghidra 840:
                                                       * *(param_1+0x50) */
                    static_cast<int32_t>(m_saltSpanEnd - m_saltSpanBegin),
                                                     /* Ghidra 841 */
                    m_iterations,                      /* Ghidra 842:
                                                       * CONCAT44(uVar18,
                                                       * *(param_1+0xA0)) */
                    sha1Md2, 0x20, derivedKey2);

                /* Ghidra 843-845: match — len3 == 0x20 && memcmp(_Buf1,
                 * payload3 = len3Slot+1, 0x20) == 0 → uVar13 = 0. */
                if (len3 == 0x20 &&
                    memcmp(derivedKey2, len3Slot + 1, 0x20) == 0)
                    result = 0;                       /* Ghidra 844 */

                /* Ghidra 846-848: free _Buf1 (null-guarded). */
                if (derivedKey2 != nullptr)
                    thunk_FUN_140e3676c(derivedKey2);

                /* Ghidra 849-862: free + reset converted — helper
                 * freeMsvcStringHeapBlock (cap > 0xF ⇒ guard 0xFFF<cap+1:
                 * header-word tại data-8 + sanity 0x1F → noreturn; else free
                 * data) + reset {size = 0, cap = 0xF, inline_buf[0] = 0}. */
                freeMsvcStringHeapBlock(&converted);
                converted.size = 0;                  /* Ghidra 860: local_70 */
                converted.capacity = 0xF;             /* Ghidra 861: uStack_68 */
                *reinterpret_cast<uint8_t *>(&converted.u) = 0;
                                                     /* Ghidra 862:
                                                         local_80[0]._0_1_ = 0 */

                /* Ghidra 863-875: free + reset wstring — khác helper: ngưỡng
                 * SSO 7 (wchar), guard byte = cap*2+2, reset data &= ~0xFFFF
                 * (Ghidra artifact). */
                if (7 < wstr.capacity) {             /* Ghidra 863 */
                    char *wdata = wstr.u.heap_ptr;    /* Ghidra 864: pvVar10 */
                    void *freed = wdata;
                    if ((0xFFF < wstr.capacity * 2 + 2) &&
                                            /* Ghidra 865: byte guard */
                        ((freed = *reinterpret_cast<void **>(wdata - 8)),
                         0x1F < static_cast<uint64_t>(
                             reinterpret_cast<uintptr_t>(wdata) - 8 -
                             reinterpret_cast<uintptr_t>(freed)))) {
                                                    /* Ghidra 866-867 */
                        _invalid_parameter_noinfo_noreturn();
                                                     /* Ghidra 869 */
                    }
                    thunk_FUN_140e3676c(freed);       /* Ghidra 871 */
                }
                wstr.size = 0;                        /* Ghidra 873: local_b0 */
                wstr.capacity = 7;                    /* Ghidra 874: uStack_a8 */
                wstr.u.heap_ptr = reinterpret_cast<char *>(
                                                /* Ghidra 875: data &= ~0xffff
                                                 * — Ghidra artifact reset */
                    reinterpret_cast<uintptr_t>(wstr.u.heap_ptr) &
                    ~static_cast<uintptr_t>(0xFFFF));
                /* Ghidra 876: pbVar14 = re-read union decrypted (noise —
                 * dùng tại 881). */
            }
        }
    }

    /* Ghidra 880-891: free + reset decrypted — helper (guard 0xFFF<cap+1 ⇒
     * header-word + sanity 0x1F; else free data) + reset {size = 0,
     * cap = 0xF, inline_buf[0] = 0}. */
    freeMsvcStringHeapBlock(&decrypted);
    decrypted.size = 0;                           /* Ghidra 889: local_90 = 0 */
    decrypted.capacity = 0xF;                     /* Ghidra 890: local_88 = 0xf */
    *reinterpret_cast<uint8_t *>(&decrypted.u) = 0;
                                                     /* Ghidra 891: local_a0 = 0 */

    /* Ghidra 892-904: free + reset derivedKey — helper + reset {size = 0,
     * cap = 0xF, data &= ~0xFF (Ghidra artifact)}. */
    freeMsvcStringHeapBlock(&derivedKey);
    derivedKey.size = 0;                          /* Ghidra 902: local_d0 = 0 */
    derivedKey.capacity = 0xF;                    /* Ghidra 903: local_c8 = 0xf */
    derivedKey.u.heap_ptr = reinterpret_cast<char *>(
        reinterpret_cast<uintptr_t>(derivedKey.u.heap_ptr) &
        ~static_cast<uintptr_t>(0xFF));

    /* Ghidra 905-906: QByteArray::~QByteArray(local_e8) — RAII (scope của
     * candidateUtf8 kết thúc tại đây); return uVar13 (0 = match, 1 = no
     * match). */
    return result;
}

} // namespace qunlocking

/* [VA: 0x1403d2fd0 | MOBILeditForensic.exe.c:620509 | FUN_1403d2fd0] */
/* ============================================================================
 * Reconstructed: FUN_1403d2fd0 — MsvcStdString append n byte fill ch. File
 *                scope (NGOÀI namespace qunlocking — Ghidra render
 *                unqualified; ext decl PhysicalCracker.cpp:158-160 cũng ở
 *                global scope, gọi từ trong qunlocking tại 2891).
 * Original unit: AndroidBackupCracker.cpp (helper string — không có logger)
 * Ghidra: uVar1 = size (@+0x10 qua param_1[2]):
 *   n ≤ size          → shrink: size = n; SSO-resolve data (cap@+0x18 > 0xF
 *                       ⇒ heap ptr, else inline buffer); data[n] = 0.
 *   delta ≤ cap−size  → in-place grow: size = n; memset(data+size, ch,
 *                       delta); data[delta+size] = 0 (= data[n]).
 *   else               → FUN_14030e3d0(str, delta, local_res8 noise, delta,
 *                       ch) — slow path (arg 3 = stack noise Ghidra).
 * INFERRED: tên (append/resize n byte fill ch vào string). Không đổi
 *   control flow/hằng số so với Ghidra.
 * ========================================================================== */
void FUN_1403d2fd0(MsvcStdString *str, uint64_t n, char ch)
{
    const uint64_t size = str->size;             /* Ghidra 693: uVar1 =
                                                     * param_1[2] */
    if (n <= size) {
        str->size = n;                            /* Ghidra 695 */
        char *data = (0xF < str->capacity)        /* Ghidra 696-698:
                                                     * param_1[3] > 0xf ⇒
                                                     * param_1 = *param_1 */
            ? str->u.heap_ptr : str->u.inline_buf;
        data[n] = '\0';                           /* Ghidra 699 */
        return;                                   /* Ghidra 700 */
    }
    const uint64_t delta = n - size;              /* Ghidra 702: _Size */
    if (delta <= str->capacity - size) {          /* Ghidra 703 */
        str->size = n;                            /* Ghidra 704 */
        char *data = (0xF < str->capacity)        /* Ghidra 705-707 */
            ? str->u.heap_ptr : str->u.inline_buf;
        memset(data + size, ch, delta);           /* Ghidra 708 */
        data[size + delta] = '\0';                /* Ghidra 709 (= data[n]) */
        return;                                   /* Ghidra 710 */
    }
    FUN_14030e3d0(str, delta, 0, delta, ch);      /* Ghidra 712 — arg 3 =
                                                     * local_res8 (noise) */
}
