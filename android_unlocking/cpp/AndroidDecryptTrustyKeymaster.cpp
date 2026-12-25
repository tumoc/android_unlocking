/*
 * AndroidDecryptTrustyKeymaster.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDecryptTrustyKeymaster.cpp
 * Nguồn tái tạo: ../src/06_tee_optee_trusty_rpmb_avb.c — 163/256 hàm VA + 3 FID helpers
 *   (markers 72–234, source L4770–13745; FID helpers tại L5111, L8824, L9474).
 *   Markers 1–4 → AndroidDecryptTrustlet.cpp; 5–65 → AndroidDecryptFuchsiaTee.cpp;
 *   66–71 → AndroidDecryptAvb.cpp; 235–256 + REA banner → AndroidDecryptOpTeeRpmb.cpp.
 * Subsystem: Google Trusty / Keymaster authorization-set multimap, cipher-mode
 *   string parser, hex codec, STL stringbuf/stringstream/RB-tree machinery,
 *   và Trusty Keymaster blob parser / key derivation (Part 2).
 * Style: xem STYLE_GUIDE.md.
 */

#include "../include/android_unlocking_structs.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ---- ext khai báo (Part 1 — hàm/biến ngoài tập carved: MSVC CRT/STL) ---- */
void     _invalid_parameter_noinfo_noreturn(void);              /* ext: MSVC noreturn assert */
void    *FUN_140e361a4(size_t size);                            /* ext: operator new thunk */
void     thunk_FUN_140e3676c(void *block);                      /* ext: operator delete thunk */
void     FUN_1400e35b0(void);                                   /* ext: MSVC vector length_error (noreturn) */
void     FUN_1400eab20(void);                                   /* ext: MSVC bad_array_new_length (noreturn) */
void     FUN_1400f32c0(void *vec, uint64_t size);               /* ext: std::vector<uint8_t>::_Buy_raw */
void    *FUN_1400ff800(void *outStr, const void *data, size_t len); /* ext: MsvcStdString assign(data, len) */
void     FUN_14010ca90(void);                                   /* ext: MSVC map/set length_error (noreturn) */
void     FUN_140293c50(void *dstStr, const void *srcStr);       /* ext: MsvcStdString copy-ctor */
void     FUN_140305c00(void *str, uint64_t count, uint64_t tag, char ch); /* ext: MsvcStdString::_Reallocate_grow_by push_back */
void     FUN_14030dcb0(void *dstWstr, const char *first, const void *last, int64_t len); /* ext: MsvcStdWString range-construct from char* */
void     FUN_14030de90(void *vec, void *pos, const void *val);  /* ext: std::vector<MsvcStdString>::_Emplace_reallocate */
void     FUN_14030e560(void *str, int64_t newCap);              /* ext: MsvcStdString::reserve */
void     FUN_140313790(void);                                   /* ext: std::_Xout_of_range string pos (noreturn) */
void    *FUN_1403137b0(void *str, const void *cstr, size_t len);/* ext: MsvcStdString::append(cstr, len) */
void     FUN_140313f90(void *sbuf);                             /* ext: std::basic_stringbuf dtor */
void     FUN_14036d7c0(void *outStr, uint64_t count, char ch);  /* ext: MsvcStdString ctor(count, ch) */
void     FUN_1403d2fd0(void *str, uint64_t count, char ch);     /* ext: MsvcStdString::append(count, ch) */
void     FUN_1403ea910(int64_t entryAddr);                      /* ext: KmParamValue (0x30 B) dtor */
void    *FUN_1404170c0(void *is, int64_t *str, uint32_t delim); /* ext: std::getline(istream, string, delim) */
int64_t *FUN_140437e10(int64_t *iterNodePtr);                   /* ext: _Tree_unchecked_const_iterator::operator++ */
int64_t *FUN_14043d070(int64_t *tree, int64_t *loc, int64_t *newNode); /* ext: _Tree::_Insert_node (0x58-byte KmParamNode) */
void     FUN_140e3681c(int32_t *initEpoch);                     /* ext: _Init_thread_header */
void     FUN_1418c4fe0(void);                                   /* ext: atexit dtor for static hex-digit map */
void     _Init_thread_footer(int32_t *initEpoch);               /* ext: MSVC magic-static thread footer */

extern uint64_t   DAT_143526600;     /* ext: __security_cookie */
extern uint8_t    DAT_141ced398;     /* ext: basic_stringstream vbtable (istream subobject) */
extern uint8_t    DAT_141ced3a0;     /* ext: basic_stringstream vbtable (ostream subobject) */
extern const char DAT_141cf5320[4];  /* ext: "AES" (3-byte cipher token) */
extern const char DAT_141cf5338[4];  /* ext: "RSA" (3-byte cipher token) */
extern const char DAT_141cf533c[4];  /* ext: "ECB" (3-byte block-mode token) */
extern const char DAT_141cf5340[4];  /* ext: "CBC" (3-byte block-mode token) */
extern const char DAT_141cf5344[4];  /* ext: "CTR" (3-byte block-mode token) */
extern const char DAT_141cf5348[4];  /* ext: "GCM" (3-byte block-mode token) */
extern MsvcStdString DAT_1434e8b60;  /* ext: static empty MsvcStdString sentinel */
extern void     **ThreadLocalStoragePointer; /* ext: MSVC TLS array */
extern uint32_t   _tls_index;        /* ext: MSVC TLS slot index */
extern int64_t   *DAT_143665ff8;     /* ext: static std::map<char, uint8_t> head node (hex lut) */
extern int64_t    DAT_143666000;     /* ext: static std::map<char, uint8_t> size */
extern int32_t    DAT_143666008;     /* ext: static hex lut _Init_thread_epoch */

namespace std {
void _Xbad_alloc(void);
void _Xout_of_range(const char *what);
} // namespace std

/* Opaque/minimal MSVC STL iostream helpers matching Ghidra call surface */
struct MsvcBasicIos {
    uint8_t opaque[0x68];
};

struct MsvcBasicStreambuf {
    const void *vftable;       /* +0x00 */
    uint8_t     basePad[0x60]; /* +0x08..+0x67 */
    char       *seekhigh;      /* +0x68 */
    uint32_t    mystate;       /* +0x70 */
    uint32_t    pad74;         /* +0x74 */
};

struct MsvcBasicIostream {
    uint8_t opaque[0x98];
};

extern const void *const kMsvcBasicStringbufVftable[];    /* std::basic_stringbuf<char>::vftable */
extern const void *const kMsvcBasicStringstreamVftable[]; /* std::basic_stringstream<char>::vftable */

MsvcBasicStreambuf *msvcIosRdbuf(MsvcBasicIos *ios);
void     msvcIosSetstate(MsvcBasicIos *ios, uint32_t state, bool reraise);
void     msvcIosConstruct(MsvcBasicIos *ios);
void     msvcIosDestruct(MsvcBasicIos *ios);
bool     msvcIstreamIpfx(void *is, bool noskip);
void     msvcStreambufConstruct(MsvcBasicStreambuf *sb);
uint32_t msvcStreambufSgetc(MsvcBasicStreambuf *sb);
uint32_t msvcStreambufSbumpc(MsvcBasicStreambuf *sb);
uint32_t msvcStreambufSnextc(MsvcBasicStreambuf *sb);
void     msvcStreambufSetg(MsvcBasicStreambuf *sb, char *first, char *next, char *last);
void     msvcStreambufSetp(MsvcBasicStreambuf *sb, char *first, char *next, char *last);
void     msvcStreambufSetp2(MsvcBasicStreambuf *sb, char *first, char *last);
char    *msvcStreambufPptr(MsvcBasicStreambuf *sb);
char    *msvcStreambufEpptr(MsvcBasicStreambuf *sb);
char    *msvcStreambufEgptr(MsvcBasicStreambuf *sb);
char    *msvcStreambufEback(MsvcBasicStreambuf *sb);
void     msvcIostreamConstruct(void *ios, MsvcBasicStreambuf *sb);
void     msvcIostreamDestruct(void *ios);

/* ---- ext khai báo (Part 2 — SQLite3 / OpenSSL / Qt5 / Trusty helpers) ---- */
/*
 * AndroidDecryptTrustyKeymaster.cpp — Part 2 external declarations
 * Covers markers #154..#234 (VA 0x140482040 .. 0x140489dc0, src/06 lines 8456–13745)
 * + 2 FID helpers (MOBILeditForensic.exe.c:752079, :752754) + 17 QMessageLogger sites.
 *
 * Subsystems in Part 2:
 *   1. String/ByteVector helpers (#154..#160 + FID 752079 vsnprintf)
 *   2. SQLite3 in-memory database wrapper & variant value map (#161..#195 + FID 752754)
 *   3. std::format / OpenSSL crypto wrappers (AES-GCM/CBC, SP800-108 HMAC-SHA512/SHA256,
 *      PBKDF2-HMAC-SHA1/SHA512, scrypt, SHA-512) with Expected<std::string> (#196..#219)
 *   4. CTrustyKeymaster core: auth-encrypted key blob ("pKMblob\x00"/"pKMblob\x01")
 *      deserialization, HKDF-SHA256 ("AES-256-GCM-HKDF-SHA-256, version 1") &
 *      legacy SHA256+AES-ECB derivation, hidden AuthorizationSet builder (APP_ID,
 *      APP_DATA, ROT), AES-GCM / OCB unwrap, and RSA PKCS#8 private key extraction
 *      (#220..#234).
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ---- MSVC CRT / STL / Heap external helpers ---- */
extern "C" {
uint64_t *FUN_1400fd2d0(void); /* ext: __local_stdio_printf_options() */
}

void  FUN_1400e7ad0(void);                     /* ext: std::_Xlength_error (string) */
void  FUN_1404571c0(void);                     /* ext: span/view range guard (noreturn) */
void  FUN_140e33af0(void *first, void *last);  /* ext: std::reverse bytes (big-endian u32) */

namespace std {
[[noreturn]] void _Xbad_function_call(void);
} // namespace std

/* ---- MsvcStdString & container external helpers ---- */
void  FUN_1400f48a0(void *str);                /* ext: MsvcStdString::_Tidy_deallocate */
void *FUN_14030e920(void *dstStr, const void *srcStr);
void  FUN_14030e3d0(void *str, uint64_t count, uint64_t noise, uint64_t count2, char ch);
void *FUN_140305a70(void *str, uint64_t addLen, uint64_t noise, const void *src, uint64_t srcLen);

/* ---- Tree / Variant / Format external helpers ---- */
void  FUN_14043b670(void *variantObj);         /* ext: SqlValueVariant::reset / destroy active */
void  FUN_140436c80(void *nodePayload);        /* ext: destroy pair<const std::string, SqlValueVariant> */
void  FUN_140436dd0(int64_t sharedPairPtr);    /* ext: shared_ptr dtor helper */
uint32_t FUN_140439ee0(void *tree, const void *keyA, const void *keyB); /* ext: key comparator (<) */
void  FUN_1404219c0(void *treeA, void *treeB, void *rootNode);          /* ext: _Tree_val::_Erase_tree */
void  FUN_1403e9060(void *treeA, void *treeB, void *rootNode);          /* ext: _Tree_val::_Erase_tree (0x58 node) */
void  FUN_1403eb0c0(int64_t variantPayloadPtr);/* ext: OwnedVariant60 dtor */
void  FUN_1404290e0(void *fmtOut, void *fmtCtx);                        /* ext: std::_Format_handler */
void  FUN_14043c350(int64_t fmtIterBufPtr);                             /* ext: _Fmt_iterator_buffer flush/dtor */

/* ---- Part 1 & OpTeeRpmb cross-called helpers (declared at global or qunlocking scope) ----
 * Note: Part 1 defines FUN_14047f110, FUN_1404813d0, FUN_140481480, FUN_1404814b0, FUN_140481650;
 * AndroidDecryptOpTeeRpmb.cpp defines FUN_14048a250 and FUN_14048a480 (tail of TrustyKeymaster
 * carved across the slice boundary at 0x14048a240). Guarded prototypes inside namespace qunlocking
 * are provided in PART2_BODY if not already visible from Part 1. */

/* ---- Crypto & Keymaster external helpers (outside Module 06) ---- */
uint64_t FUN_1405db0c0(int cipherMode, const void *ciphertext, const void *ciphertextLen,
                       const void *key, const void *keyLen, void *outBuf, const void *outLen,
                       int64_t ivPtr, uint64_t ivLen, int64_t tagOrAadPtr, int64_t tagOrAadLen,
                       int64_t extra1, int64_t extra2); /* ext: AES-GCM(0) / AES-OCB(1) auth decrypt */
uint64_t FUN_1405db950(int mode, const void *inData, uint64_t inLen,
                       const void *keyData, int64_t keyLen, void *outBuf, const void *outLen,
                       int64_t ivPtr, int64_t flags);   /* ext: AES-ECB encrypt/derive block */
QByteArray *FUN_1405e09b0(QByteArray *out, const void *evpMd, const QByteArray *ikm,
                          const QByteArray *salt, const QByteArray *info, int outLen); /* ext: HKDF */
uint8_t FUN_1405e0fd0(const void *rsaN, const void *rsaE, const void *rsaD); /* ext: validate RSA key */

/* ---- SQLite3 C API declarations ---- */
typedef struct sqlite3 sqlite3;
typedef struct sqlite3_stmt sqlite3_stmt;

extern "C" {
int         sqlite3_open(const char *filename, sqlite3 **ppDb);
int         sqlite3_close(sqlite3 *db);
void       *sqlite3_malloc(int n);
void        sqlite3_free(void *p);
int         sqlite3_deserialize(sqlite3 *db, const char *zSchema, unsigned char *pData,
                                int64_t szDb, int64_t szBuf, unsigned mFlags);
const char *sqlite3_errmsg(sqlite3 *db);
int         sqlite3_prepare_v2(sqlite3 *db, const char *zSql, int nByte,
                               sqlite3_stmt **ppStmt, const char **pzTail);
int         sqlite3_column_count(sqlite3_stmt *pStmt);
int         sqlite3_step(sqlite3_stmt *pStmt);
int         sqlite3_finalize(sqlite3_stmt *pStmt);
const char *sqlite3_column_name(sqlite3_stmt *pStmt, int N);
int         sqlite3_column_type(sqlite3_stmt *pStmt, int iCol);
int64_t     sqlite3_column_int64(sqlite3_stmt *pStmt, int iCol);
double      sqlite3_column_double(sqlite3_stmt *pStmt, int iCol);
const unsigned char *sqlite3_column_text(sqlite3_stmt *pStmt, int iCol);
int         sqlite3_column_bytes(sqlite3_stmt *pStmt, int iCol);
const void *sqlite3_column_blob(sqlite3_stmt *pStmt, int iCol);
}

/* ---- OpenSSL 1.1 C API declarations ---- */
extern "C" {
int          OPENSSL_init_crypto(uint64_t opts, const void *settings);
void        *EVP_CIPHER_CTX_new(void);
void         EVP_CIPHER_CTX_free(void *ctx);
const void  *EVP_aes_128_gcm(void);
const void  *EVP_aes_192_gcm(void);
const void  *EVP_aes_256_gcm(void);
const void  *EVP_aes_128_cbc(void);
const void  *EVP_aes_192_cbc(void);
const void  *EVP_aes_256_cbc(void);
int          EVP_DecryptInit_ex(void *ctx, const void *cipher, void *impl,
                                const unsigned char *key, const unsigned char *iv);
int          EVP_CIPHER_CTX_set_padding(void *ctx, int pad);
int          EVP_CIPHER_CTX_ctrl(void *ctx, int type, int arg, void *ptr);
int          EVP_DecryptUpdate(void *ctx, unsigned char *out, int *outl,
                               const unsigned char *in, int inl);
int          EVP_DecryptFinal_ex(void *ctx, unsigned char *outm, int *outl);

void        *HMAC_CTX_new(void);
void         HMAC_CTX_free(void *ctx);
int          HMAC_Init_ex(void *ctx, const void *key, int len, const void *md, void *impl);
int          HMAC_Update(void *ctx, const unsigned char *data, size_t len);
int          HMAC_Final(void *ctx, unsigned char *md, unsigned int *len);
unsigned char *HMAC(const void *evp_md, const void *key, int key_len,
                    const unsigned char *d, size_t n, unsigned char *md, unsigned int *md_len);

const void  *EVP_sha256(void);
const void  *EVP_sha512(void);
unsigned char *SHA512(const unsigned char *d, size_t n, unsigned char *md);

int          PKCS5_PBKDF2_HMAC_SHA1(const char *pass, int passlen,
                                    const unsigned char *salt, int saltlen,
                                    int iter, int keylen, unsigned char *out);
int          PKCS5_PBKDF2_HMAC(const char *pass, int passlen,
                               const unsigned char *salt, int saltlen,
                               int iter, const void *digest, int keylen, unsigned char *out);

void        *EVP_PKEY_CTX_new_id(int id, void *e);
void         EVP_PKEY_CTX_free(void *ctx);
int          EVP_PKEY_derive_init(void *ctx);
int          EVP_PKEY_CTX_ctrl(void *ctx, int keytype, int optype, int cmd, int p1, void *p2);
int          EVP_PKEY_CTX_ctrl_uint64(void *ctx, int keytype, int optype, int cmd, uint64_t value);
int          EVP_PKEY_derive(void *ctx, unsigned char *key, size_t *keylen);

void        *d2i_PrivateKey(int type, void **a, const unsigned char **pp, long length);
void         EVP_PKEY_free(void *pkey);
void        *EVP_PKEY_get0_RSA(void *pkey);
const void  *RSA_get0_n(const void *r);
const void  *RSA_get0_e(const void *r);
const void  *RSA_get0_d(const void *r);
int          BN_num_bits(const void *a);
int          BN_bn2bin(const void *a, unsigned char *to);
unsigned long ERR_peek_last_error(void);
char        *ERR_error_string(unsigned long e, char *buf);
}

/* Qt5 stand-ins (QDataStream / QCryptographicHash / qWarning / qCritical / qInfo) provided by qt_ghidra_compat.h */

/* ---- Global data constants referenced in Part 2 ---- */
extern const char     DAT_141ce7294; /* "main" schema literal for sqlite3_deserialize */
extern const uint32_t DAT_1404838f0[]; /* std::visit jumptable RVA table for SqlValueVariant */
extern const void    *const kFmtIteratorBufferVftable; /* std::_Fmt_iterator_buffer<>::vftable */

namespace qunlocking {

/* ============================================================================
 * Layout Part 1 (INFERRED từ offset Ghidra markers #72..#153):
 *
 * KmParamValue (0x30 B) — Keymaster authorization parameter value:
 *   +0x00 uint32_t tag      (top nibble = keymaster_tag_type_t:
 *                            0x10/0x20/0x30/0x40 = ENUM/ENUM_REP/UINT/UINT_REP 32-bit,
 *                            0x50/0x60/0xA0 = ULONG/DATE/ULONG_REP 64-bit,
 *                            0x70 = BOOL, 0x80/0x90 = BIGNUM/BYTES -> blob)
 *   +0x08 uint64_t integer  (32-bit uint/enum, 64-bit ulong/date, or bool byte)
 *   +0x10 MsvcStdString blob (0x20 B SSO string for KM_BYTES / KM_BIGNUM)
 *
 * KmParamPair (0x38 B) — std::pair<const uint32_t, KmParamValue>:
 *   +0x00 uint32_t keyTag
 *   +0x08 KmParamValue val  (val.tag@+0x08, val.integer@+0x10, val.blob@+0x18)
 *
 * KmParamNode (0x58 B) — MSVC std::multimap<uint32_t, KmParamValue> RB-tree node:
 *   +0x00 KmParamNode *left
 *   +0x08 KmParamNode *parent
 *   +0x10 KmParamNode *right
 *   +0x18 uint8_t color     (0 = Red, 1 = Black)
 *   +0x19 uint8_t isNil     (1 on head sentinel)
 *   +0x20 uint32_t keyTag   (plVar[4] in 8-byte units)
 *   +0x28 uint32_t valTag   (plVar[5] in 8-byte units)
 *   +0x30 uint64_t integer  (plVar[6])
 *   +0x38 MsvcStdString blob (plVar[7..10], 0x20 B)
 *
 * MsvcStdWString (0x20 B) — MSVC std::wstring SSO layout (capacity in wchar16,
 *   SSO threshold = 7 code units):
 *   +0x00 union { wchar16 inline_buf[8]; wchar16 *heap_ptr; } u
 *   +0x10 uint64_t size
 *   +0x18 uint64_t capacity (7 when inline SSO)
 *
 * CharByteNode (0x20 B) — MSVC std::map<char, uint8_t> RB-tree node:
 *   +0x00 CharByteNode *left
 *   +0x08 CharByteNode *parent
 *   +0x10 CharByteNode *right
 *   +0x18 uint8_t color
 *   +0x19 uint8_t isNil
 *   +0x1A char key
 *   +0x1B uint8_t value
 * ============================================================================ */

struct KmParamValue {
    uint32_t      tag;       /* +0x00 */
    uint32_t      pad04;     /* +0x04 */
    uint64_t      integer;   /* +0x08 */
    MsvcStdString blob;      /* +0x10..+0x2F */
};                           /* sizeof = 0x30 */

struct KmParamPair {
    uint32_t     keyTag;     /* +0x00 */
    uint32_t     pad04;      /* +0x04 */
    KmParamValue value;      /* +0x08..+0x37 */
};                           /* sizeof = 0x38 */

struct KmParamNode {
    KmParamNode  *left;      /* +0x00 */
    KmParamNode  *parent;    /* +0x08 */
    KmParamNode  *right;     /* +0x10 */
    uint8_t       color;     /* +0x18 */
    uint8_t       isNil;     /* +0x19 */
    uint8_t       pad1A[6];  /* +0x1A..+0x1F */
    uint32_t      keyTag;    /* +0x20 */
    uint32_t      pad24;     /* +0x24 */
    uint32_t      valTag;    /* +0x28 */
    uint32_t      pad2C;     /* +0x2C */
    uint64_t      integer;   /* +0x30 */
    MsvcStdString blob;      /* +0x38..+0x57 */
};                           /* sizeof = 0x58 */

struct MsvcStdWString {
    union {
        wchar16  inline_buf[8];
        wchar16 *heap_ptr;
    } u;                     /* +0x00 */
    uint64_t size;           /* +0x10 */
    uint64_t capacity;       /* +0x18 (7 when inline SSO) */
};                           /* sizeof = 0x20 */

struct CharBytePair {
    char    key;             /* +0x00 */
    uint8_t value;           /* +0x01 */
};                           /* sizeof = 0x02 */

struct CharByteNode {
    CharByteNode *left;      /* +0x00 */
    CharByteNode *parent;    /* +0x08 */
    CharByteNode *right;     /* +0x10 */
    uint8_t       color;     /* +0x18 */
    uint8_t       isNil;     /* +0x19 */
    char          key;       /* +0x1A */
    uint8_t       value;     /* +0x1B */
    uint8_t       pad1C[4];  /* +0x1C..+0x1F */
};                           /* sizeof = 0x20 */

struct TreeInsertLoc {
    void    *parent;         /* +0x00 */
    uint64_t placeLeft;      /* +0x08 (low 32-bit: 1 = left child, 0 = right child) */
};

struct CharTreeFindResult {
    CharByteNode *parentOrMatch; /* +0x00 */
    uint64_t      placeLeft;     /* +0x08 */
    uint64_t      duplicateFlag; /* +0x10 (low byte != 0 => key already present) */
};

namespace {

inline void initEmptyMsvcString(MsvcStdString *s)
{
    memset(s, 0, sizeof(*s));
    s->capacity = 0xF;
    s->u.inline_buf[0] = '\0';
}

inline char *msvcStringData(MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

inline const char *msvcStringDataConst(const MsvcStdString *s)
{
    return (s->capacity > 0xF) ? s->u.heap_ptr : s->u.inline_buf;
}

inline void moveMsvcStringRaw(MsvcStdString *dst, MsvcStdString *src)
{
    memset(dst, 0, sizeof(*dst));
    *dst = *src;
    src->size = 0;
    src->capacity = 0xF;
    src->u.inline_buf[0] = '\0';
}

inline void freeAlignedHeapBlock(void *ptr, uint64_t totalBytes)
{
    void *raw = ptr;
    if (0xFFF < totalBytes) {
        raw = *reinterpret_cast<void **>(reinterpret_cast<char *>(ptr) - 8);
        const uint64_t gap = static_cast<uint64_t>(
            reinterpret_cast<uintptr_t>(ptr) - 8 - reinterpret_cast<uintptr_t>(raw));
        if (0x1F < gap) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
    }
    thunk_FUN_140e3676c(raw);
}

inline void freeMsvcStringHeap(MsvcStdString *s)
{
    if (0xF < s->capacity) {
        freeAlignedHeapBlock(s->u.heap_ptr, s->capacity + 1);
    }
}

inline void *allocAlignedHeapBlock(uint64_t byteSize)
{
    if (byteSize < 0x1000) {
        return FUN_140e361a4(static_cast<size_t>(byteSize));
    }
    if (byteSize + 0x27 <= byteSize) {
        // WARNING: Subroutine does not return
        FUN_1400eab20();
    }
    uintptr_t raw = reinterpret_cast<uintptr_t>(
        FUN_140e361a4(static_cast<size_t>(byteSize + 0x27)));
    if (raw == 0) {
        // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
    }
    uintptr_t aligned = (raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1FULL);
    *reinterpret_cast<uintptr_t *>(aligned - 8) = raw;
    return reinterpret_cast<void *>(aligned);
}

inline MsvcBasicIos *istreamIosBase(void *streamPtr)
{
    uint8_t *base = reinterpret_cast<uint8_t *>(streamPtr);
    int32_t vbOffset = *reinterpret_cast<int32_t *>(*reinterpret_cast<int64_t *>(base) + 4);
    return reinterpret_cast<MsvcBasicIos *>(base + vbOffset);
}

} // namespace

/* ---- Forward declarations within Part 1 (called before VA definition) ---- */
const MsvcStdString *FUN_14047f110(const MsvcStdMapHeader *map, uint32_t tag);
void FUN_140480230(void *tree, void *unused, CharByteNode *root);
CharTreeFindResult *FUN_1404802e0(MsvcStdMapHeader *map, CharTreeFindResult *out,
                                  CharByteNode *hint, const char *kvPair);
CharByteNode *FUN_140480f40(MsvcStdMapHeader *map, const TreeInsertLoc *loc,
                            CharByteNode *newNode);
uint64_t FUN_1404818e0(const MsvcStdString *haystack, const MsvcStdString *needle,
                       uint64_t startPos);

/* ============================================================================
 * [VA: 0x14047d0d0 | MOBILeditForensic.exe.c:747935 | FUN_14047d0d0]
 * Reconstructed: qunlocking::constructKmParamPairCopy
 *   (INFERRED — std::pair<const uint32_t, KmParamValue> ctor(key, value))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
KmParamPair *FUN_14047d0d0(KmParamPair *out, const uint32_t *key, const KmParamValue *val)
{
    out->keyTag = *key;
    out->value.tag = val->tag;
    out->value.integer = val->integer;
    FUN_140293c50(&out->value.blob, &val->blob);
    return out;
}

/* ============================================================================
 * [VA: 0x14047d160 | MOBILeditForensic.exe.c:747947 | FUN_14047d160]
 * Reconstructed: qunlocking::allocKmParamNodeCopy
 *   (INFERRED — _Tree_temp_node<KmParamNode> copy-construct from KmParamPair)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void **FUN_14047d160(void **tempGuard, void *allocRef, KmParamNode *head, const KmParamPair *src)
{
    tempGuard[0] = allocRef;
    tempGuard[1] = nullptr;
    KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    tempGuard[1] = node;
    node->keyTag = src->keyTag;
    node->valTag = src->value.tag;
    node->integer = src->value.integer;
    FUN_140293c50(&node->blob, &src->value.blob);
    KmParamNode *initNode = static_cast<KmParamNode *>(tempGuard[1]);
    initNode->left = head;
    initNode->parent = head;
    initNode->right = head;
    initNode->color = 0;
    initNode->isNil = 0;
    return tempGuard;
}

/* ============================================================================
 * [VA: 0x14047d1f0 | MOBILeditForensic.exe.c:747971 | FUN_14047d1f0]
 * Reconstructed: qunlocking::allocKmParamNodeMove
 *   (INFERRED — _Tree_temp_node<KmParamNode> move-construct from KmParamPair)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void **FUN_14047d1f0(void **tempGuard, void *allocRef, KmParamNode *head, KmParamPair *src)
{
    tempGuard[0] = allocRef;
    tempGuard[1] = nullptr;
    KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    tempGuard[1] = node;
    node->keyTag = src->keyTag;
    node->valTag = src->value.tag;
    node->integer = src->value.integer;
    moveMsvcStringRaw(&node->blob, &src->value.blob);
    KmParamNode *initNode = static_cast<KmParamNode *>(tempGuard[1]);
    initNode->left = head;
    initNode->parent = head;
    initNode->right = head;
    initNode->color = 0;
    initNode->isNil = 0;
    return tempGuard;
}

/* ============================================================================
 * [VA: 0x14047d2b0 | MOBILeditForensic.exe.c:748008 | FUN_14047d2b0]
 * Reconstructed: qunlocking::constructByteVectorFromRangeA
 *   (INFERRED — std::vector<uint8_t> range constructor [first, last))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdVectorBytes *FUN_14047d2b0(MsvcStdVectorBytes *vec, const void *first, intptr_t last)
{
    vec->begin = nullptr;
    vec->end = nullptr;
    vec->cap_end = nullptr;
    const uint64_t byteLen = static_cast<uint64_t>(last - reinterpret_cast<intptr_t>(first));
    if (byteLen != 0) {
        FUN_1400f32c0(vec, byteLen);
        uint8_t *dst = vec->begin;
        memmove(dst, first, static_cast<size_t>(byteLen));
        vec->end = dst + byteLen;
    }
    return vec;
}

/* ============================================================================
 * [VA: 0x14047d320 | MOBILeditForensic.exe.c:748029 | FUN_14047d320]
 * Reconstructed: qunlocking::constructWStringFromCharRange
 *   (INFERRED — std::wstring range constructor [first, last) from char*)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdWString *FUN_14047d320(MsvcStdWString *out, const char *first, const char *last)
{
    memset(out, 0, sizeof(*out));
    if (first == last) {
        out->capacity = 7;
        out->u.inline_buf[0] = 0;
        return out;
    }
    FUN_14030dcb0(out, first, last, static_cast<int64_t>(last - first));
    return out;
}

/* ============================================================================
 * [VA: 0x14047d370 | MOBILeditForensic.exe.c:748062 | FUN_14047d370]
 * Reconstructed: qunlocking::constructByteVectorFromRangeB
 *   (INFERRED — std::vector<uint8_t> range constructor duplicate instantiation)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdVectorBytes *FUN_14047d370(MsvcStdVectorBytes *vec, const void *first, intptr_t last)
{
    vec->begin = nullptr;
    vec->end = nullptr;
    vec->cap_end = nullptr;
    const uint64_t byteLen = static_cast<uint64_t>(last - reinterpret_cast<intptr_t>(first));
    if (byteLen != 0) {
        FUN_1400f32c0(vec, byteLen);
        uint8_t *dst = vec->begin;
        memmove(dst, first, static_cast<size_t>(byteLen));
        vec->end = dst + byteLen;
    }
    return vec;
}

/* ============================================================================
 * [VA: 0x14047d410 | MOBILeditForensic.exe.c:748083 | FUN_14047d410]
 * Reconstructed: qunlocking::buyAndCopyByteVectorRangeA
 *   (INFERRED — std::vector<uint8_t>::_Range_construct_or_tidy helper)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047d410(MsvcStdVectorBytes *vec, uint64_t capacity,
                   const void *const *firstPtr, const intptr_t *lastPtr)
{
    if (capacity != 0) {
        FUN_1400f32c0(vec, capacity);
        uint8_t *dst = vec->begin;
        const size_t copyLen = static_cast<size_t>(
            *lastPtr - reinterpret_cast<intptr_t>(*firstPtr));
        memmove(dst, *firstPtr, copyLen);
        vec->end = dst + copyLen;
    }
}

/* ============================================================================
 * [VA: 0x14047d470 | MOBILeditForensic.exe.c:748101 | FUN_14047d470]
 * Reconstructed: qunlocking::buyAndCopyByteVectorRangeB
 *   (INFERRED — std::vector<uint8_t>::_Range_construct_or_tidy duplicate)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047d470(MsvcStdVectorBytes *vec, uint64_t capacity,
                   const void *const *firstPtr, const intptr_t *lastPtr)
{
    if (capacity != 0) {
        FUN_1400f32c0(vec, capacity);
        uint8_t *dst = vec->begin;
        const size_t copyLen = static_cast<size_t>(
            *lastPtr - reinterpret_cast<intptr_t>(*firstPtr));
        memmove(dst, *firstPtr, copyLen);
        vec->end = dst + copyLen;
    }
}

/* ============================================================================
 * [VA: 0x14047d4d0 | MOBILeditForensic.exe.c:748119 | FUN_14047d4d0]
 * Reconstructed: qunlocking::uninitCopyBytesA
 *   (INFERRED — std::_Uninitialized_copy trivial memmove specialization)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
intptr_t FUN_14047d4d0(const void *first, intptr_t last, void *dst)
{
    const size_t len = static_cast<size_t>(last - reinterpret_cast<intptr_t>(first));
    memmove(dst, first, len);
    return static_cast<intptr_t>(len) + reinterpret_cast<intptr_t>(dst);
}

/* ============================================================================
 * [VA: 0x14047d500 | MOBILeditForensic.exe.c:748128 | FUN_14047d500]
 * Reconstructed: qunlocking::uninitCopyBytesB
 *   (INFERRED — std::_Uninitialized_copy trivial memmove specialization)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
intptr_t FUN_14047d500(const void *first, intptr_t last, void *dst)
{
    const size_t len = static_cast<size_t>(last - reinterpret_cast<intptr_t>(first));
    memmove(dst, first, len);
    return static_cast<intptr_t>(len) + reinterpret_cast<intptr_t>(dst);
}

/* ============================================================================
 * [VA: 0x14047d560 | MOBILeditForensic.exe.c:748137 | FUN_14047d560]
 * Reconstructed: qunlocking::multimapEmplaceCopyPairWithBool
 *   (INFERRED — std::multimap<uint32_t, KmParamValue>::_Emplace copy -> pair<iter,bool>)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void *FUN_14047d560(MsvcStdMapHeader *map, void *outIterBool, const KmParamPair *src)
{
    KmParamNode *head = static_cast<KmParamNode *>(map->head_node);
    uint32_t placeLeft = 0;
    KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    node->keyTag = src->keyTag;
    node->valTag = src->value.tag;
    node->integer = src->value.integer;
    FUN_140293c50(&node->blob, &src->value.blob);
    node->left = head;
    node->parent = head;
    node->right = head;
    node->color = 0;
    node->isNil = 0;

    KmParamNode *parent = head->parent;
    if (parent->isNil == 0) {
        KmParamNode *cur = parent;
        do {
            parent = cur;
            cur = (node->keyTag < parent->keyTag) ? parent->left : parent->right;
        } while (cur->isNil == 0);
        placeLeft = static_cast<uint32_t>(node->keyTag < parent->keyTag);
    }

    if (map->size != 0x2e8ba2e8ba2e8baULL) {
        TreeInsertLoc loc = { parent, placeLeft };
        int64_t *inserted = FUN_14043d070(reinterpret_cast<int64_t *>(map),
                                          reinterpret_cast<int64_t *>(&loc),
                                          reinterpret_cast<int64_t *>(node));
        *reinterpret_cast<int64_t **>(outIterBool) = inserted;
        *(reinterpret_cast<uint8_t *>(outIterBool) + 8) = 1;
        return outIterBool;
    }
    // WARNING: Subroutine does not return
    FUN_14010ca90();
}

/* ============================================================================
 * [VA: 0x14047d670 | MOBILeditForensic.exe.c:748193 | FUN_14047d670]
 * Reconstructed: qunlocking::multimapEmplaceMovePairWithBool
 *   (INFERRED — std::multimap<uint32_t, KmParamValue>::_Emplace move -> pair<iter,bool>)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void *FUN_14047d670(MsvcStdMapHeader *map, void *outIterBool, KmParamPair *src)
{
    KmParamNode *head = static_cast<KmParamNode *>(map->head_node);
    uint32_t placeLeft = 0;
    KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    node->keyTag = src->keyTag;
    node->valTag = src->value.tag;
    node->integer = src->value.integer;
    moveMsvcStringRaw(&node->blob, &src->value.blob);
    node->left = head;
    node->parent = head;
    node->right = head;
    node->color = 0;
    node->isNil = 0;

    KmParamNode *parent = head->parent;
    if (parent->isNil == 0) {
        KmParamNode *cur = parent;
        do {
            parent = cur;
            cur = (node->keyTag < parent->keyTag) ? parent->left : parent->right;
        } while (cur->isNil == 0);
        placeLeft = static_cast<uint32_t>(node->keyTag < parent->keyTag);
    }

    if (map->size != 0x2e8ba2e8ba2e8baULL) {
        TreeInsertLoc loc = { parent, placeLeft };
        int64_t *inserted = FUN_14043d070(reinterpret_cast<int64_t *>(map),
                                          reinterpret_cast<int64_t *>(&loc),
                                          reinterpret_cast<int64_t *>(node));
        *reinterpret_cast<int64_t **>(outIterBool) = inserted;
        *(reinterpret_cast<uint8_t *>(outIterBool) + 8) = 1;
        return outIterBool;
    }
    // WARNING: Subroutine does not return
    FUN_14010ca90();
}

/* ============================================================================
 * [VA: 0x14047d800 | MOBILeditForensic.exe.c:748261 | FUN_14047d800]
 * Reconstructed: qunlocking::uninitCopyBytesC
 *   (INFERRED — std::_Uninitialized_copy trivial memmove specialization)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
intptr_t FUN_14047d800(const void *first, intptr_t last, void *dst)
{
    const size_t len = static_cast<size_t>(last - reinterpret_cast<intptr_t>(first));
    memmove(dst, first, len);
    return static_cast<intptr_t>(len) + reinterpret_cast<intptr_t>(dst);
}

/* ============================================================================
 * [VA: 0x14047d830 | MOBILeditForensic.exe.c:748270 | FUN_14047d830]
 * Reconstructed: qunlocking::uninitCopyBytesD
 *   (INFERRED — std::_Uninitialized_copy trivial memmove specialization)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
intptr_t FUN_14047d830(const void *first, intptr_t last, void *dst)
{
    const size_t len = static_cast<size_t>(last - reinterpret_cast<intptr_t>(first));
    memmove(dst, first, len);
    return static_cast<intptr_t>(len) + reinterpret_cast<intptr_t>(dst);
}

/* ============================================================================
 * [VA: 0x14047d960 | MOBILeditForensic.exe.c:748279 | FUN_14047d960]
 * Reconstructed: qunlocking::copyConstructKmParamPair
 *   (INFERRED — std::pair<const uint32_t, KmParamValue> copy constructor)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
KmParamPair *FUN_14047d960(KmParamPair *dst, const KmParamPair *src)
{
    dst->keyTag = src->keyTag;
    dst->value.tag = src->value.tag;
    dst->value.integer = src->value.integer;
    FUN_140293c50(&dst->value.blob, &src->value.blob);
    return dst;
}

/* ============================================================================
 * [FID Helper | MOBILeditForensic.exe.c:748291 | thunk_FUN_1404170c0]
 * Reconstructed: thunk_FUN_1404170c0 — std::getline<char>(basic_istream&, string&, char)
 *   (FID Helper block tại L5111 — giữ nguyên KHÔNG gắn marker VA).
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void *thunk_FUN_1404170c0(void *is, MsvcStdString *outStr, uint32_t delim)
{
    uint32_t state = 0;
    bool changed = false;

    MsvcBasicStreambuf *sb = msvcIosRdbuf(istreamIosBase(is));
    if (sb != nullptr) {
        typedef void (*LockFn)(MsvcBasicStreambuf *);
        const LockFn lockFn = reinterpret_cast<const LockFn *>(sb->vftable)[1]; /* +0x08 _Lock */
        lockFn(sb);
    }

