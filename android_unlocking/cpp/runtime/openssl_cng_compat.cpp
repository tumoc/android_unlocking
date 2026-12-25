/*
 * runtime/openssl_cng_compat.cpp
 * Windows CNG (bcrypt.lib) cryptographic engine + OpenSSL 1.1 C API stand-in
 * for the `qunlocking` reconstructed static library.
 */
#include "cng_primitives.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>

#include <stdlib.h>
#include <string.h>
#include <vector>

namespace qunlocking_cng {

namespace {

const wchar_t *algIdForHash(HashAlg alg) noexcept {
    switch (alg) {
    case kHashMd4:    return BCRYPT_MD4_ALGORITHM;
    case kHashMd5:    return BCRYPT_MD5_ALGORITHM;
    case kHashSha1:   return BCRYPT_SHA1_ALGORITHM;
    case kHashSha256: return BCRYPT_SHA256_ALGORITHM;
    case kHashSha384: return BCRYPT_SHA384_ALGORITHM;
    case kHashSha512: return BCRYPT_SHA512_ALGORITHM;
    default:          return nullptr;
    }
}

uint32_t rotl32(uint32_t x, int b) noexcept {
    return (x << b) | (x >> (32 - b));
}

void salsa20_8Core(uint32_t B[16]) noexcept {
    uint32_t x[16];
    memcpy(x, B, sizeof(x));
    for (int i = 0; i < 8; i += 2) {
        x[ 4] ^= rotl32(x[ 0] + x[12],  7);  x[ 8] ^= rotl32(x[ 4] + x[ 0],  9);
        x[12] ^= rotl32(x[ 8] + x[ 4], 13);  x[ 0] ^= rotl32(x[12] + x[ 8], 18);
        x[ 9] ^= rotl32(x[ 5] + x[ 1],  7);  x[13] ^= rotl32(x[ 9] + x[ 5],  9);
        x[ 1] ^= rotl32(x[13] + x[ 9], 13);  x[ 5] ^= rotl32(x[ 1] + x[13], 18);
        x[14] ^= rotl32(x[10] + x[ 6],  7);  x[ 2] ^= rotl32(x[14] + x[10],  9);
        x[ 6] ^= rotl32(x[ 2] + x[14], 13);  x[10] ^= rotl32(x[ 6] + x[ 2], 18);
        x[ 3] ^= rotl32(x[15] + x[11],  7);  x[ 7] ^= rotl32(x[ 3] + x[15],  9);
        x[11] ^= rotl32(x[ 7] + x[ 3], 13);  x[15] ^= rotl32(x[11] + x[ 7], 18);

        x[ 1] ^= rotl32(x[ 0] + x[ 3],  7);  x[ 2] ^= rotl32(x[ 1] + x[ 0],  9);
        x[ 3] ^= rotl32(x[ 2] + x[ 1], 13);  x[ 0] ^= rotl32(x[ 3] + x[ 2], 18);
        x[ 6] ^= rotl32(x[ 5] + x[ 4],  7);  x[ 7] ^= rotl32(x[ 6] + x[ 5],  9);
        x[ 4] ^= rotl32(x[ 7] + x[ 6], 13);  x[ 5] ^= rotl32(x[ 4] + x[ 7], 18);
        x[11] ^= rotl32(x[10] + x[ 9],  7);  x[ 8] ^= rotl32(x[11] + x[10],  9);
        x[ 9] ^= rotl32(x[ 8] + x[11], 13);  x[10] ^= rotl32(x[ 9] + x[ 8], 18);
        x[12] ^= rotl32(x[15] + x[14],  7);  x[13] ^= rotl32(x[12] + x[15],  9);
        x[14] ^= rotl32(x[13] + x[12], 13);  x[15] ^= rotl32(x[14] + x[13], 18);
    }
    for (int i = 0; i < 16; ++i) {
        B[i] += x[i];
    }
}

void scryptBlockMix(const uint32_t *B, uint32_t *Y, size_t r) noexcept {
    uint32_t X[16];
    memcpy(X, &B[(2 * r - 1) * 16], 64);
    for (size_t i = 0; i < 2 * r; ++i) {
        for (size_t j = 0; j < 16; ++j) {
            X[j] ^= B[i * 16 + j];
        }
        salsa20_8Core(X);
        size_t destIdx = (i / 2) + ((i & 1) ? r : 0);
        memcpy(&Y[destIdx * 16], X, 64);
    }
}

bool scryptRoMix(uint8_t *B, uint64_t N, size_t r) noexcept {
    if (r == 0 || r > (SIZE_MAX / 128U) || N < 2 || (N & (N - 1)) != 0) {
        return false;
    }
    const size_t wordsPerBlock = 32 * r;
    const size_t bytesPerBlock = 128 * r;
    if (N > (SIZE_MAX / bytesPerBlock)) {
        return false;
    }
    const uint64_t vBytes = N * static_cast<uint64_t>(bytesPerBlock);
    if (vBytes > (512ULL * 1024ULL * 1024ULL)) {
        return false;
    }
    try {
        std::vector<uint32_t> X(wordsPerBlock);
        std::vector<uint32_t> Y(wordsPerBlock);
        std::vector<uint32_t> V(static_cast<size_t>(N) * wordsPerBlock);

        memcpy(X.data(), B, bytesPerBlock);
        for (uint64_t i = 0; i < N; ++i) {
            memcpy(&V[static_cast<size_t>(i) * wordsPerBlock], X.data(), bytesPerBlock);
            scryptBlockMix(X.data(), Y.data(), r);
            X.swap(Y);
        }
        for (uint64_t i = 0; i < N; ++i) {
            uint64_t jLow  = X[(2 * r - 1) * 16];
            uint64_t jHigh = X[(2 * r - 1) * 16 + 1];
            uint64_t j = ((jHigh << 32) | jLow) & (N - 1);
            const uint32_t *Vj = &V[static_cast<size_t>(j) * wordsPerBlock];
            for (size_t k = 0; k < wordsPerBlock; ++k) {
                X[k] ^= Vj[k];
            }
            scryptBlockMix(X.data(), Y.data(), r);
            X.swap(Y);
        }
        memcpy(B, X.data(), bytesPerBlock);
        return true;
    } catch (...) {
        return false;
    }
}

void gf128MulAlpha(uint8_t tweak[16]) noexcept {
    /* Little-endian GF(2^128) multiply by x modulo x^128 + x^7 + x^2 + x + 1 (0x87) */
    uint8_t carry = 0;
    for (int i = 0; i < 16; ++i) {
        uint8_t nextCarry = (tweak[i] >> 7) & 1;
        tweak[i] = static_cast<uint8_t>((tweak[i] << 1) | carry);
        carry = nextCarry;
    }
    if (carry) {
        tweak[0] ^= 0x87;
    }
}

void gf128MulAlphaBe(uint8_t block[16]) noexcept {
    /* Big-endian GF(2^128) subkey shift for AES-CMAC (RB = 0x87) */
    uint8_t carry = 0;
    for (int i = 15; i >= 0; --i) {
        uint8_t nextCarry = (block[i] >> 7) & 1;
        block[i] = static_cast<uint8_t>((block[i] << 1) | carry);
        carry = nextCarry;
    }
    if (carry) {
        block[15] ^= 0x87;
    }
}

void incBe128(uint8_t ctr[16]) noexcept {
    for (int i = 15; i >= 0; --i) {
        if (++ctr[i] != 0) {
            break;
        }
    }
}

} // namespace

size_t hashDigestSize(HashAlg alg) noexcept {
    switch (alg) {
    case kHashMd4:    return 16;
    case kHashMd5:    return 16;
    case kHashSha1:   return 20;
    case kHashSha224: return 28;
    case kHashSha256: return 32;
    case kHashSha384: return 48;
    case kHashSha512: return 64;
    default:          return 0;
    }
}

bool computeHash(HashAlg alg,
                 const void *data, size_t dataLen,
                 uint8_t *outDigest, size_t outCap) noexcept {
    const size_t dlen = hashDigestSize(alg);
    if (dlen == 0 || outCap < dlen || !outDigest) {
        return false;
    }
    const wchar_t *algName = algIdForHash(alg);
    if (!algName) {
        return false;
    }
    if (!data && dataLen > 0) {
        return false;
    }
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, algName, nullptr, 0) < 0) {
        return false;
    }
    uint8_t dummy = 0;
    const PUCHAR pIn = (data && dataLen > 0) ? static_cast<PUCHAR>(const_cast<void *>(data)) : &dummy;
    NTSTATUS st = BCryptHash(hAlg, nullptr, 0,
                             pIn, static_cast<ULONG>(dataLen),
                             outDigest, static_cast<ULONG>(dlen));
    BCryptCloseAlgorithmProvider(hAlg, 0);
    return st >= 0;
}

