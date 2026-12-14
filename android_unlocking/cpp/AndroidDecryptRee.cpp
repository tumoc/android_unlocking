/*
 * AndroidDecryptRee.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptRee.cpp
 * Nguồn tái tạo: ../src/02_ree_tee_orchestrator.c (lines 7188–11383) — 54 hàm:
 *   53 hàm mang marker VA chuẩn + 1 hàm FID helper (`MRECmpImpl` scalar deleting
 *   destructor tại `MOBILeditForensic.exe.c:671700`, không đánh dấu thẻ VA để số
 *   lượng marker VA khớp 1:1 = 53 với dải nguồn).
 *
 * Hai lát cắt địa chỉ ảo (ngăn cách ở giữa bởi `AndroidDecryptPlatform.cpp` tại
 * `0x1404154c0..0x140416c20`):
 *   - Range 2 (`0x140413530..0x1404153a0`, 9 hàm): bộ builder dựng descriptor
 *     tham số xác minh vật lý `0x1A8` B (`SPhysicalVerifyParams0x1A8` — mode +
 *     userId/cryptType + tham số scrypt + 12 slot `MsvcStdString` cho các mode
 *     2, 3, 4, 5, 6, 7, 8, 9 và mode 1/unsupported). `Original unit`: INFERRED
 *     (`AndroidDecryptRee.cpp` / header dùng chung giữa `AndroidDecrypt.cpp` và
 *     `PhysicalCracker.cpp`, không chứa `QMessageLogger`).
 *   - Range 3 (`0x140416d10..0x1404192c0`, 44 hàm VA + 1 FID helper):
 *     * Các helper STL / Qt5 instantiation (`0x140416d10..0x140418430`, cùng
 *       `0x140418bf0..0x140419020`): `std::vector<pair<string,string>>`,
 *       `std::any_cast<std::string>`, `std::getline`, `std::basic_stringstream`,
 *       `std::bad_any_cast`, `std::default_delete` cho 3 lớp `CBlockDecryptor`,
 *       `QHash` / `QMap` detach & lookup helpers, và `std::weak_ptr::lock`.
 *     * Các phương thức cốt lõi của `CAndroidDecryptRee` (`0x140417480`,
 *       `0x140417e00`, `0x140418100`, `0x1404184b0`, `0x140418580`,
 *       `0x140418a50`, `0x140418d70`, `0x140418e30`, `0x1404191e0`,
 *       `0x1404192c0`), được chứng minh trực tiếp bởi 6 literal `QMessageLogger`
 *       `"c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"`:
 *         - line 106 (0x6a), QtMsgType 3 (`qCritical`): "Mediatek FDE key derivation failed"
 *         - line 198 (0xc6), QtMsgType 2 (`qWarning`):  "Unsupported FDE cipher "
 *         - line 215 (0xd7), QtMsgType 2 (`qWarning`):  "fbe2_ca_mk failed"
 *         - line 231 (0xe7), QtMsgType 2 (`qWarning`):  "Tried to install unkown key type"
 *         - line 247 (0xf7), QtMsgType 2 (`qWarning`):  "Fscrypt key transform failed"
 *         - line 254 (0xfe), QtMsgType 2 (`qWarning`):  "Invalid ufs keys size"
 *
 * Style: xem STYLE_GUIDE.md. Trung thành 100% control flow, hằng số, offset
 *   layout và string literals; gấp gọn các khối `QMessageLogger` và SSO/heap-free
 *   của `MsvcStdString` qua helper ẩn danh.
 */

#include "qunlocking/AndroidDecrypt.h"
#include "qunlocking/crypto_engine.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ---- Khai báo kiểu opaque Qt5 / MSVC STL / RTTI cho Ghidra stand-ins ---- */
struct QHashData;
struct QMapDataBase;
struct QMapNodeBase;
struct QDateTime;
struct MRECmpImpl;
struct ThrowInfo;

typedef uint32_t Color;
typedef void (*_func_void_Node_ptr)(longlong);
typedef void (*_func_void_Node_ptr_void_ptr)(longlong, undefined8 *);

struct basic_streambuf;
struct basic_ios;
struct basic_istream;
struct basic_iostream;

/* ---- Layout struct được suy ra từ chứng cứ offset trong dải VA ---- */

/* Cặp tham số scrypt + salt (0x38 B) truyền vào các builder Range 2:
 *   +0x00..+0x17: 3 qword tham số scrypt (N / r / p hoặc packed params)
 *   +0x18..+0x37: MsvcStdString salt (xóa qua FUN_1403eb050) */
struct SScryptParamsAndSalt {
    uint64_t      params[3]; /* +0x00..+0x17 */
    MsvcStdString salt;      /* +0x18..+0x37 */
};

/* Descriptor tham số xác minh vật lý 0x1A8 B (424 bytes) dựng trên stack và
 * copy sang đích qua FUN_1404130b0 / hủy qua FUN_1403a0ce0:
 *   +0x00: uint32_t verifyMode (EAndroidPhysicalVerifyMode: 1..9)
 *   +0x04: uint32_t keyOrCryptType (userId / FDE crypt_type)
 *   +0x08: uint64_t scryptParams[3] (+0x08, +0x10, +0x18)
 *   +0x20: MsvcStdString slots[12] (+0x20..+0x19F, 12 × 0x20 B):
 *          slot[0] @ +0x20 (scrypt salt)
 *          slot[1] @ +0x40 .. slot[11] @ +0x180 */
struct SPhysicalVerifyParams0x1A8 {
    uint32_t      verifyMode;      /* +0x00 */
    uint32_t      keyOrCryptType;  /* +0x04 */
    uint64_t      scryptParams[3]; /* +0x08..+0x1F */
    MsvcStdString slots[12];       /* +0x20..+0x19F */
};

/* Cặp 2×MsvcStdString = 0x40 B (64 bytes) — phần tử vector fstab / crypto options
 * trong FUN_140416d10, FUN_140416f60, FUN_140417590, FUN_140418100 (vd.
 * {"CRYPTO_FOOTER", "<partition_or_offset>"}). */
struct SMsvcStringPair0x40 {
    MsvcStdString first;  /* +0x00..+0x1F */
    MsvcStdString second; /* +0x20..+0x3F */
};

/* MSVC std::vector<SMsvcStringPair0x40> (3 con trỏ: begin, end, capEnd). */
struct SMsvcStringPairVector {
    SMsvcStringPair0x40 *begin;  /* +0x00 */
    SMsvcStringPair0x40 *end;    /* +0x08 */
    SMsvcStringPair0x40 *capEnd; /* +0x10 */
};

/* MSVC x64 std::any (0x40 B = 8 qwords):
 *   qwords[0..5] (+0x00..+0x2F): inline storage / Small Buffer / Big pointer
 *     - Big mode (`(qwords[7] & 3) == 1`): `qwords[5]` (+0x28) giữ heap ptr,
 *       `qwords[6]` (+0x30) giữ tidy/delete fn ptr.
 *     - Small/RTTI mode (`(qwords[7] & 3) == 2`): `qwords[6]` (+0x30) giữ
 *       destroy fn ptr gọi trực tiếp trên `&any`.
 *   qwords[7] (+0x38): `(uintptr_t)type_info_ptr | storage_tag_bits (0..3)`. */
struct SMsvcStdAny {
    uint64_t storage[5];  /* +0x00..+0x27 */
    void    *bigPtr;      /* +0x28 (qword[5]) */
    void   (*tidyFn)(void *); /* +0x30 (qword[6]) */
    uint64_t rttiAndTag;  /* +0x38 (qword[7]) */
};

/* Span {data, size} truyền vào CAndroidDecryptTee::transformFscryptKey (vft[2])
 * kèm 2 MsvcStdString output/scratch tại +0x10 và +0x30 (FUN_140418580). */
struct SFscryptTransformIo {
    const void   *inData;     /* +0x00 */
    uint64_t      inSize;     /* +0x08 */
    MsvcStdString outKey;     /* +0x10..+0x2F */
    MsvcStdString scratchBuf; /* +0x30..+0x4F */
};

/* CAndroidDecryptRee (0x20 B payload bên trong std::_Ref_count_obj2<>, cấp phát
 * 0x30 B tại AndroidDecrypt.cpp:3849, khởi tạo bởi FUN_140417480):
 *   +0x00: QMapDataBase *m_dirCacheMap   (QMap<(int, QStringList), QHash<QString, Entry>>)
 *   +0x08: void         *m_fsObj         (std::weak_ptr<CFileSystem> object ptr)
 *   +0x10: void         *m_fsCtrl        (std::weak_ptr<CFileSystem> control block, _Weak++)
 *   +0x18: QHashData    *m_auxKeyHash    (QHash<uint, QByteArray>:
 *                                         key DAT_141ced2c4 = UFS keys table,
 *                                         key DAT_141ced2c0 = MediaTek FDE key) */
struct CAndroidDecryptReeLayout {
    QMapDataBase *m_dirCacheMap; /* +0x00 */
    void         *m_fsObj;       /* +0x08 */
    void         *m_fsCtrl;      /* +0x10 */
    QHashData    *m_auxKeyHash;  /* +0x18 */
};

/* ---- Khai báo ext (hàm / dữ liệu ngoài lát cắt AndroidDecryptRee.cpp) ---- */
void *FUN_140e361a4(size_t size);                /* ext: MSVC operator new */
void  thunk_FUN_140e3676c(void *block);          /* ext: MSVC operator delete */
extern "C" __declspec(dllimport) void _invalid_parameter_noinfo_noreturn(void);  /* ext: MSVC noreturn alignment/param guard */
void  FUN_1400e7ad0(void);                       /* ext: MSVC std::_Xlength_error (noreturn) */
void  FUN_1400eab20(void);                       /* ext: MSVC std::_Throw_bad_array_new_length (noreturn) */

int   __std_type_info_compare(const void *lhs, const void *rhs); /* ext: VCRUNTIME RTTI compare */
void  __std_exception_copy(const void *src, void *dst);          /* ext: VCRUNTIME exception copy */
void  __std_exception_destroy(void *data);                       /* ext: VCRUNTIME exception destroy */
[[noreturn]] void _CxxThrowException(void *pExceptionObject, const ThrowInfo *pThrowInfo);

extern const uint8_t   DAT_14357d4b8; /* ext: typeid(std::string) __std_type_info_data (+8) */
extern const ThrowInfo DAT_1434a2510; /* ext: ThrowInfo cho std::bad_any_cast */
extern const uint32_t  DAT_141ced2c0; /* ext: QHash key constant — MediaTek FDE derived key slot */
extern const uint32_t  DAT_141ced2c4; /* ext: QHash key constant — Kirin 30-slot UFS keys blob */
extern void *const     shared_null_exref; /* ext: Qt5 QMapDataBase/QHashData shared_null */
extern const void     *DAT_141ced398; /* ext: std::basic_stringstream vbtable (istream subobject) */
extern const void     *DAT_141ced3a0; /* ext: std::basic_stringstream vbtable (ostream subobject) */
extern void            LAB_140418400(longlong srcNode, undefined8 *dstNode); /* ext: QHash<uint,QByteArray> node copy */
extern void            LAB_1403edd00(longlong node); /* ext: QHash<uint,QByteArray> node dtor */

extern const void *const std_exception_vftable;          /* Ghidra: std::exception::vftable */
extern const void *const std_bad_any_cast_vftable;       /* Ghidra: std::bad_any_cast::vftable */
extern const void *const std_basic_stringstream_vftable; /* Ghidra: std::basic_stringstream<>::vftable */
extern const void *const std_basic_stringbuf_vftable;    /* Ghidra: std::basic_stringbuf<>::vftable */

/* ext: Cross-unit functions trong Module 01 / 02 / 07 / filesystem_library */
void  FUN_1404130b0(void *dstParams, const void *srcParams); /* ext: copy SPhysicalVerifyParams0x1A8 */
void  FUN_1403a0ce0(void *params0x1A8);                      /* ext: dtor SPhysicalVerifyParams0x1A8 */
void  FUN_1403eb050(void *scryptParamsAndSalt);              /* ext: clear MsvcStdString tại +0x18 */
ulonglong FUN_1403eb0c0(void *stdAny);                       /* ext: std::any::_Reset() */
void  FUN_140416c20(SMsvcStringPair0x40 *first, SMsvcStringPair0x40 *last); /* AndroidDecryptPlatform.cpp: clear pairs */
int   FUN_140416ba0(void *cryptoEngine);                     /* AndroidDecryptPlatform.cpp: platformForTeeType */
void  FUN_140416b90(void *cryptoEngine);                     /* AndroidDecryptPlatform.cpp: markEngineInitialized */
QVariant *FUN_140415a30(void *platformOrEngine, QVariant *out, int request); /* AndroidDecryptPlatform.cpp: getPlatformData */

void *FUN_140293c50(void *dstStr, const void *srcStr);       /* ext: MsvcStdString copy-ctor (0x20 B) */
void  FUN_140305c00(MsvcStdString *str, uint64_t count, uint64_t noise, char ch); /* ext: std::string::append(1, ch) */
void  FUN_140313f90(basic_streambuf *sbuf);                  /* ext: std::basic_stringbuf::~basic_stringbuf */
void  FUN_14010aaa0(void *qStringList);                      /* ext: QList<QString>::~QList */
void  FUN_140109840(QListData *dst, const QListData *src);   /* ext: QList<QString> copy-ctor */
bool  FUN_1405967b0(const QListData *lhs, const QListData *rhs); /* ext: QList<QString>::operator< */
QListData *FUN_14059d840(void *outSplitList, const QString *pathStr); /* ext: split path QString -> QStringList */
void  FUN_1403edd10(longlong node);                          /* AndroidDecrypt.cpp: QHash<QString,Entry> node dtor */
void  FUN_1403eddf0(longlong rootNode);                      /* AndroidDecrypt.cpp: QMap tree payload dtor */

longlong  FUN_14019fd10(const void *sharedPtrPair);          /* ext: shared_ptr::get() -> CFileSystem* */
void      FUN_1403a5b60(longlong fsPtr, const QByteArray *ufsKeys); /* ext: CPhysicalEncryptionInfo::setMetadataOrUfsKey */
void      FUN_1403a5bb0(longlong fsPtr, const QByteArray *desc, const QByteArray *rawKey); /* ext: addFscryptKeyRecord */
int       FUN_1403ab800(longlong fsPtr);                     /* ext: query encryption type (0/1=FDE/2=FBE/3=FBE_meta) */
void      FUN_1403b1490(longlong fsPtr, void **decryptorUniquePtr); /* ext: install CBlockDecryptor into filesystem */

void      FUN_14041a850(void *reePtr, SMsvcStringPairVector *outVec,
                        uint64_t arg3, uint64_t arg4);       /* ext: read fstab encryption options vector */
MsvcStdString *FUN_14041bb10(void *reePtr, MsvcStdString *outFooter,
                             const MsvcStdString *footerSpec,
                             const void *contextHint);       /* ext: load raw FDE crypto footer bytes */
QHashData *FUN_14041af70(void *reePtr, int rootId, const QListData *pathParts); /* ext: resolve directory entry */
longlong  FUN_140bbb500(void *fsPtr, void *outFileStat, const void *dirEntry, char flag); /* ext: read file content/stat */
void      FUN_14014ff90(void *treeHead, void *rootRef, void *rootNode); /* ext: std::_Tree erase tree */

/* ext: BlockDecryptor.cpp constructors (Module 07) */
void *FUN_140468df0(void *mem0x58, MsvcStdString *metadataKey); /* CFbeMetadataBlockDecryptor ctor (0x58 B) */
void *FUN_140468fa0(void *mem0x78, MsvcStdString *fdeMasterKey); /* CFdeBlockDecryptor ctor (0x78 B) */
void *FUN_140469180(void *mem0x78, MsvcStdString *fdeMasterKey, MsvcStdString *mtkPartInfo); /* CFdeMtkBlockDecryptor ctor (0x78 B) */

/* ---- Stand-in API cho MSVC STL iostream / Qt5 containers (source-level reconstruction) ---- */
namespace std {
[[noreturn]] void _Xlength_error(const char *message);
} // namespace std

basic_streambuf *std_basic_ios_rdbuf(basic_ios *iosPtr);
void             std_basic_ios_setstate(basic_ios *iosPtr, uint32_t state, bool rethrow);
uint8_t          std_basic_ios_widen(basic_ios *iosPtr, char ch);
void             std_basic_ios_ctor(basic_ios *iosPtr);
void             std_basic_ios_dtor(basic_ios *iosPtr);

bool             std_basic_istream_Ipfx(basic_istream *isPtr, bool noskipws);
void             std_basic_iostream_ctor(basic_iostream *iosPtr, basic_streambuf *sbuf);
void             std_basic_iostream_dtor(basic_iostream *iosPtr);