    if (msvcIstreamIpfx(is, true)) {
        outStr->size = 0;
        msvcStringData(outStr)[0] = '\0';

        sb = msvcIosRdbuf(istreamIosBase(is));
        uint32_t meta = msvcStreambufSgetc(sb);
        while (meta != 0xFFFFFFFFU) {
            if (meta == (delim & 0xFFU)) {
                changed = true;
                sb = msvcIosRdbuf(istreamIosBase(is));
                msvcStreambufSbumpc(sb);
                state = 0;
                goto doneRead;
            }
            const uint64_t curLen = outStr->size;
            if (0x7FFFFFFFFFFFFFFEULL < curLen) {
                state = 2; /* failbit */
                goto doneRead;
            }
            if (curLen < outStr->capacity) {
                outStr->size = curLen + 1;
                char *buf = msvcStringData(outStr);
                buf[curLen] = static_cast<char>(meta);
                buf[curLen + 1] = '\0';
            } else {
                FUN_140305c00(outStr, 1, reinterpret_cast<uintptr_t>(is) & 0xFFULL,
                              static_cast<char>(meta));
            }
            changed = true;
            sb = msvcIosRdbuf(istreamIosBase(is));
            meta = msvcStreambufSnextc(sb);
        }
        state = 1; /* eofbit */
doneRead:
        if (changed) {
            goto applyState;
        }
    }
    state |= 2; /* failbit */

applyState:
    msvcIosSetstate(istreamIosBase(is), state, false);
    sb = msvcIosRdbuf(istreamIosBase(is));
    if (sb != nullptr) {
        typedef void (*UnlockFn)(MsvcBasicStreambuf *);
        const UnlockFn unlockFn = reinterpret_cast<const UnlockFn *>(sb->vftable)[2]; /* +0x10 _Unlock */
        unlockFn(sb);
    }
    return is;
}

/* ============================================================================
 * [VA: 0x14047da50 | MOBILeditForensic.exe.c:748365 | FUN_14047da50]
 * Reconstructed: qunlocking::multimapInsertMovePair
 *   (INFERRED — std::multimap<uint32_t, KmParamValue>::insert(pair&&) -> iterator)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
KmParamNode **FUN_14047da50(MsvcStdMapHeader *map, KmParamNode **outIter, KmParamPair *src)
{
    KmParamNode *head = static_cast<KmParamNode *>(map->head_node);
    uint32_t placeLeft = 0;
    KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    node->keyTag = src->keyTag;
    node->valTag = src->value.tag;
    node->integer = src->value.integer;
    moveMsvcStringRaw(&node->blob, &src->value.blob);
    node->left = head;
    node->parent = head;
    node->right = head;
    node->color = 0;
    node->isNil = 0;

    KmParamNode *parent = head->parent;
    if (parent->isNil == 0) {
        KmParamNode *cur = parent;
        do {
            parent = cur;
            cur = (node->keyTag < parent->keyTag) ? parent->left : parent->right;
        } while (cur->isNil == 0);
        placeLeft = static_cast<uint32_t>(node->keyTag < parent->keyTag);
    }

    if (map->size != 0x2e8ba2e8ba2e8baULL) {
        TreeInsertLoc loc = { parent, placeLeft };
        KmParamNode *inserted = reinterpret_cast<KmParamNode *>(
            FUN_14043d070(reinterpret_cast<int64_t *>(map),
                          reinterpret_cast<int64_t *>(&loc),
                          reinterpret_cast<int64_t *>(node)));
        *outIter = inserted;
        return outIter;
    }
    // WARNING: Subroutine does not return
    FUN_14010ca90();
}

/* ============================================================================
 * [VA: 0x14047db90 | MOBILeditForensic.exe.c:748432 | FUN_14047db90]
 * Reconstructed: qunlocking::multimapInsertCopyPair
 *   (INFERRED — std::multimap<uint32_t, KmParamValue>::insert(const pair&) -> iterator)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
KmParamNode **FUN_14047db90(MsvcStdMapHeader *map, KmParamNode **outIter, const KmParamPair *src)
{
    KmParamNode *head = static_cast<KmParamNode *>(map->head_node);
    uint32_t placeLeft = 0;
    KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    node->keyTag = src->keyTag;
    node->valTag = src->value.tag;
    node->integer = src->value.integer;
    FUN_140293c50(&node->blob, &src->value.blob);
    node->left = head;
    node->parent = head;
    node->right = head;
    node->color = 0;
    node->isNil = 0;

    KmParamNode *parent = head->parent;
    if (parent->isNil == 0) {
        KmParamNode *cur = parent;
        do {
            parent = cur;
            cur = (node->keyTag < parent->keyTag) ? parent->left : parent->right;
        } while (cur->isNil == 0);
        placeLeft = static_cast<uint32_t>(node->keyTag < parent->keyTag);
    }

    if (map->size != 0x2e8ba2e8ba2e8baULL) {
        TreeInsertLoc loc = { parent, placeLeft };
        KmParamNode *inserted = reinterpret_cast<KmParamNode *>(
            FUN_14043d070(reinterpret_cast<int64_t *>(map),
                          reinterpret_cast<int64_t *>(&loc),
                          reinterpret_cast<int64_t *>(node)));
        *outIter = inserted;
        return outIter;
    }
    // WARNING: Subroutine does not return
    FUN_14010ca90();
}

/* ============================================================================
 * [VA: 0x14047dcf0 | MOBILeditForensic.exe.c:748487 | FUN_14047dcf0]
 * Reconstructed: qunlocking::constructStringbufFromString
 *   (INFERRED — std::basic_stringbuf<char>::basic_stringbuf(const string&, ios_base::openmode))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcBasicStreambuf *FUN_14047dcf0(MsvcBasicStreambuf *sb, const MsvcStdString *str, uint32_t mode)
{
    msvcStreambufConstruct(sb);
    sb->vftable = kMsvcBasicStringbufVftable;

    uint32_t state = (~mode & 1U) << 2;         /* _Noread (4) if !(mode & in) */
    uint32_t tmp = state | 2U;                  /* _Constant (2) if !(mode & out) */
    if ((mode & 2U) != 0) {
        tmp = state;
    }
    state = tmp | 8U;                           /* _Append (8) if (mode & app) */
    if ((mode & 8U) == 0) {
        state = tmp;
    }
    tmp = state | 0x10U;                        /* _Atend (0x10) if (mode & ate) */
    if ((mode & 4U) == 0) {
        tmp = state;
    }

    const uint64_t len = str->size;
    const char *srcData = msvcStringDataConst(str);
    if (0x7FFFFFFFULL < len) {
        // WARNING: Subroutine does not return
        std::_Xbad_alloc();
    }

    if (len == 0 || (tmp & 6U) == 6U) {
        sb->seekhigh = nullptr;
    } else {
        char *buf = static_cast<char *>(allocAlignedHeapBlock(len));
        memcpy(buf, srcData, static_cast<size_t>(len));
        sb->seekhigh = buf + len;
        if ((tmp & 4U) == 0) {
            msvcStreambufSetg(sb, buf, buf, buf + len);
        }
        if ((tmp & 2U) == 0) {
            char *putNext = ((tmp & 0x18U) == 0) ? buf : sb->seekhigh;
            msvcStreambufSetp(sb, buf, putNext, sb->seekhigh);
            if ((tmp & 4U) != 0) {
                msvcStreambufSetg(sb, buf, buf, buf);
            }
        }
        tmp |= 1U; /* _Allocated */
    }
    sb->mystate = tmp;
    return sb;
}

/* ============================================================================
 * [VA: 0x14047de60 | MOBILeditForensic.exe.c:748563 | FUN_14047de60]
 * Reconstructed: qunlocking::constructStringstreamFromString
 *   (INFERRED — std::basic_stringstream<char>::basic_stringstream(const string&, openmode))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void *FUN_14047de60(uint8_t *ss, const MsvcStdString *str, uint32_t mode, int initVbtable)
{
    if (initVbtable != 0) {
        *reinterpret_cast<uint8_t **>(ss) = &DAT_141ced398;
        *reinterpret_cast<uint8_t **>(ss + 0x10) = &DAT_141ced3a0;
        msvcIosConstruct(reinterpret_cast<MsvcBasicIos *>(ss + 0x98));
    }
    MsvcBasicStreambuf *sbuf = reinterpret_cast<MsvcBasicStreambuf *>(ss + 0x18);
    msvcIostreamConstruct(ss, sbuf);
    int32_t vbOff = *reinterpret_cast<int32_t *>(*reinterpret_cast<int64_t *>(ss) + 4);
    *reinterpret_cast<const void *const **>(ss + vbOff) = kMsvcBasicStringstreamVftable;
    *reinterpret_cast<int32_t *>(ss + vbOff - 4) = vbOff - 0x98;
    FUN_14047dcf0(sbuf, str, mode);
    return ss;
}

/* ============================================================================
 * [VA: 0x14047df80 | MOBILeditForensic.exe.c:748583 | FUN_14047df80]
 * Reconstructed: qunlocking::constructKmParamMultimapFromVector
 *   (INFERRED — AuthorizationSet / multimap<uint32_t, KmParamValue> ctor from vector<KmParamValue>)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdMapHeader *FUN_14047df80(MsvcStdMapHeader *map, const MsvcStdVectorBytes *paramVec)
{
    map->head_node = nullptr;
    map->size = 0;

    KmParamNode *head = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    head->left = head;
    head->parent = head;
    head->right = head;
    head->color = 1;
    head->isNil = 1;
    map->head_node = head;

    const KmParamValue *it = reinterpret_cast<const KmParamValue *>(paramVec->begin);
    const KmParamValue *end = reinterpret_cast<const KmParamValue *>(paramVec->end);
    for (; it != end; ++it) {
        KmParamPair tempPair;
        tempPair.keyTag = it->tag;
        tempPair.value.tag = it->tag;
        tempPair.value.integer = it->integer;
        FUN_140293c50(&tempPair.value.blob, &it->blob);

        KmParamNode *curHead = static_cast<KmParamNode *>(map->head_node);
        KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
        node->keyTag = tempPair.keyTag;
        node->valTag = tempPair.value.tag;
        node->integer = tempPair.value.integer;
        moveMsvcStringRaw(&node->blob, &tempPair.value.blob);
        node->left = curHead;
        node->parent = curHead;
        node->right = curHead;
        node->color = 0;
        node->isNil = 0;

        KmParamNode *parent = curHead->parent;
        uint32_t placeLeft = 0;
        if (parent->isNil == 0) {
            KmParamNode *cur = parent;
            do {
                parent = cur;
                cur = (node->keyTag < parent->keyTag) ? parent->left : parent->right;
                placeLeft = static_cast<uint32_t>(node->keyTag < parent->keyTag);
            } while (cur->isNil == 0);
        }

        if (map->size == 0x2e8ba2e8ba2e8baULL) {
            // WARNING: Subroutine does not return
            FUN_14010ca90();
        }

        TreeInsertLoc loc = { parent, placeLeft };
        FUN_14043d070(reinterpret_cast<int64_t *>(map),
                      reinterpret_cast<int64_t *>(&loc),
                      reinterpret_cast<int64_t *>(node));
        FUN_1403ea910(reinterpret_cast<int64_t>(&tempPair.value));
    }
    return map;
}

/* ============================================================================
 * [VA: 0x14047e130 | MOBILeditForensic.exe.c:748677 | FUN_14047e130]
 * Reconstructed: qunlocking::constructKmParamMultimapFromMapVector
 *   (INFERRED — merge vector<multimap<uint32_t, KmParamValue>> into new multimap)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdMapHeader *FUN_14047e130(MsvcStdMapHeader *map, const MsvcStdMapHeader *const *mapVec)
{
    map->head_node = nullptr;
    map->size = 0;

    KmParamNode *head = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
    head->left = head;
    head->parent = head;
    head->right = head;
    head->color = 1;
    head->isNil = 1;
    map->head_node = head;

    const MsvcStdMapHeader *itMap = mapVec[0];
    const MsvcStdMapHeader *endMap = mapVec[1];
    for (; itMap != endMap; ++itMap) {
        const KmParamNode *srcHead = static_cast<const KmParamNode *>(itMap->head_node);
        const KmParamNode *curSrc = srcHead->left;
        while (curSrc->isNil == 0) {
            KmParamNode *dstHead = static_cast<KmParamNode *>(map->head_node);
            KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
            node->keyTag = curSrc->keyTag;
            node->valTag = curSrc->valTag;
            node->integer = curSrc->integer;
            FUN_140293c50(&node->blob, &curSrc->blob);
            node->left = dstHead;
            node->parent = dstHead;
            node->right = dstHead;
            node->color = 0;
            node->isNil = 0;

            KmParamNode *parent = dstHead->parent;
            uint32_t placeLeft = 0;
            if (parent->isNil == 0) {
                KmParamNode *scan = parent;
                do {
                    parent = scan;
                    scan = (node->keyTag < parent->keyTag) ? parent->left : parent->right;
                    placeLeft = static_cast<uint32_t>(node->keyTag < parent->keyTag);
                } while (scan->isNil == 0);
            }

            if (map->size == 0x2e8ba2e8ba2e8baULL) {
                // WARNING: Subroutine does not return
                FUN_14010ca90();
            }

            TreeInsertLoc loc = { parent, placeLeft };
            FUN_14043d070(reinterpret_cast<int64_t *>(map),
                          reinterpret_cast<int64_t *>(&loc),
                          reinterpret_cast<int64_t *>(node));

            /* In-order RB-tree successor */
            const KmParamNode *right = curSrc->right;
            if (right->isNil == 0) {
                curSrc = right;
                const KmParamNode *leftChild = curSrc->left;
                while (leftChild->isNil == 0) {
                    curSrc = leftChild;
                    leftChild = leftChild->left;
                }
            } else {
                const KmParamNode *anc = curSrc->parent;
                const KmParamNode *child = curSrc;
                while (anc->isNil == 0 && child == anc->right) {
                    child = anc;
                    anc = anc->parent;
                }
                curSrc = anc;
            }
        }
    }
    return map;
}

/* ============================================================================
 * [VA: 0x14047e350 | MOBILeditForensic.exe.c:748769 | FUN_14047e350]
 * Reconstructed: qunlocking::constructIstreamSentryBase
 *   (INFERRED — std::basic_istream<char>::_Sentry_base::_Sentry_base)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void **FUN_14047e350(void **sentryBase, void *is)
{
    *sentryBase = is;
    MsvcBasicStreambuf *sb = msvcIosRdbuf(istreamIosBase(is));
    if (sb != nullptr) {
        typedef void (*LockFn)(MsvcBasicStreambuf *);
        const LockFn lockFn = reinterpret_cast<const LockFn *>(sb->vftable)[1]; /* +0x08 _Lock */
        lockFn(sb);
    }
    return sentryBase;
}

/* ============================================================================
 * [VA: 0x14047e390 | MOBILeditForensic.exe.c:748785 | FUN_14047e390]
 * Reconstructed: qunlocking::constructIstreamSentry
 *   (INFERRED — std::basic_istream<char>::sentry::sentry(basic_istream&, bool))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void **FUN_14047e390(void **sentry, void *is, bool noskip)
{
    *sentry = is;
    MsvcBasicStreambuf *sb = msvcIosRdbuf(istreamIosBase(is));
    if (sb != nullptr) {
        typedef void (*LockFn)(MsvcBasicStreambuf *);
        const LockFn lockFn = reinterpret_cast<const LockFn *>(sb->vftable)[1]; /* +0x08 _Lock */
        lockFn(sb);
    }
    const bool ok = msvcIstreamIpfx(*sentry, noskip);
    *reinterpret_cast<bool *>(sentry + 1) = ok;
    return sentry;
}

