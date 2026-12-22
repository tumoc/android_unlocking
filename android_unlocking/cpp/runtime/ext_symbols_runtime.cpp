/*
 * runtime/ext_symbols_runtime.cpp
 * Reconstructed runtime & cross-TU bridges for `qunlocking`:
 *   1. MSVC v143 x64 heap & MsvcStdString (0x20 B) primitives (FUN_140e361a4,
 *      thunk_FUN_140e3676c, FUN_1400f48a0, FUN_1400ff800, FUN_140293c50,
 *      FUN_140295800, FUN_14030e920, FUN_1403137b0, FUN_14030e3d0, FUN_14036d7c0,
 *      FUN_1403d2fd0, FUN_140388140, etc.)
 *   2. qutils::AES & qutils::EncryptionUtils cryptographic helpers (FUN_1405db000,
 *      FUN_1405db060, FUN_1405db0c0, FUN_1405db950, FUN_1403e88e0, FUN_1405e0720,
 *      FUN_1405e09b0, FUN_1405e0b10, FUN_1405e0d10, FUN_1405e0e10, FUN_140494f50)
 *   3. Cross-TU class bridges (BlockDecryptor ctors FUN_140468df0/fa0/9180,
 *      CryptContext 9 vftables & dtor body FUN_140491fd0, CPhysicalCryptoEngine /
 *      CPasswordCracker / CGpuPasswordCracker / CPhysicalCracker base methods)
 *   4. OpenCL buffer stubs & .rdata constants (PTR_*, DAT_*)
 */
#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/crypto_engine.h"
#include "qunlocking/device_crypto_engine.h"
#include "qunlocking/cpassword_cracker.h"
#include "qunlocking/PhysicalCracker.h"
#include "qunlocking/CryptContext.h"
#include "qunlocking/live_device_comm.h"
#include "cng_primitives.h"
#include "msvc_string_abi.h"

#include <atomic>
#include <cstdio>
#include <intrin.h>
#include <stdexcept>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * 1. Core Heap, Synchronization & Exception Guards
 * ============================================================================ */
void *FUN_140e361a4(size_t size) {
    return malloc(size ? size : 1);
}

namespace qunlocking {
void *FUN_140e361a4(size_t size) {
    return ::FUN_140e361a4(size);
}
} // namespace qunlocking

void FUN_140e3676c(void *block) {
    free(block);
}

void thunk_FUN_140e3676c(void *block) {
    free(block);
}

void thunk_FUN_140e3676c(void *block, uint64_t /*size*/) {
    free(block);
}

void FUN_140e3681c(uint64_t *block) { free(block); }
void FUN_140e3681c(int *block)      { free(block); }

char *FUN_1400ea8f0(size_t bytes) {
    return static_cast<char *>(qunlocking_abi::msvcAllocBytes(bytes));
}

void FUN_1400f32c0(void *ptr, size_t bytes) {
    qunlocking_abi::msvcFreeBytes(ptr, bytes);
}

void LOCK(void) {}
void UNLOCK(void) {}

void FUN_1400e35b0(void) { throw std::length_error("qunlocking: size overflow"); }
void FUN_1400e7ad0(void) { throw std::length_error("qunlocking: string too long"); }
void FUN_1400eab20(void) { throw std::bad_array_new_length(); }
void FUN_140313770(void) { throw std::length_error("qunlocking: length_error"); }
void FUN_140313790(void) { throw std::out_of_range("qunlocking: out_of_range"); }
void std__Xlength_error(const char *msg) { throw std::length_error(msg ? msg : "length_error"); }

namespace qunlocking {
void FUN_1400e7ad0(void) { ::FUN_1400e7ad0(); }
void FUN_1400eab20(void) { ::FUN_1400eab20(); }
} // namespace qunlocking

/* ============================================================================
 * 2. MSVC x64 std::string (MsvcStdString, 0x20 B) Core Operations
 * ============================================================================ */
extern "C" {

void *c_msvc_str_tidy(void *s) {
    qunlocking_abi::msvcStrTidy(static_cast<MsvcStdString *>(s));
    return nullptr;
}

void *c_msvc_str_construct(void *dst, const void *data, size_t len) {
    return qunlocking_abi::msvcStrConstruct(static_cast<MsvcStdString *>(dst), data, len);
}

void *c_msvc_str_assign(void *dst, const void *data, size_t len) {
    return qunlocking_abi::msvcStrAssign(static_cast<MsvcStdString *>(dst), data, len);
}

void *c_msvc_str_copy_ctor(void *dst, const void *src) {
    return qunlocking_abi::msvcStrCopyConstruct(
        static_cast<MsvcStdString *>(dst),
        static_cast<const MsvcStdString *>(src));
}

void *c_msvc_str_assign_or_copy(void *dstRaw, const void *srcRaw) {
    auto *dst = static_cast<MsvcStdString *>(dstRaw);
    const auto *src = static_cast<const MsvcStdString *>(srcRaw);
    if (!dst) return nullptr;
    /* In Ghidra callers like CFileBased::deriveScryptOrDefaultKey (out = &holder.strA),
     * `dst` may already hold a valid SSO/heap MsvcStdString or be zero-initialized.
     * Only tidy if `dst` clearly holds a plausible initialized heap string (`capacity > 0xF && capacity <= 0x40000000 && size <= capacity`). */
    if (dst->capacity > 0xFULL && dst->capacity <= 0x40000000ULL &&
        dst->size <= dst->capacity && dst->u.heap_ptr != nullptr) {
        return qunlocking_abi::msvcStrCopyAssign(dst, src);
    }
    return qunlocking_abi::msvcStrCopyConstruct(dst, src);
}

void *c_msvc_str_copy_assign(void *dst, const void *src) {
    return qunlocking_abi::msvcStrCopyAssign(
        static_cast<MsvcStdString *>(dst),
        static_cast<const MsvcStdString *>(src));
}

void *c_msvc_str_append(void *dst, const void *data, size_t len) {
    return qunlocking_abi::msvcStrAppend(static_cast<MsvcStdString *>(dst), data, len);
}

void *c_msvc_str_replace(void *dstRaw, size_t pos, size_t count, const void *data, size_t len) {
    auto *dst = static_cast<MsvcStdString *>(dstRaw);
    if (!dst) return nullptr;
    const size_t curLen = static_cast<size_t>(dst->size);
    if (pos >= curLen) {
        return qunlocking_abi::msvcStrAppend(dst, data, len);
    }
    if (pos == 0 && count >= curLen) {
        return qunlocking_abi::msvcStrAssign(dst, data, len);
    }
    size_t remCount = (pos + count > curLen) ? (curLen - pos) : count;
    const char *curPtr = qunlocking_abi::msvcStrData(dst);
    MsvcStdString tmp;
    qunlocking_abi::msvcStrConstruct(&tmp, curPtr, pos);
    if (len > 0) qunlocking_abi::msvcStrAppend(&tmp, data, len);
    if (pos + remCount < curLen) {
        qunlocking_abi::msvcStrAppend(&tmp, curPtr + pos + remCount, curLen - (pos + remCount));
    }
    qunlocking_abi::msvcStrTidy(dst);
    *dst = tmp;
    return dst;
}

void *c_msvc_str_append_fill4(void *dst, size_t /*pos*/, size_t count, char ch) {
    return qunlocking_abi::msvcStrAppendFill(static_cast<MsvcStdString *>(dst), count, ch);
}

void *c_msvc_str_append_fill5(void *dst, size_t count, size_t /*noise*/, size_t /*count2*/, char ch) {
    return qunlocking_abi::msvcStrAppendFill(static_cast<MsvcStdString *>(dst), count, ch);
}

void c_msvc_str_construct_fill(void *dst, size_t newLen, char ch) {
    qunlocking_abi::msvcStrConstructFill(static_cast<MsvcStdString *>(dst), newLen, ch);
}

void c_msvc_str_resize_fill(void *dst, size_t newLen, char ch) {
    qunlocking_abi::msvcStrResizeFill(static_cast<MsvcStdString *>(dst), newLen, ch);
}

void c_msvc_str_reserve(void *dstRaw, int64_t newCapSigned) {
    auto *dst = static_cast<MsvcStdString *>(dstRaw);
    if (!dst || newCapSigned <= 0) return;
    if (dst->capacity < 0xFU) dst->capacity = 0xFU;
    size_t reqCap = static_cast<size_t>(newCapSigned);
    if (reqCap <= dst->capacity) return;
    size_t newCap = reqCap | 0xFU;
    if (newCap < 0x1FU) newCap = 0x1FU;
    char *buf = static_cast<char *>(qunlocking_abi::msvcAllocBytes(newCap + 1U));
    if (!buf) return;
    size_t curLen = static_cast<size_t>(dst->size);
    if (curLen > 0) {
        memcpy(buf, qunlocking_abi::msvcStrData(dst), curLen);
    }
    buf[curLen] = '\0';
    qunlocking_abi::msvcStrTidy(dst);
    dst->u.heap_ptr = buf;
    dst->size = curLen;
    dst->capacity = newCap;
}

} // extern "C"

void FUN_1400f4840(void *s) { qunlocking_abi::msvcStrTidy(static_cast<MsvcStdString *>(s)); }
void FUN_1400f47c0(MsvcStdString *s, char *data, size_t cap) {
    if (data) qunlocking_abi::msvcFreeBytes(data, cap + 1U);
    if (s) qunlocking_abi::msvcStrInitEmpty(s);
}
void FUN_1400f47c0(void *s, void *data, size_t cap) {
    if (data) qunlocking_abi::msvcFreeBytes(data, cap + 1U);
    if (s) qunlocking_abi::msvcStrInitEmpty(static_cast<MsvcStdString *>(s));
}

int64_t FUN_1400f8e60(const void *hay, int64_t hayLen, int64_t startPos,
                      const void *needle, int64_t needleLen) {
    if (!hay || hayLen < 0 || startPos < 0 || needleLen < 0) return -1;
    if (needleLen == 0) return (startPos <= hayLen) ? startPos : -1;
    if (!needle || startPos + needleLen > hayLen) return -1;
    const auto *h = static_cast<const uint8_t *>(hay);
    const auto *n = static_cast<const uint8_t *>(needle);
    for (int64_t i = startPos; i + needleLen <= hayLen; ++i) {
        if (memcmp(h + i, n, static_cast<size_t>(needleLen)) == 0) {
            return i;
        }
    }
    return -1;
}

namespace qunlocking {
void FUN_1402a5460(MsvcStdString *dst, const char *cstr) {
    qunlocking_abi::msvcStrAssign(dst, cstr, cstr ? strlen(cstr) : 0);
}
} // namespace qunlocking

void FUN_140388140(MsvcStdString *out, uint64_t /*unused*/,
                   MsvcStdString *lhs, MsvcStdString *rhs) {
    if (!out) return;
    MsvcStdString res;
    qunlocking_abi::msvcStrInitEmpty(&res);
    if (lhs && lhs->size > 0) {
        qunlocking_abi::msvcStrAppend(&res, qunlocking_abi::msvcStrData(lhs), static_cast<size_t>(lhs->size));
    }
    if (rhs && rhs->size > 0) {
        qunlocking_abi::msvcStrAppend(&res, qunlocking_abi::msvcStrData(rhs), static_cast<size_t>(rhs->size));
    }
    *out = res;
}

void FUN_140388140(MsvcStdString *out, void *unused,
                   MsvcStdString *lhs, MsvcStdString *rhs) {
    FUN_140388140(out, reinterpret_cast<uintptr_t>(unused), lhs, rhs);
}

/* ============================================================================
 * 3. qutils::AES & qutils::EncryptionUtils Cryptographic Primitives
 *    Exact semantics verified from MOBILeditForensic.exe.c:984685..990540
 * ============================================================================ */