void             std_basic_streambuf_ctor(basic_streambuf *sbuf);
uint32_t         std_basic_streambuf_sgetc(basic_streambuf *sbuf);
uint32_t         std_basic_streambuf_sbumpc(basic_streambuf *sbuf);
uint32_t         std_basic_streambuf_snextc(basic_streambuf *sbuf);
void             std_basic_streambuf_setp(basic_streambuf *sbuf, char *first, char *next, char *last);
void             std_basic_streambuf_setg(basic_streambuf *sbuf, char *first, char *next, char *last);

/* Qt5 container / value helpers */
QHashData    *QHashData_detach_helper(QHashData *d, _func_void_Node_ptr_void_ptr nodeCopy,
                                      _func_void_Node_ptr nodeDelete, int nodeSize, int nodeAlign);
void          QHashData_free_helper(QHashData *d, _func_void_Node_ptr nodeDelete);
void          QHashData_rehash(QHashData *d, int hint);
QHashData    *QHashData_allocateNode(QHashData *d, int nodeAlign);

QMapDataBase *QMapDataBase_createData(void);
QMapNodeBase *QMapDataBase_createNode(QMapDataBase *d, int allocSize, int align,
                                      QMapNodeBase *parent, bool left);
void          QMapDataBase_freeTree(QMapDataBase *d, QMapNodeBase *root, int align);
void          QMapDataBase_freeData(QMapDataBase *d);
void          QMapDataBase_recalcMostLeftNode(QMapDataBase *d);
void          QMapNodeBase_setColor(QMapNodeBase *n, uint32_t color);
void          QMapNodeBase_setParent(QMapNodeBase *n, QMapNodeBase *parent);

void          QByteArray_ctor_empty(QByteArray *dst);
void          QByteArray_ctor_copy(QByteArray *dst, const QByteArray *src);
void          QByteArray_dtor(QByteArray *ba);
QByteArray   *QByteArray_assign(QByteArray *dst, const QByteArray *src);
void          QByteArray_append(QByteArray *dst, const QByteArray *src);
QByteArray    QByteArray_fromStdString(const MsvcStdString &str);
MsvcStdString QByteArray_toStdString(const QByteArray *ba);
QByteArray    QByteArray_fromHex(const QByteArray &hexBytes);
QByteArray    QByteArray_mid(const QByteArray *ba, int pos, int len);
int           QByteArray_size(const QByteArray *ba);
const char   *QByteArray_constData(const QByteArray *ba);

void          QString_ctor_copy(QString *dst, const QString *src);
void          QString_dtor(QString *s);
bool          QString_equals(const QString *lhs, const QString *rhs);
QString       QString_fromStdString(const MsvcStdString &str);

QByteArray    QVariant_toByteArray(const QVariant *v);
bool          QVariant_toBool(const QVariant *v);
void          QVariant_dtor(QVariant *v);

void          QDateTime_dtor(QDateTime *dt);

/* qWarning / qCritical provided by qt_ghidra_compat.h */

/* ---- Forward declarations trong cùng đơn vị biên dịch ---- */
namespace qunlocking {

SMsvcStringPair0x40 *moveMsvcStringPairRange(SMsvcStringPair0x40 *first,
                                             SMsvcStringPair0x40 *last,
                                             SMsvcStringPair0x40 *dst);
[[noreturn]] void    throwBadAnyCast(void);
[[noreturn]] void    throwVectorTooLongRee(void);
basic_ios           *scalarDeletingDtorStringstream(basic_ios *iosBase, uint32_t flags);
QByteArray          *qHashUintByteArrayIndex(QHashData **hashPtr, const uint32_t *keyPtr);
longlong            *qHashUintByteArrayFindNode(longlong *hashPtr, const int *keyPtr, uint32_t hashVal);
void                 qHashStringEntryDetach(longlong *hashPtr);
void                 qHashStringEntryCopyNode(longlong srcNode, undefined8 *dstNode);
QMapNodeBase        *qMapCloneSubtree(Color *srcNode, QMapDataBase *dstMapData);
QMapNodeBase        *qMapCreateDirCacheNode(QMapDataBase *mapData, const uint32_t *keyStruct,
                                            const longlong *valHashPtr, QMapNodeBase *parent,
                                            bool leftChild);
undefined8          *lockFileSystemWeakPtr(longlong reeBase, undefined8 *outSharedPair);
void                 appendAndInstallUfsKeys(longlong reeBase, QByteArray *ufsKeysChunk);
MsvcStdString       *transformKirinFbe2MasterKey(longlong reeBase, MsvcStdString *outKey,
                                                 CAndroidDecryptTee *tee,
                                                 MsvcStdString *inMasterKey);
bool                 installEncryptionKeyAndAnyParam(CAndroidDecryptReeLayout *ree,
                                                     CAndroidDecryptTee *tee,
                                                     int keyType,
                                                     MsvcStdString *keyMaterial,
                                                     SMsvcStdAny *extraParam);

} // namespace qunlocking

namespace qunlocking {

namespace {

/* Khởi tạo một MsvcStdString về trạng thái SSO rỗng (size = 0, capacity = 0xF,
 * inline_buf zeroed) — khớp mẫu 4 qword `{0, 0, 0, 0xF}` của MSVC v143. */
void initEmptyMsvcString(MsvcStdString *str)
{
    str->u.heap_ptr      = nullptr;
    *reinterpret_cast<uint64_t *>(str->u.inline_buf + 8) = 0;
    str->size            = 0;
    str->capacity        = 0xF;
    str->u.inline_buf[0] = '\0';
}

/* Move-construct `dst` từ `*src` và reset `*src` về SSO rỗng (kèm self-move guard
 * `if (dst != src)` đúng như Ghidra `if (&local_xxx != param_k)`). */
void moveConstructMsvcString(MsvcStdString *dst, MsvcStdString *src)
{
    initEmptyMsvcString(dst);
    if (dst != src) {
        *reinterpret_cast<uint64_t *>(dst->u.inline_buf)     =
            *reinterpret_cast<const uint64_t *>(src->u.inline_buf);
        *reinterpret_cast<uint64_t *>(dst->u.inline_buf + 8) =
            *reinterpret_cast<const uint64_t *>(src->u.inline_buf + 8);
        dst->size            = src->size;
        dst->capacity        = src->capacity;
        src->size            = 0;
        src->capacity        = 0xF;
        src->u.inline_buf[0] = '\0';
    }
}

/* Giải phóng bộ đệm heap (nếu `capacity > 0xF`, kiểm tra over-aligned block header
 * `> 0xFFF` tại `ptr - 8` với ngưỡng `0x1F` → `_invalid_parameter_noinfo_noreturn()`)
 * và đặt lại `str` về SSO rỗng. */
void freeAndResetMsvcString(MsvcStdString *str)
{
    if (str->capacity > 0xFULL) {
        void *rawPtr   = str->u.heap_ptr;
        void *blockPtr = rawPtr;
        if ((str->capacity + 1ULL > 0xFFFULL) &&
            (blockPtr = *reinterpret_cast<void **>(static_cast<char *>(rawPtr) - 8),
             static_cast<uint64_t>(static_cast<char *>(rawPtr) - 8 -
                                   static_cast<char *>(blockPtr)) > 0x1FULL)) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(blockPtr);
    }
    str->size            = 0;
    str->capacity        = 0xF;
    str->u.inline_buf[0] = '\0';
}

/* Chọn con trỏ buffer thực tế của MsvcStdString (heap vs inline SSO). */
char *msvcStringDataPtr(MsvcStdString *str)
{
    return (str->capacity > 0xFULL) ? str->u.heap_ptr : str->u.inline_buf;
}

const char *msvcStringConstDataPtr(const MsvcStdString *str)
{
    return (str->capacity > 0xFULL) ? str->u.heap_ptr : str->u.inline_buf;
}

/* Khởi tạo toàn bộ descriptor `SPhysicalVerifyParams0x1A8` với `verifyMode`,
 * `keyOrCryptType`, zero 3 tham số scrypt và đặt 12 slot `MsvcStdString` về SSO rỗng. */
void initPhysicalVerifyParams(SPhysicalVerifyParams0x1A8 *desc,
                              uint32_t verifyMode,
                              uint32_t keyOrCryptType)
{
    desc->verifyMode      = verifyMode;
    desc->keyOrCryptType  = keyOrCryptType;
    desc->scryptParams[0] = 0;
    desc->scryptParams[1] = 0;
    desc->scryptParams[2] = 0;
    for (int i = 0; i < 12; ++i) {
        initEmptyMsvcString(&desc->slots[i]);
    }
}

/* Nạp 3 qword tham số scrypt + move-construct `salt` vào `desc->slots[0]`. */
void populateScryptParamsInVerifyDesc(SPhysicalVerifyParams0x1A8 *desc,
                                      SScryptParamsAndSalt *scryptInfo)
{
    desc->scryptParams[0] = scryptInfo->params[0];
    desc->scryptParams[1] = scryptInfo->params[1];
    desc->scryptParams[2] = scryptInfo->params[2];
    moveConstructMsvcString(&desc->slots[0], &scryptInfo->salt);
}

/* Atomic decrement trả về giá trị CŨ (tương đương `LOCK(); old = *p; *p = old - 1; UNLOCK()`). */
int atomicDecReturnOld(void *base, ptrdiff_t byteOffset)
{
    int *slot   = reinterpret_cast<int *>(static_cast<char *>(base) + byteOffset);
    int  oldVal = *slot;
    *slot       = oldVal - 1;
    return oldVal;
}

/* Atomic increment `*(int*)(base + byteOffset) += 1`. */
void atomicIncAt(void *base, ptrdiff_t byteOffset)
{
    int *slot = reinterpret_cast<int *>(static_cast<char *>(base) + byteOffset);
    *slot     = *slot + 1;
}

/* Nhả `std::_Ref_count_base` (`_Uses` tại `+0x08`, `_Weak` tại `+0x0C`;
 * `vft[0]` = `_Destroy`, `vft[1]` = `_Delete_this`). */
void releaseStdRefCountBlock(void *ctrlBlock)
{
    if (ctrlBlock == nullptr) {
        return;
    }
    if (atomicDecReturnOld(ctrlBlock, 0x08) == 1) { /* QAtomicInt _Uses */
        void (**vft)(void *) = *reinterpret_cast<void (***)(void *)>(ctrlBlock);
        vft[0](ctrlBlock);                          /* _Destroy() */
        if (atomicDecReturnOld(ctrlBlock, 0x0C) == 1) { /* QAtomicInt _Weak */
            vft[1](ctrlBlock);                      /* _Delete_this() */
        }
    }
}

/* Reset `QMapDataBase *` về `shared_null_exref` và giải phóng cây cũ nếu refcount
 * chạm 0 (khớp mẫu lặp trong `FUN_140417ef0` và `FUN_1404192c0`). */
void resetQMapToSharedNull(QMapDataBase **mapSlot)
{
    QMapDataBase *nullMap = static_cast<QMapDataBase *>(shared_null_exref);
    QMapDataBase *oldMap  = *mapSlot;
    *mapSlot              = nullMap;

    int *oldRef = reinterpret_cast<int *>(oldMap);
    if (*oldRef == 0 || (*oldRef != -1 && atomicDecReturnOld(oldMap, 0) == 1)) {
        longlong rootNode = *reinterpret_cast<longlong *>(reinterpret_cast<char *>(oldMap) + 0x10);
        if (rootNode != 0) {
            FUN_1403eddf0(rootNode);
            QMapDataBase_freeTree(oldMap, reinterpret_cast<QMapNodeBase *>(rootNode), 8);
        }
        QMapDataBase_freeData(oldMap);
    }

    int *nullRef = reinterpret_cast<int *>(nullMap);
    if (*nullRef == 0 || (*nullRef != -1 && atomicDecReturnOld(nullMap, 0) == 1)) {
        longlong rootNode = *reinterpret_cast<longlong *>(reinterpret_cast<char *>(nullMap) + 0x10);
        if (rootNode != 0) {
            FUN_1403eddf0(rootNode);
            QMapDataBase_freeTree(nullMap, reinterpret_cast<QMapNodeBase *>(rootNode), 8);
        }
        QMapDataBase_freeData(nullMap);
    }
}

/* Giải phóng `SMsvcStdAny` theo tag lưu ở 2 bit thấp của `rttiAndTag`
 * (khớp đuôi inline `std::any::_Reset()` trong `FUN_1404192c0` lines 11145–11155 & 11369–11379). */
void resetMsvcStdAnyInline(SMsvcStdAny *anyVal)
{
    const uint64_t modeMinusOne = static_cast<uint64_t>(anyVal->rttiAndTag & 3ULL) - 1ULL;
    if (modeMinusOne == 0ULL) {
        anyVal->tidyFn(anyVal->bigPtr);
    } else if (modeMinusOne == 1ULL) {
        anyVal->tidyFn(anyVal);
    }
    anyVal->rttiAndTag = 0;
}

} // namespace

/* ============================================================================
 * RANGE 2 — Physical Verifier Parameter Descriptor Builders
 *           VA Range: 0x140413530 .. 0x1404153a0 (9 VA markers)
 *           Original unit: INFERRED — AndroidDecryptRee.cpp (shared inline/unit
 *           builders constructing 0x1A8-byte SPhysicalVerifyParams0x1A8 records
 *           for EAndroidPhysicalVerifyMode 2..9 & 1, consumed by
 *           AndroidDecrypt.cpp::unlockFbeHierarchy / unlockFde and verified by
 *           PhysicalCracker.cpp).
 * ============================================================================ */

/* [VA: 0x140413530 | MOBILeditForensic.exe.c:668026 | FUN_140413530]
 * Reconstructed: qunlocking::buildVerifyParamsFbeNonSyntheticGk1
 *                (mode = 2 = PHYS_MODE_FBE_NON_SYNTHETIC_GK1, 4 Gatekeeper blobs
 *                 placed into slots[1..4] at offsets +0x40, +0x60, +0x80, +0xA0)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFbeNonSyntheticGk1(undefined4 *outParams,
                                                undefined4 userId,
                                                MsvcStdString *gkParam1,
                                                MsvcStdString *gkParam2,
                                                MsvcStdString *gkParam3,
                                                MsvcStdString *gkSignature)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FBE_NON_SYNTHETIC_GK1, userId); /* mode = 2 */
    moveConstructMsvcString(&temp.slots[1], gkParam1);
    moveConstructMsvcString(&temp.slots[2], gkParam2);
    moveConstructMsvcString(&temp.slots[3], gkParam3);
    moveConstructMsvcString(&temp.slots[4], gkSignature);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    freeAndResetMsvcString(gkParam1);
    freeAndResetMsvcString(gkParam2);
    freeAndResetMsvcString(gkParam3);
    freeAndResetMsvcString(gkSignature);
    return outParams;
}

/* [VA: 0x140413970 | MOBILeditForensic.exe.c:668244 | FUN_140413970]
 * Reconstructed: qunlocking::buildVerifyParamsFbeNonSyntheticGk2
 *                (mode = 3 = PHYS_MODE_FBE_NON_SYNTHETIC_GK2 — salted SHA-256 +
 *                 Gatekeeper; 3 blobs placed into slots[1], [2], [4] at offsets
 *                 +0x40, +0x60, +0xA0; slot[3] @ +0x80 stays empty)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFbeNonSyntheticGk2(undefined4 *outParams,
                                                undefined4 userId,
                                                MsvcStdString *gkParam1,
                                                MsvcStdString *gkParam2,
                                                MsvcStdString *gkSignature)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FBE_NON_SYNTHETIC_GK2, userId); /* mode = 3 */
    moveConstructMsvcString(&temp.slots[1], gkParam1);
    moveConstructMsvcString(&temp.slots[2], gkParam2);
    moveConstructMsvcString(&temp.slots[4], gkSignature);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    freeAndResetMsvcString(gkParam1);
    freeAndResetMsvcString(gkParam2);
    freeAndResetMsvcString(gkSignature);
    return outParams;
}

/* [VA: 0x140413cf0 | MOBILeditForensic.exe.c:668438 | FUN_140413cf0]
 * Reconstructed: qunlocking::buildVerifyParamsFbeSyntheticGk2
 *                (mode = 5 = PHYS_MODE_FBE_SYNTHETIC_GK2 — scrypt + 2-stage
 *                 Gatekeeper HMAC; scrypt params + salt @ +0x08..+0x3F,
 *                 4 Gatekeeper blobs placed into slots[1..4] @ +0x40..+0xBF)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFbeSyntheticGk2(undefined4 *outParams,
                                             undefined4 userId,
                                             SScryptParamsAndSalt *scryptInfo,
                                             MsvcStdString *gkParam1,
                                             MsvcStdString *gkParam2,
                                             MsvcStdString *gkParam3,
                                             MsvcStdString *gkSignature)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FBE_SYNTHETIC_GK2, userId); /* mode = 5 */
    populateScryptParamsInVerifyDesc(&temp, scryptInfo);
    moveConstructMsvcString(&temp.slots[1], gkParam1);
    moveConstructMsvcString(&temp.slots[2], gkParam2);
    moveConstructMsvcString(&temp.slots[3], gkParam3);
    moveConstructMsvcString(&temp.slots[4], gkSignature);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    FUN_1403eb050(scryptInfo);
    freeAndResetMsvcString(gkParam1);
    freeAndResetMsvcString(gkParam2);
    freeAndResetMsvcString(gkParam3);
    freeAndResetMsvcString(gkSignature);
    return outParams;
}

