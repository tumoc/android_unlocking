/*
 * AndroidKeystore.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidKeystore.cpp
 * Nguồn tái tạo: ../src/08_fbe_synthetic_and_keystore_all.c —
 *   range 1: 0x140440a10..0x140448040 (88 hàm) — bộ đọc keystore từ physical
 *     image: persistent.sqlite database loader, chr-file parser, KeyMaster TLV
 *     parser, key-parameter map, numeric converters (CAndroidPhysicalImageKeystore
 *     + machinery hỗ trợ).
 *   range 3: 0x14125c600..0x14125e200 (14 hàm) — factory keystore +
 *     CAndroidDeviceKeystore (live/ADB device reader) + JSON metadata writer.
 * Subsystem: Android Keystore readers (Physical Image + Live Device).
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + layout; idiom MSVC/Qt được
 *   viết lại dạng C++ (RAII) nhưng giữ nguyên control flow, hằng số và literal.
 *
 * Bằng chứng namespace/class:
 *   - vftable symbols (Ghidra): qunlocking::_anon_0060A80F::CAndroidDeviceKeystore::vftable
 *     (dòng 12837/12903/13122), ...::CAndroidPhysicalImageKeystore::vftable (dòng 13068)
 *     ⇒ hai class keystore nằm trong anonymous namespace của AndroidKeystore.cpp.
 *   - QMessageLogger literal (dòng 13035/13219): "...\qunlocking\AndroidKeystore.cpp"
 *     line 0x45=69 (FUN_14125c870) và 0x66=102 (FUN_14125cb60) ⇒ range 3 thuộc unit này.
 *   - Range 1 không có logger literal ⇒ gán theo dải VA + class ngữ cảnh (§4.2).
 */

#include "qunlocking/AndroidKeystore.h"

#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* ---- ext khai báo (hàm ngoài tập carved — Qt5 / MSVC CRT / STL) ---- */

/* ext: MSVC CRT */
int *_errno(void);
void _invalid_parameter_noinfo_noreturn(void);

/* ext: MSVC STL exception throwers (namespace std của toolchain gốc) */
namespace std {
void _Xinvalid_argument(const char *_Msg);
void _Xout_of_range(const char *_Msg);
void _Xbad_function_call();
}

/* ext: MSVC allocator / vector internals */
void _eh_vector_destructor_iterator_(void *vec, size_t elemSize,
                                    size_t elemCount,
                                    void (*elemDtor)(long long));

/* ext: operator new/delete + size guards (idiom MSVC x64) */
void *FUN_140e361a4(size_t size);              /* ext: operator new */
void thunk_FUN_140e3676c(void *block);         /* ext: operator delete */
void FUN_1400e7ad0(void);                      /* ext: size/length sanity check */
void FUN_1400eab20(void);                     /* ext: size/length sanity check 2 */

/* ext: message-format builder — out ← fmt(arg1, arg2); kết quả đưa vào logger.
 * Hai tham số cuối luôn có mặt kể cả khi fmt không chứa %spec. */
void *FUN_140482120(void *out, const char *fmt, int64_t arg1, int64_t arg2);

/* ext: MsvcStdString copy-ctor / assign / append (common_ghidra_types.h) */
void FUN_140293c50(void *dst, const void *src);   /* ext: string copy */
void FUN_1400ff800(void *dst, const char *src, size_t n); /* ext: assign n bytes */
void FUN_1403137b0(long long *str, const void *src, size_t n); /* ext: append */
void FUN_1404814b0(void *dst, const char *src, char delim);    /* ext: build từ C-string */

/* ext: map/tree helpers (node 0x58/0x68 — layout xem AndroidKeystore.cpp) */
int FUN_14041eed0(const void *keyA, const void *keyB);   /* ext: key compare */
long long *FUN_140421ca0(long long *a, long long *b, long long *c);
long long *FUN_140421930(void *dst, void *src, long long end); /* ext: _Tree_clear A */
long long *FUN_1403e9060(void *dst, void *src, long long end); /* ext: _Tree_clear B */
void FUN_14043bb70(long long *map, long long *position);  /* ext: erase-at-position */
void FUN_140420320(long long *nodeSlot, long long *src, uint32_t flag,
                   long long *alias);                      /* ext: node init/insert */
uint32_t FUN_140431960(long long *map, uint32_t tag);     /* ext: get u32 value */
uint32_t FUN_140431ad0(long long *map, uint32_t tag);
uint32_t FUN_140431c40(long long *map, uint32_t tag);
uint32_t FUN_14047e860(long long *map, uint32_t tag, uint32_t value); /* ext: match? */

/* ext: vector copy helpers */
long long *FUN_14047df80(long long *dst, const long long *src);
long long *FUN_14047e130(void *dst, const void *src);

/* ext: throw helpers */
void FUN_14043e170(const char *msg);   /* ext: throw — WARNING: not return */

/* ext: MsvcStdString element destructors (vector cleanup) */
void FUN_1403ea8e0(long long element);
void FUN_1403ea910(long long element);

/* ---- ext: khai báo bổ sung cho chunk 08e (range 1, src 11-1958) ---- */

/* ext: CRT char classification (Ghidra symbol — wrapper FUN_140443110/
 * FUN_140443120 @src:1948-1966; short → int). */
short _fdclass(void);
short _dclass(void);

/* ext: string grow/fill helpers cho 141ca0 @939/975/982 — mirror call site
 * 06.c:7897 (FUN_14030e560(str, n*2)) + 02.c:9177 (FUN_140305c00).
 * UNKNOWN: ý nghĩa tham số. */
void FUN_14030e560(void *str, long long n);
void FUN_140305c00(void *dst, int count, uint64_t value, char fill);

/* ext: 142020 (sqlite row loader) @1234/1333/1411/1430 — get/convert value
 * cột + bind/step. UNKNOWN: chi tiết tham số. */
bool FUN_14043b860(void *out, const void *src);
uint32_t FUN_14043b900(void *out, const void *src);
uint32_t FUN_140431850(long long *a, long long *b, long long *c,
                       long long *d);

/* ext: 142020 @1522-1530 — vector append element 0x60 (end==cap →
 * FUN_140421360 realloc path; ngược lại FUN_14042fef0 construct-at-end +
 * [1] += 0x60) + destroy helper + _Tree_clear. */
void FUN_140421360(void *vec, const void *src, long long n);
void FUN_14042fef0(void *vec, const void *src, long long n);
void FUN_1404370d0(long long p);
long long *FUN_1404219c0(void *dst, void *src, long long end);

/* ext: 142940 @1572 — SQL exec/step (precedent CFileBased.cpp:169). */
void FUN_140433830(void *out, void *in1, void *in2);

/* ext: 142e00/142ee0 @1862/1899/1927 — map walk/lookup composite key
 * {u32, i64, str}. UNKNOWN: ý nghĩa tham số. */
long long *FUN_140421e60(long long *a, long long *b, long long *c);

/* ---- ext: khai báo bổ sung cho chunk 08e (range 1, src 1968-3755) ---- */

/* ext: CRT char classification (FUN_140443130 @src:1969 — short → int). */
short _ldclass(void);

/* ext: atomic lock/unlock + thread-safe static init (MSVC CRT / STL) */
void LOCK(void);
void UNLOCK(void);
void FUN_140e3681c(int *guard);         /* ext: _Init_thread_header */
void _Init_thread_footer(int *guard);   /* ext: _Init_thread_footer */
void FUN_1418c48e0(void);               /* ext: atexit cleanup cho component table */

/* ext: std::_Func_impl_no_alloc / std::_Ref_count_obj2 vftables (Ghidra symbols) */
extern const void *const std__Func_impl_no_alloc_vftable;
extern const void *const std__Ref_count_obj2_vftable;

/* ext: sqlite persistent database helpers (@2016/2730/2745) */
long long FUN_140484c70(long long dbCtrl);
uint64_t FUN_140484540(long long dbCtrl, void *sqlStr, void *cbFn, long long cbCtx);
void *FUN_140484c90(long long dbCtrl, void *outErrStr);

/* ext: vector<MsvcStdString> / loader construction helpers (@2081/2230/2252/2266/2313) */
void FUN_14030de90(void *vec, void *pos, const void *elem);
void FUN_14030de00(void *beg, void *end);
long long *FUN_140435c20(long long *self, void *ownerPair, void *mapRef, void *dirStr);
void FUN_1404215c0(void *vec, void *pos, void *elemPtr);
void FUN_140432ed0(void *outLoaderPtr, void *store, void *mapRef, void *dirStr);

/* ext: MsvcString / range / tree insert helpers (@2339/2342/2414/2418/2469) */
void FUN_140313790(void);               /* ext: throw string out_of_range */
void *FUN_140404e80(void *str, uint64_t count, uint64_t extra, uint64_t pos,
                    const void *src, uint64_t n);
void FUN_14010ca90(void);               /* ext: throw map/set too long */
void FUN_14043d070(long long *map, long long *posPair, long long *newNode);
void FUN_140435b60(void *storeObj, const void *ownerPair);

/* ext: sqlite/chr entry loader helpers (@2805/2809/3025..3752) */
long long *FUN_14043ce10(long long *map, long long *posPair, long long *newNode);
void FUN_14041f320(void *dstVec, const void *srcBeg, long long count, void *ctx);
void *FUN_1400ea8f0(size_t size);       /* ext: allocate raw array */
void FUN_140436d00(long long elem);     /* ext: dtor component entry 0x28 */
char *FUN_140387a40(char *bufEnd, uint64_t val); /* ext: u64 → decimal backward */
void FUN_14041c8a0(void *dstStr, const char *beg, const char *end);
void FUN_140434dc0(void *outStr, uint64_t tag, const void *baseRef,
                   const void *p1, size_t n1, const void *p2, size_t n2);
void *FUN_140305a70(void *str, uint64_t count, uint64_t tag, const void *src, size_t n);
void FUN_1400f47c0(void *strHolder, void *buf, uint64_t cap);
void FUN_1400f4840(void *strHolder);
void FUN_140e33af0(void *dst, const void *src); /* ext: endian/header unpack 32B */
void FUN_140420e40(long long *map, void *ctx, const void *key, void *entryVec);
void FUN_14043e3e0(void *entryVec);     /* ext: destroy vector<KeyEntry> */


/* ---- ext: khai báo bổ sung cho Part 2 (Range 1b #47..#88 + Range 3 #142..#155) ---- */

#include <math.h>

/* ext: MSVC CRT float sign helpers (FUN_140446a40/6a60/6a80 @src:4407-4435) */
int _fdsign(void);
int _dsign(void);
int _ldsign(void);

/* ext: MSVC STL / tree / string helpers cho Range 1b */
void *FUN_14030e920(void *dst, const void *src);     /* ext: MsvcStdString copy-assign */

/* ext: std::function / sqlite row-map extractors cho FUN_140446d60 (@src:4564) */
char FUN_14043bac0(void);                            /* ext: extract u32 tag from row cell */
char FUN_140431db0(void *rowMap, const void *keyStr, int flag, void *fnObj);
char FUN_14043ba40(void *fnObj, const void *cellVal);
void FUN_140436bc0(void *rowMap);                    /* ext: clear/destroy sqlite row map */

/* ext: std::to_chars / numeric converters cho FUN_1404474b0..FUN_140447a90 (@src:4960-5251) */
void *FUN_140427200(void *out, void *first, long long last, uint64_t val, int base);
void *FUN_140427420(void *out, void *first, void *last, uint32_t val, uint32_t base);
void *FUN_140427650(void *out, void *first, long long last, uint64_t val, uint32_t base);
uint64_t FUN_14043fb30(uint32_t mantissa, uint32_t exponent);
void *FUN_14042edb0(void *out, char *first, long long last, uint64_t dec,
                    int fmt, uint32_t mantissa, uint32_t exponent);
void *FUN_1404234a0(void *out, char *first, char *last, uint32_t bits);
void *FUN_1404237f0(void *out, char *first, char *last, uint32_t bits, int fmt);
void *FUN_140423930(void *out, char *first, char *last, float val, uint32_t prec);
void *FUN_140423010(void *out, char *first, char *last, uint32_t bits, uint32_t prec);
void *FUN_1404229e0(void *out, char *first, char *last, float val, uint32_t prec);
void *FUN_140422920(void *out, char *first, char *last, float val, uint32_t prec);
void *FUN_1404227c0(void *out, char *first, char *last);
void *FUN_1404221b0(void *out, char *first, char *last, uint64_t val, int fmt);
void *FUN_1404224a0(void *out, char *first, char *last, uint64_t val, int fmt, uint32_t prec);
void *FUN_140427860(void *out, void *first, void *last, uint64_t val, int base);
void *FUN_140427ab0(void *out, void *first, long long last, uint64_t val, int base);

/* ext: default missing-tag value sentinel (FUN_140447c40 @src:5357/5361/5424) */
extern uint32_t DAT_1434e8b58;

/* ---- ext: khai báo cho Range 3 (0x14125c620..0x14125e080) ---- */

/* ext: MSVC RTTI + C++ exception throw machinery */
struct TypeDescriptor;
struct ThrowInfo;
extern const TypeDescriptor qsources_CSource_RTTI_Type_Descriptor;
extern const TypeDescriptor qsources_CDeviceSource_RTTI_Type_Descriptor;
extern const TypeDescriptor qunlocking_CPhysicalImageSource_RTTI_Type_Descriptor;
extern const unsigned char DAT_1434a1fe0;            /* ext: std::string ThrowInfo */
void *__RTDynamicCast(void *inptr, long vfDelta,
                      const void *srcType, const void *targetType, int isReference);
void _CxxThrowException(void *pExceptionObject, const ThrowInfo *pThrowInfo);

/* ext: Ghidra vftables & globals cho Range 3 */
extern const void *const qunlocking_CAndroidDeviceKeystore_vftable;
extern const void *const qunlocking_CAndroidPhysicalImageKeystore_vftable;
extern const void *const qdrvman_CByteArrayOutputStream_vftable;
extern void *const shared_null_exref;                /* ext: QListData::shared_null */
extern const char PTR_143021428;                     /* ext: empty C-string literal "" */

/* ext: Qt5 opaque forward declarations & helpers (Range 3) */
struct QListData;
struct QMapNodeBase;
struct QJsonValue;
struct QJsonObject;
struct QJsonDocument;
struct QDateTime;
struct QDir;
struct QFileInfo;
struct QChar;

QMapNodeBase *QMapNodeBase_nextNode(const QMapNodeBase *node);

void QString_defaultConstruct(void *qstr);
void QString_copyConstruct(void *dst, const void *src);
void QString_fromCString(void *dst, const char *str);
void QString_fromByteArray(void *dst, const QByteArray *ba);
void QString_fromAscii_helper(void *dst, const char *str, int size);
void QString_assign(void *dst, const QString *src);
void QString_destruct(void *qstr);
bool QString_equalsLiteral(const QString *s, const char *lit);
bool QString_startsWith(const QString *s, const QString *prefix, int cs);
void QString_toStdString(const QString *s, MsvcStdString *out);
void QString_toStdWString(const QString *s, void *outWStr);
void QString_fromStdString(void *outQStr, const MsvcStdString *s);
void QString_fromLocal8Bit(void *outQStr, const QByteArray *ba);
QListData *QString_split(const QString *s, void **outListData,
                         const QString *sep, int behavior, int cs);
QString *QString_arg(const QString *fmt, void *outQStr,
                     const QString *a, int fieldWidth, uint16_t fillChar);
uint16_t QChar_fromLatin1(char c);

void QByteArray_defaultConstruct(void *ba);
void QByteArray_copyConstruct(void *dst, const void *src);
void QByteArray_destruct(void *ba);
void QByteArray_clear(QByteArray *ba);
void QByteArray_append(QByteArray *dst, const QByteArray *src);
void QByteArray_assign(QByteArray *dst, const QByteArray *src);
char *QByteArray_data(QByteArray *ba);
int QByteArray_size(const QByteArray *ba);
void QByteArray_toBase64(const QByteArray *ba, QByteArray *out);
void QByteArray_toStdString(const QByteArray *ba, MsvcStdString *out);
void QByteArray_fromStdString(QByteArray *out, const MsvcStdString *s);

void QJsonObject_defaultConstruct(void *obj);
void QJsonObject_destruct(void *obj);
void QJsonObject_insert(void *obj, const QString *key, const QJsonValue *val);
void QJsonValue_fromQString(void *val, const QString *s);
void QJsonValue_destruct(void *val);
void QJsonDocument_fromObject(void *doc, const void *obj);
void QJsonDocument_toJson(const void *doc, QByteArray *out);
void QJsonDocument_destruct(void *doc);

void **QListData_begin(void *list);
void **QListData_end(void *list);
void **QListData_at(void *list, int idx);
void QListData_dispose(void *data);

void QDateTime_destruct(void *dt);

void QTextStream_fromQString(void *ts, QString *str, int openMode);
bool QTextStream_atEnd(const void *ts);
void QTextStream_readLine(void *ts, QString *out);
void QTextStream_destruct(void *ts);

bool QDir_exists(const QDir *dir);
bool QDir_existsEntry(const QDir *dir, const QString *name);
void QDir_filePath(const QDir *dir, QString *out, const QString *fileName);
void QFileInfo_fromQString(void *fi, const QString *path);
void QFileInfo_fileName(const void *fi, QString *out);
void QFileInfo_destruct(void *fi);

/* ext: MOBILedit helpers ngoài tập carved cho Range 3 */
void FUN_14040e620(void *subObj);                    /* ext: CAndroidDeviceKeystore member +0x18 dtor */
void FUN_14040e410(void *subObj, void *srcPair, int flag); /* ext: member +0x18 ctor */
bool FUN_14040f3f0(void *subObj, QString *pkgUid, QString *ks, QString *alias,
                   QString *xform, void *paramsMap, QByteArray *inData,
                   QByteArray *outData, long long extra);
void FUN_1404101f0(void *subObj, long long arg);     /* ext: delegate @+0x18 (FUN_14125e060) */
void *FUN_14125c580(void *self, void *srcPair);      /* ext: base keystore reader ctor */
void *FUN_140111d50(const void *srcPair, const void *a2, const void *a3, const void *a4);
void FUN_140103ba0(void *srcPair);                   /* ext: release shared_ptr<CSource> pair */
void *FUN_1403a5c80(void *physImgSource);            /* ext: get decryptor/keystore backend from CPhysicalImageSource */
bool FUN_1403ec270(void *backend, const MsvcStdString *uidStr,
                   const MsvcStdString *aliasStr, void *paramsMap,
                   const MsvcStdString *inputBlob, MsvcStdString *outBlob);

void FUN_1401ea010(void);                            /* ext: std::_Xbad_variant_access() noreturn */
void *FUN_14047f720(void *tagMap, const MsvcStdString *xform, int mode);
void *FUN_14047f570(void *tagMap, uint32_t tag, uint64_t val64);
void *FUN_14047f420(void *tagMap, uint32_t tag, uint32_t val32);
void *FUN_14047f340(void *tagMap, uint32_t tag, const MsvcStdString *valStr);
void *FUN_14047ed10(void *tagMap, MsvcStdString *outStr, uint32_t tag, const char *defStr);
bool FUN_140bc9120(const QString *s);                /* ext: QString isEmpty/isNull check */
void FUN_140104000(QString *outStr, const QString *prefix, const QString *suffix);

void FUN_140305580(void *bufHolder, const char *data, long long len);
void FUN_140301430(void *bufHolder);
void **FUN_140344f90(void *outHandle);               /* ext: acquire default driver/connection */
void *FUN_140111c70(void *handleSlot);
void FUN_140344b60(void *conn, void *outSessionPair);
void FUN_140301020(void *byteOutStream);             /* ext: CByteArrayOutputStream base ctor */
void FUN_140301040(void *byteOutStream);             /* ext: CByteArrayOutputStream base dtor */
void FUN_1403462e0(void *sessionPair, uint32_t cmdId, int flags,
                   void *reqBuf, long long reqLen, void *respStream);
int FUN_140cadb90(void *srcPair, QString *a2, QString *a3, QString *a4);

QListData *FUN_140596ab0(void *outPathObj, const QString *pathStr);
void **FUN_140bbbdf0(void *sourceObj, void *taskBuf, int *errOut,
                     void *pathObj, int flag1, void **outEntryList, int flag2);
void thunk_FUN_14010aaa0(void *pathObj);
void FUN_14015c320(void *listSlot, uint32_t allocCount);
void FUN_14015be10(void *listSlot, void *listData);
uint8_t *FUN_140150b10(void *tmpBuf, uint8_t fillByte);
void FUN_14010a2a0(void *outExceptionObj, const QString *msg);
QString *FUN_140bbb500(void *sourceObj, void *statOut, void *entry, char flag);
void FUN_14014ff90(void *treeHead, void *treeSlot, void *rootNode);
void **FUN_140bbca10(void *sourceObj, void *taskOut, void *entry, void *outStream);

void *FUN_141262000(void);                           /* ext: resource registry singleton */
void *FUN_140150050(void *wstr, uint64_t oldCap, uint64_t noise,
                    uint64_t insertPos, const wchar_t *prefix, uint64_t prefixLen);
void FUN_141261f00(void *registry, const void *srcWPath, const void *resWKey);

namespace qunlocking {

namespace {

/* ---- helpers nội bộ + structs (không tính marker) — precedent
 *      CFileBased.cpp:200-330 ---- */

/* Ghidra idiom logger: fn = (*(*(void**)owner))[1]; fn(owner, msgType, msg).
 * INFERRED: vft[1] = log(void*, int, const char*) — QtMsgType 2 = qWarning,
 * 3 = qCritical (CFileBased.cpp:35). Trả về giá trị log (vd 140440a10 @122
 * dùng ret & ~0xFF làm packed return). */
typedef long long (*LogFn)(void *self, int msgType, const char *msg);
inline long long logMsg(void *owner, int msgType, const char *msg)
{
    long long *vft = *reinterpret_cast<long long **>(owner);
    return reinterpret_cast<LogFn>(vft[1])(owner, msgType, msg);
}

/* Node tree — _Isnil tại +0x19 (common_ghidra_types.h MsvcStdMapHeader). */
inline bool isNilNode(long long *node)
{
    return *(unsigned char *)(reinterpret_cast<char *>(node) + 0x19) != 0;
}

/* MsvcString → data ptr (SSO ≤ 0xF → inline_buf, ngược lại heap). */
inline const char *msvcStrData(const MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

/* Ghidra idiom reset MsvcString → rỗng SSO (size=0, cap=0xF, u=0)
 * (vd 140440a10 @115-117/262-264). */
inline void resetEmptySso(MsvcStdString *s)
{
    memset(s, 0, sizeof(MsvcStdString) - sizeof(uint64_t)); /* 0x18 byte */
    s->capacity = 0xF;
}

/* Free heap buffer MsvcString (cap > 0xF) + reset rỗng SSO — fold guard
 * _invalid_parameter_noinfo_noreturn (0xfff/0x1f; CFileBased.cpp:346-348). */
inline void freeAndResetSso(MsvcStdString *s)
{
    if (s->capacity > 0xF)
        thunk_FUN_140e3676c(s->u.heap_ptr);
    resetEmptySso(s);
}

/* MSVC move idiom: ptr &= ~0xFF (xóa low byte sau khi move — vd Ghidra
 * 140440a10:117/264). */
inline void *clearLowByte(void *p)
{
    return reinterpret_cast<void *>(
        reinterpret_cast<uintptr_t>(p) & ~static_cast<uintptr_t>(0xFF));
}

/* ---- structs (layout từ bằng chứng Ghidra) ---- */

/* Node tree 0x58 (tag → {i64, string}) — layout FUN_14047df80/e130
 * @06.c:5430-5456/5509-5529: 3 link ptr @+0x00/+0x08/+0x10 (init = self),
 * flags u16 @+0x18 (0x101 khi init head; +0x19 = _Isnil), tag u32 @+0x20,
 * +0x28 = tag trùng (Ghidra 06.c:5451), i64 @+0x30, MsvcString @+0x38.
 * Head node: +0x08 = root (FUN_14047e860 @06.c:5820-5821, FUN_140441180
 * @295: bắt đầu walk từ (*map)[1]). */
struct TagNode0x58 {
    long long link00;      /* +0x00 — left (nhánh tag ≤) */
    long long parent08;    /* +0x08 — parent; head: root */
    long long link10;      /* +0x10 — right (nhánh tag >) */
    uint16_t  flags18;     /* +0x18 — 0x101 khi init; +0x19 = _Isnil */
    uint32_t  tag;         /* +0x20 */
    uint32_t  tagDup28;    /* +0x28 — UNKNOWN: tag trùng khi build từ record */
    int64_t   value30;     /* +0x30 */
    MsvcStdString str38;   /* +0x38 */
};                         /* sizeof = 0x58 */

/* Init head sentinel 0x58 (Ghidra idiom @140440a10:140-144/188-192,
 * 141370:480-484, 14047df80 @06.c:5430-5434). */
inline TagNode0x58 *newTreeHead0x58()
{
    TagNode0x58 *n = static_cast<TagNode0x58 *>(FUN_140e361a4(0x58));
    n->link00  = reinterpret_cast<long long>(n);
    n->parent08 = reinterpret_cast<long long>(n);
    n->link10  = reinterpret_cast<long long>(n);
    n->flags18 = 0x101;
    return n;
}

/* String-key map node 0x68 — key MsvcString @+0x20, value @+0x40
 * (precedent CFileBased RowMapNode; FUN_140441180 chỉ đọc key@+0x20/value
 * @+0x40 qua find walk @295-317; link +0x00 = left, +0x08 = parent,
 * +0x10 = right; _Isnil @+0x19). */
struct StrKeyNode0x68 {
    long long link00;      /* +0x00 — left (nhánh key ≤) */
    long long parent08;    /* +0x08 — parent; head: root */
    long long link10;      /* +0x10 — right (nhánh key >) */
    uint16_t  flags18;     /* +0x18 — +0x19 = _Isnil */
    MsvcStdString key;     /* +0x20 */
    long long value40;     /* +0x40 — value slot; FUN_140441180 trả &value */
};                         /* sizeof ≥ 0x60; tag @+0x60 (CFileBased: == 2) */

/* KeyEntry — stride 0x60 của vector entry trả bởi findEntryByKeyBlock
 * (Ghidra 100-103: piVar5 += 0x18 (int*) = 0x60 byte; 129: +0x40 C-string;
 * 203: +0x30 map header; 208: +0x08 id truyền vft[5]). */
struct KeyEntry {
    int32_t  flag;             /* +0x00 — vòng quét dừng khi *entry == 0 */
    int32_t  pad04;
    int64_t  id;               /* +0x08 — truyền owner vft[5] (Ghidra 208) */
    char     pad10[0x20];      /* +0x10..0x2F — UNKNOWN */
    MsvcStdMapHeader paramMap; /* +0x30 — {head,size}: rowField30 (Ghidra 203) */
    const char *str40;         /* +0x40 — C-string → FUN_1404814b0 (Ghidra 129) */
    char     pad48[0x18];      /* +0x48..0x5F — UNKNOWN (stride 0x60) */
};

/* Record0x30 (Ghidra 126-148): {u32 magic = 0x90636d71, i64 = 0,
 * MsvcString ← entry->str40}. UNKNOWN: ý nghĩa magic. */
struct Record0x30 {
    uint32_t magic;       /* +0x00 — 0x90636d71 (Ghidra 126) */
    uint32_t pad04;
    int64_t  zero08;      /* +0x08 — 0 (Ghidra 127/137) */
    MsvcStdString str10;  /* +0x10 — FUN_1404814b0(entry->str40, '\0') */
};                        /* sizeof = 0x30 */

/* Composite key {domain u32, namespace i64, alias MsvcString} — dùng bởi
 * findKeyEntryByAlias (@81-98), buildSelectBlobQuery (@1556-1564),
 * findEntryInCompositeMap (@1854), findEntryByKeyBlock (@2563),
 * loadEntryFromSqlite (@2659), loadEntryFromChrFiles (@2847). */
struct KeystoreCompositeKey {
    uint32_t domain;          /* +0x00 */
    uint32_t pad04;
    int64_t  ns;              /* +0x08 */
    MsvcStdString alias;      /* +0x10 */
};                            /* sizeof = 0x30 */

/* Node tree 0x68 của composite-key map (key @+0x20, vector<KeyEntry> @+0x50)
 * — FUN_140443e50 @2650 trả lVar8 + 0x50, FUN_140444070 @2791-2809 cấp phát
 * 0x68 byte và copy vector vào node + 10 qword (+0x50). */
struct CompositeEntryNode0x68 {
    long long link00;             /* +0x00 — left */
    long long parent08;           /* +0x08 — parent; head: root */
    long long link10;             /* +0x10 — right */
    uint16_t  flags18;            /* +0x18 — +0x19 = _Isnil */
    KeystoreCompositeKey key;     /* +0x20..+0x4F */
    KeyEntry *vecBegin;           /* +0x50 */
    KeyEntry *vecEnd;             /* +0x58 */
    KeyEntry *vecCap;             /* +0x60 */
};                                /* sizeof = 0x68 */

} // namespace

bool parseKeystoreChrFileBlob(int64_t loaderSelf, const MsvcStdString *chrBlob,
                              MsvcStdMapHeader *outMap, void *extraCtx);
void *mapAtStrKey(long long *map, const void *key);
void insertTagParamNode(long long *map, const uint32_t *paramRec);
inline bool FUN_140446270(long long loader, long long *chrData,
                          long long *outParamMap, void *ctx)
{
    return parseKeystoreChrFileBlob(
        static_cast<int64_t>(loader),
        reinterpret_cast<const MsvcStdString *>(chrData),
        reinterpret_cast<MsvcStdMapHeader *>(outParamMap), ctx);
}
inline uint64_t *FUN_140441180(int64_t *map, const MsvcStdString *key)
{
    return static_cast<uint64_t *>(mapAtStrKey(reinterpret_cast<long long *>(map), key));
}
inline void FUN_140443b20(MsvcStdMapHeader *map, const TagNode0x58 *entryFields)
{
    insertTagParamNode(reinterpret_cast<long long *>(map),
                       reinterpret_cast<const uint32_t *>(&entryFields->tag));
}

/* ============================================================================
 * [VA: 0x140440a10 | MOBILeditForensic.exe.c:701799 | FUN_140440a10]
 * Reconstructed: qunlocking::CKeystoreStore::findKeyEntryByAlias
 *                (INFERRED — tra cứu key entry theo domain/namespace/alias,
 *                kiểm tra tương thích tham số KeyMaster và gọi owner vft[5])
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 14-269: stol(nsStr) → KeystoreCompositeKey{domain, ns, alias} →
 *                findEntryByKeyBlock → quét entry (flag != 0) → build
 *                Record0x30 (0x90636d71) + parameter map →
 *                checkParameterCompatibility → owner->vft[5](1, &entry->id,
 *                checkedParams, ...).
 * ============================================================================ */
uint64_t CKeystoreStore::findKeyEntryByAlias(uint32_t domain,
                                             int64_t **nsStr,
                                             int64_t *alias,
                                             int64_t *param5,
                                             uint64_t param6,
                                             int64_t param7)
{
    /* Ghidra 82-97: std::stol(nsStr, nullptr, 10) với kiểm tra errno == ERANGE (0x22). */
    int *errPtr = _errno();
    const char *nsData = reinterpret_cast<const char *>(nsStr);
    if (reinterpret_cast<uintptr_t>(nsStr[3]) > 0xFU)
        nsData = reinterpret_cast<const char *>(*nsStr);
    *errPtr = 0;
    char *endPtr = nullptr;
    long parsedNs = strtol(nsData, &endPtr, 10);
    if (nsData == endPtr)
        std::_Xinvalid_argument("invalid stol argument"); /* WARNING: Subroutine does not return */
    if (*errPtr == 0x22)
        std::_Xout_of_range("stol argument out of range"); /* WARNING: Subroutine does not return */

    /* Ghidra 81, 97-99: composite key {domain, parsedNs, copy(alias)}. */
    KeystoreCompositeKey keyBlock;
    keyBlock.domain = domain;
    keyBlock.pad04  = 0;
    keyBlock.ns     = static_cast<int64_t>(parsedNs);
    FUN_140293c50(&keyBlock.alias, alias);

    void **vecPair = this->findEntryByKeyBlock(&keyBlock, 10U, alias);

    /* Ghidra 100-103: tìm KeyEntry đầu tiên có flag == 0 (USRPKEY/USRSKEY, stride 0x60). */
    KeyEntry *cur = static_cast<KeyEntry *>(vecPair[0]);
    KeyEntry *end = static_cast<KeyEntry *>(vecPair[1]);
    KeyEntry *found = nullptr;
    for (; cur != end; ++cur) {
        if (cur->flag == 0) {
            found = cur;
            break;
        }
    }

    /* Ghidra 104-117: hủy keyBlock.alias. */
    freeAndResetSso(&keyBlock.alias);

    if (found == nullptr) {
        /* Ghidra 119-123: log qCritical (type 3) "Key entry not found." */
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "Key entry not found.", 10,
                          reinterpret_cast<int64_t>(alias)));
        uint64_t logRet = static_cast<uint64_t>(logMsg(this->m_owner, 3, msg));
        return logRet & ~static_cast<uint64_t>(0xFF);
    }