/* ============================================================================
 * [VA: 0x14047e420 | MOBILeditForensic.exe.c:748804 | FUN_14047e420]
 * Reconstructed: qunlocking::kmParamValueEquals
 *   (INFERRED — operator==(const KmParamValue&, const KmParamValue&) switching on tag nibble)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
bool FUN_14047e420(const KmParamValue *lhs, const KmParamValue *rhs)
{
    if (lhs->tag == rhs->tag) {
        const uint32_t tagType = lhs->tag & 0xF0000000U;
        if (tagType <= 0x50000000U) {
            if (tagType == 0x50000000U) {
                return lhs->integer == rhs->integer;
            }
            if (tagType == 0U) {
                return true;
            }
            /* KM_ENUM (0x10), KM_ENUM_REP (0x20), KM_UINT (0x30), KM_UINT_REP (0x40) */
            if (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0U) {
                return static_cast<uint32_t>(lhs->integer) == static_cast<uint32_t>(rhs->integer);
            }
        } else {
            if (tagType == 0x60000000U || tagType == 0xA0000000U) {
                return lhs->integer == rhs->integer;
            }
            if (tagType == 0x70000000U) {
                return true;
            }
            /* KM_BIGNUM (0x80000000) / KM_BYTES (0x90000000) */
            if (((tagType + 0x80000000U) & 0xEFFFFFFFU) == 0U) {
                const uint64_t len = lhs->blob.size;
                if (len == rhs->blob.size) {
                    if (len != 0) {
                        const char *b1 = msvcStringDataConst(&lhs->blob);
                        const char *b2 = msvcStringDataConst(&rhs->blob);
                        if (memcmp(b1, b2, static_cast<size_t>(len)) != 0) {
                            return false;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

/* ============================================================================
 * [VA: 0x14047e4f0 | MOBILeditForensic.exe.c:748860 | FUN_14047e4f0]
 * Reconstructed: qunlocking::msvcStringCharPtrAt
 *   (INFERRED — std::string::operator[](size_t) address helper)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
char *FUN_14047e4f0(MsvcStdString *str, int64_t index)
{
    return msvcStringData(str) + index;
}

/* ============================================================================
 * [VA: 0x14047e550 | MOBILeditForensic.exe.c:748871 | FUN_14047e550]
 * Reconstructed: qunlocking::treeIteratorPreIncrement
 *   (INFERRED — _Tree_const_iterator::operator++())
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
int64_t *FUN_14047e550(int64_t *iter)
{
    FUN_140437e10(iter);
    return iter;
}

/* ============================================================================
 * [VA: 0x14047e570 | MOBILeditForensic.exe.c:748880 | FUN_14047e570]
 * Reconstructed: qunlocking::msvcStringPushBack
 *   (INFERRED — std::string::push_back(char))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_14047e570(MsvcStdString *str, char ch)
{
    const uint64_t curLen = str->size;
    if (curLen < str->capacity) {
        str->size = curLen + 1;
        char *buf = msvcStringData(str);
        buf[curLen] = ch;
        buf[curLen + 1] = '\0';
        return str;
    }
    FUN_140305c00(str, 1, 0, ch);
    return str;
}

/* ============================================================================
 * [VA: 0x14047e610 | MOBILeditForensic.exe.c:748904 | FUN_14047e610]
 * Reconstructed: qunlocking::initStringbufBuffer
 *   (INFERRED — std::basic_stringbuf<char>::_Init(const char*, size_t, int))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047e610(MsvcBasicStreambuf *sb, const void *src, uint64_t len, uint32_t stateIn)
{
    uint32_t state = stateIn & 0xFFFFFFDFU;
    if (0x7FFFFFFFULL < len) {
        // WARNING: Subroutine does not return
        std::_Xbad_alloc();
    }
    if (len == 0 || (state & 6U) == 6U) {
        sb->seekhigh = nullptr;
    } else {
        char *buf = static_cast<char *>(allocAlignedHeapBlock(len));
        memcpy(buf, src, static_cast<size_t>(len));
        sb->seekhigh = buf + len;
        if ((stateIn & 4U) == 0) {
            msvcStreambufSetg(sb, buf, buf, buf + len);
        }
        if ((stateIn & 2U) == 0) {
            char *putNext = ((stateIn & 0x18U) == 0) ? buf : sb->seekhigh;
            msvcStreambufSetp(sb, buf, putNext, sb->seekhigh);
            if ((stateIn & 4U) != 0) {
                msvcStreambufSetg(sb, buf, buf, buf);
            }
        }
        state |= 1U;
    }
    sb->mystate = state;
}

/* ============================================================================
 * [VA: 0x14047e740 | MOBILeditForensic.exe.c:748960 | FUN_14047e740]
 * Reconstructed: qunlocking::tidyStringbufBuffer
 *   (INFERRED — std::basic_stringbuf<char>::_Tidy())
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047e740(MsvcBasicStreambuf *sb)
{
    if ((sb->mystate & 1U) != 0) {
        char *endPtr = msvcStreambufPptr(sb);
        if (endPtr == nullptr) {
            endPtr = msvcStreambufEgptr(sb);
        } else {
            endPtr = msvcStreambufEpptr(sb);
        }
        char *firstA = msvcStreambufEback(sb);
        char *firstB = msvcStreambufEback(sb);
        freeAlignedHeapBlock(firstB, static_cast<uint64_t>(endPtr - firstA));
    }
    msvcStreambufSetg(sb, nullptr, nullptr, nullptr);
    msvcStreambufSetp2(sb, nullptr, nullptr);
    sb->mystate &= 0xFFFFFFFEU;
    sb->seekhigh = nullptr;
}

/* ============================================================================
 * [VA: 0x14047e860 | MOBILeditForensic.exe.c:748995 | FUN_14047e860]
 * Reconstructed: qunlocking::kmParamMultimapContainsTagValue
 *   (INFERRED — AuthorizationSet::contains(tag, scalarOrEmptyVal) via equal_range)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
bool FUN_14047e860(const MsvcStdMapHeader *map, uint32_t tag, int64_t expectedVal)
{
    const KmParamNode *head = static_cast<const KmParamNode *>(map->head_node);
    const KmParamNode *upper = head;
    const KmParamNode *lower = head;
    const KmParamNode *subRoot = head->parent;
    const KmParamNode *cur = subRoot;

    while (cur->isNil == 0) {
        if (cur->keyTag < tag) {
            cur = cur->right;
        } else {
            if (upper->isNil != 0 && tag < cur->keyTag) {
                upper = cur;
            }
            lower = cur;
            cur = cur->left;
        }
    }

    if (upper->isNil == 0) {
        subRoot = upper->left;
    }
    while (subRoot->isNil == 0) {
        if (tag < subRoot->keyTag) {
            upper = subRoot;
            subRoot = subRoot->left;
        } else {
            subRoot = subRoot->right;
        }
    }

    const KmParamNode *it = lower;
    if (it != upper) {
        const int32_t expected32 = static_cast<int32_t>(expectedVal);
        do {
            if (it->valTag == tag) {
                const uint32_t tagType = it->valTag & 0xF0000000U;
                if (tagType <= 0x50000000U) {
                    if (tagType == 0x50000000U) {
                        if (static_cast<int64_t>(it->integer) == expectedVal) {
                            return true;
                        }
                    } else if (tagType == 0U) {
                        return true;
                    } else if (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0U) {
                        if (static_cast<int32_t>(it->integer) == expected32) {
                            return true;
                        }
                    }
                } else {
                    if (tagType == 0x60000000U || tagType == 0xA0000000U) {
                        if (static_cast<int64_t>(it->integer) == expectedVal) {
                            return true;
                        }
                    } else if (tagType == 0x70000000U) {
                        return true;
                    } else if (((tagType + 0x80000000U) & 0xEFFFFFFFU) == 0U) {
                        if (it->blob.size == 0) {
                            return true;
                        }
                    }
                }
            }
            FUN_140437e10(reinterpret_cast<int64_t *>(&it));
        } while (it != upper);
    }
    return false;
}

/* ============================================================================
 * [VA: 0x14047e9f0 | MOBILeditForensic.exe.c:749091 | FUN_14047e9f0]
 * Reconstructed: qunlocking::kmParamMultimapEqualRange
 *   (INFERRED — std::multimap<uint32_t, KmParamValue>::equal_range(const uint32_t&))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
KmParamNode **FUN_14047e9f0(const MsvcStdMapHeader *map, KmParamNode **outPair, const uint32_t *key)
{
    KmParamNode *head = static_cast<KmParamNode *>(map->head_node);
    KmParamNode *upper = head;
    KmParamNode *lower = head;
    KmParamNode *subRoot = head->parent;
    const uint32_t target = *key;

    if (subRoot->isNil == 0) {
        KmParamNode *cur = subRoot;
        do {
            if (cur->keyTag < target) {
                cur = cur->right;
            } else {
                if (upper->isNil != 0 && target < cur->keyTag) {
                    upper = cur;
                }
                lower = cur;
                cur = cur->left;
            }
        } while (cur->isNil == 0);
    }

    if (upper->isNil == 0) {
        subRoot = upper->left;
    }
    if (subRoot->isNil == 0) {
        do {
            if (target < subRoot->keyTag) {
                upper = subRoot;
                subRoot = subRoot->left;
            } else {
                subRoot = subRoot->right;
            }
        } while (subRoot->isNil == 0);
    }

    outPair[0] = lower;
    outPair[1] = upper;
    return outPair;
}

/* ============================================================================
 * [VA: 0x14047ea80 | MOBILeditForensic.exe.c:749141 | FUN_14047ea80]
 * Reconstructed: qunlocking::kmParamBlobEqualsString
 *   (INFERRED — compare KmParamValue KM_BYTES/KM_BIGNUM blob against MsvcStdString)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
bool FUN_14047ea80(uint64_t /*unused*/, const KmParamValue *param, const MsvcStdString *expected)
{
    const char *srcData = msvcStringDataConst(expected);
    const uint64_t expectedLen = expected->size;

    uint8_t *tempBuf = nullptr;
    uint8_t *tempEnd = nullptr;
    if (expectedLen != 0) {
        if (0x7FFFFFFFFFFFFFFFULL < expectedLen) {
            // WARNING: Subroutine does not return
            FUN_1400e35b0();
        }
        tempBuf = static_cast<uint8_t *>(allocAlignedHeapBlock(expectedLen));
        tempEnd = tempBuf + expectedLen;
        memmove(tempBuf, srcData, static_cast<size_t>(expectedLen));
    }

    bool match = false;
    if ((((param->tag & 0xF0000000U) + 0x80000000U) & 0xEFFFFFFFU) == 0U) {
        const uint64_t blobLen = param->blob.size;
        if (blobLen == static_cast<uint64_t>(tempEnd - tempBuf)) {
            if (blobLen == 0 ||
                memcmp(msvcStringDataConst(&param->blob), tempBuf, static_cast<size_t>(blobLen)) == 0) {
                match = true;
            }
        }
    }

    if (tempBuf != nullptr) {
        freeAlignedHeapBlock(tempBuf, static_cast<uint64_t>(tempEnd - tempBuf));
    }
    return match;
}

/* ============================================================================
 * [VA: 0x14047ebf0 | MOBILeditForensic.exe.c:749225 | FUN_14047ebf0]
 * Reconstructed: qunlocking::kmParamBlobEqualsByteVector
 *   (INFERRED — compare KmParamValue KM_BYTES/KM_BIGNUM blob against vector<uint8_t>)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
bool FUN_14047ebf0(uint64_t /*unused*/, const KmParamValue *param, const MsvcStdVectorBytes *vec)
{
    if ((((param->tag & 0xF0000000U) + 0x80000000U) & 0xEFFFFFFFU) == 0U) {
        const size_t blobLen = static_cast<size_t>(param->blob.size);
        const size_t vecLen = static_cast<size_t>(vec->end - vec->begin);
        if (blobLen == vecLen) {
            if (blobLen == 0 ||
                memcmp(msvcStringDataConst(&param->blob), vec->begin, blobLen) == 0) {
                return true;
            }
        }
    }
    return false;
}

/* ============================================================================
 * [VA: 0x14047ec50 | MOBILeditForensic.exe.c:749259 | FUN_14047ec50]
 * Reconstructed: qunlocking::msvcStringTruncateAt
 *   (INFERRED — std::string::erase(pos) truncating length to pos)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_14047ec50(MsvcStdString *str, uint64_t newLen)
{
    if (newLen <= str->size) {
        str->size = newLen;
        msvcStringData(str)[newLen] = '\0';
        return str;
    }
    // WARNING: Subroutine does not return
    FUN_140313790();
}

/* ============================================================================
 * [VA: 0x14047ec80 | MOBILeditForensic.exe.c:749279 | FUN_14047ec80]
 * Reconstructed: qunlocking::getKmParamStringOrDefaultMove
 *   (INFERRED — lookup KM_BYTES/BIGNUM tag as string, else move default MsvcStdString)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_14047ec80(const MsvcStdMapHeader *map, MsvcStdString *out,
                             uint32_t tag, MsvcStdString *defaultVal)
{
    const KmParamNode *head = static_cast<const KmParamNode *>(map->head_node);
    const KmParamNode *cur = head->parent;
    const KmParamNode *cand = head;
    while (cur->isNil == 0) {
        if (cur->keyTag < tag) {
            cur = cur->right;
        } else {
            cand = cur;
            cur = cur->left;
        }
    }

    if (cand->isNil == 0 && cand->keyTag <= tag) {
        const MsvcStdString *found = FUN_14047f110(map, tag);
        FUN_140293c50(out, found);
        return out;
    }

    moveMsvcStringRaw(out, defaultVal);
    return out;
}

/* ============================================================================
 * [VA: 0x14047ed10 | MOBILeditForensic.exe.c:749326 | FUN_14047ed10]
 * Reconstructed: qunlocking::getKmParamStringOrDefaultCstr
 *   (INFERRED — lookup KM_BYTES/BIGNUM tag as string, else construct from const char*)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_14047ed10(const MsvcStdMapHeader *map, MsvcStdString *out,
                             uint32_t tag, const char *defaultCstr)
{
    MsvcStdString tempDef;
    memset(&tempDef, 0, sizeof(tempDef));
    const size_t cstrLen = strlen(defaultCstr);
    FUN_1400ff800(&tempDef, defaultCstr, cstrLen);

    const KmParamNode *head = static_cast<const KmParamNode *>(map->head_node);
    const KmParamNode *cur = head->parent;
    const KmParamNode *cand = head;
    while (cur->isNil == 0) {
        if (cur->keyTag < tag) {
            cur = cur->right;
        } else {
            cand = cur;
            cur = cur->left;
        }
    }

    if (cand->isNil == 0 && cand->keyTag <= tag) {
        const MsvcStdString *found = FUN_14047f110(map, tag);
        FUN_140293c50(out, found);
        freeMsvcStringHeap(&tempDef);
    } else {
        *out = tempDef;
    }
    return out;
}

/* ============================================================================
 * [VA: 0x14047ee40 | MOBILeditForensic.exe.c:749402 | FUN_14047ee40]
 * Reconstructed: qunlocking::getKmParamWStringOrDefaultMove
 *   (INFERRED — lookup KM_BYTES/BIGNUM tag widened to wstring, else move default wstring)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdWString *FUN_14047ee40(const MsvcStdMapHeader *map, MsvcStdWString *out,
                              uint32_t tag, MsvcStdWString *defaultWstr)
{
    const KmParamNode *head = static_cast<const KmParamNode *>(map->head_node);
    const KmParamNode *cur = head->parent;
    const KmParamNode *cand = head;
    while (cur->isNil == 0) {
        if (cur->keyTag < tag) {
            cur = cur->right;
        } else {
            cand = cur;
            cur = cur->left;
        }
    }

    if (cand->isNil == 0 && cand->keyTag <= tag) {
        MsvcStdString foundCopy;
        const MsvcStdString *found = FUN_14047f110(map, tag);
        FUN_140293c50(&foundCopy, found);

        const char *first = msvcStringDataConst(&foundCopy);
        const char *last = first + foundCopy.size;
        memset(out, 0, sizeof(*out));
        if (first == last) {
            out->size = 0;
            out->capacity = 7;
            out->u.inline_buf[0] = 0;
        } else {
            FUN_14030dcb0(out, first, last, static_cast<int64_t>(last - first));
        }
        freeMsvcStringHeap(&foundCopy);
    } else {
        memset(out, 0, sizeof(*out));
        *out = *defaultWstr;
        defaultWstr->size = 0;
        defaultWstr->capacity = 7;
        defaultWstr->u.inline_buf[0] = 0;
    }
    return out;
}

/* ============================================================================
 * [VA: 0x14047efb0 | MOBILeditForensic.exe.c:749523 | FUN_14047efb0]
 * Reconstructed: qunlocking::getKmParamByteVectorOrDefaultMove
 *   (INFERRED — lookup KM_BYTES/BIGNUM tag as vector<uint8_t>, else move default vector)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdVectorBytes *FUN_14047efb0(const MsvcStdMapHeader *map, MsvcStdVectorBytes *out,
                                  uint32_t tag, MsvcStdVectorBytes *defaultVec)
{
    const KmParamNode *head = static_cast<const KmParamNode *>(map->head_node);
    const KmParamNode *cur = head->parent;
    const KmParamNode *cand = head;
    while (cur->isNil == 0) {
        if (cur->keyTag < tag) {
            cur = cur->right;
        } else {
            cand = cur;
            cur = cur->left;
        }
    }

    if (cand->isNil == 0 && cand->keyTag <= tag) {
        MsvcStdString foundCopy;
        const MsvcStdString *found = FUN_14047f110(map, tag);
        FUN_140293c50(&foundCopy, found);

        const char *srcData = msvcStringDataConst(&foundCopy);
        out->begin = nullptr;
        out->end = nullptr;
        out->cap_end = nullptr;
        if (foundCopy.size != 0) {
            FUN_1400f32c0(out, foundCopy.size);
            uint8_t *dst = out->begin;
            memmove(dst, srcData, static_cast<size_t>(foundCopy.size));
            out->end = dst + foundCopy.size;
        }
        freeMsvcStringHeap(&foundCopy);
    } else {
        *out = *defaultVec;
        defaultVec->begin = nullptr;
        defaultVec->end = nullptr;
        defaultVec->cap_end = nullptr;
    }
    return out;
}

/* ============================================================================
 * [VA: 0x14047f110 | MOBILeditForensic.exe.c:749604 | FUN_14047f110]
 * Reconstructed: qunlocking::getKmParamBlobRef
 *   (INFERRED — return const MsvcStdString& for KM_BYTES/BIGNUM tag or static empty sentinel)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
const MsvcStdString *FUN_14047f110(const MsvcStdMapHeader *map, uint32_t tag)
{
    if ((((tag & 0xF0000000U) + 0x80000000U) & 0xEFFFFFFFU) != 0U) {
        return &DAT_1434e8b60;
    }

    const KmParamNode *head = static_cast<const KmParamNode *>(map->head_node);
    const KmParamNode *root = head->parent;
    const KmParamNode *cand = head;
    const KmParamNode *cur = root;
    while (cur->isNil == 0) {
        if (cur->keyTag < tag) {
            cur = cur->right;
        } else {
            cand = cur;
            cur = cur->left;
        }
    }

    if (cand->isNil == 0 && cand->keyTag <= tag) {
        const KmParamNode *found = head;
        cur = root;
        while (cur->isNil == 0) {
            if (cur->keyTag < tag) {
                cur = cur->right;
            } else {
                found = cur;
                cur = cur->left;
            }
        }
        if (found->isNil != 0 || tag < found->keyTag) {
            found = head;
        }
        return &found->blob;
    }
    return &DAT_1434e8b60;
}

/* ============================================================================
 * [VA: 0x14047f1c0 | MOBILeditForensic.exe.c:749660 | FUN_14047f1c0]
 * Reconstructed: qunlocking::appendKmParamMultimap
 *   (INFERRED — AuthorizationSet::push_back(const AuthorizationSet&) inserting all nodes)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047f1c0(MsvcStdMapHeader *dstMap, const MsvcStdMapHeader *srcMap)
{
    const KmParamNode *srcHead = static_cast<const KmParamNode *>(srcMap->head_node);
    const KmParamNode *curSrc = srcHead->left;
    while (curSrc->isNil == 0) {
        KmParamNode *dstHead = static_cast<KmParamNode *>(dstMap->head_node);
        KmParamNode *node = static_cast<KmParamNode *>(FUN_140e361a4(sizeof(KmParamNode)));
        node->keyTag = curSrc->keyTag;
        node->valTag = curSrc->valTag;
        node->integer = curSrc->integer;
        FUN_140293c50(&node->blob, &curSrc->blob);
        node->left = dstHead;
        node->parent = dstHead;
        node->right = dstHead;
        node->color = 0;
        node->isNil = 0;

        KmParamNode *parent = dstHead->parent;
        uint32_t placeLeft = 0;
        if (parent->isNil == 0) {
            KmParamNode *scan = parent;
            do {
                parent = scan;
                scan = (node->keyTag < parent->keyTag) ? parent->left : parent->right;
                placeLeft = static_cast<uint32_t>(node->keyTag < parent->keyTag);
            } while (scan->isNil == 0);
        }

        if (dstMap->size == 0x2e8ba2e8ba2e8baULL) {
            // WARNING: Subroutine does not return
            FUN_14010ca90();
        }

        TreeInsertLoc loc = { parent, placeLeft };
        FUN_14043d070(reinterpret_cast<int64_t *>(dstMap),
                      reinterpret_cast<int64_t *>(&loc),
                      reinterpret_cast<int64_t *>(node));

        const KmParamNode *right = curSrc->right;
        if (right->isNil == 0) {
            curSrc = right;
            const KmParamNode *leftChild = curSrc->left;
            while (leftChild->isNil == 0) {
                curSrc = leftChild;
                leftChild = leftChild->left;
            }
        } else {
            const KmParamNode *anc = curSrc->parent;
            const KmParamNode *child = curSrc;
            while (anc->isNil == 0 && child == anc->right) {
                child = anc;
                anc = anc->parent;
            }
            curSrc = anc;
        }
    }
}

/* ============================================================================
 * [VA: 0x14047f340 | MOBILeditForensic.exe.c:749736 | FUN_14047f340]
 * Reconstructed: qunlocking::addKmParamBytes
 *   (INFERRED — insert KM_BYTES / KM_BIGNUM authorization parameter into multimap)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047f340(MsvcStdMapHeader *map, uint32_t tag, const MsvcStdString *blob)
{
    if ((((tag & 0xF0000000U) + 0x80000000U) & 0xEFFFFFFFU) == 0U) {
        KmParamPair pair;
        pair.keyTag = tag;
        pair.value.tag = tag;
        pair.value.integer = 0;
        FUN_140293c50(&pair.value.blob, blob);

        KmParamNode *insertedIter = nullptr;
        FUN_14047da50(map, &insertedIter, &pair);
        FUN_1403ea910(reinterpret_cast<int64_t>(&pair.value));
    }
}

/* ============================================================================
 * [VA: 0x14047f420 | MOBILeditForensic.exe.c:749779 | FUN_14047f420]
 * Reconstructed: qunlocking::addKmParamUint32
 *   (INFERRED — insert 32-bit ENUM/UINT or 64-bit ULONG/DATE authorization parameter)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047f420(MsvcStdMapHeader *map, uint32_t tag, uint32_t val)
{
    const uint32_t tagType = tag & 0xF0000000U;
    if (tagType <= 0x40000000U) {
        if (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0U) {
            KmParamPair pair;
            pair.keyTag = tag;
            pair.value.tag = tag;
            pair.value.integer = static_cast<uint64_t>(val);
            initEmptyMsvcString(&pair.value.blob);

            KmParamNode *insertedIter = nullptr;
            FUN_14047da50(map, &insertedIter, &pair);
            FUN_1403ea910(reinterpret_cast<int64_t>(&pair.value));
        }
    } else if (((tagType + 0xB0000000U) & 0xAFFFFFFFU) == 0U && tagType != 0x90000000U) {
        KmParamPair pair;
        pair.keyTag = tag;
        pair.value.tag = tag;
        pair.value.integer = static_cast<uint64_t>(val);
        initEmptyMsvcString(&pair.value.blob);

        KmParamNode *insertedIter = nullptr;
        FUN_14047da50(map, &insertedIter, &pair);
        FUN_1403ea910(reinterpret_cast<int64_t>(&pair.value));
    }
}

/* ============================================================================
 * [VA: 0x14047f570 | MOBILeditForensic.exe.c:749843 | FUN_14047f570]
 * Reconstructed: qunlocking::addKmParamUint64
 *   (INFERRED — insert 64-bit ULONG/DATE/ULONG_REP or forward 32-bit tag to addKmParamUint32)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047f570(MsvcStdMapHeader *map, uint32_t tag, uint64_t val)
{
    const uint32_t tagType = tag & 0xF0000000U;
    if (tagType <= 0x40000000U) {
        if (((tagType + 0xF0000000U) & 0xCFFFFFFFU) == 0U) {
            FUN_14047f420(map, tag, static_cast<uint32_t>(val));
            return;
        }
    } else if (((tagType + 0xB0000000U) & 0xAFFFFFFFU) == 0U && tagType != 0x90000000U) {
        KmParamPair pair;
        pair.keyTag = tag;
        pair.value.tag = tag;
        pair.value.integer = val;
        initEmptyMsvcString(&pair.value.blob);

        KmParamNode *insertedIter = nullptr;
        FUN_14047da50(map, &insertedIter, &pair);
        FUN_1403ea910(reinterpret_cast<int64_t>(&pair.value));
    }
}

/* ============================================================================
 * [VA: 0x14047f660 | MOBILeditForensic.exe.c:749896 | FUN_14047f660]
 * Reconstructed: qunlocking::addKmParamBool
 *   (INFERRED — insert KM_BOOL (0x70000000) authorization parameter when flag != 0)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047f660(MsvcStdMapHeader *map, uint32_t tag, uint8_t flag)
{
    if ((tag & 0xF0000000U) == 0x70000000U && flag != 0) {
        KmParamPair pair;
        pair.keyTag = tag;
        pair.value.tag = tag;
        pair.value.integer = static_cast<uint64_t>(flag);
        initEmptyMsvcString(&pair.value.blob);

        KmParamNode *insertedIter = nullptr;
        FUN_14047da50(map, &insertedIter, &pair);
        FUN_1403ea910(reinterpret_cast<int64_t>(&pair.value));
    }
}

/* ============================================================================
 * [VA: 0x14047f720 | MOBILeditForensic.exe.c:749947 | FUN_14047f720]
 * Reconstructed: qunlocking::parseCipherTransformationToKmParams
 *   (INFERRED — parse JCA transformation "ALGO/MODE/PADDING" into KM_TAG_ALGORITHM
 *   0x10000002, KM_TAG_BLOCK_MODE 0x20000004, KM_TAG_PADDING 0x20000006)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_14047f720(MsvcStdMapHeader *map, const MsvcStdString *transformStr, int purpose)
{
    struct StackStringstream {
        uint8_t            *vbtableIn;   /* +0x00 */
        uint8_t             pad08[8];    /* +0x08 */
        uint8_t            *vbtableOut;  /* +0x10 */
        MsvcBasicStreambuf  sbuf;        /* +0x18..+0x8F */
        uint8_t             pad90[8];    /* +0x90..+0x97 */
        MsvcBasicIos        iosBase;     /* +0x98..+0xFF */
    } ss;

    ss.vbtableIn = &DAT_141ced398;
    ss.vbtableOut = &DAT_141ced3a0;
    msvcIosConstruct(&ss.iosBase);
    msvcIostreamConstruct(&ss, &ss.sbuf);
    int32_t vbOff = *reinterpret_cast<int32_t *>(ss.vbtableIn + 4);
    *reinterpret_cast<const void *const **>(reinterpret_cast<uint8_t *>(&ss) + vbOff) =
        kMsvcBasicStringstreamVftable;
    *reinterpret_cast<int32_t *>(reinterpret_cast<uint8_t *>(&ss) + vbOff - 4) = vbOff - 0x98;
    FUN_14047dcf0(&ss.sbuf, transformStr, 3);

    MsvcStdString algoToken;
    MsvcStdString modeToken;
    MsvcStdString padToken;
    initEmptyMsvcString(&algoToken);
    initEmptyMsvcString(&modeToken);
    initEmptyMsvcString(&padToken);

    FUN_1404170c0(&ss, reinterpret_cast<int64_t *>(&algoToken), '/');
    FUN_1404170c0(&ss, reinterpret_cast<int64_t *>(&modeToken), '/');
    FUN_1404170c0(&ss, reinterpret_cast<int64_t *>(&padToken), '/');

    /* 1. KM_TAG_ALGORITHM (0x10000002): AES/AES_128/AES_256 -> 0x20 (KM_ALGORITHM_AES), RSA -> 1 */
    const char *algoPtr = msvcStringDataConst(&algoToken);
    if ((algoToken.size == 3 && memcmp(algoPtr, DAT_141cf5320, 3) == 0) ||
        (algoToken.size == 7 && memcmp(algoPtr, "AES_128", 7) == 0) ||
        (algoToken.size == 7 && memcmp(algoPtr, "AES_256", 7) == 0)) {
        FUN_14047f420(map, 0x10000002U, 0x20U);
    } else if (algoToken.size == 3 && memcmp(algoPtr, DAT_141cf5338, 3) == 0) {
        FUN_14047f420(map, 0x10000002U, 1U);
    }

    /* 2. KM_TAG_BLOCK_MODE (0x20000004): ECB->1, CBC->2, CTR->3, GCM->0x20 */
    const char *modePtr = msvcStringDataConst(&modeToken);
    if (modeToken.size == 3 && memcmp(modePtr, DAT_141cf533c, 3) == 0) {
        FUN_14047f420(map, 0x20000004U, 1U);
    } else if (modeToken.size == 3 && memcmp(modePtr, DAT_141cf5340, 3) == 0) {
        FUN_14047f420(map, 0x20000004U, 2U);
    } else if (modeToken.size == 3 && memcmp(modePtr, DAT_141cf5344, 3) == 0) {
        FUN_14047f420(map, 0x20000004U, 3U);
    } else if (modeToken.size == 3 && memcmp(modePtr, DAT_141cf5348, 3) == 0) {
        FUN_14047f420(map, 0x20000004U, 0x20U);
    }

    /* 3. KM_TAG_PADDING (0x20000006):
     *    NoPadding -> 1 (KM_PAD_NONE)
     *    OAEP* -> 2 (KM_PAD_RSA_OAEP)
     *    PKCS1Padding -> 4 (KM_PAD_RSA_PKCS1_1_5_ENCRYPT for purpose 0/1) or 5 (SIGN for purpose 2/3)
     *    PKCS5Padding / PKCS7Padding -> 0x40 (KM_PAD_PKCS7) */
    const char *padPtr = msvcStringDataConst(&padToken);
    uint32_t kmPad = 0;
    bool hasPad = true;
    if (padToken.size == 9 && memcmp(padPtr, "NoPadding", 9) == 0) {
        kmPad = 1U;
    } else if ((padToken.size == 11 && memcmp(padPtr, "OAEPPadding", 11) == 0) ||
               (padToken.size == 27 && memcmp(padPtr, "OAEPwithSHA-1andMGF1Padding", 27) == 0) ||
               (padToken.size == 29 && memcmp(padPtr, "OAEPwithSHA-256andMGF1Padding", 29) == 0) ||
               (padToken.size == 29 && memcmp(padPtr, "OAEPwithSHA-224andMGF1Padding", 29) == 0) ||
               (padToken.size == 29 && memcmp(padPtr, "OAEPwithSHA-384andMGF1Padding", 29) == 0) ||
               (padToken.size == 29 && memcmp(padPtr, "OAEPwithSHA-512andMGF1Padding", 29) == 0)) {
        kmPad = 2U;
    } else if (padToken.size == 12 && memcmp(padPtr, "PKCS1Padding", 12) == 0) {
        if (purpose == 0 || purpose == 1) {
            kmPad = 4U;
        } else if (purpose == 2 || purpose == 3) {
            kmPad = 5U;
        } else {
            hasPad = false;
        }
    } else if ((padToken.size == 12 && memcmp(padPtr, "PKCS5Padding", 12) == 0) ||
               (padToken.size == 12 && memcmp(padPtr, "PKCS7Padding", 12) == 0)) {
        kmPad = 0x40U;
    } else {
        hasPad = false;
    }

    if (hasPad) {
        FUN_14047f420(map, 0x20000006U, kmPad);
    }

    freeMsvcStringHeap(&padToken);
    freeMsvcStringHeap(&modeToken);
    freeMsvcStringHeap(&algoToken);

    vbOff = *reinterpret_cast<int32_t *>(ss.vbtableIn + 4);
    *reinterpret_cast<const void *const **>(reinterpret_cast<uint8_t *>(&ss) + vbOff) =
        kMsvcBasicStringstreamVftable;
    *reinterpret_cast<int32_t *>(reinterpret_cast<uint8_t *>(&ss) + vbOff - 4) = vbOff - 0x98;
    FUN_140313f90(&ss.sbuf);
    msvcIostreamDestruct(&ss);
    msvcIosDestruct(&ss.iosBase);
}

/* ============================================================================
 * [VA: 0x14047fe10 | MOBILeditForensic.exe.c:750213 | FUN_14047fe10]
 * Reconstructed: qunlocking::allocCharByteNode
 *   (INFERRED — _Tree_temp_node<CharByteNode> ctor from pair<const char, uint8_t>)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void **FUN_14047fe10(void **tempGuard, void *allocRef, CharByteNode *head,
                     const uint16_t *packedPair)
{
    tempGuard[0] = allocRef;
    tempGuard[1] = nullptr;
    CharByteNode *node = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
    tempGuard[1] = node;
    *reinterpret_cast<uint16_t *>(&node->key) = *packedPair;
    CharByteNode *initNode = static_cast<CharByteNode *>(tempGuard[1]);
    initNode->left = head;
    initNode->parent = head;
    initNode->right = head;
    initNode->color = 0;
    initNode->isNil = 0;
    return tempGuard;
}

/* ============================================================================
 * [VA: 0x14047fea0 | MOBILeditForensic.exe.c:750234 | FUN_14047fea0]
 * Reconstructed: qunlocking::constructByteVectorAlignedFromRange
 *   (INFERRED — std::vector<uint8_t> range ctor with inline 0x1000-aligned allocator)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdVectorBytes *FUN_14047fea0(MsvcStdVectorBytes *vec, const void *first, intptr_t last)
{
    vec->begin = nullptr;
    vec->end = nullptr;
    vec->cap_end = nullptr;
    const uint64_t byteLen = static_cast<uint64_t>(last - reinterpret_cast<intptr_t>(first));
    if (byteLen != 0) {
        if (0x7FFFFFFFFFFFFFFFULL < byteLen) {
            // WARNING: Subroutine does not return
            FUN_1400e35b0();
        }
        uint8_t *dst = static_cast<uint8_t *>(allocAlignedHeapBlock(byteLen));
        vec->begin = dst;
        vec->end = dst;
        vec->cap_end = dst + byteLen;
        memmove(dst, first, static_cast<size_t>(byteLen));
        vec->end = dst + byteLen;
    }
    return vec;
}

/* ============================================================================
 * [VA: 0x14047ffb0 | MOBILeditForensic.exe.c:750277 | FUN_14047ffb0]
 * Reconstructed: qunlocking::buyCharByteTreeHeadNodeDetached
 *   (INFERRED — _Tree_node<pair<const char, uint8_t>>::_Buyheadnode)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
CharByteNode *FUN_14047ffb0(void)
{
    CharByteNode *head = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
    head->left = head;
    head->parent = head;
    head->right = head;
    head->color = 1;
    head->isNil = 1;
    return head;
}

/* ============================================================================
 * [VA: 0x140480000 | MOBILeditForensic.exe.c:750292 | FUN_140480000]
 * Reconstructed: qunlocking::buyAndCopyByteVectorAligned
 *   (INFERRED — std::vector<uint8_t> aligned _Buy_raw + range memmove)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480000(MsvcStdVectorBytes *vec, uint64_t capacity,
                   const void *const *firstPtr, const intptr_t *lastPtr)
{
    if (capacity != 0) {
        if (0x7FFFFFFFFFFFFFFFULL < capacity) {
            // WARNING: Subroutine does not return
            FUN_1400e35b0();
        }
        uint8_t *dst = static_cast<uint8_t *>(allocAlignedHeapBlock(capacity));
        vec->begin = dst;
        vec->end = dst;
        vec->cap_end = dst + capacity;
        const size_t copyLen = static_cast<size_t>(
            *lastPtr - reinterpret_cast<intptr_t>(*firstPtr));
        memmove(dst, *firstPtr, copyLen);
        vec->end = dst + copyLen;
    }
}

/* ============================================================================
 * [VA: 0x1404800e0 | MOBILeditForensic.exe.c:750332 | FUN_1404800e0]
 * Reconstructed: qunlocking::charByteMapEmplaceHint
 *   (INFERRED — std::map<char, uint8_t>::_Emplace_hint(hint, pair))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
CharByteNode *FUN_1404800e0(MsvcStdMapHeader *map, CharByteNode *hint, const char *kvPair)
{
    CharTreeFindResult findRes;
    FUN_1404802e0(map, &findRes, hint, kvPair);
    if (static_cast<char>(findRes.duplicateFlag) != '\0') {
        return findRes.parentOrMatch;
    }
    if (map->size != 0x7FFFFFFFFFFFFFFULL) {
        CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
        CharByteNode *node = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
        *reinterpret_cast<uint16_t *>(&node->key) = *reinterpret_cast<const uint16_t *>(kvPair);
        node->left = head;
        node->parent = head;
        node->right = head;
        node->color = 0;
        node->isNil = 0;
        TreeInsertLoc loc = { findRes.parentOrMatch, findRes.placeLeft };
        return FUN_140480f40(map, &loc, node);
    }
    // WARNING: Subroutine does not return
    FUN_14010ca90();
}

/* ============================================================================
 * [VA: 0x1404801b0 | MOBILeditForensic.exe.c:750369 | FUN_1404801b0]
 * Reconstructed: qunlocking::eraseCharByteTreeAndHeadWithArg
 *   (INFERRED — _Tree_val<CharByteNode>::_Erase_head(alloc))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_1404801b0(MsvcStdMapHeader *map, uint64_t unusedAlloc)
{
    CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
    CharByteNode *cur = head->parent;
    while (cur->isNil == 0) {
        FUN_140480230(map, reinterpret_cast<void *>(unusedAlloc), cur->right);
        CharByteNode *nextLeft = cur->left;
        thunk_FUN_140e3676c(cur);
        cur = nextLeft;
    }
    thunk_FUN_140e3676c(map->head_node);
}

/* ============================================================================
 * [VA: 0x140480230 | MOBILeditForensic.exe.c:750391 | FUN_140480230]
 * Reconstructed: qunlocking::eraseCharByteSubtree
 *   (INFERRED — _Tree_val<CharByteNode>::_Erase_tree(alloc, rootnode))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480230(void *tree, void *unusedAlloc, CharByteNode *root)
{
    CharByteNode *cur = root;
    while (cur->isNil == 0) {
        FUN_140480230(tree, unusedAlloc, cur->right);
        CharByteNode *nextLeft = cur->left;
        thunk_FUN_140e3676c(cur);
        cur = nextLeft;
    }
}

/* ============================================================================
 * [VA: 0x1404802e0 | MOBILeditForensic.exe.c:750410 | FUN_1404802e0]
 * Reconstructed: qunlocking::charByteTreeFindHint
 *   (INFERRED — std::_Tree<map<char, uint8_t>>::_Find_hint(hint, key))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
CharTreeFindResult *FUN_1404802e0(MsvcStdMapHeader *map, CharTreeFindResult *out,
                                  CharByteNode *hint, const char *kvPair)
{
    CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
    char searchKey = *kvPair;

    if (hint->isNil == 0) {
        const char hintKey = hint->key;
        if (hint == head->left) {
            if (searchKey < hintKey) {
                out->parentOrMatch = hint;
                out->placeLeft = 1;
                out->duplicateFlag = 0;
                return out;
            }
            goto fullSearch;
        }
        if (searchKey < hintKey) {
            /* Predecessor of hint */
            CharByteNode *pred = hint->left;
            if (pred->isNil == 0) {
                CharByteNode *r = pred->right;
                while (r->isNil == 0) {
                    pred = r;
                    r = r->right;
                }
            } else {
                CharByteNode *anc = hint->parent;
                CharByteNode *child = hint;
                while (anc->isNil == 0 && child == anc->left) {
                    child = anc;
                    anc = anc->parent;
                }
                pred = (child->isNil != 0) ? child : anc;
            }
            searchKey = *kvPair;
            if (pred->key < searchKey) {
                out->duplicateFlag = 0;
                if (pred->right->isNil == 0) {
                    out->parentOrMatch = hint;
                    out->placeLeft = 1;
                } else {
                    out->parentOrMatch = pred;
                    out->placeLeft = 0;
                }
                return out;
            }
            goto fullSearch;
        }
        if (searchKey <= hintKey) {
            out->placeLeft = 0;
            out->parentOrMatch = hint;
            out->duplicateFlag = 1;
            return out;
        }

        /* Successor of hint */
        CharByteNode *succ = hint->right;
        if (succ->isNil == 0) {
            CharByteNode *l = succ->left;
            while (l->isNil == 0) {
                succ = l;
                l = l->left;
            }
        } else {
            CharByteNode *anc = hint->parent;
            CharByteNode *child = hint;
            succ = anc;
            if (anc->isNil == 0) {
                do {
                    succ = anc;
                    if (child != anc->right) {
                        break;
                    }
                    succ = anc->parent;
                    child = anc;
                    anc = succ;
                } while (succ->isNil == 0);
            }
        }
        if (succ->isNil != 0 || searchKey < succ->key) {
            out->duplicateFlag = 0;
            if (hint->right->isNil == 0) {
                out->parentOrMatch = succ;
                out->placeLeft = 1;
            } else {
                out->parentOrMatch = hint;
                out->placeLeft = 0;
            }
            return out;
        }
    } else if (head->parent->isNil != 0 || head->right->key < searchKey) {
        out->parentOrMatch = head->right;
        out->duplicateFlag = 0;
        out->placeLeft = 0;
        return out;
    }

fullSearch:
    CharByteNode *cand = head;
    uint32_t placeLeft = 0;
    CharByteNode *cur = head->parent;
    CharByteNode *parent = cur;
    while (cur->isNil == 0) {
        const bool goLeft = (searchKey <= cur->key);
        parent = cur;
        if (goLeft) {
            cand = cur;
            cur = cur->left;
        } else {
            cur = cur->right;
        }
        placeLeft = static_cast<uint32_t>(goLeft);
    }

    if (cand->isNil == 0 && cand->key <= *kvPair) {
        out->parentOrMatch = cand;
        out->placeLeft = 2;
        out->duplicateFlag = 1;
        return out;
    }
    out->duplicateFlag = 0;
    out->parentOrMatch = parent;
    out->placeLeft = placeLeft;
    return out;
}