/* [VA: 0x1404141c0 | MOBILeditForensic.exe.c:668671 | FUN_1404141c0]
 * Reconstructed: qunlocking::buildVerifyParamsFbeSyntheticGk1
 *                (mode = 4 = PHYS_MODE_FBE_SYNTHETIC_GK1 — scrypt +
 *                 "user-gk-authentication" HMAC; scrypt params + salt @ +0x08..+0x3F,
 *                 3 Gatekeeper blobs placed into slots[1], [2], [4]; slot[3] empty)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFbeSyntheticGk1(undefined4 *outParams,
                                             undefined4 userId,
                                             SScryptParamsAndSalt *scryptInfo,
                                             MsvcStdString *gkParam1,
                                             MsvcStdString *gkParam2,
                                             MsvcStdString *gkSignature)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FBE_SYNTHETIC_GK1, userId); /* mode = 4 */
    populateScryptParamsInVerifyDesc(&temp, scryptInfo);
    moveConstructMsvcString(&temp.slots[1], gkParam1);
    moveConstructMsvcString(&temp.slots[2], gkParam2);
    moveConstructMsvcString(&temp.slots[4], gkSignature);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    FUN_1403eb050(scryptInfo);
    freeAndResetMsvcString(gkParam1);
    freeAndResetMsvcString(gkParam2);
    freeAndResetMsvcString(gkSignature);
    return outParams;
}

/* [VA: 0x1404145d0 | MOBILeditForensic.exe.c:668881 | FUN_1404145d0]
 * Reconstructed: qunlocking::buildVerifyParamsFbeSyntheticNoGk
 *                (mode = 6 = PHYS_MODE_FBE_SYNTHETIC_NO_GATEKEEPER — CPU-only
 *                 scrypt + secdis/application-id SHA-512 + spblob AES-GCM;
 *                 4 spblob/secdis blobs placed into slots[5..8] @ +0xC0..+0x13F)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFbeSyntheticNoGk(undefined4 *outParams,
                                              undefined4 userId,
                                              SScryptParamsAndSalt *scryptInfo,
                                              MsvcStdString *secdisOrAppId,
                                              MsvcStdString *spblobCipher,
                                              MsvcStdString *spblobIv,
                                              MsvcStdString *spblobTag)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FBE_SYNTHETIC_NO_GATEKEEPER, userId); /* mode = 6 */
    populateScryptParamsInVerifyDesc(&temp, scryptInfo);
    moveConstructMsvcString(&temp.slots[5], secdisOrAppId);
    moveConstructMsvcString(&temp.slots[6], spblobCipher);
    moveConstructMsvcString(&temp.slots[7], spblobIv);
    moveConstructMsvcString(&temp.slots[8], spblobTag);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    FUN_1403eb050(scryptInfo);
    freeAndResetMsvcString(secdisOrAppId);
    freeAndResetMsvcString(spblobCipher);
    freeAndResetMsvcString(spblobIv);
    freeAndResetMsvcString(spblobTag);
    return outParams;
}

/* [VA: 0x140414aa0 | MOBILeditForensic.exe.c:669114 | FUN_140414aa0]
 * Reconstructed: qunlocking::buildVerifyParamsFdeLegacyPbkdf2
 *                (mode = 9 = PHYS_MODE_FDE_LEGACY_PBKDF2 — legacy Android 4.x FDE;
 *                 encrypted key/check blob placed into slot[9] @ +0x140)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFdeLegacyPbkdf2(undefined4 *outParams,
                                             undefined4 cryptType,
                                             SScryptParamsAndSalt *scryptInfo,
                                             MsvcStdString *fdeTargetBlob)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FDE_LEGACY_PBKDF2, cryptType); /* mode = 9 */
    populateScryptParamsInVerifyDesc(&temp, scryptInfo);
    moveConstructMsvcString(&temp.slots[9], fdeTargetBlob);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    FUN_1403eb050(scryptInfo);
    freeAndResetMsvcString(fdeTargetBlob);
    return outParams;
}

/* [VA: 0x140414d30 | MOBILeditForensic.exe.c:669276 | FUN_140414d30]
 * Reconstructed: qunlocking::buildVerifyParamsFdeScrypt
 *                (mode = 7 = PHYS_MODE_FDE_SCRYPT — GPU double scrypt -> 32 B
 *                 scrypted_ikey placed into slot[9] @ +0x140)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFdeScrypt(undefined4 *outParams,
                                       undefined4 cryptType,
                                       SScryptParamsAndSalt *scryptInfo,
                                       MsvcStdString *scryptedIkey)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FDE_SCRYPT, cryptType); /* mode = 7 */
    populateScryptParamsInVerifyDesc(&temp, scryptInfo);
    moveConstructMsvcString(&temp.slots[9], scryptedIkey);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    FUN_1403eb050(scryptInfo);
    freeAndResetMsvcString(scryptedIkey);
    return outParams;
}

/* [VA: 0x140414fc0 | MOBILeditForensic.exe.c:669438 | FUN_140414fc0]
 * Reconstructed: qunlocking::buildVerifyParamsFdeScryptKeymasterRsa
 *                (mode = 8 = PHYS_MODE_FDE_SCRYPT_KEYMASTER_RSA — CPU-only
 *                 scrypt -> 256 B raw RSA-2048 -> scrypt; places target ikey,
 *                 RSA modulus n, and RSA exponent into slots[9..11] @ +0x140..+0x19F)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsFdeScryptKeymasterRsa(undefined4 *outParams,
                                                   undefined4 cryptType,
                                                   SScryptParamsAndSalt *scryptInfo,
                                                   MsvcStdString *scryptedIkey,
                                                   MsvcStdString *rsaModulus,
                                                   MsvcStdString *rsaExponent)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, PHYS_MODE_FDE_SCRYPT_KEYMASTER_RSA, cryptType); /* mode = 8 */
    populateScryptParamsInVerifyDesc(&temp, scryptInfo);
    moveConstructMsvcString(&temp.slots[9], scryptedIkey);
    moveConstructMsvcString(&temp.slots[10], rsaModulus);
    moveConstructMsvcString(&temp.slots[11], rsaExponent);

    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);

    FUN_1403eb050(scryptInfo);
    freeAndResetMsvcString(scryptedIkey);
    freeAndResetMsvcString(rsaModulus);
    freeAndResetMsvcString(rsaExponent);
    return outParams;
}

/* [VA: 0x1404153a0 | MOBILeditForensic.exe.c:669645 | FUN_1404153a0]
 * Reconstructed: qunlocking::buildVerifyParamsDefaultUnlockedOrNone
 *                (mode = 1, keyOrCryptType = 0, all 12 MsvcStdString slots empty —
 *                 used when user/device uses default password or no credential)
 * Original unit: AndroidDecryptRee.cpp (INFERRED — Range 2 descriptor builder)
 */
undefined4 *buildVerifyParamsDefaultUnlockedOrNone(undefined4 *outParams)
{
    SPhysicalVerifyParams0x1A8 temp;
    initPhysicalVerifyParams(&temp, 1U, 0U); /* Ghidra: local_1a8 = 1 (uint64 => mode=1, type=0) */
    FUN_1404130b0(outParams, &temp);
    FUN_1403a0ce0(&temp);
    return outParams;
}

/* ============================================================================
 * RANGE 3A — STL / Qt5 Container Helpers & CAndroidDecryptRee Ctor
 *            VA Range: 0x140416d10 .. 0x140417de0 (24 VA markers + 1 FID helper)
 * ============================================================================ */

/* [VA: 0x140416d10 | MOBILeditForensic.exe.c:670889 | FUN_140416d10]
 * Reconstructed: std::vector<SMsvcStringPair0x40>::_Emplace_reallocate
 * Original unit: AndroidDecryptRee.cpp (MSVC STL template instantiation)
 * Ghidra: reallocates 0x40-byte string-pair vector with 1.5x growth factor,
 *   max_size() == 0x3FFFFFFFFFFFFFF (INT64_MAX / 0x40), 32-byte alignment
 *   header for blocks > 0xFFF bytes, moves `firstArg` / `secondArg` into the
 *   new slot, moves prefix/suffix via `FUN_140416f60`, and destroys old storage
 *   via `FUN_140416c20`.
 */