extern "C" {

size_t c_qutils_aes_crypt(int mode,
                          const void *inBuf, uint64_t inLen,
                          const void *keyData, uint64_t keyLen,
                          void *outBuf, uint64_t outMaxLen,
                          const void *ivData, int paddingFlag,
                          bool isEncrypt) {
    if (!inBuf && inLen > 0) return 0;
    if (!keyData) return 0;
    const auto *in  = static_cast<const uint8_t *>(inBuf);
    const auto *key = static_cast<const uint8_t *>(keyData);
    const auto *iv  = static_cast<const uint8_t *>(ivData);

    const size_t workCap = static_cast<size_t>(inLen) + 32U;
    std::vector<uint8_t> work(workCap, 0);
    size_t written = 0;

    switch (mode) {
    case 0: { /* AES-ECB */
        size_t alignedLen = isEncrypt
            ? static_cast<size_t>(inLen)
            : (static_cast<size_t>(inLen) & ~static_cast<size_t>(0xFU));
        if (paddingFlag != 0 && isEncrypt) {
            size_t pad = 16U - (static_cast<size_t>(inLen) % 16U);
            std::vector<uint8_t> padded(static_cast<size_t>(inLen) + pad, static_cast<uint8_t>(pad));
            if (inLen > 0) memcpy(padded.data(), in, static_cast<size_t>(inLen));
            if (qunlocking_cng::aesEcbCrypt(true, key, static_cast<size_t>(keyLen),
                                            padded.data(), padded.size(), work.data())) {
                written = padded.size();
            }
        } else if (alignedLen > 0 && (alignedLen % 16U) == 0) {
            if (qunlocking_cng::aesEcbCrypt(isEncrypt, key, static_cast<size_t>(keyLen),
                                            in, alignedLen, work.data())) {
                written = alignedLen;
                if (!isEncrypt && paddingFlag != 0 && written >= 16) {
                    uint8_t pad = work[written - 1];
                    if (pad == 0 || pad > 16) return 0;
                    for (size_t k = 0; k < pad; ++k) {
                        if (work[written - 1 - k] != pad) return 0;
                    }
                    written -= pad;
                }
            }
        }
        break;
    }
    case 1: /* AES-CBC */
        written = qunlocking_cng::aesCbcCrypt(
            isEncrypt, paddingFlag != 0,
            key, static_cast<size_t>(keyLen), iv,
            in, static_cast<size_t>(inLen),
            work.data(), work.size());
        break;
    case 2: /* AES-XTS (keyLen 32 = AES-128-XTS, keyLen 64 = AES-256-XTS) */
        written = qunlocking_cng::aesXtsCrypt(
            isEncrypt,
            key, static_cast<size_t>(keyLen), iv,
            in, static_cast<size_t>(inLen),
            work.data(), work.size());
        break;
    case 3: /* AES-OFB */
        written = qunlocking_cng::aesOfbCrypt(
            key, static_cast<size_t>(keyLen), iv,
            in, static_cast<size_t>(inLen),
            work.data(), work.size());
        break;
    case 4: /* AES-CTR */
        written = qunlocking_cng::aesCtrCrypt(
            key, static_cast<size_t>(keyLen), iv,
            in, static_cast<size_t>(inLen),
            work.data(), work.size());
        break;
    case 5: /* AES-CBC-CTS (NIST SP 800-38A CS3) */
        written = qunlocking_cng::aesCbcCtsCrypt(
            isEncrypt,
            key, static_cast<size_t>(keyLen), iv,
            in, static_cast<size_t>(inLen),
            work.data(), work.size());
        break;
    default:
        return 0;
    }

    if (written == 0) return 0;
    size_t nOut = (outMaxLen < written) ? static_cast<size_t>(outMaxLen) : written;
    if (outBuf && nOut > 0) {
        memcpy(outBuf, work.data(), nOut);
    }
    return nOut;
}

uint64_t c_FUN_1405db000(int mode, const void *inBuf, uint64_t inLen,
                         const void *keyData, uint64_t keyLen,
                         void *outBuf, uint64_t outMaxLen,
                         const void *ivData, int paddingFlag) {
    return c_qutils_aes_crypt(mode, inBuf, inLen, keyData, keyLen,
                              outBuf, outMaxLen, ivData, paddingFlag, false);
}

uint64_t c_FUN_1405db950(int mode, const void *inBuf, uint64_t inLen,
                         const void *keyData, uint64_t keyLen,
                         void *outBuf, uint64_t outMaxLen,
                         const void *ivData, int paddingFlag) {
    return c_qutils_aes_crypt(mode, inBuf, inLen, keyData, keyLen,
                              outBuf, outMaxLen, ivData, paddingFlag, true);
}

/* [VA: 0x1403e7960 | MOBILeditForensic.exe.c:634515 | 13_soc_hardware_key_manager_and_kirin.c]
 * Reconstructed: Kirin UFS 30-slot inline crypto key table unwrap via qutils::AES (FUN_1405db000).
 * mode == 0 -> AES-ECB decrypt, mode == 1 -> AES-CBC decrypt (with kUnwrapIv), padding = tail. */
void c_FUN_1403e7960(QByteArray *out, unsigned mode,
                     const MsvcStdString *ufsKeys, const MsvcStdString *ufsMasterKey,
                     const uint8_t iv[16], unsigned paddingFlag) {
    if (!out) return;
    *out = QByteArray();
    if (!ufsKeys || !ufsMasterKey || ufsKeys->size == 0 || ufsMasterKey->size == 0) {
        return;
    }
    const size_t cap = static_cast<size_t>(ufsKeys->size) + (paddingFlag & 0xFFU) * 16U;
    out->resize(static_cast<int>(cap));
    const size_t n = static_cast<size_t>(c_FUN_1405db000(
        static_cast<int>(mode),
        qunlocking_abi::msvcStrData(ufsKeys), ufsKeys->size,
        qunlocking_abi::msvcStrData(ufsMasterKey), ufsMasterKey->size,
        out->data(), cap,
        iv, static_cast<int>(paddingFlag & 0xFFU)));
    out->resize(static_cast<int>(n));
}

uint64_t c_FUN_1405db0c0(int aeadMode,
                         const void *inBuf, uint64_t inLen,
                         const void *keyData, uint64_t keyLen,
                         void *outBuf, uint64_t outMaxLen,
                         const void *ivData, uint64_t ivLen,
                         const void *tagData, uint64_t tagLen,
                         const void *aadData, uint64_t aadLen) {
    if (aeadMode != 0) return 0; /* 0 = AES-GCM */
    std::vector<uint8_t> tmp(inLen ? static_cast<size_t>(inLen) : 1U, 0);
    if (!qunlocking_cng::aesGcmDecrypt(
            static_cast<const uint8_t *>(keyData), static_cast<size_t>(keyLen),
            static_cast<const uint8_t *>(ivData),  static_cast<size_t>(ivLen),
            static_cast<const uint8_t *>(aadData), static_cast<size_t>(aadLen),
            static_cast<const uint8_t *>(tagData), static_cast<size_t>(tagLen),
            static_cast<const uint8_t *>(inBuf),   static_cast<size_t>(inLen),
            tmp.data())) {
        return 0;
    }
    uint64_t nCopy = (outMaxLen < inLen) ? outMaxLen : inLen;
    if (outBuf && nCopy > 0) {
        memcpy(outBuf, tmp.data(), static_cast<size_t>(nCopy));
    }
    return nCopy;
}

} // extern "C"

uint64_t FUN_1405db060(int mode, const void *inBuf, uint64_t inLen,
                       const void *keyData, uint64_t keyLen,
                       void *outBuf, uint64_t outMaxLen,
                       const void *ivData, int paddingFlag) {
    return c_FUN_1405db000(mode, inBuf, inLen, keyData, keyLen,
                           outBuf, outMaxLen, ivData, paddingFlag);
}

/* BlockDecryptor.cpp 6-arg SpanView AES encrypt wrapper (ESSIV SHA-256 -> AES-ECB) */
struct SpanView {
    const void *data;
    uint64_t    size;
};

MsvcStdString *FUN_1403e88e0(MsvcStdString *out, int mode,
                             const SpanView *inSpan, const SpanView *keySpan,
                             const SpanView *ivSpan, uint8_t paddingFlag) {
    if (!out) return nullptr;
    qunlocking_abi::msvcStrInitEmpty(out);
    if (!inSpan || !keySpan) return out;
    const size_t maxOut = static_cast<size_t>(inSpan->size) + 16U;
    std::vector<uint8_t> tmp(maxOut, 0);
    size_t written = c_qutils_aes_crypt(
        mode,
        inSpan->data, inSpan->size,
        keySpan->data, keySpan->size,
        tmp.data(), tmp.size(),
        (ivSpan && ivSpan->size > 0) ? ivSpan->data : nullptr,
        paddingFlag, true);
    qunlocking_abi::msvcStrConstruct(out, tmp.data(), written);
    return out;
}

/* AES-CMAC (.exe.c:990230) */
QByteArray *FUN_1405e0720(QByteArray *sret, QByteArray *key, QByteArray *msg) {
    uint8_t mac[16] = {0};
    if (key && qunlocking_cng::aesCmac(
                   reinterpret_cast<const uint8_t *>(key->constData()),
                   static_cast<size_t>(key->size()),
                   msg ? reinterpret_cast<const uint8_t *>(msg->constData()) : nullptr,
                   msg ? static_cast<size_t>(msg->size()) : 0,
                   mac)) {
        if (sret) new (sret) QByteArray(reinterpret_cast<const char *>(mac), 16);
    } else if (sret) {
        new (sret) QByteArray();
    }
    return sret;
}

namespace {
qunlocking_cng::HashAlg hashAlgFromEvpMdPtr(const void *md) noexcept {
    if (!md) return qunlocking_cng::kHashSha256;
    /* FakeEvpMd first field in openssl_cng_compat.cpp is HashAlg */
    int alg = *static_cast<const int *>(md);
    if (alg >= qunlocking_cng::kHashMd4 && alg <= qunlocking_cng::kHashSha512) {
        return static_cast<qunlocking_cng::HashAlg>(alg);
    }
    return qunlocking_cng::kHashSha256;
}
} // namespace

/* RFC 5869 HKDF-Expand (.exe.c:990358) */
QByteArray *FUN_1405e0b10(QByteArray *out, uint64_t mdRaw,
                          QByteArray *prk, QByteArray *info, int outLen) {
    if (!out) return nullptr;
    new (out) QByteArray();
    if (outLen <= 0 || !prk) return out;
    const auto alg = hashAlgFromEvpMdPtr(reinterpret_cast<const void *>(static_cast<uintptr_t>(mdRaw)));
    const int hashLen = static_cast<int>(qunlocking_cng::hashDigestSize(alg));
    if (hashLen <= 0) return out;
    const int nBlocks = (outLen + hashLen - 1) / hashLen;
    QByteArray prev;
    for (int i = 0; i < nBlocks; ++i) {
        QByteArray msg = prev;
        if (info && info->size() > 0) msg.append(*info);
        msg.append(static_cast<char>(i + 1));
        uint8_t block[64] = {0};
        size_t macLen = 0;
        qunlocking_cng::computeHmac(
            alg,
            prk->constData(), static_cast<size_t>(prk->size()),
            msg.constData(), static_cast<size_t>(msg.size()),
            block, &macLen);
        prev = QByteArray(reinterpret_cast<const char *>(block), hashLen);
        out->append(prev);
    }
    out->resize(outLen);
    return out;
}

/* RFC 5869 HKDF-Extract (.exe.c:990416): PRK = HMAC(md, salt_or_zeros, ikm) */
QByteArray *FUN_1405e0d10(QByteArray *out, uint64_t mdRaw,
                          QByteArray *ikm, QByteArray *salt) {
    if (!out) return nullptr;
    const auto alg = hashAlgFromEvpMdPtr(reinterpret_cast<const void *>(static_cast<uintptr_t>(mdRaw)));
    const int hashLen = static_cast<int>(qunlocking_cng::hashDigestSize(alg));
    QByteArray actualSalt = (salt && salt->size() > 0) ? *salt : QByteArray(hashLen, '\0');
    uint8_t prk[64] = {0};
    size_t macLen = 0;
    qunlocking_cng::computeHmac(
        alg,
        actualSalt.constData(), static_cast<size_t>(actualSalt.size()),
        ikm ? ikm->constData() : "", ikm ? static_cast<size_t>(ikm->size()) : 0,
        prk, &macLen);
    new (out) QByteArray(reinterpret_cast<const char *>(prk), hashLen);
    return out;
}

struct evp_md_st;
QByteArray *FUN_1405e0d10(QByteArray *out, const evp_md_st *md,
                          const void *ikm, const void *salt) {
    return FUN_1405e0d10(out, reinterpret_cast<uintptr_t>(md),
                         const_cast<QByteArray *>(static_cast<const QByteArray *>(ikm)),
                         const_cast<QByteArray *>(static_cast<const QByteArray *>(salt)));
}

/* Full RFC 5869 HKDF = Extract + Expand (.exe.c:990315) */
QByteArray *FUN_1405e09b0(QByteArray *out, const void *md,
                          const QByteArray *ikm, const QByteArray *salt,
                          const QByteArray *info, int outLen) {
    QByteArray prk;
    FUN_1405e0d10(&prk, reinterpret_cast<uintptr_t>(md),
                  const_cast<QByteArray *>(ikm),
                  const_cast<QByteArray *>(salt));
    return FUN_1405e0b10(out, reinterpret_cast<uintptr_t>(md),
                         &prk, const_cast<QByteArray *>(info), outLen);
}

/* One-shot HMAC-SHA256 (.exe.c:990449): out = HMAC-SHA256(key = param_2, msg = param_3) */
extern "C" QByteArray *c_FUN_1405e0e10(QByteArray *out, const QByteArray *key, const QByteArray *msg) {
    if (!out) return nullptr;
    uint8_t mac[32] = {0};
    size_t macLen = 0;
    qunlocking_cng::computeHmac(
        qunlocking_cng::kHashSha256,
        key ? key->constData() : "", key ? static_cast<size_t>(key->size()) : 0,
        msg ? msg->constData() : "", msg ? static_cast<size_t>(msg->size()) : 0,
        mac, &macLen);
    new (out) QByteArray(reinterpret_cast<const char *>(mac), 32);
    return out;
}

/* SipHash-2-4 streaming update (.exe.c:764959, paired with CryptContext.cpp FUN_140494bd0) */
uint64_t *FUN_140494f50(uint64_t *param_1, uint8_t *param_2, int64_t param_3) {
    uint64_t *puVar1 = param_1 + 5;
    uint8_t  *puVar2 = param_2 + param_3;
    uint64_t *puVar4 = reinterpret_cast<uint64_t *>(static_cast<uintptr_t>(param_1[5]));
    if (puVar2 <= param_2) goto check_block;
    for (;;) {
        while (puVar4 < puVar1 && param_2 < puVar2) {
            *reinterpret_cast<uint8_t *>(puVar4) = *param_2++;
            *puVar1 = *puVar1 + 1;
            puVar4 = reinterpret_cast<uint64_t *>(static_cast<uintptr_t>(*puVar1));
        }
check_block:
        if (puVar4 < puVar1) {
            return param_1;
        }
        puVar4 = param_1 + 4;
        uint64_t uVar5 = param_1[1];
        uint64_t uVar6 = param_1[0] + uVar5;
        uint64_t uVar9 = ((uVar5 >> 0x33) | (uVar5 << 0x0d)) ^ uVar6;
        uVar5 = (*puVar4) ^ param_1[3];
        uint64_t uVar8 = ((uVar5 >> 0x30) | (uVar5 << 0x10)) ^ (param_1[2] + uVar5);
        uVar5 = param_1[2] + uVar5 + uVar9;
        uVar6 = ((uVar6 >> 0x20) | (uVar6 << 0x20)) + uVar8;
        uVar9 = ((uVar9 >> 0x2f) | (uVar9 << 0x11)) ^ uVar5;
        uVar8 = ((uVar8 >> 0x2b) | (uVar8 << 0x15)) ^ uVar6;
        uVar6 = uVar6 + uVar9;
        uVar5 = ((uVar5 >> 0x20) | (uVar5 << 0x20)) + uVar8;
        uVar8 = ((uVar8 >> 0x30) | (uVar8 << 0x10)) ^ uVar5;
        uint64_t uVar7 = ((uVar6 >> 0x20) | (uVar6 << 0x20)) + uVar8;
        uVar6 = ((uVar9 >> 0x33) | (uVar9 << 0x0d)) ^ uVar6;
        param_1[3] = ((uVar8 >> 0x2b) | (uVar8 << 0x15)) ^ uVar7;
        uVar5 = uVar6 + uVar5;
        param_1[6] = param_1[6] + 8;
        param_1[0] = uVar7 ^ (*puVar4);
        *puVar1 = reinterpret_cast<uintptr_t>(puVar4);
        param_1[2] = (uVar5 >> 0x20) | (uVar5 << 0x20);
        param_1[1] = ((uVar6 >> 0x2f) | (uVar6 << 0x11)) ^ uVar5;
        puVar4 = reinterpret_cast<uint64_t *>(static_cast<uintptr_t>(*puVar1));
        if (puVar2 <= param_2) {
            return param_1;
        }
    }
}