/* ============================================================================
 * [VA: 0x140480630 | MOBILeditForensic.exe.c:750563 | FUN_140480630]
 * Reconstructed: qunlocking::charByteMapInsertRange
 *   (INFERRED — std::map<char, uint8_t>::insert(first, last))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480630(MsvcStdMapHeader *map, const char *first, const char *last)
{
    if (first != last) {
        CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
        for (const char *it = first; it != last; it += 2) {
            CharTreeFindResult findRes;
            FUN_1404802e0(map, &findRes, head, it);
            if (static_cast<char>(findRes.duplicateFlag) == '\0') {
                if (map->size == 0x7FFFFFFFFFFFFFFULL) {
                    // WARNING: Subroutine does not return
                    FUN_14010ca90();
                }
                CharByteNode *curHead = static_cast<CharByteNode *>(map->head_node);
                CharByteNode *node = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
                *reinterpret_cast<uint16_t *>(&node->key) = *reinterpret_cast<const uint16_t *>(it);
                node->left = curHead;
                node->parent = curHead;
                node->right = curHead;
                node->color = 0;
                node->isNil = 0;
                TreeInsertLoc loc = { findRes.parentOrMatch, findRes.placeLeft };
                FUN_140480f40(map, &loc, node);
            }
        }
    }
}

/* ============================================================================
 * [VA: 0x140480760 | MOBILeditForensic.exe.c:750603 | FUN_140480760]
 * Reconstructed: qunlocking::uninitCopyBytesE
 *   (INFERRED — std::_Uninitialized_copy trivial memmove specialization)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
intptr_t FUN_140480760(const void *first, intptr_t last, void *dst)
{
    const size_t len = static_cast<size_t>(last - reinterpret_cast<intptr_t>(first));
    memmove(dst, first, len);
    return static_cast<intptr_t>(len) + reinterpret_cast<intptr_t>(dst);
}

/* ============================================================================
 * [VA: 0x140480920 | MOBILeditForensic.exe.c:750612 | FUN_140480920]
 * Reconstructed: qunlocking::constructEmptyCharByteMap
 *   (INFERRED — std::map<char, uint8_t>::map() default constructor)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdMapHeader *FUN_140480920(MsvcStdMapHeader *map)
{
    map->head_node = nullptr;
    map->size = 0;
    CharByteNode *head = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
    head->left = head;
    head->parent = head;
    head->right = head;
    head->color = 1;
    head->isNil = 1;
    map->head_node = head;
    return map;
}

/* ============================================================================
 * [VA: 0x140480970 | MOBILeditForensic.exe.c:750630 | FUN_140480970]
 * Reconstructed: qunlocking::allocRawNode20WithGuard
 *   (INFERRED — _Tree_temp_node_alloc<CharByteNode> constructor)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void **FUN_140480970(void **tempGuard, void *allocRef)
{
    tempGuard[0] = allocRef;
    tempGuard[1] = nullptr;
    tempGuard[1] = FUN_140e361a4(0x20);
    return tempGuard;
}

/* ============================================================================
 * [VA: 0x1404809f0 | MOBILeditForensic.exe.c:750644 | FUN_1404809f0]
 * Reconstructed: qunlocking::constructCharByteMapFromInitializerList
 *   (INFERRED — std::map<char, uint8_t>::map(initializer_list<pair<const char, uint8_t>>))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdMapHeader *FUN_1404809f0(MsvcStdMapHeader *map, const char *const *initListRange)
{
    map->head_node = nullptr;
    map->size = 0;
    CharByteNode *head = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
    head->left = head;
    head->parent = head;
    head->right = head;
    head->color = 1;
    head->isNil = 1;
    map->head_node = head;

    const char *it = initListRange[0];
    const char *end = initListRange[1];
    for (; it != end; it += 2) {
        CharTreeFindResult findRes;
        FUN_1404802e0(map, &findRes, head, it);
        if (static_cast<char>(findRes.duplicateFlag) == '\0') {
            if (map->size == 0x7FFFFFFFFFFFFFFULL) {
                // WARNING: Subroutine does not return
                FUN_14010ca90();
            }
            CharByteNode *curHead = static_cast<CharByteNode *>(map->head_node);
            CharByteNode *node = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
            *reinterpret_cast<uint16_t *>(&node->key) = *reinterpret_cast<const uint16_t *>(it);
            node->left = curHead;
            node->parent = curHead;
            node->right = curHead;
            node->color = 0;
            node->isNil = 0;
            TreeInsertLoc loc = { findRes.parentOrMatch, findRes.placeLeft };
            FUN_140480f40(map, &loc, node);
        }
    }
    return map;
}

/* ============================================================================
 * [VA: 0x140480b70 | MOBILeditForensic.exe.c:750695 | FUN_140480b70]
 * Reconstructed: qunlocking::destroyCharByteMapA
 *   (INFERRED — std::map<char, uint8_t>::~map())
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480b70(MsvcStdMapHeader *map)
{
    CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
    CharByteNode *cur = head->parent;
    while (cur->isNil == 0) {
        FUN_140480230(map, map, cur->right);
        CharByteNode *nextLeft = cur->left;
        thunk_FUN_140e3676c(cur);
        cur = nextLeft;
    }
    thunk_FUN_140e3676c(map->head_node);
}

/* ============================================================================
 * [VA: 0x140480c10 | MOBILeditForensic.exe.c:750717 | FUN_140480c10]
 * Reconstructed: qunlocking::destroyCharByteMapB
 *   (INFERRED — std::_Tree_val<CharByteNode>::_Erase_head duplicate)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480c10(MsvcStdMapHeader *map)
{
    CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
    CharByteNode *cur = head->parent;
    while (cur->isNil == 0) {
        FUN_140480230(map, map, cur->right);
        CharByteNode *nextLeft = cur->left;
        thunk_FUN_140e3676c(cur);
        cur = nextLeft;
    }
    thunk_FUN_140e3676c(map->head_node);
}

/* ============================================================================
 * [VA: 0x140480db0 | MOBILeditForensic.exe.c:750739 | FUN_140480db0]
 * Reconstructed: qunlocking::msvcStringAppendCstr
 *   (INFERRED — std::string::append(const char*))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480db0(MsvcStdString *str, const char *cstr)
{
    FUN_1403137b0(str, cstr, strlen(cstr));
}

/* ============================================================================
 * [VA: 0x140480dd0 | MOBILeditForensic.exe.c:750754 | FUN_140480dd0]
 * Reconstructed: qunlocking::initCharByteMapHeadOnly
 *   (INFERRED — allocate & store 0x20-byte RB-tree sentinel head node)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480dd0(MsvcStdMapHeader *map)
{
    CharByteNode *head = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
    head->left = head;
    head->parent = head;
    head->right = head;
    head->color = 1;
    head->isNil = 1;
    map->head_node = head;
}

/* ============================================================================
 * [VA: 0x140480e00 | MOBILeditForensic.exe.c:750770 | FUN_140480e00]
 * Reconstructed: qunlocking::allocNode20AtSlot1
 *   (INFERRED — _Alloc_construct_ptr<allocator<CharByteNode>>::_Allocate)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480e00(void **guardPair)
{
    guardPair[1] = nullptr;
    guardPair[1] = FUN_140e361a4(0x20);
}

/* ============================================================================
 * [VA: 0x140480e30 | MOBILeditForensic.exe.c:750783 | FUN_140480e30]
 * Reconstructed: qunlocking::checkCharByteMapMaxSize
 *   (INFERRED — _Tree_val<CharByteNode>::_Check_grow_by_1, max_size = 0x7ffffffffffffff)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140480e30(const MsvcStdMapHeader *map)
{
    if (map->size != 0x7FFFFFFFFFFFFFFULL) {
        return;
    }
    // WARNING: Subroutine does not return
    FUN_14010ca90();
}

/* ============================================================================
 * [VA: 0x140480e50 | MOBILeditForensic.exe.c:750795 | FUN_140480e50]
 * Reconstructed: qunlocking::msvcStringEraseUnchecked
 *   (INFERRED — std::string::_Erase_noexcept(offset, count))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_140480e50(MsvcStdString *str, uint64_t offset, uint64_t count)
{
    const uint64_t suffixAvail = str->size - offset;
    if (suffixAvail < count) {
        count = suffixAvail;
    }
    char *buf = msvcStringData(str);
    const uint64_t newLen = str->size - count;
    memmove(buf + offset, buf + offset + count, static_cast<size_t>((newLen - offset) + 1));
    str->size = newLen;
    return str;
}

/* ============================================================================
 * [VA: 0x140480f40 | MOBILeditForensic.exe.c:750819 | FUN_140480f40]
 * Reconstructed: qunlocking::charByteTreeInsertFixup
 *   (INFERRED — _Tree_val<CharByteNode>::_Insert_node RB-tree rebalance)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
CharByteNode *FUN_140480f40(MsvcStdMapHeader *map, const TreeInsertLoc *loc,
                            CharByteNode *newNode)
{
    map->size += 1;
    CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
    CharByteNode *parent = static_cast<CharByteNode *>(loc->parent);
    newNode->parent = parent;

    if (parent == head) {
        head->left = newNode;
        head->parent = newNode;
        head->right = newNode;
        newNode->color = 1;
        return newNode;
    }

    if (static_cast<int32_t>(loc->placeLeft) == 0) {
        parent->right = newNode;
        if (parent == head->right) {
            head->right = newNode;
        }
    } else {
        parent->left = newNode;
        if (parent == head->left) {
            head->left = newNode;
        }
    }

    CharByteNode *pnode = newNode;
    while (pnode->parent->color == 0) {
        CharByteNode *par = pnode->parent;
        CharByteNode *grand = par->parent;
        if (par == grand->left) {
            CharByteNode *uncle = grand->right;
            if (uncle->color == 0) {
                par->color = 1;
                uncle->color = 1;
                grand->color = 0;
                pnode = grand;
            } else {
                if (pnode == par->right) {
                    /* Left rotate around par */
                    CharByteNode *pivot = par->right;
                    par->right = pivot->left;
                    if (pivot->left->isNil == 0) {
                        pivot->left->parent = par;
                    }
                    pivot->parent = par->parent;
                    CharByteNode *curHead = static_cast<CharByteNode *>(map->head_node);
                    if (par == curHead->parent) {
                        curHead->parent = pivot;
                    } else if (par == par->parent->left) {
                        par->parent->left = pivot;
                    } else {
                        par->parent->right = pivot;
                    }
                    pivot->left = par;
                    par->parent = pivot;
                    pnode = par;
                }
                pnode->parent->color = 1;
                pnode->parent->parent->color = 0;
                /* Right rotate around grand */
                CharByteNode *g = pnode->parent->parent;
                CharByteNode *pivot = g->left;
                g->left = pivot->right;
                if (pivot->right->isNil == 0) {
                    pivot->right->parent = g;
                }
                pivot->parent = g->parent;
                CharByteNode *curHead = static_cast<CharByteNode *>(map->head_node);
                if (g == curHead->parent) {
                    curHead->parent = pivot;
                } else if (g == g->parent->right) {
                    g->parent->right = pivot;
                } else {
                    g->parent->left = pivot;
                }
                pivot->right = g;
                g->parent = pivot;
            }
        } else {
            CharByteNode *uncle = grand->left;
            if (uncle->color == 0) {
                par->color = 1;
                uncle->color = 1;
                grand->color = 0;
                pnode = grand;
            } else {
                if (pnode == par->left) {
                    /* Right rotate around par */
                    CharByteNode *pivot = par->left;
                    par->left = pivot->right;
                    if (pivot->right->isNil == 0) {
                        pivot->right->parent = par;
                    }
                    pivot->parent = par->parent;
                    CharByteNode *curHead = static_cast<CharByteNode *>(map->head_node);
                    if (par == curHead->parent) {
                        curHead->parent = pivot;
                    } else if (par == par->parent->right) {
                        par->parent->right = pivot;
                    } else {
                        par->parent->left = pivot;
                    }
                    pivot->right = par;
                    par->parent = pivot;
                    pnode = par;
                }
                pnode->parent->color = 1;
                pnode->parent->parent->color = 0;
                /* Left rotate around grand */
                CharByteNode *g = pnode->parent->parent;
                CharByteNode *pivot = g->right;
                g->right = pivot->left;
                if (pivot->left->isNil == 0) {
                    pivot->left->parent = g;
                }
                pivot->parent = g->parent;
                CharByteNode *curHead = static_cast<CharByteNode *>(map->head_node);
                if (g == curHead->parent) {
                    curHead->parent = pivot;
                } else if (g == g->parent->left) {
                    g->parent->left = pivot;
                } else {
                    g->parent->right = pivot;
                }
                pivot->left = g;
                g->parent = pivot;
            }
        }
    }
    head->parent->color = 1;
    return newNode;
}

/* ============================================================================
 * [VA: 0x1404812f0 | MOBILeditForensic.exe.c:750983 | FUN_1404812f0]
 * Reconstructed: qunlocking::allocateArray32Aligned
 *   (INFERRED — std::allocator<MsvcStdString>::allocate(count), elemSize = 0x20)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void *FUN_1404812f0(uint64_t /*unusedAlloc*/, uint64_t count)
{
    if (count < 0x800000000000000ULL) {
        const uint64_t byteSize = count * 0x20ULL;
        if (byteSize == 0) {
            return nullptr;
        }
        return allocAlignedHeapBlock(byteSize);
    }
    // WARNING: Subroutine does not return
    FUN_1400eab20();
}

/* ============================================================================
 * [VA: 0x140481360 | MOBILeditForensic.exe.c:751015 | FUN_140481360]
 * Reconstructed: qunlocking::charByteMapAt
 *   (INFERRED — std::map<char, uint8_t>::at(const char&))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
uint8_t *FUN_140481360(MsvcStdMapHeader *map, const char *keyPtr)
{
    CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
    CharByteNode *cand = head;
    if (head->parent->isNil == 0) {
        CharByteNode *cur = head->parent;
        do {
            if (cur->key < *keyPtr) {
                cur = cur->right;
            } else {
                cand = cur;
                cur = cur->left;
            }
        } while (cur->isNil == 0);
    }
    if (cand->isNil == 0 && cand->key <= *keyPtr) {
        return &cand->value;
    }
    // WARNING: Subroutine does not return
    std::_Xout_of_range("invalid map<K, T> key");
    return nullptr;
}

/* ============================================================================
 * [VA: 0x1404813d0 | MOBILeditForensic.exe.c:751046 | FUN_1404813d0]
 * Reconstructed: qunlocking::msvcStringCompareSubstr
 *   (INFERRED — std::string::compare(off, count, const string&))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
int FUN_1404813d0(const MsvcStdString *lhs, uint64_t off, uint64_t count, const MsvcStdString *rhs)
{
    if (lhs->size < off) {
        // WARNING: Subroutine does not return
        FUN_140313790();
    }
    const uint64_t rhsLen = rhs->size;
    const char *rhsData = msvcStringDataConst(rhs);
    const uint64_t avail = lhs->size - off;
    if (avail < count) {
        count = avail;
    }
    const char *lhsData = msvcStringDataConst(lhs);
    const uint64_t cmpLen = (rhsLen < count) ? rhsLen : count;
    const int cmp = memcmp(lhsData + off, rhsData, static_cast<size_t>(cmpLen));
    if (cmp == 0) {
        if (count < rhsLen) {
            return -1;
        }
        return static_cast<int>(rhsLen < count);
    }
    return cmp;
}

/* ============================================================================
 * [VA: 0x140481450 | MOBILeditForensic.exe.c:751084 | FUN_140481450]
 * Reconstructed: qunlocking::msvcStringContains
 *   (INFERRED — string.find(needle, 0) != npos)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
bool FUN_140481450(const MsvcStdString *haystack, const MsvcStdString *needle)
{
    return FUN_1404818e0(haystack, needle, 0) != 0xFFFFFFFFFFFFFFFFULL;
}

/* ============================================================================
 * [VA: 0x140481480 | MOBILeditForensic.exe.c:751095 | FUN_140481480]
 * Reconstructed: qunlocking::constructMsvcStringFromDataLen
 *   (INFERRED — std::string::string(const char*, size_t))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_140481480(MsvcStdString *out, const void *data, size_t len)
{
    memset(out, 0, sizeof(*out));
    FUN_1400ff800(out, data, len);
    return out;
}

/* ============================================================================
 * [VA: 0x1404814b0 | MOBILeditForensic.exe.c:751108 | FUN_1404814b0]
 * Reconstructed: qunlocking::encodeBytesToHexMsvcString
 *   (INFERRED — hex-encode MsvcStdString bytes to upper/lowercase hex MsvcStdString)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_1404814b0(MsvcStdString *outHex, const MsvcStdString *srcBytes, char lowercase)
{
    const char *digits = (lowercase != '\0') ? "0123456789abcdef" : "0123456789ABCDEF";
    initEmptyMsvcString(outHex);

    uint64_t byteLen = srcBytes->size;
    if (0xFULL < byteLen * 2ULL) {
        FUN_14030e560(outHex, static_cast<int64_t>(byteLen * 2ULL));
        outHex->size = 0;
        byteLen = srcBytes->size;
    }

    const uint8_t *raw = reinterpret_cast<const uint8_t *>(msvcStringDataConst(srcBytes));
    for (const uint8_t *it = raw; it != raw + byteLen; ++it) {
        const uint8_t b = *it;
        const char hi = digits[b >> 4];
        if (outHex->size < outHex->capacity) {
            const uint64_t pos = outHex->size;
            outHex->size = pos + 1;
            char *dst = msvcStringData(outHex);
            dst[pos] = hi;
            dst[pos + 1] = '\0';
        } else {
            FUN_140305c00(outHex, 1, 0, hi);
        }

        const char lo = digits[b & 0xFU];
        if (outHex->size < outHex->capacity) {
            const uint64_t pos = outHex->size;
            outHex->size = pos + 1;
            char *dst = msvcStringData(outHex);
            dst[pos] = lo;
            dst[pos + 1] = '\0';
        } else {
            FUN_140305c00(outHex, 1, 0, lo);
        }
    }
    return outHex;
}

/* ============================================================================
 * [VA: 0x140481650 | MOBILeditForensic.exe.c:751183 | FUN_140481650]
 * Reconstructed: qunlocking::constructByteVectorFromMsvcString
 *   (INFERRED — convert MsvcStdString bytes to std::vector<uint8_t>)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdVectorBytes *FUN_140481650(MsvcStdVectorBytes *outVec, const MsvcStdString *srcStr)
{
    const uint64_t byteLen = srcStr->size;
    const char *srcData = msvcStringDataConst(srcStr);
    outVec->begin = nullptr;
    outVec->end = nullptr;
    outVec->cap_end = nullptr;
    if (byteLen != 0) {
        if (0x7FFFFFFFFFFFFFFFULL < byteLen) {
            // WARNING: Subroutine does not return
            FUN_1400e35b0();
        }
        uint8_t *dst = static_cast<uint8_t *>(allocAlignedHeapBlock(byteLen));
        outVec->begin = dst;
        outVec->end = dst;
        outVec->cap_end = dst + byteLen;
        memmove(dst, srcData, static_cast<size_t>(byteLen));
        outVec->end = dst + byteLen;
    }
    return outVec;
}

/* ============================================================================
 * [VA: 0x140481730 | MOBILeditForensic.exe.c:751229 | FUN_140481730]
 * Reconstructed: qunlocking::deallocateArray32AlignedA
 *   (INFERRED — std::allocator<MsvcStdString>::deallocate(ptr, count))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140481730(uint64_t /*unusedAlloc*/, void *ptr, int64_t count)
{
    freeAlignedHeapBlock(ptr, static_cast<uint64_t>(count) << 5);
}

/* ============================================================================
 * [VA: 0x140481780 | MOBILeditForensic.exe.c:751247 | FUN_140481780]
 * Reconstructed: qunlocking::deallocateArray32AlignedB
 *   (INFERRED — std::allocator<MsvcStdWString>::deallocate(ptr, count) duplicate)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140481780(uint64_t /*unusedAlloc*/, void *ptr, int64_t count)
{
    freeAlignedHeapBlock(ptr, static_cast<uint64_t>(count) << 5);
}

/* ============================================================================
 * [VA: 0x1404817f0 | MOBILeditForensic.exe.c:751265 | FUN_1404817f0]
 * Reconstructed: qunlocking::msvcStringEndsWith
 *   (INFERRED — ends_with(const std::string&, const std::string&))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
bool FUN_1404817f0(const MsvcStdString *str, const MsvcStdString *suffix)
{
    const uint64_t suffixLen = suffix->size;
    if (suffixLen <= str->size) {
        if (FUN_1404813d0(str, str->size - suffixLen, suffixLen, suffix) == 0) {
            return true;
        }
    }
    return false;
}

/* ============================================================================
 * [VA: 0x140481820 | MOBILeditForensic.exe.c:751283 | FUN_140481820]
 * Reconstructed: qunlocking::msvcStringEraseChecked
 *   (INFERRED — std::string::erase(offset, count) with range check)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_140481820(MsvcStdString *str, uint64_t offset, uint64_t count)
{
    const uint64_t curLen = str->size;
    if (offset <= curLen) {
        if (curLen - offset < count) {
            count = curLen - offset;
        }
        char *buf = msvcStringData(str);
        memmove(buf + offset, buf + offset + count,
                static_cast<size_t>(((curLen - count) - offset) + 1));
        str->size = curLen - count;
        return str;
    }
    // WARNING: Subroutine does not return
    FUN_140313790();
}

/* ============================================================================
 * [VA: 0x1404818e0 | MOBILeditForensic.exe.c:751310 | FUN_1404818e0]
 * Reconstructed: qunlocking::msvcStringFind
 *   (INFERRED — std::string::find(const std::string&, size_t pos))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
uint64_t FUN_1404818e0(const MsvcStdString *haystack, const MsvcStdString *needle,
                       uint64_t startPos)
{
    const size_t needleLen = static_cast<size_t>(needle->size);
    const char *needleData = msvcStringDataConst(needle);
    const uint64_t hayLen = haystack->size;
    const char *hayData = msvcStringDataConst(haystack);

    if (needleLen <= hayLen) {
        const uint64_t maxStart = hayLen - needleLen;
        if (startPos <= maxStart) {
            if (needleLen == 0) {
                return startPos;
            }
            const int firstCh = static_cast<unsigned char>(needleData[0]);
            const char *match = static_cast<const char *>(
                memchr(hayData + startPos, firstCh, static_cast<size_t>((maxStart + 1) - startPos)));
            while (match != nullptr) {
                if (memcmp(match, needleData, needleLen) == 0) {
                    return static_cast<uint64_t>(match - hayData);
                }
                const uint64_t nextOffset = static_cast<uint64_t>((match + 1) - hayData);
                match = static_cast<const char *>(
                    memchr(match + 1, firstCh, static_cast<size_t>((maxStart + 1) - nextOffset)));
            }
        }
    }
    return 0xFFFFFFFFFFFFFFFFULL;
}

/* ============================================================================
 * [VA: 0x1404819e0 | MOBILeditForensic.exe.c:751351 | FUN_1404819e0]
 * Reconstructed: qunlocking::decodeHexMsvcStringToBytes
 *   (INFERRED — decode even-length hex string via thread-safe static map<char,uint8_t>
 *   {'0'..'9','A'..'F','a'..'f'} at DAT_143665ff8)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_1404819e0(MsvcStdString *outBytes, const MsvcStdString *hexStr)
{
    if ((hexStr->size & 1ULL) != 0ULL) {
        initEmptyMsvcString(outBytes);
        return outBytes;
    }

    /* Magic static initialization of hex digit lookup map DAT_143665ff8 */
    uint8_t *tlsBlock = static_cast<uint8_t *>(ThreadLocalStoragePointer[_tls_index]);
    if (*reinterpret_cast<int32_t *>(tlsBlock + 0x74) < DAT_143666008) {
        FUN_140e3681c(&DAT_143666008);
        if (DAT_143666008 == -1) {
            static const char kHexPairs[0x2C] = {
                '0', 0x00, '1', 0x01, '2', 0x02, '3', 0x03,
                '4', 0x04, '5', 0x05, '6', 0x06, '7', 0x07,
                '8', 0x08, '9', 0x09, 'A', 0x0A, 'B', 0x0B,
                'C', 0x0C, 'D', 0x0D, 'E', 0x0E, 'F', 0x0F,
                'a', 0x0A, 'b', 0x0B, 'c', 0x0C, 'd', 0x0D,
                'e', 0x0E, 'f', 0x0F
            };

            CharByteNode *head = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
            head->left = head;
            head->parent = head;
            head->right = head;
            head->color = 1;
            head->isNil = 1;
            DAT_143665ff8 = reinterpret_cast<int64_t *>(head);

            MsvcStdMapHeader *lutMap = reinterpret_cast<MsvcStdMapHeader *>(&DAT_143665ff8);
            for (size_t off = 0; off < sizeof(kHexPairs); off += 2) {
                CharTreeFindResult findRes;
                FUN_1404802e0(lutMap, &findRes, head, &kHexPairs[off]);
                if (static_cast<char>(findRes.duplicateFlag) == '\0') {
                    if (DAT_143666000 == 0x7FFFFFFFFFFFFFFLL) {
                        // WARNING: Subroutine does not return
                        FUN_14010ca90();
                    }
                    CharByteNode *curHead = reinterpret_cast<CharByteNode *>(DAT_143665ff8);
                    CharByteNode *node =
                        static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
                    *reinterpret_cast<uint16_t *>(&node->key) =
                        *reinterpret_cast<const uint16_t *>(&kHexPairs[off]);
                    node->left = curHead;
                    node->parent = curHead;
                    node->right = curHead;
                    node->color = 0;
                    node->isNil = 0;
                    TreeInsertLoc loc = { findRes.parentOrMatch, findRes.placeLeft };
                    FUN_140480f40(lutMap, &loc, node);
                }
            }
            atexit(FUN_1418c4fe0);
            _Init_thread_footer(&DAT_143666008);
        }
    }

    MsvcStdString decoded;
    FUN_14036d7c0(&decoded, hexStr->size >> 1, '\0');

    const auto lookupHexNode = [](char ch) -> const CharByteNode * {
        const CharByteNode *head = reinterpret_cast<const CharByteNode *>(DAT_143665ff8);
        const CharByteNode *cur = head->parent;
        const CharByteNode *cand = head;
        while (cur->isNil == 0) {
            if (cur->key < ch) {
                cur = cur->right;
            } else {
                cand = cur;
                cur = cur->left;
            }
        }
        if (cand->isNil != 0 || ch < cand->key) {
            return head;
        }
        return cand;
    };

    const CharByteNode *lutHead = reinterpret_cast<const CharByteNode *>(DAT_143665ff8);
    for (uint64_t i = 0; i < decoded.size; ++i) {
        const char *hexData = msvcStringDataConst(hexStr);
        const char hiCh = hexData[i * 2];
        const char loCh = hexData[i * 2 + 1];

        /* First pass: find(hiCh) != end() && find(loCh) != end() */
        if (lookupHexNode(hiCh) == lutHead || lookupHexNode(loCh) == lutHead) {
            initEmptyMsvcString(outBytes);
            freeMsvcStringHeap(&decoded);
            return outBytes;
        }

        /* Second pass: map.at(hiCh) << 4 | map.at(loCh) */
        const CharByteNode *hiNode = lookupHexNode(hiCh);
        if (hiNode == lutHead) {
            // WARNING: Subroutine does not return
            std::_Xout_of_range("invalid map<K, T> key");
        }
        const CharByteNode *loNode = lookupHexNode(loCh);
        if (loNode == lutHead) {
            // WARNING: Subroutine does not return
            std::_Xout_of_range("invalid map<K, T> key");
        }

        uint8_t *dstBuf = reinterpret_cast<uint8_t *>(msvcStringData(&decoded));
        dstBuf[i] = static_cast<uint8_t>((hiNode->value << 4) | loNode->value);
    }

    *outBytes = decoded;
    return outBytes;
}

/* ============================================================================
 * [VA: 0x140481de0 | MOBILeditForensic.exe.c:751596 | FUN_140481de0]
 * Reconstructed: qunlocking::charByteMapInsertInitList
 *   (INFERRED — std::map<char, uint8_t>::insert(initializer_list))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140481de0(MsvcStdMapHeader *map, const char *const *initListRange)
{
    const char *end = initListRange[1];
    const char *it = initListRange[0];
    CharByteNode *head = static_cast<CharByteNode *>(map->head_node);
    for (; it != end; it += 2) {
        CharTreeFindResult findRes;
        FUN_1404802e0(map, &findRes, head, it);
        if (static_cast<char>(findRes.duplicateFlag) == '\0') {
            if (map->size == 0x7FFFFFFFFFFFFFFULL) {
                // WARNING: Subroutine does not return
                FUN_14010ca90();
            }
            CharByteNode *curHead = static_cast<CharByteNode *>(map->head_node);
            CharByteNode *node = static_cast<CharByteNode *>(FUN_140e361a4(sizeof(CharByteNode)));
            *reinterpret_cast<uint16_t *>(&node->key) = *reinterpret_cast<const uint16_t *>(it);
            node->left = curHead;
            node->parent = curHead;
            node->right = curHead;
            node->color = 0;
            node->isNil = 0;
            TreeInsertLoc loc = { findRes.parentOrMatch, findRes.placeLeft };
            FUN_140480f40(map, &loc, node);
        }
    }
}

/* ============================================================================
 * [VA: 0x140481f10 | MOBILeditForensic.exe.c:751640 | FUN_140481f10]
 * Reconstructed: qunlocking::operatorPlusRvalueStringFill
 *   (INFERRED — operator+(string&& lhs, count/char) appending & moving to out)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
MsvcStdString *FUN_140481f10(MsvcStdString *out, MsvcStdString *rvalStr,
                             uint64_t count, char fillCh)
{
    FUN_1403d2fd0(rvalStr, count, fillCh);
    moveMsvcStringRaw(out, rvalStr);
    freeMsvcStringHeap(rvalStr);
    rvalStr->size = 0;
    rvalStr->capacity = 0xF;
    rvalStr->u.inline_buf[0] = '\0';
    return out;
}

/* ============================================================================
 * [VA: 0x140482000 | MOBILeditForensic.exe.c:751687 | FUN_140482000]
 * Reconstructed: qunlocking::vectorMsvcStringPushBackCopy
 *   (INFERRED — std::vector<std::string>::push_back(const std::string&))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * ============================================================================ */
void FUN_140482000(MsvcStdVectorBytes *vec, const MsvcStdString *str)
{
    uint8_t *endPtr = vec->end;
    if (endPtr != vec->cap_end) {
        FUN_140293c50(endPtr, str);
        vec->end = endPtr + sizeof(MsvcStdString);
        return;
    }
    FUN_14030de90(vec, endPtr, str);
}

/*
 * Assumes enclosure inside `namespace qunlocking { ... }` when stitched after Part 1.
 */

namespace part2_detail {

/* Helper accessors on MsvcStdString (32 bytes: +0x00 buf/ptr, +0x10 size, +0x18 cap) */
inline char *strData(MsvcStdString *s)
{
    return (s->capacity > 0x0f) ? s->u.heap_ptr : s->u.inline_buf;
}

inline const char *strData(const MsvcStdString *s)
{
    return (s->capacity > 0x0f) ? s->u.heap_ptr : s->u.inline_buf;
}

inline void initEmptyStr(MsvcStdString *s)
{
    memset(s, 0, sizeof(MsvcStdString));
    s->size     = 0;
    s->capacity = 0x0f;
    s->u.inline_buf[0] = '\0';
}

inline void moveConstructStr(MsvcStdString *dst, MsvcStdString *src)
{
    memcpy(dst, src, sizeof(MsvcStdString));
    src->size       = 0;
    src->capacity   = 0x0f;
    src->u.inline_buf[0] = '\0';
}

inline void freeStrHeap(MsvcStdString *s)
{
    if (s->capacity > 0x0f && s->u.heap_ptr != nullptr) {
        void *raw = s->u.heap_ptr;
        if (s->capacity + 1 > 0xfff) {
            void *allocBase = *(reinterpret_cast<void **>(raw) - 1);
            if (static_cast<uint64_t>(reinterpret_cast<uintptr_t>(raw) - 8 -
                                      reinterpret_cast<uintptr_t>(allocBase)) > 0x1f) {
                _invalid_parameter_noinfo_noreturn();
            }
            raw = allocBase;
        }
        thunk_FUN_140e3676c(raw);
    }
    s->size       = 0;
    s->capacity   = 0x0f;
    s->u.inline_buf[0] = '\0';
}

/* Raw byte vector layout (24 bytes: begin, end, capEnd) */
struct RawByteVec {
    uint8_t *begin;  /* +0x00 */
    uint8_t *end;    /* +0x08 */
    uint8_t *capEnd; /* +0x10 */
};

inline void freeRawByteVec(RawByteVec *v)
{
    if (v->begin != nullptr) {
        void *raw = v->begin;
        uint64_t cap = static_cast<uint64_t>(v->capEnd - v->begin);
        if (cap > 0xfff) {
            void *allocBase = *(reinterpret_cast<void **>(raw) - 1);
            if (static_cast<uint64_t>(reinterpret_cast<uintptr_t>(raw) - 8 -
                                      reinterpret_cast<uintptr_t>(allocBase)) > 0x1f) {
                _invalid_parameter_noinfo_noreturn();
            }
            raw = allocBase;
        }
        thunk_FUN_140e3676c(raw);
        v->begin  = nullptr;
        v->end    = nullptr;
        v->capEnd = nullptr;
    }
}

/* std::vector<MsvcStdString> raw header (24 bytes) */
struct RawStringVec {
    MsvcStdString *begin;  /* +0x00 */
    MsvcStdString *end;    /* +0x08 */
    MsvcStdString *capEnd; /* +0x10 */
};

/*
 * SqlValueVariant (0x28 bytes):
 *   std::variant<int64_t, double, std::string, std::vector<uint8_t>, std::monostate>
 *   +0x00..+0x1F : union storage (int64 / double / MsvcStdString / RawByteVec)
 *   +0x20        : int8_t index (0 = int64, 1 = double, 2 = string, 3 = blobvec, 4 = null/monostate, -1 = valueless)
 */
struct SqlValueVariant {
    union {
        int64_t       i64;
        double        f64;
        MsvcStdString str;
        RawByteVec    blob;
        uint64_t      words[4];
    } storage;        /* +0x00 */
    int8_t  index;    /* +0x20 */
    uint8_t pad21[7]; /* +0x21..+0x27 */
};

/*
 * SqlRowMapNode (0x68 bytes):
 *   std::_Tree_node<std::pair<const std::string, SqlValueVariant>, void*>
 *   +0x00 left, +0x08 parent, +0x10 right
 *   +0x18 color (0 = Red, 1 = Black), +0x19 isNil (1 = head sentinel)
 *   +0x20 MsvcStdString key
 *   +0x40 SqlValueVariant value
 */
struct SqlRowMapNode {
    SqlRowMapNode  *left;    /* +0x00 */
    SqlRowMapNode  *parent;  /* +0x08 */
    SqlRowMapNode  *right;   /* +0x10 */
    char            color;   /* +0x18 */
    char            isNil;   /* +0x19 */
    char            pad1A[6];
    MsvcStdString   key;     /* +0x20 */
    SqlValueVariant value;   /* +0x40 */
};

struct SqlRowMap {
    SqlRowMapNode *head; /* +0x00 */
    uint64_t       size; /* +0x08 */
};

/* std::_Alloc_construct_ptr<std::allocator<SqlRowMapNode>> */
struct SqlRowNodeAllocGuard {
    void          *allocPtr; /* +0x00 */
    SqlRowMapNode *node;     /* +0x08 */
};

struct SqlInsertResult {
    SqlRowMapNode *node;     /* +0x00 */
    bool           inserted; /* +0x08 */
};

struct SqlTreeInsertPos {
    SqlRowMapNode *parent; /* +0x00 */
    int32_t         goLeft; /* +0x08: 1 = attach to left (*parent), 0 = attach to right (parent->right) */
    int32_t        pad0C;
};

/* std::_Ref_count_base layout for shared_ptr atomic _Uses / _Weaks release */
struct MsvcRefCountBase {
    void (**vftable)(MsvcRefCountBase *); /* [0] _Destroy, [1] _Delete_this */
    volatile int32_t uses;                /* +0x08 */
    volatile int32_t weaks;               /* +0x0C */
};

inline void retainRefCount(MsvcRefCountBase *ctrl)
{
    if (ctrl != nullptr) {
        /* QAtomicInt / InterlockedIncrement _Uses */
        ctrl->uses += 1;
    }
}

inline void releaseRefCount(MsvcRefCountBase *ctrl)
{
    if (ctrl != nullptr) {
        int32_t prevUses = ctrl->uses;
        ctrl->uses = prevUses - 1;
        if (prevUses == 1) {
            ctrl->vftable[0](ctrl); /* _Destroy() */
            int32_t prevWeaks = ctrl->weaks;
            ctrl->weaks = prevWeaks - 1;
            if (prevWeaks == 1) {
                ctrl->vftable[1](ctrl); /* _Delete_this() */
            }
        }
    }
}

/* SQLite database handle holder (8 bytes heap box containing sqlite3*) */
struct SqliteHandleBox {
    sqlite3 *db; /* +0x00 */
};

/* InMemorySqliteDb (0x18 bytes): wraps shared_ptr<Vfs/FileSource> + unique_ptr<SqliteHandleBox> */
struct InMemorySqliteDb {
    void             *sourceObj;  /* +0x00 */
    MsvcRefCountBase *sourceCtrl; /* +0x08 */
    SqliteHandleBox  *dbBox;      /* +0x10 */
};

/*
 * CryptoExpectedString (0x48 bytes):
 *   Result/Expected<std::string, std::string> returned by crypto helpers
 *   (FUN_1404858f0, FUN_1404863b0, FUN_140486a40, FUN_140486c10, FUN_140486e10, FUN_140487420):
 *   +0x00 bool          hasValue (1 = ok, 0 = error)
 *   +0x08 MsvcStdString value    (populated on success, empty SSO on error)
 *   +0x28 MsvcStdString error    (populated on error, empty SSO on success)
 */
struct CryptoExpectedString {
    uint8_t       hasValue; /* +0x00 */
    uint8_t       pad01[7];
    MsvcStdString value;    /* +0x08..+0x27 */
    MsvcStdString error;    /* +0x28..+0x47 */
};

/*
 * TrustySerializedParamSet (0x48 bytes):
 *   Serialized Keymaster AuthorizationSet layout (used by FUN_140487ae0, FUN_140487c40,
 *   FUN_140487fd0, FUN_140488870, FUN_14048a480):
 *   +0x00 MsvcStdString indirectData (concatenated raw blob data for BIGNUM/BYTES tags)
 *   +0x20 uint32_t      elemCount    (number of keymaster_key_param_t entries)
 *   +0x28 MsvcStdString elemsData    (serialized 12-byte entries: tag, blobLen, indirectOffset)
 */
struct TrustySerializedParamSet {
    MsvcStdString indirectData; /* +0x00..+0x1F */
    uint32_t      elemCount;    /* +0x20 */
    uint32_t      pad24;
    MsvcStdString elemsData;    /* +0x28..+0x47 */
};

/*
 * TrustyAuthEncryptedBlob (0x108 bytes):
 *   Deserialized Trusty auth-encrypted keymaster blob (populated by FUN_140488870):
 *   +0x00 uint8_t                  format            (0 = AES_OCB, 1 = AES_GCM_WITH_SW_ENFORCED,
 *                                                     2 = AES_GCM_WITH_SECURE_DELETION,
 *                                                     3 = AES_GCM_WITH_SW_ENFORCED_VERSIONED,
 *                                                     4 = AES_GCM_WITH_SECURE_DELETION_VERSIONED)
 *   +0x08 MsvcStdString            ciphertext        (encrypted key material)
 *   +0x28 MsvcStdString            nonce             (12 bytes required: size == 0x0C)
 *   +0x48 MsvcStdString            tag               (16 bytes required: size == 0x10)
 *   +0x68 int32_t                  kdfVersion        (present if format == 3 or 4)
 *   +0x6C int32_t                  addlInfo          (present if format == 3 or 4)
 *   +0x70 TrustySerializedParamSet hwEnforced        (+0x70 indirect, +0x90 count, +0x98 elems)
 *   +0xB8 TrustySerializedParamSet swEnforced        (+0xB8 indirect, +0xD8 count, +0xE0 elems)
 *   +0x100 int32_t                 keySlot           (present if format == 2 or 4)
 */
struct TrustyAuthEncryptedBlob {
    char                     format;      /* +0x00 */
    char                     pad01[7];
    MsvcStdString            ciphertext;  /* +0x08 */
    MsvcStdString            nonce;       /* +0x28 */
    MsvcStdString            tag;         /* +0x48 */
    int32_t                  kdfVersion;  /* +0x68 */
    int32_t                  addlInfo;    /* +0x6C */
    TrustySerializedParamSet hwEnforced;  /* +0x70..+0xB7 */
    TrustySerializedParamSet swEnforced;  /* +0xB8..+0xFF */
    int32_t                  keySlot;     /* +0x100 */
    int32_t                  pad104;
};

/* BlobView {data, size} for raw Trusty keymaster_key_blob_t */
struct TrustyBlobSpan {
    const uint8_t *data; /* +0x00 */
    uint64_t       size; /* +0x08 */
};

/* Root-of-Trust candidate configuration entry (0x30 bytes, returned by vft[5] +0x28) */
struct TrustyRotConfig {
    uint32_t      osVersionOrPatch; /* +0x00 (4 bytes added with tag 0x900002C0) */
    uint32_t      pad04;
    MsvcStdString verifiedBootKey;  /* +0x08..+0x27 (bytes added with tag 0x900002C0) */
    uint8_t       deviceLockedFlag; /* +0x28 (1 byte added with tag 0x900002C0) */
    uint8_t       pad29[7];
};

/* Master key candidate entry (0x60 bytes = MsvcStdString key + 0x40 variant metadata, vft[4] +0x20) */
struct TrustyMasterKeyEntry {
    MsvcStdString masterKey;     /* +0x00..+0x1F */
    uint64_t      metaWords[6];  /* +0x20..+0x4F */
    void        (*destroyFn)(void *); /* +0x50 */
    uint64_t      metaTag;       /* +0x58 */
};

/* RSA output components (3 x MsvcStdString = 0x60 bytes: modulus n, public exponent e, private exponent d) */
struct TrustyRsaKeyComponents {
    MsvcStdString n; /* +0x00 */
    MsvcStdString e; /* +0x20 */
    MsvcStdString d; /* +0x40 */
};

} // namespace part2_detail