SMsvcStringPair0x40 *emplaceReallocateMsvcStringPair(SMsvcStringPairVector *vec,
                                                     SMsvcStringPair0x40 *wherePtr,
                                                     MsvcStdString *firstArg,
                                                     MsvcStdString *secondArg)
{
    static constexpr uint64_t kMaxPairs = 0x03FFFFFFFFFFFFFFULL;

    SMsvcStringPair0x40 *oldBegin = vec->begin;
    const int64_t oldCount =
        (reinterpret_cast<intptr_t>(vec->end) - reinterpret_cast<intptr_t>(oldBegin)) >> 6;
    if (oldCount == static_cast<int64_t>(kMaxPairs)) {
        // WARNING: Subroutine does not return
        throwVectorTooLongRee(); /* FUN_140417de0 */
    }

    const uint64_t newCount = static_cast<uint64_t>(oldCount) + 1ULL;
    const uint64_t oldCap =
        static_cast<uint64_t>(reinterpret_cast<intptr_t>(vec->capEnd) -
                              reinterpret_cast<intptr_t>(oldBegin)) >> 6;

    uint64_t newCapBytes = 0;
    SMsvcStringPair0x40 *newBegin = nullptr;

    if (kMaxPairs - (oldCap >> 1) < oldCap) {
        newCapBytes = 0xFFFFFFFFFFFFFFC0ULL;
        const size_t rawAllocSize = static_cast<size_t>(0xFFFFFFFFFFFFFFE7ULL);
        void *rawBlock = FUN_140e361a4(rawAllocSize);
        if (rawBlock == nullptr) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        uintptr_t aligned =
            (reinterpret_cast<uintptr_t>(rawBlock) + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
        reinterpret_cast<void **>(aligned)[-1] = rawBlock;
        newBegin = reinterpret_cast<SMsvcStringPair0x40 *>(aligned);
    } else {
        const uint64_t grownCap = (oldCap >> 1) + oldCap;
        uint64_t newCap = (newCount <= grownCap) ? grownCap : newCount;
        if (kMaxPairs < newCap) {
            // WARNING: Subroutine does not return
            FUN_1400eab20();
        }
        newCapBytes = newCap * sizeof(SMsvcStringPair0x40);
        if (newCapBytes == 0) {
            newBegin = nullptr;
        } else if (0xFFFULL < newCapBytes) {
            const size_t rawAllocSize = static_cast<size_t>(newCapBytes + 0x27ULL);
            if (rawAllocSize <= newCapBytes) {
                // WARNING: Subroutine does not return
                FUN_1400eab20();
            }
            void *rawBlock = FUN_140e361a4(rawAllocSize);
            if (rawBlock == nullptr) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
            uintptr_t aligned =
                (reinterpret_cast<uintptr_t>(rawBlock) + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
            reinterpret_cast<void **>(aligned)[-1] = rawBlock;
            newBegin = reinterpret_cast<SMsvcStringPair0x40 *>(aligned);
        } else {
            newBegin = static_cast<SMsvcStringPair0x40 *>(
                FUN_140e361a4(static_cast<size_t>(newCapBytes)));
        }
    }

    const uintptr_t byteOffset =
        static_cast<uintptr_t>(reinterpret_cast<char *>(wherePtr) -
                               reinterpret_cast<char *>(oldBegin)) &
        ~static_cast<uintptr_t>(0x3FU);
    SMsvcStringPair0x40 *insertSlot = reinterpret_cast<SMsvcStringPair0x40 *>(
        reinterpret_cast<char *>(newBegin) + byteOffset);

    /* Move-construct `first` & `second` into `insertSlot` (zeroing 4 qwords first). */
    memset(insertSlot, 0, sizeof(SMsvcStringPair0x40));
    *reinterpret_cast<uint64_t *>(insertSlot->first.u.inline_buf)     =
        *reinterpret_cast<const uint64_t *>(firstArg->u.inline_buf);
    *reinterpret_cast<uint64_t *>(insertSlot->first.u.inline_buf + 8) =
        *reinterpret_cast<const uint64_t *>(firstArg->u.inline_buf + 8);
    insertSlot->first.size     = firstArg->size;
    insertSlot->first.capacity = firstArg->capacity;
    firstArg->capacity         = 0xF;
    firstArg->size             = 0;
    firstArg->u.inline_buf[0]  = '\0';

    *reinterpret_cast<uint64_t *>(insertSlot->second.u.inline_buf)     =
        *reinterpret_cast<const uint64_t *>(secondArg->u.inline_buf);
    *reinterpret_cast<uint64_t *>(insertSlot->second.u.inline_buf + 8) =
        *reinterpret_cast<const uint64_t *>(secondArg->u.inline_buf + 8);
    insertSlot->second.size     = secondArg->size;
    insertSlot->second.capacity = secondArg->capacity;
    secondArg->size             = 0;
    secondArg->capacity         = 0xF;
    secondArg->u.inline_buf[0]  = '\0';

    SMsvcStringPair0x40 *moveSrcBegin = vec->begin;
    SMsvcStringPair0x40 *moveSrcEnd   = vec->end;
    SMsvcStringPair0x40 *moveDst      = newBegin;
    if (wherePtr != moveSrcEnd) {
        moveMsvcStringPairRange(moveSrcBegin, wherePtr, newBegin); /* FUN_140416f60 */
        moveSrcEnd   = vec->end;
        moveSrcBegin = wherePtr;
        moveDst      = insertSlot + 1;
    }
    moveMsvcStringPairRange(moveSrcBegin, moveSrcEnd, moveDst);

    if (vec->begin != nullptr) {
        FUN_140416c20(vec->begin, vec->end);
        void *oldRaw   = vec->begin;
        void *oldBlock = oldRaw;
        const uint64_t oldAllocBytes =
            static_cast<uint64_t>(reinterpret_cast<char *>(vec->capEnd) -
                                  reinterpret_cast<char *>(oldRaw)) &
            ~static_cast<uint64_t>(0x3FULL);
        if ((0xFFFULL < oldAllocBytes) &&
            (oldBlock = *reinterpret_cast<void **>(static_cast<char *>(oldRaw) - 8),
             0x1FULL < static_cast<uint64_t>(static_cast<char *>(oldRaw) - 8 -
                                             static_cast<char *>(oldBlock)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(oldBlock);
    }

    vec->begin  = newBegin;
    vec->end    = newBegin + newCount;
    vec->capEnd = reinterpret_cast<SMsvcStringPair0x40 *>(
        reinterpret_cast<char *>(newBegin) + newCapBytes);
    return insertSlot;
}

/* [VA: 0x140416f60 | MOBILeditForensic.exe.c:671007 | FUN_140416f60]
 * Reconstructed: std::_Uninitialized_move<SMsvcStringPair0x40 *>
 * Original unit: AndroidDecryptRee.cpp (MSVC STL template instantiation)
 */
SMsvcStringPair0x40 *moveMsvcStringPairRange(SMsvcStringPair0x40 *first,
                                             SMsvcStringPair0x40 *last,
                                             SMsvcStringPair0x40 *dst)
{
    for (SMsvcStringPair0x40 *cur = first; cur != last; ++cur, ++dst) {
        memset(dst, 0, sizeof(SMsvcStringPair0x40));

        *reinterpret_cast<uint64_t *>(dst->first.u.inline_buf)     =
            *reinterpret_cast<const uint64_t *>(cur->first.u.inline_buf);
        *reinterpret_cast<uint64_t *>(dst->first.u.inline_buf + 8) =
            *reinterpret_cast<const uint64_t *>(cur->first.u.inline_buf + 8);
        dst->first.size          = cur->first.size;
        dst->first.capacity      = cur->first.capacity;
        cur->first.capacity      = 0xF;
        cur->first.size          = 0;
        cur->first.u.inline_buf[0] = '\0';

        *reinterpret_cast<uint64_t *>(dst->second.u.inline_buf)     =
            *reinterpret_cast<const uint64_t *>(cur->second.u.inline_buf);
        *reinterpret_cast<uint64_t *>(dst->second.u.inline_buf + 8) =
            *reinterpret_cast<const uint64_t *>(cur->second.u.inline_buf + 8);
        dst->second.size          = cur->second.size;
        dst->second.capacity      = cur->second.capacity;
        cur->second.size          = 0;
        cur->second.capacity      = 0xF;
        cur->second.u.inline_buf[0] = '\0';
    }
    FUN_140416c20(dst, dst);
    return dst;
}

/* [VA: 0x140417020 | MOBILeditForensic.exe.c:671063 | FUN_140417020]
 * Reconstructed: std::any_cast<std::string> (by-value copy, throws std::bad_any_cast)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL template instantiation)
 * Ghidra: checks `anyPtr != nullptr` and `__std_type_info_compare((rtti & ~3) + 8,
 *   &DAT_14357d4b8) == 0` (typeid(std::string)); copies string into `outStr` via
 *   `FUN_140293c50` or throws `std::bad_any_cast` (`FUN_140417db0`).
 */
MsvcStdString *anyCastToStdStringCopy(MsvcStdString *outStr, const SMsvcStdAny *anyPtr)
{
    const SMsvcStdAny *matched = nullptr;
    if (anyPtr != nullptr) {
        const uintptr_t typeInfoAddr =
            static_cast<uintptr_t>(anyPtr->rttiAndTag & ~static_cast<uint64_t>(3ULL));
        if (typeInfoAddr != 0 &&
            __std_type_info_compare(reinterpret_cast<const void *>(typeInfoAddr + 8),
                                    &DAT_14357d4b8) == 0) {
            matched = anyPtr;
        }
    }
    if (matched != nullptr) {
        FUN_140293c50(outStr, matched);
        return outStr;
    }
    // WARNING: Subroutine does not return
    throwBadAnyCast(); /* FUN_140417db0 */
}

/* [VA: 0x140417080 | MOBILeditForensic.exe.c:671088 | FUN_140417080]
 * Reconstructed: std::any_cast<std::string> (pointer overload -> MsvcStdString* or nullptr)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL template instantiation)
 */
MsvcStdString *anyCastToStdStringPtr(SMsvcStdAny *anyPtr)
{
    if (anyPtr == nullptr) {
        return nullptr;
    }
    const uintptr_t typeInfoAddr =
        static_cast<uintptr_t>(anyPtr->rttiAndTag & ~static_cast<uint64_t>(3ULL));
    if (typeInfoAddr != 0 &&
        __std_type_info_compare(reinterpret_cast<const void *>(typeInfoAddr + 8),
                                &DAT_14357d4b8) == 0) {
        return reinterpret_cast<MsvcStdString *>(anyPtr);
    }
    return nullptr;
}

/* [VA: 0x1404170c0 | MOBILeditForensic.exe.c:671106 | FUN_1404170c0]
 * Reconstructed: std::getline<char, std::char_traits<char>, std::allocator<char>>
 *                (3-argument delimiter overload)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL template instantiation)
 */
basic_istream *stdGetlineWithDelim(basic_istream *stream,
                                   MsvcStdString *outStr,
                                   uint32_t delimChar)
{
    uint32_t iostate = 0;
    bool     changed = false;

    const auto getIosBase = [](basic_istream *is) -> basic_ios * {
        const int32_t vbOffset = *reinterpret_cast<const int32_t *>(
            *reinterpret_cast<const uintptr_t *>(is) + 4);
        return reinterpret_cast<basic_ios *>(reinterpret_cast<char *>(is) + vbOffset);
    };

    basic_streambuf *rdbuf = std_basic_ios_rdbuf(getIosBase(stream));
    if (rdbuf != nullptr) {
        /* basic_streambuf::_Lock() — vftable +0x08 */
        (*reinterpret_cast<void (**)(basic_streambuf *)>(
            *reinterpret_cast<uintptr_t *>(rdbuf) + 0x08))(rdbuf);
    }

    if (std_basic_istream_Ipfx(stream, true)) {
        outStr->size = 0;
        msvcStringDataPtr(outStr)[0] = '\0';

        rdbuf = std_basic_ios_rdbuf(getIosBase(stream));
        uint32_t metaCh = std_basic_streambuf_sgetc(rdbuf);
        while (metaCh != 0xFFFFFFFFU) {
            if (metaCh == (delimChar & 0xFFU)) {
                changed = true;
                rdbuf = std_basic_ios_rdbuf(getIosBase(stream));
                std_basic_streambuf_sbumpc(rdbuf);
                iostate = 0;
                goto doneReading;
            }
            const uint64_t curLen = outStr->size;
            if (0x7FFFFFFFFFFFFFFEULL < curLen) {
                iostate = 2U; /* ios_base::failbit */
                goto doneReading;
            }
            if (curLen < outStr->capacity) {
                outStr->size = curLen + 1ULL;
                char *buf = msvcStringDataPtr(outStr);
                buf[curLen]     = static_cast<char>(metaCh);
                buf[curLen + 1] = '\0';
            } else {
                FUN_140305c00(outStr, 1ULL,
                              reinterpret_cast<uintptr_t>(stream) & 0xFFULL,
                              static_cast<char>(metaCh));
            }
            changed = true;
            rdbuf = std_basic_ios_rdbuf(getIosBase(stream));
            metaCh = std_basic_streambuf_snextc(rdbuf);
        }
        iostate = 1U; /* ios_base::eofbit */
doneReading:
        if (changed) {
            goto applyState;
        }
    }
    iostate |= 2U; /* ios_base::failbit */

applyState:
    std_basic_ios_setstate(getIosBase(stream), iostate, false);
    rdbuf = std_basic_ios_rdbuf(getIosBase(stream));
    if (rdbuf != nullptr) {
        /* basic_streambuf::_Unlock() — vftable +0x10 */
        (*reinterpret_cast<void (**)(basic_streambuf *)>(
            *reinterpret_cast<uintptr_t *>(rdbuf) + 0x10))(rdbuf);
    }
    return stream;
}

/* [VA: 0x1404172a0 | MOBILeditForensic.exe.c:671180 | FUN_1404172a0]
 * Reconstructed: std::getline<char, std::char_traits<char>, std::allocator<char>>
 *                (2-argument '\n' overload)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL template instantiation)
 */
void stdGetlineNewline(basic_istream *stream, MsvcStdString *outStr)
{
    const int32_t vbOffset = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(stream) + 4);
    basic_ios *iosBase = reinterpret_cast<basic_ios *>(
        reinterpret_cast<char *>(stream) + vbOffset);
    const uint8_t newlineCh = std_basic_ios_widen(iosBase, '\n');
    stdGetlineWithDelim(stream, outStr, static_cast<uint32_t>(newlineCh));
}

/* [VA: 0x1404172e0 | MOBILeditForensic.exe.c:671193 | FUN_1404172e0]
 * Reconstructed: std::basic_stringstream<char>::basic_stringstream
 *                (move-from-std::string constructor, `mostDerivedFlag` = vbtable init)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL template instantiation)
 */
basic_iostream *ctorBasicStringstreamFromMovedString(basic_iostream *self,
                                                     MsvcStdString *movedStr,
                                                     uint32_t openMode,
                                                     int mostDerivedFlag)
{
    char *selfBytes = reinterpret_cast<char *>(self);
    if (mostDerivedFlag != 0) {
        *reinterpret_cast<const void **>(selfBytes)        = &DAT_141ced398;
        *reinterpret_cast<const void **>(selfBytes + 0x10) = &DAT_141ced3a0;
        std_basic_ios_ctor(reinterpret_cast<basic_ios *>(selfBytes + 0x98));
    }

    basic_streambuf *strBuf = reinterpret_cast<basic_streambuf *>(selfBytes + 0x18);
    std_basic_iostream_ctor(self, strBuf);

    const int32_t vbOff0 = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(selfBytes) + 4);
    *reinterpret_cast<const void **>(selfBytes + vbOff0) = std_basic_stringstream_vftable;

    const int32_t vbOff1 = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(selfBytes) + 4);
    *reinterpret_cast<int32_t *>(selfBytes + static_cast<intptr_t>(vbOff1) - 4) =
        vbOff1 - 0x98;

    std_basic_streambuf_ctor(strBuf);
    *reinterpret_cast<const void **>(strBuf) = std_basic_stringbuf_vftable;

    uint32_t bufState = (~openMode & 1U) << 2;
    uint32_t tmpState = bufState | 2U;
    if ((openMode & 2U) != 0) {
        tmpState = bufState;
    }
    bufState = tmpState | 8U;
    if ((openMode & 8U) == 0) {
        bufState = tmpState;
    }
    tmpState = bufState | 0x10U;
    if ((openMode & 4U) == 0) {
        tmpState = bufState;
    }

    uint32_t allocFlag = 0;
    if ((tmpState & 6U) == 6U) {
        *reinterpret_cast<uint64_t *>(selfBytes + 0x80) = 0;
        allocFlag = 0x20U;
    } else {
        const uint64_t strLen = movedStr->size;
        char          *bufPtr = nullptr;
        uint64_t       bufCap = 0;
        if (movedStr->capacity < 0x10ULL) {
            bufCap = 0x11ULL;
            bufPtr = static_cast<char *>(FUN_140e361a4(0x11));
            *reinterpret_cast<uint64_t *>(bufPtr)     =
                *reinterpret_cast<const uint64_t *>(movedStr->u.inline_buf);
            *reinterpret_cast<uint64_t *>(bufPtr + 8) =
                *reinterpret_cast<const uint64_t *>(movedStr->u.inline_buf + 8);
        } else {
            bufPtr = movedStr->u.heap_ptr;
            bufCap = movedStr->capacity + 1ULL;
        }
        movedStr->size            = 0;
        movedStr->capacity        = 0xF;
        movedStr->u.inline_buf[0] = '\0';

        *reinterpret_cast<char **>(selfBytes + 0x80) = bufPtr + strLen;
        char *pnext = ((tmpState & 0x18U) == 0) ? bufPtr : (bufPtr + strLen);
        std_basic_streambuf_setp(strBuf, bufPtr, pnext, bufPtr + bufCap);

        char *gend = ((tmpState & 4U) == 0)
                   ? *reinterpret_cast<char **>(selfBytes + 0x80)
                   : bufPtr;
        std_basic_streambuf_setg(strBuf, bufPtr, bufPtr, gend);
        allocFlag = 0x21U;
    }

    *reinterpret_cast<uint32_t *>(selfBytes + 0x88) = tmpState | allocFlag;
    return self;
}

/* [VA: 0x140417480 | MOBILeditForensic.exe.c:671271 | FUN_140417480]
 * Reconstructed: qunlocking::CAndroidDecryptRee::CAndroidDecryptRee
 *                (initializes m_dirCacheMap = shared_null, weak_ptr m_fsObj/m_fsCtrl
 *                 with _Weak++ from incoming shared_ptr<CFileSystem>, m_auxKeyHash =
 *                 shared_null, then releases incoming shared_ptr copy)
 * Original unit: AndroidDecryptRee.cpp (called from AndroidDecrypt.cpp:3866)
 */
CAndroidDecryptReeLayout *ctorAndroidDecryptRee(CAndroidDecryptReeLayout *self,
                                                longlong *fsSharedPtrByVal)
{
    self->m_dirCacheMap = static_cast<QMapDataBase *>(shared_null_exref);

    void *fsObj  = nullptr;
    void *fsCtrl = reinterpret_cast<void *>(fsSharedPtrByVal[1]);
    void *weakCtrl = nullptr;
    if (fsCtrl != nullptr) {
        fsObj = reinterpret_cast<void *>(fsSharedPtrByVal[0]);
        atomicIncAt(fsCtrl, 0x0C); /* QAtomicInt _Weak++ */
        weakCtrl = fsCtrl;
    }
    self->m_fsObj      = fsObj;
    self->m_fsCtrl     = weakCtrl;
    self->m_auxKeyHash = static_cast<QHashData *>(shared_null_exref);

    releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPtrByVal[1]));
    return self;
}

/* [VA: 0x140417520 | MOBILeditForensic.exe.c:671321 | FUN_140417520]
 * Reconstructed: std::bad_any_cast::bad_any_cast(const std::bad_any_cast&)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL exception copy-ctor)
 */
undefined8 *copyCtorBadAnyCast(undefined8 *self, const undefined8 *other)
{
    self[0] = reinterpret_cast<undefined8>(std_exception_vftable);
    self[1] = 0;
    self[2] = 0;
    __std_exception_copy(other + 1, self + 1);
    self[0] = reinterpret_cast<undefined8>(std_bad_any_cast_vftable);
    return self;
}

/* [VA: 0x140417560 | MOBILeditForensic.exe.c:671334 | FUN_140417560]
 * Reconstructed: std::bad_any_cast::bad_any_cast()
 * Original unit: AndroidDecryptRee.cpp (MSVC STL exception default ctor)
 */
undefined8 *ctorBadAnyCast(undefined8 *self)
{
    self[2] = 0;
    self[1] = reinterpret_cast<undefined8>("bad cast");
    self[0] = reinterpret_cast<undefined8>(std_bad_any_cast_vftable);
    return self;
}

/* [VA: 0x140417590 | MOBILeditForensic.exe.c:671345 | FUN_140417590]
 * Reconstructed: std::pair<std::string, std::string>::~pair
 * Original unit: AndroidDecryptRee.cpp (destroys `second` @ +0x20 then `first` @ +0x00)
 */
void dtorMsvcStringPair(SMsvcStringPair0x40 *pairObj)
{
    freeAndResetMsvcString(&pairObj->second);
    freeAndResetMsvcString(&pairObj->first);
}

/* [VA: 0x140417640 | MOBILeditForensic.exe.c:671382 | FUN_140417640]
 * Reconstructed: QHash<QString, SDirCacheEntry>::~QHash
 * Original unit: AndroidDecryptRee.cpp (Qt5 QHash dtor using node deleter FUN_1403edd10)
 */
void dtorQHashStringDirEntry(QHashData **hashPtr)
{
    QHashData *d = *hashPtr;
    const int refCount = *reinterpret_cast<const int *>(
        reinterpret_cast<const char *>(d) + 0x10);
    if (refCount != 0) {
        if (refCount == -1) {
            return;
        }
        if (atomicDecReturnOld(d, 0x10) != 1) {
            return;
        }
    }
    QHashData_free_helper(*hashPtr, FUN_1403edd10);
}

/* [VA: 0x140417690 | MOBILeditForensic.exe.c:671408 | FUN_140417690]
 * Reconstructed: std::basic_stringstream<char>::`vbase destructor' (or subobject dtor)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL stringstream destructor)
 */
void dtorBasicStringstreamSubobject(char *iosEndBase)
{
    char *streamStart = iosEndBase - 0x98;
    const int32_t vbOff0 = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(streamStart) + 4);
    *reinterpret_cast<const void **>(streamStart + vbOff0) =
        std_basic_stringstream_vftable;

    const int32_t vbOff1 = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(streamStart) + 4);
    *reinterpret_cast<int32_t *>(iosEndBase + static_cast<intptr_t>(vbOff1) - 0x9C) =
        vbOff1 - 0x98;

    FUN_140313f90(reinterpret_cast<basic_streambuf *>(iosEndBase - 0x80));
    std_basic_iostream_dtor(reinterpret_cast<basic_iostream *>(iosEndBase - 0x78));
}

/* [VA: 0x1404176f0 | MOBILeditForensic.exe.c:671426 | FUN_1404176f0]
 * Reconstructed: std::default_delete<filesystem_library::CFbeMetadataBlockDecryptor>::operator()
 * Original unit: AndroidDecryptRee.cpp (destroys 0x58-byte CFbeMetadataBlockDecryptor:
 *                2 MsvcStdStrings at +0x38 and +0x18, then operator delete)
 */
void deleteFbeMetadataBlockDecryptor(void **ptrSlot)
{
    char *obj = static_cast<char *>(*ptrSlot);
    if (obj == nullptr) {
        return;
    }
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x38));
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x18));
    thunk_FUN_140e3676c(obj);
}

/* [VA: 0x1404177c0 | MOBILeditForensic.exe.c:671469 | FUN_1404177c0]
 * Reconstructed: std::default_delete<filesystem_library::CFdeBlockDecryptor>::operator()
 * Original unit: AndroidDecryptRee.cpp (destroys 0x78-byte CFdeBlockDecryptor:
 *                3 MsvcStdStrings at +0x58, +0x38, +0x18, then operator delete)
 */
void deleteFdeBlockDecryptor(void **ptrSlot)
{
    char *obj = static_cast<char *>(*ptrSlot);
    if (obj == nullptr) {
        return;
    }
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x58));
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x38));
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x18));
    thunk_FUN_140e3676c(obj);
}

/* [VA: 0x1404178e0 | MOBILeditForensic.exe.c:671523 | FUN_1404178e0]
 * Reconstructed: std::default_delete<filesystem_library::CFdeMtkBlockDecryptor>::operator()
 * Original unit: AndroidDecryptRee.cpp (destroys 0x78-byte CFdeMtkBlockDecryptor:
 *                3 MsvcStdStrings at +0x58, +0x38, +0x18, then operator delete)
 */
