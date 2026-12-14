/*
 * PhysicalEncryptionInfo.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\PhysicalEncryptionInfo.cpp
 *   + Zone A carved SleuthKit (`libtsk` `img_open.c` / `img_io.c`) C functions
 *     nằm ngay trước `filesystem_library::CPhysicalEncryptionInfo` trong dải VA
 *     carved `0x140468df0..0x14046b0a0`.
 * Nguồn tái tạo: ../src/07_fde_fulldisk_and_mtk_lba.c (dòng 2316–3276) — 19 body:
 *   18 hàm có marker block "[VA: ... | MOBILeditForensic.exe.c:LINE | FUN_...]"
 *   + 1 hàm FID helper ("FID Helper | MOBILeditForensic.exe.c:733876").
 *   - Zone A (9 VA markers: `0x140469ad0..0x14046a700`): SleuthKit `libtsk`
 *     image I/O layer (`tsk_fprintf`, `tsk_img_close`, `tsk_img_open*`,
 *     `tsk_img_read`, `tsk_img_read_no_cache`), giữ ở global scope ngoài
 *     `namespace filesystem_library` với chú thích `INFERRED` rõ nguồn gốc.
 *   - Zone B (9 VA markers + 1 FID helper: `0x14046a810..0x14046b0a0`):
 *     `filesystem_library::CPhysicalEncryptionInfo` Pimpl container quản lý
 *     bảng khóa fscrypt (`0x48`-byte records `{descriptor[8], rawKey[64]}`),
 *     khóa metadata/UFS (`MsvcStdString` tại `m_priv+0x40`), salt/extra params
 *     và callback table tại `m_priv+0x00..+0x18` (gọi sang `CryptContext.cpp`:
 *     `FUN_140492900` = `qunlocking::createCryptContextsForRecords` và
 *     `FUN_140494bc0` = `qunlocking::getContextKeySize`).
 *
 * Style: xem STYLE_GUIDE.md. Trung thành hành vi + control flow + hằng số +
 *   string literals + offset layout.
 * Mã QtMsgType trong literal QMessageLogger: 2 = qWarning.
 * Literal file trong QMessageLogger (`FUN_14046ae00`):
 *   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalEncryptionInfo.cpp", 0x5c (line 92).
 */

#include "../include/android_unlocking_structs.h"
#include "qunlocking/CryptContext.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Win32 synchronization & CRT primitives observed in Ghidra output ---- */
#ifndef _WINDEF_
typedef struct _RTL_CRITICAL_SECTION {
    uint8_t opaque[0x28]; /* Windows x64 CRITICAL_SECTION = 40 bytes (0x28) */
} CRITICAL_SECTION, *LPCRITICAL_SECTION;

extern "C" {
void InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
}
#endif

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / Qt5 / libtsk / STL) ---- */

void *FUN_140e361a4(size_t size);                /* ext: operator new — 0x140e361a4 */
void  thunk_FUN_140e3676c(void *block);          /* ext: operator delete — 0x140e3676c */
void  _invalid_parameter_noinfo_noreturn(void);  /* ext: MSVC noreturn invalid-param guard */
void  FUN_1400eab20(void);                       /* ext: MSVC std::_Throw_bad_array_new_length (noreturn) */
uint64_t *FUN_1400fd2d0(void);                   /* ext: MSVC __local_stdio_printf_options() */

namespace std {
[[noreturn]] void _Xlength_error(const char *message); /* ext: MSVC STL length_error throw */
} // namespace std

/* ext: MsvcStdString::assign(const char *data, size_t len) — FUN_140295800 */
longlong *FUN_140295800(MsvcStdString *dst, const void *src, size_t len);

/* ext: CryptContext.cpp (`09_fscrypt_8variants_contexts.c`) cross-unit helpers
 * được gọi trực tiếp bởi `CPhysicalEncryptionInfo::createCryptContextCallback`
 * (`FUN_14046b0a0`):
 *   - `FUN_140492900` = `qunlocking::createCryptContextsForRecords`
 *   - `FUN_140494bc0` = `qunlocking::getContextKeySize` (đọc `ctx + 0x34`) */
namespace qunlocking {
int32_t getContextKeySize(longlong ctx);
} // namespace qunlocking

/* ext: Lazy thread-safe static logger state cho PhysicalEncryptionInfo.cpp
 * (`FUN_14046ae00` lines 3175–3189):
 *   - `DAT_143676a10`: singleton logger instance pointer (`0x58` B allocated,
 *     constructed via `FUN_1405643d0`)
 *   - `DAT_143676a68`: `CRITICAL_SECTION` bảo vệ lazy init
 *   - `DAT_143676a90`: init-complete flag (= 1)
 *   - `FUN_140565240`: mở log record stream (`QtMsgType = 2` → `qWarning()`) */
extern void            *DAT_143676a10;
extern CRITICAL_SECTION DAT_143676a68;
extern uint8_t          DAT_143676a90;
void *FUN_1405643d0(void *loggerMem);            /* ext: QMessageLogger/log sink ctor */

/* ---- ext: SleuthKit (`libtsk`) error / UTF-8 / backend open helpers ---- */
extern uint32_t   DAT_14366603c;                 /* ext: libtsk `tsk_verbose` global flag */
extern const char DAT_141cf3de0;                 /* ext: libtsk unsupported image type format literal */

void  FUN_14048fd70(void);                       /* ext: libtsk `tsk_error_reset()` */
void  FUN_14048fda0(uint32_t errCode);           /* ext: libtsk `tsk_error_set_errno(errCode)` */
void  FUN_14048fdc0(const char *fmt, ...);       /* ext: libtsk `tsk_error_set_errstr(fmt, ...)` */
int   FUN_14048fca0(void);                       /* ext: libtsk `tsk_error_get_errno()` */
void *FUN_140490a50(size_t size, ...);           /* ext: libtsk `tsk_malloc(size)` (zero-init alloc) */
uint32_t FUN_140490550(const char **sourceStart, const char *sourceEnd,
                       wchar_t **targetStart, const wchar_t *targetEnd,
                       int flags);               /* ext: libtsk `tsk_UTF8toUTF16` */

struct TskImgInfoLayout;
TskImgInfoLayout *FUN_140490cd0(uint32_t numImg, const wchar_t *const *images,
                                uint32_t sectorSize); /* ext: libtsk `raw_open` / auto-detect open */
TskImgInfoLayout *FUN_140491cc0(uint32_t numImg, const wchar_t *const *images,
                                uint32_t sectorSize); /* ext: libtsk `ewf_open` (type 0x8000 = TSK_IMG_TYPE_EWF_EWF) */