/* Forward declarations of cross-slice functions (Part 1 & tail in OpTeeRpmb) */
uint32_t       FUN_1404813d0(const void *selfStr, uint64_t offset, uint64_t count, const void *otherStr);
MsvcStdString *FUN_140481480(MsvcStdString *out, const void *data, size_t size);
MsvcStdString *FUN_1404814b0(MsvcStdString *outHex, const void *inStr, char lowerCase);
void          *FUN_140481650(void *outByteVec, const void *inStr);
void          *FUN_14047f110(void *authSetTree, uint32_t tag);
MsvcStdString *FUN_14048a250(void *self, MsvcStdString *outKey,
                             const part2_detail::TrustyAuthEncryptedBlob *blob,
                             const part2_detail::TrustySerializedParamSet *hidden,
                             const MsvcStdString *masterKey);
bool           FUN_14048a480(void *self, QDataStream *stream,
                             const part2_detail::TrustySerializedParamSet *paramSet);

/* Forward declarations within Part 2 */
part2_detail::SqlRowMapNode *FUN_1404841c0(part2_detail::SqlRowMap *map,
                                           const part2_detail::SqlTreeInsertPos *pos,
                                           part2_detail::SqlRowMapNode *newNode);
part2_detail::InMemorySqliteDb *FUN_140484a00(part2_detail::InMemorySqliteDb *outDb,
                                              void *sourceSharedPtr,
                                              const MsvcStdString *rawDbBytes);
part2_detail::SqlValueVariant *FUN_140484d70(part2_detail::SqlValueVariant *outVal,
                                             sqlite3_stmt *stmt, int colIdx);
part2_detail::CryptoExpectedString *FUN_140486900(part2_detail::CryptoExpectedString *out,
                                                  MsvcStdString *errStr);
part2_detail::CryptoExpectedString *FUN_140486970(part2_detail::CryptoExpectedString *out,
                                                  MsvcStdString *valStr);
void FUN_140487d20(part2_detail::TrustyAuthEncryptedBlob *blobHeader);
bool FUN_140488be0(QDataStream *stream, MsvcStdString *outStr);
MsvcStdString *FUN_140488d10(void *self, MsvcStdString *outKey,
                             const part2_detail::TrustyAuthEncryptedBlob *blob,
                             const part2_detail::TrustySerializedParamSet *hidden,
                             const MsvcStdString *masterKey);
MsvcStdString *FUN_140489000(void *self, MsvcStdString *outKeyMaterial,
                             part2_detail::TrustyBlobSpan *blobSpan,
                             void *authSetParams);

/* ============================================================================
 * SECTION 1: String & ByteVector Utility Helpers (#154..#160 + FID 752079)
 * ============================================================================ */

/* [VA: 0x140482040 | MOBILeditForensic.exe.c:751704 | FUN_140482040]
 * Reconstructed: stringStartsWith
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
bool FUN_140482040(const MsvcStdString *str, const MsvcStdString *prefix)
{
    if (prefix->size <= str->size) {
        if (FUN_1404813d0(str, 0, prefix->size, prefix) == 0) {
            return true;
        }
    }
    return false;
}

/* [VA: 0x140482070 | MOBILeditForensic.exe.c:751720 | FUN_140482070]
 * Reconstructed: joinStrings
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_140482070(MsvcStdString *out, const part2_detail::RawStringVec *parts,
                             const char *separator)
{
    part2_detail::initEmptyStr(out);
    for (const MsvcStdString *it = parts->begin; it != parts->end; ++it) {
        if (out->size != 0) {
            FUN_1403137b0(out, separator, strlen(separator));
        }
        FUN_1403137b0(out, part2_detail::strData(it), it->size);
    }
    return out;
}

int crtVsnprintfHelper(char *dstBuf, size_t maxCount, const char *format, va_list argList);

/* [VA: 0x140482120 | MOBILeditForensic.exe.c:751753 | FUN_140482120]
 * Reconstructed: stringPrintf
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_140482120(MsvcStdString *out, const char *format, ...)
{
    va_list args;
    va_start(args, format);

    va_list argsMeasure;
    va_copy(argsMeasure, args);
    uint64_t *options = FUN_1400fd2d0();
    int len = __stdio_common_vsprintf(*options | 2ULL, nullptr, 0, format, nullptr, argsMeasure);
    va_end(argsMeasure);

    if (len < 0) {
        len = -1;
    }
    if (len < 0) {
        part2_detail::initEmptyStr(out);
    } else {
        MsvcStdString formatted{};
        FUN_14036d7c0(&formatted, static_cast<uint64_t>(len + 1), '\0');
        char *buf = part2_detail::strData(&formatted);
        crtVsnprintfHelper(buf, formatted.size, format, args);
        formatted.size -= 1;
        part2_detail::strData(&formatted)[formatted.size] = '\0';
        *out = formatted;
    }

    va_end(args);
    return out;
}

/* [VA: 0x140482230 | MOBILeditForensic.exe.c:751814 | FUN_140482230]
 * Reconstructed: splitStringByDelimiter (consumes inputStr by value)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::RawStringVec *FUN_140482230(part2_detail::RawStringVec *outVec,
                                          MsvcStdString *inputStr,
                                          const MsvcStdString *delimiter)
{
    outVec->begin  = nullptr;
    outVec->end    = nullptr;
    outVec->capEnd = nullptr;

    MsvcStdString token{};
    part2_detail::initEmptyStr(&token);

    uint64_t remainingLen = inputStr->size;
    while (true) {
        const size_t delimLen = static_cast<size_t>(delimiter->size);
        const char *delimPtr  = part2_detail::strData(delimiter);
        char *haystack        = part2_detail::strData(inputStr);

        uint64_t foundPos = UINT64_MAX;
        if (remainingLen >= delimLen) {
            if (delimLen == 0) {
                foundPos = 0;
            } else {
                const char firstCh = *delimPtr;
                const uint64_t searchSpan = (remainingLen - delimLen) + 1;
                const void *hit = memchr(haystack, static_cast<unsigned char>(firstCh),
                                         static_cast<size_t>(searchSpan));
                while (hit != nullptr) {
                    if (memcmp(hit, delimPtr, delimLen) == 0) {
                        foundPos = static_cast<uint64_t>(
                            static_cast<const char *>(hit) - haystack);
                        break;
                    }
                    const char *nextStart = static_cast<const char *>(hit) + 1;
                    const size_t nextSpan = static_cast<size_t>(
                        (haystack + searchSpan) - nextStart);
                    hit = memchr(nextStart, static_cast<unsigned char>(firstCh), nextSpan);
                }
            }
        }

        if (foundPos == UINT64_MAX) {
            if (outVec->end == outVec->capEnd) {
                FUN_14030de90(outVec, outVec->end, inputStr);
            } else {
                FUN_140293c50(outVec->end, inputStr);
                outVec->end += 1;
            }
            part2_detail::freeStrHeap(&token);
            part2_detail::freeStrHeap(inputStr);
            return outVec;
        }

        MsvcStdString slice{};
        memset(&slice, 0, sizeof(slice));
        uint64_t sliceLen = (foundPos > inputStr->size) ? inputStr->size : foundPos;
        FUN_1400ff800(&slice, part2_detail::strData(inputStr), static_cast<size_t>(sliceLen));

        part2_detail::freeStrHeap(&token);
        token = slice;

        if (outVec->end == outVec->capEnd) {
            FUN_14030de90(outVec, outVec->end, &token);
        } else {
            FUN_140293c50(outVec->end, &token);
            outVec->end += 1;
        }

        uint64_t curLen = inputStr->size;
        uint64_t eraseEnd = delimiter->size + foundPos;
        if (eraseEnd > curLen) {
            eraseEnd = curLen;
        }
        char *buf = part2_detail::strData(inputStr);
        remainingLen = curLen - eraseEnd;
        memmove(buf, buf + eraseEnd, static_cast<size_t>(remainingLen + 1));
        inputStr->size = remainingLen;
    }
}

/* [VA: 0x140482570 | MOBILeditForensic.exe.c:751983 | FUN_140482570]
 * Reconstructed: byteVectorFromRawBuffer
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::RawByteVec *FUN_140482570(part2_detail::RawByteVec *outVec,
                                        const void *data, uint64_t size)
{
    outVec->begin  = nullptr;
    outVec->end    = nullptr;
    outVec->capEnd = nullptr;

    if (size != 0) {
        if (size > 0x7fffffffffffffffULL) {
            /* WARNING: Subroutine does not return */
            FUN_1400e35b0();
        }
        uint8_t *dst = nullptr;
        if (size < 0x1000) {
            dst = static_cast<uint8_t *>(FUN_140e361a4(static_cast<size_t>(size)));
        } else {
            if (size + 0x27 <= size) {
                /* WARNING: Subroutine does not return */
                FUN_1400eab20();
            }
            uintptr_t raw = reinterpret_cast<uintptr_t>(
                FUN_140e361a4(static_cast<size_t>(size + 0x27)));
            if (raw == 0) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            dst = reinterpret_cast<uint8_t *>((raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1f));
            *(reinterpret_cast<uintptr_t *>(dst) - 1) = raw;
        }
        outVec->begin  = dst;
        outVec->end    = dst;
        outVec->capEnd = dst + size;
        memmove(dst, data, static_cast<size_t>(size));
        outVec->end    = dst + size;
    }
    return outVec;
}

/* [VA: 0x140482640 | MOBILeditForensic.exe.c:752024 | FUN_140482640]
 * Reconstructed: stringFromByteVector
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_140482640(MsvcStdString *outStr, const part2_detail::RawByteVec *vec)
{
    memset(outStr, 0, sizeof(MsvcStdString));
    FUN_1400ff800(outStr, vec->begin, static_cast<size_t>(vec->end - vec->begin));
    return outStr;
}

/* [VA: 0x140482680 | MOBILeditForensic.exe.c:752042 | FUN_140482680]
 * Reconstructed: hexUpperFromByteVector
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_140482680(MsvcStdString *outHex, const part2_detail::RawByteVec *vec)
{
    MsvcStdString tmp{};
    memset(&tmp, 0, sizeof(tmp));
    FUN_1400ff800(&tmp, vec->begin, static_cast<size_t>(vec->end - vec->begin));
    FUN_1404814b0(outHex, &tmp, '\0');
    part2_detail::freeStrHeap(&tmp);
    return outHex;
}

/* [FID Helper | MOBILeditForensic.exe.c:752079] */
/* Reconstructed: crtVsnprintfHelper (MSVC UCRT inline vsnprintf wrapper) */
int crtVsnprintfHelper(char *dstBuf, size_t maxCount, const char *format, va_list argList)
{
    uint64_t *options = FUN_1400fd2d0();
    int result = __stdio_common_vsprintf(*options | 2ULL, dstBuf, maxCount, format, nullptr, argList);
    return (result < 0) ? -1 : result;
}
/* ============================================================================
 * SECTION 2: SQLite3 In-Memory Wrapper & Row Variant Map (#161..#195 + FID 752754)
 * ============================================================================ */

/* [VA: 0x140482d70 | MOBILeditForensic.exe.c:752100 | FUN_140482d70]
 * Reconstructed: constructSqlRowMapNode
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlRowNodeAllocGuard *FUN_140482d70(part2_detail::SqlRowNodeAllocGuard *guard,
                                                  void *allocPtr,
                                                  part2_detail::SqlRowMapNode *headNode,
                                                  uint64_t /*piecewiseTag*/,
                                                  MsvcStdString **keyTuple)
{
    guard->allocPtr = allocPtr;
    guard->node     = nullptr;

    auto *node = static_cast<part2_detail::SqlRowMapNode *>(
        FUN_140e361a4(sizeof(part2_detail::SqlRowMapNode)));
    guard->node = node;

    MsvcStdString *srcKey = *keyTuple;
    memset(&node->key, 0, sizeof(MsvcStdString));
    part2_detail::moveConstructStr(&node->key, srcKey);

    node->value.storage.i64 = 0;
    node->value.index       = 0;

    node->left   = headNode;
    node->parent = headNode;
    node->right  = headNode;
    node->color  = 0;
    node->isNil  = 0;
    return guard;
}

/* [VA: 0x140483050 | MOBILeditForensic.exe.c:752139 | FUN_140483050]
 * Reconstructed: assignSqlVariantDouble (visitor arm: index 1 = double)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140483050(part2_detail::SqlValueVariant **dstHolder, const double **srcHolder)
{
    part2_detail::SqlValueVariant *dst = *dstHolder;
    if (dst->index == 1) {
        dst->storage.f64 = **srcHolder;
        return;
    }
    FUN_14043b670(dst);
    dst->index = -1;
    (*dstHolder)->storage.f64 = **srcHolder;
    (*dstHolder)->index       = 1;
}

/* [VA: 0x1404830c0 | MOBILeditForensic.exe.c:752158 | FUN_1404830c0]
 * Reconstructed: assignSqlVariantMonostate (visitor arm: index 4 = monostate / SQL NULL)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_1404830c0(part2_detail::SqlValueVariant **dstHolder)
{
    part2_detail::SqlValueVariant *dst = *dstHolder;
    if (dst->index != 4) {
        FUN_14043b670(dst);
        dst->index = -1;
        (*dstHolder)->index = 4;
    }
}

/* [VA: 0x140483100 | MOBILeditForensic.exe.c:752174 | FUN_140483100]
 * Reconstructed: assignSqlVariantValueless (visitor arm: index -1 = valueless_by_exception)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140483100(part2_detail::SqlValueVariant **dstHolder)
{
    part2_detail::SqlValueVariant *dst = *dstHolder;
    FUN_14043b670(dst);
    dst->index = -1;
}

/* [VA: 0x140483120 | MOBILeditForensic.exe.c:752187 | FUN_140483120]
 * Reconstructed: assignSqlVariantString (visitor arm: index 2 = std::string)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140483120(part2_detail::SqlValueVariant **dstHolder, MsvcStdString **srcHolder)
{
    part2_detail::SqlValueVariant *dst = *dstHolder;
    if (dst->index == 2) {
        FUN_14030e920(&dst->storage.str, *srcHolder);
        return;
    }
    FUN_14043b670(dst);
    dst->index = -1;
    MsvcStdString *src = *srcHolder;
    MsvcStdString *out = &(*dstHolder)->storage.str;
    memset(out, 0, sizeof(MsvcStdString));
    part2_detail::moveConstructStr(out, src);
    (*dstHolder)->index = 2;
}

/* [VA: 0x1404831b0 | MOBILeditForensic.exe.c:752223 | FUN_1404831b0]
 * Reconstructed: assignSqlVariantBlobVec (visitor arm: index 3 = std::vector<uint8_t>)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_1404831b0(part2_detail::SqlValueVariant **dstHolder, part2_detail::RawByteVec **srcHolder)
{
    part2_detail::SqlValueVariant *dst = *dstHolder;
    switch (dst->index) {
    case 4: {
        dst->index = -1;
        part2_detail::RawByteVec *src = *srcHolder;
        part2_detail::RawByteVec *out = &(*dstHolder)->storage.blob;
        uint8_t *b  = src->begin;
        uint8_t *e  = src->end;
        uint8_t *ce = src->capEnd;
        src->capEnd = nullptr;
        src->end    = nullptr;
        src->begin  = nullptr;
        out->begin  = b;
        out->end    = e;
        out->capEnd = ce;
        (*dstHolder)->index = 3;
        break;
    }
    default: {
        /* Note: Ghidra truncated switch table; active index 3 move-assigns RawByteVec,
         * other indices reset dst via FUN_14043b670 and move-construct index 3. */
        if (dst->index != 3) {
            FUN_14043b670(dst);
            dst->index = -1;
            part2_detail::RawByteVec *src = *srcHolder;
            part2_detail::RawByteVec *out = &(*dstHolder)->storage.blob;
            *out = *src;
            src->begin  = nullptr;
            src->end    = nullptr;
            src->capEnd = nullptr;
            (*dstHolder)->index = 3;
        } else {
            part2_detail::RawByteVec *src = *srcHolder;
            part2_detail::RawByteVec *out = &dst->storage.blob;
            if (out != src) {
                part2_detail::freeRawByteVec(out);
                *out = *src;
                src->begin  = nullptr;
                src->end    = nullptr;
                src->capEnd = nullptr;
            }
        }
        break;
    }
    }
}

/* [VA: 0x140483360 | MOBILeditForensic.exe.c:752286 | FUN_140483360]
 * Reconstructed: assignSqlVariantInt64 (visitor arm: index 0 = int64_t)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140483360(part2_detail::SqlValueVariant **dstHolder, const int64_t **srcHolder)
{
    part2_detail::SqlValueVariant *dst = *dstHolder;
    if (dst->index == 0) {
        dst->storage.i64 = **srcHolder;
        return;
    }
    FUN_14043b670(dst);
    dst->index = -1;
    (*dstHolder)->storage.i64 = **srcHolder;
    (*dstHolder)->index       = 0;
}

/* [VA: 0x140483470 | MOBILeditForensic.exe.c:752305 | FUN_140483470]
 * Reconstructed: tryEmplaceSqlRowMap
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlInsertResult *FUN_140483470(part2_detail::SqlRowMap *map,
                                             part2_detail::SqlInsertResult *outRes,
                                             MsvcStdString *key)
{
    part2_detail::SqlRowMapNode *head      = map->head;
    part2_detail::SqlRowMapNode *parentPos = head->parent;
    int32_t goLeft                         = 1;
    part2_detail::SqlRowMapNode *candidate = head;

    if (parentPos->isNil == 0) {
        const uint64_t keySize = key->size;
        const char *keyPtr     = part2_detail::strData(key);
        part2_detail::SqlRowMapNode *cur = parentPos;
        do {
            parentPos = cur;
            const uint64_t nodeKeySize = cur->key.size;
            const char *nodeKeyPtr     = part2_detail::strData(&cur->key);
            const size_t cmpLen        = static_cast<size_t>(
                (keySize < nodeKeySize) ? keySize : nodeKeySize);
            int cmp = memcmp(nodeKeyPtr, keyPtr, cmpLen);
            int8_t ord = 0;
            if (cmp == 0) {
                if (nodeKeySize < keySize) {
                    ord = -1;
                } else if (keySize < nodeKeySize) {
                    ord = 1;
                } else {
                    ord = 0;
                }
            } else {
                ord = (cmp < 0) ? -1 : 1;
            }

            if (ord >= 0) {
                goLeft    = 1;
                candidate = cur;
                cur       = cur->left;
            } else {
                goLeft = 0;
                cur    = cur->right;
            }
        } while (cur->isNil == 0);
    }

    if (candidate->isNil == 0 &&
        static_cast<char>(FUN_140439ee0(map, key, &candidate->key)) == '\0') {
        outRes->node     = candidate;
        outRes->inserted = false;
    } else {
        /* max_size == 0x7fffffffffffffff / 0x68 == 0x276276276276276 */
        if (map->size == 0x276276276276276ULL) {
            /* WARNING: Subroutine does not return */
            FUN_14010ca90();
        }
        auto *newNode = static_cast<part2_detail::SqlRowMapNode *>(
            FUN_140e361a4(sizeof(part2_detail::SqlRowMapNode)));
        memset(&newNode->key, 0, sizeof(MsvcStdString));
        part2_detail::moveConstructStr(&newNode->key, key);
        newNode->value.storage.i64 = 0;
        newNode->value.index       = 0;
        newNode->left              = head;
        newNode->parent            = head;
        newNode->right             = head;
        newNode->color             = 0;
        newNode->isNil             = 0;

        part2_detail::SqlTreeInsertPos insertPos{parentPos, goLeft, 0};
        outRes->node     = FUN_1404841c0(map, &insertPos, newNode);
        outRes->inserted = true;
    }
    return outRes;
}

/* [VA: 0x1404836b0 | MOBILeditForensic.exe.c:752421 | FUN_1404836b0]
 * Reconstructed: visitAssignSqlVariantIndex
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Note: MSVC std::_Visit_strategy<1>::_Visit2 jumptable (DAT_1404838f0) dispatching
 *   (variantIndex + 1) across 0: valueless (FUN_140483100), 1: int64 (FUN_140483360),
 *   2: double (FUN_140483050), 3: string (FUN_140483120), 4: blob (FUN_1404831b0),
 *   5: monostate (FUN_1404830c0).
 */
void FUN_1404836b0(int64_t variantIndexPlusOne,
                   part2_detail::SqlValueVariant **dstHolder,
                   void *srcVariantPtr)
{
    auto *srcVar = static_cast<part2_detail::SqlValueVariant *>(srcVariantPtr);
    switch (variantIndexPlusOne) {
    case 0:
        FUN_140483100(dstHolder);
        break;
    case 1: {
        const int64_t *p = &srcVar->storage.i64;
        FUN_140483360(dstHolder, &p);
        break;
    }
    case 2: {
        const double *p = &srcVar->storage.f64;
        FUN_140483050(dstHolder, &p);
        break;
    }
    case 3: {
        MsvcStdString *p = &srcVar->storage.str;
        FUN_140483120(dstHolder, &p);
        break;
    }
    case 4: {
        part2_detail::RawByteVec *p = &srcVar->storage.blob;
        FUN_1404831b0(dstHolder, &p);
        break;
    }
    case 5:
        FUN_1404830c0(dstHolder);
        break;
    default:
        break;
    }
}

/* [VA: 0x140483b10 | MOBILeditForensic.exe.c:752432 | FUN_140483b10]
 * Reconstructed: makeUniqueSqliteHandleBox
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqliteHandleBox **FUN_140483b10(part2_detail::SqliteHandleBox **outPtr)
{
    auto *box = static_cast<part2_detail::SqliteHandleBox *>(
        FUN_140e361a4(sizeof(part2_detail::SqliteHandleBox)));
    if (box != nullptr) {
        box->db = nullptr;
        *outPtr = box;
        return outPtr;
    }
    *outPtr = nullptr;
    return outPtr;
}

/* [VA: 0x140483bc0 | MOBILeditForensic.exe.c:752449 | FUN_140483bc0]
 * Reconstructed: constructSqlRowMap1
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlRowMap *FUN_140483bc0(part2_detail::SqlRowMap *map)
{
    map->head = nullptr;
    map->size = 0;
    auto *head = static_cast<part2_detail::SqlRowMapNode *>(
        FUN_140e361a4(sizeof(part2_detail::SqlRowMapNode)));
    head->left   = head;
    head->parent = head;
    head->right  = head;
    head->color  = 1;
    head->isNil  = 1;
    map->head    = head;
    return map;
}

/* [VA: 0x140483c00 | MOBILeditForensic.exe.c:752467 | FUN_140483c00]
 * Reconstructed: allocateSqlRowMapNodeGuard
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlRowNodeAllocGuard *FUN_140483c00(part2_detail::SqlRowNodeAllocGuard *guard,
                                                  void *allocPtr)
{
    guard->allocPtr = allocPtr;
    guard->node     = nullptr;
    guard->node     = static_cast<part2_detail::SqlRowMapNode *>(
        FUN_140e361a4(sizeof(part2_detail::SqlRowMapNode)));
    return guard;
}

/* [VA: 0x140483c40 | MOBILeditForensic.exe.c:752481 | FUN_140483c40]
 * Reconstructed: constructSqlRowMap2
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlRowMap *FUN_140483c40(part2_detail::SqlRowMap *map)
{
    map->head = nullptr;
    map->size = 0;
    auto *head = static_cast<part2_detail::SqlRowMapNode *>(
        FUN_140e361a4(sizeof(part2_detail::SqlRowMapNode)));
    head->left   = head;
    head->parent = head;
    head->right  = head;
    head->color  = 1;
    head->isNil  = 1;
    map->head    = head;
    return map;
}

/* [VA: 0x140483c90 | MOBILeditForensic.exe.c:752499 | FUN_140483c90]
 * Reconstructed: constructInMemorySqliteDb
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::InMemorySqliteDb *FUN_140483c90(part2_detail::InMemorySqliteDb *self,
                                              void **sourceSharedPair,
                                              part2_detail::SqliteHandleBox **dbUniqueBox)
{
    self->sourceObj     = sourceSharedPair[0];
    self->sourceCtrl    = static_cast<part2_detail::MsvcRefCountBase *>(sourceSharedPair[1]);
    sourceSharedPair[1] = nullptr;
    sourceSharedPair[0] = nullptr;

    part2_detail::SqliteHandleBox *box = *dbUniqueBox;
    *dbUniqueBox = nullptr;
    self->dbBox  = box;

    /* Clean up moved-from sourceSharedPair / dbUniqueBox (no-op after move) */
    part2_detail::releaseRefCount(
        static_cast<part2_detail::MsvcRefCountBase *>(sourceSharedPair[1]));
    if (*dbUniqueBox != nullptr) {
        sqlite3_close((*dbUniqueBox)->db);
        thunk_FUN_140e3676c(*dbUniqueBox);
    }
    return self;
}

/* [VA: 0x140483d40 | MOBILeditForensic.exe.c:752548 | FUN_140483d40]
 * Reconstructed: constructEmptyInMemorySqliteDb
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::InMemorySqliteDb *FUN_140483d40(part2_detail::InMemorySqliteDb *self,
                                              void **sourceSharedPair)
{
    void *movedPair[2] = {sourceSharedPair[0], sourceSharedPair[1]};
    sourceSharedPair[1] = nullptr;
    sourceSharedPair[0] = nullptr;
    part2_detail::SqliteHandleBox *nullBox = nullptr;
    FUN_140483c90(self, movedPair, &nullBox);

    part2_detail::releaseRefCount(
        static_cast<part2_detail::MsvcRefCountBase *>(sourceSharedPair[1]));
    return self;
}

/* [VA: 0x140483df0 | MOBILeditForensic.exe.c:752591 | FUN_140483df0]
 * Reconstructed: destroySqlRowNodeAllocGuard
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140483df0(part2_detail::SqlRowNodeAllocGuard *guard)
{
    if (guard->node != nullptr) {
        FUN_140436c80(&guard->node->key);
    }
    if (guard->node != nullptr) {
        thunk_FUN_140e3676c(guard->node);
    }
}

/* [VA: 0x140483e50 | MOBILeditForensic.exe.c:752606 | FUN_140483e50]
 * Reconstructed: destroyUniqueSqliteHandleBox
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140483e50(part2_detail::SqliteHandleBox **boxPtr)
{
    part2_detail::SqliteHandleBox *box = *boxPtr;
    if (box != nullptr) {
        sqlite3_close(box->db);
        thunk_FUN_140e3676c(box);
    }
}

/* [VA: 0x140483e80 | MOBILeditForensic.exe.c:752622 | FUN_140483e80]
 * Reconstructed: destroyInMemorySqliteDb
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140483e80(part2_detail::InMemorySqliteDb *self)
{
    if (self->dbBox != nullptr) {
        sqlite3_close(self->dbBox->db);
        thunk_FUN_140e3676c(self->dbBox);
    }
    part2_detail::releaseRefCount(self->sourceCtrl);
}

/* [VA: 0x140483f00 | MOBILeditForensic.exe.c:752661 | FUN_140483f00]
 * Reconstructed: moveAssignSqlValueVariant1
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlValueVariant *FUN_140483f00(part2_detail::SqlValueVariant *dst,
                                             part2_detail::SqlValueVariant *src)
{
    part2_detail::SqlValueVariant *dstPtr = dst;
    FUN_1404836b0(static_cast<int64_t>(src->index) + 1, &dstPtr, src);
    return dst;
}

/* [VA: 0x140483f30 | MOBILeditForensic.exe.c:752670 | FUN_140483f30]
 * Reconstructed: moveAssignSqlValueVariant2
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlValueVariant *FUN_140483f30(part2_detail::SqlValueVariant *dst,
                                             part2_detail::SqlValueVariant *src)
{
    part2_detail::SqlValueVariant *dstPtr = dst;
    FUN_1404836b0(static_cast<int64_t>(src->index) + 1, &dstPtr, src);
    return dst;
}

/* [VA: 0x140483f60 | MOBILeditForensic.exe.c:752679 | FUN_140483f60]
 * Reconstructed: moveAssignRawByteVector
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::RawByteVec *FUN_140483f60(part2_detail::RawByteVec *dst,
                                        part2_detail::RawByteVec *src)
{
    if (dst != src) {
        part2_detail::freeRawByteVec(dst);
        dst->begin  = src->begin;
        dst->end    = src->end;
        dst->capEnd = src->capEnd;
        src->begin  = nullptr;
        src->end    = nullptr;
        src->capEnd = nullptr;
    }
    return dst;
}

/* [VA: 0x140484000 | MOBILeditForensic.exe.c:752712 | FUN_140484000]
 * Reconstructed: sqlRowMapOperatorIndexRvalue
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlValueVariant *FUN_140484000(part2_detail::SqlRowMap *map, MsvcStdString *key)
{
    part2_detail::SqlInsertResult res{};
    FUN_140483470(map, &res, key);
    return &res.node->value;
}

/* [VA: 0x140484040 | MOBILeditForensic.exe.c:752724 | FUN_140484040]
 * Reconstructed: invokeRowStdFunctionCallback
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140484040(void *stdFuncObj, void *argVal)
{
    /* MSVC std::function<void(...)>: callable pointer at +0x38 (_Mystorage._Ptrs[7]) */
    auto **slots = static_cast<void ***>(stdFuncObj);
    void **impl  = slots[7];
    void *argSlot[3] = {argVal, nullptr, nullptr};
    if (impl != nullptr) {
        using DoCallFn = void (*)(void *, void **);
        auto **vft = reinterpret_cast<DoCallFn *>(*impl);
        vft[2](impl, argSlot); /* vft[2] (+0x10) = _Do_call */
        return;
    }
    /* WARNING: Subroutine does not return */
    std::_Xbad_function_call();
}