void deleteFdeMtkBlockDecryptor(void **ptrSlot)
{
    char *obj = static_cast<char *>(*ptrSlot);
    if (obj == nullptr) {
        return;
    }
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x58));
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x38));
    freeAndResetMsvcString(reinterpret_cast<MsvcStdString *>(obj + 0x18));
    thunk_FUN_140e3676c(obj);
}

/* [VA: 0x140417a10 | MOBILeditForensic.exe.c:671577 | FUN_140417a10]
 * Reconstructed: std::basic_istream<char>::_Sentry_base::~_Sentry_base
 * Original unit: AndroidDecryptRee.cpp (unlocks rdbuf via vftable +0x10)
 */
void dtorIstreamSentryBase(basic_istream **sentryStreamSlot)
{
    basic_istream *is = *sentryStreamSlot;
    const int32_t vbOff = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(is) + 4);
    basic_streambuf *rdbuf = std_basic_ios_rdbuf(
        reinterpret_cast<basic_ios *>(reinterpret_cast<char *>(is) + vbOff));
    if (rdbuf != nullptr) {
        (*reinterpret_cast<void (**)(basic_streambuf *)>(
            *reinterpret_cast<uintptr_t *>(rdbuf) + 0x10))(rdbuf);
    }
}

/* [VA: 0x140417a60 | MOBILeditForensic.exe.c:671592 | FUN_140417a60]
 * Reconstructed: std::basic_istream<char>::sentry::~sentry
 * Original unit: AndroidDecryptRee.cpp (COMDAT twin of _Sentry_base dtor)
 */
void dtorIstreamSentry(basic_istream **sentryStreamSlot)
{
    basic_istream *is = *sentryStreamSlot;
    const int32_t vbOff = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(is) + 4);
    basic_streambuf *rdbuf = std_basic_ios_rdbuf(
        reinterpret_cast<basic_ios *>(reinterpret_cast<char *>(is) + vbOff));
    if (rdbuf != nullptr) {
        (*reinterpret_cast<void (**)(basic_streambuf *)>(
            *reinterpret_cast<uintptr_t *>(rdbuf) + 0x10))(rdbuf);
    }
}

/* [VA: 0x140417a90 | MOBILeditForensic.exe.c:671607 | FUN_140417a90]
 * Reconstructed: QHash<uint, QByteArray>::operator[](const uint &key)
 * Original unit: AndroidDecryptRee.cpp (Qt5 QHash mutable lookup/insert for
 *                CAndroidDecryptRee::m_auxKeyHash @ +0x18)
 */
QByteArray *qHashUintByteArrayIndex(QHashData **hashPtr, const uint32_t *keyPtr)
{
    QHashData *curData = *hashPtr;
    if (1U < *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(curData) + 0x10)) {
        QHashData *detached = QHashData_detach_helper(
            curData, &LAB_140418400, &LAB_1403edd00, 0x18, 8);
        const int oldRef = *reinterpret_cast<int *>(
            reinterpret_cast<char *>(*hashPtr) + 0x10);
        if (oldRef == 0 || (oldRef != -1 && atomicDecReturnOld(*hashPtr, 0x10) == 1)) {
            QHashData_free_helper(*hashPtr, &LAB_1403edd00);
        }
        *hashPtr = detached;
    }

    QHashData *d = *hashPtr;
    const uint32_t hashVal =
        *keyPtr ^ *reinterpret_cast<const uint32_t *>(reinterpret_cast<const char *>(d) + 0x24);
    QHashData **nodeSlot = hashPtr;

    const uint32_t numBuckets =
        *reinterpret_cast<const uint32_t *>(reinterpret_cast<const char *>(d) + 0x20);
    if (numBuckets != 0) {
        char *bucketsBase = *reinterpret_cast<char **>(reinterpret_cast<char *>(d) + 0x08);
        nodeSlot = reinterpret_cast<QHashData **>(
            bucketsBase + (static_cast<uint64_t>(hashVal) % numBuckets) * 8ULL);
        QHashData *node = *nodeSlot;
        while (node != d &&
               (hashVal != *reinterpret_cast<const uint32_t *>(reinterpret_cast<const char *>(node) + 0x08) ||
                *keyPtr != *reinterpret_cast<const uint32_t *>(reinterpret_cast<const char *>(node) + 0x0C))) {
            nodeSlot = reinterpret_cast<QHashData **>(node);
            node     = *nodeSlot;
        }
        node = *nodeSlot;
        if (node != d) {
            return reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(node) + 0x10);
        }
    }

    const int32_t sizeVal =
        *reinterpret_cast<const int32_t *>(reinterpret_cast<const char *>(d) + 0x14);
    if (static_cast<int32_t>(numBuckets) <= sizeVal) {
        const int16_t numBits =
            *reinterpret_cast<const int16_t *>(reinterpret_cast<const char *>(d) + 0x1E);
        QHashData_rehash(d, static_cast<int>(numBits) + 1);
        nodeSlot = reinterpret_cast<QHashData **>(
            qHashUintByteArrayFindNode(reinterpret_cast<longlong *>(hashPtr),
                                       reinterpret_cast<const int *>(keyPtr),
                                       hashVal));
    }

    QByteArray emptyBa;
    QByteArray_ctor_empty(&emptyBa);
    QHashData *newNode = QHashData_allocateNode(*hashPtr, 8);
    *reinterpret_cast<QHashData **>(newNode) = *nodeSlot;
    *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(newNode) + 0x08) = hashVal;
    *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(newNode) + 0x0C) = *keyPtr;
    QByteArray_ctor_copy(reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(newNode) + 0x10),
                         &emptyBa);
    *nodeSlot = newNode;
    *reinterpret_cast<int32_t *>(reinterpret_cast<char *>(*hashPtr) + 0x14) += 1;
    QByteArray_dtor(&emptyBa);

    return reinterpret_cast<QByteArray *>(reinterpret_cast<char *>(newNode) + 0x10);
}

/* [VA: 0x140417c10 | MOBILeditForensic.exe.c:671672 | FUN_140417c10]
 * Reconstructed: std::basic_stringstream<char>::`vbase destructor' (complete dtor)
 * Original unit: AndroidDecryptRee.cpp (MSVC STL stringstream complete dtor)
 */
void dtorBasicStringstreamComplete(longlong *streamBase)
{
    char      *baseBytes = reinterpret_cast<char *>(streamBase);
    basic_ios *iosPart   = reinterpret_cast<basic_ios *>(baseBytes + 0x98);

    const int32_t vbOff0 = *reinterpret_cast<const int32_t *>(
        static_cast<uintptr_t>(streamBase[0]) + 4);
    *reinterpret_cast<const void **>(reinterpret_cast<char *>(iosPart) + vbOff0 - 0x98) =
        std_basic_stringstream_vftable;

    const int32_t vbOff1 = *reinterpret_cast<const int32_t *>(
        static_cast<uintptr_t>(streamBase[0]) + 4);
    *reinterpret_cast<int32_t *>(reinterpret_cast<char *>(iosPart) + vbOff1 - 0x9C) =
        vbOff1 - 0x98;

    FUN_140313f90(reinterpret_cast<basic_streambuf *>(streamBase + 3));
    std_basic_iostream_dtor(reinterpret_cast<basic_iostream *>(streamBase + 4));
    std_basic_ios_dtor(iosPart);
}

/* [VA: 0x140417c6c | MOBILeditForensic.exe.c:671691 | FUN_140417c6c]
 * Reconstructed: [thunk]:std::basic_stringstream<char>::`vector deleting destructor'`vtordisp'
 * Original unit: AndroidDecryptRee.cpp (MSVC vtordisp adjustor thunk -> FUN_140417cc0)
 */
void vtordispThunkStringstreamDeletingDtor(char *vtordispPtr, uint32_t flags)
{
    const int32_t disp = *reinterpret_cast<const int32_t *>(vtordispPtr - 4);
    scalarDeletingDtorStringstream(reinterpret_cast<basic_ios *>(vtordispPtr - disp), flags);
}

/* [FID Helper | MOBILeditForensic.exe.c:671700]
 * Library Function — Single Match: MRECmpImpl::`scalar deleting destructor'(uint)
 * Original unit: AndroidDecryptRee.cpp (COMDAT scalar deleting dtor destroying
 *                QStringList / QList member at +0x08 via FUN_14010aaa0)
 */
void *mreCmpImplScalarDeletingDtor(MRECmpImpl *self, uint32_t flags)
{
    FUN_14010aaa0(reinterpret_cast<char *>(self) + 0x08);
    if ((flags & 1U) != 0) {
        thunk_FUN_140e3676c(self);
    }
    return self;
}

/* [VA: 0x140417cc0 | MOBILeditForensic.exe.c:671717 | FUN_140417cc0]
 * Reconstructed: std::basic_stringstream<char>::`scalar deleting destructor'
 * Original unit: AndroidDecryptRee.cpp (MSVC STL stringstream deleting dtor)
 */
basic_ios *scalarDeletingDtorStringstream(basic_ios *iosBase, uint32_t flags)
{
    char *iosBytes    = reinterpret_cast<char *>(iosBase);
    char *streamStart = iosBytes - 0x98;

    const int32_t vbOff0 = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(streamStart) + 4);
    *reinterpret_cast<const void **>(iosBytes + vbOff0 - 0x98) =
        std_basic_stringstream_vftable;

    const int32_t vbOff1 = *reinterpret_cast<const int32_t *>(
        *reinterpret_cast<const uintptr_t *>(streamStart) + 4);
    *reinterpret_cast<int32_t *>(iosBytes + vbOff1 - 0x9C) = vbOff1 - 0x98;

    FUN_140313f90(reinterpret_cast<basic_streambuf *>(iosBytes - 0x80));
    std_basic_iostream_dtor(reinterpret_cast<basic_iostream *>(iosBytes - 0x78));
    std_basic_ios_dtor(iosBase);

    if ((flags & 1U) != 0) {
        thunk_FUN_140e3676c(streamStart);
    }
    return reinterpret_cast<basic_ios *>(streamStart);
}

/* [VA: 0x140417d60 | MOBILeditForensic.exe.c:671735 | FUN_140417d60]
 * Reconstructed: std::bad_any_cast::`scalar deleting destructor'
 * Original unit: AndroidDecryptRee.cpp (MSVC STL exception deleting dtor)
 */
undefined8 *scalarDeletingDtorBadAnyCast(undefined8 *self, uint64_t flags)
{
    self[0] = reinterpret_cast<undefined8>(std_exception_vftable);
    __std_exception_destroy(self + 1);
    if ((flags & 1ULL) != 0) {
        thunk_FUN_140e3676c(self);
    }
    return self;
}

/* [VA: 0x140417db0 | MOBILeditForensic.exe.c:671748 | FUN_140417db0]
 * Reconstructed: std::_Throw_bad_any_cast
 * Original unit: AndroidDecryptRee.cpp (constructs std::bad_any_cast and throws)
 */
[[noreturn]] void throwBadAnyCast(void)
{
    undefined8 excObj[3] = { 0, 0, 0 };
    ctorBadAnyCast(excObj); /* FUN_140417560 */
    // WARNING: Subroutine does not return
    _CxxThrowException(excObj, &DAT_1434a2510);
}

/* [VA: 0x140417de0 | MOBILeditForensic.exe.c:671765 | FUN_140417de0]
 * Reconstructed: std::vector<SMsvcStringPair0x40>::_Xlength
 * Original unit: AndroidDecryptRee.cpp
 */
[[noreturn]] void throwVectorTooLongRee(void)
{
    // WARNING: Subroutine does not return
    std::_Xlength_error("vector too long");
}

/* ============================================================================
 * RANGE 3B — Core CAndroidDecryptRee Methods & QMap / QHash Helpers
 *            VA Range: 0x140417e00 .. 0x1404192c0 (20 VA markers)
 *            EVIDENCE: 6 QMessageLogger literals naming:
 *              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
 *              at lines 106 (0x6a), 198 (0xc6), 215 (0xd7), 231 (0xe7),
 *              247 (0xf7), and 254 (0xfe).
 * ============================================================================ */

/* [VA: 0x140417e00 | MOBILeditForensic.exe.c:671774 | FUN_140417e00]
 * Reconstructed: qunlocking::CAndroidDecryptRee::appendAndInstallUfsKeys
 * Original unit: AndroidDecryptRee.cpp
 * Ghidra: appends `ufsKeysChunk` onto `m_auxKeyHash[DAT_141ced2c4]` (+0x18),
 *   locks `weak_ptr<CFileSystem>` via `FUN_140418d70`, installs the updated
 *   UFS inline-crypto key table into the filesystem via `FUN_1403a5b60`, and
 *   destroys the by-value `ufsKeysChunk`.
 */
void appendAndInstallUfsKeys(longlong reeBase, QByteArray *ufsKeysChunk)
{
    QHashData **auxHashSlot = reinterpret_cast<QHashData **>(reeBase + 0x18);
    QByteArray *existingSlot = qHashUintByteArrayIndex(auxHashSlot, &DAT_141ced2c4);

    QByteArray combinedKeys;
    QByteArray_ctor_copy(&combinedKeys, existingSlot);
    QByteArray_append(&combinedKeys, ufsKeysChunk);

    existingSlot = qHashUintByteArrayIndex(auxHashSlot, &DAT_141ced2c4);
    QByteArray_assign(existingSlot, &combinedKeys);

    undefined8 fsSharedPair[2] = { 0, 0 };
    lockFileSystemWeakPtr(reeBase, fsSharedPair); /* FUN_140418d70 */
    const longlong fsPtr = FUN_14019fd10(fsSharedPair);
    FUN_1403a5b60(fsPtr, &combinedKeys);
    releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));

    QByteArray_dtor(&combinedKeys);
    QByteArray_dtor(ufsKeysChunk);
}

/* [VA: 0x140417ef0 | MOBILeditForensic.exe.c:671821 | FUN_140417ef0]
 * Reconstructed: QMap<SDirCacheKey, QHash<QString, SDirCacheEntry>>::clear
 * Original unit: AndroidDecryptRee.cpp
 */
void qMapDirCacheClear(QMapDataBase **mapSlot)
{
    resetQMapToSharedNull(mapSlot);
}

/* [VA: 0x140417fa0 | MOBILeditForensic.exe.c:671867 | FUN_140417fa0]
 * Reconstructed: QMapNode<SDirCacheKey, QHash<QString, SDirCacheEntry>>::copy
 * Original unit: AndroidDecryptRee.cpp (recursive red-black tree clone)
 */
QMapNodeBase *qMapCloneSubtree(Color *srcNode, QMapDataBase *dstMapData)
{
    QMapNodeBase *cloned = qMapCreateDirCacheNode(
        dstMapData,
        reinterpret_cast<const uint32_t *>(srcNode + 6),
        reinterpret_cast<const longlong *>(srcNode + 10),
        nullptr,
        false);
    QMapNodeBase_setColor(cloned, (*srcNode) & 1U);

    Color *leftSrc = *reinterpret_cast<Color **>(srcNode + 2);
    if (leftSrc == nullptr) {
        *reinterpret_cast<QMapNodeBase **>(reinterpret_cast<char *>(cloned) + 0x08) = nullptr;
    } else {
        QMapNodeBase *leftClone = qMapCloneSubtree(leftSrc, dstMapData);
        *reinterpret_cast<QMapNodeBase **>(reinterpret_cast<char *>(cloned) + 0x08) = leftClone;
        QMapNodeBase_setParent(leftClone, cloned);
    }

    Color *rightSrc = *reinterpret_cast<Color **>(srcNode + 4);
    if (rightSrc != nullptr) {
        QMapNodeBase *rightClone = qMapCloneSubtree(rightSrc, dstMapData);
        *reinterpret_cast<QMapNodeBase **>(reinterpret_cast<char *>(cloned) + 0x10) = rightClone;
        QMapNodeBase_setParent(rightClone, cloned);
        return cloned;
    }
    *reinterpret_cast<QMapNodeBase **>(reinterpret_cast<char *>(cloned) + 0x10) = nullptr;
    return cloned;
}

/* [VA: 0x140418060 | MOBILeditForensic.exe.c:671895 | FUN_140418060]
 * Reconstructed: QMapData<SDirCacheKey, QHash<QString, SDirCacheEntry>>::createNode
 * Original unit: AndroidDecryptRee.cpp (allocates 0x30-byte QMap node:
 *                key = {int rootId @ +0x18, QStringList @ +0x20},
 *                value = QHash<QString, SDirCacheEntry> @ +0x28)
 */