    /* Ghidra 126-129: khởi tạo Record0x30 {0x90636d71, 0, str40}. */
    Record0x30 rec;
    rec.magic  = 0x90636d71U;
    rec.pad04  = 0;
    rec.zero08 = 0;
    FUN_1404814b0(&rec.str10, reinterpret_cast<const char *>(&found->str40), '\0');

    MsvcStdString tmpOutStr;
    resetEmptySso(&tmpOutStr);

    /* Ghidra 136-170: map[0] = copy(param5); map[1] = build từ vector<Record0x30>{rec}. */
    long long twoMaps[4];
    twoMaps[0] = reinterpret_cast<long long>(newTreeHead0x58());
    twoMaps[1] = 0;
    FUN_140420320(&twoMaps[0], reinterpret_cast<long long *>(param5), 0U,
                  reinterpret_cast<long long *>(alias));

    Record0x30 recCopy;
    recCopy.magic  = rec.magic;
    recCopy.pad04  = 0;
    recCopy.zero08 = rec.zero08;
    FUN_140293c50(&recCopy.str10, &rec.str10);

    Record0x30 *recVecBeg = static_cast<Record0x30 *>(FUN_140e361a4(sizeof(Record0x30)));
    Record0x30 *recVec[3] = { recVecBeg, recVecBeg + 1, recVecBeg + 1 };
    recVecBeg->magic  = recCopy.magic;
    recVecBeg->pad04  = 0;
    recVecBeg->zero08 = recCopy.zero08;
    FUN_140293c50(&recVecBeg->str10, &recCopy.str10);

    FUN_14047df80(&twoMaps[2], reinterpret_cast<const long long *>(recVec));

    /* Ghidra 171-201: gộp 2 map thành combinedMap qua FUN_14047e130. */
    long long *mapArrBeg = static_cast<long long *>(FUN_140e361a4(0x20));
    long long *mapArr[3] = { mapArrBeg, mapArrBeg + 4, mapArrBeg + 4 };
    for (int i = 0; i < 2; ++i) {
        mapArrBeg[i * 2]     = reinterpret_cast<long long>(newTreeHead0x58());
        mapArrBeg[i * 2 + 1] = 0;
        FUN_140420320(&mapArrBeg[i * 2], &twoMaps[i * 2], 0U,
                      reinterpret_cast<long long *>(alias));
    }

    long long combinedMap[2] = { 0, 0 };
    FUN_14047e130(combinedMap, mapArr);

    /* Ghidra 202-208: checkParameterCompatibility → gọi owner->vft[5]. */
    long long checkedMap[2] = { 0, 0 };
    int64_t *checkedPtr = this->checkParameterCompatibility(
        reinterpret_cast<int64_t *>(checkedMap),
        reinterpret_cast<int64_t *>(combinedMap),
        reinterpret_cast<int64_t *>(&found->paramMap));

    typedef uint8_t (*EntryOpFn)(void *self, int op, int64_t *entryId,
                                 int64_t *checkedParams, MsvcStdMapHeader *entryParams,
                                 MsvcStdString *tmpStr, uint64_t p6, int64_t p7);
    long long *ownerVft = *reinterpret_cast<long long **>(this->m_owner);
    uint8_t ok = reinterpret_cast<EntryOpFn>(ownerVft[5])(
        this->m_owner, 1, &found->id, checkedPtr, &found->paramMap,
        &tmpOutStr, param6, param7);

    /* Ghidra 209-265: RAII cleanup theo đúng thứ tự hủy của MSVC. */
    FUN_1403e9060(checkedMap, checkedMap,
                  *reinterpret_cast<long long *>(checkedMap[0] + 8));
    thunk_FUN_140e3676c(reinterpret_cast<void *>(checkedMap[0]));

    FUN_1403e9060(combinedMap, combinedMap,
                  *reinterpret_cast<long long *>(combinedMap[0] + 8));
    thunk_FUN_140e3676c(reinterpret_cast<void *>(combinedMap[0]));

    for (int i = 0; i < 2; ++i) {
        FUN_1403e9060(&mapArrBeg[i * 2], &mapArrBeg[i * 2],
                      *reinterpret_cast<long long *>(mapArrBeg[i * 2] + 8));
        thunk_FUN_140e3676c(reinterpret_cast<void *>(mapArrBeg[i * 2]));
    }
    thunk_FUN_140e3676c(mapArrBeg);

    _eh_vector_destructor_iterator_(twoMaps, 0x10, 2, FUN_1403ea8e0);

    FUN_1403ea910(reinterpret_cast<long long>(recVecBeg));
    thunk_FUN_140e3676c(recVecBeg);

    _eh_vector_destructor_iterator_(&recCopy, sizeof(Record0x30), 1, FUN_1403ea910);
    freeAndResetSso(&tmpOutStr);
    tmpOutStr.u.heap_ptr = static_cast<char *>(clearLowByte(tmpOutStr.u.heap_ptr));
    FUN_1403ea910(reinterpret_cast<long long>(&rec));

    return static_cast<uint64_t>(ok);
}

/* ============================================================================
 * [VA: 0x140441000 | MOBILeditForensic.exe.c:702060 | FUN_140441000]
 * Reconstructed: qunlocking::appendCString
 *                (INFERRED — strlen thủ công + std::string::append)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 272-283: đếm độ dài chuỗi kết thúc '\0' → FUN_1403137b0(dst, src, len).
 * ============================================================================ */
void appendCString(long long *dst, const char *src)
{
    size_t len = 0;
    while (src[len] != '\0')
        ++len;
    FUN_1403137b0(dst, src, len);
}

/* ============================================================================
 * [VA: 0x140441180 | MOBILeditForensic.exe.c:702075 | FUN_140441180]
 * Reconstructed: qunlocking::mapAtStrKey
 *                (INFERRED — std::map<std::string, T>::at; ném out_of_range)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 286-317: lower_bound trên cây StrKeyNode0x68 (key @+0x20, value @+0x40)
 *                dùng FUN_14041eed0; không khớp → _Xout_of_range.
 * ============================================================================ */
void *mapAtStrKey(long long *map, const void *key)
{
    StrKeyNode0x68 *head = reinterpret_cast<StrKeyNode0x68 *>(*map);
    StrKeyNode0x68 *cur  = reinterpret_cast<StrKeyNode0x68 *>(head->parent08);
    StrKeyNode0x68 *cand = head;

    while (!isNilNode(reinterpret_cast<long long *>(cur))) {
        int cmp = FUN_14041eed0(&cur->key, key);
        if (static_cast<signed char>(cmp) < 0) {
            cur = reinterpret_cast<StrKeyNode0x68 *>(cur->link10);
        } else {
            cand = cur;
            cur  = reinterpret_cast<StrKeyNode0x68 *>(cur->link00);
        }
    }

    if (!isNilNode(reinterpret_cast<long long *>(cand)) &&
        static_cast<signed char>(FUN_14041eed0(key, &cand->key)) >= 0) {
        return &cand->value40;
    }

    /* WARNING: Subroutine does not return */
    std::_Xout_of_range("invalid map<K, T> key");
    return nullptr;
}

/* ============================================================================
 * [VA: 0x140441240 | MOBILeditForensic.exe.c:702110 | FUN_140441240]
 * Reconstructed: qunlocking::resolveStringVecCursor
 *                (INFERRED — tính con trỏ phần tử stride 0x20 từ chỉ số hoặc tìm)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 320-338: nếu *cursor >= 0 → begin + idx*0x20; ngược lại gọi
 *                FUN_140421ca0(begin, end, cursor+2) và lưu lại chỉ số >> 5.
 * ============================================================================ */
long long *resolveStringVecCursor(long long *cursor, long long *outIter)
{
    long long *vec = reinterpret_cast<long long *>(cursor[1]);
    if (*cursor >= 0) {
        outIter[0] = *cursor * 0x20 + vec[0];
        outIter[1] = reinterpret_cast<long long>(cursor);
        return outIter;
    }

    long long *found = FUN_140421ca0(reinterpret_cast<long long *>(vec[0]),
                                     reinterpret_cast<long long *>(vec[1]),
                                     cursor + 2);
    vec        = reinterpret_cast<long long *>(cursor[1]);
    outIter[0] = reinterpret_cast<long long>(found);
    outIter[1] = reinterpret_cast<long long>(cursor);
    *cursor    = (reinterpret_cast<long long>(found) - vec[0]) >> 5;
    return outIter;
}

/* ============================================================================
 * [VA: 0x140441370 | MOBILeditForensic.exe.c:702132 | FUN_140441370]
 * Reconstructed: qunlocking::CKeystoreStore::checkParameterCompatibility
 *                (INFERRED — đối chiếu KM_TAG_ALGORITHM 0x10000002,
 *                KM_TAG_BLOCK_MODE 0x20000004, KM_TAG_PADDING 0x20000006)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 341-492: kiểm tra 3 tag trên nodeVec so với rowField30; nếu
 *                block mode lệch thì xóa range 0x20000004 khỏi nodeVec và log
 *                qWarning; cuối hàm move-swap nodeVec sang outMap.
 * ============================================================================ */
int64_t *CKeystoreStore::checkParameterCompatibility(int64_t *outMap,
                                                     int64_t *nodeVec,
                                                     int64_t *rowField30)
{
    long long *reqMap   = reinterpret_cast<long long *>(nodeVec);
    long long *entryMap = reinterpret_cast<long long *>(rowField30);

    /* 1. KM_TAG_ALGORITHM = 0x10000002 (Ghidra 360-386) */
    {
        TagNode0x58 *head = reinterpret_cast<TagNode0x58 *>(*reqMap);
        TagNode0x58 *cur  = reinterpret_cast<TagNode0x58 *>(head->parent08);
        TagNode0x58 *cand = head;
        while (!isNilNode(reinterpret_cast<long long *>(cur))) {
            if (cur->tag < 0x10000002U) {
                cur = reinterpret_cast<TagNode0x58 *>(cur->link10);
            } else {
                cand = cur;
                cur  = reinterpret_cast<TagNode0x58 *>(cur->link00);
            }
        }
        if (!isNilNode(reinterpret_cast<long long *>(cand)) && cand->tag < 0x10000003U) {
            uint32_t alg = FUN_140431960(reqMap, 0x10000002U);
            if (static_cast<char>(FUN_14047e860(entryMap, 0x10000002U, alg)) == '\0') {
                MsvcStdString msgBuf;
                const char *msg = static_cast<const char *>(
                    FUN_140482120(&msgBuf, "Incompatible algorithm", alg,
                                  reinterpret_cast<int64_t>(rowField30)));
                logMsg(this->m_owner, 3, msg);
            }
        }
    }

    /* 2. KM_TAG_BLOCK_MODE = 0x20000004 (Ghidra 387-451) */
    {
        TagNode0x58 *head = reinterpret_cast<TagNode0x58 *>(*reqMap);
        TagNode0x58 *cur  = reinterpret_cast<TagNode0x58 *>(head->parent08);
        TagNode0x58 *cand = head;
        while (!isNilNode(reinterpret_cast<long long *>(cur))) {
            if (cur->tag < 0x20000004U) {
                cur = reinterpret_cast<TagNode0x58 *>(cur->link10);
            } else {
                cand = cur;
                cur  = reinterpret_cast<TagNode0x58 *>(cur->link00);
            }
        }
        if (!isNilNode(reinterpret_cast<long long *>(cand)) && cand->tag < 0x20000005U) {
            uint32_t mode = FUN_140431ad0(reqMap, 0x20000004U);
            if (static_cast<char>(FUN_14047e860(entryMap, 0x20000004U, mode)) == '\0') {
                /* equal_range(0x20000004) + erase range (Ghidra 407-445) */
                TagNode0x58 *upper = head;
                TagNode0x58 *root  = reinterpret_cast<TagNode0x58 *>(head->parent08);
                TagNode0x58 *lower = head;
                TagNode0x58 *walk  = root;
                uint32_t lastTag   = mode;
                while (!isNilNode(reinterpret_cast<long long *>(walk))) {
                    lastTag = walk->tag;
                    if (lastTag < 0x20000004U) {
                        walk = reinterpret_cast<TagNode0x58 *>(walk->link10);
                    } else {
                        if (isNilNode(reinterpret_cast<long long *>(upper)) &&
                            lastTag > 0x20000004U) {
                            upper = walk;
                        }
                        lower = walk;
                        walk  = reinterpret_cast<TagNode0x58 *>(walk->link00);
                    }
                }
                TagNode0x58 *ubWalk = isNilNode(reinterpret_cast<long long *>(upper))
                    ? root
                    : reinterpret_cast<TagNode0x58 *>(upper->link00);
                while (!isNilNode(reinterpret_cast<long long *>(ubWalk))) {
                    if (ubWalk->tag < 0x20000005U) {
                        ubWalk = reinterpret_cast<TagNode0x58 *>(ubWalk->link10);
                    } else {
                        upper  = ubWalk;
                        ubWalk = reinterpret_cast<TagNode0x58 *>(ubWalk->link00);
                    }
                }
                long long rangePair[2] = {
                    reinterpret_cast<long long>(lower),
                    reinterpret_cast<long long>(upper)
                };
                FUN_14043bb70(reqMap, rangePair);

                MsvcStdString msgBuf;
                const char *msg = static_cast<const char *>(
                    FUN_140482120(&msgBuf, "Incompatible block mode", lastTag,
                                  reinterpret_cast<int64_t>(lower)));
                logMsg(this->m_owner, 2, msg);
            }
        }
    }

    /* 3. KM_TAG_PADDING = 0x20000006 (Ghidra 452-477) */
    {
        TagNode0x58 *head = reinterpret_cast<TagNode0x58 *>(*reqMap);
        TagNode0x58 *cur  = reinterpret_cast<TagNode0x58 *>(head->parent08);
        TagNode0x58 *cand = head;
        while (!isNilNode(reinterpret_cast<long long *>(cur))) {
            if (cur->tag < 0x20000006U) {
                cur = reinterpret_cast<TagNode0x58 *>(cur->link10);
            } else {
                cand = cur;
                cur  = reinterpret_cast<TagNode0x58 *>(cur->link00);
            }
        }
        if (!isNilNode(reinterpret_cast<long long *>(cand)) && cand->tag < 0x20000007U) {
            uint32_t pad = FUN_140431c40(reqMap, 0x20000006U);
            if (static_cast<char>(FUN_14047e860(entryMap, 0x20000006U, pad)) == '\0') {
                MsvcStdString msgBuf;
                const char *msg = static_cast<const char *>(
                    FUN_140482120(&msgBuf, "Incompatible padding", pad,
                                  reinterpret_cast<int64_t>(rowField30)));
                logMsg(this->m_owner, 2, msg);
            }
        }
    }

    /* Ghidra 478-491: khởi tạo head rỗng cho outMap rồi swap với nodeVec. */
    TagNode0x58 *emptyHead = newTreeHead0x58();
    outMap[0]  = nodeVec[0];
    nodeVec[0] = reinterpret_cast<int64_t>(emptyHead);
    outMap[1]  = nodeVec[1];
    nodeVec[1] = 0;
    return outMap;
}

/* ============================================================================
 * [VA: 0x140441660 | MOBILeditForensic.exe.c:702287 | FUN_140441660]
 * Reconstructed: qunlocking::enableManualArgIndexing
 *                (INFERRED — fmt::arg_id check: chuyển sang manual indexing -1)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 495-504: nếu *(i64*)(ctx + 0x18) <= 0 → gán -1; ngược lại ném lỗi.
 * ============================================================================ */
void enableManualArgIndexing(int64_t ctx)
{
    int64_t *nextArgId = reinterpret_cast<int64_t *>(ctx + 0x18);
    if (*nextArgId < 1) {
        *nextArgId = -1;
        return;
    }
    /* WARNING: Subroutine does not return */
    FUN_14043e170("Can not switch from automatic to manual indexing");
}

/* ============================================================================
 * [VA: 0x140441690 | MOBILeditForensic.exe.c:702300 | FUN_140441690]
 * Reconstructed: qunlocking::clearCompositeEntryMap
 *                (INFERRED — std::_Tree::clear cho cây CompositeEntryNode0x68)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 507-519: gọi FUN_140421930 xóa toàn bộ nút con, reset head → self,
 *                size = 0.
 * ============================================================================ */
void clearCompositeEntryMap(long long *map)
{
    long long head = map[0];
    FUN_140421930(map, map, *reinterpret_cast<long long *>(head + 8));
    *reinterpret_cast<long long *>(head + 8)    = head;
    *reinterpret_cast<long long *>(head)        = head;
    *reinterpret_cast<long long *>(head + 0x10) = head;
    map[1] = 0;
}

/* ============================================================================
 * [VA: 0x1404416d0 | MOBILeditForensic.exe.c:702316 | FUN_1404416d0]
 * Reconstructed: qunlocking::clearTagParamMap
 *                (INFERRED — std::_Tree::clear cho cây TagNode0x58)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 522-534: gọi FUN_1403e9060 xóa cây, reset head → self, size = 0.
 * ============================================================================ */
void clearTagParamMap(long long *map)
{
    long long head = map[0];
    FUN_1403e9060(map, map, *reinterpret_cast<long long *>(head + 8));
    *reinterpret_cast<long long *>(head + 8)    = head;
    *reinterpret_cast<long long *>(head)        = head;
    *reinterpret_cast<long long *>(head + 0x10) = head;
    map[1] = 0;
}

/* ============================================================================
 * [VA: 0x140441730 | MOBILeditForensic.exe.c:702332 | FUN_140441730]
 * Reconstructed: qunlocking::compareMsvcStrings
 *                (INFERRED — std::string::compare lexicographical 3-way)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 537-565: memcmp trên min(lenA, lenB); bằng nhau → -1 / 0 / +1 theo độ dài.
 * ============================================================================ */
int compareMsvcStrings(const MsvcStdString *a, const MsvcStdString *b)
{
    uint64_t lenB = b->size;
    uint64_t lenA = a->size;
    const char *ptrB = msvcStrData(b);
    const char *ptrA = msvcStrData(a);
    uint64_t minLen = (lenB < lenA) ? lenB : lenA;

    int cmp = memcmp(ptrA, ptrB, static_cast<size_t>(minLen));
    if (cmp == 0) {
        if (lenA < lenB)
            return -1;
        cmp = static_cast<int>(lenB < lenA);
    }
    return cmp;
}

/* ============================================================================
 * [VA: 0x1404417e0 | MOBILeditForensic.exe.c:702364 | FUN_1404417e0]
 * Reconstructed: qunlocking::containsTagInMap
 *                (INFERRED — kiểm tra sự tồn tại của KeyMaster tag u32 trong cây)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 568-597: lower_bound theo tag u32 @+0x20 → trả true nếu !isNil && tag <= target.
 * ============================================================================ */
bool containsTagInMap(long long *map, uint32_t tag)
{
    TagNode0x58 *head = reinterpret_cast<TagNode0x58 *>(*map);
    TagNode0x58 *cur  = reinterpret_cast<TagNode0x58 *>(head->parent08);
    TagNode0x58 *cand = head;

    while (!isNilNode(reinterpret_cast<long long *>(cur))) {
        if (cur->tag < tag) {
            cur = reinterpret_cast<TagNode0x58 *>(cur->link10);
        } else {
            cand = cur;
            cur  = reinterpret_cast<TagNode0x58 *>(cur->link00);
        }
    }
    return !isNilNode(reinterpret_cast<long long *>(cand)) && cand->tag <= tag;
}

/* ============================================================================
 * [VA: 0x140441830 | MOBILeditForensic.exe.c:702397 | FUN_140441830]
 * Reconstructed: qunlocking::deallocateNodes0x68A
 *                (INFERRED — std::allocator<Node0x68>::deallocate instantiation A)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 600-614: MSVC large-alignment adjust (count * 0x68 > 0xfff) + delete.
 * ============================================================================ */