/* [VA: 0x140484070 | MOBILeditForensic.exe.c:752742 | FUN_140484070]
 * Reconstructed: sqliteHandleBoxDeleterCall
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140484070(void * /*deleterSelf*/, part2_detail::SqliteHandleBox *box)
{
    if (box != nullptr) {
        sqlite3_close(box->db);
        thunk_FUN_140e3676c(box);
    }
}

/* [FID Helper | MOBILeditForensic.exe.c:752754] */
/* Reconstructed: sqliteHandleBoxScalarDeletingDtor
 * Note: Ghidra FID misidentified this 2-instruction destructor (`sqlite3_close(*this);
 *   if (flags & 1) operator delete(this);`) as Concurrency::...::CancellationBeaconNode.
 */
void *sqliteHandleBoxScalarDeletingDtor(part2_detail::SqliteHandleBox *self, uint32_t flags)
{
    sqlite3_close(self->db);
    if ((flags & 1U) != 0) {
        thunk_FUN_140e3676c(self);
    }
    return self;
}

/* [VA: 0x1404840e0 | MOBILeditForensic.exe.c:752775 | FUN_1404840e0]
 * Reconstructed: allocateSqlRowMapHeadNode
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_1404840e0(part2_detail::SqlRowMap *map)
{
    auto *head = static_cast<part2_detail::SqlRowMapNode *>(
        FUN_140e361a4(sizeof(part2_detail::SqlRowMapNode)));
    head->left   = head;
    head->parent = head;
    head->right  = head;
    head->color  = 1;
    head->isNil  = 1;
    map->head    = head;
}

/* [VA: 0x140484110 | MOBILeditForensic.exe.c:752791 | FUN_140484110]
 * Reconstructed: visitAssignSqlVariantVoid
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140484110(part2_detail::SqlValueVariant *dst, part2_detail::SqlValueVariant *src)
{
    part2_detail::SqlValueVariant *dstPtr = dst;
    FUN_1404836b0(static_cast<int64_t>(src->index) + 1, &dstPtr, src);
}

/* [VA: 0x140484140 | MOBILeditForensic.exe.c:752800 | FUN_140484140]
 * Reconstructed: checkSqlRowMapMaxSize
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140484140(const part2_detail::SqlRowMap *map)
{
    if (map->size != 0x276276276276276ULL) {
        return;
    }
    /* WARNING: Subroutine does not return */
    FUN_14010ca90();
}

/* [VA: 0x1404841c0 | MOBILeditForensic.exe.c:752812 | FUN_1404841c0]
 * Reconstructed: insertNodeAndRebalanceSqlRowMap (MSVC std::_Tree_val::_Insert_node)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlRowMapNode *FUN_1404841c0(part2_detail::SqlRowMap *map,
                                           const part2_detail::SqlTreeInsertPos *pos,
                                           part2_detail::SqlRowMapNode *newNode)
{
    map->size += 1;
    part2_detail::SqlRowMapNode *head      = map->head;
    part2_detail::SqlRowMapNode * attachTo = pos->parent;
    newNode->parent = attachTo;

    if (attachTo == head) {
        head->left      = newNode;
        head->parent    = newNode;
        head->right     = newNode;
        newNode->color  = 1; /* Black root */
        return newNode;
    }

    if (pos->goLeft == 0) {
        attachTo->right = newNode;
        if (attachTo == head->right) {
            head->right = newNode;
        }
    } else {
        attachTo->left = newNode;
        if (attachTo == head->left) {
            head->left = newNode;
        }
    }

    part2_detail::SqlRowMapNode *cur = newNode;
    while (cur->parent->color == 0) {
        part2_detail::SqlRowMapNode *parentNode = cur->parent;
        part2_detail::SqlRowMapNode *grandNode  = parentNode->parent;
        if (parentNode == grandNode->left) {
            part2_detail::SqlRowMapNode *uncle = grandNode->right;
            if (uncle->color == 0) {
                parentNode->color = 1;
                uncle->color      = 1;
                grandNode->color  = 0;
                cur               = grandNode;
            } else {
                if (cur == parentNode->right) {
                    /* Left rotate around parentNode */
                    part2_detail::SqlRowMapNode *pivot = parentNode->right;
                    parentNode->right = pivot->left;
                    if (pivot->left->isNil == 0) {
                        pivot->left->parent = parentNode;
                    }
                    pivot->parent = parentNode->parent;
                    if (parentNode == map->head->parent) {
                        map->head->parent = pivot;
                    } else if (parentNode == parentNode->parent->left) {
                        parentNode->parent->left = pivot;
                    } else {
                        parentNode->parent->right = pivot;
                    }
                    pivot->left        = parentNode;
                    parentNode->parent = pivot;
                    cur                = parentNode;
                }
                cur->parent->color         = 1;
                cur->parent->parent->color = 0;
                /* Right rotate around cur->parent->parent */
                part2_detail::SqlRowMapNode *g     = cur->parent->parent;
                part2_detail::SqlRowMapNode *pivot = g->left;
                g->left = pivot->right;
                if (pivot->right->isNil == 0) {
                    pivot->right->parent = g;
                }
                pivot->parent = g->parent;
                if (g == map->head->parent) {
                    map->head->parent = pivot;
                } else if (g == g->parent->right) {
                    g->parent->right = pivot;
                } else {
                    g->parent->left = pivot;
                }
                pivot->right = g;
                g->parent    = pivot;
            }
        } else {
            part2_detail::SqlRowMapNode *uncle = grandNode->left;
            if (uncle->color == 0) {
                parentNode->color = 1;
                uncle->color      = 1;
                grandNode->color  = 0;
                cur               = grandNode;
            } else {
                if (cur == parentNode->left) {
                    /* Right rotate around parentNode */
                    part2_detail::SqlRowMapNode *pivot = parentNode->left;
                    parentNode->left = pivot->right;
                    if (pivot->right->isNil == 0) {
                        pivot->right->parent = parentNode;
                    }
                    pivot->parent = parentNode->parent;
                    if (parentNode == map->head->parent) {
                        map->head->parent = pivot;
                    } else if (parentNode == parentNode->parent->right) {
                        parentNode->parent->right = pivot;
                    } else {
                        parentNode->parent->left = pivot;
                    }
                    pivot->right       = parentNode;
                    parentNode->parent = pivot;
                    cur                = parentNode;
                }
                cur->parent->color         = 1;
                cur->parent->parent->color = 0;
                /* Left rotate around cur->parent->parent */
                part2_detail::SqlRowMapNode *g     = cur->parent->parent;
                part2_detail::SqlRowMapNode *pivot = g->right;
                g->right = pivot->left;
                if (pivot->left->isNil == 0) {
                    pivot->left->parent = g;
                }
                pivot->parent = g->parent;
                if (g == map->head->parent) {
                    map->head->parent = pivot;
                } else if (g == g->parent->left) {
                    g->parent->left = pivot;
                } else {
                    g->parent->right = pivot;
                }
                pivot->left = g;
                g->parent   = pivot;
            }
        }
    }
    head->parent->color = 1;
    return newNode;
}

/* [VA: 0x140484480 | MOBILeditForensic.exe.c:752976 | FUN_140484480]
 * Reconstructed: destroySqlValueVariant
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140484480(part2_detail::SqlValueVariant *val)
{
    FUN_14043b670(val);
    val->index = -1;
}

/* [VA: 0x140484540 | MOBILeditForensic.exe.c:752986 | FUN_140484540]
 * Reconstructed: executeSqliteQueryWithRowCallback
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Note: Takes std::function<void(uint64_t, const SqlRowMap &)> by value in rowCallback[8]
 *   (callable ptr at rowCallback[7]; vft[2] (+0x10) = _Do_call, vft[4] (+0x20) = _Delete_this).
 */
bool FUN_140484540(part2_detail::InMemorySqliteDb *self, const MsvcStdString *sqlQuery,
                   void **rowCallback, int64_t userCtx)
{
    auto destroyCallback = [&]() {
        void **impl = static_cast<void **>(rowCallback[7]);
        if (impl != nullptr) {
            using DeleteThisFn = void (*)(void *, bool);
            auto **vft = reinterpret_cast<DeleteThisFn *>(*impl);
            vft[4](impl, static_cast<void *>(impl) != static_cast<void *>(rowCallback));
            rowCallback[7] = nullptr;
        }
    };

    if (self->dbBox == nullptr || self->dbBox->db == nullptr) {
        destroyCallback();
        return false;
    }

    const char *sqlPtr  = part2_detail::strData(sqlQuery);
    const int   sqlLen  = static_cast<int>(sqlQuery->size);
    sqlite3_stmt *stmt  = nullptr;
    const char *pzTail  = nullptr;
    if (sqlite3_prepare_v2(self->dbBox->db, sqlPtr, sqlLen, &stmt, &pzTail) == 0) {
        int colCount = sqlite3_column_count(stmt);
        if (colCount <= 0) {
            sqlite3_finalize(stmt);
            destroyCallback();
            return false;
        }
        if (colCount > 0) {
            int stepRc = sqlite3_step(stmt);
            while (true) {
                /* SQLITE_ROW == 100, SQLITE_DONE == 101 */
                if (stepRc != 100) {
                    sqlite3_finalize(stmt);
                    destroyCallback();
                    return (stepRc == 101);
                }

                part2_detail::SqlRowMap rowMap{};
                rowMap.head = static_cast<part2_detail::SqlRowMapNode *>(
                    FUN_140e361a4(sizeof(part2_detail::SqlRowMapNode)));
                rowMap.size         = 0;
                rowMap.head->left   = rowMap.head;
                rowMap.head->parent = rowMap.head;
                rowMap.head->right  = rowMap.head;
                rowMap.head->color  = 1;
                rowMap.head->isNil  = 1;

                for (int col = 0; col < colCount; ++col) {
                    part2_detail::SqlValueVariant colVal{};
                    FUN_140484d70(&colVal, stmt, col);

                    const char *colName = sqlite3_column_name(stmt, col);
                    if (!colName) colName = "";
                    MsvcStdString colNameStr{};
                    memset(&colNameStr, 0, sizeof(colNameStr));
                    FUN_1400ff800(&colNameStr, colName, strlen(colName));

                    part2_detail::SqlInsertResult insRes{};
                    FUN_140483470(&rowMap, &insRes, &colNameStr);
                    part2_detail::SqlValueVariant *dstSlot = &insRes.node->value;
                    FUN_1404836b0(static_cast<int64_t>(colVal.index) + 1, &dstSlot, &colVal);

                    part2_detail::freeStrHeap(&colNameStr);
                    FUN_14043b670(&colVal);
                }

                void **impl = static_cast<void **>(rowCallback[7]);
                if (impl == nullptr) {
                    /* WARNING: Subroutine does not return */
                    std::_Xbad_function_call();
                }
                int64_t ctxCopy = userCtx;
                using DoCallRowFn = void (*)(void *, int64_t *, part2_detail::SqlRowMap *);
                auto **vft = reinterpret_cast<DoCallRowFn *>(*impl);
                vft[2](impl, &ctxCopy, &rowMap);

                /* Destroy rowMap rb-tree nodes */
                part2_detail::SqlRowMapNode *root = rowMap.head->parent;
                while (root->isNil == 0) {
                    FUN_1404219c0(&rowMap, &rowMap, root->right);
                    part2_detail::SqlRowMapNode *leftChild = root->left;
                    FUN_140436c80(&root->key);
                    thunk_FUN_140e3676c(root);
                    root = leftChild;
                }
                thunk_FUN_140e3676c(rowMap.head);

                stepRc = sqlite3_step(stmt);
            }
        }
    }

    destroyCallback();
    return false;
}

/* [VA: 0x140484800 | MOBILeditForensic.exe.c:753119 | FUN_140484800]
 * Reconstructed: openSqliteDbFromVirtualFile
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::InMemorySqliteDb *FUN_140484800(part2_detail::InMemorySqliteDb *outDb,
                                              void **fileProviderSharedPtr,
                                              const void *dbPathArg)
{
    MsvcStdString fileData{};
    part2_detail::initEmptyStr(&fileData);

    /* Call fileProvider->readFile(dbPathArg, &fileData) at vft[2] (+0x10) */
    void *providerObj = fileProviderSharedPtr[0];
    auto *ctrl = static_cast<part2_detail::MsvcRefCountBase *>(fileProviderSharedPtr[1]);
    using ReadFileFn = char (*)(void *, const void *, MsvcStdString *);
    auto **providerVft = *reinterpret_cast<ReadFileFn **>(providerObj);
    char ok = providerVft[2](providerObj, dbPathArg, &fileData);

    if (ok == '\0') {
        part2_detail::SqliteHandleBox *nullBox = nullptr;
        part2_detail::retainRefCount(ctrl);
        void *sharedCopy[2] = {providerObj, ctrl};
        FUN_140483c90(outDb, sharedCopy, &nullBox);
        part2_detail::freeStrHeap(&fileData);
        part2_detail::releaseRefCount(ctrl);
    } else {
        part2_detail::retainRefCount(ctrl);
        void *sharedCopy[2] = {providerObj, ctrl};
        FUN_140484a00(outDb, sharedCopy, &fileData);
        part2_detail::freeStrHeap(&fileData);
        part2_detail::releaseRefCount(ctrl);
    }
    return outDb;
}

/* [VA: 0x140484a00 | MOBILeditForensic.exe.c:753239 | FUN_140484a00]
 * Reconstructed: openSqliteDbFromMemoryBytes
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::InMemorySqliteDb *FUN_140484a00(part2_detail::InMemorySqliteDb *outDb,
                                              void *sourceSharedPtr,
                                              const MsvcStdString *rawDbBytes)
{
    void **srcPair = static_cast<void **>(sourceSharedPtr);
    auto *srcCtrl  = static_cast<part2_detail::MsvcRefCountBase *>(srcPair[1]);

    part2_detail::SqliteHandleBox *dbBox = nullptr;
    auto *allocBox = static_cast<part2_detail::SqliteHandleBox *>(
        FUN_140e361a4(sizeof(part2_detail::SqliteHandleBox)));
    if (allocBox != nullptr) {
        allocBox->db = nullptr;
        dbBox        = allocBox;
    }

    const uint64_t dbSize = rawDbBytes->size;
    auto *sqliteBuf = (dbBox != nullptr && dbSize <= 0x7fffffffULL)
        ? static_cast<uint8_t *>(sqlite3_malloc(static_cast<int>(dbSize)))
        : nullptr;
    if (sqliteBuf == nullptr) {
        part2_detail::retainRefCount(srcCtrl);
        void *copyPair[2] = {srcPair[0], srcPair[1]};
        part2_detail::SqliteHandleBox *nullBox = nullptr;
        FUN_140483c90(outDb, copyPair, &nullBox);
        if (dbBox != nullptr) {
            sqlite3_close(dbBox->db);
            thunk_FUN_140e3676c(dbBox);
        }
        part2_detail::releaseRefCount(srcCtrl);
        return outDb;
    }

    memcpy(sqliteBuf, part2_detail::strData(rawDbBytes), static_cast<size_t>(dbSize));
    if (sqlite3_open(":memory:", &dbBox->db) == 0) {
        /* Patch WAL mode bytes (+0x12/+0x13 = 0x01, 0x01) on "SQLite format 3" header
         * so sqlite3_deserialize can open WAL-flagged DB images in ":memory:". */
        if (static_cast<int64_t>(dbSize) > 0x13 &&
            memcmp(sqliteBuf, "SQLite format 3", 0x0f) == 0) {
            *reinterpret_cast<uint16_t *>(sqliteBuf + 0x12) = 0x0101;
        }
        /* SQLITE_DESERIALIZE_FREEONCLOSE (1) | SQLITE_DESERIALIZE_RESIZEABLE (2) == 3 */
        int rc = sqlite3_deserialize(dbBox->db, "main", sqliteBuf,
                                     static_cast<int64_t>(dbSize),
                                     static_cast<int64_t>(dbSize), 3U);
        if (rc == 0) {
            part2_detail::retainRefCount(srcCtrl);
            void *copyPair[2] = {srcPair[0], srcPair[1]};
            part2_detail::SqliteHandleBox *ownedBox = dbBox;
            FUN_140483c90(outDb, copyPair, &ownedBox);
            FUN_140436dd0(reinterpret_cast<int64_t>(sourceSharedPtr));
            return outDb;
        }
        /* SQLITE_DESERIALIZE_FREEONCLOSE takes ownership of sqliteBuf even on error */
        part2_detail::retainRefCount(srcCtrl);
        void *copyPair[2] = {srcPair[0], srcPair[1]};
        part2_detail::SqliteHandleBox *nullBox = nullptr;
        FUN_140483c90(outDb, copyPair, &nullBox);
    } else {
        sqlite3_free(sqliteBuf);
        part2_detail::retainRefCount(srcCtrl);
        void *copyPair[2] = {srcPair[0], srcPair[1]};
        part2_detail::SqliteHandleBox *nullBox = nullptr;
        FUN_140483c90(outDb, copyPair, &nullBox);
        if (dbBox == nullptr) {
            FUN_140436dd0(reinterpret_cast<int64_t>(sourceSharedPtr));
            return outDb;
        }
    }

    sqlite3_close(dbBox->db);
    thunk_FUN_140e3676c(dbBox);
    FUN_140436dd0(reinterpret_cast<int64_t>(sourceSharedPtr));
    return outDb;
}

/* [VA: 0x140484c70 | MOBILeditForensic.exe.c:753361 | FUN_140484c70]
 * Reconstructed: isSqliteDbOpen
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
bool FUN_140484c70(const part2_detail::InMemorySqliteDb *self)
{
    return (self->dbBox != nullptr) && (self->dbBox->db != nullptr);
}

/* [VA: 0x140484c90 | MOBILeditForensic.exe.c:753377 | FUN_140484c90]
 * Reconstructed: getSqliteErrorMessage
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_140484c90(const part2_detail::InMemorySqliteDb *self, MsvcStdString *outErr)
{
    if (self->dbBox != nullptr && self->dbBox->db != nullptr) {
        const char *msg = sqlite3_errmsg(self->dbBox->db);
        memset(outErr, 0, sizeof(MsvcStdString));
        FUN_1400ff800(outErr, msg, strlen(msg));
        return outErr;
    }
    /* Inline SSO literal: "DB not opened" (13 bytes: 0x6f20746f6e204244, 0x656e6570, 'd') */
    part2_detail::initEmptyStr(outErr);
    memcpy(outErr->u.inline_buf, "DB not opened", 14);
    outErr->size     = 13;
    outErr->capacity = 0x0f;
    return outErr;
}

/* [VA: 0x140484d70 | MOBILeditForensic.exe.c:753410 | FUN_140484d70]
 * Reconstructed: readSqliteColumnValueVariant
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::SqlValueVariant *FUN_140484d70(part2_detail::SqlValueVariant *outVal,
                                             sqlite3_stmt *stmt, int colIdx)
{
    const int colType = sqlite3_column_type(stmt, colIdx);
    if (colType == 1) { /* SQLITE_INTEGER */
        outVal->storage.i64 = sqlite3_column_int64(stmt, colIdx);
        outVal->index       = 0;
    } else if (colType == 2) { /* SQLITE_FLOAT */
        outVal->storage.f64 = sqlite3_column_double(stmt, colIdx);
        outVal->index       = 1;
    } else if (colType == 3) { /* SQLITE_TEXT */
        const char *txt = reinterpret_cast<const char *>(sqlite3_column_text(stmt, colIdx));
        MsvcStdString tmp{};
        memset(&tmp, 0, sizeof(tmp));
        FUN_1400ff800(&tmp, txt, strlen(txt));
        outVal->storage.str = tmp;
        outVal->index       = 2;
    } else if (colType == 4) { /* SQLITE_BLOB */
        int byteLen         = sqlite3_column_bytes(stmt, colIdx);
        const void *blobEnd = static_cast<const uint8_t *>(sqlite3_column_blob(stmt, colIdx)) + byteLen;
        const void *blobBeg = sqlite3_column_blob(stmt, colIdx);
        uint64_t size = static_cast<uint64_t>(
            static_cast<const uint8_t *>(blobEnd) - static_cast<const uint8_t *>(blobBeg));
        uint8_t *dst    = nullptr;
        uint8_t *dstEnd = nullptr;
        if (size != 0) {
            if (size > 0x7fffffffffffffffULL) {
                /* WARNING: Subroutine does not return */
                FUN_1400e35b0();
            }
            if (size < 0x1000) {
                dst = static_cast<uint8_t *>(FUN_140e361a4(static_cast<size_t>(size)));
            } else {
                if (size + 0x27 <= size) {
                    /* WARNING: Subroutine does not return */
                    FUN_1400eab20();
                }
                uintptr_t raw = reinterpret_cast<uintptr_t>(
                    FUN_140e361a4(static_cast<size_t>(size + 0x27)));
                if (raw == 0) {
                    /* WARNING: Subroutine does not return */
                    _invalid_parameter_noinfo_noreturn();
                }
                dst = reinterpret_cast<uint8_t *>((raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1f));
                *(reinterpret_cast<uintptr_t *>(dst) - 1) = raw;
            }
            dstEnd = dst + size;
            memmove(dst, blobBeg, static_cast<size_t>(size));
        }
        outVal->storage.blob.begin  = dst;
        outVal->storage.blob.end    = dstEnd;
        outVal->storage.blob.capEnd = dstEnd;
        outVal->index               = 3;
    } else { /* SQLITE_NULL (5) or default -> int64(0) in this build */
        outVal->storage.i64 = 0;
        outVal->index       = 0;
    }
    return outVal;
}

/* ============================================================================
 * SECTION 3: STL Format & OpenSSL Crypto Helpers (#196..#219)
 * ============================================================================ */

/* [VA: 0x140484ff0 | MOBILeditForensic.exe.c:753505 | FUN_140484ff0]
 * Reconstructed: constructStringFromPtrRange
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_140484ff0(MsvcStdString *outStr, const void *first, const void *last)
{
    part2_detail::initEmptyStr(outStr);
    if (first == last) {
        return outStr;
    }
    const uint64_t size = static_cast<uint64_t>(
        static_cast<const uint8_t *>(last) - static_cast<const uint8_t *>(first));
    if (size > 0x7fffffffffffffffULL) {
        /* WARNING: Subroutine does not return */
        FUN_1400e7ad0();
    }
    uint64_t cap = 0x0f;
    if (size >= 0x10) {
        cap = size | 0x0fULL;
        char *heapBuf = nullptr;
        if (cap < 0x8000000000000000ULL) {
            if (cap < 0x16) {
                cap = 0x16;
            }
            uint64_t allocBytes = cap + 1;
            if (allocBytes != 0) {
                if (allocBytes > 0xfff) {
                    if (cap + 0x28 <= allocBytes) {
                        /* WARNING: Subroutine does not return */
                        FUN_1400eab20();
                    }
                    uintptr_t raw = reinterpret_cast<uintptr_t>(
                        FUN_140e361a4(static_cast<size_t>(cap + 0x28)));
                    if (raw == 0) {
                        /* WARNING: Subroutine does not return */
                        _invalid_parameter_noinfo_noreturn();
                    }
                    heapBuf = reinterpret_cast<char *>(
                        (raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1f));
                    *(reinterpret_cast<uintptr_t *>(heapBuf) - 1) = raw;
                } else {
                    heapBuf = static_cast<char *>(
                        FUN_140e361a4(static_cast<size_t>(allocBytes)));
                }
            }
        } else {
            cap = 0x7fffffffffffffffULL;
            uintptr_t raw = reinterpret_cast<uintptr_t>(
                FUN_140e361a4(static_cast<size_t>(0x8000000000000027ULL)));
            if (raw == 0) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            heapBuf = reinterpret_cast<char *>((raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1f));
            *(reinterpret_cast<uintptr_t *>(heapBuf) - 1) = raw;
        }
        outStr->u.heap_ptr = heapBuf;
        outStr->capacity = cap;
    }
    char *dst = part2_detail::strData(outStr);
    memmove(dst, first, static_cast<size_t>(size));
    outStr->size = size;
    dst[size]    = '\0';
    return outStr;
}

/* [VA: 0x140485120 | MOBILeditForensic.exe.c:753577 | FUN_140485120]
 * Reconstructed: constructStringFromIteratorCount
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140485120(MsvcStdString *outStr, const void *first, const void * /*last*/, uint64_t count)
{
    outStr->capacity = 0x0f;
    outStr->size     = 0;
    if (count > 0x7fffffffffffffffULL) {
        /* WARNING: Subroutine does not return */
        FUN_1400e7ad0();
    }
    char *dst = outStr->u.inline_buf;
    if (count >= 0x10) {
        uint64_t cap  = count | 0x0fULL;
        char *heapBuf = nullptr;
        if (cap < 0x8000000000000000ULL) {
            if (cap < 0x16) {
                cap = 0x16;
            }
            uint64_t allocBytes = cap + 1;
            if (allocBytes != 0) {
                if (allocBytes > 0xfff) {
                    if (cap + 0x28 <= allocBytes) {
                        /* WARNING: Subroutine does not return */
                        FUN_1400eab20();
                    }
                    uintptr_t raw = reinterpret_cast<uintptr_t>(
                        FUN_140e361a4(static_cast<size_t>(cap + 0x28)));
                    if (raw == 0) {
                        /* WARNING: Subroutine does not return */
                        _invalid_parameter_noinfo_noreturn();
                    }
                    heapBuf = reinterpret_cast<char *>(
                        (raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1f));
                    *(reinterpret_cast<uintptr_t *>(heapBuf) - 1) = raw;
                } else {
                    heapBuf = static_cast<char *>(
                        FUN_140e361a4(static_cast<size_t>(allocBytes)));
                }
            }
        } else {
            cap = 0x7fffffffffffffffULL;
            uintptr_t raw = reinterpret_cast<uintptr_t>(
                FUN_140e361a4(static_cast<size_t>(0x8000000000000027ULL)));
            if (raw == 0) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            heapBuf = reinterpret_cast<char *>((raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1f));
            *(reinterpret_cast<uintptr_t *>(heapBuf) - 1) = raw;
        }
        outStr->u.heap_ptr = heapBuf;
        outStr->capacity = cap;
        if (cap > 0x0f) {
            dst = heapBuf;
        }
    }
    memmove(dst, first, static_cast<size_t>(count));
    outStr->size = count;
    dst[count]   = '\0';
}

/* [VA: 0x140485240 | MOBILeditForensic.exe.c:753640 | FUN_140485240]
 * Reconstructed: copyNBytesUnchecked
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void *FUN_140485240(const void *src, size_t count, void *dst)
{
    memmove(dst, src, count);
    return static_cast<uint8_t *>(dst) + count;
}

/* [VA: 0x140485270 | MOBILeditForensic.exe.c:753649 | FUN_140485270]
 * Reconstructed: copyRangeBytesUnchecked
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void *FUN_140485270(const void *first, const void *last, void *dst)
{
    size_t len = static_cast<size_t>(
        static_cast<const uint8_t *>(last) - static_cast<const uint8_t *>(first));
    memmove(dst, first, len);
    return static_cast<uint8_t *>(dst) + len;
}

/* [VA: 0x140485390 | MOBILeditForensic.exe.c:753658 | FUN_140485390]
 * Reconstructed: storeFmtArgStore32 (MSVC std::_Format_arg_store 4-byte arg packer)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140485390(void *argStore, int64_t argIndex, uint8_t typeTag, const uint32_t *val)
{
    auto *indexArr = static_cast<uint64_t *>(argStore);
    uint64_t *slot = &indexArr[argIndex];
    uint64_t byteOff = *slot & 0x0fffffffffffffffULL;
    *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(argStore) + 0x10 + byteOff) = *val;
    *slot = (static_cast<uint64_t>(typeTag) << 60) | (*slot & 0x0fffffffffffffffULL);
    if (static_cast<uint64_t>(argIndex + 1) < 2ULL) {
        slot[1] = (byteOff + 4) & 0x0fffffffffffffffULL;
    }
}

/* [VA: 0x1404853f0 | MOBILeditForensic.exe.c:753676 | FUN_1404853f0]
 * Reconstructed: storeFmtArgStore64 (MSVC std::_Format_arg_store 8-byte arg packer)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_1404853f0(void *argStore, int64_t argIndex, uint8_t typeTag, const uint64_t *val)
{
    auto *indexArr = static_cast<uint64_t *>(argStore);
    uint64_t *slot = &indexArr[argIndex];
    uint64_t byteOff = *slot & 0x0fffffffffffffffULL;
    *reinterpret_cast<uint64_t *>(static_cast<uint8_t *>(argStore) + 0x10 + byteOff) = *val;
    *slot = (static_cast<uint64_t>(typeTag) << 60) | (*slot & 0x0fffffffffffffffULL);
    if (static_cast<uint64_t>(argIndex + 1) < 2ULL) {
        slot[1] = (byteOff + 8) & 0x0fffffffffffffffULL;
    }
}

/* [VA: 0x140485490 | MOBILeditForensic.exe.c:753694 | FUN_140485490]
 * Reconstructed: copyRangeReturnEndPtrOut
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void **FUN_140485490(void **outEndPtr, const void *first, const void *last, void *dst)
{
    size_t len = static_cast<size_t>(
        static_cast<const uint8_t *>(last) - static_cast<const uint8_t *>(first));
    memmove(dst, first, len);
    *outEndPtr = static_cast<uint8_t *>(dst) + len;
    return outEndPtr;
}

/* [VA: 0x140485500 | MOBILeditForensic.exe.c:753704 | FUN_140485500]
 * Reconstructed: vformatInt32AndUint64ToString (std::format(fmtView, int32, uint64))
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_140485500(MsvcStdString *outStr, const int64_t *fmtStringView,
                             const int32_t *arg0, const uint64_t *arg1)
{
    struct FmtArgStore2 {
        uint64_t desc[2];
        int32_t  v0;
        uint8_t  v1Bytes[12];
    } store{};
    store.v0 = *arg0;
    store.desc[0] = 0x1000000000000000ULL; /* tag 1 = int32, offset 0 */
    memcpy(store.v1Bytes, arg1, sizeof(uint64_t));
    store.desc[1] = 0x4000000000000004ULL; /* tag 4 = uint64, offset 4 */

    part2_detail::initEmptyStr(outStr);

    uint64_t estExtra = 0;
    for (uint64_t i = 0; i < 2; ++i) {
        uint8_t tag = static_cast<uint8_t>(store.desc[i] >> 60);
        if (tag == 0x0c) {
            uint64_t off = store.desc[i] & 0x0fffffffffffffffULL;
            estExtra += *reinterpret_cast<const uint64_t *>(store.v1Bytes + off + 4);
        } else if (tag == 0x0b) {
            estExtra += 0x20;
        } else {
            estExtra += 8;
        }
    }

    const uint64_t fmtLen = static_cast<uint64_t>(fmtStringView[1]);
    if (outStr->capacity < fmtLen + estExtra) {
        FUN_14030e560(outStr, fmtLen + estExtra);
        outStr->size = 0;
    }

    struct FmtIterBuffer {
        const void   *vftable;
        uint8_t      *bufPtr;
        int64_t       used;
        uint64_t      bufCap;
        MsvcStdString *target;
        uint8_t       inlineBuf[264];
    } iterBuf{};
    iterBuf.vftable = kFmtIteratorBufferVftable;
    iterBuf.bufPtr  = iterBuf.inlineBuf;
    iterBuf.used    = 0;
    iterBuf.bufCap  = 0x100;
    iterBuf.target  = outStr;

    struct FmtContext {
        int64_t        fmtPtr;
        int64_t        fmtLen;
        uint64_t       locale0;
        uint64_t       locale1;
        FmtIterBuffer *outIter;
        int64_t        numArgs;
        uint64_t      *argDescs;
        uint64_t       pad;
    } ctx{fmtStringView[0], fmtStringView[1], 0, 0, &iterBuf, 2, store.desc, 0};

    int64_t fmtViewCopy[2] = {fmtStringView[0], fmtStringView[1]};
    FUN_1404290e0(fmtViewCopy, &ctx);
    FUN_14043c350(reinterpret_cast<int64_t>(&iterBuf));
    iterBuf.vftable = kFmtIteratorBufferVftable;
    if (iterBuf.used != 0) {
        FUN_14043c350(reinterpret_cast<int64_t>(&iterBuf));
    }
    return outStr;
}

/* [VA: 0x140485730 | MOBILeditForensic.exe.c:753798 | FUN_140485730]
 * Reconstructed: makeFormatArgsInt32Uint64A
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
uint64_t *FUN_140485730(uint64_t *outStore, const uint32_t *arg0, const uint64_t *arg1)
{
    outStore[1] = 0;
    outStore[0] = 0;
    *reinterpret_cast<uint32_t *>(&outStore[2]) = *arg0;
    outStore[0] = 0x1000000000000000ULL;
    outStore[1] = 4;
    *reinterpret_cast<uint64_t *>(reinterpret_cast<uint8_t *>(outStore) + 0x14) = *arg1;
    outStore[1] = (outStore[1] & 0x0fffffffffffffffULL) | 0x4000000000000000ULL;
    return outStore;
}

/* [VA: 0x1404857c0 | MOBILeditForensic.exe.c:753814 | FUN_1404857c0]
 * Reconstructed: makeFormatArgsInt32Uint64B
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
uint64_t *FUN_1404857c0(uint64_t *outStore, const uint32_t *arg0, const uint64_t *arg1)
{
    outStore[1] = 0;
    outStore[0] = 0;
    *reinterpret_cast<uint32_t *>(&outStore[2]) = *arg0;
    outStore[0] = 0x1000000000000000ULL;
    outStore[1] = 4;
    *reinterpret_cast<uint64_t *>(reinterpret_cast<uint8_t *>(outStore) + 0x14) = *arg1;
    outStore[1] = (outStore[1] & 0x0fffffffffffffffULL) | 0x4000000000000000ULL;
    return outStore;
}

/* [VA: 0x140485810 | MOBILeditForensic.exe.c:753829 | FUN_140485810]
 * Reconstructed: destroyUniqueHandleWithCustomDeleter1
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140485810(void **guardPair)
{
    /* guardPair = { fnPtr, handle } (e.g. { EVP_CIPHER_CTX_free, ctx }) */
    if (guardPair[1] != nullptr) {
        auto fn = reinterpret_cast<void (*)(void *)>(guardPair[0]);
        fn(guardPair[1]);
    }
}