QMapNodeBase *qMapCreateDirCacheNode(QMapDataBase *mapData,
                                     const uint32_t *keyStruct,
                                     const longlong *valHashPtr,
                                     QMapNodeBase *parent,
                                     bool leftChild)
{
    QMapNodeBase *node = QMapDataBase_createNode(mapData, 0x30, 8, parent, leftChild);
    char *nodeBytes = reinterpret_cast<char *>(node);

    *reinterpret_cast<uint32_t *>(nodeBytes + 0x18) = keyStruct[0];
    FUN_140109840(reinterpret_cast<QListData *>(nodeBytes + 0x20),
                  reinterpret_cast<const QListData *>(keyStruct + 2));

    longlong *valSlot = reinterpret_cast<longlong *>(nodeBytes + 0x28);
    const longlong hashD = *valHashPtr;
    *valSlot = hashD;

    const int refVal = *reinterpret_cast<const int *>(static_cast<uintptr_t>(hashD) + 0x10);
    if (1U < static_cast<uint32_t>(refVal + 1)) {
        atomicIncAt(reinterpret_cast<void *>(static_cast<uintptr_t>(hashD)), 0x10);
    }

    const uint8_t sharableByte =
        *reinterpret_cast<const uint8_t *>(static_cast<uintptr_t>(*valSlot) + 0x28);
    const uint32_t curRef =
        *reinterpret_cast<const uint32_t *>(static_cast<uintptr_t>(*valSlot) + 0x10);
    if ((sharableByte & 1U) == 0 && 1U < curRef) {
        qHashStringEntryDetach(valSlot); /* FUN_140418380 */
    }
    return node;
}

/* [VA: 0x140418100 | MOBILeditForensic.exe.c:671924 | FUN_140418100]
 * Reconstructed: qunlocking::CAndroidDecryptRee::loadFdeCryptoFooter
 * Original unit: AndroidDecryptRee.cpp
 * Ghidra: queries fstab/encryption option pairs via `FUN_14041a850`; scans for
 *   key `"CRYPTO_FOOTER"` (length > 12: first 8 bytes + `0xB9A0B0ABAFA6ADBD == 0`
 *   <=> `0x465F4F5450595243` = `"CRYPTO_F"`, next 4 bytes `0x45544F4F` = `"OOTE"`,
 *   13th byte `0x52` = `'R'`); if found, reads raw footer bytes into `outFooter`
 *   via `FUN_14041bb10`, frees vector, and returns `outFooter`; otherwise
 *   destroys all pairs and returns an empty `MsvcStdString`.
 */
MsvcStdString *loadFdeCryptoFooter(void *reePtr,
                                   MsvcStdString *outFooter,
                                   uint64_t arg3,
                                   uint64_t arg4)
{
    SMsvcStringPairVector optVec = { nullptr, nullptr, nullptr };
    FUN_14041a850(reePtr, &optVec, arg3, arg4);

    for (SMsvcStringPair0x40 *it = optVec.begin; it != optVec.end; ++it) {
        const char *keyData = msvcStringConstDataPtr(&it->first);
        if (0xCULL < it->first.size) {
            const uint64_t w0 = *reinterpret_cast<const uint64_t *>(keyData);
            const uint32_t w1 = *reinterpret_cast<const uint32_t *>(keyData + 8);
            const uint8_t  b12 = static_cast<uint8_t>(keyData[12]);

            /* Arithmetic comparison matching `"CRYPTO_FOOTER"` prefix (13 bytes). */
            uint64_t diff = w0 + 0xB9A0B0ABAFA6ADBDULL; /* == 0 iff w0 == "CRYPTO_F" LE */
            if (diff == 0 && (diff = static_cast<uint64_t>(w1) - 0x45544F4FULL) == 0) {
                diff = static_cast<uint64_t>(b12) - 0x52ULL; /* 'R' */
            }
            if (diff == 0) {
                FUN_14041bb10(reePtr, outFooter, &it->second, optVec.begin);
                if (optVec.begin == nullptr) {
                    return outFooter;
                }
                FUN_140416c20(optVec.begin, optVec.end);
                void *rawPtr   = optVec.begin;
                void *blockPtr = rawPtr;
                const uint64_t allocBytes =
                    static_cast<uint64_t>(reinterpret_cast<char *>(optVec.capEnd) -
                                          reinterpret_cast<char *>(rawPtr)) &
                    ~static_cast<uint64_t>(0x3FULL);
                if (allocBytes >= 0x1000ULL) {
                    blockPtr = *reinterpret_cast<void **>(static_cast<char *>(rawPtr) - 8);
                    if (static_cast<uint64_t>(static_cast<char *>(rawPtr) - 8 -
                                              static_cast<char *>(blockPtr)) >= 0x20ULL) {
                        // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                    }
                }
                thunk_FUN_140e3676c(blockPtr);
                return outFooter;
            }
        }
    }

    if (optVec.begin != nullptr) {
        for (SMsvcStringPair0x40 *it = optVec.begin; it != optVec.end; ++it) {
            freeAndResetMsvcString(&it->second);
            freeAndResetMsvcString(&it->first);
        }
        void *rawPtr   = optVec.begin;
        void *blockPtr = rawPtr;
        const uint64_t allocBytes =
            static_cast<uint64_t>(reinterpret_cast<char *>(optVec.capEnd) -
                                  reinterpret_cast<char *>(rawPtr)) &
            ~static_cast<uint64_t>(0x3FULL);
        if ((0xFFFULL < allocBytes) &&
            (blockPtr = *reinterpret_cast<void **>(static_cast<char *>(rawPtr) - 8),
             0x1FULL < static_cast<uint64_t>(static_cast<char *>(rawPtr) - 8 -
                                             static_cast<char *>(blockPtr)))) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(blockPtr);
    }

    initEmptyMsvcString(outFooter);
    return outFooter;
}

/* [VA: 0x140418330 | MOBILeditForensic.exe.c:672015 | FUN_140418330]
 * Reconstructed: std::allocator<SMsvcStringPair0x40>::deallocate
 * Original unit: AndroidDecryptRee.cpp (deallocates `count * 0x40` bytes)
 */
void deallocateMsvcStringPairBuffer(void * /*allocSelf*/, void *ptr, int64_t count)
{
    void *blockPtr = ptr;
    const uint64_t byteSize = static_cast<uint64_t>(count) << 6;
    if ((0xFFFULL < byteSize) &&
        (blockPtr = *reinterpret_cast<void **>(static_cast<char *>(ptr) - 8),
         0x1FULL < static_cast<uint64_t>(static_cast<char *>(ptr) - 8 -
                                         static_cast<char *>(blockPtr)))) {
        // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(blockPtr);
}

/* [VA: 0x140418380 | MOBILeditForensic.exe.c:672033 | FUN_140418380]
 * Reconstructed: QHash<QString, SDirCacheEntry>::detach_helper
 * Original unit: AndroidDecryptRee.cpp (node size = 0x38, align = 8)
 */
void qHashStringEntryDetach(longlong *hashPtr)
{
    QHashData *oldData = reinterpret_cast<QHashData *>(*hashPtr);
    QHashData *newData = QHashData_detach_helper(
        oldData, qHashStringEntryCopyNode, FUN_1403edd10, 0x38, 8);

    const int oldRef = *reinterpret_cast<const int *>(
        reinterpret_cast<const char *>(oldData) + 0x10);
    if (oldRef == 0 || (oldRef != -1 && atomicDecReturnOld(oldData, 0x10) == 1)) {
        QHashData_free_helper(oldData, FUN_1403edd10);
    }
    *hashPtr = reinterpret_cast<longlong>(newData);
}

/* [VA: 0x140418430 | MOBILeditForensic.exe.c:672059 | FUN_140418430]
 * Reconstructed: QHash<QString, SDirCacheEntry>::duplicateNode
 * Original unit: AndroidDecryptRee.cpp (copies 0x38-byte QHash node:
 *                hash @ +0x08, QString key @ +0x10, int64+int32 @ +0x18/+0x20,
 *                and std::shared_ptr pair @ +0x28/+0x30 with _Uses++)
 */
void qHashStringEntryCopyNode(longlong srcNode, undefined8 *dstNode)
{
    const char *srcBytes = reinterpret_cast<const char *>(static_cast<uintptr_t>(srcNode));
    dstNode[0] = 0;
    *reinterpret_cast<uint32_t *>(dstNode + 1) =
        *reinterpret_cast<const uint32_t *>(srcBytes + 0x08);
    QString_ctor_copy(reinterpret_cast<QString *>(dstNode + 2),
                      reinterpret_cast<const QString *>(srcBytes + 0x10));
    dstNode[3] = *reinterpret_cast<const undefined8 *>(srcBytes + 0x18);
    *reinterpret_cast<uint32_t *>(dstNode + 4) =
        *reinterpret_cast<const uint32_t *>(srcBytes + 0x20);
    dstNode[5] = 0;
    dstNode[6] = 0;

    void *ctrl = *reinterpret_cast<void *const *>(srcBytes + 0x30);
    if (ctrl != nullptr) {
        atomicIncAt(ctrl, 0x08); /* QAtomicInt _Uses++ */
    }
    dstNode[5] = *reinterpret_cast<const undefined8 *>(srcBytes + 0x28);
    dstNode[6] = *reinterpret_cast<const undefined8 *>(srcBytes + 0x30);
}

/* [VA: 0x1404184b0 | MOBILeditForensic.exe.c:672086 | FUN_1404184b0]
 * Reconstructed: qunlocking::CAndroidDecryptRee::detectEncryptionType
 * Original unit: AndroidDecryptRee.cpp
 * Ghidra: locks `weak_ptr<CFileSystem>`, queries `FUN_1403ab800(fsPtr)`, and
 *   maps `{1 -> 1 (FDE), 2 -> 2 (FBE), 3 -> 3 (FBE + metadata), else -> 0}`.
 */
int detectEncryptionType(longlong reeBase)
{
    undefined8 fsSharedPair[2] = { 0, 0 };
    lockFileSystemWeakPtr(reeBase, fsSharedPair); /* FUN_140418d70 */
    const longlong fsPtr = FUN_14019fd10(fsSharedPair);
    const int rawEncType = FUN_1403ab800(fsPtr);
    releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));

    if (rawEncType != 0) {
        if (rawEncType == 1) {
            return 1;
        }
        if (rawEncType == 2) {
            return 2;
        }
        if (rawEncType == 3) {
            return 3;
        }
    }
    return 0;
}

/* [VA: 0x140418580 | MOBILeditForensic.exe.c:672134 | FUN_140418580]
 * Reconstructed: qunlocking::CAndroidDecryptRee::transformKirinFbe2MasterKey
 * Original unit: AndroidDecryptRee.cpp (QMessageLogger lines 247 = 0xf7, 254 = 0xfe)
 * Ghidra: invokes `tee->transformFscryptKey` (vft[2], +0x10) on `inMasterKey`
 *   to obtain the transformed Huawei Kirin FBE2 key + UFS slot key (`scratchBuf`);
 *   locates or appends the UFS slot key in `m_auxKeyHash[DAT_141ced2c4]` (stride =
 *   `ufsSlotKey.size()`), writes the 1-byte UFS slot index into the last byte of
 *   the returned `outKey`, and logs `qWarning` on transform or size failure.
 */
MsvcStdString *transformKirinFbe2MasterKey(longlong reeBase,
                                           MsvcStdString *outKey,
                                           CAndroidDecryptTee *tee,
                                           MsvcStdString *inMasterKey)
{
    SFscryptTransformIo ioBlock;
    ioBlock.inData = msvcStringConstDataPtr(inMasterKey);
    ioBlock.inSize = inMasterKey->size;
    initEmptyMsvcString(&ioBlock.outKey);
    initEmptyMsvcString(&ioBlock.scratchBuf);

    /* Virtual call: tee vftable +0x10 = transformFscryptKey(tee, &ioBlock) */
    bool (*vftTransform)(CAndroidDecryptTee *, void *) =
        *reinterpret_cast<bool (**)(CAndroidDecryptTee *, void *)>(
            *reinterpret_cast<uintptr_t *>(tee) + 0x10);

    if (!vftTransform(tee, &ioBlock)) {
        /* QMessageLogger — AndroidDecryptRee.cpp:247 (0xf7), QtMsgType 2 */
        qWarning() << "Fscrypt key transform failed";
        initEmptyMsvcString(outKey);
        freeAndResetMsvcString(&ioBlock.scratchBuf);
        freeAndResetMsvcString(&ioBlock.outKey);
        return outKey;
    }

    QByteArray ufsSlotKey = QByteArray_fromStdString(ioBlock.scratchBuf);
    QByteArray *storedTablePtr = qHashUintByteArrayIndex(
        reinterpret_cast<QHashData **>(reeBase + 0x18), &DAT_141ced2c4);
    QByteArray ufsKeyTable;
    QByteArray_ctor_copy(&ufsKeyTable, storedTablePtr);

    const int slotKeyLen = QByteArray_size(&ufsSlotKey);
    const int tableLen   = QByteArray_size(&ufsKeyTable);

    if (slotKeyLen != 0 && (tableLen % slotKeyLen) == 0) {
        int slotIndex  = 0;
        int byteOffset = 0;
        if (0 < tableLen) {
            int curIdx = 0;
            do {
                slotIndex = curIdx;
                QByteArray candidateSlice = QByteArray_mid(&ufsKeyTable, byteOffset, slotKeyLen);
                const int sliceLen = QByteArray_size(&candidateSlice);
                bool matched = false;
                if (sliceLen == slotKeyLen) {
                    matched = (memcmp(QByteArray_constData(&candidateSlice),
                                      QByteArray_constData(&ufsSlotKey),
                                      static_cast<size_t>(sliceLen)) == 0);
                }
                QByteArray_dtor(&candidateSlice);
                if (matched) {
                    break;
                }
                byteOffset += slotKeyLen;
                slotIndex = curIdx + 1;
                curIdx    = slotIndex;
            } while (byteOffset < tableLen);
        }

        /* If `ufsSlotKey` was not found in `ufsKeyTable`, append and install it. */
        if ((slotIndex + 1) * slotKeyLen != tableLen) {
            QByteArray chunkCopy;
            QByteArray_ctor_copy(&chunkCopy, &ufsSlotKey);
            appendAndInstallUfsKeys(reeBase, &chunkCopy); /* FUN_140417e00 */
        }

        /* Copy `ioBlock.outKey` into `outKey` and stamp `slotIndex` into its last byte. */
        const uint64_t outLen = ioBlock.outKey.size;
        const char *srcData   = msvcStringConstDataPtr(&ioBlock.outKey);
        if (0x7FFFFFFFFFFFFFFFULL < outLen) {
            // WARNING: Subroutine does not return
            FUN_1400e7ad0();
        }

        initEmptyMsvcString(outKey);
        if (outLen < 0x10ULL) {
            memcpy(outKey->u.inline_buf, srcData, 16);
            outKey->size     = outLen;
            outKey->capacity = 0xF;
        } else {
            uint64_t newCap = outLen | 0xFULL;
            char    *dstBuf = nullptr;
            if (newCap < 0x8000000000000000ULL) {
                if (newCap < 0x16ULL) {
                    newCap = 0x16ULL;
                }
                const uint64_t allocLen = newCap + 1ULL;
                if (allocLen != 0) {
                    if (0xFFFULL < allocLen) {
                        const uint64_t rawLen = newCap + 0x28ULL;
                        if (rawLen <= allocLen) {
                            // WARNING: Subroutine does not return
                            FUN_1400eab20();
                        }
                        void *rawBlock = FUN_140e361a4(static_cast<size_t>(rawLen));
                        if (rawBlock == nullptr) {
                            // WARNING: Subroutine does not return
                            _invalid_parameter_noinfo_noreturn();
                        }
                        uintptr_t aligned = (reinterpret_cast<uintptr_t>(rawBlock) + 0x27U) &
                                            ~static_cast<uintptr_t>(0x1FU);
                        reinterpret_cast<void **>(aligned)[-1] = rawBlock;
                        dstBuf = reinterpret_cast<char *>(aligned);
                    } else {
                        dstBuf = static_cast<char *>(FUN_140e361a4(static_cast<size_t>(allocLen)));
                    }
                }
            } else {
                newCap = 0x7FFFFFFFFFFFFFFFULL;
                void *rawBlock = FUN_140e361a4(static_cast<size_t>(0x8000000000000027ULL));
                if (rawBlock == nullptr) {
                    // WARNING: Subroutine does not return
                    _invalid_parameter_noinfo_noreturn();
                }
                uintptr_t aligned =
                    (reinterpret_cast<uintptr_t>(rawBlock) + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
                reinterpret_cast<void **>(aligned)[-1] = rawBlock;
                dstBuf = reinterpret_cast<char *>(aligned);
            }
            outKey->u.heap_ptr = dstBuf;
            outKey->size       = outLen;
            outKey->capacity   = newCap;
            memcpy(dstBuf, srcData, static_cast<size_t>(outLen + 1ULL));
        }

        msvcStringDataPtr(outKey)[outLen - 1ULL] = static_cast<char>(slotIndex);

        QByteArray_dtor(&ufsKeyTable);
        QByteArray_dtor(&ufsSlotKey);
        freeAndResetMsvcString(&ioBlock.scratchBuf);
        freeAndResetMsvcString(&ioBlock.outKey);
        return outKey;
    }

    /* QMessageLogger — AndroidDecryptRee.cpp:254 (0xfe), QtMsgType 2 */
    qWarning() << "Invalid ufs keys size";
    initEmptyMsvcString(outKey);
    QByteArray_dtor(&ufsKeyTable);
    QByteArray_dtor(&ufsSlotKey);
    freeAndResetMsvcString(&ioBlock.scratchBuf);
    freeAndResetMsvcString(&ioBlock.outKey);
    return outKey;
}

/* [VA: 0x140418a50 | MOBILeditForensic.exe.c:672375 | FUN_140418a50]
 * Reconstructed: qunlocking::CAndroidDecryptRee::getFileSizeByPath
 * Original unit: AndroidDecryptRee.cpp (called from AndroidDecryptOperations / Ree)
 * Ghidra: converts std::string path to QString, splits path components via
 *   `FUN_14059d840`, resolves directory entry via `FUN_14041af70(this, 0, parts)`,
 *   locks `weak_ptr<CFileSystem>`, reads file stat struct via `FUN_140bbb500`,
 *   extracts 64-bit size/attribute at `+0x20`, and cleans up temporaries.
 */
uint64_t getFileSizeByPath(CAndroidDecryptReeLayout *self, const MsvcStdString *stdPath)
{
    struct SResolvedDirEntry {
        int64_t  inodeOrId;  /* +0x00 */
        uint32_t entryFlags; /* +0x08 */
        uint32_t pad0C;      /* +0x0C */
        void    *entryObj;   /* +0x10 */
        void    *entryCtrl;  /* +0x18 */
    };

    QString pathQStr = QString_fromStdString(*stdPath);
    undefined8 splitResult[2] = { 0, 0 };
    QListData *pathParts = FUN_14059d840(splitResult, &pathQStr);
    QHashData *foundEntryRaw = FUN_14041af70(self, 0, pathParts);
    const char *entryBytes = reinterpret_cast<const char *>(foundEntryRaw);

    SResolvedDirEntry resolved;
    resolved.inodeOrId  = *reinterpret_cast<const int64_t *>(entryBytes);
    resolved.entryFlags = *reinterpret_cast<const uint32_t *>(entryBytes + 0x08);
    resolved.pad0C      = 0;
    void *entryCtrl     = *reinterpret_cast<void *const *>(entryBytes + 0x18);
    if (entryCtrl != nullptr) {
        atomicIncAt(entryCtrl, 0x08); /* QAtomicInt _Uses++ */
    }
    resolved.entryObj  = *reinterpret_cast<void *const *>(entryBytes + 0x10);
    resolved.entryCtrl = entryCtrl;

    QString_dtor(reinterpret_cast<QString *>(&splitResult[1]));
    FUN_14010aaa0(&splitResult[0]);
    QString_dtor(&pathQStr);

    undefined8 fsSharedPair[2] = { 0, 0 };
    lockFileSystemWeakPtr(reinterpret_cast<longlong>(self), fsSharedPair); /* FUN_140418d70 */
    void *fsPtr = reinterpret_cast<void *>(static_cast<uintptr_t>(FUN_14019fd10(fsSharedPair)));

    struct SFileStatResult {
        uint64_t  qstrSlot;      /* +0x00: QString */
        uint64_t  dtSlot0;       /* +0x08: QDateTime */
        uint64_t  dtSlot1;       /* +0x10: QDateTime */
        uint64_t  dtSlot2[2];    /* +0x18..+0x27: QDateTime + uint64 size @ +0x20 */
        uint64_t  qbaSlot[2];    /* +0x28..+0x37: QByteArray */
        void     *xattrTree[3];  /* +0x38..+0x4F: std::_Tree head */
    } statBuf = {};

    const longlong statAddr = FUN_140bbb500(fsPtr, &statBuf, &resolved, '\x01');
    const uint64_t fileSize =
        *reinterpret_cast<const uint64_t *>(static_cast<uintptr_t>(statAddr) + 0x20);

    if (statBuf.xattrTree[0] != nullptr) {
        void *rootChild = *reinterpret_cast<void **>(
            static_cast<char *>(statBuf.xattrTree[0]) + 8);
        FUN_14014ff90(statBuf.xattrTree, statBuf.xattrTree, rootChild);
        thunk_FUN_140e3676c(statBuf.xattrTree[0]);
    }
    QByteArray_dtor(reinterpret_cast<QByteArray *>(&statBuf.qbaSlot[0]));
    QDateTime_dtor(reinterpret_cast<QDateTime *>(&statBuf.dtSlot2[0]));
    QDateTime_dtor(reinterpret_cast<QDateTime *>(&statBuf.dtSlot1));
    QDateTime_dtor(reinterpret_cast<QDateTime *>(&statBuf.dtSlot0));
    QString_dtor(reinterpret_cast<QString *>(&statBuf.qstrSlot));

    releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));
    releaseStdRefCountBlock(resolved.entryCtrl);
    return fileSize;
}