bool computeHmac(HashAlg alg,
                 const void *key, size_t keyLen,
                 const void *data, size_t dataLen,
                 uint8_t *outMac, size_t *inoutMacLen) noexcept {
    const size_t dlen = hashDigestSize(alg);
    if (dlen == 0 || !outMac) {
        return false;
    }
    const wchar_t *algName = algIdForHash(alg);
    if (!algName) {
        return false;
    }
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, algName, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG) < 0) {
        return false;
    }
    uint8_t dummyKey = 0;
    uint8_t dummyData = 0;
    PUCHAR pKey = (key && keyLen > 0) ? static_cast<PUCHAR>(const_cast<void *>(key)) : &dummyKey;
    ULONG  cbKey = (key && keyLen > 0) ? static_cast<ULONG>(keyLen) : 0;
    PUCHAR pData = (data && dataLen > 0) ? static_cast<PUCHAR>(const_cast<void *>(data)) : &dummyData;
    ULONG  cbData = (data && dataLen > 0) ? static_cast<ULONG>(dataLen) : 0;

    uint8_t tmp[64] = {0};
    NTSTATUS st = BCryptHash(hAlg, pKey, cbKey, pData, cbData, tmp, static_cast<ULONG>(dlen));
    BCryptCloseAlgorithmProvider(hAlg, 0);
    if (st < 0) {
        return false;
    }
    memcpy(outMac, tmp, dlen);
    if (inoutMacLen) {
        *inoutMacLen = dlen;
    }
    return true;
}

bool computePbkdf2(HashAlg alg,
                   const void *pass, size_t passLen,
                   const void *salt, size_t saltLen,
                   uint64_t iterations,
                   uint8_t *outKey, size_t outKeyLen) noexcept {
    if (!outKey || outKeyLen == 0) {
        return false;
    }
    const wchar_t *algName = algIdForHash(alg);
    if (!algName) {
        return false;
    }
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, algName, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG) < 0) {
        return false;
    }
    PUCHAR pPass = (pass && passLen > 0) ? static_cast<PUCHAR>(const_cast<void *>(pass)) : nullptr;
    ULONG  cbPass = (pass && passLen > 0) ? static_cast<ULONG>(passLen) : 0;
    PUCHAR pSalt = (salt && saltLen > 0) ? static_cast<PUCHAR>(const_cast<void *>(salt)) : nullptr;
    ULONG  cbSalt = (salt && saltLen > 0) ? static_cast<ULONG>(saltLen) : 0;
    if (iterations == 0) {
        iterations = 1;
    }
    NTSTATUS st = BCryptDeriveKeyPBKDF2(hAlg,
                                        pPass, cbPass,
                                        pSalt, cbSalt,
                                        iterations,
                                        outKey, static_cast<ULONG>(outKeyLen),
                                        0);
    BCryptCloseAlgorithmProvider(hAlg, 0);
    return st >= 0;
}

bool computeScrypt(const void *pass, size_t passLen,
                   const void *salt, size_t saltLen,
                   uint64_t N, uint64_t r, uint64_t p,
                   uint8_t *outKey, size_t outKeyLen) noexcept {
    if (!outKey || outKeyLen == 0 || N < 2 || (N & (N - 1)) != 0 || r == 0 || p == 0) {
        return false;
    }
    if (r > (SIZE_MAX / 128U) || p > (SIZE_MAX / (128U * static_cast<size_t>(r)))) {
        return false;
    }
    const size_t blockSize = static_cast<size_t>(128 * r);
    const size_t totalLen = blockSize * static_cast<size_t>(p);
    if (totalLen > (512U * 1024U * 1024U)) {
        return false;
    }
    try {
        std::vector<uint8_t> B(totalLen, 0);
        if (!computePbkdf2(kHashSha256, pass, passLen, salt, saltLen, 1, B.data(), totalLen)) {
            return false;
        }
        for (size_t i = 0; i < static_cast<size_t>(p); ++i) {
            if (!scryptRoMix(B.data() + i * blockSize, N, static_cast<size_t>(r))) {
                return false;
            }
        }
        return computePbkdf2(kHashSha256, pass, passLen, B.data(), totalLen, 1, outKey, outKeyLen);
    } catch (...) {
        return false;
    }
}