void deallocateNodes0x68A(void * /*alloc*/, void *ptr, int64_t count)
{
    /* ext: MSVC size/length guard (count * 0x68 > 0xfff → header[-1] check) */
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* ============================================================================
 * [VA: 0x140441870 | MOBILeditForensic.exe.c:702415 | FUN_140441870]
 * Reconstructed: qunlocking::deallocateNodes0x68B
 *                (INFERRED — std::allocator<Node0x68>::deallocate instantiation B)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 617-631: cùng mẫu deallocate phần tử 0x68 byte.
 * ============================================================================ */
void deallocateNodes0x68B(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* ============================================================================
 * [VA: 0x1404418b0 | MOBILeditForensic.exe.c:702433 | FUN_1404418b0]
 * Reconstructed: qunlocking::deallocateNodes0x58A
 *                (INFERRED — std::allocator<TagNode0x58>::deallocate instantiation A)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 634-648: deallocate phần tử 0x58 byte.
 * ============================================================================ */
void deallocateNodes0x58A(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* ============================================================================
 * [VA: 0x1404418f0 | MOBILeditForensic.exe.c:702451 | FUN_1404418f0]
 * Reconstructed: qunlocking::deallocateNodes0x68C
 *                (INFERRED — std::allocator<Node0x68>::deallocate instantiation C)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 651-665: deallocate phần tử 0x68 byte.
 * ============================================================================ */
void deallocateNodes0x68C(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* ============================================================================
 * [VA: 0x140441930 | MOBILeditForensic.exe.c:702469 | FUN_140441930]
 * Reconstructed: qunlocking::deallocateNodes0x68D
 *                (INFERRED — std::allocator<Node0x68>::deallocate instantiation D)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 668-682: deallocate phần tử 0x68 byte.
 * ============================================================================ */
void deallocateNodes0x68D(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* ============================================================================
 * [VA: 0x140441970 | MOBILeditForensic.exe.c:702487 | FUN_140441970]
 * Reconstructed: qunlocking::deallocateNodes0x58B
 *                (INFERRED — std::allocator<TagNode0x58>::deallocate instantiation B)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 685-699: deallocate phần tử 0x58 byte.
 * ============================================================================ */
void deallocateNodes0x58B(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* [FID Helper | MOBILeditForensic.exe.c:702505]
 * Library Function: std::allocator<T_0x28>::deallocate — VS 2019 Release
 * (stride 0x28 — vd component entry {u32, MsvcStdString} trong FUN_1404444a0). */
void fidDeallocateStride0x28(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* [FID Helper | MOBILeditForensic.exe.c:702533]
 * Library Function: std::allocator<T_0x30>::deallocate — VS 2019 Release
 * (stride 0x30 — vd Record0x30 trong FUN_140440a10). */
void fidDeallocateStride0x30(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* [FID Helper | MOBILeditForensic.exe.c:702561]
 * Library Function: std::allocator<T_0x60>::deallocate — VS 2019 Release
 * (stride 0x60 — vd KeyEntry vector). */
void fidDeallocateStride0x60(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* [FID Helper | MOBILeditForensic.exe.c:702589]
 * Library Function: std::allocator<T_0x08>::deallocate — VS 2019 Release
 * (stride 8 — pointer/qword vector). */
void fidDeallocateStride0x08(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* ============================================================================
 * [VA: 0x140441af0 | MOBILeditForensic.exe.c:702632 | FUN_140441af0]
 * Reconstructed: qunlocking::deallocateStride0x10
 *                (INFERRED — std::allocator<T_0x10>::deallocate; count << 4)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 825-839: MSVC large-alignment guard (count * 16 > 0xfff) + delete.
 * ============================================================================ */
void deallocateStride0x10(void * /*alloc*/, void *ptr, int64_t count)
{
    (void)count;
    thunk_FUN_140e3676c(ptr);
}

/* ============================================================================
 * [VA: 0x140441b50 | MOBILeditForensic.exe.c:702650 | FUN_140441b50]
 * Reconstructed: qunlocking::getLocaleDecimalPoint
 *                (INFERRED — std::numpunct<char>::do_decimal_point @+0x18)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 842-846: trả byte tại self + 0x18.
 * ============================================================================ */
uint8_t getLocaleDecimalPoint(int64_t self)
{
    return *reinterpret_cast<const uint8_t *>(self + 0x18);
}

/* ============================================================================
 * [VA: 0x140441b60 | MOBILeditForensic.exe.c:702658 | FUN_140441b60]
 * Reconstructed: qunlocking::getLocaleFalseName
 *                (INFERRED — std::numpunct<char>::do_falsename từ C-str @+0x20)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 849-866: zero-init outStr → strlen(*(char**)(self + 0x20)) → assign.
 * ============================================================================ */
MsvcStdString *getLocaleFalseName(int64_t self, MsvcStdString *outStr)
{
    const char *src = *reinterpret_cast<const char *const *>(self + 0x20);
    memset(outStr, 0, sizeof(MsvcStdString));
    size_t len = 0;
    while (src[len] != '\0')
        ++len;
    FUN_1400ff800(outStr, src, len);
    return outStr;
}

/* ============================================================================
 * [VA: 0x140441ba0 | MOBILeditForensic.exe.c:702679 | FUN_140441ba0]
 * Reconstructed: qunlocking::getLocaleGrouping
 *                (INFERRED — std::numpunct<char>::do_grouping từ C-str @+0x10)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 869-886: zero-init outStr → strlen(*(char**)(self + 0x10)) → assign.
 * ============================================================================ */
MsvcStdString *getLocaleGrouping(int64_t self, MsvcStdString *outStr)
{
    const char *src = *reinterpret_cast<const char *const *>(self + 0x10);
    memset(outStr, 0, sizeof(MsvcStdString));
    size_t len = 0;
    while (src[len] != '\0')
        ++len;
    FUN_1400ff800(outStr, src, len);
    return outStr;
}

/* ============================================================================
 * [VA: 0x140441be0 | MOBILeditForensic.exe.c:702700 | FUN_140441be0]
 * Reconstructed: qunlocking::getLocaleThousandsSep
 *                (INFERRED — std::numpunct<char>::do_thousands_sep @+0x19)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 889-893: trả byte tại self + 0x19.
 * ============================================================================ */
uint8_t getLocaleThousandsSep(int64_t self)
{
    return *reinterpret_cast<const uint8_t *>(self + 0x19);
}

/* ============================================================================
 * [VA: 0x140441bf0 | MOBILeditForensic.exe.c:702708 | FUN_140441bf0]
 * Reconstructed: qunlocking::getLocaleTrueName
 *                (INFERRED — std::numpunct<char>::do_truename từ C-str @+0x28)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 896-913: zero-init outStr → strlen(*(char**)(self + 0x28)) → assign.
 * ============================================================================ */
MsvcStdString *getLocaleTrueName(int64_t self, MsvcStdString *outStr)
{
    const char *src = *reinterpret_cast<const char *const *>(self + 0x28);
    memset(outStr, 0, sizeof(MsvcStdString));
    size_t len = 0;
    while (src[len] != '\0')
        ++len;
    FUN_1400ff800(outStr, src, len);
    return outStr;
}

/* ============================================================================
 * [VA: 0x140441ca0 | MOBILeditForensic.exe.c:702729 | FUN_140441ca0]
 * Reconstructed: qunlocking::encodeKeystoreFilenameAlias
 *                (INFERRED — AOSP keystore filename encoding cho alias legacy:
 *                byte trong ['0'..'~'] (b - 0x30 < 0x4f) giữ nguyên; ngược lại
 *                mã hóa thành 2 ký tự: ('+' + ((signed char)b >> 6)) và
 *                ('0' + (b & 0x3f)), sau đó shrink_to_fit)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 916-1038: reserve(len * 2) → vòng lặp mã hóa từng byte → shrink_to_fit.
 * ============================================================================ */
MsvcStdString *encodeKeystoreFilenameAlias(int64_t /*unused*/,
                                           MsvcStdString *outEncoded,
                                           const MsvcStdString *rawAlias)
{
    resetEmptySso(outEncoded);
    uint64_t inLen = rawAlias->size;
    if (inLen * 2 > 0xFU) {
        FUN_14030e560(outEncoded, static_cast<long long>(inLen * 2));
        outEncoded->size = 0;
        inLen = rawAlias->size;
    }

    const uint8_t *src = reinterpret_cast<const uint8_t *>(msvcStrData(rawAlias));
    const uint8_t *end = src + inLen;

    auto pushChar = [&](char ch) {
        if (outEncoded->size < outEncoded->capacity) {
            char *buf = (outEncoded->capacity > 0xFU)
                ? outEncoded->u.heap_ptr
                : outEncoded->u.inline_buf;
            buf[outEncoded->size]     = ch;
            buf[outEncoded->size + 1] = '\0';
            outEncoded->size += 1;
        } else {
            FUN_140305c00(outEncoded, 1,
                          reinterpret_cast<uintptr_t>(outEncoded) & 0xFFU, ch);
        }
    };

    for (; src != end; ++src) {
        uint8_t b = *src;
        if (static_cast<uint8_t>(b - 0x30U) < 0x4FU) {
            pushChar(static_cast<char>(b));
        } else {
            char prefix = static_cast<char>((static_cast<signed char>(b) >> 6) + '+');
            pushChar(prefix);
            char low = static_cast<char>((b & 0x3FU) + 0x30U);
            pushChar(low);
        }
    }

    /* Ghidra 985-1036: std::string::shrink_to_fit(). */
    if (outEncoded->capacity > 0xFU) {
        uint64_t curLen = outEncoded->size;
        if (curLen < 0x10U) {
            char *oldHeap = outEncoded->u.heap_ptr;
            memcpy(outEncoded->u.inline_buf, oldHeap, static_cast<size_t>(curLen + 1));
            thunk_FUN_140e3676c(oldHeap);
            outEncoded->capacity = 0xFU;
        } else {
            uint64_t targetCap = curLen | 0xFU;
            if (targetCap > 0x7FFFFFFFFFFFFFFFULL)
                targetCap = 0x7FFFFFFFFFFFFFFFULL;
            if (targetCap < outEncoded->capacity) {
                char *newBuf = static_cast<char *>(
                    FUN_140e361a4(static_cast<size_t>(targetCap + 1)));
                memcpy(newBuf, outEncoded->u.heap_ptr,
                       static_cast<size_t>(outEncoded->size + 1));
                thunk_FUN_140e3676c(outEncoded->u.heap_ptr);
                outEncoded->u.heap_ptr = newBuf;
                outEncoded->capacity   = targetCap;
            }
        }
    }
    return outEncoded;
}

/* ============================================================================
 * [VA: 0x140442020 | MOBILeditForensic.exe.c:702855 | FUN_140442020]
 * Reconstructed: qunlocking::collectSqliteBlobEntryRow
 *                (INFERRED — callback của SQLite query persistent.sqlite: đọc
 *                các cột "key_type", "id", "subcomponent_type", "encrypted",
 *                "blob", "km_uuid" từ rowMap và đẩy KeyEntry 0x60 vào vector)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1043-1533: kiểm tra từng cột qua mapAtStrKey / lower_bound + std::function
 *                extractor (FUN_14043b860, FUN_14043b900, FUN_140431850); nếu đủ
 *                6 cột thì push_back KeyEntry vào *cbCtx; dọn rowMap ở cuối.
 * ============================================================================ */
void collectSqliteBlobEntryRow(void **cbCtx, long long *rowMap)
{
    /* cbCtx[0] = vector<KeyEntry>*; cbCtx[1] = sqlite loader context. */
    long long *outVec = static_cast<long long *>(cbCtx[0]);
    void *loaderCtx   = cbCtx[1];

    /* Local KeyEntry candidate (0x60 byte — Ghidra local_c8..local_70). */
    struct SqliteLoadedEntry {
        uint32_t      subcomponentType; /* +0x00 (local_c8[0]) */
        uint32_t      pad04;
        MsvcStdString blob;             /* +0x08 (local_c0..local_a8) */
        uint8_t       encrypted;        /* +0x28 (local_a0) */
        uint8_t       pad29[7];
        long long     paramHead;        /* +0x30 (local_98) */
        uint64_t      paramSize;        /* +0x38 (local_90) */
        MsvcStdString kmUuid;           /* +0x40 (local_88..uStack_70) */
    } entry;

    entry.subcomponentType = 0;
    entry.pad04            = 0;
    resetEmptySso(&entry.blob);
    entry.encrypted        = 0;
    memset(entry.pad29, 0, sizeof(entry.pad29));
    entry.paramHead        = reinterpret_cast<long long>(newTreeHead0x58());
    entry.paramSize        = 0;
    resetEmptySso(&entry.kmUuid);

    bool failed = true;

    /* Helper tra cứu cột trong rowMap (mirror mapAtStrKey @1157-1231 / 1254-1330). */
    auto lookupCol = [&](const char *colName) -> void * {
        MsvcStdString keyStr;
        resetEmptySso(&keyStr);
        FUN_1400ff800(&keyStr, colName, strlen(colName));
        void *valPtr = mapAtStrKey(rowMap, &keyStr);
        freeAndResetSso(&keyStr);
        return valPtr;
    };

    /* 1. Cột "key_type" (0x657079745f79656b — Ghidra 1148-1243) */
    void *keyTypeVal = lookupCol("key_type");
    struct FuncBuf { const void *vft; void *cap0; void *cap1; void * unused[4]; };
    FuncBuf fnKeyType = { &std__Func_impl_no_alloc_vftable, loaderCtx, nullptr, {} };
    bool ok = (keyTypeVal != nullptr) &&
              (*reinterpret_cast<const char *>(static_cast<const char *>(keyTypeVal) + 0x20) == '\0') &&
              FUN_14043b860(&fnKeyType, keyTypeVal);

    if (ok) {
        /* 2. Cột "id" (0x6469 — Ghidra 1246-1343) */
        void *idVal = lookupCol("id");
        FuncBuf fnId = { &std__Func_impl_no_alloc_vftable, loaderCtx, &entry.subcomponentType, {} };
        ok = (idVal != nullptr) &&
             (*reinterpret_cast<const char *>(static_cast<const char *>(idVal) + 0x20) == '\0') &&
             (static_cast<char>(FUN_14043b900(&fnId, idVal)) != '\0');
    }

    if (ok) {
        /* 3. Cột "subcomponent_type" (Ghidra 1350-1379) */
        uint32_t *subVal = static_cast<uint32_t *>(lookupCol("subcomponent_type"));
        if (subVal != nullptr &&
            *reinterpret_cast<const char *>(reinterpret_cast<const char *>(subVal) + 0x20) == '\0') {
            entry.subcomponentType = *subVal;

            /* 4. Cột "encrypted" (0x6574707972636e65 + 'd' — Ghidra 1380-1402) */
            int64_t *encVal = static_cast<int64_t *>(lookupCol("encrypted"));
            if (encVal != nullptr &&
                *reinterpret_cast<const char *>(reinterpret_cast<const char *>(encVal) + 0x20) == '\0') {
                entry.encrypted = static_cast<uint8_t>(*encVal != 0);

                /* 5. Cột "blob" (0x626f6c62 — Ghidra 1403-1417) */
                MsvcStdString blobKey;
                resetEmptySso(&blobKey);
                FUN_1400ff800(&blobKey, "blob", 4);
                FuncBuf fnBlob = { &std__Func_impl_no_alloc_vftable, nullptr, nullptr, {} };
                uint32_t blobOk = FUN_140431850(
                    rowMap, reinterpret_cast<long long *>(&blobKey),
                    reinterpret_cast<long long *>(&entry.blob),
                    reinterpret_cast<long long *>(&fnBlob));
                freeAndResetSso(&blobKey);

                if (static_cast<char>(blobOk) != '\0') {
                    /* 6. Cột "km_uuid" (0x646975755f6d6b — Ghidra 1418-1435) */
                    MsvcStdString uuidKey;
                    resetEmptySso(&uuidKey);
                    FUN_1400ff800(&uuidKey, "km_uuid", 7);
                    FuncBuf fnUuid = { &std__Func_impl_no_alloc_vftable, nullptr, nullptr, {} };
                    uint32_t uuidOk = FUN_140431850(
                        rowMap, reinterpret_cast<long long *>(&uuidKey),
                        reinterpret_cast<long long *>(&entry.kmUuid),
                        reinterpret_cast<long long *>(&fnUuid));
                    freeAndResetSso(&uuidKey);

                    if (static_cast<char>(uuidOk) != '\0')
                        failed = false;
                }
            }
        }
    }

    /* Ghidra 1519-1528: nếu đọc đủ toàn bộ cột → append vào vector<KeyEntry>. */
    if (!failed) {
        if (outVec[1] == outVec[2]) {
            FUN_140421360(outVec, reinterpret_cast<void *>(outVec[1]),
                          reinterpret_cast<long long>(&entry));
        } else {
            FUN_14042fef0(outVec, reinterpret_cast<void *>(outVec[1]),
                          reinterpret_cast<long long>(&entry));
            outVec[1] += 0x60;
        }
    }

    /* Ghidra 1529-1531: hủy entry tạm + giải phóng cây rowMap. */
    FUN_1404370d0(reinterpret_cast<long long>(&entry));
    FUN_1404219c0(rowMap, rowMap, *reinterpret_cast<long long *>(*rowMap + 8));
    thunk_FUN_140e3676c(reinterpret_cast<void *>(*rowMap));
}

/* ============================================================================
 * [VA: 0x140442940 | MOBILeditForensic.exe.c:703351 | FUN_140442940]
 * Reconstructed: qunlocking::buildSelectKeystoreBlobQuery
 *                (INFERRED — format câu truy vấn SQLite2 keyentry/blobentry/
 *                blobmetadata theo domain, namespace, alias)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1538-1574: đóng gói 3 fmt::basic_format_arg (uint domain, i64 ns,
 *                string_view alias) → FUN_140433830 với SQL template 0x15b byte.
 * ============================================================================ */
MsvcStdString *buildSelectKeystoreBlobQuery(MsvcStdString *outSql,
                                            const KeystoreCompositeKey *key)
{
    static const char kSqlTemplate[] =
        "\n\t\t\t\t\tSELECT\n\t\t\t\t\t\tke.id,\n\t\t\t\t\t\tke.key_type,"
        "\n\t\t\t\t\t\tke.km_uuid,\n\t\t\t\t\t\tbe.subcomponent_type,"
        "\n\t\t\t\t\t\tbe.blob,\n\t\t\t\t\t\tEXISTS(SELECT 1 FROM blobmetadata bm "
        "WHERE bm.blobentryid = be.id and tag != 4) AS encrypted"
        "\n\t\t\t\t\tFROM keyentry ke\n\t\t\t\t\tLEFT JOIN blobentry be "
        "ON be.keyentryid = ke.id\n\t\t\t\t\tWHERE ke.domain = {} and "
        "ke.namespace = {} and ke.alias = \"{}\"";

    struct FmtSqlView {
        const char *ptr;
        uint64_t    len;
    } sqlView = { kSqlTemplate, 0x15BU };

    #pragma pack(push, 4)
    struct PackedFmtData {
        uint64_t    desc0;
        uint64_t    desc1;
        uint64_t    desc2;
        uint32_t    domain;
        int64_t     ns;
        const char *aliasPtr;
        uint64_t    aliasLen;
    } argsData;
    #pragma pack(pop)

    argsData.desc0    = 0x2000000000000000ULL;
    argsData.desc1    = 0x3000000000000004ULL;
    argsData.desc2    = 0xC00000000000000CULL;
    argsData.domain   = key->domain;
    argsData.ns       = key->ns;
    argsData.aliasPtr = msvcStrData(&key->alias);
    argsData.aliasLen = key->alias.size;

    struct FmtArgsRef {
        uint64_t count;
        void    *data;
    } argsRef = { 3ULL, &argsData };

    FUN_140433830(outSql, &sqlView, &argsRef);
    return outSql;
}

/* ============================================================================
 * [VA: 0x140442a40 | MOBILeditForensic.exe.c:703393 | FUN_140442a40]
 * Reconstructed: qunlocking::eraseTagByPtr
 *                (INFERRED — equal_range + erase theo con trỏ uint32_t* tag)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1577-1623: tìm [lower, upper) cho *tagPtr trong cây TagNode0x58 rồi
 *                gọi FUN_14043bb70(map, &rangePair).
 * ============================================================================ */
void eraseTagByPtr(long long *map, const uint32_t *tagPtr)
{
    uint32_t target    = *tagPtr;
    TagNode0x58 *head  = reinterpret_cast<TagNode0x58 *>(*map);
    TagNode0x58 *root  = reinterpret_cast<TagNode0x58 *>(head->parent08);
    TagNode0x58 *upper = head;
    TagNode0x58 *lower = head;

    TagNode0x58 *cur = root;
    while (!isNilNode(reinterpret_cast<long long *>(cur))) {
        if (cur->tag < target) {
            cur = reinterpret_cast<TagNode0x58 *>(cur->link10);
        } else {
            if (isNilNode(reinterpret_cast<long long *>(upper)) && target < cur->tag)
                upper = cur;
            lower = cur;
            cur   = reinterpret_cast<TagNode0x58 *>(cur->link00);
        }
    }

    TagNode0x58 *ub = isNilNode(reinterpret_cast<long long *>(upper))
        ? root
        : reinterpret_cast<TagNode0x58 *>(upper->link00);
    while (!isNilNode(reinterpret_cast<long long *>(ub))) {
        if (target < ub->tag) {
            upper = ub;
            ub    = reinterpret_cast<TagNode0x58 *>(ub->link00);
        } else {
            ub = reinterpret_cast<TagNode0x58 *>(ub->link10);
        }
    }

    long long rangePair[2] = {
        reinterpret_cast<long long>(lower),
        reinterpret_cast<long long>(upper)
    };
    FUN_14043bb70(map, rangePair);
}

/* ============================================================================
 * [VA: 0x140442af0 | MOBILeditForensic.exe.c:703443 | FUN_140442af0]
 * Reconstructed: qunlocking::eraseTagByValue
 *                (INFERRED — equal_range + erase theo giá trị uint32_t tag)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1626-1673: tìm [lower, upper) cho tag u32 rồi gọi FUN_14043bb70.
 * ============================================================================ */
void eraseTagByValue(long long *map, uint32_t tag)
{
    TagNode0x58 *head  = reinterpret_cast<TagNode0x58 *>(*map);
    TagNode0x58 *root  = reinterpret_cast<TagNode0x58 *>(head->parent08);
    TagNode0x58 *upper = head;
    TagNode0x58 *lower = head;

    TagNode0x58 *cur = root;
    while (!isNilNode(reinterpret_cast<long long *>(cur))) {
        if (cur->tag < tag) {
            cur = reinterpret_cast<TagNode0x58 *>(cur->link10);
        } else {
            if (isNilNode(reinterpret_cast<long long *>(upper)) && tag < cur->tag)
                upper = cur;
            lower = cur;
            cur   = reinterpret_cast<TagNode0x58 *>(cur->link00);
        }
    }

    TagNode0x58 *ub = isNilNode(reinterpret_cast<long long *>(upper))
        ? root
        : reinterpret_cast<TagNode0x58 *>(upper->link00);
    while (!isNilNode(reinterpret_cast<long long *>(ub))) {
        if (tag < ub->tag) {
            upper = ub;
            ub    = reinterpret_cast<TagNode0x58 *>(ub->link00);
        } else {
            ub = reinterpret_cast<TagNode0x58 *>(ub->link10);
        }
    }

    long long rangePair[2] = {
        reinterpret_cast<long long>(lower),
        reinterpret_cast<long long>(upper)
    };
    FUN_14043bb70(map, rangePair);
}

/* ============================================================================
 * [VA: 0x140442b80 | MOBILeditForensic.exe.c:703494 | FUN_140442b80]
 * Reconstructed: qunlocking::dispatchVftSlot6ReturnArg
 *                (INFERRED — gọi vft[6] (+0x30) trên self rồi trả về outBuf)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1676-1681: (**(code**)(*self + 0x30))(); return param_2.
 * ============================================================================ */
void *dispatchVftSlot6ReturnArg(long long *self, void *outBuf)
{
    typedef void (*Slot6Fn)(long long *, void *);
    long long *vft = reinterpret_cast<long long *>(*self);
    reinterpret_cast<Slot6Fn>(vft[6])(self, outBuf);
    return outBuf;
}

/* ============================================================================
 * [VA: 0x140442ba0 | MOBILeditForensic.exe.c:703503 | FUN_140442ba0]
 * Reconstructed: qunlocking::setKeyParameterBytesFromSpan
 *                (INFERRED — kiểm tra KM_BYTES/KM_BIGNUM ((tagType + 0x80000000)
 *                & 0xEFFFFFFF) == 0, copy [begin, end) vào MsvcStdString @+0x10)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1686-1798: chỉ chấp nhận tag type 0x80000000 (KM_BIGNUM) hoặc
 *                0x90000000 (KM_BYTES); cấp phát chuỗi tạm từ [span[0], span[1])
 *                rồi move-assign vào *(MsvcStdString*)(param + 0x10).
 * ============================================================================ */
bool setKeyParameterBytesFromSpan(int64_t param, int tagType, const void *const *span)
{
    if (((static_cast<uint32_t>(tagType) + 0x80000000U) & 0xEFFFFFFFU) != 0U)
        return false;

    const char *srcBeg = static_cast<const char *>(span[0]);
    const char *srcEnd = static_cast<const char *>(span[1]);
    MsvcStdString tmp;
    resetEmptySso(&tmp);

    if (srcBeg != srcEnd) {
        uint64_t len = static_cast<uint64_t>(srcEnd - srcBeg);
        if (len > 0x7FFFFFFFFFFFFFFFULL)
            FUN_1400e7ad0(); /* WARNING: Subroutine does not return */
        FUN_1400ff800(&tmp, srcBeg, static_cast<size_t>(len));
    }

    MsvcStdString *dst = reinterpret_cast<MsvcStdString *>(param + 0x10);
    if (dst != &tmp) {
        freeAndResetSso(dst);
        *dst = tmp;
        resetEmptySso(&tmp);
    }
    freeAndResetSso(&tmp);
    return true;
}

/* ============================================================================
 * [VA: 0x140442e00 | MOBILeditForensic.exe.c:703621 | FUN_140442e00]
 * Reconstructed: qunlocking::setKeyParameterEnumOrIntValue
 *                (INFERRED — gán giá trị u32 @+0x08 cho KeyMaster parameter:
 *                KM_UINT/KM_UINT_REP (0x30000000/0x40000000) nhận trực tiếp;
 *                KM_ENUM/KM_ENUM_REP (0x10000000/0x20000000) whitelist các tag
 *                hợp lệ, sai tag → log "Unsupported enum type: %d")
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1801-1851: kiểm tra whitelist tag (0x10000002, 0x1000000a, 0x1000012d,
 *                0x10000130, 0x100001f8, 0x100002be, 0x20000001, 0x20000004,
 *                0x20000005, 0x20000006); lưu param[2] = value.
 * ============================================================================ */
bool setKeyParameterEnumOrIntValue(uint32_t *param, int tagType,
                                   uint32_t value, void *logOwner)
{
    if (((static_cast<uint32_t>(tagType) + 0xF0000000U) & 0xEFFFFFFFU) == 0U) {
        uint32_t tag = param[0];
        bool supported = false;
        if (tag < 0x100002BFU) {
            supported = (tag == 0x100002BEU) ||
                        (tag == 0x10000002U) ||
                        (tag == 0x1000000AU) ||
                        (tag == 0x1000012DU) ||
                        (tag == 0x10000130U) ||
                        (tag == 0x100001F8U);
        } else {
            supported = (tag == 0x20000001U) ||
                        (tag == 0x20000004U) ||
                        (tag == 0x20000005U) ||
                        (tag == 0x20000006U);
        }
        if (supported) {
            param[2] = value;
            return true;
        }
        if (logOwner != nullptr) {
            MsvcStdString msgBuf;
            const char *msg = static_cast<const char *>(
                FUN_140482120(&msgBuf, "Unsupported enum type: %d", tag, value));
            logMsg(logOwner, 2, msg);
        }
        return false;
    }

    if (((static_cast<uint32_t>(tagType) + 0xD0000000U) & 0xEFFFFFFFU) == 0U) {
        param[2] = value;
        return true;
    }
    return false;
}

/* ============================================================================
 * [VA: 0x140442ee0 | MOBILeditForensic.exe.c:703675 | FUN_140442ee0]
 * Reconstructed: qunlocking::findInCompositeEntryMap
 *                (INFERRED — std::map<KeystoreCompositeKey, Vec>::find)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1854-1881: gọi FUN_140421e60 lấy lower_bound → so khớp 3 trường
 *                (domain, ns, alias); không khớp → trả head sentinel (*map).
 * ============================================================================ */
long long *findInCompositeEntryMap(long long *map, long long *outIter,
                                   const KeystoreCompositeKey *key)
{
    long long findRes[3] = { 0, 0, 0 };
    FUN_140421e60(map, findRes,
                  reinterpret_cast<long long *>(const_cast<KeystoreCompositeKey *>(key)));
    CompositeEntryNode0x68 *cand =
        reinterpret_cast<CompositeEntryNode0x68 *>(findRes[2]);

    if (!isNilNode(reinterpret_cast<long long *>(cand))) {
        bool less = (key->domain < cand->key.domain);
        if (key->domain == cand->key.domain) {
            if (key->ns == cand->key.ns) {
                int cmp = FUN_14041eed0(&key->alias, &cand->key.alias);
                less = (static_cast<uint8_t>(cmp) >> 7) != 0;
            } else {
                less = (key->ns < cand->key.ns);
            }
        }
        if (!less) {
            *outIter = reinterpret_cast<long long>(cand);
            return outIter;
        }
    }
    *outIter = *map;
    return outIter;
}

/* ============================================================================
 * [VA: 0x140442fc0 | MOBILeditForensic.exe.c:703706 | FUN_140442fc0]
 * Reconstructed: qunlocking::getOrLoadLoaderEntryNode
 *                (INFERRED — tìm key trong cache map @loader[3]; nếu chưa có
 *                thì gọi loader->vft[2](loader, key) để nạp và tra lại)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1884-1946: tra cache → miss thì gọi vft+0x10; thất bại → log
 *                qCritical "Failed to load keystore entry %d_%s"; tra lại cache.
 * ============================================================================ */
long long *getOrLoadLoaderEntryNode(long long *loader, long long *outIter,
                                    const KeystoreCompositeKey *key)
{
    auto matchCandidate = [&](long long *cacheMap) -> long long {
        long long findRes[3] = { 0, 0, 0 };
        FUN_140421e60(cacheMap, findRes,
                      reinterpret_cast<long long *>(const_cast<KeystoreCompositeKey *>(key)));
        CompositeEntryNode0x68 *cand =
            reinterpret_cast<CompositeEntryNode0x68 *>(findRes[2]);
        if (!isNilNode(reinterpret_cast<long long *>(cand))) {
            bool less = (key->domain < cand->key.domain);
            if (key->domain == cand->key.domain) {
                if (key->ns == cand->key.ns) {
                    int cmp = FUN_14041eed0(&key->alias, &cand->key.alias);
                    less = (static_cast<uint8_t>(cmp) >> 7) != 0;
                } else {
                    less = (key->ns < cand->key.ns);
                }
            }
            if (!less)
                return reinterpret_cast<long long>(cand);
        }
        return *cacheMap;
    };

    long long *cacheMap = reinterpret_cast<long long *>(loader[3]);
    long long node = matchCandidate(cacheMap);
    if (node != *cacheMap) {
        *outIter = node;
        return outIter;
    }

    typedef char (*LoadEntryFn)(long long *, const KeystoreCompositeKey *);
    long long *vft = reinterpret_cast<long long *>(*loader);
    char loaded = reinterpret_cast<LoadEntryFn>(vft[2])(loader, key);
    if (loaded == '\0') {
        void *owner = reinterpret_cast<void *>(loader[1]);
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "Failed to load keystore entry %d_%s",
                          key->ns,
                          reinterpret_cast<int64_t>(msvcStrData(&key->alias))));
        logMsg(owner, 3, msg);
    }

    cacheMap = reinterpret_cast<long long *>(loader[3]);
    *outIter = matchCandidate(cacheMap);
    return outIter;
}

/* ============================================================================
 * [VA: 0x140443110 | MOBILeditForensic.exe.c:703772 | FUN_140443110]
 * Reconstructed: qunlocking::classifyFloat
 *                (INFERRED — std::fpclassify(float) wrapper gọi CRT _fdclass)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1949-1956: return (int)_fdclass().
 * ============================================================================ */
int classifyFloat(void)
{
    return static_cast<int>(_fdclass());
}

/* ============================================================================
 * [VA: 0x140443120 | MOBILeditForensic.exe.c:703783 | FUN_140443120]
 * Reconstructed: qunlocking::classifyDouble
 *                (INFERRED — std::fpclassify(double) wrapper gọi CRT _dclass)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1959-1966: return (int)_dclass().
 * ============================================================================ */
int classifyDouble(void)
{
    return static_cast<int>(_dclass());
}

/* ============================================================================
 * [VA: 0x140443130 | MOBILeditForensic.exe.c:703794 | FUN_140443130]
 * Reconstructed: qunlocking::classifyLongDouble
 *                (INFERRED — std::fpclassify(long double) wrapper gọi _ldclass)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1969-1976: return (int)_ldclass().
 * ============================================================================ */
int classifyLongDouble(void)
{
    return static_cast<int>(_ldclass());
}

/* ============================================================================
 * [VA: 0x1404432e0 | MOBILeditForensic.exe.c:703805 | FUN_1404432e0]
 * Reconstructed: qunlocking::findKeyEntryMatchingSubcomponent
 *                (INFERRED — tìm KeyEntry theo composite key và subcomponent flag)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1979-1995: gọi store->findEntryByKeyBlock → quét stride 0x60 cho tới
 *                khi entry->flag == targetFlag; không thấy → trả nullptr.
 * ============================================================================ */
KeyEntry *findKeyEntryMatchingSubcomponent(CKeystoreStore *store,
                                           void *keyBlock,
                                           uint32_t targetFlag,
                                           int64_t *aliasOrig)
{
    void **vecPair = store->findEntryByKeyBlock(keyBlock, targetFlag, aliasOrig);
    KeyEntry *cur  = static_cast<KeyEntry *>(vecPair[0]);
    KeyEntry *end  = static_cast<KeyEntry *>(vecPair[1]);
    while (cur != end) {
        if (cur->flag == static_cast<int32_t>(targetFlag))
            return cur;
        ++cur;
    }
    return nullptr;
}

/* ============================================================================
 * [VA: 0x1404433e0 | MOBILeditForensic.exe.c:703825 | FUN_1404433e0]
 * Reconstructed: qunlocking::dispatchVftSlot5ReturnArg
 *                (INFERRED — gọi vft[5] (+0x28) trên self rồi trả về outBuf)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 1998-2003: (**(code**)(*self + 0x28))(); return param_2.
 * ============================================================================ */
void *dispatchVftSlot5ReturnArg(long long *self, void *outBuf)
{
    typedef void (*Slot5Fn)(long long *, void *);
    long long *vft = reinterpret_cast<long long *>(*self);
    reinterpret_cast<Slot5Fn>(vft[5])(self, outBuf);
    return outBuf;
}

/* ============================================================================
 * [VA: 0x140443410 | MOBILeditForensic.exe.c:703834 | FUN_140443410]
 * Reconstructed: qunlocking::openKeystorePersistentDb
 *                (INFERRED — vft[1] init của SQLite keystore database loader:
 *                mở persistent.sqlite qua FUN_140484c70(self + 0x40))
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2006-2025: mở DB thất bại → log qCritical (type 3)
 *                "Failed opening keystore persistent database" và trả false.
 * ============================================================================ */
bool openKeystorePersistentDb(int64_t self, int64_t /*p2*/,
                              int64_t arg3, int64_t arg4)
{
    long long opened = FUN_140484c70(self + 0x40);
    if (static_cast<char>(opened) == '\0') {
        void *owner = *reinterpret_cast<void **>(self + 8);
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "Failed opening keystore persistent database",
                          arg3, arg4));
        logMsg(owner, 3, msg);
        return false;
    }
    return true;
}

/* ============================================================================
 * [VA: 0x140443470 | MOBILeditForensic.exe.c:703857 | FUN_140443470]
 * Reconstructed: qunlocking::initKeystoreUserDirectoriesLoader
 *                (INFERRED — vft[1] init của legacy chr-directory loader:
 *                liệt kê thư mục @+0x20 qua owner->vft[4], lọc thư mục con có
 *                tiền tố "user_" đẩy vào vector<MsvcStdString> @+0x40..+0x50)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2028-2126: listDir thất bại → log "Cannot list keystore directory %s";
 *                quét tiền tố 0x72657375 ("user") + '_' (0x5f); không có thư mục
 *                user_* nào → log "No user folders were found".
 * ============================================================================ */
bool initKeystoreUserDirectoriesLoader(int64_t self, int64_t /*p2*/,
                                       int64_t /*p3*/, int64_t arg4)
{
    MsvcStdString *entries[3] = { nullptr, nullptr, nullptr };
    MsvcStdString *dirPath    = reinterpret_cast<MsvcStdString *>(self + 0x20);
    void *owner               = *reinterpret_cast<void **>(self + 8);

    typedef char (*ListDirFn)(void *ownerSelf, const MsvcStdString *path,
                              MsvcStdString **outVec);
    long long *ownerVft = *reinterpret_cast<long long **>(owner);
    char listed = reinterpret_cast<ListDirFn>(ownerVft[4])(owner, dirPath, entries);

    bool ok = false;
    if (listed == '\0') {
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "Cannot list keystore directory %s",
                          reinterpret_cast<int64_t>(msvcStrData(dirPath)), arg4));
        logMsg(owner, 3, msg);
    } else {
        MsvcStdString **vecSlot = reinterpret_cast<MsvcStdString **>(self + 0x40);
        for (MsvcStdString *it = entries[0]; it != entries[1]; ++it) {
            const char *name = msvcStrData(it);
            if (it->size > 4U && memcmp(name, "user_", 5) == 0) {
                if (vecSlot[1] == vecSlot[2]) {
                    FUN_14030de90(vecSlot, vecSlot[1], it);
                } else {
                    FUN_140293c50(vecSlot[1], it);
                    vecSlot[1] = reinterpret_cast<MsvcStdString *>(
                        reinterpret_cast<char *>(vecSlot[1]) + 0x20);
                }
            }
        }
        if (vecSlot[0] == vecSlot[1]) {
            MsvcStdString msgBuf;
            const char *msg = static_cast<const char *>(
                FUN_140482120(&msgBuf, "No user folders were found",
                              reinterpret_cast<int64_t>(entries), arg4));
            logMsg(owner, 3, msg);
        }
        ok = (vecSlot[0] != vecSlot[1]);
    }

    if (entries[0] != nullptr) {
        for (MsvcStdString *it = entries[0]; it != entries[1]; ++it)
            freeAndResetSso(it);
        thunk_FUN_140e3676c(entries[0]);
    }
    return ok;
}

/* ============================================================================
 * [VA: 0x140443680 | MOBILeditForensic.exe.c:703959 | FUN_140443680]
 * Reconstructed: qunlocking::initKeystoreLoadersForDir
 *                (INFERRED — xóa cache map @store+0x10, liệt kê thư mục
 *                keystore (vd "/data/misc/keystore/"), phát hiện
 *                "persistent.sqlite" (Keystore 2.0) và/hoặc "user_*" (legacy)
 *                để khởi tạo loader tương ứng vào vector @store+0x20)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2129-2324: kiểm tra "user_" (5 byte) và "persistent.sqlite" (0x11 = 17
 *                byte); khởi tạo DB loader (FUN_140435c20) và/hoặc dir loader
 *                (FUN_140432ed0); nếu vector loader rỗng → log
 *                "Failed to initialize any keystore loader".
 * ============================================================================ */
bool initKeystoreLoadersForDir(long long *store, MsvcStdString *dirPath,
                               uint64_t /*dirLen*/, void *arg4)
{
    /* Ghidra 2157-2163: clearCompositeEntryMap(store + 2). */
    clearCompositeEntryMap(store + 2);

    MsvcStdString *entries[3] = { nullptr, nullptr, nullptr };
    void *owner = reinterpret_cast<void *>(store[0]);

    typedef char (*ListDirFn)(void *ownerSelf, const MsvcStdString *path,
                              MsvcStdString **outVec);
    long long *ownerVft = *reinterpret_cast<long long **>(owner);
    char listed = reinterpret_cast<ListDirFn>(ownerVft[4])(owner, dirPath, entries);

    bool result = false;
    if (listed == '\0') {
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "Cannot list keystore directory %s",
                          reinterpret_cast<int64_t>(msvcStrData(dirPath)),
                          reinterpret_cast<int64_t>(arg4)));
        logMsg(owner, 3, msg);
    } else {
        bool hasUserDirs     = false;
        bool hasPersistentDb = false;

        for (MsvcStdString *it = entries[0]; it != entries[1]; ++it) {
            const char *name = msvcStrData(it);
            if (it->size > 4U && memcmp(name, "user_", 5) == 0)
                hasUserDirs = true;
            if (it->size == 0x11U && memcmp(name, "persistent.sqlite", 0x11) == 0)
                hasPersistentDb = true;
        }

        auto callLoaderInit = [](long long *ldr) -> bool {
            typedef char (*InitFn)(long long *);
            long long *vft = reinterpret_cast<long long *>(*ldr);
            return reinterpret_cast<InitFn>(vft[1])(ldr) != '\0';
        };
        auto callLoaderDtor = [](long long *ldr) {
            if (ldr != nullptr) {
                typedef void (*DtorFn)(long long *, int);
                long long *vft = reinterpret_cast<long long *>(*ldr);
                reinterpret_cast<DtorFn>(vft[0])(ldr, 1);
            }
        };

        /* 1. Keystore 2.0 persistent.sqlite loader (Ghidra 2217-2263) */
        if (hasPersistentDb) {
            long long *rawMem = static_cast<long long *>(FUN_140e361a4(0x58));
            long long *dbLoader = nullptr;
            if (rawMem != nullptr) {
                MsvcStdString dirCopy;
                FUN_140293c50(&dirCopy, dirPath);
                if (store[1] != 0) {
                    /* QAtomicInt _Uses increment trên shared_ptr control block */
                    LOCK();
                    *reinterpret_cast<int *>(store[1] + 8) += 1;
                    UNLOCK();
                }
                long long ownerPair[2] = { store[0], store[1] };
                dbLoader = FUN_140435c20(rawMem, ownerPair, store + 2, &dirCopy);
            }
            if (!callLoaderInit(dbLoader)) {
                callLoaderDtor(dbLoader);
                MsvcStdString msgBuf;
                const char *msg = static_cast<const char *>(
                    FUN_140482120(&msgBuf,
                                  "Failed to initialize the keystore database loader",
                                  reinterpret_cast<int64_t>(store + 2),
                                  reinterpret_cast<int64_t>(arg4)));
                logMsg(owner, 3, msg);
            } else {
                long long **endPtr = reinterpret_cast<long long **>(store[5]);
                if (endPtr == reinterpret_cast<long long **>(store[6])) {
                    long long *tmp = dbLoader;
                    FUN_1404215c0(store + 4, endPtr, &tmp);
                } else {
                    *endPtr = dbLoader;
                    store[5] += 8;
                }
            }
        }

        /* 2. Legacy user_* chr-directory loader (Ghidra 2264-2300) */
        if (hasUserDirs) {
            long long *dirLoader = nullptr;
            FUN_140432ed0(&dirLoader, store, store + 2, dirPath);
            if (!callLoaderInit(dirLoader)) {
                callLoaderDtor(dirLoader);
                MsvcStdString msgBuf;
                const char *msg = static_cast<const char *>(
                    FUN_140482120(&msgBuf,
                                  "Failed to initialize the keystore directories loader",
                                  reinterpret_cast<int64_t>(store + 2),
                                  reinterpret_cast<int64_t>(dirPath)));
                logMsg(owner, 3, msg);
            } else {
                long long **endPtr = reinterpret_cast<long long **>(store[5]);
                if (endPtr == reinterpret_cast<long long **>(store[6])) {
                    long long *tmp = dirLoader;
                    FUN_1404215c0(store + 4, endPtr, &tmp);
                } else {
                    *endPtr = dirLoader;
                    store[5] += 8;
                }
            }
        }

        if (store[4] == store[5]) {
            MsvcStdString msgBuf;
            const char *msg = static_cast<const char *>(
                FUN_140482120(&msgBuf, "Failed to initialize any keystore loader",
                              reinterpret_cast<int64_t>(store + 2),
                              reinterpret_cast<int64_t>(dirPath)));
            logMsg(owner, 3, msg);
            result = false;
        } else {
            result = true;
        }
    }

    if (entries[0] != nullptr) {
        FUN_14030de00(entries[0], entries[1]);
        thunk_FUN_140e3676c(entries[0]);
    }
    return result;
}

/* ============================================================================
 * [VA: 0x140443a30 | MOBILeditForensic.exe.c:704158 | FUN_140443a30]
 * Reconstructed: qunlocking::insertIntoMsvcString
 *                (INFERRED — std::string::insert(pos, src, count) có xử lý
 *                aliasing khi src nằm trong buffer của chính dst)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2327-2366: pos > size → FUN_140313790 (out_of_range); thiếu chỗ →
 *                FUN_140404e80; đủ chỗ → memmove phần đuôi + 2 lần memcpy.
 * ============================================================================ */
MsvcStdString *insertIntoMsvcString(MsvcStdString *dst, uint64_t pos,
                                    const void *src, uint64_t count)
{
    uint64_t oldLen = dst->size;
    if (oldLen < pos)
        FUN_140313790(); /* WARNING: Subroutine does not return */

    if (dst->capacity - oldLen < count) {
        return static_cast<MsvcStdString *>(
            FUN_140404e80(dst, count, 0ULL, pos, src, count));
    }

    dst->size = oldLen + count;
    char *buf = (dst->capacity > 0xFU) ? dst->u.heap_ptr : dst->u.inline_buf;
    char *ins = buf + pos;
    const char *srcBytes = static_cast<const char *>(src);

    size_t prefixCopy = static_cast<size_t>(count);
    if (ins < srcBytes + count && srcBytes <= buf + oldLen) {
        prefixCopy = (srcBytes < ins) ? static_cast<size_t>(ins - srcBytes) : 0U;
    }

    memmove(ins + count, ins, static_cast<size_t>((oldLen - pos) + 1));
    memcpy(ins, srcBytes, prefixCopy);
    memcpy(ins + prefixCopy, srcBytes + count + prefixCopy,
           static_cast<size_t>(count) - prefixCopy);
    return dst;
}

/* ============================================================================
 * [VA: 0x140443b20 | MOBILeditForensic.exe.c:704201 | FUN_140443b20]
 * Reconstructed: qunlocking::insertTagParamNode
 *                (INFERRED — std::multimap<uint32_t, TagParam>::emplace node 0x58)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2369-2419: cấp phát TagNode0x58, copy {tag @+0, tagDup @+8, val64 @+16,
 *                str @+24}, tìm vị trí chèn upper_bound theo tag u32, kiểm tra
 *                max_size 0x2e8ba2e8ba2e8ba rồi gọi FUN_14043d070.
 * ============================================================================ */
void insertTagParamNode(long long *map, const uint32_t *paramRec)
{
    long long headAddr  = *map;
    TagNode0x58 *newNode = static_cast<TagNode0x58 *>(FUN_140e361a4(sizeof(TagNode0x58)));
    newNode->tag      = paramRec[0];
    newNode->tagDup28 = paramRec[2];
    newNode->value30  = *reinterpret_cast<const int64_t *>(paramRec + 4);
    FUN_140293c50(&newNode->str38, paramRec + 6);
    newNode->link00   = headAddr;
    newNode->parent08 = headAddr;
    newNode->link10   = headAddr;
    newNode->flags18  = 0;

    TagNode0x58 *parent  = *reinterpret_cast<TagNode0x58 **>(headAddr + 8);
    uint32_t insertLeft  = 0;
    if (!isNilNode(reinterpret_cast<long long *>(parent))) {
        TagNode0x58 *walk = parent;
        do {
            parent = walk;
            if (newNode->tag < parent->tag)
                walk = reinterpret_cast<TagNode0x58 *>(parent->link00);
            else
                walk = reinterpret_cast<TagNode0x58 *>(parent->link10);
        } while (!isNilNode(reinterpret_cast<long long *>(walk)));
        insertLeft = static_cast<uint32_t>(newNode->tag < parent->tag);
    }

    if (map[1] == 0x2E8BA2E8BA2E8BALL)
        FUN_14010ca90(); /* WARNING: Subroutine does not return */

    long long posPair[2] = {
        reinterpret_cast<long long>(parent),
        static_cast<long long>(insertLeft)
    };
    FUN_14043d070(map, posPair, reinterpret_cast<long long *>(newNode));
}

/* ============================================================================
 * [VA: 0x140443c20 | MOBILeditForensic.exe.c:704255 | FUN_140443c20]
 * Reconstructed: qunlocking::ensureKeystoreStoreInitialized
 *                (INFERRED — lazy-init std::shared_ptr<CKeystoreStore> tại
 *                "/data/misc/keystore/"; thất bại thì reset shared_ptr về null)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2424-2560: nếu *storeSharedPtr == 0 → make_shared (_Ref_count_obj2
 *                0x48 byte, FUN_140435b60) → gọi initKeystoreLoadersForDir với
 *                "/data/misc/keystore/"; giảm refcount ownerSharedPtr ở cuối.
 * ============================================================================ */
bool ensureKeystoreStoreInitialized(long long *storeSharedPtr,
                                    uint64_t *ownerSharedPtr,
                                    uint64_t /*unused*/,
                                    void *arg4)
{
    auto releaseCtrlBlock = [](long long *ctrl) {
        if (ctrl == nullptr)
            return;
        /* QAtomicInt _Uses (@+0x08) & _Weaks (@+0x0c) */
        LOCK();
        int prevUses = *reinterpret_cast<int *>(ctrl + 1);
        *reinterpret_cast<int *>(ctrl + 1) = prevUses - 1;
        UNLOCK();
        if (prevUses == 1) {
            typedef void (*DestroyFn)(long long *);
            long long *vft = reinterpret_cast<long long *>(*ctrl);
            reinterpret_cast<DestroyFn>(vft[0])(ctrl);

            LOCK();
            int *weaks = reinterpret_cast<int *>(reinterpret_cast<char *>(ctrl) + 0x0C);
            int prevWeaks = *weaks;
            *weaks = prevWeaks - 1;
            UNLOCK();
            if (prevWeaks == 1)
                reinterpret_cast<DestroyFn>(vft[1])(ctrl);
        }
    };

    if (storeSharedPtr[0] == 0) {
        uint64_t *ctrl = static_cast<uint64_t *>(FUN_140e361a4(0x48));
        if (ctrl != nullptr) {
            ctrl[0] = reinterpret_cast<uint64_t>(&std__Ref_count_obj2_vftable);
            *reinterpret_cast<uint32_t *>(&ctrl[1]) = 1U;
            *reinterpret_cast<uint32_t *>(reinterpret_cast<char *>(&ctrl[1]) + 4) = 1U;

            if (ownerSharedPtr[1] != 0) {
                LOCK();
                *reinterpret_cast<int *>(ownerSharedPtr[1] + 8) += 1;
                UNLOCK();
            }
            uint64_t ownerPair[2] = { ownerSharedPtr[0], ownerSharedPtr[1] };
            FUN_140435b60(ctrl + 2, ownerPair);
        }

        storeSharedPtr[0] = (ctrl != nullptr)
            ? reinterpret_cast<long long>(ctrl + 2)
            : 0;
        long long *oldCtrl = reinterpret_cast<long long *>(storeSharedPtr[1]);
        storeSharedPtr[1]  = reinterpret_cast<long long>(ctrl);
        releaseCtrlBlock(oldCtrl);

        static const char kKeystoreDir[] = "/data/misc/keystore/";
        MsvcStdString dirStr;
        resetEmptySso(&dirStr);
        size_t dirLen = strlen(kKeystoreDir);
        FUN_1400ff800(&dirStr, kKeystoreDir, dirLen);

        bool initOk = initKeystoreLoadersForDir(
            reinterpret_cast<long long *>(storeSharedPtr[0]),
            &dirStr, dirLen, arg4);
        freeAndResetSso(&dirStr);

        if (!initOk) {
            storeSharedPtr[0] = 0;
            long long *failedCtrl = reinterpret_cast<long long *>(storeSharedPtr[1]);
            storeSharedPtr[1] = 0;
            releaseCtrlBlock(failedCtrl);
        }
    }

    bool hasStore = (storeSharedPtr[0] != 0);
    releaseCtrlBlock(reinterpret_cast<long long *>(ownerSharedPtr[1]));
    return hasStore;
}

/* ============================================================================
 * [VA: 0x140443e50 | MOBILeditForensic.exe.c:704397 | FUN_140443e50]
 * Reconstructed: qunlocking::CKeystoreStore::findEntryByKeyBlock
 *                (INFERRED — duyệt danh sách loader @+0x20..+0x28 để tìm hoặc
 *                nạp vector<KeyEntry> cho composite key; không có → log
 *                qWarning "No keystore entry with alias %s" và trả vector rỗng)
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2563-2654: thread-safe static empty vector; với mỗi loader kiểm tra
 *                cache map @loader[3], miss thì gọi loader->vft[2]; khớp thì
 *                trả &node->vecBegin (node + 0x50).
 * ============================================================================ */
void **CKeystoreStore::findEntryByKeyBlock(void *keyBlock,
                                           uint32_t /*flag10*/,
                                           int64_t *aliasOrig)
{
    static void *s_emptyEntryVec[3] = { nullptr, nullptr, nullptr };

    const KeystoreCompositeKey *key =
        static_cast<const KeystoreCompositeKey *>(keyBlock);
    long long *selfWords = reinterpret_cast<long long *>(this);
    long long **loaderIt  = reinterpret_cast<long long **>(selfWords[4]);
    long long **loaderEnd = reinterpret_cast<long long **>(selfWords[5]);

    for (; loaderIt != loaderEnd; ++loaderIt) {
        long long *loader = *loaderIt;
        long long node    = 0;
        getOrLoadLoaderEntryNode(loader, &node, key);

        if (node != selfWords[2]) {
            return reinterpret_cast<void **>(node + 0x50);
        }
    }

    MsvcStdString msgBuf;
    const char *msg = static_cast<const char *>(
        FUN_140482120(&msgBuf, "No keystore entry with alias %s",
                      reinterpret_cast<int64_t>(msvcStrData(&key->alias)),
                      reinterpret_cast<int64_t>(aliasOrig)));
    logMsg(this->m_owner, 2, msg);
    return s_emptyEntryVec;
}

/* ============================================================================
 * [VA: 0x140444070 | MOBILeditForensic.exe.c:704492 | FUN_140444070]
 * Reconstructed: qunlocking::loadKeystoreEntryFromSqlite
 *                (INFERRED — vft[2] loadEntry của SQLite database loader:
 *                build SQL SELECT qua buildSelectKeystoreBlobQuery → thực thi
 *                qua FUN_140484540 với callback collectSqliteBlobEntryRow →
 *                lưu vector<KeyEntry> vào cache map @*(self + 0x18))
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2659-2841: exec lỗi → log "SQLITE exec failed: %s" (FUN_140484c90);
 *                vector rỗng → log "No blob entries found"; có entry → chèn
 *                CompositeEntryNode0x68 (max_size 0x276276276276276,
 *                FUN_14043ce10) và copy vector qua FUN_14041f320.
 * ============================================================================ */
bool loadKeystoreEntryFromSqlite(int64_t self, const KeystoreCompositeKey *key)
{
    KeyEntry *loadedVec[3] = { nullptr, nullptr, nullptr };
    int64_t dbCtrl         = self + 0x40;
    void *owner            = *reinterpret_cast<void **>(self + 8);

    MsvcStdString sqlStr;
    resetEmptySso(&sqlStr);
    buildSelectKeystoreBlobQuery(&sqlStr, key);

    struct SqlCallbackClosure {
        const void *vft;
        void (*fn)(void **, long long *);
        KeyEntry **vecPtr;
        int64_t    dbPtr;
        void      *pad[3];
        void      *selfPtr;
    } cb;
    cb.vft     = &std__Func_impl_no_alloc_vftable;
    cb.fn      = &collectSqliteBlobEntryRow;
    cb.vecPtr  = loadedVec;
    cb.dbPtr   = dbCtrl;
    cb.pad[0]  = nullptr;
    cb.pad[1]  = nullptr;
    cb.pad[2]  = nullptr;
    cb.selfPtr = &cb;

    uint64_t execOk = FUN_140484540(dbCtrl, &sqlStr, &cb,
                                    reinterpret_cast<long long>(&cb.vecPtr));
    freeAndResetSso(&sqlStr);

    bool result = false;
    if (static_cast<char>(execOk) == '\0') {
        MsvcStdString errStr;
        resetEmptySso(&errStr);
        MsvcStdString *errRef =
            static_cast<MsvcStdString *>(FUN_140484c90(dbCtrl, &errStr));
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "SQLITE exec failed: %s",
                          reinterpret_cast<int64_t>(msvcStrData(errRef)),
                          reinterpret_cast<int64_t>(&cb.vecPtr)));
        logMsg(owner, 3, msg);
        freeAndResetSso(&errStr);
    } else if (loadedVec[0] != loadedVec[1]) {
        long long *cacheMap = *reinterpret_cast<long long **>(self + 0x18);
        long long findRes[3] = { 0, 0, 0 };
        FUN_140421e60(cacheMap, findRes,
                      reinterpret_cast<long long *>(const_cast<KeystoreCompositeKey *>(key)));
        CompositeEntryNode0x68 *node =
            reinterpret_cast<CompositeEntryNode0x68 *>(findRes[2]);

        bool needInsert = true;
        if (!isNilNode(reinterpret_cast<long long *>(node))) {
            bool less = (key->domain < node->key.domain);
            if (key->domain == node->key.domain) {
                if (key->ns == node->key.ns) {
                    int cmp = FUN_14041eed0(&key->alias, &node->key.alias);
                    less = (static_cast<uint8_t>(cmp) >> 7) != 0;
                } else {
                    less = (key->ns < node->key.ns);
                }
            }
            needInsert = less;
        }

        if (needInsert) {
            if (cacheMap[1] == 0x276276276276276LL)
                FUN_14010ca90(); /* WARNING: Subroutine does not return */

            long long headAddr = cacheMap[0];
            CompositeEntryNode0x68 *newNode = static_cast<CompositeEntryNode0x68 *>(
                FUN_140e361a4(sizeof(CompositeEntryNode0x68)));
            newNode->key.domain = key->domain;
            newNode->key.pad04  = 0;
            newNode->key.ns     = key->ns;
            FUN_140293c50(&newNode->key.alias, &key->alias);
            newNode->vecBegin = nullptr;
            newNode->vecEnd   = nullptr;
            newNode->vecCap   = nullptr;
            newNode->link00   = headAddr;
            newNode->parent08 = headAddr;
            newNode->link10   = headAddr;
            newNode->flags18  = 0;

            long long posPair[2] = { findRes[0], findRes[1] };
            node = reinterpret_cast<CompositeEntryNode0x68 *>(
                FUN_14043ce10(cacheMap, posPair,
                              reinterpret_cast<long long *>(newNode)));
        }

        if (&node->vecBegin != &loadedVec[0]) {
            long long elemCount = loadedVec[1] - loadedVec[0];
            FUN_14041f320(&node->vecBegin, loadedVec[0], elemCount, &cb.vecPtr);
        }
        result = true;
    } else {
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "No blob entries found",
                          reinterpret_cast<int64_t>(&cb),
                          reinterpret_cast<int64_t>(&cb.vecPtr)));
        logMsg(owner, 3, msg);
    }

    if (loadedVec[0] != nullptr) {
        for (KeyEntry *it = loadedVec[0]; it != loadedVec[1]; ++it)
            FUN_1404370d0(reinterpret_cast<long long>(it));
        thunk_FUN_140e3676c(loadedVec[0]);
    }
    return result;
}