/* ============================================================================
 * 4. Cross-TU Reconstructed Class & Vftable Bridges
 * ============================================================================ */

/* ---- BlockDecryptor.cpp constructors (called by AndroidDecryptRee.cpp) ---- */
namespace filesystem_library {
class CBlockDecryptor {
public:
    virtual void decryptSector(void *sectorBuf, uint64_t sectorIndex) = 0;
protected:
    uint64_t      m_sectorSize;
    int64_t       m_mtkPartitionLba;
    MsvcStdString m_masterKey;
};
class CFbeMetadataBlockDecryptor : public CBlockDecryptor {
public:
    explicit CFbeMetadataBlockDecryptor(MsvcStdString *masterKey);
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;
private:
    MsvcStdString m_zeroBuffer;
};
class CFdeBlockDecryptor : public CBlockDecryptor {
public:
    explicit CFdeBlockDecryptor(MsvcStdString *masterKey);
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;
protected:
    CFdeBlockDecryptor() = default;
    MsvcStdString m_essivSha256Key;
    MsvcStdString m_extraBuffer;
};
class CFdeMtkBlockDecryptor : public CFdeBlockDecryptor {
public:
    CFdeMtkBlockDecryptor(MsvcStdString *essivPrefix, MsvcStdString *masterKey);
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;
};
} // namespace filesystem_library

void *FUN_140468df0(void *mem, MsvcStdString *mk) {
    return mem ? new (mem) filesystem_library::CFbeMetadataBlockDecryptor(mk) : nullptr;
}
void *FUN_140468fa0(void *mem, MsvcStdString *mk) {
    return mem ? new (mem) filesystem_library::CFdeBlockDecryptor(mk) : nullptr;
}
void *FUN_140469180(void *mem, MsvcStdString *prefix, MsvcStdString *mk) {
    return mem ? new (mem) filesystem_library::CFdeMtkBlockDecryptor(prefix, mk) : nullptr;
}

/* ---- CryptContext.cpp base dtor body & 9 real 9-slot vftables ---- */
void FUN_140491fd0(int64_t self) {
    if (self != 0) {
        auto *mk = reinterpret_cast<MsvcStdString *>(static_cast<uintptr_t>(self) + 0x08);
        qunlocking_abi::msvcStrTidy(mk);
    }
}

namespace qunlocking {

/* Forward declarations of reconstructed CryptContext.cpp functions */
void *scalarDeletingDtorThunkGeneric(void *, unsigned int);
void *scalarDeletingDtorThunkV1(void *, unsigned int);
void *scalarDeletingDtorV1_2(void *, unsigned int);
void *scalarDeletingDtorV1_3(void *, unsigned int);
void *scalarDeletingDtorV1SamsungExt4(void *, unsigned int);
void *scalarDeletingDtorV1SamsungF2fs(void *, unsigned int);
void *scalarDeletingDtorThunkV2(void *, unsigned int);
void *scalarDeletingDtorV2_2(void *, unsigned int);
void *scalarDeletingDtorHuawei(void *, unsigned int);

uint8_t getEncryptionModeByte0(int64_t);
char    getEncryptionModeByteMapped0(int64_t);
uint8_t getFilenameEncryptionModeByte0(int64_t);
int64_t getInodeKeyRecordAt3c_0(int64_t);
int64_t getInodeKeyRecordAt40(int64_t);

uint64_t tryDeriveInodeKey(int64_t *, int64_t *, uint64_t, uint64_t);
uint8_t  deriveKeyFromInodeRecord(int64_t *, uint64_t, uint64_t, uint64_t);
bool     deriveInodeKeyV1Samsung(int64_t, uint64_t *);
uint64_t deriveMasterKeyHkdf512(int64_t, const MsvcStdString *);
uint64_t deriveHkdfSha512(int64_t, const MsvcStdString *);
uint64_t unwrapAndSelectUfsSlot(int64_t, uint64_t *, uint64_t *);

MsvcStdString *copyMasterKeyStringTo(void *, MsvcStdString *);
MsvcStdString *copyUfsSlotOrMasterKeyStringTo(void *, MsvcStdString *);
MsvcStdString *copyExtraKeyV1xStringTo(void *, MsvcStdString *);
MsvcStdString *copyExtraKeyV2_2StringTo(void *, MsvcStdString *);

MsvcStdVectorBytes *makeDescriptorVectorPlain(void *, MsvcStdVectorBytes *, uint64_t, uint32_t);
MsvcStdVectorBytes *makeDescriptorVectorKeyIndex(void *, MsvcStdVectorBytes *, uint64_t, uint32_t);
MsvcStdVectorBytes *makeDescriptorVectorBlockOffset(void *, MsvcStdVectorBytes *, int64_t);
MsvcStdVectorBytes *makeDescriptorVectorKeyedSha256(void *, MsvcStdVectorBytes *, uint64_t, int);
MsvcStdVectorBytes *makeDescriptorVectorV2_2KeyIndex(void *, MsvcStdVectorBytes *, uint64_t, uint32_t);
MsvcStdVectorBytes *makeDescriptorVectorHuawei(void *, MsvcStdVectorBytes *, uint64_t, uint32_t);

uint64_t *makeZeroNonceVector16(uint64_t, uint64_t *);
int64_t  *makeV2_2KeyIndexVector16(int64_t, int64_t *);

namespace {

const void *const s_vft_GenericBase[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorThunkGeneric),
    reinterpret_cast<const void *>(&getEncryptionModeByte0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt3c_0),
    reinterpret_cast<const void *>(&tryDeriveInodeKey),
    reinterpret_cast<const void *>(&deriveInodeKeyV1Samsung),
    reinterpret_cast<const void *>(&copyMasterKeyStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorPlain),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

const void *const s_vft_V1[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorThunkV1),
    reinterpret_cast<const void *>(&getEncryptionModeByte0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt3c_0),
    reinterpret_cast<const void *>(&tryDeriveInodeKey),
    reinterpret_cast<const void *>(&deriveInodeKeyV1Samsung),
    reinterpret_cast<const void *>(&copyMasterKeyStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorPlain),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

const void *const s_vft_V1_2[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorV1_2),
    reinterpret_cast<const void *>(&getEncryptionModeByte0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt3c_0),
    reinterpret_cast<const void *>(&tryDeriveInodeKey),
    reinterpret_cast<const void *>(&deriveInodeKeyV1Samsung),
    reinterpret_cast<const void *>(&copyExtraKeyV1xStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorKeyIndex),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

const void *const s_vft_V1_3[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorV1_3),
    reinterpret_cast<const void *>(&getEncryptionModeByte0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt3c_0),
    reinterpret_cast<const void *>(&tryDeriveInodeKey),
    reinterpret_cast<const void *>(&deriveInodeKeyV1Samsung),
    reinterpret_cast<const void *>(&copyExtraKeyV1xStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorBlockOffset),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

const void *const s_vft_V1SamsungExt4[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorV1SamsungExt4),
    reinterpret_cast<const void *>(&getEncryptionModeByteMapped0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt3c_0),
    reinterpret_cast<const void *>(&tryDeriveInodeKey),
    reinterpret_cast<const void *>(&deriveInodeKeyV1Samsung),
    reinterpret_cast<const void *>(&copyExtraKeyV1xStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorKeyedSha256),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

const void *const s_vft_V1SamsungF2fs[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorV1SamsungF2fs),
    reinterpret_cast<const void *>(&getEncryptionModeByteMapped0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt3c_0),
    reinterpret_cast<const void *>(&tryDeriveInodeKey),
    reinterpret_cast<const void *>(&deriveInodeKeyV1Samsung),
    reinterpret_cast<const void *>(&copyExtraKeyV1xStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorKeyIndex),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

const void *const s_vft_V2[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorThunkV2),
    reinterpret_cast<const void *>(&getEncryptionModeByte0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt40),
    reinterpret_cast<const void *>(&deriveKeyFromInodeRecord),
    reinterpret_cast<const void *>(&deriveMasterKeyHkdf512),
    reinterpret_cast<const void *>(&copyMasterKeyStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorPlain),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

const void *const s_vft_V2_2[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorV2_2),
    reinterpret_cast<const void *>(&getEncryptionModeByte0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt40),
    reinterpret_cast<const void *>(&deriveKeyFromInodeRecord),
    reinterpret_cast<const void *>(&deriveHkdfSha512),
    reinterpret_cast<const void *>(&copyExtraKeyV2_2StringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorV2_2KeyIndex),
    reinterpret_cast<const void *>(&makeV2_2KeyIndexVector16),
    nullptr
};

const void *const s_vft_Huawei[10] = {
    reinterpret_cast<const void *>(&scalarDeletingDtorHuawei),
    reinterpret_cast<const void *>(&getEncryptionModeByte0),
    reinterpret_cast<const void *>(&getFilenameEncryptionModeByte0),
    reinterpret_cast<const void *>(&getInodeKeyRecordAt3c_0),
    reinterpret_cast<const void *>(&tryDeriveInodeKey),
    reinterpret_cast<const void *>(&unwrapAndSelectUfsSlot),
    reinterpret_cast<const void *>(&copyUfsSlotOrMasterKeyStringTo),
    reinterpret_cast<const void *>(&makeDescriptorVectorHuawei),
    reinterpret_cast<const void *>(&makeZeroNonceVector16),
    nullptr
};

} // namespace

extern const void *const CCryptContextGenericBase_vftable   = s_vft_GenericBase;
extern const void *const CCryptContextV1_vftable            = s_vft_V1;
extern const void *const CCryptContextV1_2_vftable          = s_vft_V1_2;
extern const void *const CCryptContextV1_3_vftable          = s_vft_V1_3;
extern const void *const CCryptContextV1SamsungExt4_vftable = s_vft_V1SamsungExt4;
extern const void *const CCryptContextV1SamsungF2fs_vftable = s_vft_V1SamsungF2fs;
extern const void *const CCryptContextV2_vftable            = s_vft_V2;
extern const void *const CCryptContextV2_2_vftable          = s_vft_V2_2;
extern const void *const CCryptContextHuawei_vftable        = s_vft_Huawei;

/* Base virtual methods */
CPhysicalCryptoEngine::~CPhysicalCryptoEngine() = default;

CPasswordCracker::~CPasswordCracker() = default;
void CPasswordCracker::scalarDeletingDtor(uint32_t flags) {
    if (isScalarDeletingDtorFlag(flags)) {
        thunk_FUN_140e3676c(this);
    }
}

CGpuPasswordCracker::~CGpuPasswordCracker() = default;

uint64_t verifyCandidateCpu(CPhysicalCracker *self, QString *candidate);

int CPhysicalCracker::verifyCandidate(QString *candidate, int /*arg3*/, int /*arg4*/) {
    return static_cast<int>(qunlocking::verifyCandidateCpu(this, candidate));
}

} // namespace qunlocking

/* ============================================================================
 * 5. OpenCL 1.2 CPU-Fallback Buffer Stubs
 * ============================================================================ */
void *clCreateBuffer(void * /*context*/, int /*flags*/, int64_t size, void *hostPtr, void **errcode) {
    if (errcode) *errcode = nullptr;
    void *buf = malloc(size > 0 ? static_cast<size_t>(size) : 16);
    if (buf && hostPtr && size > 0) memcpy(buf, hostPtr, static_cast<size_t>(size));
    return buf;
}

void *clCreateBuffer(void * /*context*/, int /*flags*/, int64_t size, void *hostPtr, int *errcode) {
    if (errcode) *errcode = 0;
    void *buf = malloc(size > 0 ? static_cast<size_t>(size) : 16);
    if (buf && hostPtr && size > 0) memcpy(buf, hostPtr, static_cast<size_t>(size));
    return buf;
}

namespace qunlocking {
void *clCreateBufferEx6(void *ctx, int flags, int64_t size, void *hostPtr, int *errcode, void *) {
    return ::clCreateBuffer(ctx, flags, size, hostPtr, errcode);
}
} // namespace qunlocking

int clSetKernelArg(void * /*kernel*/, unsigned int /*idx*/, size_t /*sz*/, const void * /*val*/) {
    return 0;
}

int clEnqueueWriteBuffer(void * /*queue*/, void *mem, int /*blocking*/, size_t offset,
                         size_t size, const void *ptr, unsigned int /*numEvents*/,
                         const void ** /*waitList*/, void ** /*eventList*/) {
    if (mem && ptr && size > 0) {
        memcpy(static_cast<uint8_t *>(mem) + offset, ptr, size);
    }
    return 0;
}

int clReleaseMemObject(void *mem) {
    free(mem);
    return 0;
}

int clReleaseCommandQueue(void * /*queue*/) {
    return 0;
}

/* ============================================================================
 * 6. .rdata String Tables, Constants, MSVC Streambuf Engine & Fallback Targets
 * ============================================================================ */
