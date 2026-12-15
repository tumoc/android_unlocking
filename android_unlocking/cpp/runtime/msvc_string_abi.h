/*
 * runtime/msvc_string_abi.h
 * Exact MSVC v143 x64 std::string (MsvcStdString, 0x20 B) & std::vector
 * memory allocator helpers (including the >= 0x1000 32-byte aligned `[ptr - 8] = raw`
 * big-allocation header expected by inline Ghidra destructors across all 29 .cpp units).
 */
#ifndef MOBILEDIT_QUNLOCKING_RUNTIME_MSVC_STRING_ABI_H
#define MOBILEDIT_QUNLOCKING_RUNTIME_MSVC_STRING_ABI_H

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/android_unlocking_structs.h"

#if defined(QUNLOCKING_STANDALONE_PLUGIN_DLL)
inline void *FUN_140e361a4(size_t size) { return ::operator new(size ? size : 1); }
inline void  thunk_FUN_140e3676c(void *block) { ::operator delete(block); }
#else
void *FUN_140e361a4(size_t size);
void  thunk_FUN_140e3676c(void *block);
#endif

namespace qunlocking_abi {

inline void *msvcAllocBytes(size_t bytes) noexcept {
    if (bytes == 0) {
        return FUN_140e361a4(1);
    }
    if (bytes > 0xFFFU) {
        size_t rawSize = bytes + 0x27U;
        void *raw = FUN_140e361a4(rawSize);
        if (!raw) return nullptr;
        uintptr_t aligned = (reinterpret_cast<uintptr_t>(raw) + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
        *reinterpret_cast<void **>(aligned - 8U) = raw;
        return reinterpret_cast<void *>(aligned);
    }
    return FUN_140e361a4(bytes);
}

inline void msvcFreeBytes(void *ptr, size_t allocBytes) noexcept {
    if (!ptr) return;
    if (allocBytes > 0xFFFU) {
        void *raw = *reinterpret_cast<void **>(reinterpret_cast<uintptr_t>(ptr) - 8U);
        thunk_FUN_140e3676c(raw);
    } else {
        thunk_FUN_140e3676c(ptr);
    }
}

inline const char *msvcStrData(const MsvcStdString *s) noexcept {
    if (!s) return "";
    return (s->capacity > 0xFU) ? s->u.heap_ptr : s->u.inline_buf;
}

inline char *msvcStrMutableData(MsvcStdString *s) noexcept {
    if (!s) return nullptr;
    return (s->capacity > 0xFU) ? s->u.heap_ptr : s->u.inline_buf;
}

inline void msvcStrInitEmpty(MsvcStdString *s) noexcept {
    if (!s) return;
    memset(s->u.inline_buf, 0, sizeof(s->u.inline_buf));
    s->size = 0;
    s->capacity = 0xFU;
}

inline void msvcStrTidy(MsvcStdString *s) noexcept {
    if (!s) return;
    if (s->capacity > 0xFU && s->u.heap_ptr != nullptr) {
        msvcFreeBytes(s->u.heap_ptr, static_cast<size_t>(s->capacity + 1ULL));
    }
    msvcStrInitEmpty(s);
}

/* Constructs a brand-new MsvcStdString in uninitialized memory `dst` */
inline MsvcStdString *msvcStrConstruct(MsvcStdString *dst, const void *data, size_t len) noexcept {
    if (!dst) return nullptr;
    msvcStrInitEmpty(dst);
    if (len < 0x10U) {
        if (len > 0 && data) {
            memcpy(dst->u.inline_buf, data, len);
        }
        dst->u.inline_buf[len] = '\0';
        dst->size = len;
        dst->capacity = 0xFU;
        return dst;
    }
    size_t cap = len | 0xFU;
    if (cap < 0x1FU) cap = 0x1FU;
    char *buf = static_cast<char *>(msvcAllocBytes(cap + 1U));
    if (!buf) return dst;
    if (data && len > 0) {
        memcpy(buf, data, len);
    } else if (len > 0) {
        memset(buf, 0, len);
    }
    buf[len] = '\0';
    dst->u.heap_ptr = buf;
    dst->size = len;
    dst->capacity = cap;
    return dst;
}

inline MsvcStdString *msvcStrConstructFill(MsvcStdString *dst, size_t len, char ch) noexcept {
    if (!dst) return nullptr;
    msvcStrInitEmpty(dst);
    if (len < 0x10U) {
        if (len > 0) {
            memset(dst->u.inline_buf, static_cast<unsigned char>(ch), len);
        }
        dst->u.inline_buf[len] = '\0';
        dst->size = len;
        dst->capacity = 0xFU;
        return dst;
    }
    size_t cap = len | 0xFU;
    if (cap < 0x1FU) cap = 0x1FU;
    char *buf = static_cast<char *>(msvcAllocBytes(cap + 1U));
    if (!buf) return dst;
    memset(buf, static_cast<unsigned char>(ch), len);
    buf[len] = '\0';
    dst->u.heap_ptr = buf;
    dst->size = len;
    dst->capacity = cap;
    return dst;
}

/* Assigns (data, len) to an ALREADY INITIALIZED MsvcStdString `dst` */
inline MsvcStdString *msvcStrAssign(MsvcStdString *dst, const void *data, size_t len) noexcept {
    if (!dst) return nullptr;
    if (dst->capacity < 0xFU) dst->capacity = 0xFU;
    /* Copy source first in case `data` aliases `dst`'s own buffer */
    if (dst->capacity >= len && (dst->capacity == 0xFU || dst->u.heap_ptr != nullptr)) {
        char *buf = msvcStrMutableData(dst);
        if (len > 0 && data && buf != data) {
            memmove(buf, data, len);
        } else if (len > 0 && !data) {
            memset(buf, 0, len);
        }
        buf[len] = '\0';
        dst->size = len;
        return dst;
    }
    MsvcStdString tmp;
    msvcStrConstruct(&tmp, data, len);
    msvcStrTidy(dst);
    *dst = tmp;
    return dst;
}

inline MsvcStdString *msvcStrCopyConstruct(MsvcStdString *dst, const MsvcStdString *src) noexcept {
    if (!dst) return nullptr;
    if (!src) {
        msvcStrInitEmpty(dst);
        return dst;
    }
    return msvcStrConstruct(dst, msvcStrData(src), static_cast<size_t>(src->size));
}

inline MsvcStdString *msvcStrCopyAssign(MsvcStdString *dst, const MsvcStdString *src) noexcept {
    if (!dst || dst == src) return dst;
    if (!src) {
        msvcStrTidy(dst);
        return dst;
    }
    return msvcStrAssign(dst, msvcStrData(src), static_cast<size_t>(src->size));
}

inline MsvcStdString *msvcStrAppend(MsvcStdString *dst, const void *data, size_t len) noexcept {
    if (!dst) return nullptr;
    if (dst->capacity < 0xFU) dst->capacity = 0xFU;
    if (len == 0) return dst;
    size_t oldLen = static_cast<size_t>(dst->size);
    size_t newLen = oldLen + len;
    if (dst->capacity >= newLen) {
        char *buf = msvcStrMutableData(dst);
        if (data) {
            memmove(buf + oldLen, data, len);
        } else {
            memset(buf + oldLen, 0, len);
        }
        buf[newLen] = '\0';
        dst->size = newLen;
        return dst;
    }
    size_t newCap = newLen | 0xFU;
    if (newCap < 0x1FU) newCap = 0x1FU;
    if (newCap < dst->capacity * 2) {
        newCap = (dst->capacity * 2) | 0xFU;
    }
    char *buf = static_cast<char *>(msvcAllocBytes(newCap + 1U));
    if (!buf) return dst;
    if (oldLen > 0) {
        memcpy(buf, msvcStrData(dst), oldLen);
    }
    if (data) {
        memcpy(buf + oldLen, data, len);
    } else {
        memset(buf + oldLen, 0, len);
    }
    buf[newLen] = '\0';
    msvcStrTidy(dst);
    dst->u.heap_ptr = buf;
    dst->size = newLen;
    dst->capacity = newCap;
    return dst;
}

inline MsvcStdString *msvcStrAppendFill(MsvcStdString *dst, size_t count, char ch) noexcept {
    if (!dst) return nullptr;
    if (dst->capacity < 0xFU) dst->capacity = 0xFU;
    if (count == 0) return dst;
    size_t oldLen = static_cast<size_t>(dst->size);
    size_t newLen = oldLen + count;
    if (dst->capacity >= newLen) {
        char *buf = msvcStrMutableData(dst);
        memset(buf + oldLen, static_cast<unsigned char>(ch), count);
        buf[newLen] = '\0';
        dst->size = newLen;
        return dst;
    }
    size_t newCap = newLen | 0xFU;
    if (newCap < 0x1FU) newCap = 0x1FU;
    if (newCap < dst->capacity * 2) {
        newCap = (dst->capacity * 2) | 0xFU;
    }
    char *buf = static_cast<char *>(msvcAllocBytes(newCap + 1U));
    if (!buf) return dst;
    if (oldLen > 0) {
        memcpy(buf, msvcStrData(dst), oldLen);
    }
    memset(buf + oldLen, static_cast<unsigned char>(ch), count);
    buf[newLen] = '\0';
    msvcStrTidy(dst);
    dst->u.heap_ptr = buf;
    dst->size = newLen;
    dst->capacity = newCap;
    return dst;
}

inline void msvcStrResizeFill(MsvcStdString *dst, size_t newLen, char ch) noexcept {
    if (!dst) return;
    if (dst->capacity < 0xFU) dst->capacity = 0xFU;
    size_t oldLen = static_cast<size_t>(dst->size);
    if (newLen <= oldLen) {
        char *buf = msvcStrMutableData(dst);
        buf[newLen] = '\0';
        dst->size = newLen;
    } else {
        msvcStrAppendFill(dst, newLen - oldLen, ch);
    }
}

} // namespace qunlocking_abi

#endif // MOBILEDIT_QUNLOCKING_RUNTIME_MSVC_STRING_ABI_H