/* ============================================================================
 * [VA: 0x1404444a0 | MOBILeditForensic.exe.c:704680 | FUN_1404444a0]
 * Reconstructed: qunlocking::loadKeystoreEntryFromChrFiles
 *                (INFERRED — vft[2] loadEntry của legacy chr-directory loader:
 *                duyệt các thư mục user_* khớp uid/ns và 4 loại component
 *                {"USRPKEY"→0, "USRSKEY"→0, "CACERT"→2, "USRCERT"→1}, đọc tệp
 *                "<ns>_<TYPE>_<encodedAlias>" và tệp đặc tính ".<ns>_chr_<TYPE>_<encodedAlias>"
 *                (parse qua FUN_140446270), kiểm tra header blob 0x28 byte rồi
 *                chèn vector<KeyEntry> vào cache map @*(self + 0x18))
 * Original unit: AndroidKeystore.cpp (range 1 — dải VA, §4.2)
 * Ghidra 2847-3754: static table 4 component; kiểm tra blob type (4 ↔ sub 0;
 *                1 ↔ sub 1|2), cờ super-encrypted (0x40000), encrypted
 *                (0x10000 | 0x40000); không tìm thấy → log qWarning
 *                "No keystore entry found for %d_%s".
 * ============================================================================ */
bool loadKeystoreEntryFromChrFiles(int64_t self, const KeystoreCompositeKey *key)
{
    struct KeystoreFileComponent {
        uint32_t      subcomponentType; /* +0x00 */
        uint32_t      pad04;
        MsvcStdString prefix;           /* +0x08 */
    };                                  /* sizeof = 0x28 */

    /* Ghidra 2996-3045: thread-safe static table 4 loại tệp keystore legacy. */
    static int s_compGuard = 0;
    static KeystoreFileComponent *s_compBeg = nullptr;
    static KeystoreFileComponent *s_compEnd = nullptr;
    if (s_compBeg == nullptr) {
        FUN_140e3681c(&s_compGuard);
        if (s_compGuard == -1) {
            static const struct { uint32_t sub; const char *name; size_t len; } kInit[4] = {
                { 0U, "USRPKEY", 7U },
                { 0U, "USRSKEY", 7U },
                { 2U, "CACERT",  6U },
                { 1U, "USRCERT", 7U },
            };
            KeystoreFileComponent *arr = static_cast<KeystoreFileComponent *>(
                FUN_1400ea8f0(sizeof(KeystoreFileComponent) * 4));
            for (int i = 0; i < 4; ++i) {
                arr[i].subcomponentType = kInit[i].sub;
                arr[i].pad04            = 0;
                resetEmptySso(&arr[i].prefix);
                FUN_1400ff800(&arr[i].prefix, kInit[i].name, kInit[i].len);
            }
            s_compBeg = arr;
            s_compEnd = arr + 4;
            atexit(FUN_1418c48e0);
            _Init_thread_footer(&s_compGuard);
        }
    }

    KeyEntry *loadedVec[3] = { nullptr, nullptr, nullptr };
    void *owner            = *reinterpret_cast<void **>(self + 8);

    /* Ghidra 3049-3059: chuyển key->ns sang chuỗi thập phân + mã hóa alias. */
    char numBuf[32];
    char *numEnd = numBuf + sizeof(numBuf) - 1;
    char *numBeg = nullptr;
    if (key->ns < 0) {
        numBeg = FUN_140387a40(numEnd, static_cast<uint64_t>(-key->ns));
        --numBeg;
        *numBeg = '-';
    } else {
        numBeg = FUN_140387a40(numEnd, static_cast<uint64_t>(key->ns));
    }

    MsvcStdString nsStr;
    resetEmptySso(&nsStr);
    FUN_14041c8a0(&nsStr, numBeg, numEnd);

    MsvcStdString encodedAlias;
    encodeKeystoreFilenameAlias(self, &encodedAlias, &key->alias);

    /* Ghidra 3060-3066: duyệt các thư mục user_* trong vector @self+0x40. */
    MsvcStdString **userDirs = reinterpret_cast<MsvcStdString **>(self + 0x40);
    MsvcStdString *baseDir   = reinterpret_cast<MsvcStdString *>(self + 0x20);
    MsvcStdString *nsStrPtr  = &nsStr;
    MsvcStdString *dirIt = reinterpret_cast<MsvcStdString *>(
        FUN_140421ca0(reinterpret_cast<long long *>(userDirs[0]),
                      reinterpret_cast<long long *>(userDirs[1]),
                      reinterpret_cast<long long *>(&nsStrPtr)));
    MsvcStdString *dirEnd = userDirs[1];

    typedef char (*ReadFileFn)(void *ownerSelf, const MsvcStdString *path,
                               MsvcStdString *outContent);

    bool foundAny = false;
    while (dirIt != dirEnd) {
        /* Ghidra 3069-3082: fullUserDir = baseDir + *dirIt. */
        if (0x7FFFFFFFFFFFFFFFULL - baseDir->size < dirIt->size)
            FUN_1400e7ad0(); /* WARNING: Subroutine does not return */
        MsvcStdString fullUserDir;
        resetEmptySso(&fullUserDir);
        FUN_140434dc0(&fullUserDir, 0ULL, baseDir,
                      msvcStrData(baseDir), static_cast<size_t>(baseDir->size),
                      msvcStrData(dirIt), static_cast<size_t>(dirIt->size));

        for (KeystoreFileComponent *comp = s_compBeg; comp != s_compEnd; ++comp) {
            /* Ghidra 3090-3197: entryFileName = nsStr + "_" + comp->prefix + "_" + encodedAlias */
            MsvcStdString entryFileName;
            resetEmptySso(&entryFileName);
            FUN_1400ff800(&entryFileName, msvcStrData(&nsStr),
                          static_cast<size_t>(nsStr.size));
            FUN_1403137b0(reinterpret_cast<long long *>(&entryFileName), "_", 1);
            FUN_1403137b0(reinterpret_cast<long long *>(&entryFileName),
                          msvcStrData(&comp->prefix),
                          static_cast<size_t>(comp->prefix.size));
            FUN_1403137b0(reinterpret_cast<long long *>(&entryFileName), "_", 1);
            FUN_1403137b0(reinterpret_cast<long long *>(&entryFileName),
                          msvcStrData(&encodedAlias),
                          static_cast<size_t>(encodedAlias.size));

            /* Ghidra 3238-3307: entryPath = fullUserDir + "/" + entryFileName */
            MsvcStdString entryPath;
            resetEmptySso(&entryPath);
            FUN_1400ff800(&entryPath, msvcStrData(&fullUserDir),
                          static_cast<size_t>(fullUserDir.size));
            FUN_1403137b0(reinterpret_cast<long long *>(&entryPath), "/", 1);
            FUN_1403137b0(reinterpret_cast<long long *>(&entryPath),
                          msvcStrData(&entryFileName),
                          static_cast<size_t>(entryFileName.size));

            MsvcStdString blobData;
            resetEmptySso(&blobData);
            long long *ownerVft = *reinterpret_cast<long long **>(owner);
            char readOk = reinterpret_cast<ReadFileFn>(ownerVft[2])(
                owner, &entryPath, &blobData);
            freeAndResetSso(&entryPath);

            if (readOk == '\0' || blobData.size == 0U) {
                freeAndResetSso(&blobData);
                freeAndResetSso(&entryFileName);
                continue;
            }

            /* Local KeyEntry 0x60 byte (Ghidra 3362-3380: local_318..local_2c0). */
            struct ChrLoadedEntry {
                uint32_t      subcomponentType; /* +0x00 */
                uint32_t      pad04;
                MsvcStdString payload;          /* +0x08 */
                uint8_t       encrypted;        /* +0x28 */
                uint8_t       pad29[7];
                long long     paramHead;        /* +0x30 */
                uint64_t      paramSize;        /* +0x38 */
                MsvcStdString extraStr;         /* +0x40 */
            } entry;

            entry.subcomponentType = comp->subcomponentType;
            entry.pad04            = 0;
            resetEmptySso(&entry.payload);
            entry.encrypted        = 0;
            memset(entry.pad29, 0, sizeof(entry.pad29));
            entry.paramHead        = reinterpret_cast<long long>(newTreeHead0x58());
            entry.paramSize        = 0;
            resetEmptySso(&entry.extraStr);

            bool parseOk = false;
            MsvcStdString errMsgBuf;
            const char *errMsg = nullptr;

            if (blobData.size >= 0x28U) {
                uint8_t hdr[0x28];
                memcpy(hdr, msvcStrData(&blobData), 0x28);
                FUN_140e33af0(hdr + 0x24, hdr + 0x28);

                uint8_t blobType = hdr[1];
                uint32_t hdrFlags = *reinterpret_cast<const uint32_t *>(hdr);
                uint32_t valLen = *reinterpret_cast<const uint32_t *>(hdr + 0x24);

                bool typeMatches =
                    (blobType == 4U && entry.subcomponentType == 0U) ||
                    (blobType == 1U && (entry.subcomponentType == 1U ||
                                        entry.subcomponentType == 2U));

                if (!typeMatches) {
                    errMsg = static_cast<const char *>(
                        FUN_140482120(&errMsgBuf,
                                      "Keystore type/subcomponent mismatch: %d/%d",
                                      entry.subcomponentType, blobType));
                } else {
                    entry.encrypted =
                        ((hdrFlags & 0x10000U) != 0U || (hdrFlags & 0x40000U) != 0U)
                        ? 1U : 0U;

                    if (static_cast<uint64_t>(valLen) + 0x28ULL <= blobData.size) {
                        uint64_t copyLen = valLen;
                        if (blobData.size - 0x28ULL < copyLen)
                            copyLen = blobData.size - 0x28ULL;
                        FUN_1400ff800(&entry.payload,
                                      msvcStrData(&blobData) + 0x28,
                                      static_cast<size_t>(copyLen));

                        /* Ghidra 3429-3558: với USRPKEY/USRSKEY (sub == 0), đọc tệp .<ns>_chr_<TYPE>_<alias> */
                        if (entry.subcomponentType == 0U) {
                            MsvcStdString chrName;
                            resetEmptySso(&chrName);
                            FUN_1400ff800(&chrName, ".", 1);
                            FUN_1403137b0(reinterpret_cast<long long *>(&chrName),
                                          msvcStrData(&nsStr),
                                          static_cast<size_t>(nsStr.size));
                            FUN_1403137b0(reinterpret_cast<long long *>(&chrName),
                                          "_chr_", 5);
                            FUN_1403137b0(reinterpret_cast<long long *>(&chrName),
                                          msvcStrData(&comp->prefix),
                                          static_cast<size_t>(comp->prefix.size));
                            FUN_1403137b0(reinterpret_cast<long long *>(&chrName),
                                          "_", 1);
                            FUN_1403137b0(reinterpret_cast<long long *>(&chrName),
                                          msvcStrData(&encodedAlias),
                                          static_cast<size_t>(encodedAlias.size));

                            MsvcStdString chrPath;
                            resetEmptySso(&chrPath);
                            FUN_1400ff800(&chrPath, msvcStrData(&fullUserDir),
                                          static_cast<size_t>(fullUserDir.size));
                            FUN_1403137b0(reinterpret_cast<long long *>(&chrPath),
                                          "/", 1);
                            FUN_1403137b0(reinterpret_cast<long long *>(&chrPath),
                                          msvcStrData(&chrName),
                                          static_cast<size_t>(chrName.size));

                            MsvcStdString chrData;
                            resetEmptySso(&chrData);
                            ownerVft = *reinterpret_cast<long long **>(owner);
                            char chrRead = reinterpret_cast<ReadFileFn>(ownerVft[2])(
                                owner, &chrPath, &chrData);
                            freeAndResetSso(&chrPath);

                            bool chrOk = (chrRead != '\0') &&
                                         (chrData.size != 0U) &&
                                         FUN_140446270(
                                             self,
                                             reinterpret_cast<long long *>(&chrData),
                                             &entry.paramHead,
                                             nullptr);
                            freeAndResetSso(&chrData);

                            if (!chrOk) {
                                MsvcStdString chrWarnBuf;
                                const char *chrWarn = static_cast<const char *>(
                                    FUN_140482120(
                                        &chrWarnBuf,
                                        "Failed reading keystore chr file content: %s",
                                        reinterpret_cast<int64_t>(msvcStrData(&chrName)),
                                        0));
                                logMsg(owner, 2, chrWarn);
                            }
                            freeAndResetSso(&chrName);
                        }

                        if (loadedVec[1] == loadedVec[2]) {
                            FUN_140421360(loadedVec, loadedVec[1],
                                          reinterpret_cast<long long>(&entry));
                        } else {
                            FUN_14042fef0(loadedVec, loadedVec[1],
                                          reinterpret_cast<long long>(&entry));
                            ++loadedVec[1];
                        }
                        parseOk = true;
                    } else if ((hdrFlags & 0x40000U) == 0U) {
                        errMsg = static_cast<const char *>(
                            FUN_140482120(
                                &errMsgBuf,
                                "Keystore blob too small: %x, expected value length %x",
                                static_cast<int64_t>(blobData.size), valLen));
                    } else {
                        errMsg = static_cast<const char *>(
                            FUN_140482120(&errMsgBuf,
                                          "Keystore blob is super encrypted",
                                          valLen, valLen));
                    }
                }
            } else {
                errMsg = static_cast<const char *>(
                    FUN_140482120(&errMsgBuf, "Keystore blob too small: %x",
                                  static_cast<int64_t>(blobData.size), 0));
            }

            if (!parseOk) {
                logMsg(owner, 3, errMsg);
                MsvcStdString fileWarnBuf;
                const char *fileWarn = static_cast<const char *>(
                    FUN_140482120(&fileWarnBuf,
                                  "Failed parsing keystore file %s",
                                  reinterpret_cast<int64_t>(msvcStrData(&entryFileName)),
                                  0));
                logMsg(owner, 2, fileWarn);
            }

            freeAndResetSso(&entry.extraStr);
            FUN_1403e9060(&entry.paramHead, &entry.paramHead,
                          *reinterpret_cast<long long *>(entry.paramHead + 8));
            thunk_FUN_140e3676c(reinterpret_cast<void *>(entry.paramHead));
            freeAndResetSso(&entry.payload);
            freeAndResetSso(&blobData);
            freeAndResetSso(&entryFileName);
        }

        if (loadedVec[0] != loadedVec[1]) {
            long long *cacheMap = *reinterpret_cast<long long **>(self + 0x18);
            FUN_140420e40(cacheMap, &fullUserDir, key, loadedVec);
            freeAndResetSso(&fullUserDir);
            foundAny = true;
            break;
        }

        freeAndResetSso(&fullUserDir);
        dirIt = reinterpret_cast<MsvcStdString *>(
            FUN_140421ca0(reinterpret_cast<long long *>(dirIt + 1),
                          reinterpret_cast<long long *>(userDirs[1]),
                          reinterpret_cast<long long *>(&nsStrPtr)));
    }

    if (!foundAny) {
        MsvcStdString msgBuf;
        const char *msg = static_cast<const char *>(
            FUN_140482120(&msgBuf, "No keystore entry found for %d_%s",
                          key->ns,
                          reinterpret_cast<int64_t>(msvcStrData(&key->alias))));
        logMsg(owner, 2, msg);
    }

    freeAndResetSso(&encodedAlias);
    freeAndResetSso(&nsStr);
    FUN_14043e3e0(loadedVec);
    return foundAny;
}