/* [VA: 0x140485830 | MOBILeditForensic.exe.c:753840 | FUN_140485830]
 * Reconstructed: destroyUniqueHandleWithCustomDeleter2
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140485830(void **guardPair)
{
    if (guardPair[1] != nullptr) {
        auto fn = reinterpret_cast<void (*)(void *)>(guardPair[0]);
        fn(guardPair[1]);
    }
}

/* [VA: 0x140485850 | MOBILeditForensic.exe.c:753851 | FUN_140485850]
 * Reconstructed: destroyUniqueHandleWithCustomDeleter3
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140485850(void **guardPair)
{
    if (guardPair[1] != nullptr) {
        auto fn = reinterpret_cast<void (*)(void *)>(guardPair[0]);
        fn(guardPair[1]);
    }
}

/* [VA: 0x1404858f0 | MOBILeditForensic.exe.c:753862 | FUN_1404858f0]
 * Reconstructed: decryptAesGcmOrCbcExpected (mode 0 = AES-GCM with trailing 16B tag, 1 = AES-CBC no pad)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::CryptoExpectedString *FUN_1404858f0(part2_detail::CryptoExpectedString *outRes,
                                                  int cipherMode,
                                                  const MsvcStdString *key,
                                                  const MsvcStdString *iv,
                                                  const MsvcStdString *ciphertextWithTag)
{
    auto makeErrLiteral = [&](const char *msg, size_t len) {
        MsvcStdString err{};
        memset(&err, 0, sizeof(err));
        FUN_1400ff800(&err, msg, len);
        FUN_140486900(outRes, &err);
        part2_detail::freeStrHeap(&err);
    };

    /* OPENSSL_INIT_ADD_ALL_CIPHERS == 4 */
    OPENSSL_init_crypto(4, nullptr);
    void *ctx = EVP_CIPHER_CTX_new();
    if (ctx == nullptr) {
        makeErrLiteral("EVP_CIPHER_CTX_new", 0x12);
        return outRes;
    }

    const auto *keyBytes = reinterpret_cast<const unsigned char *>(part2_detail::strData(key));
    const auto *ivBytes  = reinterpret_cast<const unsigned char *>(part2_detail::strData(iv));
    const auto *ctBytes  = reinterpret_cast<const unsigned char *>(
        part2_detail::strData(ciphertextWithTag));

    const void *evpCipher = nullptr;
    int payloadLen        = 0;

    if (cipherMode == 0) {
        if (key->size == 0x10) {
            evpCipher = EVP_aes_128_gcm();
        } else if (key->size == 0x18) {
            evpCipher = EVP_aes_192_gcm();
        } else if (key->size == 0x20) {
            evpCipher = EVP_aes_256_gcm();
        }
        payloadLen = (ciphertextWithTag->size < 0x10)
                         ? -1
                         : static_cast<int>(ciphertextWithTag->size) - 0x10;
    } else if (cipherMode == 1) {
        if (key->size == 0x10) {
            evpCipher = EVP_aes_128_cbc();
        } else if (key->size == 0x18) {
            evpCipher = EVP_aes_192_cbc();
        } else if (key->size == 0x20) {
            evpCipher = EVP_aes_256_cbc();
        }
        payloadLen = static_cast<int>(ciphertextWithTag->size);
    } else {
        payloadLen = static_cast<int>(ciphertextWithTag->size);
    }

    if (payloadLen < 0) {
        makeErrLiteral("ciphertext too small", 0x14);
        EVP_CIPHER_CTX_free(ctx);
        return outRes;
    }

    MsvcStdString plainBuf{};
    FUN_14036d7c0(&plainBuf, static_cast<uint64_t>(payloadLen), '\0');
    auto *outPtr = reinterpret_cast<unsigned char *>(part2_detail::strData(&plainBuf));

    if (evpCipher == nullptr) {
        const char *fmtLiteral = "getAesCipher mode {}, keysize {}";
        int64_t fmtView[2] = {reinterpret_cast<int64_t>(fmtLiteral), 0x20};
        int32_t modeArg    = cipherMode;
        uint64_t ksArg     = key->size;
        MsvcStdString formattedErr{};
        FUN_140485500(&formattedErr, fmtView, &modeArg, &ksArg);
        FUN_140486900(outRes, &formattedErr);
        part2_detail::freeStrHeap(&formattedErr);
        part2_detail::freeStrHeap(&plainBuf);
        EVP_CIPHER_CTX_free(ctx);
        return outRes;
    }

    if (EVP_DecryptInit_ex(ctx, evpCipher, nullptr, nullptr, nullptr) != 1) {
        makeErrLiteral("EVP_DecryptInit_ex (1)", 0x16);
        part2_detail::freeStrHeap(&plainBuf);
        EVP_CIPHER_CTX_free(ctx);
        return outRes;
    }

    if (EVP_CIPHER_CTX_set_padding(ctx, 0) != 1) {
        makeErrLiteral("EVP_CIPHER_CTX_set_padding", 0x1a);
        part2_detail::freeStrHeap(&plainBuf);
        EVP_CIPHER_CTX_free(ctx);
        return outRes;
    }

    if (cipherMode == 0) {
        /* EVP_CTRL_GCM_SET_IVLEN == 0x09 */
        if (EVP_CIPHER_CTX_ctrl(ctx, 0x09, static_cast<int>(iv->size), nullptr) != 1) {
            makeErrLiteral("EVP_CIPHER_CTX_ctrl(IVLEN)", 0x1a);
            part2_detail::freeStrHeap(&plainBuf);
            EVP_CIPHER_CTX_free(ctx);
            return outRes;
        }
        /* EVP_CTRL_GCM_SET_TAG == 0x11, 16-byte tag located at end of ciphertext */
        uint8_t gcmTag[16];
        memcpy(gcmTag, ctBytes + payloadLen, 16);
        if (EVP_CIPHER_CTX_ctrl(ctx, 0x11, 0x10, gcmTag) != 1) {
            makeErrLiteral("EVP_CIPHER_CTX_ctrl", 0x13);
            part2_detail::freeStrHeap(&plainBuf);
            EVP_CIPHER_CTX_free(ctx);
            return outRes;
        }
    }

    if (EVP_DecryptInit_ex(ctx, nullptr, nullptr, keyBytes, ivBytes) != 1) {
        makeErrLiteral("EVP_DecryptInit_ex (2)", 0x16);
        part2_detail::freeStrHeap(&plainBuf);
        EVP_CIPHER_CTX_free(ctx);
        return outRes;
    }

    int updateLen = 0;
    if (EVP_DecryptUpdate(ctx, outPtr, &updateLen, ctBytes, payloadLen) != 1) {
        makeErrLiteral("EVP_DecryptUpdate", 0x11);
        part2_detail::freeStrHeap(&plainBuf);
        EVP_CIPHER_CTX_free(ctx);
        return outRes;
    }

    int finalLen = updateLen;
    if (EVP_DecryptFinal_ex(ctx, outPtr + updateLen, &finalLen) != 1) {
        makeErrLiteral("EVP_DecryptFinal_ex", 0x13);
        part2_detail::freeStrHeap(&plainBuf);
        EVP_CIPHER_CTX_free(ctx);
        return outRes;
    }

    FUN_1403d2fd0(&plainBuf, static_cast<uint64_t>(updateLen + finalLen), '\0');
    MsvcStdString movedPlain{};
    part2_detail::moveConstructStr(&movedPlain, &plainBuf);
    FUN_140486970(outRes, &movedPlain);
    part2_detail::freeStrHeap(&plainBuf);
    EVP_CIPHER_CTX_free(ctx);
    return outRes;
}

/* [VA: 0x1404863b0 | MOBILeditForensic.exe.c:754328 | FUN_1404863b0]
 * Reconstructed: kdfSp800108HmacSha512Expected (SP800-108 Counter Mode KDF, 512-bit = 64B output)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Payload layout: LE32(1) || label || 0x00 || context || BE32(512) -> {0x00, 0x02, 0x00, 0x00}
 */
part2_detail::CryptoExpectedString *FUN_1404863b0(part2_detail::CryptoExpectedString *outRes,
                                                  const MsvcStdString *hmacKey,
                                                  const MsvcStdString *label,
                                                  const MsvcStdString *context)
{
    auto makeErrLiteral = [&](const char *msg, size_t len) {
        MsvcStdString err{};
        memset(&err, 0, sizeof(err));
        FUN_1400ff800(&err, msg, len);
        FUN_140486900(outRes, &err);
        part2_detail::freeStrHeap(&err);
    };

    MsvcStdString digestOut{};
    FUN_14036d7c0(&digestOut, 0x40, '\0');

    void *hmacCtx = HMAC_CTX_new();
    if (hmacCtx == nullptr) {
        makeErrLiteral("Cannot create HMAC context", 0x1a);
        part2_detail::freeStrHeap(&digestOut);
        return outRes;
    }

    const uint64_t bufSize = label->size + 9 + context->size;
    part2_detail::RawByteVec kdfInput{nullptr, nullptr, nullptr};
    if (bufSize != 0) {
        if (bufSize > 0x7fffffffffffffffULL) {
            /* WARNING: Subroutine does not return */
            FUN_1400e35b0();
        }
        uint8_t *dst = nullptr;
        if (bufSize < 0x1000) {
            dst = static_cast<uint8_t *>(FUN_140e361a4(static_cast<size_t>(bufSize)));
        } else {
            if (bufSize + 0x27 <= bufSize) {
                /* WARNING: Subroutine does not return */
                FUN_1400eab20();
            }
            uintptr_t raw = reinterpret_cast<uintptr_t>(
                FUN_140e361a4(static_cast<size_t>(bufSize + 0x27)));
            if (raw == 0) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            dst = reinterpret_cast<uint8_t *>((raw + 0x27ULL) & ~static_cast<uintptr_t>(0x1f));
            *(reinterpret_cast<uintptr_t *>(dst) - 1) = raw;
        }
        memset(dst, 0, static_cast<size_t>(bufSize));
        kdfInput.begin  = dst;
        kdfInput.end    = dst + bufSize;
        kdfInput.capEnd = dst + bufSize;
    }

    uint8_t *cursor = kdfInput.begin;
    cursor[0] = 0x01;
    cursor[1] = 0x00;
    cursor[2] = 0x00;
    cursor[3] = 0x00;
    cursor += 4;

    memcpy(cursor, part2_detail::strData(label), static_cast<size_t>(label->size));
    cursor += label->size;
    *cursor++ = 0x00;

    memcpy(cursor, part2_detail::strData(context), static_cast<size_t>(context->size));
    cursor += context->size;

    /* L = 512 bits (0x00000200 in little-endian at bytes [1]=0x02) */
    cursor[0] = 0x00;
    cursor[1] = 0x02;
    cursor[2] = 0x00;
    cursor[3] = 0x00;

    if (HMAC_Init_ex(hmacCtx, part2_detail::strData(hmacKey),
                     static_cast<int>(hmacKey->size), EVP_sha512(), nullptr) == 0) {
        /* Literal: "HMAC initialization failed" (26 bytes) */
        makeErrLiteral("HMAC initialization failed", 0x1a);
        part2_detail::freeRawByteVec(&kdfInput);
        HMAC_CTX_free(hmacCtx);
        part2_detail::freeStrHeap(&digestOut);
        return outRes;
    }

    unsigned int mdLen = 0;
    unsigned char rawMd[64];
    if (HMAC_Update(hmacCtx, kdfInput.begin,
                    static_cast<size_t>(kdfInput.end - kdfInput.begin)) != 0 &&
        HMAC_Final(hmacCtx, rawMd, &mdLen) != 0) {
        memmove(part2_detail::strData(&digestOut), rawMd, 0x40);
        MsvcStdString movedDigest{};
        part2_detail::moveConstructStr(&movedDigest, &digestOut);
        FUN_140486970(outRes, &movedDigest);
        part2_detail::freeRawByteVec(&kdfInput);
        HMAC_CTX_free(hmacCtx);
        part2_detail::freeStrHeap(&digestOut);
        return outRes;
    }

    /* Literal: "HMAC computation failed" (23 bytes) */
    makeErrLiteral("HMAC computation failed", 0x17);
    part2_detail::freeRawByteVec(&kdfInput);
    HMAC_CTX_free(hmacCtx);
    part2_detail::freeStrHeap(&digestOut);
    return outRes;
}

/* [VA: 0x140486900 | MOBILeditForensic.exe.c:754580 | FUN_140486900]
 * Reconstructed: constructCryptoExpectedError
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::CryptoExpectedString *FUN_140486900(part2_detail::CryptoExpectedString *out,
                                                  MsvcStdString *errStr)
{
    out->hasValue = 0;
    part2_detail::initEmptyStr(&out->value);
    memset(&out->error, 0, sizeof(MsvcStdString));
    part2_detail::moveConstructStr(&out->error, errStr);
    return out;
}

/* [VA: 0x140486970 | MOBILeditForensic.exe.c:754610 | FUN_140486970]
 * Reconstructed: constructCryptoExpectedValue
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::CryptoExpectedString *FUN_140486970(part2_detail::CryptoExpectedString *out,
                                                  MsvcStdString *valStr)
{
    out->hasValue = 1;
    memset(&out->value, 0, sizeof(MsvcStdString));
    part2_detail::moveConstructStr(&out->value, valStr);
    part2_detail::initEmptyStr(&out->error);
    part2_detail::freeStrHeap(valStr);
    return out;
}

/* [VA: 0x140486a40 | MOBILeditForensic.exe.c:754655 | FUN_140486a40]
 * Reconstructed: derivePbkdf2HmacSha1Expected
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::CryptoExpectedString *FUN_140486a40(part2_detail::CryptoExpectedString *outRes,
                                                  const MsvcStdString *password,
                                                  const MsvcStdString *salt,
                                                  int iterations,
                                                  int outKeyLen)
{
    MsvcStdString derived{};
    FUN_14036d7c0(&derived, static_cast<uint64_t>(outKeyLen), '\0');
    auto *outBuf = reinterpret_cast<unsigned char *>(part2_detail::strData(&derived));

    int ok = PKCS5_PBKDF2_HMAC_SHA1(
        part2_detail::strData(password), static_cast<int>(password->size),
        reinterpret_cast<const unsigned char *>(part2_detail::strData(salt)),
        static_cast<int>(salt->size),
        iterations, outKeyLen, outBuf);

    if (ok == 1) {
        MsvcStdString moved{};
        part2_detail::moveConstructStr(&moved, &derived);
        FUN_140486970(outRes, &moved);
    } else {
        MsvcStdString err{};
        memset(&err, 0, sizeof(err));
        FUN_1400ff800(&err, "PKCS5_PBKDF2_HMAC_SHA1", 0x16);
        FUN_140486900(outRes, &err);
        part2_detail::freeStrHeap(&err);
    }
    part2_detail::freeStrHeap(&derived);
    return outRes;
}

/* [VA: 0x140486c10 | MOBILeditForensic.exe.c:754752 | FUN_140486c10]
 * Reconstructed: derivePbkdf2HmacSha512Expected
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::CryptoExpectedString *FUN_140486c10(part2_detail::CryptoExpectedString *outRes,
                                                  const MsvcStdString *password,
                                                  const MsvcStdString *salt,
                                                  int iterations,
                                                  int outKeyLen)
{
    MsvcStdString derived{};
    FUN_14036d7c0(&derived, static_cast<uint64_t>(outKeyLen), '\0');
    auto *outBuf = reinterpret_cast<unsigned char *>(part2_detail::strData(&derived));

    int ok = PKCS5_PBKDF2_HMAC(
        part2_detail::strData(password), static_cast<int>(password->size),
        reinterpret_cast<const unsigned char *>(part2_detail::strData(salt)),
        static_cast<int>(salt->size),
        iterations, EVP_sha512(), outKeyLen, outBuf);

    if (ok == 1) {
        MsvcStdString moved{};
        part2_detail::moveConstructStr(&moved, &derived);
        FUN_140486970(outRes, &moved);
    } else {
        MsvcStdString err{};
        memset(&err, 0, sizeof(err));
        FUN_1400ff800(&err, "Failed computing PKCS5_PBKDF2_HMAC_SHA512", 0x29);
        FUN_140486900(outRes, &err);
        part2_detail::freeStrHeap(&err);
    }
    part2_detail::freeStrHeap(&derived);
    return outRes;
}

/* [VA: 0x140486e10 | MOBILeditForensic.exe.c:754855 | FUN_140486e10]
 * Reconstructed: deriveScryptExpected (OpenSSL EVP_PKEY_SCRYPT = NID 0x3CD / 973)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
part2_detail::CryptoExpectedString *FUN_140486e10(part2_detail::CryptoExpectedString *outRes,
                                                  const MsvcStdString *password,
                                                  const MsvcStdString *salt,
                                                  uint64_t scryptN,
                                                  uint32_t scryptR,
                                                  uint32_t scryptP,
                                                  uint64_t outKeyLen)
{
    auto makeErr = [&](const char *msg, size_t len) {
        MsvcStdString err{};
        memset(&err, 0, sizeof(err));
        FUN_1400ff800(&err, msg, len);
        FUN_140486900(outRes, &err);
        part2_detail::freeStrHeap(&err);
    };

    /* NID_id_scrypt == 973 (0x3CD) */
    void *pctx = EVP_PKEY_CTX_new_id(0x3cd, nullptr);
    if (pctx == nullptr) {
        makeErr("EVP_PKEY_CTX_new_id", 0x13);
        return outRes;
    }

    if (EVP_PKEY_derive_init(pctx) < 1) {
        makeErr("EVP_PKEY_derive_init", 0x14);
        EVP_PKEY_CTX_free(pctx);
        return outRes;
    }

    /* EVP_PKEY_OP_DERIVE == 0x400; EVP_PKEY_CTRL_PASS == 0x1008 */
    if (EVP_PKEY_CTX_ctrl(pctx, -1, 0x400, 0x1008,
                          static_cast<int>(password->size),
                          const_cast<char *>(part2_detail::strData(password))) < 1) {
        makeErr("EVP_PKEY_CTX_set1_pbe_pass", 0x1a);
        EVP_PKEY_CTX_free(pctx);
        return outRes;
    }

    /* EVP_PKEY_CTRL_SCRYPT_SALT == 0x1009 */
    if (EVP_PKEY_CTX_ctrl(pctx, -1, 0x400, 0x1009,
                          static_cast<int>(salt->size),
                          const_cast<char *>(part2_detail::strData(salt))) < 1) {
        makeErr("EVP_PKEY_CTX_set1_scrypt_salt", 0x1d);
        EVP_PKEY_CTX_free(pctx);
        return outRes;
    }

    /* EVP_PKEY_CTRL_SCRYPT_N == 0x100A */
    if (EVP_PKEY_CTX_ctrl_uint64(pctx, -1, 0x400, 0x100a, scryptN) < 1) {
        makeErr("EVP_PKEY_CTX_set_scrypt_N", 0x19);
        EVP_PKEY_CTX_free(pctx);
        return outRes;
    }

    /* EVP_PKEY_CTRL_SCRYPT_R == 0x100B */
    if (EVP_PKEY_CTX_ctrl_uint64(pctx, -1, 0x400, 0x100b, static_cast<uint64_t>(scryptR)) < 1) {
        makeErr("EVP_PKEY_CTX_set_scrypt_r", 0x19);
        EVP_PKEY_CTX_free(pctx);
        return outRes;
    }

    /* EVP_PKEY_CTRL_SCRYPT_P == 0x100C */
    if (EVP_PKEY_CTX_ctrl_uint64(pctx, -1, 0x400, 0x100c, static_cast<uint64_t>(scryptP)) < 1) {
        makeErr("EVP_PKEY_CTX_set_scrypt_p", 0x19);
        EVP_PKEY_CTX_free(pctx);
        return outRes;
    }

    size_t keyLen = static_cast<size_t>(outKeyLen);
    MsvcStdString derived{};
    FUN_14036d7c0(&derived, outKeyLen, '\0');
    auto *outBuf = reinterpret_cast<unsigned char *>(part2_detail::strData(&derived));

    if (EVP_PKEY_derive(pctx, outBuf, &keyLen) < 1) {
        /* SSO literal: "EVP_PKEY_derive" (15 bytes: 0x59454b505f505645, 0x006576697265645f) */
        makeErr("EVP_PKEY_derive", 0x0f);
        FUN_1400f48a0(&derived);
        EVP_PKEY_CTX_free(pctx);
        return outRes;
    }

    MsvcStdString moved{};
    part2_detail::moveConstructStr(&moved, &derived);
    FUN_140486970(outRes, &moved);
    part2_detail::freeStrHeap(&derived);
    EVP_PKEY_CTX_free(pctx);
    return outRes;
}

/* [VA: 0x1404873b0 | MOBILeditForensic.exe.c:755101 | FUN_1404873b0]
 * Reconstructed: computeSha512ToString
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
MsvcStdString *FUN_1404873b0(MsvcStdString *outDigest, const MsvcStdString *input)
{
    unsigned char md[64];
    SHA512(reinterpret_cast<const unsigned char *>(part2_detail::strData(input)),
           static_cast<size_t>(input->size), md);
    FUN_140484ff0(outDigest, md, md + sizeof(md));
    return outDigest;
}

/* [VA: 0x140487420 | MOBILeditForensic.exe.c:755125 | FUN_140487420]
 * Reconstructed: kdfSp800108HmacSha256Expected (SP800-108 Counter Mode HMAC-SHA256, 256-bit = 32B)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Payload: BE32(1) || label || 0x00 || context || BE32(context.size()*8) || BE32(256)
 */
part2_detail::CryptoExpectedString *FUN_140487420(part2_detail::CryptoExpectedString *outRes,
                                                  const MsvcStdString *label,
                                                  const MsvcStdString *context,
                                                  const MsvcStdString *hmacKey)
{
    auto writeBe32 = [](uint8_t *dst, uint32_t v) {
        dst[0] = static_cast<uint8_t>((v >> 24) & 0xFFU);
        dst[1] = static_cast<uint8_t>((v >> 16) & 0xFFU);
        dst[2] = static_cast<uint8_t>((v >> 8) & 0xFFU);
        dst[3] = static_cast<uint8_t>(v & 0xFFU);
    };

    const size_t totalLen = 4 + static_cast<size_t>(label->size) + 1 + static_cast<size_t>(context->size) + 4 + 4;
    uint8_t *msgBuf = static_cast<uint8_t *>(malloc(totalLen));
    size_t pos = 0;
    /* 1. Counter i = 1 (big-endian 32-bit) */
    writeBe32(msgBuf + pos, 1U);
    pos += 4;
    /* 2. Label */
    if (label->size > 0) {
        memcpy(msgBuf + pos, part2_detail::strData(label), static_cast<size_t>(label->size));
        pos += static_cast<size_t>(label->size);
    }
    /* 3. Separator 0x00 */
    msgBuf[pos++] = 0x00U;
    /* 4. Context */
    if (context->size > 0) {
        memcpy(msgBuf + pos, part2_detail::strData(context), static_cast<size_t>(context->size));
        pos += static_cast<size_t>(context->size);
    }
    /* 5. Context bit-length = (context.size() << 3) in big-endian 32-bit */
    writeBe32(msgBuf + pos, static_cast<uint32_t>(context->size) << 3);
    pos += 4;
    /* 6. Output bit-length L = 256 (0x100) in big-endian 32-bit */
    writeBe32(msgBuf + pos, 0x100U);
    pos += 4;

    unsigned char md[64];
    unsigned int mdLen = 0;
    unsigned char *hmacRes = HMAC(
        EVP_sha256(),
        part2_detail::strData(hmacKey), static_cast<int>(hmacKey->size),
        msgBuf, pos,
        md, &mdLen);
    free(msgBuf);

    if (hmacRes == nullptr) {
        /* SSO literal: "HMAC failed" (11 bytes: 0x43414d48, 0x69616620, 0x0064656c) */
        MsvcStdString err{};
        part2_detail::initEmptyStr(&err);
        memcpy(err.u.inline_buf, "HMAC failed", 12);
        err.size = 11;
        FUN_140486900(outRes, &err);
    } else {
        MsvcStdString digestStr{};
        FUN_140484ff0(&digestStr, md, md + mdLen);
        FUN_140486970(outRes, &digestStr);
    }

    return outRes;
}

/* ============================================================================
 * SECTION 4: CTrustyKeymaster Blob Unwrap, Hidden Params, HKDF & RSA (#218..#234)
 * ============================================================================ */

/* [VA: 0x140487ae0 | MOBILeditForensic.exe.c:755405 | FUN_140487ae0]
 * Reconstructed: appendBytesTagToSerializedParamSet
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Appends a KM_BYTES / KM_BIGNUM keymaster_key_param_t entry (tag, dataLen, indirectOffset)
 * in little-endian via QDataStream into paramSet->elemsData, and appends raw bytes to indirectData.
 */
void FUN_140487ae0(part2_detail::TrustySerializedParamSet **paramSetHolder,
                   int32_t tag, const void *data, uint32_t dataLen)
{
    part2_detail::TrustySerializedParamSet *ps = *paramSetHolder;
    const int32_t indirectOffset = static_cast<int32_t>(ps->indirectData.size);

    /* Little-endian 12-byte serialized keymaster_key_param_t entry:
     *   +0x00 int32_t  tag
     *   +0x04 uint32_t blob.data_length
     *   +0x08 int32_t  indirect_offset
     * (Ghidra: QDataStream(&ba, QIODevice::WriteOnly), setByteOrder(LittleEndian = 1),
     *  stream << tag << dataLen << indirectOffset, then append ba.toStdString() to elemsData) */
    uint8_t entryLe[12];
    memcpy(entryLe + 0, &tag, sizeof(int32_t));
    memcpy(entryLe + 4, &dataLen, sizeof(uint32_t));
    memcpy(entryLe + 8, &indirectOffset, sizeof(int32_t));

    FUN_1403137b0(&ps->indirectData, data, static_cast<size_t>(dataLen));
    ps->elemCount += 1;
    FUN_1403137b0(&ps->elemsData, entryLe, sizeof(entryLe));
}

/* [VA: 0x140487c20 | MOBILeditForensic.exe.c:755452 | FUN_140487c20]
 * Reconstructed: destroyEvpPkeyUniqueGuard
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140487c20(void **guardPair)
{
    if (guardPair[1] != nullptr) {
        auto fn = reinterpret_cast<void (*)(void *)>(guardPair[0]);
        fn(guardPair[1]);
    }
}

/* [VA: 0x140487c40 | MOBILeditForensic.exe.c:755463 | FUN_140487c40]
 * Reconstructed: destroyTrustySerializedParamSet
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140487c40(part2_detail::TrustySerializedParamSet *paramSet)
{
    part2_detail::freeStrHeap(&paramSet->elemsData);
    part2_detail::freeStrHeap(&paramSet->indirectData);
}

/* [VA: 0x140487cf0 | MOBILeditForensic.exe.c:755500 | FUN_140487cf0]
 * Reconstructed: destroyTrustyAuthEncryptedBlob
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140487cf0(part2_detail::TrustyAuthEncryptedBlob *blob)
{
    FUN_140487c40(&blob->swEnforced);
    FUN_140487c40(&blob->hwEnforced);
    FUN_140487d20(blob);
}

/* [VA: 0x140487d20 | MOBILeditForensic.exe.c:755511 | FUN_140487d20]
 * Reconstructed: destroyTrustyEncryptedBlobHeaderFields (ciphertext, nonce, tag)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140487d20(part2_detail::TrustyAuthEncryptedBlob *blobHeader)
{
    part2_detail::freeStrHeap(&blobHeader->tag);
    part2_detail::freeStrHeap(&blobHeader->nonce);
    part2_detail::freeStrHeap(&blobHeader->ciphertext);
}

namespace part2_detail {

/* Helper mirroring Qt5 QDataStream API methods used in #223, #226, #227, #228, #229, #230
 * so QDataStream calls remain faithful and self-contained. */
struct QDataStreamStandIn {
    static void initWrite(QDataStream *ds, QByteArray *ba, int mode);
    static void initRead(QDataStream *ds, const QByteArray *ba);
    static void destroy(QDataStream *ds);
    static void setByteOrder(QDataStream *ds, int order);
    static int  status(const QDataStream *ds);
    static int  writeRawData(QDataStream *ds, const char *data, int len);
    static int  readRawData(QDataStream *ds, char *data, int len);
    static QDataStream *readInt8(QDataStream *ds, char *out);
    static QDataStream *readInt32(QDataStream *ds, int32_t *out);
};

struct QByteArrayStandIn {
    static void initEmpty(QByteArray *ba);
    static void destroy(QByteArray *ba);
    static QByteArray *fromRawData(QByteArray *out, const char *data, int size);
    static QByteArray *fromStdString(QByteArray *out, const MsvcStdString *str);
    static MsvcStdString *toStdString(const QByteArray *ba, MsvcStdString *out);
};

/* Keymaster parameter rb-tree node layout from Part 1 (0x58 bytes: tag at +0x20, blob str at +0x38) */
struct KmParamTreeNode {
    KmParamTreeNode *left;    /* +0x00 */
    KmParamTreeNode *parent;  /* +0x08 */
    KmParamTreeNode *right;   /* +0x10 */
    char             color;   /* +0x18 */
    char             isNil;   /* +0x19 */
    char             pad1A[6];
    uint32_t         tag;     /* +0x20 */
    uint32_t         intVal;  /* +0x28 */
    uint64_t         longVal; /* +0x30 */
    MsvcStdString    blobVal; /* +0x38..+0x57 */
};

struct KmParamTree {
    KmParamTreeNode *head; /* +0x00 */
    uint64_t         size; /* +0x08 */
};

inline bool kmParamTreeContainsTag(const KmParamTree *tree, uint32_t targetTag)
{
    const KmParamTreeNode *head      = tree->head;
    const KmParamTreeNode *cur       = head->parent;
    const KmParamTreeNode *lowerNode = head;
    while (cur->isNil == 0) {
        if (cur->tag < targetTag) {
            cur = cur->right;
        } else {
            lowerNode = cur;
            cur       = cur->left;
        }
    }
    return (lowerNode->isNil == 0) && (lowerNode->tag <= targetTag);
}

} // namespace part2_detail

/* [VA: 0x140487e20 | MOBILeditForensic.exe.c:755559 | FUN_140487e20]
 * Reconstructed: CTrustyKeymaster::buildDerivationInfoOrData
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (line 300)
 * Formats:
 *   format 2 or 4 ((format - 2) & 0xFD == 0) -> AES_GCM_WITH_SECURE_DELETION[_VERSIONED] -> unsupported warning
 *   format 1 or 3 -> writes 36-byte domain prefix "AES-256-GCM-HKDF-SHA-256, version 1\0" (0x24 bytes incl. NUL)
 *   format 0      -> no prefix (legacy AES_OCB)
 *   followed by serialized hidden, hwEnforced, swEnforced via FUN_14048a480.
 */
MsvcStdString *FUN_140487e20(void *self, MsvcStdString *outData, char blobFormat,
                             const part2_detail::TrustySerializedParamSet *hwEnforced,
                             const part2_detail::TrustySerializedParamSet *swEnforced,
                             const part2_detail::TrustySerializedParamSet *hidden)
{
    alignas(8) uint8_t rawBa[8]{};
    alignas(8) uint8_t rawDs[40]{};
    auto *ba = reinterpret_cast<QByteArray *>(rawBa);
    auto *ds = reinterpret_cast<QDataStream *>(rawDs);

    part2_detail::QByteArrayStandIn::initEmpty(ba);
    part2_detail::QDataStreamStandIn::initWrite(ds, ba, 2 /* QIODevice::WriteOnly */);
    part2_detail::QDataStreamStandIn::setByteOrder(ds, 1 /* QDataStream::LittleEndian */);

    if (((static_cast<uint8_t>(blobFormat) - 2U) & 0xfdU) == 0) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:300 (0x12c), QtMsgType 2 */
        qWarning() << "Required secure deletion";
    } else {
        bool formatValid = true;
        if (blobFormat != '\0') {
            if (blobFormat != '\x01' && blobFormat != '\x03') {
                formatValid = false;
            } else {
                part2_detail::QDataStreamStandIn::writeRawData(
                    ds, "AES-256-GCM-HKDF-SHA-256, version 1", 0x24);
            }
        }
        if (formatValid && part2_detail::QDataStreamStandIn::status(ds) == 0) {
            if (FUN_14048a480(self, ds, hidden) &&
                FUN_14048a480(self, ds, hwEnforced) &&
                FUN_14048a480(self, ds, swEnforced)) {
                part2_detail::QByteArrayStandIn::toStdString(ba, outData);
                part2_detail::QDataStreamStandIn::destroy(ds);
                part2_detail::QByteArrayStandIn::destroy(ba);
                return outData;
            }
        }
    }

    part2_detail::initEmptyStr(outData);
    part2_detail::QDataStreamStandIn::destroy(ds);
    part2_detail::QByteArrayStandIn::destroy(ba);
    return outData;
}

/* [VA: 0x140487fd0 | MOBILeditForensic.exe.c:755619 | FUN_140487fd0]
 * Reconstructed: CTrustyKeymaster::buildHiddenAuthorizationSet
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Populates hidden AuthorizationSet with:
 *   1. KM_TAG_APPLICATION_ID   (0x90000259 / -0x6ffffda7) if present in params
 *   2. KM_TAG_APPLICATION_DATA (0x900002BC / -0x6ffffd44) if present in params
 *   3. KM_TAG_ROOT_OF_TRUST    (0x900002C0 / -0x6ffffd40):
 *        - rotConfig->verifiedBootKey (bytes)
 *        - rotConfig->osVersionOrPatch (4 bytes at +0x00)
 *        - rotConfig->deviceLockedFlag (1 byte at +0x28)
 */