/* [VA: 0x140418bf0 | MOBILeditForensic.exe.c:672470 | FUN_140418bf0]
 * Reconstructed: QHash<uint, QByteArray>::findNode
 * Original unit: AndroidDecryptRee.cpp
 */
longlong *qHashUintByteArrayFindNode(longlong *hashPtr, const int *keyPtr, uint32_t hashVal)
{
    longlong *d = reinterpret_cast<longlong *>(*hashPtr);
    const uint32_t numBuckets = *reinterpret_cast<const uint32_t *>(d + 4);
    if (numBuckets != 0) {
        const uint64_t bucketIdx = static_cast<uint64_t>(hashVal) % numBuckets;
        longlong *slot = reinterpret_cast<longlong *>(
            static_cast<uintptr_t>(d[1]) + bucketIdx * 8ULL);
        longlong *cur = reinterpret_cast<longlong *>(*slot);
        while (cur != d &&
               (hashVal != *reinterpret_cast<const uint32_t *>(cur + 1) ||
                *keyPtr != *reinterpret_cast<const int *>(reinterpret_cast<const char *>(cur) + 0x0C))) {
            slot = cur;
            cur  = reinterpret_cast<longlong *>(*cur);
        }
        return slot;
    }
    return hashPtr;
}

/* [VA: 0x140418c50 | MOBILeditForensic.exe.c:672497 | FUN_140418c50]
 * Reconstructed: QHash<QString, SDirCacheEntry>::findNode
 * Original unit: AndroidDecryptRee.cpp
 */
longlong *qHashStringEntryFindNode(longlong *hashPtr, const QString *keyStr, uint32_t hashVal)
{
    const longlong d = *hashPtr;
    const uint32_t numBuckets =
        *reinterpret_cast<const uint32_t *>(static_cast<uintptr_t>(d) + 0x20);
    if (numBuckets == 0) {
        return hashPtr;
    }

    const uint64_t bucketIdx = static_cast<uint64_t>(hashVal) % numBuckets;
    const longlong bucketsBase =
        *reinterpret_cast<const longlong *>(static_cast<uintptr_t>(d) + 0x08);
    longlong *slot = reinterpret_cast<longlong *>(
        static_cast<uintptr_t>(bucketsBase) + bucketIdx * 8ULL);
    longlong cur = *slot;

    if (cur != d) {
        do {
            const uint32_t nodeHash =
                *reinterpret_cast<const uint32_t *>(static_cast<uintptr_t>(cur) + 0x08);
            const QString *nodeKey =
                reinterpret_cast<const QString *>(static_cast<uintptr_t>(cur) + 0x10);
            if (hashVal == nodeHash && QString_equals(keyStr, nodeKey)) {
                return slot;
            }
            slot = reinterpret_cast<longlong *>(static_cast<uintptr_t>(*slot));
            cur  = *slot;
        } while (cur != *hashPtr);
    }
    return slot;
}

/* [VA: 0x140418ce0 | MOBILeditForensic.exe.c:672528 | FUN_140418ce0]
 * Reconstructed: QMapData<SDirCacheKey, QHash<QString, SDirCacheEntry>>::findNode
 * Original unit: AndroidDecryptRee.cpp (binary search over `{int rootId, QStringList}`)
 */
longlong qMapDirCacheFindNode(longlong mapDataAddr, const int *keyStruct)
{
    longlong cur = *reinterpret_cast<const longlong *>(
        static_cast<uintptr_t>(mapDataAddr) + 0x10);
    if (cur == 0) {
        return 0;
    }

    longlong candidate = 0;
    do {
        const int nodeId = *reinterpret_cast<const int *>(static_cast<uintptr_t>(cur) + 0x18);
        const QListData *nodeList =
            reinterpret_cast<const QListData *>(static_cast<uintptr_t>(cur) + 0x20);
        const QListData *keyList = reinterpret_cast<const QListData *>(keyStruct + 2);

        if (nodeId < *keyStruct ||
            (nodeId <= *keyStruct && FUN_1405967b0(nodeList, keyList))) {
            cur = *reinterpret_cast<const longlong *>(static_cast<uintptr_t>(cur) + 0x10);
        } else {
            candidate = cur;
            cur = *reinterpret_cast<const longlong *>(static_cast<uintptr_t>(cur) + 0x08);
        }
    } while (cur != 0);

    if (candidate != 0) {
        const int candId =
            *reinterpret_cast<const int *>(static_cast<uintptr_t>(candidate) + 0x18);
        if (candId <= *keyStruct) {
            const QListData *keyList = reinterpret_cast<const QListData *>(keyStruct + 2);
            const QListData *candList =
                reinterpret_cast<const QListData *>(static_cast<uintptr_t>(candidate) + 0x20);
            if (*keyStruct <= candId && FUN_1405967b0(keyList, candList)) {
                return 0;
            }
            return candidate;
        }
    }
    return 0;
}

/* [VA: 0x140418d70 | MOBILeditForensic.exe.c:672567 | FUN_140418d70]
 * Reconstructed: std::weak_ptr<CFileSystem>::lock (at CAndroidDecryptRee +0x08/+0x10)
 * Original unit: AndroidDecryptRee.cpp (CAS loop `_Incref_nz()` on `_Uses` at
 *                `ctrl + 0x08`, followed by extra shared_ptr copy + release)
 */
undefined8 *lockFileSystemWeakPtr(longlong reeBase, undefined8 *outSharedPair)
{
    void *lockedObj  = nullptr;
    void *lockedCtrl = nullptr;
    void *weakCtrl   = *reinterpret_cast<void *const *>(static_cast<uintptr_t>(reeBase) + 0x10);

    if (weakCtrl != nullptr) {
        int *usesSlot = reinterpret_cast<int *>(static_cast<char *>(weakCtrl) + 0x08);
        int  curUses  = *usesSlot;
        while (true) {
            if (curUses == 0) {
                outSharedPair[0] = 0;
                outSharedPair[1] = 0;
                return outSharedPair;
            }
            /* Atomic CAS (`LOCK CMPXCHG`): if (*usesSlot == curUses) ++*usesSlot */
            const int observed = *usesSlot;
            if (observed == curUses) {
                *usesSlot = curUses + 1;
                break;
            }
            curUses = observed;
        }
        lockedObj  = *reinterpret_cast<void *const *>(static_cast<uintptr_t>(reeBase) + 0x08);
        lockedCtrl = *reinterpret_cast<void *const *>(static_cast<uintptr_t>(reeBase) + 0x10);
    }

    outSharedPair[0] = 0;
    outSharedPair[1] = 0;
    if (lockedCtrl != nullptr) {
        atomicIncAt(lockedCtrl, 0x08); /* _Uses++ for return slot */
        outSharedPair[0] = reinterpret_cast<undefined8>(lockedObj);
        outSharedPair[1] = reinterpret_cast<undefined8>(lockedCtrl);
        releaseStdRefCountBlock(lockedCtrl); /* release temporary lock ref */
        return outSharedPair;
    }

    outSharedPair[0] = reinterpret_cast<undefined8>(lockedObj);
    outSharedPair[1] = 0;
    return outSharedPair;
}

/* [VA: 0x140418e30 | MOBILeditForensic.exe.c:672636 | FUN_140418e30]
 * Reconstructed: qunlocking::CAndroidDecryptRee::initializePlatformKeys
 * Original unit: AndroidDecryptRee.cpp (QMessageLogger line 106 = 0x6a, QtMsgType 3)
 * Ghidra: called from `AndroidDecrypt::initAndDetectTee` (`src/02:4287`) with
 *   `tee` (`*(tee + 0x18)` = `CAndroidDecryptPlatform*`):
 *   - Platform 1 (`SOC_PLATFORM_HISILICON_KIRIN`): fetches request 8 (`ufs_keys`)
 *     and installs via `FUN_140417e00`; fetches request 7 (`fbe2_ca_mk`), and if
 *     true marks engine initialized via `FUN_140416b90`.
 *   - Platform 2 (`SOC_PLATFORM_MEDIATEK`): checks filesystem encryption type == 1
 *     (FDE); if so, fetches request 10 (MediaTek FDE derived key) into
 *     `m_auxKeyHash[DAT_141ced2c0]` and logs `qCritical("Mediatek FDE key
 *     derivation failed")` if empty.
 *   - Always returns `true` (`1`).
 */
bool initializePlatformKeys(longlong reeBase, longlong teeAddr)
{
    void *platformPtr = *reinterpret_cast<void *const *>(static_cast<uintptr_t>(teeAddr) + 0x18);
    const int socPlatform = FUN_140416ba0(platformPtr);

    if (socPlatform == SOC_PLATFORM_HISILICON_KIRIN) { /* platform == 1 */
        QVariant ufsVar = {};
        FUN_140415a30(platformPtr, &ufsVar, 8);
        QByteArray ufsBytes = QVariant_toByteArray(&ufsVar);
        appendAndInstallUfsKeys(reeBase, &ufsBytes); /* FUN_140417e00 */
        QVariant_dtor(&ufsVar);

        QVariant fbe2Var = {};
        FUN_140415a30(platformPtr, &fbe2Var, 7);
        const bool isFbe2CaMk = QVariant_toBool(&fbe2Var);
        QVariant_dtor(&fbe2Var);

        if (isFbe2CaMk) {
            FUN_140416b90(*reinterpret_cast<void *const *>(
                static_cast<uintptr_t>(teeAddr) + 0x18));
        }
    } else if (socPlatform == SOC_PLATFORM_MEDIATEK) { /* platform == 2 */
        undefined8 fsSharedPair[2] = { 0, 0 };
        lockFileSystemWeakPtr(reeBase, fsSharedPair); /* FUN_140418d70 */
        const longlong fsPtr = FUN_14019fd10(fsSharedPair);
        const int encType = FUN_1403ab800(fsPtr);
        releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));

        if (encType == 1) { /* FDE */
            QVariant mtkKeyVar = {};
            FUN_140415a30(*reinterpret_cast<void *const *>(
                              static_cast<uintptr_t>(teeAddr) + 0x18),
                          &mtkKeyVar, 10);
            QByteArray mtkFdeKey = QVariant_toByteArray(&mtkKeyVar);

            QHashData **auxHashSlot = reinterpret_cast<QHashData **>(reeBase + 0x18);
            QByteArray *dstSlot = qHashUintByteArrayIndex(auxHashSlot, &DAT_141ced2c0);
            QByteArray_assign(dstSlot, &mtkFdeKey);
            QByteArray_dtor(&mtkFdeKey);
            QVariant_dtor(&mtkKeyVar);

            QByteArray *checkedSlot = qHashUintByteArrayIndex(auxHashSlot, &DAT_141ced2c0);
            if (QByteArray_size(checkedSlot) == 0) {
                /* QMessageLogger — AndroidDecryptRee.cpp:106 (0x6a), QtMsgType 3 */
                qCritical() << "Mediatek FDE key derivation failed";
            }
        }
    }
    return true;
}

/* [VA: 0x140419020 | MOBILeditForensic.exe.c:672723 | FUN_140419020]
 * Reconstructed: QMap<SDirCacheKey, QHash<QString, SDirCacheEntry>>::insert
 * Original unit: AndroidDecryptRee.cpp (COW detach + red-black tree insert/replace)
 */