const char *PTR_DAT_1434e8800 = "8177F79ED57B394E965F20F6F211F46B";
const char *PTR_DAT_1434e8808 = "4B65796D6173746572204B534B00";
const char *PTR_DAT_1434e8820 = "tee";
const char *PTR_DAT_1434e8828 = "4D57379886A447E4AD73C2E6B5E8B3D2";
const char *PTR_s_8177F79ED57B394E965F20F6F211F46B_1434e8810 =
    "8177F79ED57B394E965F20F6F211F46B";
const char *PTR_s_4B65796D6173746572204B534B00_1434e8818 =
    "4B65796D6173746572204B534B00";

extern const char DAT_141cf1d40[4] = "%s";
extern const char DAT_141cf5320[4] = "AES";
extern const char DAT_141cf5338[4] = "RSA";
extern const char DAT_141cf533c[4] = "ECB";
extern const char DAT_141cf5340[4] = "CBC";
extern const char DAT_141cf5344[4] = "CTR";
extern const char DAT_141cf5348[4] = "GCM";

struct TrustonicWrapSpec {
    uint32_t aadSize;
    uint32_t ivSize;
    uint32_t tagSize;
    uint8_t  deriveWithAppId;
    uint8_t  pad0D[3];
};
extern const TrustonicWrapSpec DAT_141cf61c0 = { 0, 12, 16, 0, {0, 0, 0} };
extern const TrustonicWrapSpec DAT_141cf61d0 = { 0, 12, 16, 1, {0, 0, 0} };
extern const TrustonicWrapSpec DAT_141cf61e0 = { 16, 12, 16, 1, {0, 0, 0} };

void *FUN_1404ed730(uint32_t /*tlsSize*/) {
    static thread_local uint8_t s_tlsErrCtx[4096];
    return s_tlsErrCtx;
}

const char *PTR_s_Insufficient_memory_1434e8b90[32] = {
    "Insufficient memory", "Auxiliary error"
};
const char *PTR_s_Missing_image_file_names_1434e8c00[32] = {
    "Missing image file names", "Image open error"
};
const char *PTR_s_Cannot_determine_partition_type_1434e8c70[32] = {
    "Cannot determine partition type", "Partition table error"
};
const char *PTR_s_Cannot_determine_file_system_typ_1434e8cc0[32] = {
    "Cannot determine file system type", "Filesystem error"
};
const char *PTR_s_Cannot_determine_hash_database_t_1434e8d70[32] = {
    "Cannot determine hash database type", "Hash DB error"
};
const char *PTR_s_Database_Error_1434e8dd8[32] = {
    "Database Error"
};
const char *PTR_s_Cannot_determine_pool_container_t_1434e8df8[32] = {
    "Cannot determine pool container type"
};

extern "C" {

/* Exact MSVC x64 std::basic_streambuf<char> layout (sizeof base == 0x68) */
struct RawMsvcStreambuf {
    const void *vftable;  /* +0x00 */
    char       *gfirst;   /* +0x08 */
    char       *pfirst;   /* +0x10 */
    char      **igfirst;  /* +0x18 */
    char      **ipfirst;  /* +0x20 */
    char       *gnext;    /* +0x28 */
    char       *pnext;    /* +0x30 */
    char      **ignext;   /* +0x38 */
    char      **ipnext;   /* +0x40 */
    int         gcount;   /* +0x48 */
    int         pcount;   /* +0x4C */
    int        *igcount;  /* +0x50 */
    int        *ipcount;  /* +0x58 */
    void       *plocale;  /* +0x60 */
};

extern const void *const c_ext_dummy_vftable_slots[16];

void c_sbuf_ctor(void *raw) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    if (!sb) return;
    memset(sb, 0, sizeof(*sb));
    sb->vftable = c_ext_dummy_vftable_slots;
    sb->igfirst = &sb->gfirst;
    sb->ipfirst = &sb->pfirst;
    sb->ignext  = &sb->gnext;
    sb->ipnext  = &sb->pnext;
    sb->igcount = &sb->gcount;
    sb->ipcount = &sb->pcount;
}

void c_sbuf_setg(void *raw, char *first, char *next, char *last) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    if (!sb) return;
    if (!sb->igfirst) c_sbuf_ctor(raw);
    *sb->igfirst = first;
    *sb->ignext  = next;
    *sb->igcount = (last && next) ? static_cast<int>(last - next) : 0;
}

void c_sbuf_setp3(void *raw, char *first, char *next, char *last) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    if (!sb) return;
    if (!sb->ipfirst) c_sbuf_ctor(raw);
    *sb->ipfirst = first;
    *sb->ipnext  = next;
    *sb->ipcount = (last && next) ? static_cast<int>(last - next) : 0;
}

void c_sbuf_setp2(void *raw, char *first, char *last) {
    c_sbuf_setp3(raw, first, first, last);
}

char *c_sbuf_eback(void *raw) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    return (sb && sb->igfirst) ? *sb->igfirst : nullptr;
}

char *c_sbuf_egptr(void *raw) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    return (sb && sb->ignext && sb->igcount && *sb->ignext) ? (*sb->ignext + *sb->igcount) : nullptr;
}

char *c_sbuf_pptr(void *raw) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    return (sb && sb->ipnext) ? *sb->ipnext : nullptr;
}

char *c_sbuf_epptr(void *raw) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    return (sb && sb->ipnext && sb->ipcount && *sb->ipnext) ? (*sb->ipnext + *sb->ipcount) : nullptr;
}

uint32_t c_sbuf_sgetc(void *raw) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    if (!sb || !sb->ignext || !sb->igcount || !*sb->ignext || *sb->igcount <= 0) {
        return 0xFFFFFFFFU;
    }
    return static_cast<uint8_t>(**sb->ignext);
}

uint32_t c_sbuf_sbumpc(void *raw) {
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    if (!sb || !sb->ignext || !sb->igcount || !*sb->ignext || *sb->igcount <= 0) {
        return 0xFFFFFFFFU;
    }
    uint8_t ch = static_cast<uint8_t>(**sb->ignext);
    ++(*sb->ignext);
    --(*sb->igcount);
    return ch;
}

uint32_t c_sbuf_snextc(void *raw) {
    if (c_sbuf_sbumpc(raw) == 0xFFFFFFFFU) return 0xFFFFFFFFU;
    return c_sbuf_sgetc(raw);
}

void c_ios_ctor(void *ios) {
    if (ios) memset(ios, 0, 0x68);
}

void c_ios_dtor(void * /*ios*/) {}

void *c_ios_rdbuf(void *ios) {
    /* MSVC basic_ios stores _Mystrbuf* at +0x48 */
    return ios ? *reinterpret_cast<void **>(static_cast<uint8_t *>(ios) + 0x48) : nullptr;
}

void c_ios_setstate(void *ios, uint32_t state, bool /*reraise*/) {
    if (ios) *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(ios) + 0x10) |= state;
}

uint8_t c_ios_widen(void * /*ios*/, char ch) {
    return static_cast<uint8_t>(ch);
}

void c_iostream_ctor(void *iostream, void *sbuf) {
    if (iostream) {
        memset(reinterpret_cast<uint8_t *>(iostream) + 0x08, 0, 0x08);
        if (sbuf) {
            uint8_t *base = reinterpret_cast<uint8_t *>(iostream);
            int32_t vbOff = 0x98;
            const int32_t *vbIn = *reinterpret_cast<const int32_t *const *>(base);
            if (vbIn && vbIn[1] != 0) {
                vbOff = vbIn[1];
            }
            *reinterpret_cast<void **>(base + vbOff + 0x48) = sbuf;
        }
    }
}

void c_iostream_dtor(void * /*iostream*/) {}

/* stringstream vbtable tables & benign vtable */
extern const int32_t c_stringstream_vbtable_in[2] = { 0, 0x98 };
extern const int32_t c_stringstream_vbtable_out[2] = { 0, 0x88 };
extern uint64_t c_ext_benign_noop(void);
extern const void *const c_sbuf_benign_vftable_slots[16] = {
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop),
    reinterpret_cast<const void *>(&c_ext_benign_noop)
};
extern const void *const c_sbuf_benign_vftable_ptr = c_sbuf_benign_vftable_slots;

void c_FUN_140313f90(void *raw) {
    if (!raw) return;
    auto *sb = static_cast<RawMsvcStreambuf *>(raw);
    uint32_t mystate = *reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(raw) + 0x70);
    if ((mystate & 1U) != 0 && sb->igfirst && *sb->igfirst) {
        char *buf = *sb->igfirst;
        char *seekhigh = *reinterpret_cast<char **>(reinterpret_cast<uint8_t *>(raw) + 0x68);
        size_t len = (seekhigh && seekhigh >= buf) ? static_cast<size_t>(seekhigh - buf) : 0;
        qunlocking_abi::msvcFreeBytes(buf, len);
        *sb->igfirst = nullptr;
    }
}

void c_FUN_14043b670(void *variantRaw) {
    if (!variantRaw) return;
    int8_t idx = *reinterpret_cast<int8_t *>(reinterpret_cast<uint8_t *>(variantRaw) + 0x20);
    if (idx == 2) {
        qunlocking_abi::msvcStrTidy(reinterpret_cast<MsvcStdString *>(variantRaw));
    } else if (idx == 3) {
        struct RawVec { uint8_t *b; uint8_t *e; uint8_t *c; };
        auto *v = reinterpret_cast<RawVec *>(variantRaw);
        if (v->b) {
            qunlocking_abi::msvcFreeBytes(v->b, static_cast<size_t>(v->c - v->b));
            v->b = v->e = v->c = nullptr;
        }
    }
    *reinterpret_cast<int8_t *>(reinterpret_cast<uint8_t *>(variantRaw) + 0x20) = -1;
}

void c_FUN_140436c80(void *pairRaw) {
    if (!pairRaw) return;
    qunlocking_abi::msvcStrTidy(reinterpret_cast<MsvcStdString *>(pairRaw));
    c_FUN_14043b670(reinterpret_cast<uint8_t *>(pairRaw) + 0x20);
}

void c_FUN_140436dd0(int64_t sharedPairAddr) {
    if (!sharedPairAddr) return;
    auto **pair = reinterpret_cast<void **>(static_cast<uintptr_t>(sharedPairAddr));
    struct RefCtrl {
        void (**vft)(RefCtrl *);
        volatile int32_t uses;
        volatile int32_t weaks;
    };
    auto *ctrl = static_cast<RefCtrl *>(pair[1]);
    if (ctrl) {
        int32_t prev = ctrl->uses;
        ctrl->uses = prev - 1;
        if (prev == 1 && ctrl->vft) {
            ctrl->vft[0](ctrl);
            int32_t pw = ctrl->weaks;
            ctrl->weaks = pw - 1;
            if (pw == 1) ctrl->vft[1](ctrl);
        }
    }
}

struct RbNodeBase {
    RbNodeBase *left;
    RbNodeBase *parent;
    RbNodeBase *right;
    char        color;
    char        isNil;
    char        pad1A[6];
};

struct RbMapBase {
    RbNodeBase *head;
    uint64_t    size;
};

struct RbInsertPos {
    RbNodeBase *parent;
    int32_t     goLeft;
    int32_t     pad0C;
};

void *c_FUN_14043d070(void *mapRaw, const void *posRaw, void *newNodeRaw) {
    auto *map = static_cast<RbMapBase *>(mapRaw);
    const auto *pos = static_cast<const RbInsertPos *>(posRaw);
    auto *newNode = static_cast<RbNodeBase *>(newNodeRaw);
    if (!map || !map->head || !pos || !newNode) return newNodeRaw;

    map->size += 1;
    RbNodeBase *head = map->head;
    RbNodeBase *attachTo = pos->parent ? pos->parent : head;
    newNode->parent = attachTo;

    if (attachTo == head) {
        head->left   = newNode;
        head->parent = newNode;
        head->right  = newNode;
        newNode->color = 1;
        return newNode;
    }

    if (pos->goLeft == 0) {
        attachTo->right = newNode;
        if (attachTo == head->right) head->right = newNode;
    } else {
        attachTo->left = newNode;
        if (attachTo == head->left) head->left = newNode;
    }

    RbNodeBase *cur = newNode;
    while (cur->parent->color == 0) {
        RbNodeBase *parentNode = cur->parent;
        RbNodeBase *grandNode  = parentNode->parent;
        if (parentNode == grandNode->left) {
            RbNodeBase *uncle = grandNode->right;
            if (uncle->color == 0) {
                parentNode->color = 1;
                uncle->color      = 1;
                grandNode->color  = 0;
                cur               = grandNode;
            } else {
                if (cur == parentNode->right) {
                    RbNodeBase *pivot = parentNode->right;
                    parentNode->right = pivot->left;
                    if (pivot->left->isNil == 0) pivot->left->parent = parentNode;
                    pivot->parent = parentNode->parent;
                    if (parentNode == map->head->parent) map->head->parent = pivot;
                    else if (parentNode == parentNode->parent->left) parentNode->parent->left = pivot;
                    else parentNode->parent->right = pivot;
                    pivot->left        = parentNode;
                    parentNode->parent = pivot;
                    cur                = parentNode;
                }
                cur->parent->color         = 1;
                cur->parent->parent->color = 0;
                RbNodeBase *g     = cur->parent->parent;
                RbNodeBase *pivot = g->left;
                g->left = pivot->right;
                if (pivot->right->isNil == 0) pivot->right->parent = g;
                pivot->parent = g->parent;
                if (g == map->head->parent) map->head->parent = pivot;
                else if (g == g->parent->right) g->parent->right = pivot;
                else g->parent->left = pivot;
                pivot->right = g;
                g->parent    = pivot;
            }
        } else {
            RbNodeBase *uncle = grandNode->left;
            if (uncle->color == 0) {
                parentNode->color = 1;
                uncle->color      = 1;
                grandNode->color  = 0;
                cur               = grandNode;
            } else {
                if (cur == parentNode->left) {
                    RbNodeBase *pivot = parentNode->left;
                    parentNode->left = pivot->right;
                    if (pivot->right->isNil == 0) pivot->right->parent = parentNode;
                    pivot->parent = parentNode->parent;
                    if (parentNode == map->head->parent) map->head->parent = pivot;
                    else if (parentNode == parentNode->parent->right) parentNode->parent->right = pivot;
                    else parentNode->parent->left = pivot;
                    pivot->right       = parentNode;
                    parentNode->parent = pivot;
                    cur                = parentNode;
                }
                cur->parent->color         = 1;
                cur->parent->parent->color = 0;
                RbNodeBase *g     = cur->parent->parent;
                RbNodeBase *pivot = g->right;
                g->right = pivot->left;
                if (pivot->left->isNil == 0) pivot->left->parent = g;
                pivot->parent = g->parent;
                if (g == map->head->parent) map->head->parent = pivot;
                else if (g == g->parent->left) g->parent->left = pivot;
                else g->parent->right = pivot;
                pivot->left = g;
                g->parent   = pivot;
            }
        }
    }
    head->parent->color = 1;
    return newNode;
}