/* ---- Forward declarations cho các hàm nội bộ dùng trước điểm định nghĩa
 *      hoặc định nghĩa ở Part 1 (cùng namespace qunlocking) ---- */
/* Cross-part inline bridges (Part 1 <-> Part 2 reconstructed symbols) */
QString *resolvePackageUidFromDevice(QString *outUid, void **sourcePair,
                                     QString *packageName, uint64_t extra);

namespace {

/* MSVC x64 SSO std::wstring layout (capacity = 7 wchar_t khi SSO, > 7 → heap;
 * dùng bởi FUN_14125e080 @src:14019-14098). */
struct MsvcStdWString {
    union {
        wchar_t  inline_buf[8];
        wchar_t *heap_ptr;
    } u;
    uint64_t size;      /* +0x10 (tính theo wchar_t) */
    uint64_t capacity;  /* +0x18 (7 khi inline SSO) */
};

inline void freeAndResetWString(MsvcStdWString *ws)
{
    if (ws->capacity > 7)
        thunk_FUN_140e3676c(ws->u.heap_ptr);
    ws->size = 0;
    ws->capacity = 7;
    ws->u.inline_buf[0] = L'\0';
}

/* Helper atomic refcount cho std::shared_ptr control block (ctrl+0x08 = _Uses,
 * ctrl+0x0C = _Weak; vft[0] = _Destroy, vft[1] = _Delete_this) và đối tượng
 * driver refcount nội bộ (+0x10). Giữ comment QAtomicInt _Uses theo §5. */
inline void retainSharedCtrl(void *ctrl)
{
    if (ctrl != nullptr) {
        /* QAtomicInt _Uses (LOCK ++*(int*)(ctrl+0x08)) */
        volatile long *uses = reinterpret_cast<volatile long *>(static_cast<char *>(ctrl) + 0x08);
        _InterlockedIncrement(uses);
    }
}

inline void releaseSharedCtrl(void *ctrl)
{
    if (ctrl == nullptr)
        return;
    /* QAtomicInt _Uses (LOCK *(int*)(ctrl+0x08)--) */
    volatile long *uses = reinterpret_cast<volatile long *>(static_cast<char *>(ctrl) + 0x08);
    long oldUses = _InterlockedDecrement(uses) + 1;
    if (oldUses == 1) {
        void (**vft)(void *) = *reinterpret_cast<void (***)(void *)>(ctrl);
        vft[0](ctrl);
        /* QAtomicInt _Weak (LOCK *(int*)(ctrl+0x0C)--) */
        volatile long *weaks = reinterpret_cast<volatile long *>(static_cast<char *>(ctrl) + 0x0C);
        long oldWeaks = _InterlockedDecrement(weaks) + 1;
        if (oldWeaks == 1)
            vft[1](ctrl);
    }
}

/* Refcount tại +0x10, hủy qua vft[3] (+0x18) với cờ 1 (FUN_14125d000 @13479-13546). */
inline void retainIntrusiveAt10(void *obj)
{
    if (obj != nullptr) {
        volatile long *rc = reinterpret_cast<volatile long *>(static_cast<char *>(obj) + 0x10);
        _InterlockedIncrement(rc);
    }
}

inline void releaseIntrusiveAt10(void *obj)
{
    if (obj == nullptr)
        return;
    volatile long *rc = reinterpret_cast<volatile long *>(static_cast<char *>(obj) + 0x10);
    long oldRc = _InterlockedDecrement(rc) + 1;
    if (oldRc == 1) {
        void (**vft)(void *, int) = *reinterpret_cast<void (***)(void *, int)>(obj);
        vft[3](obj, 1); /* vft +0x18 */
    }
}

/* Kết quả trả về của họ std::to_chars (ptr @+0x00, errc @+0x08; 0x84 = value_too_large). */
struct ToCharsResult {
    char    *ptr;   /* +0x00 */
    int32_t  ec;    /* +0x08 */
    int32_t  pad0C;
};

/* Span {data, size} cho string_view / blob slice. */
struct CharSpan {
    const char *data; /* +0x00 */
    uint64_t    size; /* +0x08 */
};

} // namespace

/* ============================================================================
 * Range 1b: Keystore physical-image TLV / blob / SQL / to_chars helpers
 *           (42 markers: 0x140445cd0 .. 0x140447db0, src lines 3756–5575)
 * ============================================================================ */

/* [VA: 0x140445cd0 | MOBILeditForensic.exe.c:705594 | FUN_140445cd0]
 * Reconstructed: qunlocking::copyBytesMemmove (INFERRED — wrapper memmove trả dst)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void *copyBytesMemmove(void *dst, const void *src, size_t size)
{
    memmove(dst, src, size);
    return dst;
}

/* [VA: 0x140445cf0 | MOBILeditForensic.exe.c:705603 | FUN_140445cf0]
 * Reconstructed: qunlocking::advanceAutoFormatArgIndex
 *                (INFERRED — std::format context next_arg_id check)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void advanceAutoFormatArgIndex(int64_t fmtCtx)
{
    int64_t *argIdx = reinterpret_cast<int64_t *>(fmtCtx + 0x18);
    if (*argIdx >= 0) {
        *argIdx = *argIdx + 1;
        return;
    }
    /* WARNING: Subroutine does not return */
    FUN_14043e170("Can not switch from manual to automatic indexing");
}

/* [VA: 0x140445d30 | MOBILeditForensic.exe.c:705616 | FUN_140445d30]
 * Reconstructed: qunlocking::parseKeymasterCharacteristicsBlob
 *                (INFERRED — giải mã danh sách TLV KeyMaster từ chr-file payload
 *                vào cây TagNode0x58; kiểm tra enum hợp lệ + số lượng tham số)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
MsvcStdMapHeader *parseKeymasterCharacteristicsBlob(MsvcStdMapHeader *outMap,
                                                    const CharSpan *blobSpan,
                                                    void *logOwner,
                                                    void *extraCtx)
{
    const char *raw = blobSpan->data;
    MsvcStdMapHeader workMap;
    workMap.head_node = newTreeHead0x58();
    workMap.size = 0;

    MsvcStdString emptyStr;
    resetEmptySso(&emptyStr);

    /* Ghidra 3831-3833: expectedCount tại raw+4, byteLength tại raw+8, TLV bắt đầu từ +0xC. */
    const uint32_t expectedCount = *reinterpret_cast<const uint32_t *>(raw + 4);
    const uint64_t endOffset =
        static_cast<uint64_t>(*reinterpret_cast<const int32_t *>(raw + 8) + 0x0C);

    uint64_t pos = 0x0C;
    while (pos < endOffset) {
        const uint32_t tag = *reinterpret_cast<const uint32_t *>(raw + pos);
        uint64_t nextPos = pos + 4;
        const uint32_t tagType = tag & 0xF0000000U;
        int64_t parsedVal = 0;
        bool shouldInsert = false;

        if (tagType <= 0x50000000U) {
            if (tagType == 0x50000000U) {
                /* KM_ULONG (0x50000000): 8-byte integer */
                parsedVal = *reinterpret_cast<const int64_t *>(raw + nextPos);
                nextPos = pos + 0x0C;
                shouldInsert = true;
            } else if (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0) {
                /* KM_ENUM (0x10000000), KM_ENUM_REP (0x20000000),
                 * KM_UINT (0x30000000), KM_UINT_REP (0x40000000) */
                const uint32_t val32 = *reinterpret_cast<const uint32_t *>(raw + nextPos);
                nextPos = pos + 8;

                if (((tagType + 0xF0000000U) & 0xEFFFFFFFU) == 0) {
                    /* KM_ENUM / KM_ENUM_REP: whitelist known Android Keymaster enum tags */
                    bool knownEnum = false;
                    if (tag < 0x100002BFU) {
                        knownEnum = (tag == 0x100002BEU || tag == 0x10000002U ||
                                     tag == 0x1000000AU || tag == 0x1000012DU ||
                                     tag == 0x10000130U || tag == 0x100001F8U);
                    } else {
                        knownEnum = (tag == 0x20000001U || tag == 0x20000004U ||
                                     tag == 0x20000005U || tag == 0x20000006U);
                    }

                    if (!knownEnum) {
                        if (logOwner != nullptr) {
                            char msgBuf[64];
                            void *msg = FUN_140482120(
                                msgBuf, "Unsupported enum type: %d",
                                static_cast<int64_t>(tag),
                                reinterpret_cast<int64_t>(extraCtx));
                            logMsg(logOwner, 2, static_cast<const char *>(msg));

                            void *errMsg = FUN_140482120(
                                msgBuf, "\tParsing tag %x failed",
                                static_cast<int64_t>(tag),
                                reinterpret_cast<int64_t>(extraCtx));
                            logMsg(logOwner, 3, static_cast<const char *>(errMsg));
                        }
                    } else {
                        parsedVal = static_cast<int64_t>(val32);
                        shouldInsert = true;
                    }
                } else if (((tagType + 0xD0000000U) & 0xEFFFFFFFU) == 0) {
                    /* KM_UINT / KM_UINT_REP */
                    parsedVal = static_cast<int64_t>(val32);
                    shouldInsert = true;
                } else if (logOwner != nullptr) {
                    char msgBuf[64];
                    void *errMsg = FUN_140482120(
                        msgBuf, "\tParsing tag %x failed",
                        static_cast<int64_t>(tag),
                        reinterpret_cast<int64_t>(extraCtx));
                    logMsg(logOwner, 3, static_cast<const char *>(errMsg));
                }
            } else if (logOwner != nullptr) {
                char msgBuf[64];
                void *msg = FUN_140482120(
                    msgBuf, "\tFound invalid parameters",
                    reinterpret_cast<int64_t>(logOwner),
                    reinterpret_cast<int64_t>(extraCtx));
                logMsg(logOwner, 2, static_cast<const char *>(msg));
            }
        } else if (tagType == 0x60000000U || tagType == 0xA0000000U) {
            /* KM_DATE (0x60000000) / KM_ULONG_REP (0xA0000000): 8-byte integer */
            parsedVal = *reinterpret_cast<const int64_t *>(raw + nextPos);
            nextPos = pos + 0x0C;
            shouldInsert = true;
        } else if (tagType == 0x70000000U) {
            /* KM_BOOL (0x70000000): 1-byte true payload */
            nextPos = pos + 5;
            parsedVal = 1;
            shouldInsert = true;
        } else if (((tagType + 0x80000000U) & 0xEFFFFFFFU) == 0) {
            /* Ghidra 3915-3937: KM_BIGNUM (0x80000000) / KM_BYTES (0x90000000) —
             * dừng vòng lặp và trả về những gì đã thu thập được trong workMap. */
            outMap->head_node = workMap.head_node;
            outMap->size = workMap.size;
            workMap.head_node = newTreeHead0x58();
            workMap.size = 0;
            freeAndResetSso(&emptyStr);
            FUN_1403e9060(&workMap, &workMap,
                          reinterpret_cast<TagNode0x58 *>(workMap.head_node)->parent08);
            thunk_FUN_140e3676c(workMap.head_node);
            return outMap;
        } else if (logOwner != nullptr) {
            char msgBuf[64];
            void *msg = FUN_140482120(
                msgBuf, "\tFound invalid parameters",
                reinterpret_cast<int64_t>(logOwner),
                reinterpret_cast<int64_t>(extraCtx));
            logMsg(logOwner, 2, static_cast<const char *>(msg));
        }

        if (shouldInsert) {
            /* Ghidra 3944-3985: tạo TagNode0x58 mới và chèn vào cây RB workMap. */
            TagNode0x58 *head = static_cast<TagNode0x58 *>(workMap.head_node);
            TagNode0x58 *node = static_cast<TagNode0x58 *>(FUN_140e361a4(0x58));
            node->tag = tag;
            node->tagDup28 = tag;
            node->value30 = parsedVal;
            FUN_140293c50(&node->str38, &emptyStr);
            node->link00 = reinterpret_cast<long long>(head);
            node->parent08 = reinterpret_cast<long long>(head);
            node->link10 = reinterpret_cast<long long>(head);
            node->flags18 = 0;

            TagNode0x58 *parent = reinterpret_cast<TagNode0x58 *>(head->parent08);
            uint32_t insertLeft = 0;
            TagNode0x58 *cur = parent;
            while (!isNilNode(reinterpret_cast<long long *>(cur))) {
                parent = cur;
                insertLeft = (node->tag < parent->tag) ? 1U : 0U;
                cur = reinterpret_cast<TagNode0x58 *>(
                    insertLeft ? parent->link00 : parent->link10);
            }

            if (workMap.size == 0x2E8BA2E8BA2E8BAULL) {
                /* WARNING: Subroutine does not return */
                FUN_14010ca90();
            }
            struct InsertPos {
                TagNode0x58 *parent;
                uint64_t     leftFlag;
            } insPos = { parent, insertLeft };
            FUN_14043d070(reinterpret_cast<long long *>(&workMap),
                          reinterpret_cast<long long *>(&insPos),
                          reinterpret_cast<long long *>(node));
        }

        pos = nextPos;
    }

    if (workMap.size < static_cast<uint64_t>(expectedCount) && logOwner != nullptr) {
        char msgBuf[64];
        void *msg = FUN_140482120(
            msgBuf, "\tNot all parameters were found",
            reinterpret_cast<int64_t>(logOwner),
            reinterpret_cast<int64_t>(extraCtx));
        logMsg(logOwner, 3, static_cast<const char *>(msg));
    }

    outMap->head_node = workMap.head_node;
    outMap->size = workMap.size;
    workMap.head_node = newTreeHead0x58();
    workMap.size = 0;

    freeAndResetSso(&emptyStr);
    FUN_1403e9060(&workMap, &workMap,
                  reinterpret_cast<TagNode0x58 *>(workMap.head_node)->parent08);
    thunk_FUN_140e3676c(workMap.head_node);
    return outMap;
}

/* [VA: 0x140446270 | MOBILeditForensic.exe.c:705868 | FUN_140446270]
 * Reconstructed: qunlocking::parseKeystoreChrFileBlob
 *                (INFERRED — kiểm tra header 0x28 byte của tệp .chr type 5/6
 *                và chuyển phần thân cho parseKeymasterCharacteristicsBlob)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool parseKeystoreChrFileBlob(int64_t loaderSelf,
                              const MsvcStdString *chrBlob,
                              MsvcStdMapHeader *outMap,
                              void *extraCtx)
{
    void *logOwner = *reinterpret_cast<void **>(loaderSelf + 0x08);
    const uint64_t totalLen = chrBlob->size;
    if (totalLen < 0x28) {
        char msgBuf[64];
        void *msg = FUN_140482120(
            msgBuf, "Keystore blob too small: %x",
            static_cast<int64_t>(totalLen),
            reinterpret_cast<int64_t>(extraCtx));
        logMsg(logOwner, 3, static_cast<const char *>(msg));
        return false;
    }

    const char *raw = msvcStrData(chrBlob);
    uint8_t hdrCopy[40];
    memcpy(hdrCopy, raw, 0x28);
    uint8_t scratch[32];
    FUN_140e33af0(hdrCopy + 0x24, scratch);

    const uint8_t blobType = hdrCopy[1];
    if (blobType != 5 && blobType != 6) {
        char msgBuf[64];
        void *msg = FUN_140482120(
            msgBuf, "Unexpected blob type",
            reinterpret_cast<int64_t>(outMap),
            reinterpret_cast<int64_t>(extraCtx));
        logMsg(logOwner, 2, static_cast<const char *>(msg));
        return false;
    }

    const int32_t contentLen = *reinterpret_cast<const int32_t *>(hdrCopy + 0x24);
    if (totalLen != static_cast<uint64_t>(static_cast<int64_t>(contentLen) + 0x28ULL)) {
        char msgBuf[64];
        void *msg = FUN_140482120(
            msgBuf, "Unexpected content length",
            reinterpret_cast<int64_t>(outMap),
            reinterpret_cast<int64_t>(extraCtx));
        logMsg(logOwner, 2, static_cast<const char *>(msg));
    }

    if (chrBlob->size < 0x28) {
        /* WARNING: Subroutine does not return */
        FUN_140313790();
    }
    const size_t payloadLen = chrBlob->size - 0x28;
    MsvcStdString payloadStr = {};
    FUN_1400ff800(&payloadStr, msvcStrData(chrBlob) + 0x28, payloadLen);

    CharSpan span = { msvcStrData(&payloadStr), payloadStr.size };
    MsvcStdMapHeader parsedMap = {};
    parseKeymasterCharacteristicsBlob(&parsedMap, &span, logOwner, extraCtx);

    if (outMap != &parsedMap) {
        TagNode0x58 *oldHead = static_cast<TagNode0x58 *>(outMap->head_node);
        FUN_1403e9060(outMap, outMap, oldHead->parent08);
        oldHead->parent08 = reinterpret_cast<long long>(oldHead);
        oldHead->link00 = reinterpret_cast<long long>(oldHead);
        oldHead->link10 = reinterpret_cast<long long>(oldHead);
        outMap->size = 0;

        void *tmpHead = outMap->head_node;
        outMap->head_node = parsedMap.head_node;
        parsedMap.head_node = tmpHead;

        uint64_t tmpSize = outMap->size;
        outMap->size = parsedMap.size;
        parsedMap.size = tmpSize;
    }

    FUN_1403e9060(&parsedMap, &parsedMap,
                  static_cast<TagNode0x58 *>(parsedMap.head_node)->parent08);
    thunk_FUN_140e3676c(parsedMap.head_node);
    freeAndResetSso(&payloadStr);
    return outMap->size != 0;
}