/* ============================================================================
 * ZONE A — Carved SleuthKit (`libtsk` `tsk/img/img_open.c` & `tsk/img/img_io.c`)
 *          VA Range: 0x140469ad0 .. 0x14046a700 (9 VA markers)
 *          INFERRED origin: Third-party SleuthKit C library linked adjacent to
 *          `filesystem_library::CPhysicalEncryptionInfo` in `.text`. Kept at
 *          global scope outside `namespace filesystem_library`.
 * ============================================================================
 * Reconstructed `TSK_IMG_INFO` layout (from offsets in `9b20/9d00/a1d0/a700`):
 *   +0x000000  uint32_t          tag;              // 0x39204231 (TSK_IMG_INFO_TAG)
 *   +0x000004  uint32_t          itype;            // TSK_IMG_TYPE_ENUM (0x1000 = external)
 *   +0x000008  int64_t           size;             // Total image size in bytes
 *   +0x000010  int32_t           num_img;          // Number of split image segments
 *   +0x000014  uint32_t          sector_size;      // Sector size in bytes (default 512)
 *   +0x000018  uint32_t          page_size;        // NAND page size (unused here)
 *   +0x00001C  uint32_t          spare_size;       // NAND spare size (unused here)
 *   +0x000020  uint8_t           flags_or_pad[16]; // bit 0x02 at +0x20 disables read cache
 *   +0x000030  CRITICAL_SECTION  cache_lock;       // 0x28 bytes (+0x30..+0x57, `puVar3 + 0xc`)
 *   +0x000058  uint8_t           cache[32][0x10000]; // 32 × 64 KiB = 2 MiB cache (+0x58..+0x200057)
 *   +0x200058  int64_t           cache_off[32];    // +0x200058..+0x200157 (32 × 8 B)
 *   +0x200158  int32_t           cache_age[32];    // +0x200158..+0x2001D7 (32 × 4 B, init 1000)
 *   +0x2001D8  size_t            cache_len[32];    // +0x2001D8..+0x2002D7 (32 × 8 B)
 *   +0x2002D8  ssize_t         (*read)(TSK_IMG_INFO*, int64_t off, void *buf, size_t len, uint8_t);
 *   +0x2002E0  void            (*close)(TSK_IMG_INFO*);
 *   +0x2002E8  void            (*imgstat)(TSK_IMG_INFO*, FILE*);
 * ============================================================================ */

static constexpr uint32_t TSK_IMG_INFO_TAG_MAGIC     = 0x39204231U;
static constexpr uint32_t TSK_IMG_TYPE_EXTERNAL      = 0x00001000U;
static constexpr uint32_t TSK_IMG_TYPE_EWF           = 0x00008000U;
static constexpr uint32_t TSK_IMG_CACHE_SLOTS        = 32U;
static constexpr size_t   TSK_IMG_CACHE_SLOT_BYTES   = 0x10000U; /* 64 KiB */
static constexpr int32_t  TSK_IMG_CACHE_AGE_INIT     = 1000;

struct TskImgInfoLayout {
    /* +0x000000 */ uint32_t         tag;
    /* +0x000004 */ uint32_t         itype;
    /* +0x000008 */ int64_t          size;
    /* +0x000010 */ int32_t          num_img;
    /* +0x000014 */ uint32_t         sector_size;
    /* +0x000018 */ uint32_t         page_size;
    /* +0x00001C */ uint32_t         spare_size;
    /* +0x000020 */ uint8_t          cache_flags;    /* bit 0x02 => bypass cache */
    /* +0x000021 */ uint8_t          pad_21[0x0F];
    /* +0x000030 */ CRITICAL_SECTION cache_lock;     /* +0x30..+0x57 (0x28 B) */
    /* +0x000058 */ uint8_t          cache[TSK_IMG_CACHE_SLOTS][TSK_IMG_CACHE_SLOT_BYTES];
    /* +0x200058 */ int64_t          cache_off[TSK_IMG_CACHE_SLOTS];
    /* +0x200158 */ int32_t          cache_age[TSK_IMG_CACHE_SLOTS];
    /* +0x2001D8 */ int64_t          cache_len[TSK_IMG_CACHE_SLOTS];
    /* +0x2002D8 */ int64_t        (*read_cb)(TskImgInfoLayout *img, uint64_t off,
                                              void *buf, size_t len, uint8_t flags);
    /* +0x2002E0 */ void           (*close_cb)(TskImgInfoLayout *img);
    /* +0x2002E8 */ void           (*imgstat_cb)(TskImgInfoLayout *img, FILE *hFile);
};

/* Forward declaration within Zone A (`tsk_img_read` -> `tsk_img_read_no_cache`). */
size_t tsk_img_read_no_cache(TskImgInfoLayout *imgInfo, uint64_t offset,
                             void *buf, size_t len, uint8_t flags);

/* ============================================================================
 * [VA: 0x140469ad0 | MOBILeditForensic.exe.c:733161 | FUN_140469ad0]
 * Reconstructed: tsk_fprintf (wide-string `fwprintf` wrapper via
 *                `__stdio_common_vfwprintf`)
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_open.c`, MSVC
 *                inline `fwprintf` variadic helper)
 * ============================================================================ */
void tsk_fprintf_w(FILE *stream, const wchar_t *format, uint64_t arg1, uint64_t arg2)
{
    uint64_t local_res18[2] = { arg1, arg2 };
    uint64_t *printfOpts = FUN_1400fd2d0(); /* ext: __local_stdio_printf_options() */
    __stdio_common_vfwprintf(*printfOpts, stream, format, nullptr, reinterpret_cast<va_list>(&local_res18));
}

/* ============================================================================
 * [VA: 0x140469b20 | MOBILeditForensic.exe.c:733177 | FUN_140469b20]
 * Reconstructed: tsk_img_close
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_open.c`)
 * Ghidra body: destroys `cache_lock` at `+0x30`, then invokes backend
 *   `close_cb` at `+0x2002e0`.
 * ============================================================================ */
void tsk_img_close(TskImgInfoLayout *imgInfo)
{
    if (imgInfo != nullptr) {
        DeleteCriticalSection(&imgInfo->cache_lock); /* +0x30 */
        imgInfo->close_cb(imgInfo);                  /* +0x2002e0 */
    }
}

/* ============================================================================
 * [VA: 0x140469b50 | MOBILeditForensic.exe.c:733189 | FUN_140469b50]
 * Reconstructed: tsk_img_open
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_open.c`)
 * ============================================================================ */
TskImgInfoLayout *tsk_img_open(uint32_t numImg, const wchar_t *const *images,
                               uint32_t imgType, uint32_t sectorSize)
{
    FUN_14048fd70(); /* tsk_error_reset() */

    if (numImg == 0 || images[0] == nullptr) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000000U); /* TSK_ERR_IMG_NOFILE */
        FUN_14048fdc0("tsk_img_open");
        return nullptr;
    }

    if (sectorSize != 0 && sectorSize < 512U) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U); /* TSK_ERR_IMG_ARG */
        FUN_14048fdc0("sector size is less than 512 bytes (%d)", sectorSize);
        return nullptr;
    }

    if ((sectorSize & 0x1FFU) != 0) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U); /* TSK_ERR_IMG_ARG */
        FUN_14048fdc0("sector size is not a multiple of 512 (%d)", sectorSize);
        return nullptr;
    }

    if (DAT_14366603c != 0) { /* tsk_verbose */
        FILE *stderrStream = __acrt_iob_func(2);
        /* Note: Ghidra x64 shadow-spill shows `Type` & `NumImg` in reg slots
         * r8/r9; Img1 (`images[0]`) is passed on stack in original variadic call. */
        tsk_fprintf_w(stderrStream,
                      L"tsk_img_open: Type: %d   NumImg: %d  Img1: %ls\n",
                      static_cast<uint64_t>(imgType),
                      static_cast<uint64_t>(numImg));
    }

    TskImgInfoLayout *imgInfo = nullptr;
    if (imgType == 0) { /* TSK_IMG_TYPE_DETECT */
        FUN_14048fd70();
        imgInfo = FUN_140490cd0(numImg, images, sectorSize);
        if (imgInfo != nullptr) {
            InitializeCriticalSection(&imgInfo->cache_lock); /* +0x30 (puVar3 + 0xc) */
            return imgInfo;
        }
        if (FUN_14048fca0() == 0) {
            FUN_14048fd70();
            FUN_14048fda0(0x2000002U); /* TSK_ERR_IMG_UNKTYPE */
        }
    } else {
        if (imgType == 1U) { /* TSK_IMG_TYPE_RAW */
            imgInfo = FUN_140490cd0(numImg, images, sectorSize);
        } else if (imgType == TSK_IMG_TYPE_EWF) { /* 0x8000 = TSK_IMG_TYPE_EWF_EWF */
            imgInfo = FUN_140491cc0(numImg, images, sectorSize);
        } else {
            FUN_14048fd70();
            FUN_14048fda0(0x2000003U); /* TSK_ERR_IMG_UNSUPTYPE */
            FUN_14048fdc0(&DAT_141cf3de0, imgType);
            return nullptr;
        }

        if (imgInfo != nullptr) {
            InitializeCriticalSection(&imgInfo->cache_lock); /* +0x30 */
            return imgInfo;
        }
    }

    return nullptr;
}

