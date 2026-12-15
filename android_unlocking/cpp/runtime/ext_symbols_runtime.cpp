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
#include "qunlocking/cpassword_cracker.h"
#include "qunlocking/PhysicalCracker.h"
#include "qunlocking/CryptContext.h"
#include "cng_primitives.h"
#include "msvc_string_abi.h"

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

void c_msvc_str_resize_fill(void *dst, size_t newLen, char ch) {
    qunlocking_abi::msvcStrResizeFill(static_cast<MsvcStdString *>(dst), newLen, ch);
}

} // extern "C"

void FUN_1400f4840(void *s) { qunlocking_abi::msvcStrTidy(static_cast<MsvcStdString *>(s)); }
void FUN_1400f47c0(MsvcStdString *s, char *data, size_t len) {
    qunlocking_abi::msvcStrConstruct(s, data, len);
}
void FUN_1400f47c0(void *s, void *data, size_t len) {
    qunlocking_abi::msvcStrConstruct(static_cast<MsvcStdString *>(s), data, len);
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
        memset(iostream, 0, 0x20);
        /* Attach sbuf if basic_ios subobject follows */
        (void)sbuf;
    }
}

void c_iostream_dtor(void * /*iostream*/) {}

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

uint64_t c_ext_noop_ret0(void) {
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

#include "ext_alternatenames.inc"