/* [VA: 0x1404464d0 | MOBILeditForensic.exe.c:705986 | FUN_1404464d0]
 * Reconstructed: qunlocking::extractKeystoreKeyBlobPayload
 *                (INFERRED — kiểm tra header 0x28 byte của key/cert blob type 4/1,
 *                cờ super-encrypted 0x40000 / encrypted 0x10000, và gán payload)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
uint64_t extractKeystoreKeyBlobPayload(int64_t loaderSelf,
                                       const MsvcStdString *rawBlob,
                                       uint32_t *outEntry,
                                       uint64_t extraCtx)
{
    void *logOwner = *reinterpret_cast<void **>(loaderSelf + 0x08);
    if (rawBlob->size < 0x28) {
        char msgBuf[64];
        void *msg = FUN_140482120(
            msgBuf, "Keystore blob too small: %x",
            static_cast<int64_t>(rawBlob->size),
            static_cast<int64_t>(extraCtx));
        uint64_t r = static_cast<uint64_t>(
            logMsg(logOwner, 3, static_cast<const char *>(msg)));
        return r & ~0xFFULL;
    }

    const char *data = msvcStrData(rawBlob);
    uint8_t hdrCopy[40];
    memcpy(hdrCopy, data, 0x28);
    uint8_t scratch[32];
    FUN_140e33af0(hdrCopy + 0x24, scratch);

    const uint64_t hdrWord0 = *reinterpret_cast<const uint64_t *>(hdrCopy);
    const uint8_t blobType = hdrCopy[1];
    const uint32_t subcompType = outEntry[0];

    const bool typeMatches =
        (blobType == 4 && subcompType == 0) ||
        (blobType == 1 && (subcompType - 1U) < 2U);

    if (!typeMatches) {
        char msgBuf[64];
        void *msg = FUN_140482120(
            msgBuf, "Keystore type/subcomponent mismatch: %d/%d",
            static_cast<int64_t>(subcompType),
            static_cast<int64_t>(blobType));
        uint64_t r = static_cast<uint64_t>(
            logMsg(logOwner, 3, static_cast<const char *>(msg)));
        return r & ~0xFFULL;
    }

    /* Ghidra 4186-4193: cờ mã hóa (0x10000 = encrypted, 0x40000 = super-encrypted) → byte +0x28. */
    const uint8_t isEncrypted =
        (((hdrWord0 & 0x10000ULL) != 0) || ((hdrWord0 & 0x40000ULL) != 0)) ? 1U : 0U;
    *reinterpret_cast<uint8_t *>(outEntry + 10) = isEncrypted;

    uint64_t valueLen = *reinterpret_cast<const uint32_t *>(hdrCopy + 0x24);
    const uint64_t totalSize = rawBlob->size;
    if (valueLen + 0x28ULL > totalSize) {
        char msgBuf[64];
        void *msg = nullptr;
        if ((hdrWord0 & 0x40000ULL) == 0) {
            msg = FUN_140482120(
                msgBuf, "Keystore blob too small: %x, expected value length %x",
                static_cast<int64_t>(totalSize),
                static_cast<int64_t>(valueLen));
        } else {
            msg = FUN_140482120(
                msgBuf, "Keystore blob is super encrypted",
                static_cast<int64_t>(valueLen),
                static_cast<int64_t>(valueLen));
        }
        uint64_t r = static_cast<uint64_t>(
            logMsg(logOwner, 3, static_cast<const char *>(msg)));
        return r & ~0xFFULL;
    }

    if (totalSize < 0x28) {
        /* WARNING: Subroutine does not return */
        FUN_140313790();
    }
    if (totalSize - 0x28ULL < valueLen)
        valueLen = totalSize - 0x28ULL;

    MsvcStdString slice = {};
    FUN_1400ff800(&slice, msvcStrData(rawBlob) + 0x28, static_cast<size_t>(valueLen));
    FUN_14030e920(reinterpret_cast<MsvcStdString *>(outEntry + 2), &slice);
    freeAndResetSso(&slice);
    return 1ULL;
}

/* [VA: 0x1404466d0 | MOBILeditForensic.exe.c:706089 | FUN_1404466d0]
 * Reconstructed: qunlocking::pushBackFormatOutputBuffer
 *                (INFERRED — std::_Fmt_buffer::push_back, grow qua vft[0])
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void pushBackFormatOutputBuffer(uint64_t *fmtBuf, uint8_t ch)
{
    if (fmtBuf[3] < fmtBuf[2] + 1ULL) {
        void (*growFn)(uint64_t *) =
            *reinterpret_cast<void (**)(uint64_t *)>(fmtBuf[0]);
        growFn(fmtBuf);
    }
    *reinterpret_cast<uint8_t *>(fmtBuf[1] + fmtBuf[2]) = ch;
    fmtBuf[2] = fmtBuf[2] + 1ULL;
}

/* [VA: 0x140446710 | MOBILeditForensic.exe.c:706102 | FUN_140446710]
 * Reconstructed: qunlocking::pushBackCharToString
 *                (INFERRED — std::string::push_back fast/slow path)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void pushBackCharToString(MsvcStdString *str, char ch)
{
    const uint64_t curSize = str->size;
    if (curSize < str->capacity) {
        str->size = curSize + 1;
        char *buf = (str->capacity > 0xF) ? str->u.heap_ptr : str->u.inline_buf;
        buf[curSize] = ch;
        buf[curSize + 1] = '\0';
        return;
    }
    FUN_140305c00(str, 1, 0, ch);
}

/* [VA: 0x140446750 | MOBILeditForensic.exe.c:706124 | FUN_140446750]
 * Reconstructed: qunlocking::pushBackKeyEntry0x60
 *                (INFERRED — std::vector<KeyEntry>::push_back với stride 0x60)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void pushBackKeyEntry0x60(int64_t *vec, const uint32_t *entrySrc)
{
    uint32_t *endPtr = reinterpret_cast<uint32_t *>(vec[1]);
    if (endPtr != reinterpret_cast<uint32_t *>(vec[2])) {
        FUN_14042fef0(vec, endPtr, reinterpret_cast<long long>(entrySrc));
        vec[1] = vec[1] + 0x60;
        return;
    }
    FUN_140421360(vec, endPtr, reinterpret_cast<long long>(entrySrc));
}

/* [VA: 0x140446800 | MOBILeditForensic.exe.c:706141 | FUN_140446800]
 * Reconstructed: qunlocking::reserveMsvcString
 *                (INFERRED — std::string::reserve giữ nguyên size)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void reserveMsvcString(MsvcStdString *str, uint64_t newCap)
{
    if (str->capacity < newCap) {
        const uint64_t savedSize = str->size;
        FUN_14030e560(str, static_cast<long long>(newCap - savedSize));
        str->size = savedSize;
    }
}

/* [VA: 0x140446840 | MOBILeditForensic.exe.c:706156 | FUN_140446840]
 * Reconstructed: qunlocking::resetSharedPtrPair
 *                (INFERRED — std::shared_ptr::reset, zero pair + giảm refcount)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void resetSharedPtrPair(void **pair)
{
    void *ctrl = pair[1];
    pair[0] = nullptr;
    pair[1] = nullptr;
    releaseSharedCtrl(ctrl);
}

/* [VA: 0x1404468f0 | MOBILeditForensic.exe.c:706191 | FUN_1404468f0]
 * Reconstructed: qunlocking::shrinkToFitMsvcString
 *                (INFERRED — std::string::shrink_to_fit chuyển về SSO hoặc co heap)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void shrinkToFitMsvcString(MsvcStdString *str)
{
    if (str->capacity <= 0xF)
        return;

    const uint64_t len = str->size;
    if (len < 0x10) {
        char *oldHeap = str->u.heap_ptr;
        memcpy(str->u.inline_buf, oldHeap, static_cast<size_t>(len + 1));
        /* ext: MSVC size/length guard (>0xFFF over-aligned delete) folded */
        thunk_FUN_140e3676c(oldHeap);
        str->capacity = 0xF;
        return;
    }

    uint64_t targetCap = len | 0xFULL;
    if (targetCap > 0x7FFFFFFFFFFFFFFFULL)
        targetCap = 0x7FFFFFFFFFFFFFFFULL;

    if (targetCap < str->capacity) {
        const size_t allocBytes = static_cast<size_t>(targetCap + 1);
        char *newBuf = nullptr;
        if (allocBytes != 0) {
            if (allocBytes < 0x1000) {
                newBuf = static_cast<char *>(FUN_140e361a4(allocBytes));
            } else {
                if (targetCap + 0x28ULL <= allocBytes) {
                    /* WARNING: Subroutine does not return */
                    FUN_1400eab20();
                }
                void *raw = FUN_140e361a4(static_cast<size_t>(targetCap + 0x28ULL));
                if (raw == nullptr) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                uintptr_t aligned = (reinterpret_cast<uintptr_t>(raw) + 0x27ULL) & ~0x1FULL;
                newBuf = reinterpret_cast<char *>(aligned);
                *reinterpret_cast<void **>(newBuf - 8) = raw;
            }
        }
        memcpy(newBuf, str->u.heap_ptr, static_cast<size_t>(str->size + 1));
        thunk_FUN_140e3676c(str->u.heap_ptr);
        str->u.heap_ptr = newBuf;
        str->capacity = targetCap;
    }
}

/* [VA: 0x140446a40 | MOBILeditForensic.exe.c:706256 | FUN_140446a40]
 * Reconstructed: qunlocking::signbitFloat (INFERRED — std::signbit(float) qua _fdsign)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool signbitFloat(void)
{
    return _fdsign() != 0;
}

/* [VA: 0x140446a60 | MOBILeditForensic.exe.c:706267 | FUN_140446a60]
 * Reconstructed: qunlocking::signbitDouble (INFERRED — std::signbit(double) qua _dsign)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool signbitDouble(void)
{
    return _dsign() != 0;
}

/* [VA: 0x140446a80 | MOBILeditForensic.exe.c:706278 | FUN_140446a80]
 * Reconstructed: qunlocking::signbitLongDouble (INFERRED — std::signbit(long double) qua _ldsign)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool signbitLongDouble(void)
{
    return _ldsign() != 0;
}

/* [VA: 0x140446b50 | MOBILeditForensic.exe.c:706289 | FUN_140446b50]
 * Reconstructed: qunlocking::stringStartsWithCStr
 *                (INFERRED — std::string::starts_with(const char*))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool stringStartsWithCStr(const MsvcStdString *str, const char *prefix)
{
    const char *buf = msvcStrData(str);
    size_t prefixLen = 0;
    while (prefix[prefixLen] != '\0')
        ++prefixLen;
    if (str->size < prefixLen)
        return false;
    return memcmp(buf, prefix, prefixLen) == 0;
}

/* [VA: 0x140446ba0 | MOBILeditForensic.exe.c:706314 | FUN_140446ba0]
 * Reconstructed: qunlocking::stringStartsWithView
 *                (INFERRED — std::string::starts_with(std::string_view))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool stringStartsWithView(const MsvcStdString *str, const CharSpan *prefix)
{
    const char *buf = msvcStrData(str);
    if (str->size < prefix->size)
        return false;
    return memcmp(buf, prefix->data, static_cast<size_t>(prefix->size)) == 0;
}

/* [VA: 0x140446be0 | MOBILeditForensic.exe.c:706334 | FUN_140446be0]
 * Reconstructed: qunlocking::stringViewStartsWithCStr
 *                (INFERRED — std::string_view::starts_with(const char*))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool stringViewStartsWithCStr(const CharSpan *view, const char *prefix)
{
    size_t prefixLen = 0;
    while (prefix[prefixLen] != '\0')
        ++prefixLen;
    if (view->size < prefixLen)
        return false;
    return memcmp(view->data, prefix, prefixLen) == 0;
}

/* [VA: 0x140446c20 | MOBILeditForensic.exe.c:706353 | FUN_140446c20]
 * Reconstructed: qunlocking::stringViewStartsWithView
 *                (INFERRED — std::string_view::starts_with(std::string_view))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
bool stringViewStartsWithView(const CharSpan *view, const CharSpan *prefix)
{
    if (view->size < prefix->size)
        return false;
    return memcmp(view->data, prefix->data, static_cast<size_t>(prefix->size)) == 0;
}

/* [VA: 0x140446c50 | MOBILeditForensic.exe.c:706367 | FUN_140446c50]
 * Reconstructed: qunlocking::parseStdStol
 *                (INFERRED — std::stol(const std::string&, size_t*, int))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
long parseStdStol(const MsvcStdString *str, size_t *idxOut, int base)
{
    int *errPtr = _errno();
    const char *cstr = msvcStrData(str);
    char *endPtr = nullptr;
    *errPtr = 0;
    const long val = strtol(cstr, &endPtr, base);
    if (cstr == endPtr) {
        /* WARNING: Subroutine does not return */
        std::_Xinvalid_argument("invalid stol argument");
    }
    if (*errPtr == ERANGE) { /* 0x22 */
        /* WARNING: Subroutine does not return */
        std::_Xout_of_range("stol argument out of range");
    }
    if (idxOut != nullptr)
        *idxOut = static_cast<size_t>(endPtr - cstr);
    return val;
}

/* [VA: 0x140446ce0 | MOBILeditForensic.exe.c:706395 | FUN_140446ce0]
 * Reconstructed: qunlocking::substrMsvcString
 *                (INFERRED — std::string::substr(pos, count))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
MsvcStdString *substrMsvcString(const MsvcStdString *src,
                                MsvcStdString *outSubstr,
                                uint64_t pos,
                                uint64_t count)
{
    memset(outSubstr, 0, sizeof(MsvcStdString));
    if (pos > src->size) {
        /* WARNING: Subroutine does not return */
        FUN_140313790();
    }
    const uint64_t avail = src->size - pos;
    if (avail < count)
        count = avail;
    FUN_1400ff800(outSubstr, msvcStrData(src) + pos, static_cast<size_t>(count));
    return outSubstr;
}

/* [VA: 0x140446d60 | MOBILeditForensic.exe.c:706422 | FUN_140446d60]
 * Reconstructed: qunlocking::appendSqliteKeyParameterRow
 *                (INFERRED — callback đọc 1 dòng bảng `keyparameter` ("tag", "data")
 *                từ persistent.sqlite và chèn TagNode0x58 vào map tham số)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
void appendSqliteKeyParameterRow(MsvcStdMapHeader *outTagMap, int64_t *rowMap)
{
    MsvcStdString dataStr;
    resetEmptySso(&dataStr);

    /* Ghidra 4624-4702: tra cứu cột "tag" (0x676174, len 3) trong cây StrKeyNode0x68. */
    static const char kTagCol[4] = "tag";
    StrKeyNode0x68 *head = reinterpret_cast<StrKeyNode0x68 *>(*rowMap);
    StrKeyNode0x68 *cur = reinterpret_cast<StrKeyNode0x68 *>(head->parent08);
    StrKeyNode0x68 *lower = head;
    while (!isNilNode(reinterpret_cast<long long *>(cur))) {
        const char *kData = msvcStrData(&cur->key);
        const uint64_t kLen = cur->key.size;
        const size_t cmpLen = (kLen > 3) ? 3 : static_cast<size_t>(kLen);
        int cmp = memcmp(kData, kTagCol, cmpLen);
        if (cmp == 0)
            cmp = (kLen < 3) ? -1 : ((kLen > 3) ? 1 : 0);
        if (cmp >= 0) {
            lower = cur;
            cur = reinterpret_cast<StrKeyNode0x68 *>(cur->link00);
        } else {
            cur = reinterpret_cast<StrKeyNode0x68 *>(cur->link10);
        }
    }

    if (isNilNode(reinterpret_cast<long long *>(lower))) {
        /* WARNING: Subroutine does not return */
        std::_Xout_of_range("invalid map<K, T> key");
    }
    {
        const char *kData = msvcStrData(&lower->key);
        const uint64_t kLen = lower->key.size;
        const size_t cmpLen = (kLen < 3) ? static_cast<size_t>(kLen) : 3;
        int cmp = memcmp(kTagCol, kData, cmpLen);
        if (cmp == 0)
            cmp = (kLen > 3) ? -1 : ((kLen < 3) ? 1 : 0);
        if (cmp < 0) {
            /* WARNING: Subroutine does not return */
            std::_Xout_of_range("invalid map<K, T> key");
        }
    }

    /* Ghidra 4703-4718: kiểm tra cell type byte tại +0x60 == 0 (integer) và đọc tag u32. */
    const uint8_t *tagCell = reinterpret_cast<const uint8_t *>(&lower->value40);
    const uint8_t tagVariantIdx = *reinterpret_cast<const uint8_t *>(
        reinterpret_cast<const char *>(lower) + 0x60);
    uint32_t tag = 0;
    bool tagFailed = true;
    if (tagCell != nullptr && tagVariantIdx == 0 && FUN_14043bac0() != '\0') {
        tag = *reinterpret_cast<const uint32_t *>(tagCell);
        tagFailed = false;
    }

    if (tagFailed) {
        freeAndResetSso(&dataStr);
        FUN_1404219c0(rowMap, rowMap,
                      reinterpret_cast<StrKeyNode0x68 *>(*rowMap)->parent08);
        thunk_FUN_140e3676c(reinterpret_cast<void *>(*rowMap));
        return;
    }

    /* Ghidra 4734-4906: phân nhánh theo loại tag KeyMaster (high nibble) để đọc cột "data". */
    const uint32_t tagType = tag & 0xF0000000U;
    int64_t intVal = 0;
    static const char kDataCol[5] = "data";
    MsvcStdString dataColKey;
    resetEmptySso(&dataColKey);
    memcpy(dataColKey.u.inline_buf, kDataCol, 5);
    dataColKey.size = 4;

    if (tagType <= 0x50000000U && tagType != 0x50000000U) {
        if (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0) {
            /* KM_ENUM / KM_ENUM_REP / KM_UINT / KM_UINT_REP (32-bit int) */
            struct FnClosure {
                const void *vft;
                uint32_t   *tagPtr;
                int64_t    *valPtr;
            } fnObj = { std__Func_impl_no_alloc_vftable, &tag, &intVal };
            if (FUN_140431db0(rowMap, &dataColKey, 0, &fnObj) != '\0') {
                intVal = static_cast<uint32_t>(intVal);
                goto insert_param_node;
            }
        }
        freeAndResetSso(&dataStr);
        FUN_140436bc0(rowMap);
        return;
    }

    if (tagType == 0x50000000U || tagType == 0x60000000U || tagType == 0xA0000000U) {
        /* KM_ULONG / KM_DATE / KM_ULONG_REP (64-bit int trong cột "data") */
        StrKeyNode0x68 *dCur = reinterpret_cast<StrKeyNode0x68 *>(head->parent08);
        StrKeyNode0x68 *dLow = head;
        while (!isNilNode(reinterpret_cast<long long *>(dCur))) {
            const char *kData = msvcStrData(&dCur->key);
            const uint64_t kLen = dCur->key.size;
            const size_t cmpLen = (kLen > 4) ? 4 : static_cast<size_t>(kLen);
            int cmp = memcmp(kData, kDataCol, cmpLen);
            if (cmp == 0)
                cmp = (kLen < 4) ? -1 : ((kLen > 4) ? 1 : 0);
            if (cmp >= 0) {
                dLow = dCur;
                dCur = reinterpret_cast<StrKeyNode0x68 *>(dCur->link00);
            } else {
                dCur = reinterpret_cast<StrKeyNode0x68 *>(dCur->link10);
            }
        }
        if (isNilNode(reinterpret_cast<long long *>(dLow))) {
            /* WARNING: Subroutine does not return */
            std::_Xout_of_range("invalid map<K, T> key");
        }
        {
            const char *kData = msvcStrData(&dLow->key);
            const uint64_t kLen = dLow->key.size;
            const size_t cmpLen = (kLen < 4) ? static_cast<size_t>(kLen) : 4;
            int cmp = memcmp(kDataCol, kData, cmpLen);
            if (cmp == 0)
                cmp = (kLen > 4) ? -1 : ((kLen < 4) ? 1 : 0);
            if (cmp < 0) {
                /* WARNING: Subroutine does not return */
                std::_Xout_of_range("invalid map<K, T> key");
            }
        }

        const uint8_t dVarIdx = *reinterpret_cast<const uint8_t *>(
            reinterpret_cast<const char *>(dLow) + 0x60);
        struct FnClosure64 {
            const void *vft;
            uint32_t   *tagPtr;
            int64_t    *valPtr;
        } fn64 = { std__Func_impl_no_alloc_vftable, &tag, &intVal };
        if (&dLow->value40 == nullptr || dVarIdx != 0 ||
            FUN_14043ba40(&fn64, &dLow->value40) == '\0') {
            freeAndResetSso(&dataStr);
            FUN_140436bc0(rowMap);
            return;
        }
        intVal = *reinterpret_cast<const int64_t *>(&dLow->value40);
    } else if (tagType == 0x70000000U) {
        /* KM_BOOL */
        intVal = 1;
    } else if (((tagType + 0x80000000U) & 0xEFFFFFFFU) == 0) {
        /* KM_BIGNUM (0x80000000) / KM_BYTES (0x90000000): blob byte-array (variant idx == 3) */
        uint64_t *cellPtr = FUN_140441180(rowMap, &dataColKey);
        if (cellPtr == nullptr ||
            *reinterpret_cast<const uint8_t *>(cellPtr + 4) != 3) {
            freeAndResetSso(&dataStr);
            FUN_140436bc0(rowMap);
            return;
        }
        FUN_14030e920(&dataStr, cellPtr);
    } else {
        freeAndResetSso(&dataStr);
        FUN_140436bc0(rowMap);
        return;
    }

insert_param_node:
    /* Ghidra 4908-4913: đóng gói record tạm (layout tương thích FUN_140443b20) rồi chèn. */
    {
        struct ParamEntryTmp {
            uint32_t      tag00;
            uint32_t      pad04;
            uint32_t      tag08;
            uint32_t      pad0C;
            int64_t       val10;
            MsvcStdString str18;
        } entryTmp;
        entryTmp.tag00 = tag;
        entryTmp.pad04 = 0;
        entryTmp.tag08 = tag;
        entryTmp.pad0C = 0;
        entryTmp.val10 = intVal;
        FUN_140293c50(&entryTmp.str18, &dataStr);
        FUN_140443b20(outTagMap, reinterpret_cast<const TagNode0x58 *>(&entryTmp));
        freeAndResetSso(&entryTmp.str18);
    }

    freeAndResetSso(&dataStr);
    FUN_1404219c0(rowMap, rowMap,
                  reinterpret_cast<StrKeyNode0x68 *>(*rowMap)->parent08);
    thunk_FUN_140e3676c(reinterpret_cast<void *>(*rowMap));
}

/* [VA: 0x140447400 | MOBILeditForensic.exe.c:706791 | FUN_140447400]
 * Reconstructed: qunlocking::formatSelectKeyParametersSql
 *                (INFERRED — std::format cho truy vấn SQL bảng `keyparameter`
 *                theo `kp.keyentryid = {}`)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
MsvcStdString *formatSelectKeyParametersSql(MsvcStdString *outSql, uint64_t keyEntryId)
{
    struct FmtArg {
        uint64_t typeDesc;
        uint64_t value;
    } arg = { 0x3000000000000000ULL, keyEntryId };

    struct FmtArgStore {
        uint64_t count;
        FmtArg  *args;
    } store = { 1ULL, &arg };

    CharSpan fmtSpan = {
        "\n\t\t\t\t\tSELECT\n\t\t\t\t\t\tkp.tag,\n\t\t\t\t\t\tkp.data\n\t\t\t\t\tFROM keyparameter kp\n\t\t\t\t\tWHERE kp.keyentryid = {}",
        0x60ULL
    };
    FUN_140433830(outSql, &fmtSpan, &store);
    return outSql;
}

/* [VA: 0x1404474b0 | MOBILeditForensic.exe.c:706820 | FUN_1404474b0]
 * Reconstructed: qunlocking::toCharsInt64 (INFERRED — std::to_chars(int64_t))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsInt64(ToCharsResult *out, void *first, long long last,
                            uint64_t val, int base)
{
    FUN_140427200(out, first, last, val, base);
    return out;
}

/* [VA: 0x1404474d0 | MOBILeditForensic.exe.c:706830 | FUN_1404474d0]
 * Reconstructed: qunlocking::toCharsUint32 (INFERRED — std::to_chars(uint32_t))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsUint32(ToCharsResult *out, uint8_t *first, uint8_t *last,
                             uint32_t val, uint32_t base)
{
    FUN_140427420(out, first, last, val, base);
    return out;
}

/* [VA: 0x1404474f0 | MOBILeditForensic.exe.c:706840 | FUN_1404474f0]
 * Reconstructed: qunlocking::toCharsUint64 (INFERRED — std::to_chars(uint64_t))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsUint64(ToCharsResult *out, void *first, long long last,
                             uint64_t val, uint32_t base)
{
    FUN_140427650(out, first, last, val, base);
    return out;
}

/* [VA: 0x140447510 | MOBILeditForensic.exe.c:706850 | FUN_140447510]
 * Reconstructed: qunlocking::toCharsFloatShortest
 *                (INFERRED — std::to_chars(char*, char*, float) shortest Ryu representation)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsFloatShortest(ToCharsResult *out, char *first, char *last,
                                    uint32_t floatBits)
{
    uint32_t absBits = floatBits;
    if (static_cast<int32_t>(floatBits) < 0) {
        if (first == last) {
            out->ec = 0x84; /* std::errc::value_too_large */
            out->ptr = last;
            return out;
        }
        *first++ = '-';
        absBits = floatBits & 0x7FFFFFFFU;
    }

    if ((absBits & 0x7F800000U) == 0x7F800000U) {
        const uint32_t mant = absBits & 0x7FFFFFU;
        const char *special = "nan";
        size_t specLen = 3;
        if (mant == 0) {
            special = "inf";
            specLen = 3;
        } else if (static_cast<int32_t>(floatBits) < 0 && mant == 0x400000U) {
            special = "nan(ind)";
            specLen = 8;
        } else if ((mant >> 22) == 0) {
            special = "nan(snan)";
            specLen = 9;
        }

        if (static_cast<ptrdiff_t>(last - first) < static_cast<ptrdiff_t>(specLen)) {
            out->ec = 0x84;
            out->ptr = last;
        } else {
            memcpy(first, special, specLen);
            out->ec = 0;
            out->ptr = first + specLen;
        }
        return out;
    }

    ToCharsResult tmp = { last, 0, 0 };
    if (absBits == 0) {
        if (first == last) {
            tmp.ec = 0x84;
        } else {
            *first = '0';
            tmp.ptr = first + 1;
            tmp.ec = 0;
        }
    } else {
        const uint64_t dec = FUN_14043fb30(absBits & 0x7FFFFFU, absBits >> 23);
        FUN_14042edb0(&tmp, first, reinterpret_cast<long long>(last),
                      dec, 0, absBits & 0x7FFFFFU, absBits >> 23);
    }
    out->ec = tmp.ec;
    out->ptr = tmp.ptr;
    return out;
}