/* ============================================================================
 * [VA: 0x140469d00 | MOBILeditForensic.exe.c:733265 | FUN_140469d00]
 * Reconstructed: tsk_img_open_external
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_open.c`)
 * Ghidra body: validates external `TSK_IMG_INFO` struct + `read`/`close`/
 *   `imgstat` callbacks + sector alignment, sets `tag = 0x39204231`,
 *   `itype = 0x1000`, `size`, `sector_size` (default `0x200`), installs
 *   callbacks at `+0x2002d8`/`+0x2002e0`/`+0x2002e8`, and initializes
 *   `cache_lock` at `+0x30`.
 * ============================================================================ */
TskImgInfoLayout *tsk_img_open_external(
    TskImgInfoLayout *extImgInfo,
    int64_t size,
    uint32_t sectorSize,
    int64_t (*readCb)(TskImgInfoLayout *, uint64_t, void *, size_t, uint8_t),
    void (*closeCb)(TskImgInfoLayout *),
    void (*imgstatCb)(TskImgInfoLayout *, FILE *))
{
    if (extImgInfo == nullptr) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("external image info pointer was null");
        return nullptr;
    }
    if (readCb == nullptr) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("external image read pointer was null");
        return nullptr;
    }
    if (closeCb == nullptr) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("external image close pointer was null");
        return nullptr;
    }
    if (imgstatCb == nullptr) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("external image imgstat pointer was null");
        return nullptr;
    }
    if (sectorSize != 0 && sectorSize < 512U) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("sector size is less than 512 bytes (%d)", sectorSize);
        return nullptr;
    }
    if ((sectorSize & 0x1FFU) != 0) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("sector size is not a multiple of 512 (%d)", sectorSize);
        return nullptr;
    }

    extImgInfo->close_cb    = closeCb;                              /* +0x2002e0 (dword +0x800b8) */
    extImgInfo->tag         = TSK_IMG_INFO_TAG_MAGIC;               /* +0x00 = 0x39204231 */
    extImgInfo->itype       = TSK_IMG_TYPE_EXTERNAL;                /* +0x04 = 0x1000 */
    extImgInfo->sector_size = (sectorSize != 0) ? sectorSize : 512U;/* +0x14 */
    extImgInfo->size        = size;                                 /* +0x08 */
    extImgInfo->read_cb     = readCb;                               /* +0x2002d8 (dword +0x800b6) */
    extImgInfo->imgstat_cb  = imgstatCb;                            /* +0x2002e8 (dword +0x800ba) */

    InitializeCriticalSection(&extImgInfo->cache_lock);             /* +0x30 (dword +0xc) */
    return extImgInfo;
}

/* ============================================================================
 * [VA: 0x140469e90 | MOBILeditForensic.exe.c:733329 | FUN_140469e90]
 * Reconstructed: tsk_img_open_sing
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_open.c`)
 * ============================================================================ */
TskImgInfoLayout *tsk_img_open_sing(const wchar_t *image, uint32_t imgType,
                                    uint32_t sectorSize)
{
    const wchar_t *images[1] = { image };
    return tsk_img_open(1U, images, imgType, sectorSize);
}

/* ============================================================================
 * [VA: 0x140469ec0 | MOBILeditForensic.exe.c:733341 | FUN_140469ec0]
 * Reconstructed: tsk_img_open_utf8
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_open.c`)
 * ============================================================================ */
TskImgInfoLayout *tsk_img_open_utf8(uint32_t numImg, const char *const *imagesUtf8,
                                    uint32_t imgType, uint32_t sectorSize)
{
    wchar_t **imagesUtf16 = static_cast<wchar_t **>(
        FUN_140490a50(static_cast<size_t>(static_cast<int>(numImg)) * sizeof(wchar_t *)));
    if (imagesUtf16 == nullptr) {
        return nullptr;
    }

    TskImgInfoLayout *imgInfo = nullptr;
    for (int i = 0; i < static_cast<int>(numImg); ++i) {
        const char *srcStr = imagesUtf8[i];
        size_t utf8Len = strlen(srcStr);
        wchar_t *utf16Buf = static_cast<wchar_t *>(FUN_140490a50(utf8Len * 2 + 2));
        imagesUtf16[i] = utf16Buf;
        if (utf16Buf == nullptr) {
            goto cleanup;
        }

        const char *srcCursor = srcStr;
        const char *srcEnd    = srcStr + utf8Len;
        wchar_t    *dstCursor = utf16Buf;
        const wchar_t *dstEnd = utf16Buf + utf8Len;

        uint32_t convErr = FUN_140490550(&srcCursor, srcEnd, &dstCursor, dstEnd, 1);
        if (convErr != 0) {
            FUN_14048fda0(0x200000CU); /* TSK_ERR_IMG_CONVERT */
            FUN_14048fdc0("tsk_img_open_utf8: Error converting image %s %d",
                          imagesUtf8[i], convErr);
            imgInfo = nullptr;
            goto cleanup;
        }
        *dstCursor = L'\0';
    }

    imgInfo = tsk_img_open(numImg, imagesUtf16, imgType, sectorSize);

cleanup:
    for (int i = 0; i < static_cast<int>(numImg); ++i) {
        free(imagesUtf16[i]);
    }
    free(imagesUtf16);

    if (imgInfo != nullptr) {
        InitializeCriticalSection(&imgInfo->cache_lock);
    }
    return imgInfo;
}

/* ============================================================================
 * [VA: 0x14046a050 | MOBILeditForensic.exe.c:733420 | FUN_14046a050]
 * Reconstructed: tsk_img_open_utf8_sing
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_open.c`,
 *                inlined `tsk_img_open_utf8(1, &a_image, a_type, a_ssize)`)
 * ============================================================================ */
TskImgInfoLayout *tsk_img_open_utf8_sing(const char *imageUtf8, uint32_t imgType,
                                         uint32_t sectorSize)
{
    const char *singleImage[1] = { imageUtf8 };
    wchar_t **imagesUtf16 = static_cast<wchar_t **>(FUN_140490a50(sizeof(wchar_t *)));
    if (imagesUtf16 == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < 1; ++i) {
        const char *srcStr = singleImage[i];
        size_t utf8Len = strlen(srcStr);
        wchar_t *utf16Buf = static_cast<wchar_t *>(FUN_140490a50(utf8Len * 2 + 2));
        imagesUtf16[i] = utf16Buf;
        if (utf16Buf == nullptr) {
            free(imagesUtf16[0]);
            free(imagesUtf16);
            return nullptr;
        }

        const char *srcCursor = srcStr;
        const char *srcEnd    = srcStr + utf8Len;
        wchar_t    *dstCursor = utf16Buf;
        const wchar_t *dstEnd = utf16Buf + utf8Len;

        uint32_t convErr = FUN_140490550(&srcCursor, srcEnd, &dstCursor, dstEnd, 1);
        if (convErr != 0) {
            FUN_14048fda0(0x200000CU);
            FUN_14048fdc0("tsk_img_open_utf8: Error converting image %s %d",
                          srcStr, convErr);
            free(imagesUtf16[0]);
            free(imagesUtf16);
            return nullptr;
        }
        *dstCursor = L'\0';
    }

    TskImgInfoLayout *imgInfo = tsk_img_open(1U, imagesUtf16, imgType, sectorSize);
    free(imagesUtf16[0]);
    free(imagesUtf16);

    if (imgInfo != nullptr) {
        InitializeCriticalSection(&imgInfo->cache_lock);
    }
    return imgInfo;
}