longlong *qMapDirCacheInsert(longlong *mapSlot,
                             longlong *outIterSlot,
                             const int *keyStruct,
                             const longlong *valHashPtr)
{
    QMapDataBase *curMap = reinterpret_cast<QMapDataBase *>(*mapSlot);
    if (1U < *reinterpret_cast<const uint32_t *>(curMap)) {
        QMapDataBase *detached = QMapDataBase_createData();
        Color *oldRoot = *reinterpret_cast<Color **>(
            reinterpret_cast<char *>(curMap) + 0x10);
        if (oldRoot != nullptr) {
            QMapNodeBase *clonedRoot = qMapCloneSubtree(oldRoot, detached); /* FUN_140417fa0 */
            *reinterpret_cast<QMapNodeBase **>(reinterpret_cast<char *>(detached) + 0x10) =
                clonedRoot;
            QMapNodeBase_setParent(
                clonedRoot,
                reinterpret_cast<QMapNodeBase *>(reinterpret_cast<char *>(detached) + 0x08));
        }

        int *oldRef = reinterpret_cast<int *>(*mapSlot);
        if (*oldRef == 0 || (*oldRef != -1 && atomicDecReturnOld(oldRef, 0) == 1)) {
            QMapDataBase *toFree = reinterpret_cast<QMapDataBase *>(*mapSlot);
            longlong rootAddr = *reinterpret_cast<const longlong *>(
                reinterpret_cast<const char *>(toFree) + 0x10);
            if (rootAddr != 0) {
                FUN_1403eddf0(rootAddr);
                QMapDataBase_freeTree(toFree, reinterpret_cast<QMapNodeBase *>(rootAddr), 8);
            }
            QMapDataBase_freeData(toFree);
        }
        *mapSlot = reinterpret_cast<longlong>(detached);
        QMapDataBase_recalcMostLeftNode(detached);
    }

    QMapNodeBase *lowerBound = nullptr;
    bool          insertLeft = true;
    QMapNodeBase *curNode    = *reinterpret_cast<QMapNodeBase **>(
        static_cast<uintptr_t>(*mapSlot) + 0x10);
    QMapNodeBase *parentNode = reinterpret_cast<QMapNodeBase *>(
        static_cast<uintptr_t>(*mapSlot) + 0x08);

    while (curNode != nullptr) {
        parentNode = curNode;
        const char *nodeBytes = reinterpret_cast<const char *>(parentNode);
        const int   nodeId    = *reinterpret_cast<const int *>(nodeBytes + 0x18);
        if (nodeId < *keyStruct ||
            (nodeId <= *keyStruct &&
             FUN_1405967b0(reinterpret_cast<const QListData *>(nodeBytes + 0x20),
                           reinterpret_cast<const QListData *>(keyStruct + 2)))) {
            curNode    = *reinterpret_cast<QMapNodeBase *const *>(nodeBytes + 0x10);
            insertLeft = false;
        } else {
            insertLeft = true;
            curNode    = *reinterpret_cast<QMapNodeBase *const *>(nodeBytes + 0x08);
            lowerBound = parentNode;
        }
    }

    if (lowerBound != nullptr) {
        char *lbBytes = reinterpret_cast<char *>(lowerBound);
        const int lbId = *reinterpret_cast<const int *>(lbBytes + 0x18);
        const bool keyStrictlyLess =
            (*keyStruct < lbId) ||
            (*keyStruct <= lbId &&
             FUN_1405967b0(reinterpret_cast<const QListData *>(keyStruct + 2),
                           reinterpret_cast<const QListData *>(lbBytes + 0x20)));
        if (!keyStrictlyLess) {
            /* Key already exists — replace value QHash at `+0x28`. */
            const longlong newHash = *valHashPtr;
            longlong *lbValSlot    = reinterpret_cast<longlong *>(lbBytes + 0x28);
            if (*lbValSlot != newHash) {
                const int newRef = *reinterpret_cast<const int *>(
                    static_cast<uintptr_t>(newHash) + 0x10);
                if (1U < static_cast<uint32_t>(newRef + 1)) {
                    atomicIncAt(reinterpret_cast<void *>(static_cast<uintptr_t>(newHash)), 0x10);
                }
                QHashData *oldHash = reinterpret_cast<QHashData *>(static_cast<uintptr_t>(*lbValSlot));
                const int oldHashRef = *reinterpret_cast<const int *>(
                    reinterpret_cast<const char *>(oldHash) + 0x10);
                if (oldHashRef == 0 ||
                    (oldHashRef != -1 && atomicDecReturnOld(oldHash, 0x10) == 1)) {
                    QHashData_free_helper(oldHash, FUN_1403edd10);
                }
                *lbValSlot = newHash;
                const uint8_t sharable = *reinterpret_cast<const uint8_t *>(
                    static_cast<uintptr_t>(newHash) + 0x28);
                if ((sharable & 1U) == 0) {
                    qHashStringEntryDetach(lbValSlot); /* FUN_140418380 */
                }
            }
            *outIterSlot = reinterpret_cast<longlong>(lowerBound);
            return outIterSlot;
        }
    }

    QMapNodeBase *created = qMapCreateDirCacheNode(
        reinterpret_cast<QMapDataBase *>(*mapSlot),
        reinterpret_cast<const uint32_t *>(keyStruct),
        valHashPtr,
        parentNode,
        insertLeft);
    *outIterSlot = reinterpret_cast<longlong>(created);
    return outIterSlot;
}

/* [VA: 0x1404191e0 | MOBILeditForensic.exe.c:672824 | FUN_1404191e0]
 * Reconstructed: qunlocking::CAndroidDecryptRee::installEncryptionKey
 *                (4-argument overload without extra std::any parameter — passes
 *                 an empty default-constructed SMsvcStdAny to FUN_1404192c0)
 * Original unit: AndroidDecryptRee.cpp (called from AndroidDecrypt.cpp:5924 for
 *                metadata encryption key installation `keyType == 0`)
 */
bool installEncryptionKey(CAndroidDecryptReeLayout *self,
                          CAndroidDecryptTee *tee,
                          int keyType,
                          MsvcStdString *keyMaterial)
{
    SMsvcStdAny emptyAny = {};
    MsvcStdString copiedKey;
    FUN_140293c50(&copiedKey, keyMaterial);
    const bool ok = installEncryptionKeyAndAnyParam(self, tee, keyType, &copiedKey, &emptyAny);
    freeAndResetMsvcString(keyMaterial);
    return ok;
}

/* [VA: 0x1404192c0 | MOBILeditForensic.exe.c:672870 | FUN_1404192c0]
 * Reconstructed: qunlocking::CAndroidDecryptRee::installEncryptionKey
 *                (5-argument overload taking keyType + keyMaterial + std::any extraParam)
 * Original unit: AndroidDecryptRee.cpp (QMessageLogger lines 198 = 0xc6,
 *                215 = 0xd7, 231 = 0xe7)
 * Ghidra dispatch on `keyType` (`param_3`):
 *   - `keyType == 0` (FBE Metadata encryption): allocates `0x58` B and constructs
 *     `CFbeMetadataBlockDecryptor` (`FUN_140468df0`), installs it on `CFileSystem`
 *     via `FUN_1403b1490`, cleans up via `FUN_1404176f0`.
 *   - `keyType == 1` (Full-Disk Encryption / FDE): `std::any_cast<std::string>` on
 *     `extraParam` for cipher name; requires `"aes-cbc-essiv:sha256"` (len 20, else
 *     `qWarning() << "Unsupported FDE cipher " << cipher`); if MediaTek platform
 *     (`platform == 2`) with non-empty `m_auxKeyHash[DAT_141ced2c0]`, constructs
 *     `CFdeMtkBlockDecryptor` (`0x78` B, `FUN_140469180`), else standard AOSP
 *     `CFdeBlockDecryptor` (`0x78` B, `FUN_140468fa0`), and installs via `FUN_1403b1490`.
 *   - `keyType == 2` (File-Based Encryption / FBE fscrypt): if platform request 7
 *     (`fbe2_ca_mk`) is true, transforms key via `FUN_140418580` (logging
 *     `qWarning() << "fbe2_ca_mk failed"` if empty); extracts hex key descriptor
 *     from `extraParam` (`std::any_cast<std::string>`), clears `m_dirCacheMap` so
 *     newly unlocked filenames re-populate cleanly, and registers `{fromHex(desc),
 *     rawKey}` in `CPhysicalEncryptionInfo` via `FUN_1403a5bb0`.
 *   - Otherwise: logs `qWarning() << "Tried to install unkown key type"` [sic] and
 *     returns `false`.
 */
bool installEncryptionKeyAndAnyParam(CAndroidDecryptReeLayout *self,
                                     CAndroidDecryptTee *tee,
                                     int keyType,
                                     MsvcStdString *keyMaterial,
                                     SMsvcStdAny *extraParam)
{
    void *platformPtr = *reinterpret_cast<void *const *>(
        reinterpret_cast<const char *>(tee) + 0x18);

    if (keyType == 0) {
        /* Mode 0: FBE Metadata block decryptor (CFbeMetadataBlockDecryptor, 0x58 B). */
        undefined8 fsSharedPair[2] = { 0, 0 };
        lockFileSystemWeakPtr(reinterpret_cast<longlong>(self), fsSharedPair);
        const longlong fsPtr = FUN_14019fd10(fsSharedPair);

        void *rawMem      = FUN_140e361a4(0x58);
        void *decryptor   = nullptr;
        if (rawMem != nullptr) {
            MsvcStdString movedKey;
            moveConstructMsvcString(&movedKey, keyMaterial);
            decryptor = FUN_140468df0(rawMem, &movedKey);
        }
        rawMem = nullptr;
        void *installSlot = decryptor;
        FUN_1403b1490(fsPtr, &installSlot);
        if (installSlot != nullptr) {
            thunk_FUN_140e3676c(installSlot);
        }
        deleteFbeMetadataBlockDecryptor(&rawMem); /* FUN_1404176f0 */

        releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));
        freeAndResetMsvcString(keyMaterial);
        resetMsvcStdAnyInline(extraParam);
        return true;
    }

    if (keyType == 1) {
        /* Mode 1: FDE dm-crypt block decryptor (CFdeMtkBlockDecryptor vs CFdeBlockDecryptor). */
        MsvcStdString *cipherAnyStr = anyCastToStdStringPtr(extraParam);
        if (cipherAnyStr == nullptr) {
            // WARNING: Subroutine does not return
            throwBadAnyCast(); /* FUN_140417db0 */
        }

        MsvcStdString cipherName;
        FUN_140293c50(&cipherName, cipherAnyStr);
        const char *cipherChars = msvcStringConstDataPtr(&cipherName);
        if (cipherName.size != 0x14ULL ||
            memcmp(cipherChars, "aes-cbc-essiv:sha256", 0x14) != 0) {
            /* QMessageLogger — AndroidDecryptRee.cpp:198 (0xc6), QtMsgType 2 */
            QString cipherQStr = QString_fromStdString(cipherName);
            qWarning() << "Unsupported FDE cipher " << cipherQStr;
            QString_dtor(&cipherQStr);

            freeAndResetMsvcString(&cipherName);
            freeAndResetMsvcString(keyMaterial);
            FUN_1403eb0c0(extraParam);
            return false;
        }

        const int socPlatform = FUN_140416ba0(platformPtr);
        QByteArray *mtkAuxSlot = nullptr;
        if (socPlatform == SOC_PLATFORM_MEDIATEK) {
            mtkAuxSlot = qHashUintByteArrayIndex(&self->m_auxKeyHash, &DAT_141ced2c0);
        }

        if (socPlatform == SOC_PLATFORM_MEDIATEK &&
            mtkAuxSlot != nullptr &&
            QByteArray_size(mtkAuxSlot) != 0) {
            /* MediaTek FDE LBA-offset block decryptor (0x78 B). */
            undefined8 fsSharedPair[2] = { 0, 0 };
            lockFileSystemWeakPtr(reinterpret_cast<longlong>(self), fsSharedPair);
            const longlong fsPtr = FUN_14019fd10(fsSharedPair);

            QByteArray *mtkKeyBa = qHashUintByteArrayIndex(&self->m_auxKeyHash, &DAT_141ced2c0);
            MsvcStdString mtkDerivedStr = QByteArray_toStdString(mtkKeyBa);

            void *rawMem    = FUN_140e361a4(0x78);
            void *decryptor = nullptr;
            if (rawMem != nullptr) {
                MsvcStdString movedMtkStr;
                moveConstructMsvcString(&movedMtkStr, &mtkDerivedStr);
                MsvcStdString movedMasterKey;
                moveConstructMsvcString(&movedMasterKey, keyMaterial);
                decryptor = FUN_140469180(rawMem, &movedMasterKey, &movedMtkStr);
            }
            rawMem = nullptr;
            void *installSlot = decryptor;
            FUN_1403b1490(fsPtr, &installSlot);
            if (installSlot != nullptr) {
                thunk_FUN_140e3676c(installSlot);
            }
            deleteFdeMtkBlockDecryptor(&rawMem); /* FUN_1404178e0 */

            freeAndResetMsvcString(&mtkDerivedStr);
            releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));
            freeAndResetMsvcString(&cipherName);
            freeAndResetMsvcString(keyMaterial);
            FUN_1403eb0c0(extraParam);
            return true;
        }

        /* Standard AOSP FDE block decryptor (0x78 B). */
        undefined8 fsSharedPair[2] = { 0, 0 };
        lockFileSystemWeakPtr(reinterpret_cast<longlong>(self), fsSharedPair);
        const longlong fsPtr = FUN_14019fd10(fsSharedPair);

        void *rawMem    = FUN_140e361a4(0x78);
        void *decryptor = nullptr;
        if (rawMem != nullptr) {
            MsvcStdString movedMasterKey;
            moveConstructMsvcString(&movedMasterKey, keyMaterial);
            decryptor = FUN_140468fa0(rawMem, &movedMasterKey);
        }
        rawMem = nullptr;
        void *installSlot = decryptor;
        FUN_1403b1490(fsPtr, &installSlot);
        if (installSlot != nullptr) {
            thunk_FUN_140e3676c(installSlot);
        }
        deleteFdeBlockDecryptor(&rawMem); /* FUN_1404177c0 */

        releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));
        freeAndResetMsvcString(&cipherName);
        freeAndResetMsvcString(keyMaterial);
        FUN_1403eb0c0(extraParam);
        return true;
    }

    if (keyType != 2) {
        /* QMessageLogger — AndroidDecryptRee.cpp:231 (0xe7), QtMsgType 2 */
        qWarning() << "Tried to install unkown key type"; /* [sic] verbatim binary typo */
        freeAndResetMsvcString(keyMaterial);
        resetMsvcStdAnyInline(extraParam);
        return false;
    }

    /* Mode 2: FBE fscrypt key installation (with optional Huawei Kirin fbe2_ca_mk transform). */
    QVariant fbe2Var = {};
    FUN_140415a30(platformPtr, &fbe2Var, 7);
    const bool isKirinFbe2CaMk = QVariant_toBool(&fbe2Var);
    QVariant_dtor(&fbe2Var);

    if (isKirinFbe2CaMk) {
        MsvcStdString transformedKey;
        MsvcStdString *resKey = transformKirinFbe2MasterKey(
            reinterpret_cast<longlong>(self), &transformedKey, tee, keyMaterial); /* FUN_140418580 */
        if (keyMaterial != resKey) {
            freeAndResetMsvcString(keyMaterial);
            moveConstructMsvcString(keyMaterial, resKey);
        }
        freeAndResetMsvcString(&transformedKey);

        if (keyMaterial->size == 0) {
            /* QMessageLogger — AndroidDecryptRee.cpp:215 (0xd7), QtMsgType 2 */
            qWarning() << "fbe2_ca_mk failed";
            freeAndResetMsvcString(keyMaterial);
            FUN_1403eb0c0(extraParam);
            return false;
        }
    }

    MsvcStdString *descAnyStr = anyCastToStdStringPtr(extraParam);
    if (descAnyStr == nullptr) {
        // WARNING: Subroutine does not return
        throwBadAnyCast(); /* FUN_140417db0 */
    }

    MsvcStdString keyDescHexStr;
    FUN_140293c50(&keyDescHexStr, descAnyStr);

    /* Clear cached directory entries so newly installed fscrypt policy keys take effect. */
    resetQMapToSharedNull(&self->m_dirCacheMap);

    undefined8 fsSharedPair[2] = { 0, 0 };
    lockFileSystemWeakPtr(reinterpret_cast<longlong>(self), fsSharedPair);
    const longlong fsPtr = FUN_14019fd10(fsSharedPair);

    QByteArray rawKeyBa  = QByteArray_fromStdString(*keyMaterial);
    QByteArray descHexBa = QByteArray_fromStdString(keyDescHexStr);
    QByteArray descRawBa = QByteArray_fromHex(descHexBa);
    FUN_1403a5bb0(fsPtr, &descRawBa, &rawKeyBa);
    QByteArray_dtor(&descRawBa);
    QByteArray_dtor(&descHexBa);
    QByteArray_dtor(&rawKeyBa);

    releaseStdRefCountBlock(reinterpret_cast<void *>(fsSharedPair[1]));
    freeAndResetMsvcString(&keyDescHexStr);
    freeAndResetMsvcString(keyMaterial);
    FUN_1403eb0c0(extraParam);
    return true;
}

} // namespace qunlocking