bool aesEcbCrypt(bool encrypt,
                 const uint8_t *key, size_t keyLen,
                 const uint8_t *in, size_t inLen,
                 uint8_t *out) noexcept {
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) || (inLen % 16) != 0) {
        return false;
    }
    if (inLen == 0) {
        return true;
    }
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) {
        return false;
    }
    NTSTATUS st = BCryptSetProperty(hAlg, BCRYPT_CHAINING_MODE,
                                    reinterpret_cast<PUCHAR>(const_cast<wchar_t *>(BCRYPT_CHAIN_MODE_ECB)),
                                    sizeof(BCRYPT_CHAIN_MODE_ECB), 0);
    BCRYPT_KEY_HANDLE hKey = nullptr;
    if (st >= 0) {
        st = BCryptGenerateSymmetricKey(hAlg, &hKey, nullptr, 0,
                                        const_cast<PUCHAR>(key), static_cast<ULONG>(keyLen), 0);
    }
    std::vector<uint8_t> tmp(inLen);
    ULONG cbOut = 0;
    if (st >= 0) {
        if (encrypt) {
            st = BCryptEncrypt(hKey, const_cast<PUCHAR>(in), static_cast<ULONG>(inLen),
                               nullptr, nullptr, 0,
                               tmp.data(), static_cast<ULONG>(inLen), &cbOut, 0);
        } else {
            st = BCryptDecrypt(hKey, const_cast<PUCHAR>(in), static_cast<ULONG>(inLen),
                               nullptr, nullptr, 0,
                               tmp.data(), static_cast<ULONG>(inLen), &cbOut, 0);
        }
    }
    if (hKey) BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);
    if (st < 0 || cbOut != inLen) {
        return false;
    }
    memcpy(out, tmp.data(), inLen);
    return true;
}

size_t aesCbcCrypt(bool encrypt, bool pkcs7Padding,
                   const uint8_t *key, size_t keyLen,
                   const uint8_t *iv16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept {
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) || !out) {
        return 0;
    }
    if (!pkcs7Padding && (inLen == 0 || (inLen % 16) != 0)) {
        return 0;
    }
    if (!encrypt && (inLen == 0 || (inLen % 16) != 0)) {
        return 0;
    }

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) {
        return 0;
    }
    NTSTATUS st = BCryptSetProperty(hAlg, BCRYPT_CHAINING_MODE,
                                    reinterpret_cast<PUCHAR>(const_cast<wchar_t *>(BCRYPT_CHAIN_MODE_CBC)),
                                    sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    BCRYPT_KEY_HANDLE hKey = nullptr;
    if (st >= 0) {
        st = BCryptGenerateSymmetricKey(hAlg, &hKey, nullptr, 0,
                                        const_cast<PUCHAR>(key), static_cast<ULONG>(keyLen), 0);
    }
    uint8_t ivBuf[16] = {0};
    if (iv16) {
        memcpy(ivBuf, iv16, 16);
    }
    const ULONG flags = pkcs7Padding ? BCRYPT_BLOCK_PADDING : 0;
    const size_t maxNeeded = encrypt ? (inLen + 16) : inLen;
    std::vector<uint8_t> tmp(maxNeeded ? maxNeeded : 16, 0);
    uint8_t dummyIn = 0;
    PUCHAR pIn = (in && inLen > 0) ? const_cast<PUCHAR>(in) : &dummyIn;
    ULONG cbOut = 0;

    if (st >= 0) {
        if (encrypt) {
            st = BCryptEncrypt(hKey, pIn, static_cast<ULONG>(inLen),
                               nullptr, ivBuf, 16,
                               tmp.data(), static_cast<ULONG>(tmp.size()), &cbOut, flags);
        } else {
            st = BCryptDecrypt(hKey, pIn, static_cast<ULONG>(inLen),
                               nullptr, ivBuf, 16,
                               tmp.data(), static_cast<ULONG>(tmp.size()), &cbOut, flags);
        }
    }
    if (hKey) BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);
    if (st < 0) {
        return 0;
    }
    const size_t nCopy = (static_cast<size_t>(cbOut) <= outCap) ? static_cast<size_t>(cbOut) : outCap;
    memcpy(out, tmp.data(), nCopy);
    return nCopy;
}

size_t aesCtrCrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept {
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) || !out) {
        return 0;
    }
    if (inLen == 0) {
        return 0;
    }
    uint8_t ctr[16] = {0};
    if (iv16) {
        memcpy(ctr, iv16, 16);
    }
    std::vector<uint8_t> tmp(inLen);
    uint8_t keystream[16];
    for (size_t off = 0; off < inLen; off += 16) {
        if (!aesEcbCrypt(true, key, keyLen, ctr, 16, keystream)) {
            return 0;
        }
        incBe128(ctr);
        size_t chunk = (inLen - off < 16) ? (inLen - off) : 16;
        for (size_t j = 0; j < chunk; ++j) {
            tmp[off + j] = in[off + j] ^ keystream[j];
        }
    }
    size_t nCopy = (inLen <= outCap) ? inLen : outCap;
    memcpy(out, tmp.data(), nCopy);
    return nCopy;
}

size_t aesOfbCrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept {
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) || !out || inLen == 0) {
        return 0;
    }
    uint8_t state[16] = {0};
    if (iv16) {
        memcpy(state, iv16, 16);
    }
    std::vector<uint8_t> tmp(inLen);
    for (size_t off = 0; off < inLen; off += 16) {
        if (!aesEcbCrypt(true, key, keyLen, state, 16, state)) {
            return 0;
        }
        size_t chunk = (inLen - off < 16) ? (inLen - off) : 16;
        for (size_t j = 0; j < chunk; ++j) {
            tmp[off + j] = in[off + j] ^ state[j];
        }
    }
    size_t nCopy = (inLen <= outCap) ? inLen : outCap;
    memcpy(out, tmp.data(), nCopy);
    return nCopy;
}