void *c_FUN_140437e10(void *iterRaw) {
    auto **iterPtr = static_cast<RbNodeBase **>(iterRaw);
    if (!iterPtr || !*iterPtr) return iterRaw;
    RbNodeBase *node = *iterPtr;
    if (node->isNil != 0) return iterRaw;
    if (node->right->isNil == 0) {
        RbNodeBase *cur = node->right;
        while (cur->left->isNil == 0) cur = cur->left;
        *iterPtr = cur;
    } else {
        RbNodeBase *p = node->parent;
        while (p->isNil == 0 && node == p->right) {
            node = p;
            p = p->parent;
        }
        *iterPtr = p;
    }
    return iterRaw;
}

/* FUN_140435ac0 / FUN_140435910 / FUN_14043e540: KmParamNode (0x58 B) slice copy, vector pack, and cleanup */
struct KmParamNode0x58 {
    KmParamNode0x58 *left;
    KmParamNode0x58 *parent;
    KmParamNode0x58 *right;
    uint8_t          color;
    uint8_t          isNil;
    uint8_t          pad1A[6];
    uint32_t         keyTag;
    uint32_t         pad24;
    uint32_t         valTag;
    uint32_t         pad2C;
    uint64_t         integer;
    MsvcStdString    blob;
};

static KmParamNode0x58 *allocEmptyKmHead0x58() {
    auto *h = static_cast<KmParamNode0x58 *>(FUN_140e361a4(sizeof(KmParamNode0x58)));
    std::memset(h, 0, sizeof(KmParamNode0x58));
    h->left   = h;
    h->parent = h;
    h->right  = h;
    h->color  = 1;
    h->isNil  = 1;
    qunlocking_abi::msvcStrInitEmpty(&h->blob);
    return h;
}

static void copyKmTreeInto(MsvcStdMapHeader *dst, const MsvcStdMapHeader *src) {
    if (!dst || !dst->head_node || !src || !src->head_node) return;
    const auto *srcHead = static_cast<const KmParamNode0x58 *>(src->head_node);
    const KmParamNode0x58 *curSrc = srcHead->left;
    while (curSrc && curSrc != srcHead && curSrc->isNil == 0) {
        auto *dstHead = static_cast<KmParamNode0x58 *>(dst->head_node);
        auto *node = static_cast<KmParamNode0x58 *>(FUN_140e361a4(sizeof(KmParamNode0x58)));
        std::memset(node, 0, sizeof(KmParamNode0x58));
        node->left    = dstHead;
        node->parent  = dstHead;
        node->right   = dstHead;
        node->color   = 0;
        node->isNil   = 0;
        node->keyTag  = curSrc->keyTag;
        node->valTag  = curSrc->valTag;
        node->integer = curSrc->integer;
        qunlocking_abi::msvcStrCopyConstruct(&node->blob, &curSrc->blob);

        KmParamNode0x58 *parent = dstHead->parent;
        int32_t placeLeft = 0;
        if (parent->isNil == 0) {
            KmParamNode0x58 *scan = parent;
            do {
                parent = scan;
                placeLeft = (node->keyTag < parent->keyTag) ? 1 : 0;
                scan = placeLeft ? parent->left : parent->right;
            } while (scan->isNil == 0);
        }
        RbInsertPos loc{ reinterpret_cast<RbNodeBase *>(parent), placeLeft, 0 };
        c_FUN_14043d070(dst, &loc, node);

        const void *iter = curSrc;
        c_FUN_140437e10(&iter);
        curSrc = static_cast<const KmParamNode0x58 *>(iter);
    }
}

void c_FUN_140435ac0(void *outMapRaw, const void *srcMapRaw, const void * /*keyBlob*/, const void * /*ctx*/) {
    auto *outMap = static_cast<MsvcStdMapHeader *>(outMapRaw);
    if (!outMap) return;
    outMap->head_node = allocEmptyKmHead0x58();
    outMap->size = 0;
    copyKmTreeInto(outMap, static_cast<const MsvcStdMapHeader *>(srcMapRaw));
}

void c_FUN_140435910(void *outVecRaw, const void *slicesRangeRaw, void * /*tagScratch*/, const void * /*ctx*/) {
    struct MapVec {
        MsvcStdMapHeader *begin;
        MsvcStdMapHeader *end;
        MsvcStdMapHeader *cap;
    };
    auto *outVec = static_cast<MapVec *>(outVecRaw);
    if (!outVec) return;
    outVec->begin = outVec->end = outVec->cap = nullptr;
    if (!slicesRangeRaw) return;
    const auto *const *range = static_cast<const MsvcStdMapHeader *const *>(slicesRangeRaw);
    const MsvcStdMapHeader *first = range[0];
    const MsvcStdMapHeader *last  = range[1];
    if (!first || !last || last <= first) return;
    const size_t count = static_cast<size_t>(last - first);
    auto *arr = static_cast<MsvcStdMapHeader *>(
        qunlocking_abi::msvcAllocBytes(count * sizeof(MsvcStdMapHeader)));
    for (size_t i = 0; i < count; ++i) {
        arr[i].head_node = allocEmptyKmHead0x58();
        arr[i].size = 0;
        copyKmTreeInto(&arr[i], &first[i]);
    }
    outVec->begin = arr;
    outVec->end   = arr + count;
    outVec->cap   = arr + count;
}

static void freeKmTreeRecursive(KmParamNode0x58 *node) {
    while (node && node->isNil == 0) {
        KmParamNode0x58 *right = node->right;
        KmParamNode0x58 *left  = node->left;
        freeKmTreeRecursive(right);
        qunlocking_abi::msvcStrTidy(&node->blob);
        thunk_FUN_140e3676c(node);
        node = left;
    }
}

void c_FUN_14043e540(void *vecRaw) {
    struct MapVec {
        MsvcStdMapHeader *begin;
        MsvcStdMapHeader *end;
        MsvcStdMapHeader *cap;
    };
    auto *v = static_cast<MapVec *>(vecRaw);
    if (!v || !v->begin) return;
    for (MsvcStdMapHeader *it = v->begin; it != v->end; ++it) {
        if (it->head_node) {
            auto *head = static_cast<KmParamNode0x58 *>(it->head_node);
            freeKmTreeRecursive(head->parent);
            thunk_FUN_140e3676c(head);
            it->head_node = nullptr;
        }
        it->size = 0;
    }
    const size_t capBytes = static_cast<size_t>(
        reinterpret_cast<char *>(v->cap) - reinterpret_cast<char *>(v->begin));
    qunlocking_abi::msvcFreeBytes(v->begin, capBytes);
    v->begin = v->end = v->cap = nullptr;
}

bool c_istream_ipfx(void * /*is*/, bool /*noskip*/) {
    return true;
}

void *c_rtdynamic_cast(void *inptr, long /*vfdelta*/, const void * /*srcType*/,
                       const void * /* targetType */, int /*isRef*/) {
    return inptr;
}

void c_eh_vector_dtor(void *ptr, size_t elemSize, size_t count, void (*dtor)(void *)) {
    if (!ptr || !dtor) return;
    uint8_t *p = static_cast<uint8_t *>(ptr) + elemSize * count;
    while (count-- > 0) {
        p -= elemSize;
        dtor(p);
    }
}

uint64_t *c_stdio_printf_options(void) {
    static uint64_t s_options = 0;
    return &s_options;
}

} // extern "C"

namespace qunlocking {
/* Forward declarations of CAndroidDecryptOperations methods from AndroidDecryptOperations.cpp */
void     *FUN_1404482c0(void *self, uint64_t flags);
uint64_t  FUN_140449150(int64_t self, uint64_t pathArg, uint64_t *outSize);
uint64_t  FUN_140449180(int64_t self, int purpose, uint64_t *keyBlob,
                        int64_t *inParams, int64_t *extraParams,
                        uint64_t unused6, int64_t *inData, int64_t *outData);
uint64_t  FUN_14044a090(int64_t self, uint64_t dirArg, int64_t *outVec);
void      FUN_14044a100(uint64_t self, int severity, int64_t *msgByVal);
uint64_t  FUN_14044a240(int64_t self, uint64_t pathArg, int64_t *outStr, uint64_t maxBytes);
uint64_t  getFileSizeByPath(struct CAndroidDecryptReeLayout *self, const MsvcStdString *stdPath);
} // namespace qunlocking

/* CAndroidDecryptOperations vftable Adapters matching exact ABI of CFileBased / AndroidKeystore callers */
namespace {

void opsLogBridgeVft1(void *self, int msgType, const char *cstrOrMsvcStr) {
    if (!cstrOrMsvcStr) return;
    /* Callers in CFileBased / AndroidKeystore pass `const char *` returned by `FUN_140482120`
     * (`MsvcStdString *` on stack, whose `capacity` is always >= 0xF and `(capacity & 0xF) == 0xF`,
     * and `size <= capacity <= 4096`). Never read past `asMsvc` when it is a short C string literal! */
    std::string text;
    bool isMsvcObj = false;
    /* Safely check alignment: stack MsvcStdString is always 8-byte aligned! */
    if ((reinterpret_cast<uintptr_t>(cstrOrMsvcStr) & 0x7ULL) == 0ULL) {
        const auto *asMsvc = reinterpret_cast<const MsvcStdString *>(cstrOrMsvcStr);
        if ((asMsvc->capacity & 0xFULL) == 0xFULL &&
            asMsvc->capacity >= 0xFULL &&
            asMsvc->capacity <= 4095ULL &&
            asMsvc->size <= asMsvc->capacity) {
            if (asMsvc->capacity == 0xFULL) {
                isMsvcObj = (asMsvc->u.inline_buf[asMsvc->size] == '\0');
            } else {
                const uintptr_t hp = reinterpret_cast<uintptr_t>(asMsvc->u.heap_ptr);
                /* User-mode heap pointer on Windows x64 is 8-byte aligned and within canonical 48-bit user VA */
                if (hp >= 0x10000ULL && hp < 0x00007FFFFFFFFFFFULL && (hp & 0x7ULL) == 0ULL) {
                    isMsvcObj = true;
                }
            }
        }
    }
    if (isMsvcObj) {
        const auto *asMsvc = reinterpret_cast<const MsvcStdString *>(cstrOrMsvcStr);
        const char *p = qunlocking_abi::msvcStrData(asMsvc);
        if (p) text.assign(p, static_cast<size_t>(asMsvc->size));
    } else {
        text.assign(cstrOrMsvcStr);
    }
    if (msgType == 0)      qDebug()    << text.c_str();
    else if (msgType == 1) qInfo()     << text.c_str();
    else if (msgType == 2) qWarning()  << text.c_str();
    else                   qCritical() << text.c_str();
    (void)self;
}

uint8_t opsReadFileBridgeVft2(void *self, const MsvcStdString *filePath, MsvcStdString *outBuf) {
    if (!outBuf) return 0;
    qunlocking_abi::msvcStrTidy(outBuf);
    if (!filePath) return 0;
    if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
        std::string path(qunlocking_abi::msvcStrData(filePath), static_cast<size_t>(filePath->size));
        std::string contents;
        if (bridge->readFileBytes(path, &contents)) {
            qunlocking_abi::msvcStrAssign(outBuf, contents.data(), contents.size());
            return 1;
        }
        return 0;
    }
    if (self) {
        return static_cast<uint8_t>(qunlocking::FUN_14044a240(
            reinterpret_cast<int64_t>(self),
            reinterpret_cast<uint64_t>(filePath),
            reinterpret_cast<int64_t *>(outBuf),
            0x10000000ULL) & 1ULL);
    }
    return 0;
}

uint8_t opsFileSizeBridgeVft3(void *self, const MsvcStdString *filePath, uint64_t *outSize) {
    if (outSize) *outSize = 0;
    if (!filePath) return 0;
    if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
        std::string path(qunlocking_abi::msvcStrData(filePath), static_cast<size_t>(filePath->size));
        std::string contents;
        if (bridge->readFileBytes(path, &contents)) {
            if (outSize) *outSize = static_cast<uint64_t>(contents.size());
            return 1;
        }
        return 0;
    }
    if (self && outSize) {
        return static_cast<uint8_t>(qunlocking::FUN_140449150(
            reinterpret_cast<int64_t>(self),
            reinterpret_cast<uint64_t>(filePath),
            outSize) & 1ULL);
    }
    return 0;
}