/* ============================================================================
 * [VA: 0x14046a1d0 | MOBILeditForensic.exe.c:733488 | FUN_14046a1d0]
 * Reconstructed: tsk_img_read
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_io.c`)
 * Ghidra body: thread-safe cached image reader using 32 × 64 KiB (2 MiB) LRU
 *   cache embedded in `TSK_IMG_INFO` (+0x58..+0x2002d7), protected by
 *   `CRITICAL_SECTION` at `+0x30`. Unrolled by 4 in MSVC Release build.
 *   Falls back to `tsk_img_read_no_cache` (`FUN_14046a700`) when request spans
 *   > 64 KiB from sector boundary, when `cache_flags & 2` is set, or when a
 *   64 KiB cache-fill read returns <= 0.
 * ============================================================================ */
size_t tsk_img_read(TskImgInfoLayout *imgInfo, uint64_t offset, void *buf,
                    size_t len, uint8_t flags)
{
    if (imgInfo == nullptr) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("tsk_img_read: a_img_info: NULL");
        return static_cast<size_t>(-1);
    }
    if (buf == nullptr) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("tsk_img_read: a_buf: NULL");
        return static_cast<size_t>(-1);
    }
    if (static_cast<int64_t>(offset) < 0) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("tsk_img_read: a_off: %lld", offset);
        return static_cast<size_t>(-1);
    }
    if (static_cast<int64_t>(len) < 0) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000009U);
        FUN_14048fdc0("tsk_img_read: a_len: %zd", len);
        return static_cast<size_t>(-1);
    }

    EnterCriticalSection(&imgInfo->cache_lock);

    size_t bytesCopied = 0;
    if (((static_cast<uint32_t>(offset) & 0x1FFU) + len <= TSK_IMG_CACHE_SLOT_BYTES) &&
        ((imgInfo->cache_flags & 0x02U) == 0)) {

        if (static_cast<int64_t>(offset) >= imgInfo->size) {
            LeaveCriticalSection(&imgInfo->cache_lock);
            FUN_14048fd70();
            FUN_14048fda0(0x2000008U); /* TSK_ERR_IMG_READ_OFF */
            FUN_14048fdc0("tsk_img_read - %lld", offset);
            return static_cast<size_t>(-1);
        }

        size_t clampedLen = len;
        if (imgInfo->size < static_cast<int64_t>(len) ||
            static_cast<int64_t>(imgInfo->size - len) <= static_cast<int64_t>(offset)) {
            clampedLen = static_cast<size_t>(imgInfo->size - offset);
        }

        /* Scan 32 cache slots (MSVC 4x unrolled loop in Ghidra lines 2698–2768):
         * look for a hit while aging non-hit slots and tracking next victim slot
         * (`nextSlot`: prefers empty `cache_len == 0`, else lowest `cache_age`). */
        uint32_t nextSlot = 0;
        for (uint32_t slot = 0; slot < TSK_IMG_CACHE_SLOTS; ++slot) {
            if (imgInfo->cache_len[slot] == 0) {
                nextSlot = slot;
            } else if (bytesCopied == 0 &&
                       imgInfo->cache_off[slot] <= static_cast<int64_t>(offset) &&
                       offset + clampedLen <=
                           static_cast<uint64_t>(imgInfo->cache_off[slot] + imgInfo->cache_len[slot])) {
                size_t relOff = static_cast<size_t>(
                    offset - static_cast<uint64_t>(imgInfo->cache_off[slot]));
                memcpy(buf, &imgInfo->cache[slot][relOff], clampedLen);
                imgInfo->cache_age[slot] = TSK_IMG_CACHE_AGE_INIT;
                bytesCopied = clampedLen;
            } else {
                int32_t newAge = --imgInfo->cache_age[slot];
                if (imgInfo->cache_len[nextSlot] != 0 &&
                    newAge < imgInfo->cache_age[nextSlot]) {
                    nextSlot = slot;
                }
            }
        }

        /* Cache miss: populate `nextSlot` aligned down to 512-byte boundary. */
        if (bytesCopied == 0) {
            uint64_t alignedOff = offset & ~static_cast<uint64_t>(0x1FFU);
            imgInfo->cache_off[nextSlot] = static_cast<int64_t>(alignedOff);

            size_t fillLen = TSK_IMG_CACHE_SLOT_BYTES;
            if (imgInfo->size < static_cast<int64_t>(alignedOff + TSK_IMG_CACHE_SLOT_BYTES)) {
                fillLen = static_cast<size_t>(imgInfo->size - alignedOff);
            }

            int64_t cnt = imgInfo->read_cb(imgInfo, alignedOff,
                                           imgInfo->cache[nextSlot], fillLen, flags);
            if (cnt < 1) {
                imgInfo->cache_len[nextSlot] = 0;
                imgInfo->cache_age[nextSlot] = 0;
                imgInfo->cache_off[nextSlot] = 0;
                bytesCopied = tsk_img_read_no_cache(imgInfo, offset, buf, len, flags);
            } else {
                imgInfo->cache_age[nextSlot] = TSK_IMG_CACHE_AGE_INIT;
                imgInfo->cache_len[nextSlot] = cnt;
                int64_t relOff = static_cast<int64_t>(offset) - imgInfo->cache_off[nextSlot];
                if (cnt < relOff) {
                    bytesCopied = 0;
                } else {
                    bytesCopied = static_cast<size_t>(cnt - relOff);
                    if (static_cast<int64_t>(relOff + clampedLen) <= cnt) {
                        bytesCopied = clampedLen;
                    }
                    if (bytesCopied != 0) {
                        memcpy(buf, &imgInfo->cache[nextSlot][relOff], bytesCopied);
                    }
                }
            }
        }

        LeaveCriticalSection(&imgInfo->cache_lock);
    } else {
        bytesCopied = tsk_img_read_no_cache(imgInfo, offset, buf, len, flags);
        LeaveCriticalSection(&imgInfo->cache_lock);
    }

    return bytesCopied;
}

/* ============================================================================
 * [VA: 0x14046a700 | MOBILeditForensic.exe.c:733675 | FUN_14046a700]
 * Reconstructed: tsk_img_read_no_cache
 * Original unit: INFERRED — SleuthKit `libtsk` (`tsk/img/img_io.c`)
 * Ghidra body: uncached read via `read_cb` (`+0x2002d8`). When `len` is not a
 *   multiple of `sector_size` (`+0x14`), allocates a temporary sector-rounded
 *   buffer via `tsk_malloc` (`FUN_140490a50`), reads full sectors, and copies
 *   the requested byte count into `buf`.
 * ============================================================================ */
size_t tsk_img_read_no_cache(TskImgInfoLayout *imgInfo, uint64_t offset,
                             void *buf, size_t len, uint8_t flags)
{
    uint32_t sectorSize = imgInfo->sector_size; /* +0x14 */
    if (sectorSize == 0 || (len % static_cast<uint64_t>(sectorSize)) == 0) {
        return static_cast<size_t>(imgInfo->read_cb(imgInfo, offset, buf, len, flags));
    }

    uint64_t padded   = (sectorSize - 1ULL) + len;
    size_t alignedLen = static_cast<size_t>(padded - (padded % static_cast<uint64_t>(sectorSize)));
    void *tmpBuf      = FUN_140490a50(alignedLen);
    if (tmpBuf == nullptr) {
        return static_cast<size_t>(-1);
    }

    size_t got = static_cast<size_t>(imgInfo->read_cb(imgInfo, offset, tmpBuf, alignedLen, flags));
    if (static_cast<int64_t>(got) < 1 || static_cast<int64_t>(len) <= static_cast<int64_t>(got)) {
        memcpy(buf, tmpBuf, len);
        free(tmpBuf);
    } else {
        memcpy(buf, tmpBuf, got);
        free(tmpBuf);
        len = got;
    }
    return len;
}


