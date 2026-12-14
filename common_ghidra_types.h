/*
 * common_ghidra_types.h
 * Base Ghidra 12.1.4 C Decompiler primitive typedefs & forward declarations
 * Extracted from F:\mobile_edit\MOBILeditForensic.exe.c (PE64 x86_64 MSVC v143)
 * Target SHA-256: f09fc96de4905ffd42511b80c30a445a917b1eb6c215183fef2ff9f5d30350c3
 */
#ifndef MOBILEDIT_COMMON_GHIDRA_TYPES_H
#define MOBILEDIT_COMMON_GHIDRA_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef unsigned char       undefined;
typedef unsigned char       undefined1;
typedef unsigned short      undefined2;
typedef unsigned int        undefined4;
typedef unsigned long long  undefined8;

typedef unsigned char       byte;
typedef unsigned char       uchar;
typedef unsigned short      ushort;
typedef unsigned short      word;
typedef unsigned int        uint;
typedef unsigned int        dword;
typedef unsigned long       ulong;
typedef long long           longlong;
typedef unsigned long long  ulonglong;
typedef unsigned long long  qword;
typedef unsigned long long  __uint64;
typedef unsigned short      wchar16;

/* MSVC x64 SSO std::string / std::vector<uint8_t> memory layouts observed in Ghidra pseudocode */
typedef struct MsvcStdString {
    union {
        char     inline_buf[16];
        char    *heap_ptr;
    } u;
    uint64_t size;      /* +0x10 */
    uint64_t capacity;  /* +0x18 (0x0F when inline SSO) */
} MsvcStdString;

typedef struct MsvcStdVectorBytes {
    uint8_t *begin;     /* +0x00 */
    uint8_t *end;       /* +0x08 */
    uint8_t *cap_end;   /* +0x10 */
} MsvcStdVectorBytes;

typedef struct MsvcStdMapHeader {
    void    *head_node; /* +0x00 (_Myhead red-black tree sentinel; node+0x19 == _Isnil) */
    uint64_t size;      /* +0x08 (_Mysize) */
} MsvcStdMapHeader;

/* Opaque forward declarations for linked OpenSSL (libcrypto-1_1x64vc143.dll), Qt5, and OpenCL */
typedef struct aes_key_st      AES_KEY;
typedef struct evp_cipher_st   EVP_CIPHER;
typedef struct evp_cipher_ctx_st EVP_CIPHER_CTX;
typedef struct evp_md_st       EVP_MD;
typedef struct evp_pkey_ctx_st EVP_PKEY_CTX;
typedef struct QByteArray      QByteArray;
typedef struct QString         QString;
typedef struct QTextStream     QTextStream;
typedef void                  *cl_context;
typedef void                  *cl_command_queue;
typedef void                  *cl_mem;
typedef void                  *cl_program;
typedef void                  *cl_kernel;

#endif /* MOBILEDIT_COMMON_GHIDRA_TYPES_H */
