/*
 * runtime/cng_primitives.h
 * Internal Windows CNG (bcrypt.lib) cryptographic primitives shared by:
 *   - runtime/openssl_cng_compat.cpp (OpenSSL 1.1 C API stand-in)
 *   - runtime/qt_minimal_runtime.cpp (QCryptographicHash)
 *   - runtime/ext_symbols_runtime.cpp (qutils::AES / EncryptionUtils FUN_1405db* / FUN_1405e0*)
 */
#ifndef MOBILEDIT_QUNLOCKING_RUNTIME_CNG_PRIMITIVES_H
#define MOBILEDIT_QUNLOCKING_RUNTIME_CNG_PRIMITIVES_H

#include <stddef.h>
#include <stdint.h>

namespace qunlocking_cng {

enum HashAlg {
    kHashMd4    = 0,
    kHashMd5    = 1,
    kHashSha1   = 2,
    kHashSha224 = 3,
    kHashSha256 = 4,
    kHashSha384 = 5,
    kHashSha512 = 6,
};

size_t hashDigestSize(HashAlg alg) noexcept;

bool computeHash(HashAlg alg,
                 const void *data, size_t dataLen,
                 uint8_t *outDigest, size_t outCap) noexcept;

bool computeHmac(HashAlg alg,
                 const void *key, size_t keyLen,
                 const void *data, size_t dataLen,
                 uint8_t *outMac, size_t *inoutMacLen) noexcept;

bool computePbkdf2(HashAlg alg,
                   const void *pass, size_t passLen,
                   const void *salt, size_t saltLen,
                   uint64_t iterations,
                   uint8_t *outKey, size_t outKeyLen) noexcept;

bool computeScrypt(const void *pass, size_t passLen,
                   const void *salt, size_t saltLen,
                   uint64_t N, uint64_t r, uint64_t p,
                   uint8_t *outKey, size_t outKeyLen) noexcept;

/* Raw single-block / multi-block AES-ECB (no padding; len % 16 == 0) */
bool aesEcbCrypt(bool encrypt,
                 const uint8_t *key, size_t keyLen,
                 const uint8_t *in, size_t inLen,
                 uint8_t *out) noexcept;

/* AES-CBC with optional PKCS#7 padding; returns bytes written to `out` (0 on error) */
size_t aesCbcCrypt(bool encrypt, bool pkcs7Padding,
                   const uint8_t *key, size_t keyLen,
                   const uint8_t *iv16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept;

/* AES-CTR (big-endian 128-bit counter increment matching OpenSSL EVP_aes_*_ctr) */
size_t aesCtrCrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept;

/* AES-OFB (128-bit feedback matching OpenSSL EVP_aes_*_ofb) */
size_t aesOfbCrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept;

/* NIST SP 800-38E AES-128-XTS (keyLen==32) / AES-256-XTS (keyLen==64) */
size_t aesXtsCrypt(bool encrypt,
                   const uint8_t *key, size_t keyLen,
                   const uint8_t *tweak16,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out, size_t outCap) noexcept;

/* NIST SP 800-38A CS3 AES-CBC-CTS (matching qutils::AES FUN_1405db630 + encrypt counterpart) */
size_t aesCbcCtsCrypt(bool encrypt,
                      const uint8_t *key, size_t keyLen,
                      const uint8_t *iv16,
                      const uint8_t *in, size_t inLen,
                      uint8_t *out, size_t outCap) noexcept;

/* AES-GCM decrypt & verify tag (returns plaintext byte count, or 0 on auth/tag failure;
 * note: for 0-byte payload returns 0, check `outOk` when inLen == 0) */
bool aesGcmDecrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv, size_t ivLen,
                   const uint8_t *aad, size_t aadLen,
                   const uint8_t *tag, size_t tagLen,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out) noexcept;

bool aesGcmEncrypt(const uint8_t *key, size_t keyLen,
                   const uint8_t *iv, size_t ivLen,
                   const uint8_t *aad, size_t aadLen,
                   const uint8_t *in, size_t inLen,
                   uint8_t *out,
                   uint8_t *outTag, size_t tagLen) noexcept;

/* NIST SP 800-38B AES-CMAC (16-byte tag) */
bool aesCmac(const uint8_t *key, size_t keyLen,
             const uint8_t *msg, size_t msgLen,
             uint8_t outMac16[16]) noexcept;

} // namespace qunlocking_cng

#endif // MOBILEDIT_QUNLOCKING_RUNTIME_CNG_PRIMITIVES_H