/* ============================================================================
 * ZONE B — `PhysicalEncryptionInfo.cpp` (`filesystem_library::CPhysicalEncryptionInfo`)
 *          VA Range: 0x14046a810 .. 0x14046b0a0 (9 VA markers + 1 FID helper)
 *          Original unit: qme\src\qunlocking\PhysicalEncryptionInfo.cpp
 *          Evidence:
 *            - Ghidra vftable symbol: `filesystem_library::CPhysicalEncryptionInfo::vftable`
 *              (`FUN_14046aa70` / `FUN_14046ac00` / `FUN_14046acb0`)
 *            - QMessageLogger literal in `FUN_14046ae00`:
 *              `"c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalEncryptionInfo.cpp"`,
 *              line `0x5c` (92)
 * ============================================================================ */

/* External callback stubs referenced in `CPhysicalEncryptionInfo` ctor (`FUN_14046aa70`)
 * right after `FUN_14046b0a0` (outside the carved `src/07` slice): */
extern uint8_t LAB_14046b290; /* ext: callback slot [1] at `Private + 0x08` */
extern uint8_t LAB_14046b270; /* ext: callback slot [2] at `Private + 0x10` */
extern uint8_t LAB_14046b260; /* ext: callback slot [3] at `Private + 0x18` */

namespace filesystem_library {

/* Ghidra vftable symbol: `filesystem_library::CPhysicalEncryptionInfo::vftable` */
extern const void *const CPhysicalEncryptionInfo_vftable;

/* ============================================================================
 * SFscryptKeyRecord0x48 — 72-byte (`0x48` B = 9 × `uint64_t`) fscrypt key entry
 * stored in `std::vector<SFscryptKeyRecord0x48>` at `Private + 0x28`:
 *   +0x00  uint64_t descriptor8;   // 8-byte fscrypt key_descriptor / key_identifier prefix
 *   +0x08  uint8_t  rawKey[0x40];  // 1..64 bytes raw master key (`FSCRYPT_MAX_KEY_SIZE = 64`)
 * Matches record stride `0x48` consumed by `qunlocking::createCryptContextsForRecords`
 * (`FUN_140492900` in `CryptContext.cpp`).
 * ============================================================================ */
struct SFscryptKeyRecord0x48 {
    /* +0x00 */ uint64_t descriptor8;
    /* +0x08 */ uint8_t  rawKey[0x40];
};

struct SFscryptKeyRecordVector {
    /* +0x00 */ SFscryptKeyRecord0x48 *begin;
    /* +0x08 */ SFscryptKeyRecord0x48 *end;
    /* +0x10 */ SFscryptKeyRecord0x48 *cap_end;
};

/* ============================================================================
 * CPhysicalEncryptionInfo & `0x88`-byte `Private` Pimpl layout
 * Reconstructed from `FUN_14046aa70` (ctor), `FUN_14046ac00` (dtor),
 * `FUN_14046ada0`, `FUN_14046ae00`, and `FUN_14046b0a0`:
 *
 * CPhysicalEncryptionInfo (0x10 bytes):
 *   +0x00  const void *vftable;   // `filesystem_library::CPhysicalEncryptionInfo::vftable`
 *   +0x08  Private    *m_priv;    // `0x88`-byte heap Pimpl allocated in `FUN_14046aa70`
 *
 * CPhysicalEncryptionInfo::Private (0x88 = 136 bytes, 17 qwords `puVar1[0..0x10]`):
 *   +0x00  createCryptCtxFn  m_cbCreateCryptCtx; // = `&FUN_14046b0a0` (`createCryptContextCallback`)
 *   +0x08  void             *m_cbSlot1;          // = `&LAB_14046b290` (INFERRED: filesystem encrypt callback)
 *   +0x10  void             *m_cbSlot2;          // = `&LAB_14046b270` (INFERRED: filesystem encrypt callback)
 *   +0x18  void             *m_cbSlot3;          // = `&LAB_14046b260` (INFERRED: filesystem encrypt callback)
 *   +0x20  CPhysicalEncryptionInfo *m_owner;     // `puVar2[4] = this` (back-pointer read in `FUN_14046b0a0`)
 *   +0x28  SFscryptKeyRecord0x48   *m_keysBegin; // `std::vector<SFscryptKeyRecord0x48>` begin (`puVar1[5]=0`)
 *   +0x30  SFscryptKeyRecord0x48   *m_keysEnd;   // `std::vector<SFscryptKeyRecord0x48>` end (`puVar1[6]=0`)
 *   +0x38  SFscryptKeyRecord0x48   *m_keysCap;   // `std::vector<SFscryptKeyRecord0x48>` cap_end (`puVar1[7]=0`)
 *   +0x40  MsvcStdString     m_metadataOrUfsKey; // `+0x40..+0x5F` (`puVar1[8..9]=0`, `size@+0x50=0`, `cap@+0x58=0xF`)
 *                                                // written by `FUN_14046ada0`; passed as `nameOut`/extra key to `FUN_140492900`
 *   +0x60  uint32_t          m_cachedKeySize;    // `puVar1[0xc]` low dword: cached `FUN_140494bc0(ctx)` if 0 (`FUN_14046b0a0`)
 *   +0x64  uint32_t          m_variantFlags;     // `puVar1[0xc]` high dword (`+100`): passed as `param_8` (`recordCount`/mode selector) to `FUN_140492900`
 *   +0x68  uint64_t          m_blockParam;       // `puVar1[0xd]`: initialized from ctor `param_2`; passed as `field6` to `FUN_140492900`
 *   +0x70  QByteArray       *m_saltData;         // `QByteArray` at `+0x70` (`puVar1[0xe]`): ctor'd in `aa70`, dtor'd in `ac00`, passed as `salt` to `FUN_140492900`
 *   +0x78  uint8_t           m_hasOutputBuffer;  // `*(uint8_t*)(puVar1 + 0xf) = 0`: gates passing `&m_outputBuffer` (`+0x80`) vs `nullptr` in `FUN_14046b0a0`
 *   +0x79  uint8_t           m_pad79[7];         // alignment padding up to `+0x80`
 *   +0x80  QByteArray       *m_outputBuffer;     // `QByteArray` at `+0x80` (`puVar1[0x10]`): ctor'd in `aa70`, dtor'd in `ac00` (first destroyed)
 * ============================================================================ */
class CPhysicalEncryptionInfo {
public:
    struct Private {
        /* +0x00 */ void                   *m_cbCreateCryptCtx;
        /* +0x08 */ void                   *m_cbSlot1;
        /* +0x10 */ void                   *m_cbSlot2;
        /* +0x18 */ void                   *m_cbSlot3;
        /* +0x20 */ CPhysicalEncryptionInfo *m_owner;
        /* +0x28 */ SFscryptKeyRecordVector m_fscryptKeys;      /* +0x28..+0x3F */
        /* +0x40 */ MsvcStdString           m_metadataOrUfsKey; /* +0x40..+0x5F */
        /* +0x60 */ uint32_t                m_cachedKeySize;
        /* +0x64 */ uint32_t                m_variantFlags;     /* offset 100 (0x64) */
        /* +0x68 */ uint64_t                m_blockParam;
        /* +0x70 */ void                   *m_saltByteArrayD;   /* QByteArray @ +0x70 */
        /* +0x78 */ uint8_t                 m_hasOutputBuffer;
        /* +0x79 */ uint8_t                 m_pad79[7];
        /* +0x80 */ void                   *m_outputBufferD;    /* QByteArray @ +0x80 */
    };