/* [VA: 0x140447690 | MOBILeditForensic.exe.c:706924 | FUN_140447690]
 * Reconstructed: qunlocking::toCharsFloatFormat
 *                (INFERRED — std::to_chars(char*, char*, float, chars_format))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsFloatFormat(ToCharsResult *out, char *first, char *last,
                                  uint32_t floatBits, int charsFmt)
{
    uint32_t absBits = floatBits;
    if (static_cast<int32_t>(floatBits) < 0) {
        if (first == last) {
            out->ptr = last;
            out->ec = 0x84;
            return out;
        }
        *first++ = '-';
        absBits = floatBits & 0x7FFFFFFFU;
    }

    if ((absBits & 0x7F800000U) == 0x7F800000U) {
        const uint32_t mant = absBits & 0x7FFFFFU;
        const char *special = "nan";
        size_t specLen = 3;
        if (mant == 0) {
            special = "inf";
            specLen = 3;
        } else if (static_cast<int32_t>(floatBits) < 0 && mant == 0x400000U) {
            special = "nan(ind)";
            specLen = 8;
        } else if ((mant >> 22) == 0) {
            special = "nan(snan)";
            specLen = 9;
        }

        if (static_cast<ptrdiff_t>(last - first) < static_cast<ptrdiff_t>(specLen)) {
            out->ptr = last;
            out->ec = 0x84;
            return out;
        }
        memcpy(first, special, specLen);
        out->ec = 0;
        out->ptr = first + specLen;
        return out;
    }

    if (charsFmt == 4) { /* chars_format::hex */
        FUN_1404234a0(out, first, last, absBits);
        return out;
    }
    FUN_1404237f0(out, first, last, absBits, charsFmt);
    return out;
}

/* [VA: 0x1404477d0 | MOBILeditForensic.exe.c:706980 | FUN_1404477d0]
 * Reconstructed: qunlocking::toCharsFloatPrecision
 *                (INFERRED — std::to_chars(char*, char*, float, chars_format, int precision))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsFloatPrecision(ToCharsResult *out, char *first, char *last,
                                     float val, int charsFmt, uint32_t precision)
{
    uint32_t rawBits = 0;
    memcpy(&rawBits, &val, sizeof(rawBits));

    float absVal = val;
    uint32_t absBits = rawBits;
    if (static_cast<int32_t>(rawBits) < 0) {
        if (first == last) {
            out->ptr = last;
            out->ec = 0x84;
            return out;
        }
        *first++ = '-';
        absBits = rawBits & 0x7FFFFFFFU;
        memcpy(&absVal, &absBits, sizeof(absVal));
    }

    if ((absBits & 0x7F800000U) == 0x7F800000U) {
        const uint32_t mant = absBits & 0x7FFFFFU;
        const char *special = "nan";
        size_t specLen = 3;
        if (mant == 0) {
            special = "inf";
            specLen = 3;
        } else if (static_cast<int32_t>(rawBits) < 0 && mant == 0x400000U) {
            special = "nan(ind)";
            specLen = 8;
        } else if ((mant >> 22) == 0) {
            special = "nan(snan)";
            specLen = 9;
        }

        if (static_cast<ptrdiff_t>(last - first) < static_cast<ptrdiff_t>(specLen)) {
            out->ptr = last;
            out->ec = 0x84;
            return out;
        }
        memcpy(first, special, specLen);
        out->ec = 0;
        out->ptr = first + specLen;
        return out;
    }

    if (charsFmt == 1) { /* scientific */
        FUN_140423930(out, first, last, absVal, precision);
        return out;
    }
    if (charsFmt == 2) { /* fixed */
        FUN_140422920(out, first, last, absVal, precision);
        return out;
    }
    if (charsFmt == 3) { /* general */
        FUN_1404229e0(out, first, last, absVal, precision);
        return out;
    }
    FUN_140423010(out, first, last, absBits, precision); /* hex */
    return out;
}

/* [VA: 0x140447950 | MOBILeditForensic.exe.c:707046 | FUN_140447950]
 * Reconstructed: qunlocking::toCharsDoubleShortest
 *                (INFERRED — std::to_chars(char*, char*, double))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsDoubleShortest(ToCharsResult *out, char *first, char *last)
{
    FUN_1404227c0(out, first, last);
    return out;
}

/* [VA: 0x140447980 | MOBILeditForensic.exe.c:707055 | FUN_140447980]
 * Reconstructed: qunlocking::toCharsDoubleFormat
 *                (INFERRED — std::to_chars(char*, char*, double, chars_format))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsDoubleFormat(ToCharsResult *out, char *first, char *last,
                                   uint64_t doubleBits, int charsFmt)
{
    FUN_1404221b0(out, first, last, doubleBits, charsFmt);
    return out;
}

/* [VA: 0x1404479b0 | MOBILeditForensic.exe.c:707065 | FUN_1404479b0]
 * Reconstructed: qunlocking::toCharsDoublePrecision
 *                (INFERRED — std::to_chars(char*, char*, double, chars_format, int))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsDoublePrecision(ToCharsResult *out, char *first, char *last,
                                      uint64_t doubleBits, int charsFmt, uint32_t precision)
{
    FUN_1404224a0(out, first, last, doubleBits, charsFmt, precision);
    return out;
}

/* [VA: 0x1404479e0 | MOBILeditForensic.exe.c:707076 | FUN_1404479e0]
 * Reconstructed: qunlocking::toCharsLongDoubleShortest
 *                (INFERRED — std::to_chars(char*, char*, long double))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsLongDoubleShortest(ToCharsResult *out, char *first, char *last)
{
    FUN_1404227c0(out, first, last);
    return out;
}

/* [VA: 0x140447a10 | MOBILeditForensic.exe.c:707085 | FUN_140447a10]
 * Reconstructed: qunlocking::toCharsLongDoubleFormat
 *                (INFERRED — std::to_chars(char*, char*, long double, chars_format))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsLongDoubleFormat(ToCharsResult *out, char *first, char *last,
                                       uint64_t ldBits, int charsFmt)
{
    FUN_1404221b0(out, first, last, ldBits, charsFmt);
    return out;
}

/* [VA: 0x140447a40 | MOBILeditForensic.exe.c:707095 | FUN_140447a40]
 * Reconstructed: qunlocking::toCharsLongDoublePrecision
 *                (INFERRED — std::to_chars(char*, char*, long double, chars_format, int))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsLongDoublePrecision(ToCharsResult *out, char *first, char *last,
                                          uint64_t ldBits, int charsFmt, uint32_t precision)
{
    FUN_1404224a0(out, first, last, ldBits, charsFmt, precision);
    return out;
}

/* [VA: 0x140447a70 | MOBILeditForensic.exe.c:707106 | FUN_140447a70]
 * Reconstructed: qunlocking::toCharsSigned8 (INFERRED — std::to_chars(int8_t))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsSigned8(ToCharsResult *out, uint8_t *first, uint8_t *last,
                              uint64_t val, int base)
{
    FUN_140427860(out, first, last, val, base);
    return out;
}

/* [VA: 0x140447a90 | MOBILeditForensic.exe.c:707117 | FUN_140447a90]
 * Reconstructed: qunlocking::toCharsSigned16 (INFERRED — std::to_chars(int16_t))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
ToCharsResult *toCharsSigned16(ToCharsResult *out, void *first, long long last,
                               uint64_t val, int base)
{
    FUN_140427ab0(out, first, last, val, base);
    return out;
}

/* [VA: 0x140447ab0 | MOBILeditForensic.exe.c:707127 | FUN_140447ab0]
 * Reconstructed: qunlocking::int64ToStdString
 *                (INFERRED — std::to_string(long long) thập phân có dấu)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
MsvcStdString *int64ToStdString(MsvcStdString *outStr, int64_t value)
{
    char digitBuf[24];
    char *endPtr = digitBuf + sizeof(digitBuf);
    char *cur = endPtr;

    if (value < 0) {
        uint64_t mag = 0ULL - static_cast<uint64_t>(value);
        do {
            --cur;
            const uint64_t q = mag / 10ULL;
            *cur = static_cast<char>((mag - q * 10ULL) + '0');
            mag = q;
        } while (mag != 0);
        --cur;
        *cur = '-';
    } else {
        uint64_t mag = static_cast<uint64_t>(value);
        do {
            --cur;
            const uint64_t q = mag / 10ULL;
            *cur = static_cast<char>((mag - q * 10ULL) + '0');
            mag = q;
        } while (mag != 0);
    }

    FUN_14041c8a0(outStr, cur, endPtr);
    return outStr;
}

/* [VA: 0x140447b90 | MOBILeditForensic.exe.c:707170 | FUN_140447b90]
 * Reconstructed: qunlocking::invokeVirtualSlot0x38
 *                (INFERRED — gọi vft[7] (+0x38) trên param_1 và trả param_2)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
uint64_t invokeVirtualSlot0x38(int64_t *obj, uint64_t retArg)
{
    void (**vft)(int64_t *, uint64_t) =
        *reinterpret_cast<void (***)(int64_t *, uint64_t)>(obj);
    vft[7](obj, retArg);
    return retArg;
}

/* [VA: 0x140447bd0 | MOBILeditForensic.exe.c:707179 | FUN_140447bd0]
 * Reconstructed: qunlocking::uninitializedCopyRangeBytes
 *                (INFERRED — memmove [first, last) sang dst, trả dst + len)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
char *uninitializedCopyRangeBytes(const void *first, const void *last, char *dst)
{
    const size_t n = static_cast<size_t>(
        static_cast<const char *>(last) - static_cast<const char *>(first));
    memmove(dst, first, n);
    return dst + n;
}

/* [VA: 0x140447c00 | MOBILeditForensic.exe.c:707188 | FUN_140447c00]
 * Reconstructed: qunlocking::uninitializedCopyNBytes
 *                (INFERRED — memmove n byte từ src sang dst, trả dst + n)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
char *uninitializedCopyNBytes(const void *src, size_t byteCount, char *dst)
{
    memmove(dst, src, byteCount);
    return dst + byteCount;
}

/* [VA: 0x140447c40 | MOBILeditForensic.exe.c:707197 | FUN_140447c40]
 * Reconstructed: qunlocking::findKeymasterTagUint32OrDefault
 *                (INFERRED — tra cứu giá trị u32 của tag trong cây TagNode0x58;
 *                KM_BOOL trả 1/0, KM_ENUM/UINT/ULONG/DATE trả value30 hoặc DAT_1434e8b58)
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
uint32_t findKeymasterTagUint32OrDefault(const MsvcStdMapHeader *tagMap, uint32_t tag)
{
    const uint32_t tagType = tag & 0xF0000000U;
    const TagNode0x58 *head = static_cast<const TagNode0x58 *>(tagMap->head_node);

    if (tagType == 0x70000000U) {
        /* KM_BOOL: kiểm tra sự tồn tại của node khớp tag */
        const TagNode0x58 *cur = reinterpret_cast<const TagNode0x58 *>(head->parent08);
        const TagNode0x58 *lower = head;
        while (!isNilNode(const_cast<long long *>(reinterpret_cast<const long long *>(cur)))) {
            if (cur->tag < tag) {
                cur = reinterpret_cast<const TagNode0x58 *>(cur->link10);
            } else {
                lower = cur;
                cur = reinterpret_cast<const TagNode0x58 *>(cur->link00);
            }
        }
        if (!isNilNode(const_cast<long long *>(reinterpret_cast<const long long *>(lower))) &&
            lower->tag <= tag) {
            return 1U;
        }
        return 0U;
    }

    const bool isNumericTag =
        (tagType == 0x50000000U) ||
        (tagType == 0x60000000U) ||
        (tagType == 0xA0000000U) ||
        (tagType < 0x50000000U && (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0));

    if (!isNumericTag)
        return 0U;

    /* Ghidra 5338-5442: lower_bound lần 1 để xác nhận tồn tại, lần 2 lấy node chứa value30. */
    const TagNode0x58 *root = reinterpret_cast<const TagNode0x58 *>(head->parent08);
    const TagNode0x58 *cur = root;
    const TagNode0x58 *lower = head;
    while (!isNilNode(const_cast<long long *>(reinterpret_cast<const long long *>(cur)))) {
        if (cur->tag < tag) {
            cur = reinterpret_cast<const TagNode0x58 *>(cur->link10);
        } else {
            lower = cur;
            cur = reinterpret_cast<const TagNode0x58 *>(cur->link00);
        }
    }

    if (isNilNode(const_cast<long long *>(reinterpret_cast<const long long *>(lower))) ||
        tag < lower->tag) {
        return DAT_1434e8b58;
    }

    const TagNode0x58 *cur2 = root;
    const TagNode0x58 *found = head;
    while (!isNilNode(const_cast<long long *>(reinterpret_cast<const long long *>(cur2)))) {
        if (cur2->tag < tag) {
            cur2 = reinterpret_cast<const TagNode0x58 *>(cur2->link10);
        } else {
            found = cur2;
            cur2 = reinterpret_cast<const TagNode0x58 *>(cur2->link00);
        }
    }

    if (isNilNode(const_cast<long long *>(reinterpret_cast<const long long *>(found))) ||
        tag < found->tag) {
        found = head;
    }
    return static_cast<uint32_t>(found->value30);
}

/* [VA: 0x140447db0 | MOBILeditForensic.exe.c:707324 | FUN_140447db0]
 * Reconstructed: qunlocking::insertRangeIntoMsvcString
 *                (INFERRED — std::string::insert(const_iterator, InputIt, InputIt))
 * Original unit: AndroidKeystore.cpp (range 1b — dải VA, §4.2) */
char **insertRangeIntoMsvcString(MsvcStdString *str,
                                 char **outIter,
                                 const char *insertPosPtr,
                                 const char *rangeFirst,
                                 const char *rangeLast)
{
    const char *basePtr = msvcStrData(str);
    const uint64_t offset = static_cast<uint64_t>(insertPosPtr - basePtr);

    /* Ghidra 5470-5526: dựng chuỗi tạm chứa [rangeFirst, rangeLast) để an toàn khi alias. */
    MsvcStdString tmpStr;
    resetEmptySso(&tmpStr);
    if (rangeFirst != rangeLast) {
        const uint64_t rangeLen = static_cast<uint64_t>(rangeLast - rangeFirst);
        if (rangeLen > 0x7FFFFFFFFFFFFFFFULL) {
            /* WARNING: Subroutine does not return */
            FUN_1400e7ad0();
        }
        if (rangeLen > 0xF) {
            uint64_t newCap = rangeLen | 0xFULL;
            if (newCap < 0x8000000000000000ULL) {
                if (newCap < 0x16)
                    newCap = 0x16;
                const size_t allocSz = static_cast<size_t>(newCap + 1);
                if (allocSz != 0) {
                    if (allocSz > 0xFFF) {
                        if (newCap + 0x28ULL <= allocSz) {
                            /* WARNING: Subroutine does not return */
                            FUN_1400eab20();
                        }
                        void *raw = FUN_140e361a4(static_cast<size_t>(newCap + 0x28ULL));
                        if (raw == nullptr) {
                            /* WARNING: Subroutine does not return */
                            _invalid_parameter_noinfo_noreturn();
                        }
                        char *aligned = reinterpret_cast<char *>(
                            (reinterpret_cast<uintptr_t>(raw) + 0x27ULL) & ~0x1FULL);
                        *reinterpret_cast<void **>(aligned - 8) = raw;
                        tmpStr.u.heap_ptr = aligned;
                    } else {
                        tmpStr.u.heap_ptr = static_cast<char *>(FUN_140e361a4(allocSz));
                    }
                }
                tmpStr.capacity = newCap;
            } else {
                newCap = 0x7FFFFFFFFFFFFFFFULL;
                void *raw = FUN_140e361a4(static_cast<size_t>(0x8000000000000027ULL));
                if (raw == nullptr) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                char *aligned = reinterpret_cast<char *>(
                    (reinterpret_cast<uintptr_t>(raw) + 0x27ULL) & ~0x1FULL);
                *reinterpret_cast<void **>(aligned - 8) = raw;
                tmpStr.u.heap_ptr = aligned;
                tmpStr.capacity = newCap;
            }
        }
        char *tmpDst = (tmpStr.capacity > 0xF) ? tmpStr.u.heap_ptr : tmpStr.u.inline_buf;
        memmove(tmpDst, rangeFirst, static_cast<size_t>(rangeLen));
        tmpStr.size = rangeLen;
        tmpDst[rangeLen] = '\0';
    }

    const uint64_t addLen = tmpStr.size;
    const char *addSrc = msvcStrData(&tmpStr);
    const uint64_t curSize = str->size;
    if (curSize < offset) {
        /* WARNING: Subroutine does not return */
        FUN_140313790();
    }

    if (str->capacity - curSize < addLen) {
        FUN_140404e80(str, addLen, reinterpret_cast<uintptr_t>(rangeLast) & 0xFFULL,
                      offset, addSrc, addLen);
    } else {
        str->size = curSize + addLen;
        char *dstBase = (str->capacity > 0xF) ? str->u.heap_ptr : str->u.inline_buf;
        char *insAt = dstBase + offset;
        size_t prefixSplit = static_cast<size_t>(addLen);
        if (insAt < addSrc + addLen && addSrc <= dstBase + curSize) {
            prefixSplit = (addSrc < insAt) ? static_cast<size_t>(insAt - addSrc) : 0;
        }
        memmove(insAt + addLen, insAt, static_cast<size_t>((curSize - offset) + 1));
        memcpy(insAt, addSrc, prefixSplit);
        memcpy(insAt + prefixSplit, addSrc + addLen + prefixSplit,
               static_cast<size_t>(addLen) - prefixSplit);
    }

    freeAndResetSso(&tmpStr);
    char *finalBase = (str->capacity > 0xF) ? str->u.heap_ptr : str->u.inline_buf;
    *outIter = finalBase + offset;
    return outIter;
}

/* ============================================================================
 * Range 3: CAndroidDeviceKeystore, CAndroidPhysicalImageKeystore & Factory
 *          (14 markers: 0x14125c620 .. 0x14125e080, src lines 12827–14112)
 *
 * Layout bằng chứng (FUN_14125c870 @13044-13151 + dtor/methods):
 *   Base keystore reader (0x18 B — init bởi FUN_14125c580):
 *     +0x00  const void *vftable
 *     +0x08  void       *m_sourceObj   (std::shared_ptr<qsources::CSource> ptr)
 *     +0x10  void       *m_sourceCtrl  (control block)
 *   CAndroidPhysicalImageKeystore (sizeof = 0x20):
 *     +0x18  void       *m_decryptBackend (từ FUN_1403a5c80(CPhysicalImageSource*))
 *   CAndroidDeviceKeystore (sizeof = 0x40):
 *     +0x18..+0x3F       m_deviceHelper   (0x28 B — ctor FUN_14040e410, dtor FUN_14040e620)
 * ============================================================================ */

class CAndroidPhysicalImageKeystore {
public:
    const void *m_vftable;        /* +0x00 */
    void       *m_sourceObj;      /* +0x08 */
    void       *m_sourceCtrl;     /* +0x10 */
    void       *m_decryptBackend; /* +0x18 */
};

class CAndroidDeviceKeystore {
public:
    const void *m_vftable;           /* +0x00 */
    void       *m_sourceObj;         /* +0x08 */
    void       *m_sourceCtrl;        /* +0x10 */
    uint64_t    m_deviceHelper[5];   /* +0x18..+0x3F (sizeof = 0x40) */
};

/* [VA: 0x14125c620 | MOBILeditForensic.exe.c:3268322 | FUN_14125c620]
 * Reconstructed: qunlocking::CAndroidDeviceKeystore::~CAndroidDeviceKeystore
 *                (complete dtor: set vftable, hủy helper @+0x18, release ctrl @+0x10)
 * Original unit: AndroidKeystore.cpp (EVIDENCE: vftable @src:12837) */
void destroyAndroidDeviceKeystore(CAndroidDeviceKeystore *self)
{
    self->m_vftable = qunlocking_CAndroidDeviceKeystore_vftable;
    FUN_14040e620(self->m_deviceHelper);
    releaseSharedCtrl(self->m_sourceCtrl);
}

/* [VA: 0x14125c690 | MOBILeditForensic.exe.c:3268357 | FUN_14125c690]
 * Reconstructed: qunlocking::destroyBaseAndroidKeystore
 *                (INFERRED — base / CAndroidPhysicalImageKeystore non-deleting dtor:
 *                release source control block @+0x10)
 * Original unit: AndroidKeystore.cpp (range 3) */
void destroyBaseAndroidKeystore(void *self)
{
    void *ctrl = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x10);
    releaseSharedCtrl(ctrl);
}

/* [VA: 0x14125c6e0 | MOBILeditForensic.exe.c:3268390 | FUN_14125c6e0]
 * Reconstructed: qunlocking::CAndroidDeviceKeystore::scalarDeletingDtor
 *                (vft[0] — hủy m_deviceHelper + release ctrl + delete nếu flags & 1)
 * Original unit: AndroidKeystore.cpp (EVIDENCE: vftable @src:12903) */
CAndroidDeviceKeystore *scalarDeleteAndroidDeviceKeystore(CAndroidDeviceKeystore *self,
                                                          uint32_t flags)
{
    self->m_vftable = qunlocking_CAndroidDeviceKeystore_vftable;
    FUN_14040e620(self->m_deviceHelper);
    releaseSharedCtrl(self->m_sourceCtrl);
    if ((flags & 1U) != 0)
        thunk_FUN_140e3676c(self);
    return self;
}

/* [VA: 0x14125c770 | MOBILeditForensic.exe.c:3268428 | FUN_14125c770]
 * Reconstructed: qunlocking::scalarDeleteBaseAndroidKeystore
 *                (INFERRED — base keystore reader scalar deleting dtor, vft[0])
 * Original unit: AndroidKeystore.cpp (range 3) */
void *scalarDeleteBaseAndroidKeystore(void *self, uint64_t flags)
{
    void *ctrl = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x10);
    releaseSharedCtrl(ctrl);
    if ((flags & 1ULL) != 0)
        thunk_FUN_140e3676c(self);
    return self;
}

/* [VA: 0x14125c7f0 | MOBILeditForensic.exe.c:3268464 | FUN_14125c7f0]
 * Reconstructed: qunlocking::CAndroidPhysicalImageKeystore::scalarDeletingDtor
 *                (INFERRED — identical layout release @+0x10 + delete nếu flags & 1)
 * Original unit: AndroidKeystore.cpp (range 3) */
void *scalarDeletePhysicalImageKeystore(CAndroidPhysicalImageKeystore *self,
                                        uint64_t flags)
{
    releaseSharedCtrl(self->m_sourceCtrl);
    if ((flags & 1ULL) != 0)
        thunk_FUN_140e3676c(self);
    return self;
}

/* [VA: 0x14125c870 | MOBILeditForensic.exe.c:3268500 | FUN_14125c870]
 * Reconstructed: qunlocking::createAndroidKeystore
 *                (Factory: dynamic_cast CSource → CDeviceSource (0x40 B) hoặc
 *                CPhysicalImageSource (0x20 B); không khớp → qWarning line 69)
 * Original unit: AndroidKeystore.cpp (EVIDENCE: QMessageLogger line 0x45 = 69) */
uint64_t createAndroidKeystore(uint64_t *out, void *sourceRef,
                               uint64_t param3, uint64_t param4)
{
    void **srcPair = static_cast<void **>(sourceRef);
    void *rawSrc = FUN_140111d50(
        srcPair, srcPair,
        reinterpret_cast<const void *>(param3),
        reinterpret_cast<const void *>(param4));
    void *devSrc = __RTDynamicCast(
        rawSrc, 0,
        &qsources_CSource_RTTI_Type_Descriptor,
        &qsources_CDeviceSource_RTTI_Type_Descriptor, 0);

    if (devSrc == nullptr) {
        void *rawSrc2 = FUN_140111d50(
            srcPair, nullptr,
            &qsources_CSource_RTTI_Type_Descriptor,
            &qsources_CDeviceSource_RTTI_Type_Descriptor);
        void *physSrc = __RTDynamicCast(
            rawSrc2, 0,
            &qsources_CSource_RTTI_Type_Descriptor,
            &qunlocking_CPhysicalImageSource_RTTI_Type_Descriptor, 0);

        if (physSrc == nullptr) {
            /* QMessageLogger — AndroidKeystore.cpp:69 (0x45), QtMsgType 2 */
            qWarning() << "Source not supported";
            *out = 0;
        } else {
            CAndroidPhysicalImageKeystore *ks =
                static_cast<CAndroidPhysicalImageKeystore *>(FUN_140e361a4(0x20));
            if (ks != nullptr) {
                retainSharedCtrl(srcPair[1]);
                void *basePair[2] = { srcPair[0], srcPair[1] };
                retainSharedCtrl(basePair[1]);
                void *castPair[2] = { basePair[0], basePair[1] };

                FUN_14125c580(ks, basePair);
                ks->m_vftable = qunlocking_CAndroidPhysicalImageKeystore_vftable;

                void *resolved = FUN_140111d50(
                    castPair, basePair,
                    &qsources_CSource_RTTI_Type_Descriptor,
                    &qunlocking_CPhysicalImageSource_RTTI_Type_Descriptor);
                void *typedPhys = __RTDynamicCast(
                    resolved, 0,
                    &qsources_CSource_RTTI_Type_Descriptor,
                    &qunlocking_CPhysicalImageSource_RTTI_Type_Descriptor, 0);
                ks->m_decryptBackend = FUN_1403a5c80(typedPhys);
                releaseSharedCtrl(castPair[1]);
            }
            *out = reinterpret_cast<uint64_t>(ks);
        }
        FUN_140103ba0(srcPair);
    } else {
        CAndroidDeviceKeystore *ks =
            static_cast<CAndroidDeviceKeystore *>(FUN_140e361a4(0x40));
        if (ks != nullptr) {
            retainSharedCtrl(srcPair[1]);
            void *basePair[2] = { srcPair[0], srcPair[1] };
            retainSharedCtrl(basePair[1]);
            void *keepPair[2] = { basePair[0], basePair[1] };

            FUN_14125c580(ks, basePair);
            ks->m_vftable = qunlocking_CAndroidDeviceKeystore_vftable;

            retainSharedCtrl(keepPair[1]);
            void *helperPair[2] = { keepPair[0], keepPair[1] };
            FUN_14040e410(ks->m_deviceHelper, helperPair, 1);
            releaseSharedCtrl(keepPair[1]);
        }
        *out = reinterpret_cast<uint64_t>(ks);
        releaseSharedCtrl(srcPair[1]);
    }

    return reinterpret_cast<uint64_t>(out);
}

/* [VA: 0x14125cb60 | MOBILeditForensic.exe.c:3268676 | FUN_14125cb60]
 * Reconstructed: qunlocking::decryptWithKeystoreQMapParams
 *                (INFERRED — khởi tạo keystore qua vft[1] (+0x08), chuyển QMap
 *                tham số + transformation sang cây TagNode0x58, ghép UID từ
 *                packages.list và gọi vft[2] (+0x10) thực thi giải mã)
 * Original unit: AndroidKeystore.cpp (EVIDENCE: QMessageLogger line 0x66 = 102) */