size_t aesXtsCrypt(bool encrypt,
                   const uint8_t *key, size_t keyLen,
                   const uint8_t *tweak16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept {
    /* keyLen == 32 (AES-128-XTS) or 64 (AES-256-XTS); Key = K1 || K2 */
    if (!key || (keyLen != 32 && keyLen != 64) || !in || !out || inLen < 16) {
        return 0;
    }
    const size_t halfKey = keyLen / 2;
    const uint8_t *k1 = key;
    const uint8_t *k2 = key + halfKey;

    uint8_t T[16] = {0};
    if (tweak16) {
        memcpy(T, tweak16, 16);
    }
    if (!aesEcbCrypt(true, k2, halfKey, T, 16, T)) {
        return 0;
    }

    const size_t fullBlocks = inLen / 16;
    const size_t rem = inLen % 16;
    const size_t mainBlocks = (rem == 0) ? fullBlocks : (fullBlocks - 1);

    std::vector<uint8_t> tmp(inLen);
    uint8_t buf[16];

    for (size_t b = 0; b < mainBlocks; ++b) {
        const uint8_t *src = in + b * 16;
        uint8_t *dst = tmp.data() + b * 16;
        for (int i = 0; i < 16; ++i) buf[i] = src[i] ^ T[i];
        if (!aesEcbCrypt(encrypt, k1, halfKey, buf, 16, buf)) {
            return 0;
        }
        for (int i = 0; i < 16; ++i) dst[i] = buf[i] ^ T[i];
        gf128MulAlpha(T);
    }

    if (rem != 0) {
        /* XTS ciphertext stealing on final partial block */
        uint8_t T_last[16];
        uint8_t T_next[16];
        memcpy(T_last, T, 16);
        memcpy(T_next, T, 16);
        gf128MulAlpha(T_next);

        const uint8_t *T1 = encrypt ? T_last : T_next;
        const uint8_t *T2 = encrypt ? T_next : T_last;

        const uint8_t *penIn = in + mainBlocks * 16;
        const uint8_t *tailIn = in + (mainBlocks + 1) * 16;
        uint8_t *penOut = tmp.data() + mainBlocks * 16;
        uint8_t *tailOut = tmp.data() + (mainBlocks + 1) * 16;

        uint8_t CC[16];
        for (int i = 0; i < 16; ++i) buf[i] = penIn[i] ^ T1[i];
        if (!aesEcbCrypt(encrypt, k1, halfKey, buf, 16, buf)) {
            return 0;
        }
        for (int i = 0; i < 16; ++i) CC[i] = buf[i] ^ T1[i];

        uint8_t PP[16];
        memcpy(PP, tailIn, rem);
        memcpy(PP + rem, CC + rem, 16 - rem);
        memcpy(tailOut, CC, rem);

        for (int i = 0; i < 16; ++i) buf[i] = PP[i] ^ T2[i];
        if (!aesEcbCrypt(encrypt, k1, halfKey, buf, 16, buf)) {
            return 0;
        }
        for (int i = 0; i < 16; ++i) penOut[i] = buf[i] ^ T2[i];
    }

    size_t nCopy = (inLen <= outCap) ? inLen : outCap;
    memcpy(out, tmp.data(), nCopy);
    return nCopy;
}

size_t aesCbcCtsCrypt(bool encrypt,
                      const uint8_t *key, size_t keyLen,
                      const uint8_t *iv16,
                      const uint8_t *in, size_t inLen,
                      uint8_t *out, size_t outCap) noexcept {
    /* Exact NIST SP 800-38A CS3 matching qutils::AES FUN_1405db630!
     * Note: CS3 unconditionally swaps the last two blocks when inLen > 16 (even if inLen % 16 == 0). */
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) || !in || !out || inLen < 16) {
        return 0;
    }
    if (inLen == 16) {
        return aesCbcCrypt(encrypt, false, key, keyLen, iv16, in, 16, out, outCap);
    }

    const size_t tailLen = (inLen & 0xF) ? (inLen & 0xF) : 16;
    const size_t penIdx  = (inLen & 0xF) ? ((inLen >> 4) - 1) : ((inLen >> 4) - 2);
    const size_t penOff  = penIdx * 16;
    const size_t paddedLen = (penIdx + 2) * 16;

    if (!encrypt) {
        /* Decrypt penultimate ciphertext block C_{n-1} via raw AES-ECB to recover stolen tail */
        uint8_t decPen[16] = {0};
        if (!aesEcbCrypt(false, key, keyLen, in + penOff, 16, decPen)) {
            return 0;
        }
        std::vector<uint8_t> work(paddedLen, 0);
        memcpy(work.data(), in, inLen);
        if (tailLen < 16) {
            memcpy(work.data() + inLen, decPen + tailLen, 16 - tailLen);
        }
        /* Swap penultimate block and padded final block */
        uint8_t tmpBlk[16];
        memcpy(tmpBlk, work.data() + penOff, 16);
        memcpy(work.data() + penOff, work.data() + penOff + 16, 16);
        memcpy(work.data() + penOff + 16, tmpBlk, 16);

        if (aesCbcCrypt(false, false, key, keyLen, iv16,
                        work.data(), paddedLen, work.data(), paddedLen) != paddedLen) {
            return 0;
        }
        size_t nCopy = (inLen <= outCap) ? inLen : outCap;
        memcpy(out, work.data(), nCopy);
        return nCopy;
    } else {
        /* CS3 Encrypt: zero-pad final partial block, CBC-encrypt all blocks, swap last two, truncate */
        std::vector<uint8_t> work(paddedLen, 0);
        memcpy(work.data(), in, inLen);
        if (aesCbcCrypt(true, false, key, keyLen, iv16,
                        work.data(), paddedLen, work.data(), paddedLen) != paddedLen) {
            return 0;
        }
        uint8_t tmpBlk[16];
        memcpy(tmpBlk, work.data() + penOff, 16);
        memcpy(work.data() + penOff, work.data() + penOff + 16, 16);
        memcpy(work.data() + penOff + 16, tmpBlk, 16);

        size_t nCopy = (inLen <= outCap) ? inLen : outCap;
        memcpy(out, work.data(), nCopy);
        return nCopy;
    }
}

bool aesGcmDecrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv, size_t ivLen,
                   const uint8_t *aad, size_t aadLen,
                   const uint8_t *tag, size_t tagLen,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out) noexcept {
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) ||
        !iv || ivLen == 0 || !tag || tagLen < 12 || tagLen > 16) {
        return false;
    }
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) {
        return false;
    }
    NTSTATUS st = BCryptSetProperty(hAlg, BCRYPT_CHAINING_MODE,
                                    reinterpret_cast<PUCHAR>(const_cast<wchar_t *>(BCRYPT_CHAIN_MODE_GCM)),
                                    sizeof(BCRYPT_CHAIN_MODE_GCM), 0);
    BCRYPT_KEY_HANDLE hKey = nullptr;
    if (st >= 0) {
        st = BCryptGenerateSymmetricKey(hAlg, &hKey, nullptr, 0,
                                        const_cast<PUCHAR>(key), static_cast<ULONG>(keyLen), 0);
    }

    uint8_t tagCopy[16] = {0};
    memcpy(tagCopy, tag, tagLen);
    std::vector<uint8_t> ivCopy(iv, iv + ivLen);

    BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO authInfo;
    BCRYPT_INIT_AUTH_MODE_INFO(authInfo);
    authInfo.pbNonce = ivCopy.data();
    authInfo.cbNonce = static_cast<ULONG>(ivLen);
    authInfo.pbAuthData = (aad && aadLen > 0) ? const_cast<PUCHAR>(aad) : nullptr;
    authInfo.cbAuthData = (aad && aadLen > 0) ? static_cast<ULONG>(aadLen) : 0;
    authInfo.pbTag = tagCopy;
    authInfo.cbTag = static_cast<ULONG>(tagLen);

    uint8_t dummyIn = 0;
    uint8_t dummyOut = 0;
    std::vector<uint8_t> tmp(inLen ? inLen : 1, 0);
    PUCHAR pIn = (in && inLen > 0) ? const_cast<PUCHAR>(in) : &dummyIn;
    PUCHAR pOut = (inLen > 0) ? tmp.data() : &dummyOut;
    ULONG cbOut = 0;

    if (st >= 0) {
        st = BCryptDecrypt(hKey, pIn, static_cast<ULONG>(inLen),
                           &authInfo, nullptr, 0,
                           pOut, static_cast<ULONG>(inLen), &cbOut, 0);
    }
    if (hKey) BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);
    if (st < 0) {
        return false;
    }
    if (out && inLen > 0) {
        memcpy(out, tmp.data(), inLen);
    }
    return true;
}