uint8_t opsListDirBridgeVft4(void *self, const MsvcStdString *dirPath, void *outVecRaw) {
    struct RawStrVec {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    };
    auto *outVec = static_cast<RawStrVec *>(outVecRaw);
    if (!outVec) return 0;
    outVec->begin = outVec->end = outVec->cap = nullptr;
    if (!dirPath) return 0;
    if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
        std::string path(qunlocking_abi::msvcStrData(dirPath), static_cast<size_t>(dirPath->size));
        std::vector<std::string> names = bridge->listDirectoryEntries(path);
        if (names.empty()) {
            return 0;
        }
        const size_t n = names.size();
        auto *arr = static_cast<MsvcStdString *>(
            qunlocking_abi::msvcAllocBytes(n * sizeof(MsvcStdString)));
        for (size_t i = 0; i < n; ++i) {
            qunlocking_abi::msvcStrConstruct(&arr[i], names[i].data(), names[i].size());
        }
        outVec->begin = arr;
        outVec->end   = arr + n;
        outVec->cap   = arr + n;
        return 1;
    }
    if (self) {
        return static_cast<uint8_t>(qunlocking::FUN_14044a090(
            reinterpret_cast<int64_t>(self),
            reinterpret_cast<uint64_t>(dirPath),
            reinterpret_cast<int64_t *>(outVecRaw)) & 1ULL);
    }
    return 0;
}

uint8_t opsKeymasterBridgeVft5(void *self, int purpose,
                               uint64_t *keyBlob, int64_t *inParams,
                               int64_t *arg5CipherOrExtra,
                               int64_t *arg6ExtraOrIn,
                               int64_t *arg7PlainOrOut) {
    if (!self) return 0;
    /* Note: In CFileBased.cpp (lines 4280, 4739, 4918), Ghidra's 7-arg call passes:
     *   (self, purpose=1, keyBlob, attrTreeHolder, &ctAndTag, extraTreeOrKsEntry, &outPlain)
     * whereas FUN_140449180 expects 8 args:
     *   (self, purpose, keyBlob, param4Tree, param5Tree, unused6, inCipher, outPlain).
     * Detect whether arg5 is an MsvcStdString (capacity >= 0xF) vs an MsvcStdMapHeader! */
    const auto *arg5AsStr = reinterpret_cast<const MsvcStdString *>(arg5CipherOrExtra);
    if (arg5AsStr && arg5AsStr->capacity >= 0xFULL && arg5AsStr->size <= arg5AsStr->capacity) {
        /* Empty dummy second tree for FUN_140449180 */
        uint64_t dummyHead[11] = {0};
        dummyHead[0] = reinterpret_cast<uint64_t>(&dummyHead[0]);
        dummyHead[1] = reinterpret_cast<uint64_t>(&dummyHead[0]);
        dummyHead[2] = reinterpret_cast<uint64_t>(&dummyHead[0]);
        *reinterpret_cast<uint16_t *>(&dummyHead[3]) = 0x0101U;
        int64_t emptyTree[2] = { static_cast<int64_t>(reinterpret_cast<uintptr_t>(&dummyHead[0])), 0 };
        return static_cast<uint8_t>(qunlocking::FUN_140449180(
            reinterpret_cast<int64_t>(self),
            purpose,
            keyBlob,
            inParams,
            emptyTree,
            0ULL,
            arg5CipherOrExtra,
            arg7PlainOrOut) & 1ULL);
    }
    return static_cast<uint8_t>(qunlocking::FUN_140449180(
        reinterpret_cast<int64_t>(self),
        purpose,
        keyBlob,
        inParams,
        arg5CipherOrExtra,
        0ULL,
        arg6ExtraOrIn,
        arg7PlainOrOut) & 1ULL);
}

} // namespace

extern "C" {
extern const void *const c_CAndroidDecryptOperations_vftable_slots[8] = {
    reinterpret_cast<const void *>(&qunlocking::FUN_1404482c0),
    reinterpret_cast<const void *>(&opsLogBridgeVft1),
    reinterpret_cast<const void *>(&opsReadFileBridgeVft2),
    reinterpret_cast<const void *>(&opsFileSizeBridgeVft3),
    reinterpret_cast<const void *>(&opsListDirBridgeVft4),
    reinterpret_cast<const void *>(&opsKeymasterBridgeVft5),
    reinterpret_cast<const void *>(nullptr),
    reinterpret_cast<const void *>(nullptr)
};
extern const void *const c_CAndroidDecryptOperations_vftable_ptr =
    c_CAndroidDecryptOperations_vftable_slots;
} // extern "C"