uint64_t decryptWithKeystoreQMapParams(void *self,
                                       QString *uidPrefix,
                                       QString *packageName,
                                       QString *keyStoreName,
                                       QString *keyAlias,
                                       QString *transformation,
                                       int64_t *qmapParams,
                                       QByteArray *inputData,
                                       QByteArray *outputData,
                                       uint64_t extraArg)
{
    /* Ghidra 13215-13226: gọi vft[1] (+0x08) init keystore; thất bại → qWarning line 102. */
    bool (**vftInit)(void *, uint64_t) =
        *reinterpret_cast<bool (***)(void *, uint64_t)>(self);
    if (!vftInit[1](self, extraArg)) {
        /* QMessageLogger — AndroidKeystore.cpp:102 (0x66), QtMsgType 2 */
        qWarning() << "Cannot init keystore";
        return 0ULL;
    }

    /* Ghidra 13228-13246: khởi tạo cây TagNode0x58 và parse chuỗi transformation. */
    MsvcStdMapHeader tagMap;
    tagMap.head_node = newTreeHead0x58();
    tagMap.size = 0;

    MsvcStdString xformStd;
    resetEmptySso(&xformStd);
    QString_toStdString(transformation, &xformStd);
    FUN_14047f720(&tagMap, &xformStd, 1);
    freeAndResetSso(&xformStd);

    /* Ghidra 13247-13314: duyệt QMap<uint32_t, std::variant<std::string, uint32_t, uint64_t>>. */
    const int64_t mapData = *qmapParams;
    const QMapNodeBase *endNode =
        reinterpret_cast<const QMapNodeBase *>(mapData + 0x08);
    const QMapNodeBase *curNode =
        (*reinterpret_cast<const int64_t *>(mapData + 0x10) == 0)
            ? endNode
            : *reinterpret_cast<const QMapNodeBase *const *>(mapData + 0x20);

    for (; curNode != endNode; curNode = QMapNodeBase_nextNode(curNode)) {
        const char *nodeBytes = reinterpret_cast<const char *>(curNode);
        const uint32_t tag = *reinterpret_cast<const uint32_t *>(nodeBytes + 0x18);
        const void *valPayload = nodeBytes + 0x20;
        const uint8_t which = *reinterpret_cast<const uint8_t *>(nodeBytes + 0x40);

        int8_t activeKind = -1;
        MsvcStdString varStr;
        resetEmptySso(&varStr);
        uint32_t varU32 = 0;
        uint64_t varU64 = 0;

        if (which != 0xFFU) {
            if (which == 0U) {
                FUN_140293c50(&varStr, valPayload);
                activeKind = 0;
            } else if (which == 1U) {
                varU32 = *reinterpret_cast<const uint32_t *>(valPayload);
                activeKind = 1;
            } else {
                varU64 = *reinterpret_cast<const uint64_t *>(valPayload);
                activeKind = 2;
            }
        }

        const uint32_t tagType = tag & 0xF0000000U;
        if (tagType == 0x50000000U || tagType == 0x60000000U || tagType == 0xA0000000U) {
            if (activeKind != 2) {
                /* WARNING: Subroutine does not return */
                FUN_1401ea010();
            }
            FUN_14047f570(&tagMap, tag, varU64);
        } else if (tagType == 0x70000000U ||
                   (tagType < 0x60000000U && (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0))) {
            if (activeKind != 1) {
                /* WARNING: Subroutine does not return */
                FUN_1401ea010();
            }
            FUN_14047f420(&tagMap, tag, varU32);
        } else if (((tagType + 0x80000000U) & 0xEFFFFFFFU) == 0) {
            if (activeKind != 0) {
                /* WARNING: Subroutine does not return */
                FUN_1401ea010();
            }
            FUN_14047f340(&tagMap, tag, &varStr);
        }

        if (activeKind == 0)
            freeAndResetSso(&varStr);
    }

    /* Ghidra 13315-13347: tra UID gói ứng dụng, nối với uidPrefix, rồi gọi vft[2] (+0x10). */
    void *srcObj = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x08);
    void *srcCtrl = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x10);
    retainSharedCtrl(srcCtrl);
    void *srcPairCopy[2] = { srcObj, srcCtrl };

    uint64_t pkgUidQStr[1] = {};
    resolvePackageUidFromDevice(reinterpret_cast<QString *>(pkgUidQStr),
                                srcPairCopy, packageName,
                                reinterpret_cast<uint64_t>(keyStoreName));

    uint64_t prefixQStr[1] = {};
    const bool hasCustomPrefix = !FUN_140bc9120(uidPrefix);
    if (hasCustomPrefix) {
        QString_copyConstruct(prefixQStr, uidPrefix);
    } else {
        QString_fromAscii_helper(prefixQStr, &PTR_143021428, 0);
    }

    uint64_t combinedUidQStr[2] = {};
    FUN_140104000(reinterpret_cast<QString *>(combinedUidQStr),
                  reinterpret_cast<QString *>(prefixQStr),
                  reinterpret_cast<QString *>(pkgUidQStr));

    QString_destruct(prefixQStr);
    QString_destruct(pkgUidQStr);

    typedef uint8_t (*DecryptSlot2Fn)(void *, QString *, QString *, QString *,
                                      QString *, MsvcStdMapHeader *,
                                      QByteArray *, QByteArray *, uint64_t);
    DecryptSlot2Fn *vft = *reinterpret_cast<DecryptSlot2Fn **>(self);
    const uint8_t ok = vft[2](self,
                              reinterpret_cast<QString *>(combinedUidQStr),
                              keyStoreName, keyAlias, transformation,
                              &tagMap, inputData, outputData, extraArg);

    QString_destruct(combinedUidQStr);
    FUN_1403e9060(&tagMap, &tagMap,
                  static_cast<TagNode0x58 *>(tagMap.head_node)->parent08);
    thunk_FUN_140e3676c(tagMap.head_node);
    return static_cast<uint64_t>(ok);
}

/* [VA: 0x14125d000 | MOBILeditForensic.exe.c:3268854 | FUN_14125d000]
 * Reconstructed: qunlocking::CAndroidDeviceKeystore::requestDeviceKeystoreDecryptJson
 *                (INFERRED — đóng gói JSON {"sourcePackageUID","keyStore","keyAlias",
 *                "transformation","aad","iv","data"} và gửi lệnh 0xA000007 tới agent trên thiết bị)
 * Original unit: AndroidKeystore.cpp (range 3) */
uint64_t requestDeviceKeystoreDecryptJson(CAndroidDeviceKeystore *self,
                                          QString *sourcePackageUid,
                                          QString *keyStore,
                                          QString *keyAlias,
                                          QString *transformation,
                                          MsvcStdMapHeader *tagMap,
                                          QByteArray *inputData,
                                          QByteArray *outputData)
{
    void *rawSrc = FUN_140111d50(&self->m_sourceObj, sourcePackageUid, keyStore, keyAlias);
    char *deviceSource = static_cast<char *>(__RTDynamicCast(
        rawSrc, 0,
        &qsources_CSource_RTTI_Type_Descriptor,
        &qsources_CDeviceSource_RTTI_Type_Descriptor, 0));

    uint64_t jsonObj[3] = {};
    QJsonObject_defaultConstruct(jsonObj);

    auto insertStringField = [&](const char *fieldName, int fieldLen, const QString *valStr) {
        uint64_t jVal[3] = {};
        uint64_t kStr[1] = {};
        QJsonValue_fromQString(jVal, valStr);
        QString_fromAscii_helper(kStr, fieldName, fieldLen);
        QJsonObject_insert(jsonObj,
                           reinterpret_cast<const QString *>(kStr),
                           reinterpret_cast<const QJsonValue *>(jVal));
        QString_destruct(kStr);
        QJsonValue_destruct(jVal);
    };

    insertStringField("sourcePackageUID", 0x10, sourcePackageUid);
    insertStringField("keyStore", 8, keyStore);
    insertStringField("keyAlias", 8, keyAlias);
    insertStringField("transformation", 0x0E, transformation);

    /* Ghidra 13418-13435: tag 0x900003E8 (KM_TAG_ASSOCIATED_DATA) → "aad". */
    {
        MsvcStdString aadStd;
        resetEmptySso(&aadStd);
        FUN_14047ed10(tagMap, &aadStd, 0x900003E8U, &PTR_143021428);
        uint64_t aadQStr[1] = {};
        QString_fromStdString(aadQStr, &aadStd);
        insertStringField("aad", 3, reinterpret_cast<const QString *>(aadQStr));
        QString_destruct(aadQStr);
        freeAndResetSso(&aadStd);
    }

    /* Ghidra 13436-13457: tag 0x900003E9 (KM_TAG_NONCE) → Base64 → "iv". */
    {
        MsvcStdString ivStd;
        resetEmptySso(&ivStd);
        FUN_14047ed10(tagMap, &ivStd, KM_TAG_NONCE, &PTR_143021428);
        uint64_t ivRawBa[1] = {};
        uint64_t ivB64Ba[1] = {};
        uint64_t ivQStr[1] = {};
        QByteArray_fromStdString(reinterpret_cast<QByteArray *>(ivRawBa), &ivStd);
        QByteArray_toBase64(reinterpret_cast<const QByteArray *>(ivRawBa),
                            reinterpret_cast<QByteArray *>(ivB64Ba));
        QString_fromLocal8Bit(ivQStr, reinterpret_cast<const QByteArray *>(ivB64Ba));
        insertStringField("iv", 2, reinterpret_cast<const QString *>(ivQStr));
        QString_destruct(ivQStr);
        QByteArray_destruct(ivB64Ba);
        QByteArray_destruct(ivRawBa);
        freeAndResetSso(&ivStd);
    }

    /* Ghidra 13458-13466: inputData → Base64 → "data". */
    {
        uint64_t dataB64Ba[1] = {};
        uint64_t dataQStr[1] = {};
        QByteArray_toBase64(inputData, reinterpret_cast<QByteArray *>(dataB64Ba));
        QString_fromLocal8Bit(dataQStr, reinterpret_cast<const QByteArray *>(dataB64Ba));
        insertStringField("data", 4, reinterpret_cast<const QString *>(dataQStr));
        QString_destruct(dataQStr);
        QByteArray_destruct(dataB64Ba);
    }

    /* Ghidra 13467-13472: serialize JSON document → request buffer. */
    uint64_t jsonDoc[2] = {};
    uint64_t jsonBytes[1] = {};
    QJsonDocument_fromObject(jsonDoc, jsonObj);
    QJsonDocument_toJson(jsonDoc, reinterpret_cast<QByteArray *>(jsonBytes));
    QJsonDocument_destruct(jsonDoc);

    const int jsonLen = QByteArray_size(reinterpret_cast<const QByteArray *>(jsonBytes));
    const char *jsonPtr = QByteArray_data(reinterpret_cast<QByteArray *>(jsonBytes));
    struct ReqBuffer {
        uint64_t meta[2];
        int64_t  beginPtr;
        int64_t  endPtr;
    } reqBuf = {};
    FUN_140305580(&reqBuf, jsonPtr, static_cast<long long>(jsonLen));

    /* Ghidra 13473-13505: lấy session từ driver handle tại deviceSource + 0x48. */
    void *drvConn = *reinterpret_cast<void **>(deviceSource + 0x48);
    void *activeConn = drvConn;
    if (drvConn == nullptr) {
        void *tmpHandle[2] = {};
        void **hSlot = FUN_140344f90(tmpHandle);
        activeConn = FUN_140111c70(hSlot);
        releaseIntrusiveAt10(tmpHandle[0]);
    } else {
        retainIntrusiveAt10(drvConn);
    }

    void *sessionPair[2] = {};
    FUN_140344b60(activeConn, sessionPair);
    releaseIntrusiveAt10(drvConn);

    /* Ghidra 13506-13553: CByteArrayOutputStream nhận kết quả lệnh 0xA000007. */
    struct ByteArrayOutStream {
        const void *base[3];
        uint64_t    baSlot;
    } outStream = {};
    FUN_140301020(&outStream);
    outStream.base[0] = qdrvman_CByteArrayOutputStream_vftable;
    QByteArray_defaultConstruct(&outStream.baSlot);

    void *drvConn2 = *reinterpret_cast<void **>(deviceSource + 0x48);
    if (drvConn2 == nullptr) {
        void *tmpHandle2[2] = {};
        void **hSlot2 = FUN_140344f90(tmpHandle2);
        FUN_140111c70(hSlot2);
        releaseIntrusiveAt10(tmpHandle2[0]);
    } else {
        retainIntrusiveAt10(drvConn2);
    }

    retainSharedCtrl(sessionPair[1]);
    void *callSession[2] = { sessionPair[0], sessionPair[1] };
    FUN_1403462e0(callSession, 0xA000007U, 0, &reqBuf,
                  reqBuf.endPtr - reqBuf.beginPtr, &outStream);
    releaseIntrusiveAt10(drvConn2);

    QByteArray_clear(outputData);
    uint64_t copyBa[1] = {};
    QByteArray_copyConstruct(copyBa, &outStream.baSlot);
    QByteArray_append(outputData, reinterpret_cast<const QByteArray *>(copyBa));
    QByteArray_destruct(copyBa);

    QByteArray_destruct(&outStream.baSlot);
    FUN_140301040(&outStream);
    releaseSharedCtrl(sessionPair[1]);
    FUN_140301430(&reqBuf);
    QByteArray_destruct(jsonBytes);
    QJsonObject_destruct(jsonObj);
    return 1ULL;
}

/* [VA: 0x14125d750 | MOBILeditForensic.exe.c:3269081 | FUN_14125d750]
 * Reconstructed: qunlocking::CAndroidDeviceKeystore::decryptEntry
 *                (INFERRED — vft[2] (+0x10): thử helper nội bộ @+0x18 trước;
 *                nếu thất bại và trạng thái thiết bị FUN_140cadb90 thuộc {1, 5}
 *                thì fallback sang requestDeviceKeystoreDecryptJson)
 * Original unit: AndroidKeystore.cpp (range 3) */
uint64_t deviceKeystoreDecryptEntry(CAndroidDeviceKeystore *self,
                                    QString *sourcePackageUid,
                                    QString *keyStore,
                                    QString *keyAlias,
                                    QString *transformation,
                                    MsvcStdMapHeader *tagMap,
                                    QByteArray *inputData,
                                    QByteArray *outputData,
                                    int64_t extraArg)
{
    if (FUN_14040f3f0(self->m_deviceHelper, sourcePackageUid, keyStore, keyAlias,
                      transformation, tagMap, inputData, outputData, extraArg)) {
        return 1ULL;
    }

    retainSharedCtrl(self->m_sourceCtrl);
    void *srcPairCopy[2] = { self->m_sourceObj, self->m_sourceCtrl };
    const int status = FUN_140cadb90(srcPairCopy, sourcePackageUid, keyStore, keyAlias);
    if (((static_cast<uint32_t>(status) - 1U) & 0xFFFFFFFBU) == 0U) {
        return requestDeviceKeystoreDecryptJson(
            self, sourcePackageUid, keyStore, keyAlias,
            transformation, tagMap, inputData, outputData);
    }
    return 0ULL;
}

/* [VA: 0x14125d850 | MOBILeditForensic.exe.c:3269126 | FUN_14125d850]
 * Reconstructed: qunlocking::CAndroidPhysicalImageKeystore::decryptEntry
 *                (INFERRED — vft[2] (+0x10): chỉ chấp nhận keyStore == "AndroidKeyStore",
 *                chuyển sang std::string và gọi backend FUN_1403ec270)
 * Original unit: AndroidKeystore.cpp (range 3) */
uint64_t physicalImageKeystoreDecryptEntry(CAndroidPhysicalImageKeystore *self,
                                           QString *sourcePackageUid,
                                           QString *keyStore,
                                           QString *keyAlias,
                                           uint64_t /*transformationUnused*/,
                                           MsvcStdMapHeader *tagMap,
                                           QByteArray *inputData,
                                           QByteArray *outputData)
{
    if (self->m_decryptBackend == nullptr)
        return 0ULL;
    if (!QString_equalsLiteral(keyStore, "AndroidKeyStore"))
        return 0ULL;

    MsvcStdString outStd;
    MsvcStdString inStd;
    MsvcStdString aliasStd;
    MsvcStdString uidStd;
    resetEmptySso(&outStd);
    resetEmptySso(&inStd);
    resetEmptySso(&aliasStd);
    resetEmptySso(&uidStd);

    QByteArray_toStdString(inputData, &inStd);
    QString_toStdString(keyAlias, &aliasStd);
    QString_toStdString(sourcePackageUid, &uidStd);

    const bool ok = FUN_1403ec270(self->m_decryptBackend,
                                  &uidStd, &aliasStd, tagMap,
                                  &inStd, &outStd);

    freeAndResetSso(&uidStd);
    freeAndResetSso(&aliasStd);
    freeAndResetSso(&inStd);

    uint64_t tmpBa[1] = {};
    QByteArray_fromStdString(reinterpret_cast<QByteArray *>(tmpBa), &outStd);
    QByteArray_assign(outputData, reinterpret_cast<const QByteArray *>(tmpBa));
    QByteArray_destruct(tmpBa);
    freeAndResetSso(&outStd);

    return ok ? 1ULL : 0ULL;
}

/* [VA: 0x14125dab0 | MOBILeditForensic.exe.c:3269230 | FUN_14125dab0]
 * Reconstructed: qunlocking::resolvePackageUidFromDevice
 *                (INFERRED — liệt kê `/data/system`, đọc tệp `packages.list`,
 *                tìm dòng bắt đầu bằng packageName và trích cột UID thứ 2;
 *                không thấy → ném ngoại lệ "package UID couldn't be retrieved. (%1)")
 * Original unit: AndroidKeystore.cpp (range 3) */
QString *resolvePackageUidFromDevice(QString *outUid,
                                     void **sourcePair,
                                     QString *packageName,
                                     uint64_t extra)
{
    void *entryListData = shared_null_exref;
    void *srcObj = FUN_140111d50(sourcePair, sourcePair, packageName,
                                 reinterpret_cast<const void *>(extra));

    uint64_t sysDirStr[1] = {};
    QString_fromAscii_helper(sysDirStr, "/data/system", 0x0C);
    uint64_t sysPathObj[1] = {};
    QListData *pathList = FUN_140596ab0(sysPathObj, reinterpret_cast<const QString *>(sysDirStr));

    int listErr = 0;
    struct TaskResultPair {
        void *taskObj;
        void *taskCtrl;
    } listTask = {};
    void **listCall = FUN_140bbbdf0(srcObj, &listTask, &listErr, pathList, 0, &entryListData, 0);
    {
        void *inner = *listCall;
        void (**vft)(void *) = *reinterpret_cast<void (***)(void *)>(inner);
        vft[21](inner); /* vft +0xA8: wait/execute */
    }
    releaseSharedCtrl(listTask.taskCtrl);
    thunk_FUN_14010aaa0(sysPathObj);
    QString_destruct(sysDirStr);

    /* Ghidra 13791-13800: QList detach-before-iterate nếu refcount > 1. */
    if (*reinterpret_cast<uint32_t *>(entryListData) > 1U)
        FUN_14015c320(&entryListData, *reinterpret_cast<uint32_t *>(
                                          static_cast<char *>(entryListData) + 4));
    void **it = QListData_begin(&entryListData);
    if (*reinterpret_cast<uint32_t *>(entryListData) > 1U)
        FUN_14015c320(&entryListData, *reinterpret_cast<uint32_t *>(
                                          static_cast<char *>(entryListData) + 4));
    void **itEnd = QListData_end(&entryListData);

    for (; it != itEnd; ++it) {
        void *fsEntry = *it;
        void *statSrc = FUN_140111d50(sourcePair, nullptr, nullptr, nullptr);

        /* Ghidra 13815-13825: lấy tên entry + giải phóng struct stat tạm. */
        struct EntryStatHolder {
            uint64_t  nameQStr;
            uint64_t  dt1;
            uint64_t  dt2;
            uint64_t  dt3[2];
            uint64_t  extraBa[2];
            void     *treeMap[4];
        } statBuf = {};
        QString *entryName = FUN_140bbb500(statSrc, &statBuf, fsEntry, 1);
        const bool isPackagesList = QString_equalsLiteral(entryName, "packages.list");

        void *treeRoot = *reinterpret_cast<void **>(
            static_cast<char *>(statBuf.treeMap[0]) + 0x08);
        FUN_14014ff90(statBuf.treeMap, statBuf.treeMap, treeRoot);
        thunk_FUN_140e3676c(statBuf.treeMap[0]);
        QByteArray_destruct(statBuf.extraBa);
        QDateTime_destruct(statBuf.dt3);
        QDateTime_destruct(&statBuf.dt2);
        QDateTime_destruct(&statBuf.dt1);
        QString_destruct(&statBuf.nameQStr);

        if (!isPackagesList)
            continue;

        /* Ghidra 13827-13852: đọc nội dung packages.list qua CByteArrayOutputStream. */
        struct ByteOutStream {
            const void *base[3];
            uint64_t    ba[2];
        } fileStream = {};
        FUN_140301020(&fileStream);
        fileStream.base[0] = qdrvman_CByteArrayOutputStream_vftable;
        QByteArray_defaultConstruct(fileStream.ba);

        void *readSrc = FUN_140111d50(sourcePair, nullptr, nullptr, nullptr);
        TaskResultPair readTask = {};
        void **readCall = FUN_140bbca10(readSrc, &readTask, fsEntry, &fileStream);
        {
            void *inner = *readCall;
            void (**vft)(void *) = *reinterpret_cast<void (***)(void *)>(inner);
            vft[21](inner); /* vft +0xA8 */
        }
        releaseSharedCtrl(readTask.taskCtrl);

        uint64_t contentBaCopy[1] = {};
        uint64_t contentQStr[1] = {};
        QByteArray_copyConstruct(contentBaCopy, fileStream.ba);
        QString_fromByteArray(contentQStr, reinterpret_cast<const QByteArray *>(contentBaCopy));
        QByteArray_destruct(contentBaCopy);

        uint64_t lineQStr[1] = {};
        QString_defaultConstruct(lineQStr);
        uint64_t textStream[2] = {};
        QTextStream_fromQString(textStream, reinterpret_cast<QString *>(contentQStr), 3);

        while (!QTextStream_atEnd(textStream)) {
            uint64_t tmpLine[1] = {};
            QTextStream_readLine(textStream, reinterpret_cast<QString *>(tmpLine));
            QString_assign(lineQStr, reinterpret_cast<const QString *>(tmpLine));
            QString_destruct(tmpLine);

            if (QString_startsWith(reinterpret_cast<const QString *>(lineQStr),
                                   packageName, 1)) {
                uint64_t spaceSep[1] = {};
                QString_fromAscii_helper(spaceSep, " ", 1);
                void *tokensData = nullptr;
                QListData *tokensList = QString_split(
                    reinterpret_cast<const QString *>(lineQStr),
                    &tokensData,
                    reinterpret_cast<const QString *>(spaceSep), 0, 1);
                QString *uidToken = reinterpret_cast<QString *>(QListData_at(tokensList, 1));
                QString_copyConstruct(outUid, uidToken);

                /* Ghidra 13873-13887: giải phóng QStringList tokensData. */
                int *tokRef = static_cast<int *>(tokensData);
                bool disposeTokens = false;
                if (*tokRef == 0) {
                    disposeTokens = true;
                } else if (*tokRef != -1) {
                    int oldRef = *tokRef;
                    *tokRef = oldRef - 1;
                    disposeTokens = (oldRef == 1);
                }
                if (disposeTokens) {
                    const int beginIdx = *reinterpret_cast<int *>(
                        static_cast<char *>(tokensData) + 0x08);
                    const int endIdx = *reinterpret_cast<int *>(
                        static_cast<char *>(tokensData) + 0x0C);
                    char *elemEnd = static_cast<char *>(tokensData) + (endIdx + 2) * 8;
                    char *elemBeg = static_cast<char *>(tokensData) + (beginIdx + 2) * 8;
                    while (elemEnd != elemBeg) {
                        elemEnd -= 8;
                        QString_destruct(elemEnd);
                    }
                    QListData_dispose(tokensData);
                }

                QString_destruct(spaceSep);
                QTextStream_destruct(textStream);
                QString_destruct(lineQStr);
                QString_destruct(contentQStr);
                QByteArray_destruct(fileStream.ba);
                FUN_140301040(&fileStream);

                int *listRef = static_cast<int *>(entryListData);
                bool disposeEntries = false;
                if (*listRef == 0) {
                    disposeEntries = true;
                } else if (*listRef != -1) {
                    int oldRef = *listRef;
                    *listRef = oldRef - 1;
                    disposeEntries = (oldRef == 1);
                }
                if (disposeEntries)
                    FUN_14015be10(&entryListData, entryListData);

                releaseSharedCtrl(sourcePair[1]);
                return outUid;
            }
        }

        QTextStream_destruct(textStream);
        QString_destruct(lineQStr);
        QString_destruct(contentQStr);
        QByteArray_destruct(fileStream.ba);
        FUN_140301040(&fileStream);
    }

    /* Ghidra 13803-13810: không tìm thấy UID → ném ngoại lệ std::string. */
    uint64_t fmtQStr[1] = {};
    QString_fromCString(fmtQStr, "package UID couldn't be retrieved. (%1)");
    uint8_t fillScratch = 0;
    uint8_t *fillPtr = FUN_140150b10(&fillScratch, 0x20);
    uint16_t fillQChar = QChar_fromLatin1(static_cast<char>(*fillPtr));
    uint64_t formattedQStr[1] = {};
    QString *argRes = QString_arg(reinterpret_cast<const QString *>(fmtQStr),
                                  formattedQStr, packageName, 0, fillQChar);
    uint64_t exceptionStdStr[5] = {};
    FUN_14010a2a0(exceptionStdStr, argRes);
    /* WARNING: Subroutine does not return */
    _CxxThrowException(exceptionStdStr, reinterpret_cast<const ThrowInfo *>(&DAT_1434a1fe0));
    return outUid;
}

/* [VA: 0x14125e060 | MOBILeditForensic.exe.c:3269444 | FUN_14125e060]
 * Reconstructed: qunlocking::CAndroidDeviceKeystore::forwardInitToHelper
 *                (INFERRED — vft[1] (+0x08) của CAndroidDeviceKeystore: ủy quyền cho +0x18)
 * Original unit: AndroidKeystore.cpp (range 3) */
void deviceKeystoreForwardToHelper(CAndroidDeviceKeystore *self, int64_t arg)
{
    FUN_1404101f0(self->m_deviceHelper, arg);
}

/* [VA: 0x14125e070 | MOBILeditForensic.exe.c:3269453 | FUN_14125e070]
 * Reconstructed: qunlocking::CAndroidPhysicalImageKeystore::initAlwaysTrue
 *                (INFERRED — vft[1] (+0x08) của CAndroidPhysicalImageKeystore: luôn trả true)
 * Original unit: AndroidKeystore.cpp (range 3) */
uint8_t physicalImageKeystoreInitAlwaysTrue(void)
{
    return 1U;
}

/* [VA: 0x14125e080 | MOBILeditForensic.exe.c:3269461 | FUN_14125e080]
 * Reconstructed: qunlocking::registerKeystoreResourceFiles
 *                (INFERRED — kiểm tra QDir tồn tại + nạp tệp tài nguyên vào
 *                resource registry dưới tiền tố `L"Resources/"`)
 * Original unit: AndroidKeystore.cpp (range 3) */
uint64_t registerKeystoreResourceFiles(QDir *resourceDir, const char *const *fileNames)
{
    if (!QDir_exists(resourceDir))
        return 0ULL;

    const char *const *it = fileNames;
    const char *const *itEnd = fileNames + 1;
    while (it != itEnd) {
        const char *relPath = *it;
        int relLen = -1;
        if (relPath != nullptr) {
            size_t n = 0;
            while (relPath[n] != '\0')
                ++n;
            relLen = static_cast<int>(n);
        }

        uint64_t relQStr[1] = {};
        uint64_t fullPathQStr[1] = {};
        QString_fromAscii_helper(relQStr, relPath, relLen);
        QDir_filePath(resourceDir,
                      reinterpret_cast<QString *>(fullPathQStr),
                      reinterpret_cast<const QString *>(relQStr));
        QString_destruct(relQStr);

        if (!QDir_existsEntry(resourceDir, reinterpret_cast<const QString *>(fullPathQStr))) {
            QString_destruct(fullPathQStr);
            return 0ULL;
        }

        uint64_t fileInfo[1] = {};
        uint64_t baseNameQStr[1] = {};
        QFileInfo_fromQString(fileInfo, reinterpret_cast<const QString *>(fullPathQStr));
        QFileInfo_fileName(fileInfo, reinterpret_cast<QString *>(baseNameQStr));
        QFileInfo_destruct(fileInfo);

        void *registry = FUN_141262000();

        /* Ghidra 14019-14060: prepend L"Resources/" (10 wchar_t) vào fileName wstring. */
        MsvcStdWString tmpBaseW = {};
        QString_toStdWString(reinterpret_cast<const QString *>(baseNameQStr), &tmpBaseW);

        static const wchar_t kResPrefix[] = L"Resources/";
        constexpr uint64_t kPrefixLen = 10;
        MsvcStdWString *prefixedPtr = &tmpBaseW;
        if (tmpBaseW.capacity - tmpBaseW.size < kPrefixLen) {
            prefixedPtr = static_cast<MsvcStdWString *>(
                FUN_140150050(&tmpBaseW, kPrefixLen, 0, 0, kResPrefix, kPrefixLen));
        } else {
            const uint64_t oldLen = tmpBaseW.size;
            tmpBaseW.size = oldLen + kPrefixLen;
            wchar_t *wbuf = (tmpBaseW.capacity > 7) ? tmpBaseW.u.heap_ptr : tmpBaseW.u.inline_buf;
            memmove(wbuf + kPrefixLen, wbuf, static_cast<size_t>((oldLen + 1) * sizeof(wchar_t)));
            memcpy(wbuf, kResPrefix, kPrefixLen * sizeof(wchar_t));
        }

        MsvcStdWString resKeyW = *prefixedPtr;
        prefixedPtr->size = 0;
        prefixedPtr->capacity = 7;
        prefixedPtr->u.inline_buf[0] = L'\0';

        MsvcStdWString fullPathW = {};
        QString_toStdWString(reinterpret_cast<const QString *>(fullPathQStr), &fullPathW);
        FUN_141261f00(registry, &fullPathW, &resKeyW);

        freeAndResetWString(&fullPathW);
        freeAndResetWString(&resKeyW);
        freeAndResetWString(&tmpBaseW);

        QString_destruct(baseNameQStr);
        QString_destruct(fullPathQStr);
        ++it;
    }

    return 1ULL;
}

} // namespace qunlocking