bool aesGcmEncrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv, size_t ivLen,
                   const uint8_t *aad, size_t aadLen,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out,
                   uint8_t *outTag, size_t tagLen) noexcept {
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) ||
        !iv || ivLen == 0 || !outTag || tagLen < 12 || tagLen > 16) {
        return false;
    }
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) {
        return false;
    }
    NTSTATUS st = BCryptSetProperty(hAlg, BCRYPT_CHAINING_MODE,
                                    reinterpret_cast<PUCHAR>(const_cast<wchar_t *>(BCRYPT_CHAIN_MODE_GCM)),
                                    sizeof(BCRYPT_CHAIN_MODE_GCM), 0);
    BCRYPT_KEY_HANDLE hKey = nullptr;
    if (st >= 0) {
        st = BCryptGenerateSymmetricKey(hAlg, &hKey, nullptr, 0,
                                        const_cast<PUCHAR>(key), static_cast<ULONG>(keyLen), 0);
    }

    uint8_t tagBuf[16] = {0};
    std::vector<uint8_t> ivCopy(iv, iv + ivLen);

    BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO authInfo;
    BCRYPT_INIT_AUTH_MODE_INFO(authInfo);
    authInfo.pbNonce = ivCopy.data();
    authInfo.cbNonce = static_cast<ULONG>(ivLen);
    authInfo.pbAuthData = (aad && aadLen > 0) ? const_cast<PUCHAR>(aad) : nullptr;
    authInfo.cbAuthData = (aad && aadLen > 0) ? static_cast<ULONG>(aadLen) : 0;
    authInfo.pbTag = tagBuf;
    authInfo.cbTag = static_cast<ULONG>(tagLen);

    uint8_t dummyIn = 0;
    uint8_t dummyOut = 0;
    std::vector<uint8_t> tmp(inLen ? inLen : 1, 0);
    PUCHAR pIn = (in && inLen > 0) ? const_cast<PUCHAR>(in) : &dummyIn;
    PUCHAR pOut = (inLen > 0) ? tmp.data() : &dummyOut;
    ULONG cbOut = 0;

    if (st >= 0) {
        st = BCryptEncrypt(hKey, pIn, static_cast<ULONG>(inLen),
                           &authInfo, nullptr, 0,
                           pOut, static_cast<ULONG>(inLen), &cbOut, 0);
    }
    if (hKey) BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);
    if (st < 0) {
        return false;
    }
    if (out && inLen > 0) {
        memcpy(out, tmp.data(), inLen);
    }
    memcpy(outTag, tagBuf, tagLen);
    return true;
}

bool aesCmac(const uint8_t *key, size_t keyLen,
             const uint8_t *msg, size_t msgLen,
             uint8_t outMac16[16]) noexcept {
    if (!key || (keyLen != 16 && keyLen != 24 && keyLen != 32) || !outMac16) {
        return false;
    }
    uint8_t zero[16] = {0};
    uint8_t K1[16] = {0};
    if (!aesEcbCrypt(true, key, keyLen, zero, 16, K1)) {
        return false;
    }
    gf128MulAlphaBe(K1);
    uint8_t K2[16];
    memcpy(K2, K1, 16);
    gf128MulAlphaBe(K2);

    const size_t nBlocks = (msgLen == 0) ? 1 : ((msgLen + 15) / 16);
    const bool complete = (msgLen > 0) && ((msgLen % 16) == 0);

    uint8_t X[16] = {0};
    for (size_t b = 0; b + 1 < nBlocks; ++b) {
        for (int i = 0; i < 16; ++i) {
            X[i] ^= msg[b * 16 + i];
        }
        if (!aesEcbCrypt(true, key, keyLen, X, 16, X)) {
            return false;
        }
    }

    uint8_t lastBlock[16] = {0};
    const size_t lastOff = (nBlocks - 1) * 16;
    const size_t rem = (msgLen > lastOff) ? (msgLen - lastOff) : 0;
    if (rem > 0 && msg) {
        memcpy(lastBlock, msg + lastOff, rem);
    }
    if (complete) {
        for (int i = 0; i < 16; ++i) lastBlock[i] ^= K1[i];
    } else {
        lastBlock[rem] = 0x80;
        for (int i = 0; i < 16; ++i) lastBlock[i] ^= K2[i];
    }
    for (int i = 0; i < 16; ++i) {
        X[i] ^= lastBlock[i];
    }
    return aesEcbCrypt(true, key, keyLen, X, 16, outMac16);
}

} // namespace qunlocking_cng

/* ============================================================================
 * OpenSSL 1.1 C API Compatibility Layer
 * ============================================================================ */
namespace {

struct FakeEvpMd {
    qunlocking_cng::HashAlg alg;
    int digestSize;
};

const FakeEvpMd kMdSha1   = { qunlocking_cng::kHashSha1,   20 };
const FakeEvpMd kMdSha256 = { qunlocking_cng::kHashSha256, 32 };
const FakeEvpMd kMdSha512 = { qunlocking_cng::kHashSha512, 64 };

enum FakeCipherMode {
    kCipherCbc = 1,
    kCipherGcm = 2,
};

struct FakeEvpCipher {
    FakeCipherMode mode;
    size_t keyLen;
    size_t defaultIvLen;
};

const FakeEvpCipher kAes128Cbc = { kCipherCbc, 16, 16 };
const FakeEvpCipher kAes192Cbc = { kCipherCbc, 24, 16 };
const FakeEvpCipher kAes256Cbc = { kCipherCbc, 32, 16 };
const FakeEvpCipher kAes128Gcm = { kCipherGcm, 16, 12 };
const FakeEvpCipher kAes192Gcm = { kCipherGcm, 24, 12 };
const FakeEvpCipher kAes256Gcm = { kCipherGcm, 32, 12 };

struct FakeEvpCipherCtx {
    const FakeEvpCipher *cipher = nullptr;
    std::vector<uint8_t> key;
    std::vector<uint8_t> iv;
    size_t               ivLen = 0;
    std::vector<uint8_t> aad;
    std::vector<uint8_t> ct;
    uint8_t              tag[16] = {0};
    size_t               tagLen = 0;
    int                  padding = 1;
    uint8_t             *pendingOut = nullptr;
};

struct FakeHmacCtx {
    qunlocking_cng::HashAlg alg = qunlocking_cng::kHashSha256;
    std::vector<uint8_t>    key;
    std::vector<uint8_t>    buf;
};

struct FakeScryptPkeyCtx {
    int                  id = 0;
    std::vector<uint8_t> pass;
    std::vector<uint8_t> salt;
    uint64_t             N = 16384;
    uint64_t             r = 8;
    uint64_t             p = 1;
    uint64_t             maxmem = 0;
};

struct FakeBignum {
    std::vector<uint8_t> bytes; /* big-endian unsigned bytes */
};

struct FakeRsa {
    FakeBignum *n = nullptr;
    FakeBignum *e = nullptr;
    FakeBignum *d = nullptr;
};

struct FakeEvpPkey {
    FakeRsa *rsa = nullptr;
};

struct FakeAsn1String {
    int      length = 0;
    int      type = 0;
    uint8_t *data = nullptr;
    long     flags = 0;
    long     intVal = 0;
};

} // namespace