/* ---- Hardware-TEE Operations Factory for Multi-Device CLI & Tests ---- */
undefined8 *FUN_1403e9870(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
undefined8 *FUN_1403e9380(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
undefined8 *FUN_1403e9480(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
undefined8 *FUN_1403e9660(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
undefined8 *FUN_1403e9760(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
undefined8 *FUN_1403e9960(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
undefined8 *FUN_1403e9a90(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
undefined8 *FUN_1403e9b80(undefined8 *self, undefined8 *pairA, undefined8 *pairB);

namespace qunlocking {
undefined8 *FUN_140448050(undefined8 *self, undefined8 *pairA, undefined8 *pairB);
} // namespace qunlocking

struct SManagedTeeOpsSession {
    std::shared_ptr<qunlocking::CPhysicalCryptoEngine> engine;
    qunlocking::CAndroidDecryptPlatform                platform{};
    uint8_t                                            reeStorage[64] = {0};
    void                                              *teeStorage = nullptr;
    uint64_t                                           opsStorage[8] = {0};
};

extern "C" void *qunlocking_create_tee_ops_from_json(const char *jsonBytes,
                                                     size_t jsonLen,
                                                     int *outTeeType,
                                                     bool *outTeeInitOk,
                                                     void **outSessionHandle) {
    if (outTeeType) *outTeeType = 0;
    if (outTeeInitOk) *outTeeInitOk = false;
    if (outSessionHandle) *outSessionHandle = nullptr;
    if (!jsonBytes || jsonLen == 0) return nullptr;

    QByteArray rawJson(jsonBytes, static_cast<int>(jsonLen));
    QJsonDocument checkDoc = QJsonDocument::fromJson(rawJson);
    if (!checkDoc.isObject()) {
        return nullptr;
    }

    auto *sess = new (std::nothrow) SManagedTeeOpsSession();
    if (!sess) return nullptr;

    sess->engine = qunlocking::CDeviceCryptoEngine::createPhysicalFromJsonBytes(rawJson);
    if (!sess->engine) {
        delete sess;
        return nullptr;
    }

    const int teeKind = sess->engine->getTeeType();
    if (outTeeType) *outTeeType = teeKind;

    sess->platform.m_engineObject = sess->engine.get();
    sess->platform.m_refControlBlock = nullptr;

    /* Zero-control-block shared_ptr pairs so constructors don't touch refcount headers */
    undefined8 reePair[2]  = { reinterpret_cast<uintptr_t>(sess->reeStorage), 0 };
    undefined8 platPair[2] = { reinterpret_cast<uintptr_t>(&sess->platform), 0 };

    sess->teeStorage = FUN_140e361a4(0xC0);
    std::memset(sess->teeStorage, 0, 0xC0);
    auto *teeWords = static_cast<undefined8 *>(sess->teeStorage);

    switch (teeKind) {
    case 1:
    case 2:
        FUN_1403e9a90(teeWords, reePair, platPair);
        break;
    case 3:
        FUN_1403e9660(teeWords, reePair, platPair);
        break;
    case 4:
        FUN_1403e9760(teeWords, reePair, platPair);
        break;
    case 5:
        FUN_1403e9480(teeWords, reePair, platPair);
        break;
    case 7:
        FUN_1403e9380(teeWords, reePair, platPair);
        break;
    case 8:
        FUN_1403e9b80(teeWords, reePair, platPair);
        break;
    case 9:
        FUN_1403e9960(teeWords, reePair, platPair);
        break;
    default:
        FUN_1403e9870(teeWords, reePair, platPair);
        break;
    }

    bool initOk = false;
    const void *const *teeVft = *reinterpret_cast<const void *const *const *>(teeWords);
    if (teeVft && teeVft[1]) {
        using TeeInitFn = char (*)(void *);
        initOk = (reinterpret_cast<TeeInitFn>(teeVft[1])(teeWords) != '\0');
    }
    if (outTeeInitOk) *outTeeInitOk = initOk;

    undefined8 opsReePair[2] = { reinterpret_cast<uintptr_t>(sess->reeStorage), 0 };
    undefined8 opsTeePair[2] = { reinterpret_cast<uintptr_t>(teeWords), 0 };
    qunlocking::FUN_140448050(reinterpret_cast<undefined8 *>(sess->opsStorage),
                              opsReePair, opsTeePair);

    if (outSessionHandle) *outSessionHandle = sess;
    return sess->opsStorage;
}

extern "C" void qunlocking_destroy_tee_ops_session(void *sessionHandle) {
    auto *sess = static_cast<SManagedTeeOpsSession *>(sessionHandle);
    if (!sess) return;
    if (sess->teeStorage) {
        const void *const *teeVft = *reinterpret_cast<const void *const *const *>(sess->teeStorage);
        if (teeVft && teeVft[0]) {
            using TeeDtorFn = void (*)(void *, uint32_t);
            reinterpret_cast<TeeDtorFn>(teeVft[0])(sess->teeStorage, 0U);
        }
        thunk_FUN_140e3676c(sess->teeStorage);
        sess->teeStorage = nullptr;
    }
    delete sess;
}

/* ---- Stub Invocation Tracing (`QUNLOCKING_TRACE_UNWIRED_STUBS`) ---- */
namespace {
std::atomic<bool>     g_traceUnwiredStubs{false};
std::atomic<uint64_t> g_unwiredStubHitCount{0};
std::atomic<uintptr_t> g_lastUnwiredStubCaller{0};
} // namespace

extern "C" {

void qunlocking_set_stub_tracing(bool enabled, bool resetCounter) {
    if (resetCounter) {
        g_unwiredStubHitCount.store(0, std::memory_order_relaxed);
        g_lastUnwiredStubCaller.store(0, std::memory_order_relaxed);
    }
    g_traceUnwiredStubs.store(enabled, std::memory_order_relaxed);
}

uint64_t qunlocking_get_stub_hit_count(void) {
    return g_unwiredStubHitCount.load(std::memory_order_relaxed);
}

uintptr_t qunlocking_get_last_stub_caller(void) {
    return g_lastUnwiredStubCaller.load(std::memory_order_relaxed);
}

/* ---- Platform & REE Cross-TU C-ABI Bridges ---- */

/* FUN_1404154c0: move-assign 2-qword EngineRef / Platform pair */
void c_FUN_1404154c0(uint64_t *dst, uint64_t *src) {
    if (!dst || !src) return;
    dst[0] = src[0];
    dst[1] = src[1];
    src[0] = 0;
    src[1] = 0;
}

static qunlocking::CPhysicalCryptoEngine *resolveEngineFromPlatformOrEngine(void *ptr) {
    if (!ptr) return nullptr;
    /* CPhysicalCryptoEngine has a vftable at +0x00 and QJsonObject `m_json` at +0x08..+0x18.
     * CAndroidDecryptPlatform is `{ CPhysicalCryptoEngine *m_engineObject; void *m_refControlBlock; }`.
     * Distinguish safely: in `CAndroidDecryptPlatform`, `*(void**)ptr` is a heap object whose first
     * qword is a code/rdata vftable pointer, whereas `ptr[1]` is either nullptr or a `_Ref_count_base`
     * with small integer `_Uses` / `_Weaks` at `+0x08/+0x0C`! */
    auto *asPlat = static_cast<qunlocking::CAndroidDecryptPlatform *>(ptr);
    void *w0 = *reinterpret_cast<void **>(ptr);
    void *w1 = *(reinterpret_cast<void **>(ptr) + 1);
    if (w0 != nullptr && w1 != nullptr) {
        const uint32_t uses = *reinterpret_cast<const uint32_t *>(static_cast<const char *>(w1) + 8);
        const uint32_t weaks = *reinterpret_cast<const uint32_t *>(static_cast<const char *>(w1) + 12);
        if (uses >= 1 && uses < 0x10000U && weaks >= 1 && weaks < 0x10000U) {
            return asPlat->m_engineObject;
        }
    }
    return static_cast<qunlocking::CPhysicalCryptoEngine *>(ptr);
}

/* FUN_140416ba0: platformForTeeType(CAndroidDecryptPlatform* or CPhysicalCryptoEngine*) */
int c_FUN_140416ba0(void *platformOrEngine) {
    auto *eng = resolveEngineFromPlatformOrEngine(platformOrEngine);
    if (!eng) return 0;
    return qunlocking::CAndroidDecryptPlatform::platformForTeeType(eng);
}

/* FUN_140415a30: CAndroidDecryptPlatform::getPlatformData(out, request) */
QVariant *c_FUN_140415a30(void *platformOrEngine, QVariant *out, int request) {
    if (!out) return nullptr;
    auto *eng = resolveEngineFromPlatformOrEngine(platformOrEngine);
    if (!eng) {
        new (out) QVariant();
        return out;
    }
    qunlocking::CAndroidDecryptPlatform tmpPlat{};
    tmpPlat.m_engineObject = eng;
    tmpPlat.m_refControlBlock = nullptr;
    return tmpPlat.getPlatformData(out, request);
}

/* FUN_140415510: CAndroidDecryptPlatform::derivePlatformKey(out, paramsQList) */
QByteArray *c_FUN_140415510(void *platformOrEngine, QByteArray *out, const void *paramsQList) {
    if (!out) return nullptr;
    auto *eng = resolveEngineFromPlatformOrEngine(platformOrEngine);
    if (!eng) {
        new (out) QByteArray();
        return out;
    }
    qunlocking::CAndroidDecryptPlatform tmpPlat{};
    tmpPlat.m_engineObject = eng;
    tmpPlat.m_refControlBlock = nullptr;
    return tmpPlat.derivePlatformKey(out, paramsQList);
}

/* FUN_140415bc0: CAndroidDecryptPlatform::getRot(out, platform, vbmeta)
 * Safely handles `out == nullptr` from callers that dereference the return value! */
QByteArray *c_FUN_140415bc0(QByteArray *out, int platform, void *vbmeta) {
    static thread_local QByteArray s_tlsRotScratch;
    QByteArray *target = out ? out : &s_tlsRotScratch;
    new (target) QByteArray();
    if (!vbmeta) return target;
    qunlocking::CAndroidDecryptPlatform dummyPlat{};
    dummyPlat.m_engineObject = nullptr;
    dummyPlat.m_refControlBlock = nullptr;
    return dummyPlat.getRot(target, platform, static_cast<MsvcStdString *>(vbmeta));
}

/* FUN_140416c20: CAndroidDecryptPlatform::clearMtkKeyStringPairs(first, last) */
void c_FUN_140416c20(void *first, void *last) {
    if (!first || !last) return;
    qunlocking::CAndroidDecryptPlatform::clearMtkKeyStringPairs(
        static_cast<MsvcStdString *>(first),
        static_cast<MsvcStdString *>(last));
}

/* FUN_1404130b0 & FUN_1403a0ce0: copy & destroy SPhysicalVerifyParams0x1A8 (12 MsvcStdString @ +0x20) */
void c_FUN_1404130b0(void *dstRaw, const void *srcRaw) {
    if (!dstRaw || !srcRaw || dstRaw == srcRaw) return;
    auto *dstBytes = static_cast<uint8_t *>(dstRaw);
    const auto *srcBytes = static_cast<const uint8_t *>(srcRaw);
    memcpy(dstBytes, srcBytes, 0x20);
    auto *dstSlots = reinterpret_cast<MsvcStdString *>(dstBytes + 0x20);
    const auto *srcSlots = reinterpret_cast<const MsvcStdString *>(srcBytes + 0x20);
    for (int i = 0; i < 12; ++i) {
        qunlocking_abi::msvcStrCopyAssign(&dstSlots[i], &srcSlots[i]);
    }
}

void c_FUN_1403a0ce0(void *paramsRaw) {
    if (!paramsRaw) return;
    auto *slots = reinterpret_cast<MsvcStdString *>(static_cast<uint8_t *>(paramsRaw) + 0x20);
    for (int i = 0; i < 12; ++i) {
        qunlocking_abi::msvcStrTidy(&slots[i]);
    }
}

/* FUN_1403e4e40: destroy std::vector<MsvcStdString> */
uint64_t c_FUN_1403e4e40(int64_t *vecRaw) {
    if (!vecRaw) return 0;
    auto *beg = reinterpret_cast<MsvcStdString *>(vecRaw[0]);
    auto *end = reinterpret_cast<MsvcStdString *>(vecRaw[1]);
    auto *cap = reinterpret_cast<MsvcStdString *>(vecRaw[2]);
    if (beg) {
        for (MsvcStdString *it = beg; it != end; ++it) {
            qunlocking_abi::msvcStrTidy(it);
        }
        const size_t capBytes = static_cast<size_t>(
            reinterpret_cast<char *>(cap) - reinterpret_cast<char *>(beg));
        qunlocking_abi::msvcFreeBytes(beg, capBytes);
    }
    vecRaw[0] = vecRaw[1] = vecRaw[2] = 0;
    return 0;
}

/* FUN_1403878f0: out = inStr + cstrLiteral */
MsvcStdString *c_FUN_1403878f0(MsvcStdString *out, const MsvcStdString *inStr, const char *lit) {
    if (!out) return nullptr;
    if (inStr) {
        qunlocking_abi::msvcStrCopyConstruct(out, inStr);
    } else {
        qunlocking_abi::msvcStrConstruct(out, "", 0);
    }
    if (lit && *lit) {
        qunlocking_abi::msvcStrAppend(out, lit, strlen(lit));
    }
    return out;
}

/* FUN_140434dc0: out = prefixBytes || suffixBytes (concatenation helper used in CFileBased) */
MsvcStdString *c_FUN_140434dc0(MsvcStdString *out, uint64_t /*unused*/, const void * /*srcObj*/,
                               const void *p1, size_t len1, const void *p2, size_t len2) {
    if (!out) return nullptr;
    qunlocking_abi::msvcStrConstruct(out, p1, len1);
    if (p2 && len2 > 0) {
        qunlocking_abi::msvcStrAppend(out, p2, len2);
    }
    return out;
}

/* FUN_14041c8a0 & FUN_14041fba0: construct MsvcStdString from [first, last) */
MsvcStdString *c_FUN_14041c8a0(MsvcStdString *out, const char *first, const char *last) {
    if (!out) return nullptr;
    const size_t len = (first && last && last >= first) ? static_cast<size_t>(last - first) : 0;
    return qunlocking_abi::msvcStrConstruct(out, first, len);
}

MsvcStdString *c_FUN_14041fba0(MsvcStdString *out, const void *first, const void *last, size_t /*hint*/) {
    return c_FUN_14041c8a0(out, static_cast<const char *>(first), static_cast<const char *>(last));
}

/* FUN_14041a3c0, FUN_14041a850, FUN_14041b2b0, FUN_14041bb10 -> CHostReeFilesystemBridge */
void *c_FUN_14041a3c0(void * /*reeObj*/, void *outVecRaw) {
    if (!outVecRaw) return nullptr;
    opsListDirBridgeVft4(nullptr, nullptr, outVecRaw);
    if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
        MsvcStdString rootStr;
        qunlocking_abi::msvcStrConstruct(&rootStr, "", 0);
        opsListDirBridgeVft4(nullptr, &rootStr, outVecRaw);
        qunlocking_abi::msvcStrTidy(&rootStr);
    }
    return outVecRaw;
}

void *c_FUN_14041a850(void * /*reeObj*/, void *outVecRaw, uint64_t /*kind*/, void * /*a4*/) {
    struct Pair0x40 {
        MsvcStdString first;
        MsvcStdString second;
    };
    struct PairVec {
        Pair0x40 *begin;
        Pair0x40 *end;
        Pair0x40 *cap;
    };
    auto *vec = static_cast<PairVec *>(outVecRaw);
    if (!vec) return nullptr;
    vec->begin = vec->end = vec->cap = nullptr;
    if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
        std::vector<qunlocking::SHostMountEntry> mounts = bridge->readMountPoints();
        if (!mounts.empty()) {
            const size_t n = mounts.size();
            auto *arr = static_cast<Pair0x40 *>(
                qunlocking_abi::msvcAllocBytes(n * sizeof(Pair0x40)));
            for (size_t i = 0; i < n; ++i) {
                qunlocking_abi::msvcStrConstruct(
                    &arr[i].first, mounts[i].blockDevice.data(), mounts[i].blockDevice.size());
                qunlocking_abi::msvcStrConstruct(
                    &arr[i].second, mounts[i].mountPoint.data(), mounts[i].mountPoint.size());
            }
            vec->begin = arr;
            vec->end   = arr + n;
            vec->cap   = arr + n;
        }
    }
    return outVecRaw;
}

MsvcStdString *c_FUN_14041bb10(void * /*reeObj*/, MsvcStdString *outStr,
                               const MsvcStdString *filePath, uint64_t /*maxBytes*/) {
    if (!outStr) return nullptr;
    qunlocking_abi::msvcStrConstruct(outStr, "", 0);
    if (!filePath) return outStr;
    if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
        std::string rel(qunlocking_abi::msvcStrData(filePath), static_cast<size_t>(filePath->size));
        std::string data;
        if (bridge->readFileBytes(rel, &data)) {
            qunlocking_abi::msvcStrAssign(outStr, data.data(), data.size());
        }
    }
    return outStr;
}

MsvcStdString *c_FUN_14041b2b0(void * /*reeObj*/, MsvcStdString *outStr,
                               const MsvcStdString *partitionTag, void * /*arg4*/) {
    if (!outStr) return nullptr;
    qunlocking_abi::msvcStrConstruct(outStr, "", 0);
    if (!partitionTag) return outStr;
    if (auto *bridge = qunlocking::CHostReeFilesystemBridge::activeBridge()) {
        std::string tag(qunlocking_abi::msvcStrData(partitionTag),
                        static_cast<size_t>(partitionTag->size));
        std::string data;
        /* Direct partition blob lookup ("partitions/<tag>.img", "partitions/<tag>.bin", "<tag>.img", "<tag>")
         * or fallback to mounts table resolution */
        if (bridge->readFileBytes("partitions/" + tag + ".img", &data) ||
            bridge->readFileBytes("partitions/" + tag + ".bin", &data) ||
            bridge->readFileBytes(tag + ".img", &data) ||
            bridge->readFileBytes(tag + ".bin", &data) ||
            bridge->readFileBytes(tag, &data)) {
            qunlocking_abi::msvcStrAssign(outStr, data.data(), data.size());
        } else {
            data = bridge->loadFdeCryptoFooterForPartition(tag);
            if (!data.empty()) {
                qunlocking_abi::msvcStrAssign(outStr, data.data(), data.size());
            }
        }
    }
    return outStr;
}

/* FUN_140431960 / 31ad0 / 31c40 / 417e0 / 47c40: CKeyParameters RB-tree uint32 tag lookup */
static bool lookupKeyParamUint(const int64_t *treeHeader, uint32_t targetTag, uint32_t *outVal) {
    if (!treeHeader || !treeHeader[0]) return false;
    const uint64_t *head = reinterpret_cast<const uint64_t *>(treeHeader[0]);
    const uint64_t *cur  = reinterpret_cast<const uint64_t *>(head[1]);
    const uint64_t *cand = head;
    while (*reinterpret_cast<const uint8_t *>(reinterpret_cast<const char *>(cur) + 0x19) == 0) {
        const uint32_t curTag = *reinterpret_cast<const uint32_t *>(cur + 4);
        if (curTag < targetTag) {
            cur = reinterpret_cast<const uint64_t *>(cur[2]);
        } else {
            cand = cur;
            cur = reinterpret_cast<const uint64_t *>(cur[0]);
        }
    }
    if (*reinterpret_cast<const uint8_t *>(reinterpret_cast<const char *>(cand) + 0x19) == 0 &&
        *reinterpret_cast<const uint32_t *>(cand + 4) == targetTag) {
        if (outVal) *outVal = *reinterpret_cast<const uint32_t *>(cand + 6);
        return true;
    }
    return false;
}

uint32_t c_FUN_140431960(const int64_t *treeHeader, uint32_t tag) {
    uint32_t val = 0;
    return lookupKeyParamUint(treeHeader, tag, &val) ? val : 0U;
}

int64_t c_FUN_1404417e0(const int64_t *treeHeader, uint32_t tag) {
    return lookupKeyParamUint(treeHeader, tag, nullptr) ? 1LL : 0LL;
}

/* FUN_140447db0: string::replace/assign range [first, last) */
void c_FUN_140447db0(MsvcStdString *dst, int64_t * /*outIter*/, int64_t /*dstBegin*/,
                     const void *first, const void *last) {
    if (!dst) return;
    const size_t len = (first && last && last >= first)
        ? static_cast<size_t>(static_cast<const char *>(last) - static_cast<const char *>(first))
        : 0;
    qunlocking_abi::msvcStrAssign(dst, first, len);
}

/* FUN_14019fd10: dereference std::shared_ptr<T>::get() slot */
void *c_FUN_14019fd10(void *const *sharedPtrSlot) {
    return sharedPtrSlot ? *sharedPtrSlot : nullptr;
}

/* FUN_1403a5c80: return QMap<uint32_t, SPhysicalVerifyParams0x1A8> header at +0x00 of CAndroidDecrypt */
void *c_FUN_1403a5c80(void *androidDecryptObj) {
    return androidDecryptObj;
}

/* FUN_14030e8b0: clear & free std::vector<MsvcStdString> */
void c_FUN_14030e8b0(void *vecRaw) {
    c_FUN_1403e4e40(static_cast<int64_t *>(vecRaw));
}

/* FUN_14030de00: destroy range [first, last) of MsvcStdString */
void c_FUN_14030de00(void *firstRaw, void *lastRaw) {
    if (!firstRaw || !lastRaw) return;
    auto *first = static_cast<MsvcStdString *>(firstRaw);
    auto *last  = static_cast<MsvcStdString *>(lastRaw);
    for (MsvcStdString *it = first; it < last; ++it) {
        qunlocking_abi::msvcStrTidy(it);
    }
}

/* FUN_140443a30: std::string::insert(pos, src, n) */
MsvcStdString *c_FUN_140443a30(MsvcStdString *str, uint64_t pos,
                               const char *src, size_t n) {
    if (!str) return nullptr;
    if (!src || n == 0) return str;
    const char *oldData = qunlocking_abi::msvcStrData(str);
    const size_t oldLen = static_cast<size_t>(str->size);
    const size_t insPos = (pos < oldLen) ? static_cast<size_t>(pos) : oldLen;
    std::string combined;
    combined.reserve(oldLen + n);
    combined.append(oldData, insPos);
    combined.append(src, n);
    combined.append(oldData + insPos, oldLen - insPos);
    qunlocking_abi::msvcStrAssign(str, combined.data(), combined.size());
    return str;
}

/* FUN_140433830: fmt::vformat_to MsvcStdString ("{}/ce/{}/", "/data/system_de/{}/spblob/", "{:016x}", "users/{}/") */
void c_FUN_140433830(MsvcStdString *out, const void *fmtViewRaw, const void *argsRefRaw) {
    if (!out) return;
    qunlocking_abi::msvcStrInitEmpty(out);
    if (!fmtViewRaw || !argsRefRaw) return;

    struct FmtView {
        const char *ptr;
        uint64_t    len;
    };
    struct FmtArgsRef {
        uint64_t count;
        const void *data;
    };
    const auto *fv = static_cast<const FmtView *>(fmtViewRaw);
    const auto *ar = static_cast<const FmtArgsRef *>(argsRefRaw);
    if (!fv->ptr || fv->len == 0 || fv->len > 4096) return;

    std::string fmt(fv->ptr, static_cast<size_t>(fv->len));
    std::string res;

    if (ar->count == 2 && ar->data) {
        /* CeFmtPack: { int64 tags0; uint64 tags1; const char* basePtr; uint64 baseLen; uint32 uid; uint32 pad; } */
        struct CeFmtPack {
            int64_t     tags0;
            uint64_t    tags1;
            const char *basePtr;
            uint64_t    baseLen;
            uint32_t    uid;
            uint32_t    pad;
        };
        const auto *pack = static_cast<const CeFmtPack *>(ar->data);
        std::string arg0 = (pack->basePtr && pack->baseLen < 4096)
            ? std::string(pack->basePtr, static_cast<size_t>(pack->baseLen))
            : std::string();
        std::string arg1 = std::to_string(pack->uid);
        size_t pos0 = fmt.find("{}");
        if (pos0 != std::string::npos) {
            res = fmt.substr(0, pos0) + arg0;
            size_t pos1 = fmt.find("{}", pos0 + 2);
            if (pos1 != std::string::npos) {
                res += fmt.substr(pos0 + 2, pos1 - (pos0 + 2)) + arg1 + fmt.substr(pos1 + 2);
            } else {
                res += fmt.substr(pos0 + 2);
            }
        } else {
            res = fmt;
        }
    } else if (ar->count == 1 && ar->data) {
        struct FmtArg1 {
            uint64_t typeTag;
            int64_t  val;
        };
        const auto *a1 = static_cast<const FmtArg1 *>(ar->data);
        size_t posHex = fmt.find("{:016x}");
        if (posHex != std::string::npos) {
            char hexBuf[32] = {};
            std::snprintf(hexBuf, sizeof(hexBuf), "%016llx",
                          static_cast<unsigned long long>(static_cast<uint64_t>(a1->val)));
            res = fmt.substr(0, posHex) + hexBuf + fmt.substr(posHex + 7);
        } else if ((posHex = fmt.find("{:x}")) != std::string::npos) {
            char hexBuf[32] = {};
            std::snprintf(hexBuf, sizeof(hexBuf), "%llx",
                          static_cast<unsigned long long>(static_cast<uint64_t>(a1->val)));
            res = fmt.substr(0, posHex) + hexBuf + fmt.substr(posHex + 4);
        } else {
            size_t posDec = fmt.find("{}");
            if (posDec != std::string::npos) {
                std::string numStr = std::to_string(static_cast<int32_t>(a1->val));
                res = fmt.substr(0, posDec) + numStr + fmt.substr(posDec + 2);
            } else {
                res = fmt;
            }
        }
    } else {
        res = fmt;
    }

    qunlocking_abi::msvcStrConstruct(out, res.data(), res.size());
}

/* FUN_140420610: deep-clone RowMapNode (0x68 B) RB-tree for spHandleLookupLambda */
int64_t *c_FUN_140420610(void * /*holder*/, int64_t *srcNode, int64_t *dstNilHead, int64_t ctx) {
    if (!srcNode || !dstNilHead) return dstNilHead;
    const uint8_t isNil = *reinterpret_cast<const uint8_t *>(reinterpret_cast<const char *>(srcNode) + 0x19);
    if (isNil != 0) {
        return dstNilHead;
    }
    struct CloneRowNode {
        int64_t       left;
        int64_t       parent;
        int64_t       right;
        uint16_t      flags18;
        MsvcStdString key;
        MsvcStdString value;
        uint64_t      tag60;
    };
    static_assert(sizeof(CloneRowNode) == 0x68, "CloneRowNode must match 0x68-byte SqlRowMapNode layout");
    const auto *src = reinterpret_cast<const CloneRowNode *>(srcNode);
    auto *node = static_cast<CloneRowNode *>(FUN_140e361a4(sizeof(CloneRowNode)));
    std::memset(node, 0, sizeof(CloneRowNode));
    node->flags18 = 0x0000U;
    qunlocking_abi::msvcStrCopyConstruct(&node->key, &src->key);
    const int8_t vIdx = static_cast<int8_t>(src->tag60 & 0xFFU);
    if (vIdx == 2) {
        qunlocking_abi::msvcStrCopyConstruct(&node->value, &src->value);
    } else if (vIdx == 3) {
        struct RawVec { const uint8_t *b; const uint8_t *e; const uint8_t *c; };
        struct DstVec { uint8_t *b; uint8_t *e; uint8_t *c; };
        const auto *sv = reinterpret_cast<const RawVec *>(&src->value);
        auto *dv = reinterpret_cast<DstVec *>(&node->value);
        size_t len = (sv->b && sv->e >= sv->b) ? static_cast<size_t>(sv->e - sv->b) : 0;
        if (len > 0) {
            dv->b = static_cast<uint8_t *>(qunlocking_abi::msvcAllocBytes(len));
            std::memcpy(dv->b, sv->b, len);
            dv->e = dv->c = dv->b + len;
        }
    } else {
        node->value = src->value;
    }
    node->tag60 = src->tag60;

    int64_t *leftClone = c_FUN_140420610(nullptr, reinterpret_cast<int64_t *>(src->left), dstNilHead, ctx);
    int64_t *rightClone = c_FUN_140420610(nullptr, reinterpret_cast<int64_t *>(src->right), dstNilHead, ctx);
    node->left   = reinterpret_cast<int64_t>(leftClone);
    node->parent = reinterpret_cast<int64_t>(dstNilHead);
    node->right  = reinterpret_cast<int64_t>(rightClone);
    if (leftClone != dstNilHead) leftClone[1] = reinterpret_cast<int64_t>(node);
    if (rightClone != dstNilHead) rightClone[1] = reinterpret_cast<int64_t>(node);
    return reinterpret_cast<int64_t *>(node);
}

/* FUN_1404219c0: recursive free RowMapNode (0x68 B) RB-tree */
int64_t *c_FUN_1404219c0(void * /*dst*/, void * /*src*/, int64_t nodeAddr) {
    if (!nodeAddr) return nullptr;
    auto *nodeWords = reinterpret_cast<int64_t *>(static_cast<uintptr_t>(nodeAddr));
    while (*reinterpret_cast<const uint8_t *>(reinterpret_cast<const char *>(nodeWords) + 0x19) == 0) {
        int64_t rightChild = nodeWords[2];
        int64_t leftChild  = nodeWords[0];
        c_FUN_1404219c0(nullptr, nullptr, rightChild);
        c_FUN_140436c80(reinterpret_cast<char *>(nodeWords) + 0x20);
        thunk_FUN_140e3676c(nodeWords);
        if (!leftChild) break;
        nodeWords = reinterpret_cast<int64_t *>(static_cast<uintptr_t>(leftChild));
    }
    return nullptr;
}

/* FUN_140439ee0: std::less<MsvcStdString> comparator on RB-tree key */
char c_FUN_140439ee0(void * /*head*/, const MsvcStdString *a, const MsvcStdString *b) {
    if (!a || !b) return 0;
    const char *da = qunlocking_abi::msvcStrData(a);
    const char *db = qunlocking_abi::msvcStrData(b);
    const size_t minLen = (a->size < b->size) ? static_cast<size_t>(a->size) : static_cast<size_t>(b->size);
    const int cmp = (minLen > 0) ? std::memcmp(da, db, minLen) : 0;
    if (cmp < 0) return 1;
    if (cmp > 0) return 0;
    return (a->size < b->size) ? 1 : 0;
}

/* FUN_140e33af0 & FUN_1403d20c0 & QMapDataBase_recalcMostLeftNode: legitimate no-op helpers (do not trip stub tracer) */
uint64_t c_ext_benign_noop(void) {
    return 0;
}

/* FUN_1403cb540: std::vector<int32_t>::_Emplace_reallocate_at_end */
void c_FUN_1403cb540(void *vecRaw, void * /*where*/, const void *valRaw) {
    struct Vec32 {
        int32_t *begin;
        int32_t *end;
        int32_t *cap;
    };
    auto *v = static_cast<Vec32 *>(vecRaw);
    if (!v || !valRaw) return;
    const size_t oldSize = v->begin ? static_cast<size_t>(v->end - v->begin) : 0;
    const size_t oldCap  = v->begin ? static_cast<size_t>(v->cap - v->begin) : 0;
    const size_t newCap  = (oldCap == 0) ? 4 : (oldCap * 2);
    auto *newArr = static_cast<int32_t *>(qunlocking_abi::msvcAllocBytes(newCap * sizeof(int32_t)));
    if (oldSize > 0 && v->begin) {
        std::memcpy(newArr, v->begin, oldSize * sizeof(int32_t));
        qunlocking_abi::msvcFreeBytes(v->begin, oldCap * sizeof(int32_t));
    }
    newArr[oldSize] = *static_cast<const int32_t *>(valRaw);
    v->begin = newArr;
    v->end   = newArr + oldSize + 1;
    v->cap   = newArr + newCap;
}

/* FUN_14030de90: std::vector<MsvcStdString>::_Emplace_reallocate_at_end */
void *c_FUN_14030de90(void *vecRaw, void * /*where*/, const void *valRaw) {
    struct VecStr {
        MsvcStdString *begin;
        MsvcStdString *end;
        MsvcStdString *cap;
    };
    auto *v = static_cast<VecStr *>(vecRaw);
    if (!v || !valRaw) return nullptr;
    const size_t oldSize = v->begin ? static_cast<size_t>(v->end - v->begin) : 0;
    const size_t oldCap  = v->begin ? static_cast<size_t>(v->cap - v->begin) : 0;
    const size_t newCap  = (oldCap == 0) ? 4 : (oldCap * 2);
    auto *newArr = static_cast<MsvcStdString *>(
        qunlocking_abi::msvcAllocBytes(newCap * sizeof(MsvcStdString)));
    for (size_t i = 0; i < oldSize; ++i) {
        newArr[i] = v->begin[i];
    }
    if (v->begin) {
        qunlocking_abi::msvcFreeBytes(v->begin, oldCap * sizeof(MsvcStdString));
    }
    qunlocking_abi::msvcStrCopyConstruct(&newArr[oldSize], static_cast<const MsvcStdString *>(valRaw));
    v->begin = newArr;
    v->end   = newArr + oldSize + 1;
    v->cap   = newArr + newCap;
    return &newArr[oldSize];
}

/* std::_Func_impl_no_alloc vftable for SpCallbackFunc (locksettings.db row callback -> spHandleLookupLambda) */
} // extern "C"
namespace androidDecrypt { namespace support {
void spHandleLookupLambda(void *param1, void *param2, MsvcStdMapHeader *param3, int64_t param4);
void lambdaCopyNoAlloc(void *dstImpl, const void *srcLambda);
} }
namespace {
void spFuncClone(const void *self, void *dst) {
    androidDecrypt::support::lambdaCopyNoAlloc(dst, self);
}
void spFuncMove(void *self, void *dst) {
    androidDecrypt::support::lambdaCopyNoAlloc(dst, self);
}
void spFuncDoCall(void *self, int64_t *ctxPtr, MsvcStdMapHeader *rowMap) {
    int64_t ctxVal = ctxPtr ? *ctxPtr : 0;
    androidDecrypt::support::spHandleLookupLambda(
        reinterpret_cast<char *>(self) - 0x38,
        ctxPtr,
        rowMap,
        ctxVal);
}
const void *spFuncTargetType(const void *) {
    static const uint8_t s_dummyType[16] = {0};
    return s_dummyType;
}
void spFuncDeleteThis(void *self, bool dealloc) {
    if (dealloc && self) {
        thunk_FUN_140e3676c(self);
    }
}
const void *spFuncGet(const void *self) {
    return self;
}
} // namespace
extern "C" {
extern const void *const c_sp_func_impl_vftable_slots[8] = {
    reinterpret_cast<const void *>(&spFuncClone),
    reinterpret_cast<const void *>(&spFuncMove),
    reinterpret_cast<const void *>(&spFuncDoCall),
    reinterpret_cast<const void *>(&spFuncTargetType),
    reinterpret_cast<const void *>(&spFuncDeleteThis),
    reinterpret_cast<const void *>(&spFuncGet),
    nullptr,
    nullptr
};
extern const void *const c_sp_func_impl_vftable_ptr = c_sp_func_impl_vftable_slots;

__declspec(noinline) uint64_t c_ext_noop_ret0(void) {
    if (g_traceUnwiredStubs.load(std::memory_order_relaxed)) {
        const uintptr_t caller = reinterpret_cast<uintptr_t>(_ReturnAddress());
        g_lastUnwiredStubCaller.store(caller, std::memory_order_relaxed);
        const uint64_t n = g_unwiredStubHitCount.fetch_add(1, std::memory_order_relaxed) + 1;
        std::fprintf(stderr, "[QUNLOCKING-STUB-TRACE] Hit #%llu at caller=%p\n",
                     static_cast<unsigned long long>(n),
                     reinterpret_cast<void *>(caller));
    }
    return 0;
}

void *c_ext_ret_arg1(void *arg1) {
    return arg1;
}

/* 512-byte zeroed static block for external .rdata/.data sentinels & empty strings */
alignas(64) uint8_t c_ext_zero_data[512] = {0};

/* Safe dummy vftable (16 slots pointing to c_ext_noop_ret0) */
extern const void *const c_ext_dummy_vftable_slots[16] = {
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0),
    reinterpret_cast<const void *>(&c_ext_noop_ret0)
};

extern const void *const c_ext_dummy_vftable_ptr = c_ext_dummy_vftable_slots;

} // extern "C"

void FUN_140435b60(void *storeObj, const void *ownerPairRaw) {
    if (!storeObj) return;
    auto *store = static_cast<long long *>(storeObj);
    const auto *pair = static_cast<const long long *>(ownerPairRaw);
    store[0] = pair ? pair[0] : 0;
    store[1] = pair ? pair[1] : 0;
    auto *head = static_cast<long long *>(qunlocking_abi::msvcAllocBytes(0x58));
    head[0] = reinterpret_cast<long long>(head);
    head[1] = reinterpret_cast<long long>(head);
    head[2] = reinterpret_cast<long long>(head);
    *reinterpret_cast<uint16_t *>(head + 3) = 0x101;
    store[2] = reinterpret_cast<long long>(head);
    store[3] = 0;
    store[4] = 0;
    store[5] = 0;
    store[6] = 0;
}

#include "ext_alternatenames.inc"