    explicit CPhysicalEncryptionInfo(uint64_t blockParam);
    virtual ~CPhysicalEncryptionInfo();

    static CPhysicalEncryptionInfo *scalarDeletingDtor(CPhysicalEncryptionInfo *self,
                                                       uint32_t flags);

    void setMetadataOrUfsKey(QByteArray *keyBytes);
    void addFscryptKey(QByteArray *descriptorBytes, QByteArray *keyBytes);

    static void *createCryptContextCallback(Private *privCallbackTable,
                                            void *xattrRecord,
                                            uint16_t xattrSize,
                                            uint32_t keyIndexOrInode);

    /* +0x00 */ /* vftable pointer (implicit via virtual ~CPhysicalEncryptionInfo) */
    /* +0x08 */ Private *m_priv;
};

/* Forward declarations of STL vector helpers in this unit. */
[[noreturn]] void throwVectorTooLong();
SFscryptKeyRecord0x48 *emplaceReallocateKeyRecord(
    SFscryptKeyRecordVector *vec,
    SFscryptKeyRecord0x48 *wherePtr,
    const SFscryptKeyRecord0x48 *record);
void tidyKeyRecordVector(SFscryptKeyRecordVector *vec);

/* ============================================================================
 * [VA: 0x14046a810 | MOBILeditForensic.exe.c:733715 | FUN_14046a810]
 * Reconstructed: filesystem_library::memmoveCopyRange
 *                (MSVC `std::_Copy_memmove` helper returning destination end)
 * Original unit: PhysicalEncryptionInfo.cpp
 * ============================================================================ */
void *memmoveCopyRange(const void *first, const void *last, void *dest)
{
    const size_t byteCount = static_cast<size_t>(
        reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first));
    memmove(dest, first, byteCount);
    return reinterpret_cast<char *>(dest) + byteCount;
}

/* ============================================================================
 * [VA: 0x14046a840 | MOBILeditForensic.exe.c:733724 | FUN_14046a840]
 * Reconstructed: std::vector<SFscryptKeyRecord0x48>::_Emplace_reallocate
 * Original unit: PhysicalEncryptionInfo.cpp (MSVC STL template instantiation)
 * Ghidra body: reallocates `0x48`-byte (`9 * sizeof(uint64_t)`) record vector
 *   with 1.5x growth factor, `max_size() == 0x38e38e38e38e38e` (`INT64_MAX / 72`),
 *   32-byte over-aligned allocation header for blocks >= `0x1000` bytes,
 *   copies 9 qwords of `*record`, `memmove`s prefix/suffix, and frees old buffer.
 * ============================================================================ */