extern "C" {

int OPENSSL_init_crypto(uint64_t /*opts*/, const void * /*settings*/) {
    return 1;
}

void CRYPTO_free(void *ptr, const char * /*file*/, int /*line*/) {
    free(ptr);
}

unsigned long ERR_peek_last_error(void) {
    return 0;
}

char *ERR_error_string(unsigned long /*e*/, char *buf) {
    static char s_err[] = "OpenSSL/CNG ok";
    if (buf) {
        strcpy(buf, s_err);
        return buf;
    }
    return s_err;
}

/* ---- EVP_MD & One-shot SHA* ---- */
const void *EVP_sha1(void)   { return &kMdSha1; }
const void *EVP_sha256(void) { return &kMdSha256; }
const void *EVP_sha512(void) { return &kMdSha512; }

int EVP_MD_size(const void *md) {
    if (!md) return 32;
    return static_cast<const FakeEvpMd *>(md)->digestSize;
}

unsigned char *SHA1(const unsigned char *d, size_t n, unsigned char *md) {
    thread_local unsigned char s_buf[20];
    unsigned char *out = md ? md : s_buf;
    qunlocking_cng::computeHash(qunlocking_cng::kHashSha1, d, n, out, 20);
    return out;
}

unsigned char *SHA256(const unsigned char *d, size_t n, unsigned char *md) {
    thread_local unsigned char s_buf[32];
    unsigned char *out = md ? md : s_buf;
    qunlocking_cng::computeHash(qunlocking_cng::kHashSha256, d, n, out, 32);
    return out;
}

unsigned char *SHA512(const unsigned char *d, size_t n, unsigned char *md) {
    thread_local unsigned char s_buf[64];
    unsigned char *out = md ? md : s_buf;
    qunlocking_cng::computeHash(qunlocking_cng::kHashSha512, d, n, out, 64);
    return out;
}

/* ---- HMAC ---- */
unsigned char *HMAC(const void *evp_md,
                    const void *key, int key_len,
                    const unsigned char *d, size_t n,
                    unsigned char *md, unsigned int *md_len) {
    thread_local unsigned char s_buf[64];
    const auto *m = evp_md ? static_cast<const FakeEvpMd *>(evp_md) : &kMdSha256;
    unsigned char *out = md ? md : s_buf;
    size_t macLen = 0;
    if (!qunlocking_cng::computeHmac(m->alg,
                                     key, key_len > 0 ? static_cast<size_t>(key_len) : 0,
                                     d, n, out, &macLen)) {
        return nullptr;
    }
    if (md_len) {
        *md_len = static_cast<unsigned int>(macLen);
    }
    return out;
}

void *HMAC_CTX_new(void) {
    return new (std::nothrow) FakeHmacCtx();
}

void HMAC_CTX_free(void *ctx) {
    delete static_cast<FakeHmacCtx *>(ctx);
}

int HMAC_Init_ex(void *ctx, const void *key, int len, const void *md, void * /*impl*/) {
    auto *c = static_cast<FakeHmacCtx *>(ctx);
    if (!c) return 0;
    if (md) {
        c->alg = static_cast<const FakeEvpMd *>(md)->alg;
    }
    if (key) {
        const auto *kb = static_cast<const uint8_t *>(key);
        c->key.assign(kb, kb + (len > 0 ? len : 0));
    }
    c->buf.clear();
    return 1;
}

int HMAC_Update(void *ctx, const unsigned char *data, size_t len) {
    auto *c = static_cast<FakeHmacCtx *>(ctx);
    if (!c) return 0;
    if (data && len > 0) {
        c->buf.insert(c->buf.end(), data, data + len);
    }
    return 1;
}

int HMAC_Final(void *ctx, unsigned char *md, unsigned int *len) {
    auto *c = static_cast<FakeHmacCtx *>(ctx);
    if (!c || !md) return 0;
    size_t outLen = 0;
    if (!qunlocking_cng::computeHmac(c->alg,
                                     c->key.data(), c->key.size(),
                                     c->buf.data(), c->buf.size(),
                                     md, &outLen)) {
        return 0;
    }
    if (len) {
        *len = static_cast<unsigned int>(outLen);
    }
    return 1;
}

/* ---- PBKDF2 ---- */
int PKCS5_PBKDF2_HMAC(const char *pass, int passlen,
                      const unsigned char *salt, int saltlen,
                      int iter, const void *digest,
                      int keylen, unsigned char *out) {
    if (!out || keylen <= 0) return 0;
    const auto *m = digest ? static_cast<const FakeEvpMd *>(digest) : &kMdSha1;
    size_t pLen = 0;
    if (pass) {
        pLen = (passlen >= 0) ? static_cast<size_t>(passlen) : strlen(pass);
    }
    size_t sLen = (salt && saltlen > 0) ? static_cast<size_t>(saltlen) : 0;
    return qunlocking_cng::computePbkdf2(m->alg, pass, pLen, salt, sLen,
                                         iter > 0 ? static_cast<uint64_t>(iter) : 1,
                                         out, static_cast<size_t>(keylen)) ? 1 : 0;
}

int PKCS5_PBKDF2_HMAC_SHA1(const char *pass, int passlen,
                           const unsigned char *salt, int saltlen,
                           int iter, int keylen, unsigned char *out) {
    return PKCS5_PBKDF2_HMAC(pass, passlen, salt, saltlen, iter, &kMdSha1, keylen, out);
}

/* ---- EVP_CIPHER (AES-128/192/256 CBC & GCM) ---- */
const void *EVP_aes_128_cbc(void) { return &kAes128Cbc; }
const void *EVP_aes_192_cbc(void) { return &kAes192Cbc; }
const void *EVP_aes_256_cbc(void) { return &kAes256Cbc; }
const void *EVP_aes_128_gcm(void) { return &kAes128Gcm; }
const void *EVP_aes_192_gcm(void) { return &kAes192Gcm; }
const void *EVP_aes_256_gcm(void) { return &kAes256Gcm; }

void *EVP_CIPHER_CTX_new(void) {
    return new (std::nothrow) FakeEvpCipherCtx();
}

void EVP_CIPHER_CTX_free(void *ctx) {
    delete static_cast<FakeEvpCipherCtx *>(ctx);
}

int EVP_CIPHER_CTX_set_padding(void *ctx, int pad) {
    auto *c = static_cast<FakeEvpCipherCtx *>(ctx);
    if (!c) return 0;
    c->padding = pad;
    return 1;
}

int EVP_CIPHER_CTX_ctrl(void *ctx, int type, int arg, void *ptr) {
    auto *c = static_cast<FakeEvpCipherCtx *>(ctx);
    if (!c) return 0;
    /* EVP_CTRL_AEAD_SET_IVLEN == 0x09, EVP_CTRL_AEAD_SET_TAG == 0x11 */
    if (type == 0x09) {
        if (arg <= 0) return 0;
        c->ivLen = static_cast<size_t>(arg);
        return 1;
    }
    if (type == 0x11) {
        if (!ptr || arg < 12 || arg > 16) return 0;
        memcpy(c->tag, ptr, static_cast<size_t>(arg));
        c->tagLen = static_cast<size_t>(arg);
        return 1;
    }
    return 0;
}

int EVP_DecryptInit_ex(void *ctx, const void *cipher, void * /*impl*/,
                       const unsigned char *key, const unsigned char *iv) {
    auto *c = static_cast<FakeEvpCipherCtx *>(ctx);
    if (!c) return 0;
    if (cipher) {
        c->cipher = static_cast<const FakeEvpCipher *>(cipher);
        c->ivLen = c->cipher->defaultIvLen;
        c->tagLen = 0;
        memset(c->tag, 0, sizeof(c->tag));
        c->aad.clear();
        c->ct.clear();
        c->pendingOut = nullptr;
    }
    if (!c->cipher) return 0;
    if (key) {
        c->key.assign(key, key + c->cipher->keyLen);
    }
    if (iv) {
        size_t nIv = (c->ivLen > 0) ? c->ivLen : c->cipher->defaultIvLen;
        c->iv.assign(iv, iv + nIv);
    }
    return 1;
}

int EVP_DecryptUpdate(void *ctx, unsigned char *out, int *outl,
                      const unsigned char *in, int inl) {
    auto *c = static_cast<FakeEvpCipherCtx *>(ctx);
    if (!c || !c->cipher || !outl || inl < 0) return 0;
    if (c->cipher->mode == kCipherGcm && out == nullptr) {
        if (in && inl > 0) {
            c->aad.insert(c->aad.end(), in, in + inl);
        }
        *outl = inl;
        return 1;
    }
    if (out != nullptr) {
        if (!c->pendingOut) {
            c->pendingOut = out;
        }
        if (in && inl > 0) {
            c->ct.insert(c->ct.end(), in, in + inl);
        }
        if (c->cipher->mode == kCipherGcm) {
            /* Write length reported at Update; verified & written by Final (or right away if tag already set) */
            *outl = inl;
            return 1;
        }
        /* For CBC we defer decryption until Final so PKCS#7 padding works cleanly across chunks */
        *outl = 0;
        return 1;
    }
    *outl = 0;
    return 1;
}

int EVP_DecryptFinal_ex(void *ctx, unsigned char *outm, int *outl) {
    auto *c = static_cast<FakeEvpCipherCtx *>(ctx);
    if (!c || !c->cipher || !outl) return 0;
    *outl = 0;

    if (c->cipher->mode == kCipherGcm) {
        uint8_t *dst = c->pendingOut ? c->pendingOut : outm;
        if (!qunlocking_cng::aesGcmDecrypt(c->key.data(), c->key.size(),
                                           c->iv.data(), c->iv.size(),
                                           c->aad.data(), c->aad.size(),
                                           c->tag, c->tagLen,
                                           c->ct.data(), c->ct.size(),
                                           dst)) {
            return 0;
        }
        *outl = 0; /* Update already reported c->ct.size() bytes */
        return 1;
    }

    if (c->cipher->mode == kCipherCbc) {
        uint8_t *dst = c->pendingOut ? c->pendingOut : outm;
        if (!dst) return 0;
        const uint8_t *ivPtr = (c->iv.size() >= 16) ? c->iv.data() : nullptr;
        size_t nPlain = qunlocking_cng::aesCbcCrypt(false, c->padding != 0,
                                                    c->key.data(), c->key.size(),
                                                    ivPtr,
                                                    c->ct.data(), c->ct.size(),
                                                    dst, c->ct.size());
        if (nPlain == 0 && !c->ct.empty()) {
            return 0;
        }
        *outl = static_cast<int>(nPlain);
        return 1;
    }
    return 0;
}

/* ---- EVP_PKEY scrypt KDF (id == 0x3cd == EVP_PKEY_SCRYPT) ---- */
void *EVP_PKEY_CTX_new_id(int id, void * /*e*/) {
    auto *ctx = new (std::nothrow) FakeScryptPkeyCtx();
    if (ctx) ctx->id = id;
    return ctx;
}

void EVP_PKEY_CTX_free(void *ctx) {
    delete static_cast<FakeScryptPkeyCtx *>(ctx);
}

int EVP_PKEY_derive_init(void *ctx) {
    return ctx ? 1 : 0;
}

int EVP_PKEY_CTX_ctrl(void *ctx, int /*keytype*/, int /*optype*/,
                      int cmd, int p1, void *p2) {
    auto *c = static_cast<FakeScryptPkeyCtx *>(ctx);
    if (!c) return 0;
    /* OpenSSL EVP_PKEY_CTRL_SCRYPT_PASS = 0x1008, SALT = 0x1009 */
    if (cmd == 0x1008) {
        const auto *b = static_cast<const uint8_t *>(p2);
        c->pass.assign(b ? b : reinterpret_cast<const uint8_t *>(""),
                       (b && p1 > 0) ? (b + p1) : (b ? b : reinterpret_cast<const uint8_t *>("")));
        return 1;
    }
    if (cmd == 0x1009) {
        const auto *b = static_cast<const uint8_t *>(p2);
        c->salt.assign(b ? b : reinterpret_cast<const uint8_t *>(""),
                       (b && p1 > 0) ? (b + p1) : (b ? b : reinterpret_cast<const uint8_t *>("")));
        return 1;
    }
    return 1;
}

int EVP_PKEY_CTX_ctrl_uint64(void *ctx, int /*keytype*/, int /*optype*/,
                             int cmd, uint64_t value) {
    auto *c = static_cast<FakeScryptPkeyCtx *>(ctx);
    if (!c) return 0;
    /* N = 0x100A, R = 0x100B, P = 0x100C, MAXMEM = 0x100D */
    switch (cmd) {
    case 0x100A: c->N = value; break;
    case 0x100B: c->r = value; break;
    case 0x100C: c->p = value; break;
    case 0x100D: c->maxmem = value; break;
    default: break;
    }
    return 1;
}

int EVP_PKEY_derive(void *ctx, unsigned char *key, size_t *keylen) {
    auto *c = static_cast<FakeScryptPkeyCtx *>(ctx);
    if (!c || !keylen) return 0;
    if (!key) return 1;
    if (c->maxmem > 0 && c->N > 0 && c->r > 0) {
        if (c->r > (UINT64_MAX / 128ULL) || c->N > (UINT64_MAX / (128ULL * c->r))) {
            return 0;
        }
        const uint64_t estMem = 128ULL * c->r * c->N;
        if (estMem > c->maxmem) {
            return 0;
        }
    }
    return qunlocking_cng::computeScrypt(c->pass.data(), c->pass.size(),
                                         c->salt.data(), c->salt.size(),
                                         c->N, c->r, c->p,
                                         key, *keylen) ? 1 : 0;
}

/* ---- BIGNUM & RSA minimal helpers ---- */
void *BN_new(void) {
    return new (std::nothrow) FakeBignum();
}

void BN_free(void *a) {
    delete static_cast<FakeBignum *>(a);
}

void *BN_bin2bn(const unsigned char *s, int len, void *ret) {
    auto *bn = ret ? static_cast<FakeBignum *>(ret) : new (std::nothrow) FakeBignum();
    if (!bn) return nullptr;
    if (s && len > 0) {
        bn->bytes.assign(s, s + len);
    } else {
        bn->bytes.clear();
    }
    return bn;
}

int BN_bn2bin(const void *a, unsigned char *to) {
    const auto *bn = static_cast<const FakeBignum *>(a);
    if (!bn) return 0;
    size_t off = 0;
    while (off < bn->bytes.size() && bn->bytes[off] == 0) ++off;
    size_t n = bn->bytes.size() - off;
    if (to && n > 0) {
        memcpy(to, bn->bytes.data() + off, n);
    }
    return static_cast<int>(n);
}

int BN_num_bits(const void *a) {
    const auto *bn = static_cast<const FakeBignum *>(a);
    if (!bn) return 0;
    size_t off = 0;
    while (off < bn->bytes.size() && bn->bytes[off] == 0) ++off;
    if (off >= bn->bytes.size()) return 0;
    uint8_t top = bn->bytes[off];
    int topBits = 0;
    while (top != 0) {
        ++topBits;
        top >>= 1;
    }
    return static_cast<int>((bn->bytes.size() - off - 1) * 8) + topBits;
}

int BN_set_word(void *a, unsigned long long w) {
    auto *bn = static_cast<FakeBignum *>(a);
    if (!bn) return 0;
    bn->bytes.clear();
    if (w == 0) return 1;
    uint8_t tmp[8];
    int n = 0;
    for (int i = 7; i >= 0; --i) {
        uint8_t b = static_cast<uint8_t>((w >> (i * 8)) & 0xFF);
        if (b != 0 || n > 0) {
            tmp[n++] = b;
        }
    }
    bn->bytes.assign(tmp, tmp + n);
    return 1;
}

void *RSA_new(void) {
    return new (std::nothrow) FakeRsa();
}

void RSA_free(void *r) {
    auto *rsa = static_cast<FakeRsa *>(r);
    if (!rsa) return;
    BN_free(rsa->n);
    BN_free(rsa->e);
    BN_free(rsa->d);
    delete rsa;
}

const void *RSA_get0_n(const void *r) {
    return r ? static_cast<const FakeRsa *>(r)->n : nullptr;
}

const void *RSA_get0_e(const void *r) {
    return r ? static_cast<const FakeRsa *>(r)->e : nullptr;
}

const void *RSA_get0_d(const void *r) {
    return r ? static_cast<const FakeRsa *>(r)->d : nullptr;
}

int RSA_set0_key(void *r, void *n, void *e, void *d) {
    auto *rsa = static_cast<FakeRsa *>(r);
    if (!rsa) return 0;
    if (n) { BN_free(rsa->n); rsa->n = static_cast<FakeBignum *>(n); }
    if (e) { BN_free(rsa->e); rsa->e = static_cast<FakeBignum *>(e); }
    if (d) { BN_free(rsa->d); rsa->d = static_cast<FakeBignum *>(d); }
    return 1;
}

void EVP_PKEY_free(void *pkey) {
    auto *p = static_cast<FakeEvpPkey *>(pkey);
    if (!p) return;
    RSA_free(p->rsa);
    delete p;
}

void *EVP_PKEY_get0_RSA(void *pkey) {
    auto *p = static_cast<FakeEvpPkey *>(pkey);
    return p ? p->rsa : nullptr;
}

void *d2i_PrivateKey(int /*type*/, void ** /*a*/, const unsigned char ** /*pp*/, long /*length*/) {
    return nullptr;
}

/* ---- ASN.1 / Keymaster DER helpers ---- */
int ASN1_ENUMERATED_set(void *a, long v) {
    auto *s = static_cast<FakeAsn1String *>(a);
    if (!s) return 0;
    s->intVal = v;
    return 1;
}

long ASN1_INTEGER_get(const void *a) {
    const auto *s = static_cast<const FakeAsn1String *>(a);
    if (!s) return 0;
    if (s->data && s->length > 0 && s->length <= 8) {
        long val = 0;
        for (int i = 0; i < s->length; ++i) {
            val = (val << 8) | s->data[i];
        }
        return val;
    }
    return s->intVal;
}

int ASN1_OCTET_STRING_set(void *x, const unsigned char *d, int len) {
    auto *s = static_cast<FakeAsn1String *>(x);
    if (!s || len < 0) return 0;
    free(s->data);
    s->data = nullptr;
    s->length = 0;
    if (len > 0 && d) {
        s->data = static_cast<uint8_t *>(malloc(static_cast<size_t>(len)));
        if (!s->data) return 0;
        memcpy(s->data, d, static_cast<size_t>(len));
        s->length = len;
    }
    return 1;
}

void *ASN1_item_new(const void * /*it*/) {
    void *p = calloc(1, 256);
    return p;
}

void ASN1_item_free(void *val, const void * /*it*/) {
    free(val);
}

void *ASN1_item_d2i(void ** /*val*/, const unsigned char ** /*in*/, long /*len*/, const void * /*it*/) {
    return nullptr;
}

int ASN1_item_i2d(void * /*val*/, unsigned char **out, const void * /*it*/) {
    if (out && *out == nullptr) {
        *out = static_cast<unsigned char *>(calloc(1, 2));
        if (*out) {
            (*out)[0] = 0x30; /* empty ASN.1 SEQUENCE */
            (*out)[1] = 0x00;
            return 2;
        }
    }
    return 0;
}

void *d2i_KM_EKEY_BLOB(void ** /*a*/, const unsigned char ** /*pp*/, long /*length*/) {
    return nullptr;
}

void *d2i_KM_KEY_BLOB(void ** /*a*/, const unsigned char ** /*pp*/, long /*length*/) {
    return nullptr;
}

int i2d_KM_ROOT_OF_TRUST(void *val, unsigned char **out) {
    return ASN1_item_i2d(val, out, nullptr);
}

int OPENSSL_sk_num(const void * /*sk*/) {
    return 0;
}

void *OPENSSL_sk_value(const void * /*sk*/, int /*idx*/) {
    return nullptr;
}

} // extern "C"