part2_detail::TrustySerializedParamSet *FUN_140487fd0(
    void * /*self*/,
    part2_detail::TrustySerializedParamSet *outHidden,
    const part2_detail::TrustyRotConfig *rotConfig,
    part2_detail::KmParamTree *authParams)
{
    part2_detail::TrustySerializedParamSet hidden{};
    part2_detail::initEmptyStr(&hidden.indirectData);
    hidden.elemCount = 0;
    hidden.pad24     = 0;
    part2_detail::initEmptyStr(&hidden.elemsData);

    part2_detail::TrustySerializedParamSet *hiddenPtr = &hidden;

    /* KM_TAG_APPLICATION_ID = 0x90000259 (-0x6ffffda7) */
    if (part2_detail::kmParamTreeContainsTag(authParams, 0x90000259U)) {
        const auto *appIdSrc = static_cast<const MsvcStdString *>(
            FUN_14047f110(authParams, 0x90000259U));
        MsvcStdString appIdCopy{};
        FUN_140293c50(&appIdCopy, appIdSrc);
        FUN_140487ae0(&hiddenPtr, -0x6ffffda7,
                      part2_detail::strData(&appIdCopy),
                      static_cast<uint32_t>(appIdCopy.size));
        part2_detail::freeStrHeap(&appIdCopy);
    }

    /* KM_TAG_APPLICATION_DATA = 0x900002BC (-0x6ffffd44) */
    if (part2_detail::kmParamTreeContainsTag(authParams, 0x900002bcU)) {
        const auto *appDataSrc = static_cast<const MsvcStdString *>(
            FUN_14047f110(authParams, 0x900002bcU));
        MsvcStdString appDataCopy{};
        FUN_140293c50(&appDataCopy, appDataSrc);
        FUN_140487ae0(&hiddenPtr, -0x6ffffd44,
                      part2_detail::strData(&appDataCopy),
                      static_cast<uint32_t>(appDataCopy.size));
        part2_detail::freeStrHeap(&appDataCopy);
    }

    /* KM_TAG_ROOT_OF_TRUST = 0x900002C0 (-0x6ffffd40) — 3 entries */
    FUN_140487ae0(&hiddenPtr, -0x6ffffd40,
                  part2_detail::strData(&rotConfig->verifiedBootKey),
                  static_cast<uint32_t>(rotConfig->verifiedBootKey.size));
    FUN_140487ae0(&hiddenPtr, -0x6ffffd40, &rotConfig->osVersionOrPatch, 4);
    FUN_140487ae0(&hiddenPtr, -0x6ffffd40, &rotConfig->deviceLockedFlag, 1);

    *outHidden = hidden;
    return outHidden;
}

/* [VA: 0x140488230 | MOBILeditForensic.exe.c:755740 | FUN_140488230]
 * Reconstructed: CTrustyKeymaster::decryptAuthEncryptedBlobDispatch
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (line 266 = 0x10a)
 */
MsvcStdString *FUN_140488230(void *self, MsvcStdString *outKey,
                             const part2_detail::TrustyAuthEncryptedBlob *blob,
                             const part2_detail::TrustySerializedParamSet *hidden,
                             const MsvcStdString *masterKey)
{
    const char fmt = blob->format;
    if (fmt == '\0') {
        FUN_14048a250(self, outKey, blob, hidden, masterKey);
        return outKey;
    }
    if (fmt != '\x01' && fmt != '\x03') {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:266 (0x10a), QtMsgType 2 */
        qWarning() << "Unsupported auth-encrypted blob format";
        part2_detail::initEmptyStr(outKey);
        return outKey;
    }
    FUN_140488d10(self, outKey, blob, hidden, masterKey);
    return outKey;
}

/* [VA: 0x140488310 | MOBILeditForensic.exe.c:755777 | FUN_140488310]
 * Reconstructed: CTrustyKeymaster::deriveGcmKeyHkdfSha256
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (line 330 = 0x14a)
 * Derives 32-byte key encryption key using HKDF-SHA256 (FUN_1405e09b0) over masterKey
 * and serialized derivation info (FUN_140487e20).
 */
MsvcStdString *FUN_140488310(void *self, MsvcStdString *outDerivedKey, char blobFormat,
                             const part2_detail::TrustySerializedParamSet *hwEnforced,
                             const part2_detail::TrustySerializedParamSet *swEnforced,
                             const part2_detail::TrustySerializedParamSet *hidden,
                             const MsvcStdString *masterKey)
{
    MsvcStdString infoStr{};
    FUN_140487e20(self, &infoStr, blobFormat, hwEnforced, swEnforced, hidden);
    if (infoStr.size == 0) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:330 (0x14a), QtMsgType 2 */
        qWarning() << "Failed building derivation info";
        part2_detail::initEmptyStr(outDerivedKey);
        part2_detail::freeStrHeap(&infoStr);
        return outDerivedKey;
    }

    alignas(8) uint8_t rawIkm[8]{};
    alignas(8) uint8_t rawInfo[8]{};
    alignas(8) uint8_t rawSalt[8]{};
    alignas(8) uint8_t rawHkdfOut[8]{};
    auto *ikmBa     = reinterpret_cast<QByteArray *>(rawIkm);
    auto *infoBa    = reinterpret_cast<QByteArray *>(rawInfo);
    auto *saltBa    = reinterpret_cast<QByteArray *>(rawSalt);
    auto *hkdfOutBa = reinterpret_cast<QByteArray *>(rawHkdfOut);

    part2_detail::QByteArrayStandIn::fromRawData(
        ikmBa, part2_detail::strData(masterKey), static_cast<int>(masterKey->size));
    part2_detail::QByteArrayStandIn::fromRawData(
        infoBa, part2_detail::strData(&infoStr), static_cast<int>(infoStr.size));
    part2_detail::QByteArrayStandIn::initEmpty(saltBa);

    QByteArray *derivedBa = FUN_1405e09b0(hkdfOutBa, EVP_sha256(), ikmBa, saltBa, infoBa, 0x20);
    part2_detail::QByteArrayStandIn::toStdString(derivedBa, outDerivedKey);

    part2_detail::QByteArrayStandIn::destroy(hkdfOutBa);
    part2_detail::QByteArrayStandIn::destroy(saltBa);
    part2_detail::QByteArrayStandIn::destroy(infoBa);
    part2_detail::QByteArrayStandIn::destroy(ikmBa);
    part2_detail::freeStrHeap(&infoStr);
    return outDerivedKey;
}

/* [VA: 0x140488500 | MOBILeditForensic.exe.c:755857 | FUN_140488500]
 * Reconstructed: CTrustyKeymaster::deriveOcbKeySha256AesEcb
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (line 345 = 0x159)
 * Legacy format 0 (AES_OCB) key derivation: SHA-256(derivationData) truncated to
 * masterKey.size(), encrypted with masterKey via AES-ECB (FUN_1405db950 mode 0).
 */
MsvcStdString *FUN_140488500(void *self, MsvcStdString *outDerivedKey, char blobFormat,
                             const part2_detail::TrustySerializedParamSet *hwEnforced,
                             const part2_detail::TrustySerializedParamSet *swEnforced,
                             const part2_detail::TrustySerializedParamSet *hidden,
                             const MsvcStdString *masterKey)
{
    MsvcStdString derivData{};
    FUN_140487e20(self, &derivData, blobFormat, hwEnforced, swEnforced, hidden);
    if (derivData.size == 0) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:345 (0x159), QtMsgType 2 */
        qWarning() << "Failed building derivation data";
        part2_detail::initEmptyStr(outDerivedKey);
        part2_detail::freeStrHeap(&derivData);
        return outDerivedKey;
    }

    alignas(8) uint8_t rawDataBa[8]{};
    alignas(8) uint8_t rawHashBa[8]{};
    auto *dataBa = reinterpret_cast<QByteArray *>(rawDataBa);
    auto *hashBa = reinterpret_cast<QByteArray *>(rawHashBa);

    part2_detail::QByteArrayStandIn::fromStdString(dataBa, &derivData);
    *hashBa = QCryptographicHash::hash(*dataBa, QCryptographicHash::Sha256);
    part2_detail::QByteArrayStandIn::destroy(dataBa);

    MsvcStdString hashStr{};
    part2_detail::QByteArrayStandIn::toStdString(hashBa, &hashStr);

    const uint64_t truncLen = (hashStr.size < masterKey->size) ? hashStr.size : masterKey->size;
    MsvcStdString truncDigest{};
    if (truncLen < 0x10) {
        part2_detail::initEmptyStr(&truncDigest);
        memcpy(truncDigest.u.inline_buf, part2_detail::strData(&hashStr), static_cast<size_t>(truncLen));
        truncDigest.u.inline_buf[truncLen] = '\0';
        truncDigest.size              = truncLen;
    } else {
        hashStr.size = truncLen;
        part2_detail::strData(&hashStr)[truncLen] = '\0';
        part2_detail::moveConstructStr(&truncDigest, &hashStr);
    }

    part2_detail::initEmptyStr(outDerivedKey);
    FUN_1403d2fd0(outDerivedKey, truncDigest.size + 0x10, '\0');
    uint64_t actualLen = FUN_1405db950(
        0,
        part2_detail::strData(&truncDigest), truncDigest.size,
        part2_detail::strData(masterKey), static_cast<int64_t>(masterKey->size),
        part2_detail::strData(outDerivedKey), reinterpret_cast<const void *>(outDerivedKey->size),
        0, 0);
    FUN_1403d2fd0(outDerivedKey, actualLen, '\0');

    part2_detail::freeStrHeap(&truncDigest);
    part2_detail::freeStrHeap(&hashStr);
    part2_detail::QByteArrayStandIn::destroy(hashBa);
    part2_detail::freeStrHeap(&derivData);
    return outDerivedKey;
}

/* [VA: 0x140488870 | MOBILeditForensic.exe.c:756015 | FUN_140488870]
 * Reconstructed: CTrustyKeymaster::deserializeAuthEncryptedBlob
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Parses Trusty AuthEncryptedBlob format:
 *   u8 format
 *   len+bytes: nonce (must be 12 bytes), ciphertext, tag (must be 16 bytes)
 *   if format in {3, 4}: i32 kdfVersion, i32 addlInfo
 *   hwEnforced: len+bytes indirectData, i32 elemCount, len+bytes elemsData
 *   swEnforced: len+bytes indirectData, i32 elemCount, len+bytes elemsData
 *   if format in {2, 4}: i32 keySlot
 */
bool FUN_140488870(void * /*self*/, const part2_detail::TrustyBlobSpan *blobSpan,
                   part2_detail::TrustyAuthEncryptedBlob *outBlob)
{
    if (blobSpan->size == 0) {
        return false;
    }

    part2_detail::TrustyAuthEncryptedBlob parsed{};
    part2_detail::initEmptyStr(&parsed.ciphertext);
    part2_detail::initEmptyStr(&parsed.nonce);
    part2_detail::initEmptyStr(&parsed.tag);
    part2_detail::initEmptyStr(&parsed.hwEnforced.indirectData);
    part2_detail::initEmptyStr(&parsed.hwEnforced.elemsData);
    part2_detail::initEmptyStr(&parsed.swEnforced.indirectData);
    part2_detail::initEmptyStr(&parsed.swEnforced.elemsData);

    alignas(8) uint8_t rawBa[8]{};
    alignas(8) uint8_t rawDs[32]{};
    auto *ba = reinterpret_cast<QByteArray *>(rawBa);
    auto *ds = reinterpret_cast<QDataStream *>(rawDs);

    part2_detail::QByteArrayStandIn::fromRawData(
        ba, reinterpret_cast<const char *>(blobSpan->data), static_cast<int>(blobSpan->size));
    part2_detail::QDataStreamStandIn::initRead(ds, ba);
    part2_detail::QByteArrayStandIn::destroy(ba);
    part2_detail::QDataStreamStandIn::setByteOrder(ds, 1 /* QDataStream::LittleEndian */);

    part2_detail::QDataStreamStandIn::readInt8(ds, &parsed.format);

    /* Wire order in Trusty AuthEncryptedBlob: nonce, ciphertext, tag */
    MsvcStdString *headerFields[3] = {&parsed.nonce, &parsed.ciphertext, &parsed.tag};
    bool ok = true;
    for (int i = 0; i < 3; ++i) {
        if (!FUN_140488be0(ds, headerFields[i])) {
            ok = false;
            break;
        }
    }

    bool result = false;
    if (ok && part2_detail::QDataStreamStandIn::status(ds) == 0) {
        if (static_cast<uint8_t>(parsed.format - 3U) < 2U) {
            part2_detail::QDataStreamStandIn::readInt32(ds, &parsed.kdfVersion);
            part2_detail::QDataStreamStandIn::readInt32(ds, &parsed.addlInfo);
        }
        if (FUN_140488be0(ds, &parsed.hwEnforced.indirectData)) {
            int32_t hwCount = 0;
            part2_detail::QDataStreamStandIn::readInt32(ds, &hwCount);
            parsed.hwEnforced.elemCount = static_cast<uint32_t>(hwCount);
            if (FUN_140488be0(ds, &parsed.hwEnforced.elemsData) &&
                FUN_140488be0(ds, &parsed.swEnforced.indirectData)) {
                int32_t swCount = 0;
                part2_detail::QDataStreamStandIn::readInt32(ds, &swCount);
                parsed.swEnforced.elemCount = static_cast<uint32_t>(swCount);
                if (FUN_140488be0(ds, &parsed.swEnforced.elemsData)) {
                    if (((static_cast<uint8_t>(parsed.format) - 2U) & 0xfdU) == 0) {
                        part2_detail::QDataStreamStandIn::readInt32(ds, &parsed.keySlot);
                    }
                    if (part2_detail::QDataStreamStandIn::status(ds) == 0 &&
                        parsed.nonce.size == 0x0c &&
                        parsed.tag.size == 0x10) {
                        outBlob->format = parsed.format;
                        FUN_14030e920(&outBlob->ciphertext, &parsed.ciphertext);
                        FUN_14030e920(&outBlob->nonce, &parsed.nonce);
                        FUN_14030e920(&outBlob->tag, &parsed.tag);
                        outBlob->kdfVersion = parsed.kdfVersion;
                        outBlob->addlInfo   = parsed.addlInfo;
                        FUN_14030e920(&outBlob->hwEnforced.indirectData,
                                      &parsed.hwEnforced.indirectData);
                        outBlob->hwEnforced.elemCount = parsed.hwEnforced.elemCount;
                        FUN_14030e920(&outBlob->hwEnforced.elemsData,
                                      &parsed.hwEnforced.elemsData);
                        FUN_14030e920(&outBlob->swEnforced.indirectData,
                                      &parsed.swEnforced.indirectData);
                        outBlob->swEnforced.elemCount = parsed.swEnforced.elemCount;
                        FUN_14030e920(&outBlob->swEnforced.elemsData,
                                      &parsed.swEnforced.elemsData);
                        outBlob->keySlot = parsed.keySlot;
                        result = true;
                    }
                }
            }
        }
    }

    part2_detail::QDataStreamStandIn::destroy(ds);
    FUN_140487c40(&parsed.swEnforced);
    FUN_140487c40(&parsed.hwEnforced);
    FUN_140487d20(&parsed);
    return result;
}

/* [VA: 0x140488b90 | MOBILeditForensic.exe.c:756135 | FUN_140488b90]
 * Reconstructed: CTrustyKeymaster::deserializeParamSetFromStream
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
void FUN_140488b90(void * /*self*/, QDataStream *stream,
                   part2_detail::TrustySerializedParamSet *outParamSet)
{
    if (!FUN_140488be0(stream, &outParamSet->indirectData)) {
        return;
    }
    int32_t count = 0;
    part2_detail::QDataStreamStandIn::readInt32(stream, &count);
    outParamSet->elemCount = static_cast<uint32_t>(count);
    FUN_140488be0(stream, &outParamSet->elemsData);
}

/* [VA: 0x140488be0 | MOBILeditForensic.exe.c:756151 | FUN_140488be0]
 * Reconstructed: deserializeLengthPrefixedBytes
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 */
bool FUN_140488be0(QDataStream *stream, MsvcStdString *outStr)
{
    uint32_t byteLen = 0;
    part2_detail::QDataStreamStandIn::readInt32(stream, reinterpret_cast<int32_t *>(&byteLen));
    if (part2_detail::QDataStreamStandIn::status(stream) != 0) {
        return false;
    }

    if (byteLen > 64U * 1024U * 1024U) {
        return false;
    }

    outStr->size = 0;
    part2_detail::strData(outStr)[0] = '\0';

    const uint64_t targetLen = static_cast<uint64_t>(byteLen);
    const uint64_t curLen    = outStr->size;
    if (curLen < targetLen) {
        const uint64_t addLen = targetLen - curLen;
        if (outStr->capacity - curLen < addLen) {
            FUN_14030e3d0(outStr, addLen, static_cast<uint64_t>(byteLen & 0xffU), addLen, '\0');
        } else {
            outStr->size = targetLen;
            char *buf    = part2_detail::strData(outStr);
            memset(buf + curLen, 0, static_cast<size_t>(addLen));
            buf[curLen + addLen] = '\0';
        }
    } else {
        outStr->size = targetLen;
        part2_detail::strData(outStr)[targetLen] = '\0';
    }

    if (byteLen == 0) {
        return true;
    }
    int readCount = part2_detail::QDataStreamStandIn::readRawData(
        stream, part2_detail::strData(outStr), static_cast<int>(outStr->size));
    return readCount == static_cast<int>(byteLen);
}

/* [VA: 0x140488d10 | MOBILeditForensic.exe.c:756212 | FUN_140488d10]
 * Reconstructed: CTrustyKeymaster::decryptAesGcmBlobKey
 * Original unit: AndroidDecryptTrustyKeymaster.cpp
 * Format 1 / 3 unwrap: derive 32-byte key via HKDF-SHA256 (FUN_140488310), then
 * AES-256-GCM decrypt via FUN_1405db0c0(mode=0, ciphertext, derivedKey, nonce, tag).
 */
MsvcStdString *FUN_140488d10(void *self, MsvcStdString *outPlainKey,
                             const part2_detail::TrustyAuthEncryptedBlob *blob,
                             const part2_detail::TrustySerializedParamSet *hidden,
                             const MsvcStdString *masterKey)
{
    MsvcStdString derivedKey{};
    FUN_140488310(self, &derivedKey, blob->format,
                  &blob->hwEnforced, &blob->swEnforced, hidden, masterKey);

    if (derivedKey.size == 0) {
        part2_detail::initEmptyStr(outPlainKey);
        part2_detail::freeStrHeap(&derivedKey);
        return outPlainKey;
    }

    part2_detail::initEmptyStr(outPlainKey);
    FUN_1403d2fd0(outPlainKey, blob->ciphertext.size, '\0');

    uint64_t decLen = FUN_1405db0c0(
        0, /* AES-GCM */
        part2_detail::strData(&blob->ciphertext),
        reinterpret_cast<const void *>(blob->ciphertext.size),
        part2_detail::strData(&derivedKey),
        reinterpret_cast<const void *>(derivedKey.size),
        part2_detail::strData(outPlainKey),
        reinterpret_cast<const void *>(outPlainKey->size),
        reinterpret_cast<int64_t>(part2_detail::strData(&blob->nonce)),
        blob->nonce.size,
        reinterpret_cast<int64_t>(part2_detail::strData(&blob->tag)),
        static_cast<int64_t>(blob->tag.size),
        0, 0);
    FUN_1403d2fd0(outPlainKey, decLen, '\0');

    part2_detail::freeStrHeap(&derivedKey);
    return outPlainKey;
}

/* [VA: 0x140488f20 | MOBILeditForensic.exe.c:756294 | FUN_140488f20]
 * Reconstructed: CTrustyKeymaster::getAesKeyMaterial (vft slot [4] +0x20)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (line 91 = 0x5b)
 * Note: Verbatim typo preserved in logger string: "Trusty kemyaster failed getting AES key material".
 */
bool FUN_140488f20(void *self, const part2_detail::TrustyBlobSpan *kmBlob,
                   void *authParams, MsvcStdString *outKeyMaterial)
{
    part2_detail::TrustyBlobSpan spanCopy = *kmBlob;
    MsvcStdString decrypted{};
    FUN_140489000(self, &decrypted, &spanCopy, authParams);
    FUN_14030e920(outKeyMaterial, &decrypted);
    part2_detail::freeStrHeap(&decrypted);

    if (outKeyMaterial->size == 0) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:91 (0x5b), QtMsgType 2 */
        qWarning() << "Trusty kemyaster failed getting AES key material";
        return false;
    }
    return true;
}

/* [VA: 0x140489000 | MOBILeditForensic.exe.c:756339 | FUN_140489000]
 * Reconstructed: CTrustyKeymaster::unwrapKeyBlobMaterial
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (lines 49, 56, 62, 68, 83, 266)
 * Workflow:
 *   1. Check optional 8-byte Trusty/Pixel KeyMint prefix "pKMblob" (0x624d4b70, 0x6f6c, 'b') +
 *      1-byte keyMint flag (must be <= 1, else log invalid keyMint value) and advance by 8 bytes.
 *   2. Deserialize AuthEncryptedBlob via FUN_140488870.
 *   3. Obtain master key candidates via self->vft[4] (+0x20: deriveMasterKeys(&masterKeys, &blob)).
 *   4. Obtain Root-of-Trust candidate configs via self->vft[5] (+0x28: getRotConfigs(&rotConfigs)).
 *   5. For each ROT config, build hidden AuthorizationSet (FUN_140487fd0) and try each master key
 *      candidate (format 0 -> AES-OCB FUN_14048a250; format 1/3 -> AES-GCM FUN_140488d10).
 *      On first non-empty plaintext, notify self->vft[6] (+0x30: onMasterKeyMatched(entry)) and return.
 */
MsvcStdString *FUN_140489000(void *self, MsvcStdString *outKeyMaterial,
                             part2_detail::TrustyBlobSpan *blobSpan,
                             void *authSetParams)
{
    part2_detail::TrustyAuthEncryptedBlob blob{};
    part2_detail::initEmptyStr(&blob.ciphertext);
    part2_detail::initEmptyStr(&blob.nonce);
    part2_detail::initEmptyStr(&blob.tag);
    part2_detail::initEmptyStr(&blob.hwEnforced.indirectData);
    part2_detail::initEmptyStr(&blob.hwEnforced.elemsData);
    part2_detail::initEmptyStr(&blob.swEnforced.indirectData);
    part2_detail::initEmptyStr(&blob.swEnforced.elemsData);

    /* Check for 8-byte Trusty KeyMint header: "pKMblob" + uint8_t isKeyMint (0 or 1) */
    if (blobSpan->size > 6) {
        const uint8_t *hdr = blobSpan->data;
        const uint32_t w0  = *reinterpret_cast<const uint32_t *>(hdr);
        int diff = static_cast<int>(w0 - 0x624d4b70U); /* "pKMb" LE */
        if (diff == 0) {
            const uint16_t w1 = *reinterpret_cast<const uint16_t *>(hdr + 4);
            diff = static_cast<int>(w1) - 0x6f6c; /* "lo" LE */
            if (diff == 0) {
                diff = static_cast<int>(hdr[6]) - 0x62; /* 'b' */
            }
        }
        if (diff == 0) {
            if (blobSpan->size < 8) {
                /* WARNING: Subroutine does not return */
                FUN_1404571c0();
            }
            if (hdr[7] > 1U) {
                /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:49 (0x31), QtMsgType 2 */
                qWarning() << "Trusty keymaster_key_blob has invalid keyMint value";
                part2_detail::initEmptyStr(outKeyMaterial);
                FUN_140487cf0(&blob);
                return outKeyMaterial;
            }
            blobSpan->data = hdr + 8;
            blobSpan->size = blobSpan->size - 8;
        }
    }

    part2_detail::TrustyBlobSpan parseSpan = *blobSpan;
    if (!FUN_140488870(self, &parseSpan, &blob)) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:56 (0x38), QtMsgType 2 */
        qWarning() << "Failed deserializing auth-encrypted key blob";
        part2_detail::initEmptyStr(outKeyMaterial);
        FUN_140487cf0(&blob);
        return outKeyMaterial;
    }

    struct MasterKeyVec {
        part2_detail::TrustyMasterKeyEntry *begin;
        part2_detail::TrustyMasterKeyEntry *end;
        part2_detail::TrustyMasterKeyEntry *capEnd;
    } masterKeys{nullptr, nullptr, nullptr};

    auto freeMasterKeys = [&]() {
        if (masterKeys.begin != nullptr) {
            for (auto *it = masterKeys.begin; it != masterKeys.end; ++it) {
                const uint32_t disc = static_cast<uint32_t>(it->metaTag) & 3U;
                if (disc == 1U && it->destroyFn != nullptr) {
                    it->destroyFn(reinterpret_cast<void *>(it->metaWords[5]));
                } else if (disc == 2U && it->destroyFn != nullptr) {
                    it->destroyFn(it->metaWords);
                }
                it->metaTag = 0;
                part2_detail::freeStrHeap(&it->masterKey);
            }
            void *raw = masterKeys.begin;
            uint64_t capBytes = static_cast<uint64_t>(
                (masterKeys.capEnd - masterKeys.begin) * sizeof(part2_detail::TrustyMasterKeyEntry));
            if (capBytes > 0xfff) {
                void *allocBase = *(reinterpret_cast<void **>(raw) - 1);
                if (static_cast<uint64_t>(reinterpret_cast<uintptr_t>(raw) - 8 -
                                          reinterpret_cast<uintptr_t>(allocBase)) > 0x1f) {
                    _invalid_parameter_noinfo_noreturn();
                }
                raw = allocBase;
            }
            thunk_FUN_140e3676c(raw);
            masterKeys.begin  = nullptr;
            masterKeys.end    = nullptr;
            masterKeys.capEnd = nullptr;
        }
    };

    /* Virtual call: self->vft[4] (+0x20) deriveMasterKeys(&masterKeys, &blob) */
    void **vft = *reinterpret_cast<void ***>(self);
    using DeriveMasterKeysFn = void (*)(void *, MasterKeyVec *, const part2_detail::TrustyAuthEncryptedBlob *);
    reinterpret_cast<DeriveMasterKeysFn>(vft[4])(self, &masterKeys, &blob);

    if (masterKeys.begin == masterKeys.end) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:62 (0x3e), QtMsgType 2 */
        qWarning() << "Failed deriving master key";
        part2_detail::initEmptyStr(outKeyMaterial);
        freeMasterKeys();
        FUN_140487cf0(&blob);
        return outKeyMaterial;
    }

    struct RotConfigVec {
        part2_detail::TrustyRotConfig *begin;
        part2_detail::TrustyRotConfig *end;
        part2_detail::TrustyRotConfig *capEnd;
    } rotConfigs{nullptr, nullptr, nullptr};

    auto freeRotConfigs = [&]() {
        if (rotConfigs.begin != nullptr) {
            for (auto *it = rotConfigs.begin; it != rotConfigs.end; ++it) {
                part2_detail::freeStrHeap(&it->verifiedBootKey);
            }
            void *raw = rotConfigs.begin;
            uint64_t capBytes = static_cast<uint64_t>(
                (rotConfigs.capEnd - rotConfigs.begin) * sizeof(part2_detail::TrustyRotConfig));
            if (capBytes > 0xfff) {
                void *allocBase = *(reinterpret_cast<void **>(raw) - 1);
                if (static_cast<uint64_t>(reinterpret_cast<uintptr_t>(raw) - 8 -
                                          reinterpret_cast<uintptr_t>(allocBase)) > 0x1f) {
                    _invalid_parameter_noinfo_noreturn();
                }
                raw = allocBase;
            }
            thunk_FUN_140e3676c(raw);
            rotConfigs.begin  = nullptr;
            rotConfigs.end    = nullptr;
            rotConfigs.capEnd = nullptr;
        }
    };

    /* Virtual call: self->vft[5] (+0x28) getRotConfigurations(&rotConfigs) */
    using GetRotConfigsFn = void (*)(void *, RotConfigVec *);
    reinterpret_cast<GetRotConfigsFn>(vft[5])(self, &rotConfigs);

    if (rotConfigs.begin == rotConfigs.end) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:68 (0x44), QtMsgType 2 */
        qWarning() << "Failed obtaining ROT configurations";
        part2_detail::initEmptyStr(outKeyMaterial);
        freeRotConfigs();
        freeMasterKeys();
        FUN_140487cf0(&blob);
        return outKeyMaterial;
    }

    for (auto *rotIt = rotConfigs.begin; rotIt != rotConfigs.end; ++rotIt) {
        part2_detail::TrustySerializedParamSet hidden{};
        FUN_140487fd0(self, &hidden, rotIt,
                      static_cast<part2_detail::KmParamTree *>(authSetParams));

        for (auto *mkIt = masterKeys.begin; mkIt != masterKeys.end; ++mkIt) {
            MsvcStdString candidateKey{};
            if (blob.format == '\0') {
                FUN_14048a250(self, &candidateKey, &blob, &hidden, &mkIt->masterKey);
            } else if (blob.format == '\x01' || blob.format == '\x03') {
                FUN_140488d10(self, &candidateKey, &blob, &hidden, &mkIt->masterKey);
            } else {
                /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:266 (0x10a), QtMsgType 2 */
                qWarning() << "Unsupported auth-encrypted blob format";
                part2_detail::initEmptyStr(&candidateKey);
            }

            if (candidateKey.size != 0) {
                /* Virtual call: self->vft[6] (+0x30) commitMatchedMasterKey(mkIt) */
                using CommitMasterKeyFn = void (*)(void *, part2_detail::TrustyMasterKeyEntry *);
                reinterpret_cast<CommitMasterKeyFn>(vft[6])(self, mkIt);

                part2_detail::moveConstructStr(outKeyMaterial, &candidateKey);
                FUN_140487c40(&hidden);
                freeRotConfigs();
                freeMasterKeys();
                FUN_140487cf0(&blob);
                return outKeyMaterial;
            }
            part2_detail::freeStrHeap(&candidateKey);
        }

        FUN_140487c40(&hidden);
    }

    /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:83 (0x53), QtMsgType 2 */
    qWarning() << "Failed decrypting auth-encrypted blob key";
    part2_detail::initEmptyStr(outKeyMaterial);
    freeRotConfigs();
    freeMasterKeys();
    FUN_140487cf0(&blob);
    return outKeyMaterial;
}

/* [VA: 0x140489dc0 | MOBILeditForensic.exe.c:756900 | FUN_140489dc0]
 * Reconstructed: CTrustyKeymaster::getRsaKeyMaterial (vft slot [5] +0x28)
 * Original unit: AndroidDecryptTrustyKeymaster.cpp (lines 101, 108, 114, 123, 128, 138)
 * Unwraps Trusty key blob with empty AuthorizationSet, parses DER RSA private key via
 * OpenSSL d2i_PrivateKey(EVP_PKEY_RSA = 6), validates (n, e, d) via FUN_1405e0fd0,
 * and exports big-endian binary BIGNUMs into outRsa->{n, e, d}.
 */
bool FUN_140489dc0(void *self, const part2_detail::TrustyBlobSpan *kmBlob,
                   part2_detail::TrustyRsaKeyComponents *outRsa)
{
    /* Construct empty KmParamTree (sentinel node of 0x58 bytes) */
    part2_detail::KmParamTree emptyAuthParams{};
    auto *head = static_cast<part2_detail::KmParamTreeNode *>(
        FUN_140e361a4(sizeof(part2_detail::KmParamTreeNode)));
    head->left           = head;
    head->parent         = head;
    head->right          = head;
    head->color          = 1;
    head->isNil          = 1;
    emptyAuthParams.head = head;
    emptyAuthParams.size = 0;

    part2_detail::TrustyBlobSpan spanCopy = *kmBlob;
    MsvcStdString keyMaterial{};
    FUN_140489000(self, &keyMaterial, &spanCopy, &emptyAuthParams);

    FUN_1403e9060(&emptyAuthParams, &emptyAuthParams, emptyAuthParams.head->parent);
    thunk_FUN_140e3676c(emptyAuthParams.head);

    if (keyMaterial.size == 0) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:101 (0x65), QtMsgType 2 */
        qWarning() << "Trusty keymaster failed getting RSA key material";
        part2_detail::freeStrHeap(&keyMaterial);
        return false;
    }

    const auto *derCursor = reinterpret_cast<const unsigned char *>(
        part2_detail::strData(&keyMaterial));
    /* EVP_PKEY_RSA == 6 */
    void *pkey = d2i_PrivateKey(6, nullptr, &derCursor, static_cast<long>(keyMaterial.size));
    bool ok = false;

    if (pkey == nullptr) {
        /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:108 (0x6c), QtMsgType 2 */
        qWarning() << "Trusty keymaster failed parsing RSA key material: "
                   << ERR_error_string(ERR_peek_last_error(), nullptr);
    } else {
        void *rsa = EVP_PKEY_get0_RSA(pkey);
        if (rsa == nullptr) {
            /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:114 (0x72), QtMsgType 2 */
            qWarning() << "Trusty keymaster failed parsing RSA key material: "
                       << ERR_error_string(ERR_peek_last_error(), nullptr);
        } else {
            const void *bnN = RSA_get0_n(rsa);
            const void *bnE = RSA_get0_e(rsa);
            const void *bnD = RSA_get0_d(rsa);
            if (bnN == nullptr || bnE == nullptr || bnD == nullptr) {
                /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:123 (0x7b), QtMsgType 2 */
                qWarning() << "Trusty keymaster failed getting rsa key components"
                           << ERR_error_string(ERR_peek_last_error(), nullptr);
            } else if (FUN_1405e0fd0(bnN, bnE, bnD) == 0) {
                /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:128 (0x80), QtMsgType 2 */
                qWarning() << "Trusty keymaster failed checking RSA key material";
            } else {
                auto exportBn = [](const void *bn, MsvcStdString *dst) -> bool {
                    int bits  = BN_num_bits(bn);
                    int bytes = (bits + 7) / 8;
                    FUN_1403d2fd0(dst, static_cast<uint64_t>(bytes), '\0');
                    int written = BN_bn2bin(
                        bn, reinterpret_cast<unsigned char *>(part2_detail::strData(dst)));
                    return static_cast<uint64_t>(written) == dst->size;
                };

                if (!exportBn(bnN, &outRsa->n) ||
                    !exportBn(bnE, &outRsa->e) ||
                    !exportBn(bnD, &outRsa->d)) {
                    /* QMessageLogger — AndroidDecryptTrustyKeymaster.cpp:138 (0x8a), QtMsgType 2 */
                    qWarning() << "Trusty keymaster failed creating rsa key components"
                               << ERR_error_string(ERR_peek_last_error(), nullptr);
                } else {
                    ok = true;
                }
            }
        }
    }

    if (pkey != nullptr) {
        EVP_PKEY_free(pkey);
    }
    part2_detail::freeStrHeap(&keyMaterial);
    return ok;
}

} // namespace qunlocking