SFscryptKeyRecord0x48 *emplaceReallocateKeyRecord(
    SFscryptKeyRecordVector *vec,
    SFscryptKeyRecord0x48 *wherePtr,
    const SFscryptKeyRecord0x48 *record)
{
    static constexpr uint64_t kMaxRecords = 0x038E38E38E38E38EULL; /* 0x7FFFFFFFFFFFFFFF / 0x48 */

    SFscryptKeyRecord0x48 *oldBegin = vec->begin;
    const ptrdiff_t insertIdx = wherePtr - oldBegin;
    const uint64_t oldSize = static_cast<uint64_t>(vec->end - oldBegin);

    if (oldSize == kMaxRecords) {
        throwVectorTooLong(); /* FUN_14046ad80 (noreturn) */
    }

    const uint64_t newSize = oldSize + 1;
    const uint64_t oldCap  = static_cast<uint64_t>(vec->cap_end - oldBegin);

    if (kMaxRecords - (oldCap >> 1) < oldCap) {
        // WARNING: Subroutine does not return
        FUN_1400eab20();
    }

    uint64_t grownCap = oldCap + (oldCap >> 1);
    uint64_t newCap   = (newSize > grownCap) ? newSize : grownCap;
    if (newCap > kMaxRecords) {
        // WARNING: Subroutine does not return
        FUN_1400eab20();
    }

    const size_t allocBytes = static_cast<size_t>(newCap * sizeof(SFscryptKeyRecord0x48));
    SFscryptKeyRecord0x48 *newBegin = nullptr;
    if (allocBytes == 0) {
        newBegin = nullptr;
    } else if (allocBytes < 0x1000U) {
        newBegin = static_cast<SFscryptKeyRecord0x48 *>(FUN_140e361a4(allocBytes));
    } else {
        if (allocBytes + 0x27U <= allocBytes) {
            // WARNING: Subroutine does not return
            FUN_1400eab20();
        }
        void *rawBlock = FUN_140e361a4(allocBytes + 0x27U);
        if (rawBlock == nullptr) {
            // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
        }
        uintptr_t aligned = (reinterpret_cast<uintptr_t>(rawBlock) + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
        reinterpret_cast<void **>(aligned)[-1] = rawBlock;
        newBegin = reinterpret_cast<SFscryptKeyRecord0x48 *>(aligned);
    }

    SFscryptKeyRecord0x48 *insertedSlot = newBegin + insertIdx;
    *insertedSlot = *record; /* 9 qwords = 0x48 bytes */

    if (wherePtr == vec->end) {
        memmove(newBegin, oldBegin,
                static_cast<size_t>(reinterpret_cast<char *>(vec->end) -
                                    reinterpret_cast<char *>(oldBegin)));
    } else {
        memmove(newBegin, oldBegin,
                static_cast<size_t>(reinterpret_cast<char *>(wherePtr) -
                                    reinterpret_cast<char *>(oldBegin)));
        memmove(insertedSlot + 1, wherePtr,
                static_cast<size_t>(reinterpret_cast<char *>(vec->end) -
                                    reinterpret_cast<char *>(wherePtr)));
    }

    if (oldBegin != nullptr) {
        void *freePtr = oldBegin;
        const size_t oldAllocBytes = static_cast<size_t>(oldCap * sizeof(SFscryptKeyRecord0x48));
        if (oldAllocBytes > 0xFFFU) {
            freePtr = reinterpret_cast<void **>(oldBegin)[-1];
            const uintptr_t gap = reinterpret_cast<uintptr_t>(oldBegin) -
                                  sizeof(void *) - reinterpret_cast<uintptr_t>(freePtr);
            if (gap > 0x1FU) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(freePtr);
    }

    vec->begin   = newBegin;
    vec->end     = newBegin + newSize;
    vec->cap_end = newBegin + newCap;
    return insertedSlot;
}

/* ============================================================================
 * [VA: 0x14046aa70 | MOBILeditForensic.exe.c:733824 | FUN_14046aa70]
 * Reconstructed: filesystem_library::CPhysicalEncryptionInfo::CPhysicalEncryptionInfo
 * Original unit: PhysicalEncryptionInfo.cpp
 * Evidence:      Ghidra symbol `filesystem_library::CPhysicalEncryptionInfo::vftable`
 * Ghidra body: installs vftable, allocates `0x88`-byte `Private` block via
 *   `operator new` (`FUN_140e361a4(0x88)`), zero-initializes all fields, sets
 *   `m_metadataOrUfsKey` at `+0x40` to empty SSO (`size = 0`, `cap = 0xF`),
 *   constructs `QByteArray` members at `+0x70` and `+0x80`, clears
 *   `m_hasOutputBuffer` at `+0x78`, links `m_priv->m_owner = this` (`+0x20`),
 *   populates the 4-entry callback table at `+0x00..+0x18` (slot 0 =
 *   `&createCryptContextCallback` / `FUN_14046b0a0`), and stores `blockParam`
 *   at `m_priv + 0x68`.
 * ============================================================================ */
CPhysicalEncryptionInfo::CPhysicalEncryptionInfo(uint64_t blockParam)
    : m_priv(nullptr)
{
    *reinterpret_cast<const void **>(this) = &CPhysicalEncryptionInfo_vftable;

    Private *priv = static_cast<Private *>(FUN_140e361a4(sizeof(Private))); /* 0x88 B */
    if (priv != nullptr) {
        memset(priv, 0, sizeof(Private));
        priv->m_fscryptKeys.begin   = nullptr; /* +0x28 */
        priv->m_fscryptKeys.end     = nullptr; /* +0x30 */
        priv->m_fscryptKeys.cap_end = nullptr; /* +0x38 */

        /* MsvcStdString SSO empty init at +0x40..+0x5F (`puVar1[8..11]`). */
        priv->m_metadataOrUfsKey.size            = 0;    /* +0x50 */
        priv->m_metadataOrUfsKey.capacity        = 0xFU; /* +0x58 */
        priv->m_metadataOrUfsKey.u.inline_buf[0] = '\0'; /* +0x40 */

        priv->m_cachedKeySize = 0; /* +0x60 */
        priv->m_variantFlags  = 0; /* +0x64 */
        priv->m_blockParam    = 0; /* +0x68 */

        new (reinterpret_cast<QByteArray *>(&priv->m_saltByteArrayD)) QByteArray();      /* +0x70 */
        priv->m_hasOutputBuffer = 0;                                                     /* +0x78 */
        new (reinterpret_cast<QByteArray *>(&priv->m_outputBufferD)) QByteArray();       /* +0x80 */
    }

    m_priv = priv;
    priv->m_owner            = this; /* +0x20 */
    priv->m_cbCreateCryptCtx = reinterpret_cast<void *>(&CPhysicalEncryptionInfo::createCryptContextCallback); /* +0x00: FUN_14046b0a0 */
    priv->m_cbSlot1          = &LAB_14046b290; /* +0x08 */
    priv->m_cbSlot2          = &LAB_14046b270; /* +0x10 */
    priv->m_cbSlot3          = &LAB_14046b260; /* +0x18 */
    priv->m_blockParam       = blockParam;     /* +0x68 */
}

/* [FID Helper | MOBILeditForensic.exe.c:733876]
 * Reconstructed: std::vector<SFscryptKeyRecord0x48>::_Tidy
 *                (Ghidra FID match: `FID_conflict__vector<>`)
 * Original unit: PhysicalEncryptionInfo.cpp (MSVC STL template instantiation)
 */
void tidyKeyRecordVector(SFscryptKeyRecordVector *vec)
{
    SFscryptKeyRecord0x48 *beginPtr = vec->begin;
    if (beginPtr != nullptr) {
        void *freePtr = beginPtr;
        const size_t allocBytes =
            static_cast<size_t>(vec->cap_end - beginPtr) * sizeof(SFscryptKeyRecord0x48);
        if (allocBytes > 0xFFFU) {
            freePtr = reinterpret_cast<void **>(beginPtr)[-1];
            const uintptr_t gap = reinterpret_cast<uintptr_t>(beginPtr) -
                                  sizeof(void *) - reinterpret_cast<uintptr_t>(freePtr);
            if (gap > 0x1FU) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(freePtr);
        vec->begin   = nullptr;
        vec->end     = nullptr;
        vec->cap_end = nullptr;
    }
}

/* ============================================================================
 * [VA: 0x14046ac00 | MOBILeditForensic.exe.c:733909 | FUN_14046ac00]
 * Reconstructed: filesystem_library::CPhysicalEncryptionInfo::~CPhysicalEncryptionInfo
 *                (complete object destructor D1)
 * Original unit: PhysicalEncryptionInfo.cpp
 * Ghidra body: destroys `Private` members in reverse construction order:
 *   `QByteArray` at `+0x80`, `QByteArray` at `+0x70`, `MsvcStdString` at `+0x40`
 *   (with over-aligned heap header check when `cap > 0xF` and `cap + 1 > 0xFFF`),
 *   `std::vector<SFscryptKeyRecord0x48>::_Tidy` at `+0x28`, then frees `m_priv`.
 * ============================================================================ */
CPhysicalEncryptionInfo::~CPhysicalEncryptionInfo()
{
    *reinterpret_cast<const void **>(this) = &CPhysicalEncryptionInfo_vftable;
    Private *priv = m_priv;
    if (priv == nullptr) {
        return;
    }

    reinterpret_cast<QByteArray *>(&priv->m_outputBufferD)->~QByteArray(); /* +0x80 */
    reinterpret_cast<QByteArray *>(&priv->m_saltByteArrayD)->~QByteArray();/* +0x70 */

    /* Destroy MsvcStdString at +0x40..+0x5F. */
    if (priv->m_metadataOrUfsKey.capacity > 0xFU) {
        char *heapPtr = priv->m_metadataOrUfsKey.u.heap_ptr;
        void *freePtr = heapPtr;
        if (priv->m_metadataOrUfsKey.capacity + 1ULL > 0xFFFULL) {
            freePtr = reinterpret_cast<void **>(heapPtr)[-1];
            const uintptr_t gap = reinterpret_cast<uintptr_t>(heapPtr) -
                                  sizeof(void *) - reinterpret_cast<uintptr_t>(freePtr);
            if (gap > 0x1FU) {
                // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
            }
        }
        thunk_FUN_140e3676c(freePtr);
    }
    priv->m_metadataOrUfsKey.size            = 0;
    priv->m_metadataOrUfsKey.capacity        = 0xFU;
    priv->m_metadataOrUfsKey.u.inline_buf[0] = '\0';

    tidyKeyRecordVector(&priv->m_fscryptKeys); /* +0x28 */
    thunk_FUN_140e3676c(priv);
}

/* ============================================================================
 * [VA: 0x14046acb0 | MOBILeditForensic.exe.c:733944 | FUN_14046acb0]
 * Reconstructed: filesystem_library::CPhysicalEncryptionInfo::scalarDeletingDtor
 *                (vftable slot [0] deleting destructor D0)
 * Original unit: PhysicalEncryptionInfo.cpp
 * ============================================================================ */
CPhysicalEncryptionInfo *CPhysicalEncryptionInfo::scalarDeletingDtor(
    CPhysicalEncryptionInfo *self, uint32_t flags)
{
    self->~CPhysicalEncryptionInfo();
    if ((flags & 1U) != 0) {
        thunk_FUN_140e3676c(self);
    }
    return self;
}

/* ============================================================================
 * [VA: 0x14046ad80 | MOBILeditForensic.exe.c:733981 | FUN_14046ad80]
 * Reconstructed: std::vector<SFscryptKeyRecord0x48>::_Xlength
 * Original unit: PhysicalEncryptionInfo.cpp (MSVC STL helper)
 * ============================================================================ */
[[noreturn]] void throwVectorTooLong()
{
    // WARNING: Subroutine does not return
    std::_Xlength_error("vector too long");
}

/* ============================================================================
 * [VA: 0x14046ada0 | MOBILeditForensic.exe.c:733990 | FUN_14046ada0]
 * Reconstructed: filesystem_library::CPhysicalEncryptionInfo::setMetadataOrUfsKey
 *                (INFERRED name — copies `QByteArray` payload into
 *                `m_priv->m_metadataOrUfsKey` at `m_priv + 0x40`)
 * Original unit: PhysicalEncryptionInfo.cpp
 * ============================================================================ */
void CPhysicalEncryptionInfo::setMetadataOrUfsKey(QByteArray *keyBytes)
{
    const int keyLen = *reinterpret_cast<const int *>(
        *reinterpret_cast<const char *const *>(keyBytes) + 4); /* keyBytes->size() */
    char *endBase  = QByteArray::data(keyBytes);
    char *dataPtr  = QByteArray::data(keyBytes);
    const size_t copyLen = static_cast<size_t>(
        (endBase + static_cast<ptrdiff_t>(keyLen)) - dataPtr);
    FUN_140295800(&m_priv->m_metadataOrUfsKey, dataPtr, copyLen); /* m_priv + 0x40 */
}

/* ============================================================================
 * [VA: 0x14046ae00 | MOBILeditForensic.exe.c:734009 | FUN_14046ae00]
 * Reconstructed: filesystem_library::CPhysicalEncryptionInfo::addFscryptKey
 *                (INFERRED name — validates 8-byte key descriptor + 1..64-byte
 *                raw key, updates matching descriptor in-place or appends a new
 *                `0x48`-byte `SFscryptKeyRecord0x48` to `m_priv + 0x28`)
 * Original unit: PhysicalEncryptionInfo.cpp (line 92 / 0x5c)
 * ============================================================================ */
void CPhysicalEncryptionInfo::addFscryptKey(QByteArray *descriptorBytes,
                                            QByteArray *keyBytes)
{
    const int keySize = *reinterpret_cast<const int *>(
        *reinterpret_cast<const char *const *>(keyBytes) + 4);        /* keyBytes->size() */
    const int descriptorSize = *reinterpret_cast<const int *>(
        *reinterpret_cast<const char *const *>(descriptorBytes) + 4); /* descriptorBytes->size() */

    if (keySize == 0 || keySize > 0x40 || descriptorSize != 8) {
        /* Thread-safe lazy static logger initialization in Ghidra lines 3175–3188:
         *   if (DAT_143676a10 == nullptr) {
         *       EnterCriticalSection(&DAT_143676a68);
         *       if (DAT_143676a10 == nullptr) {
         *           void *mem = FUN_140e361a4(0x58);
         *           DAT_143676a10 = mem ? FUN_1405643d0(mem) : nullptr;
         *           DAT_143676a90 = 1;
         *       }
         *       LeaveCriticalSection(&DAT_143676a68);
         *   }
         * Followed by `FUN_140565240(DAT_143676a10, &streamHolder, 2, ...)`
         * and virtual stream flush/delete.
         * QMessageLogger — PhysicalEncryptionInfo.cpp:92 (0x5c), QtMsgType 2 (qWarning) */
        qWarning() << "Invalid key size: " << keySize
                   << ", or descriptor size: " << descriptorSize;
        return;
    }

    /* Search existing `0x48`-byte records at `m_priv + 0x28` for matching 8-byte descriptor. */
    SFscryptKeyRecordVector *vec = &m_priv->m_fscryptKeys;
    const size_t recordCount = static_cast<size_t>(vec->end - vec->begin);
    for (size_t idx = 0; idx < recordCount; ++idx) {
        const uint64_t *descPtr = reinterpret_cast<const uint64_t *>(
            QByteArray::operator_void_const____ptr64(descriptorBytes));
        if (vec->begin[idx].descriptor8 == *descPtr) {
            const void *rawKeySrc = QByteArray::operator_void_const____ptr64(keyBytes);
            memcpy(vec->begin[idx].rawKey, rawKeySrc, static_cast<size_t>(keySize));
            return;
        }
    }

    /* Build new 72-byte (`0x48` B) record on stack (note: matches original stack
     * buffer behavior where trailing bytes past `keySize` in `rawKey[64]` are not zeroed)
     * and push_back into `m_priv->m_fscryptKeys`. */
    SFscryptKeyRecord0x48 newRecord;
    const uint64_t *descPtr = reinterpret_cast<const uint64_t *>(
        QByteArray::operator_void_const____ptr64(descriptorBytes));
    newRecord.descriptor8 = *descPtr;

    const void *rawKeySrc = QByteArray::operator_void_const____ptr64(keyBytes);
    memcpy(newRecord.rawKey, rawKeySrc, static_cast<size_t>(keySize));

    if (vec->end == vec->cap_end) {
        emplaceReallocateKeyRecord(vec, vec->end, &newRecord); /* FUN_14046a840 */
    } else {
        *vec->end = newRecord;
        vec->end += 1; /* +0x48 bytes */
    }
}

/* ============================================================================
 * [VA: 0x14046b0a0 | MOBILeditForensic.exe.c:734112 | FUN_14046b0a0]
 * Reconstructed: filesystem_library::CPhysicalEncryptionInfo::createCryptContextCallback
 *                (Callback installed at `m_priv + 0x00` in `FUN_14046aa70`)
 * Original unit: PhysicalEncryptionInfo.cpp
 * Ghidra body:
 *   1. Receives `privCallbackTable` (`param_1 == m_priv`), resolves
 *      `owner = *(privCallbackTable + 0x20)` and `d = owner->m_priv` (`*(owner + 0x08)`).
 *   2. Selects optional `outputBuffer = (d->m_hasOutputBuffer != 0) ? &d->m_outputBufferD : nullptr`.
 *   3. Calls `qunlocking::createCryptContextsForRecords` (`FUN_140492900` in `CryptContext.cpp`)
 *      with `(xattrRecord, xattrSize, &d->m_fscryptKeys, &d->m_metadataOrUfsKey,
 *      keyIndexOrInode, d->m_blockParam, &d->m_saltByteArrayD, d->m_variantFlags, outputBuffer)`.
 *   4. If a valid `CCryptContextGenericBase*` is returned and `d->m_cachedKeySize` (`+0x60`)
 *      is still 0, caches `qunlocking::getContextKeySize(ctx)` (`FUN_140494bc0`) at `d + 0x60`.
 * ============================================================================ */
void *CPhysicalEncryptionInfo::createCryptContextCallback(
    Private *privCallbackTable,
    void *xattrRecord,
    uint16_t xattrSize,
    uint32_t keyIndexOrInode)
{
    if (privCallbackTable == nullptr) {
        return nullptr;
    }

    CPhysicalEncryptionInfo *owner = privCallbackTable->m_owner; /* +0x20 */
    Private *d = owner->m_priv;                                  /* *(owner + 0x08) */

    void *outputBuffer = &d->m_outputBufferD;                    /* d + 0x80 */
    if (d->m_hasOutputBuffer == 0) {                             /* *(char*)(d + 0x78) == '\0' */
        outputBuffer = nullptr;
    }

    void *cryptCtx = qunlocking::createCryptContextsForRecords(
        xattrRecord,
        xattrSize,
        reinterpret_cast<void **>(&d->m_fscryptKeys),            /* d + 0x28 */
        &d->m_metadataOrUfsKey,                                  /* d + 0x40 */
        keyIndexOrInode,
        reinterpret_cast<void *>(d->m_blockParam),               /* *(d + 0x68) */
        reinterpret_cast<QByteArray *>(&d->m_saltByteArrayD),    /* d + 0x70 */
        d->m_variantFlags,                                       /* *(uint32_t*)(d + 100) */
        outputBuffer);

    if (cryptCtx != nullptr && owner->m_priv->m_cachedKeySize == 0) {
        owner->m_priv->m_cachedKeySize = static_cast<uint32_t>(
            qunlocking::getContextKeySize(reinterpret_cast<longlong>(cryptCtx))); /* FUN_140494bc0 */
    }
    return cryptCtx;
}

} // namespace filesystem_library
