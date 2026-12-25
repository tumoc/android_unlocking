/*
 * mtk/MtkXflashProtocol.cpp
 * Strictly Read-Only MediaTek BROM handshake, DA container parser, XFlash DA
 * protocol session, and GPT partition table parser.
 */
#include "qunlocking/mtk/mtk_xflash.h"

#if defined(_WIN32)
#  include <windows.h>
#  include <bcrypt.h>
#  include <wincrypt.h>
#endif

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace qunlocking {
namespace mtk {

namespace {

uint16_t rdLe16(const uint8_t *p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

uint32_t rdLe32(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

uint64_t rdLe64(const uint8_t *p) {
    return static_cast<uint64_t>(rdLe32(p)) |
           (static_cast<uint64_t>(rdLe32(p + 4)) << 32);
}

uint16_t rdBe16(const uint8_t *p) {
    return (static_cast<uint16_t>(p[0]) << 8) | static_cast<uint16_t>(p[1]);
}

uint32_t rdBe32(const uint8_t *p) {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

void wrLe32(uint8_t *p, uint32_t v) {
    p[0] = static_cast<uint8_t>(v & 0xFFU);
    p[1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
    p[2] = static_cast<uint8_t>((v >> 16) & 0xFFU);
    p[3] = static_cast<uint8_t>((v >> 24) & 0xFFU);
}

void wrLe64(uint8_t *p, uint64_t v) {
    wrLe32(p, static_cast<uint32_t>(v & 0xFFFFFFFFULL));
    wrLe32(p + 4, static_cast<uint32_t>((v >> 32) & 0xFFFFFFFFULL));
}

void wrBe32(uint8_t *p, uint32_t v) {
    p[0] = static_cast<uint8_t>((v >> 24) & 0xFFU);
    p[1] = static_cast<uint8_t>((v >> 16) & 0xFFU);
    p[2] = static_cast<uint8_t>((v >> 8) & 0xFFU);
    p[3] = static_cast<uint8_t>(v & 0xFFU);
}

uint16_t computeXor16Checksum(const uint8_t *data, size_t len) {
    uint16_t cs = 0;
    size_t i = 0;
    for (; i + 1 < len; i += 2) {
        cs ^= rdLe16(data + i);
    }
    if (i < len) {
        cs ^= static_cast<uint16_t>(data[i]);
    }
    return cs;
}

void swap16Pairs(std::vector<uint8_t> &buf) {
    for (size_t i = 0; i + 1 < buf.size(); i += 2) {
        std::swap(buf[i], buf[i + 1]);
    }
}

} // namespace

/* ============================================================================
 * Windows CNG RSA SLA Signer (`--sla-key`)
 * ============================================================================ */
MtkSlaSignFn createRsaSlaSignerFromBcryptBlob(const uint8_t *blobData, size_t blobLen,
                                              std::string *outError) {
#if defined(_WIN32)
    if (!blobData || blobLen < sizeof(BCRYPT_RSAKEY_BLOB)) {
        if (outError) *outError = "Invalid BCRYPT_RSAKEY_BLOB buffer";
        return nullptr;
    }
    const auto *hdr = reinterpret_cast<const BCRYPT_RSAKEY_BLOB *>(blobData);
    if (hdr->Magic != BCRYPT_RSAPRIVATE_MAGIC && hdr->Magic != BCRYPT_RSAFULLPRIVATE_MAGIC) {
        if (outError) *outError = "RSA key blob must be BCRYPT_RSAPRIVATE_MAGIC or BCRYPT_RSAFULLPRIVATE_BLOB";
        return nullptr;
    }
    const wchar_t *blobType = (hdr->Magic == BCRYPT_RSAFULLPRIVATE_MAGIC)
                                  ? BCRYPT_RSAFULLPRIVATE_BLOB
                                  : BCRYPT_RSAPRIVATE_BLOB;

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_RSA_ALGORITHM, nullptr, 0) != 0) {
        if (outError) *outError = "BCryptOpenAlgorithmProvider(RSA) failed";
        return nullptr;
    }
    BCRYPT_KEY_HANDLE hTest = nullptr;
    const NTSTATUS st = BCryptImportKeyPair(
        hAlg, nullptr, blobType, &hTest,
        const_cast<PUCHAR>(blobData), static_cast<ULONG>(blobLen), 0);
    if (st != 0) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        if (outError) *outError = "BCryptImportKeyPair failed (status=" + std::to_string(st) + ")";
        return nullptr;
    }
    BCryptDestroyKey(hTest);
    BCryptCloseAlgorithmProvider(hAlg, 0);

    std::vector<uint8_t> blobCopy(blobData, blobData + blobLen);
    const std::wstring blobTypeStr(blobType);
    const size_t modBytes = (hdr->BitLength + 7U) / 8U;

    return [blobCopy, blobTypeStr, modBytes](const std::vector<uint8_t> &challenge,
                                             std::vector<uint8_t> &outResponse) -> bool {
        if (challenge.empty() || challenge.size() + 11 > modBytes) {
            return false;
        }
        std::vector<uint8_t> swapped = challenge;
        swap16Pairs(swapped);

        /* PKCS#1 v1.5 Type 1 block: 0x00 || 0x01 || 0xFF... || 0x00 || swapped */
        std::vector<uint8_t> em(modBytes, 0xFFU);
        em[0] = 0x00U;
        em[1] = 0x01U;
        const size_t psEnd = modBytes - swapped.size() - 1U;
        em[psEnd] = 0x00U;
        std::memcpy(em.data() + psEnd + 1U, swapped.data(), swapped.size());

        BCRYPT_ALG_HANDLE hAlgRun = nullptr;
        BCRYPT_KEY_HANDLE hKeyRun = nullptr;
        if (BCryptOpenAlgorithmProvider(&hAlgRun, BCRYPT_RSA_ALGORITHM, nullptr, 0) != 0) {
            return false;
        }
        if (BCryptImportKeyPair(hAlgRun, nullptr, blobTypeStr.c_str(), &hKeyRun,
                                const_cast<PUCHAR>(blobCopy.data()),
                                static_cast<ULONG>(blobCopy.size()), 0) != 0) {
            BCryptCloseAlgorithmProvider(hAlgRun, 0);
            return false;
        }

        outResponse.assign(modBytes, 0);
        ULONG cbResult = 0;
        const NTSTATUS decSt = BCryptDecrypt(
            hKeyRun,
            em.data(),
            static_cast<ULONG>(em.size()),
            nullptr,
            nullptr,
            0,
            outResponse.data(),
            static_cast<ULONG>(outResponse.size()),
            &cbResult,
            BCRYPT_PAD_NONE);

        BCryptDestroyKey(hKeyRun);
        BCryptCloseAlgorithmProvider(hAlgRun, 0);
        if (decSt != 0 || cbResult == 0) {
            outResponse.clear();
            return false;
        }
        outResponse.resize(cbResult);
        swap16Pairs(outResponse);
        return true;
    };
#else
    (void)blobData;
    (void)blobLen;
    if (outError) *outError = "Windows CNG RSA SLA signer is only supported on Windows";
    return nullptr;
#endif
}

MtkSlaSignFn createRsaSlaSignerFromFile(const std::string &keyPath, std::string *outError) {
#if defined(_WIN32)
    std::ifstream ifs(std::filesystem::u8path(keyPath), std::ios::binary);
    if (!ifs.is_open()) {
        if (outError) *outError = "Cannot open SLA key file: " + keyPath;
        return nullptr;
    }
    std::vector<uint8_t> raw((std::istreambuf_iterator<char>(ifs)),
                              std::istreambuf_iterator<char>());
    if (raw.empty()) {
        if (outError) *outError = "Empty SLA key file";
        return nullptr;
    }

    /* Raw BCRYPT_RSAKEY_BLOB binary directly */
    if (raw.size() >= sizeof(BCRYPT_RSAKEY_BLOB)) {
        const auto *bh = reinterpret_cast<const BCRYPT_RSAKEY_BLOB *>(raw.data());
        if (bh->Magic == BCRYPT_RSAPRIVATE_MAGIC || bh->Magic == BCRYPT_RSAFULLPRIVATE_MAGIC) {
            return createRsaSlaSignerFromBcryptBlob(raw.data(), raw.size(), outError);
        }
    }

    /* PEM -> DER conversion if ASCII header is present */
    std::vector<uint8_t> der = raw;
    const std::string textView(reinterpret_cast<const char *>(raw.data()), raw.size());
    if (textView.find("-----BEGIN") != std::string::npos) {
        DWORD derLen = 0;
        if (!CryptStringToBinaryA(textView.c_str(), static_cast<DWORD>(textView.size()),
                                  CRYPT_STRING_BASE64HEADER, nullptr, &derLen, nullptr, nullptr) ||
            derLen == 0) {
            if (outError) *outError = "Failed to decode PEM RSA key";
            return nullptr;
        }
        der.resize(derLen);
        if (!CryptStringToBinaryA(textView.c_str(), static_cast<DWORD>(textView.size()),
                                  CRYPT_STRING_BASE64HEADER, der.data(), &derLen, nullptr, nullptr)) {
            if (outError) *outError = "Failed to extract DER bytes from PEM";
            return nullptr;
        }
        der.resize(derLen);
    }

    /* Unwrap PKCS#8 PrivateKeyInfo if applicable */
    CRYPT_PRIVATE_KEY_INFO *pkcs8 = nullptr;
    DWORD pkcs8Len = 0;
    std::vector<uint8_t> rsaPkcs1Der = der;
    if (CryptDecodeObjectEx(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
                            PKCS_PRIVATE_KEY_INFO,
                            der.data(),
                            static_cast<DWORD>(der.size()),
                            CRYPT_DECODE_ALLOC_FLAG,
                            nullptr,
                            &pkcs8,
                            &pkcs8Len) && pkcs8) {
        if (pkcs8->PrivateKey.pbData && pkcs8->PrivateKey.cbData > 0) {
            rsaPkcs1Der.assign(pkcs8->PrivateKey.pbData,
                               pkcs8->PrivateKey.pbData + pkcs8->PrivateKey.cbData);
        }
        LocalFree(pkcs8);
    }

    void *cngBlob = nullptr;
    DWORD cngBlobLen = 0;
    if (!CryptDecodeObjectEx(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
                             CNG_RSA_PRIVATE_KEY_BLOB,
                             rsaPkcs1Der.data(),
                             static_cast<DWORD>(rsaPkcs1Der.size()),
                             CRYPT_DECODE_ALLOC_FLAG,
                             nullptr,
                             &cngBlob,
                             &cngBlobLen) || !cngBlob) {
        if (outError) *outError = "CryptDecodeObjectEx(CNG_RSA_PRIVATE_KEY_BLOB) failed";
        return nullptr;
    }

    MtkSlaSignFn fn = createRsaSlaSignerFromBcryptBlob(
        reinterpret_cast<const uint8_t *>(cngBlob), cngBlobLen, outError);
    LocalFree(cngBlob);
    return fn;
#else
    (void)keyPath;
    if (outError) *outError = "Windows CNG RSA SLA signer is only supported on Windows";
    return nullptr;
#endif
}

/* ============================================================================
 * Windows CNG DA-Level RSA-OAEP-SHA256 SLA Signer (`sla.py:generate_da_sla_signature`)
 * ============================================================================ */
MtkDaSlaSignFn createDaRsaOaepSignerFromBcryptBlob(const uint8_t *blobData, size_t blobLen,
                                                   std::string *outError,
                                                   std::vector<uint8_t> *outModulusBe) {
#if defined(_WIN32)
    if (!blobData || blobLen < sizeof(BCRYPT_RSAKEY_BLOB)) {
        if (outError) *outError = "Invalid BCRYPT_RSAKEY_BLOB buffer for DA SLA";
        return nullptr;
    }
    const auto *hdr = reinterpret_cast<const BCRYPT_RSAKEY_BLOB *>(blobData);
    const wchar_t *blobType = nullptr;
    if (hdr->Magic == BCRYPT_RSAFULLPRIVATE_MAGIC) {
        blobType = BCRYPT_RSAFULLPRIVATE_BLOB;
    } else if (hdr->Magic == BCRYPT_RSAPRIVATE_MAGIC) {
        blobType = BCRYPT_RSAPRIVATE_BLOB;
    } else if (hdr->Magic == BCRYPT_RSAPUBLIC_MAGIC) {
        blobType = BCRYPT_RSAPUBLIC_BLOB;
    } else {
        if (outError) *outError = "Unsupported RSA key blob magic for DA SLA";
        return nullptr;
    }

    const size_t modOff = sizeof(BCRYPT_RSAKEY_BLOB) + static_cast<size_t>(hdr->cbPublicExp);
    if (hdr->cbModulus == 0 || modOff + static_cast<size_t>(hdr->cbModulus) > blobLen) {
        if (outError) *outError = "Truncated RSA modulus in BCRYPT_RSAKEY_BLOB";
        return nullptr;
    }

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_RSA_ALGORITHM, nullptr, 0) != 0) {
        if (outError) *outError = "BCryptOpenAlgorithmProvider(RSA) failed";
        return nullptr;
    }
    BCRYPT_KEY_HANDLE hTest = nullptr;
    const NTSTATUS st = BCryptImportKeyPair(
        hAlg, nullptr, blobType, &hTest,
        const_cast<PUCHAR>(blobData), static_cast<ULONG>(blobLen), 0);
    if (st != 0) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        if (outError) *outError = "BCryptImportKeyPair failed for DA SLA (status=" + std::to_string(st) + ")";
        return nullptr;
    }
    BCryptDestroyKey(hTest);
    BCryptCloseAlgorithmProvider(hAlg, 0);

    if (outModulusBe) {
        outModulusBe->assign(blobData + modOff, blobData + modOff + hdr->cbModulus);
    }

    std::vector<uint8_t> blobCopy(blobData, blobData + blobLen);
    const std::wstring blobTypeStr(blobType);
    const size_t modBytes = (hdr->BitLength + 7U) / 8U;

    return [blobCopy, blobTypeStr, modBytes](const std::vector<uint8_t> &challenge,
                                             std::vector<uint8_t> &outSignature) -> bool {
        if (challenge.empty()) {
            return false;
        }
        BCRYPT_ALG_HANDLE hAlgRun = nullptr;
        BCRYPT_KEY_HANDLE hKeyRun = nullptr;
        if (BCryptOpenAlgorithmProvider(&hAlgRun, BCRYPT_RSA_ALGORITHM, nullptr, 0) != 0) {
            return false;
        }
        if (BCryptImportKeyPair(hAlgRun, nullptr, blobTypeStr.c_str(), &hKeyRun,
                                const_cast<PUCHAR>(blobCopy.data()),
                                static_cast<ULONG>(blobCopy.size()), 0) != 0) {
            BCryptCloseAlgorithmProvider(hAlgRun, 0);
            return false;
        }

        BCRYPT_OAEP_PADDING_INFO oaepInfo = {};
        oaepInfo.pszAlgId = BCRYPT_SHA256_ALGORITHM;
        oaepInfo.pbLabel = nullptr;
        oaepInfo.cbLabel = 0;

        outSignature.assign(modBytes, 0);
        ULONG cbResult = 0;
        const NTSTATUS encSt = BCryptEncrypt(
            hKeyRun,
            const_cast<PUCHAR>(challenge.data()),
            static_cast<ULONG>(challenge.size()),
            &oaepInfo,
            nullptr,
            0,
            outSignature.data(),
            static_cast<ULONG>(outSignature.size()),
            &cbResult,
            BCRYPT_PAD_OAEP);

        BCryptDestroyKey(hKeyRun);
        BCryptCloseAlgorithmProvider(hAlgRun, 0);
        if (encSt != 0 || cbResult == 0) {
            outSignature.clear();
            return false;
        }
        outSignature.resize(cbResult);
        return true;
    };
#else
    (void)blobData;
    (void)blobLen;
    (void)outModulusBe;
    if (outError) *outError = "Windows CNG DA RSA-OAEP signer is only supported on Windows";
    return nullptr;
#endif
}

MtkDaSlaSignFn createDaRsaOaepSignerFromFile(const std::string &keyPath,
                                             std::string *outError,
                                             std::vector<uint8_t> *outModulusBe) {
#if defined(_WIN32)
    std::ifstream ifs(std::filesystem::u8path(keyPath), std::ios::binary);
    if (!ifs.is_open()) {
        if (outError) *outError = "Cannot open DA SLA key file: " + keyPath;
        return nullptr;
    }
    std::vector<uint8_t> raw((std::istreambuf_iterator<char>(ifs)),
                              std::istreambuf_iterator<char>());
    if (raw.empty()) {
        if (outError) *outError = "Empty DA SLA key file";
        return nullptr;
    }

    if (raw.size() >= sizeof(BCRYPT_RSAKEY_BLOB)) {
        const auto *bh = reinterpret_cast<const BCRYPT_RSAKEY_BLOB *>(raw.data());
        if (bh->Magic == BCRYPT_RSAPRIVATE_MAGIC ||
            bh->Magic == BCRYPT_RSAFULLPRIVATE_MAGIC ||
            bh->Magic == BCRYPT_RSAPUBLIC_MAGIC) {
            return createDaRsaOaepSignerFromBcryptBlob(raw.data(), raw.size(), outError, outModulusBe);
        }
    }

    std::vector<uint8_t> der = raw;
    const std::string textView(reinterpret_cast<const char *>(raw.data()), raw.size());
    if (textView.find("-----BEGIN") != std::string::npos) {
        DWORD derLen = 0;
        if (!CryptStringToBinaryA(textView.c_str(), static_cast<DWORD>(textView.size()),
                                  CRYPT_STRING_BASE64HEADER, nullptr, &derLen, nullptr, nullptr) ||
            derLen == 0) {
            if (outError) *outError = "Failed to decode PEM DA RSA key";
            return nullptr;
        }
        der.resize(derLen);
        if (!CryptStringToBinaryA(textView.c_str(), static_cast<DWORD>(textView.size()),
                                  CRYPT_STRING_BASE64HEADER, der.data(), &derLen, nullptr, nullptr)) {
            if (outError) *outError = "Failed to extract DER bytes from DA PEM";
            return nullptr;
        }
        der.resize(derLen);
    }

    CRYPT_PRIVATE_KEY_INFO *pkcs8 = nullptr;
    DWORD pkcs8Len = 0;
    std::vector<uint8_t> rsaPkcs1Der = der;
    if (CryptDecodeObjectEx(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
                            PKCS_PRIVATE_KEY_INFO,
                            der.data(),
                            static_cast<DWORD>(der.size()),
                            CRYPT_DECODE_ALLOC_FLAG,
                            nullptr,
                            &pkcs8,
                            &pkcs8Len) && pkcs8) {
        if (pkcs8->PrivateKey.pbData && pkcs8->PrivateKey.cbData > 0) {
            rsaPkcs1Der.assign(pkcs8->PrivateKey.pbData,
                               pkcs8->PrivateKey.pbData + pkcs8->PrivateKey.cbData);
        }
        LocalFree(pkcs8);
    }

    void *cngBlob = nullptr;
    DWORD cngBlobLen = 0;
    if (!CryptDecodeObjectEx(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
                             CNG_RSA_PRIVATE_KEY_BLOB,
                             rsaPkcs1Der.data(),
                             static_cast<DWORD>(rsaPkcs1Der.size()),
                             CRYPT_DECODE_ALLOC_FLAG,
                             nullptr,
                             &cngBlob,
                             &cngBlobLen) || !cngBlob) {
        if (outError) *outError = "CryptDecodeObjectEx(CNG_RSA_PRIVATE_KEY_BLOB) failed for DA SLA key";
        return nullptr;
    }

    MtkDaSlaSignFn fn = createDaRsaOaepSignerFromBcryptBlob(
        reinterpret_cast<const uint8_t *>(cngBlob), cngBlobLen, outError, outModulusBe);
    LocalFree(cngBlob);
    return fn;
#else
    (void)keyPath;
    (void)outModulusBe;
    if (outError) *outError = "Windows CNG DA RSA-OAEP signer is only supported on Windows";
    return nullptr;
#endif
}

MtkDaSlaSignFn matchDaSlaSignerFromDir(const std::vector<uint8_t> &da2Bytes,
                                       const std::string &daKeysDir,
                                       std::string *outMatchedPath) {
    if (da2Bytes.empty() || daKeysDir.empty()) return nullptr;
    std::error_code ec;
    const std::filesystem::path dirPath = std::filesystem::u8path(daKeysDir);
    if (!std::filesystem::is_directory(dirPath, ec)) return nullptr;

    std::vector<std::filesystem::path> keyFiles;
    for (const auto &entry : std::filesystem::directory_iterator(dirPath, ec)) {
        if (!entry.is_regular_file(ec)) continue;
        std::string ext = entry.path().extension().u8string();
        std::transform(ext.begin(), ext.end(), ext.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (ext == ".pem" || ext == ".der") {
            keyFiles.push_back(entry.path());
        }
    }
    std::sort(keyFiles.begin(), keyFiles.end());

    for (const auto &kf : keyFiles) {
        std::vector<uint8_t> modulusBe;
        MtkDaSlaSignFn fn = createDaRsaOaepSignerFromFile(kf.u8string(), nullptr, &modulusBe);
        if (!fn || modulusBe.empty()) continue;
        auto it = std::search(da2Bytes.begin(), da2Bytes.end(), modulusBe.begin(), modulusBe.end());
        if (it != da2Bytes.end()) {
            if (outMatchedPath) *outMatchedPath = kf.u8string();
            return fn;
        }
    }
    return nullptr;
}

/* ============================================================================
 * CMtkBromSession
 * ============================================================================ */
bool CMtkBromSession::echoByte(uint8_t b) {
    if (!m_transport.write(&b, 1)) return false;
    uint8_t rx = 0;
    if (!m_transport.readExact(&rx, 1, 1000)) return false;
    return rx == b;
}

bool CMtkBromSession::echoBe32(uint32_t v) {
    uint8_t tx[4];
    wrBe32(tx, v);
    if (!m_transport.write(tx, 4)) return false;
    uint8_t rx[4] = {};
    if (!m_transport.readExact(rx, 4, 1000)) return false;
    return std::memcmp(tx, rx, 4) == 0;
}

bool CMtkBromSession::readBe16(uint16_t &out) {
    uint8_t rx[2] = {};
    if (!m_transport.readExact(rx, 2, 1000)) return false;
    out = rdBe16(rx);
    return true;
}

bool CMtkBromSession::readBe32(uint32_t &out) {
    uint8_t rx[4] = {};
    if (!m_transport.readExact(rx, 4, 1000)) return false;
    out = rdBe32(rx);
    return true;
}

bool CMtkBromSession::handshake(int maxAttempts) {
    static const uint8_t kSyncTx[4] = { 0xA0U, 0x0AU, 0x50U, 0x05U };
    static const uint8_t kSyncRx[4] = { 0x5FU, 0xF5U, 0xAFU, 0xFAU };

    for (int attempt = 0; attempt < maxAttempts; ++attempt) {
        int matched = 0;
        for (int i = 0; i < 4; ++i) {
            if (!m_transport.write(&kSyncTx[i], 1)) {
                matched = 0;
                break;
            }
            uint8_t rx = 0;
            if (!m_transport.readExact(&rx, 1, 250) || rx != kSyncRx[i]) {
                matched = 0;
                break;
            }
            ++matched;
        }
        if (matched == 4) {
            return true;
        }
    }
    m_lastError = "BROM 4-byte sync handshake failed";
    return false;
}

bool CMtkBromSession::getHwCode(uint16_t &outHwCode, uint16_t &outHwVer) {
    if (!echoByte(0xFDU)) {
        m_lastError = "GET_HW_CODE (0xFD) echo failed";
        return false;
    }
    uint32_t val = 0;
    if (!readBe32(val)) {
        m_lastError = "GET_HW_CODE response read failed";
        return false;
    }
    outHwCode = static_cast<uint16_t>((val >> 16) & 0xFFFFU);
    outHwVer = static_cast<uint16_t>(val & 0xFFFFU);
    return true;
}

bool CMtkBromSession::getHwSwVer(uint16_t &outHwSubCode, uint16_t &outHwVer, uint16_t &outSwVer) {
    if (!echoByte(0xFCU)) {
        m_lastError = "GET_HW_SW_VER (0xFC) echo failed";
        return false;
    }
    uint8_t buf[8] = {};
    if (!m_transport.readExact(buf, 8, 1000)) {
        m_lastError = "GET_HW_SW_VER read failed";
        return false;
    }
    outHwSubCode = rdBe16(buf + 0);
    outHwVer = rdBe16(buf + 2);
    outSwVer = rdBe16(buf + 4);
    const uint16_t status = rdBe16(buf + 6);
    if (status > 0xFFU) {
        m_lastError = "GET_HW_SW_VER non-zero status";
        return false;
    }
    return true;
}

bool CMtkBromSession::getTargetConfig(SMtkBromTargetConfig &outCfg) {
    if (!echoByte(0xD8U)) {
        m_lastError = "GET_TARGET_CONFIG (0xD8) echo failed";
        return false;
    }
    uint8_t buf[6] = {};
    if (!m_transport.readExact(buf, 6, 1000)) {
        m_lastError = "GET_TARGET_CONFIG read failed";
        return false;
    }
    const uint32_t flags = rdBe32(buf + 0);
    const uint16_t status = rdBe16(buf + 4);
    if (status > 0xFFU) {
        m_lastError = "GET_TARGET_CONFIG status error";
        return false;
    }
    outCfg.rawFlags = flags;
    outCfg.sbc = (flags & 0x01U) != 0;
    outCfg.sla = (flags & 0x02U) != 0;
    outCfg.daa = (flags & 0x04U) != 0;
    outCfg.epp = (flags & 0x10U) != 0;
    outCfg.cert = (flags & 0x20U) != 0;
    outCfg.memread = (flags & 0x40U) != 0;
    outCfg.memwrite = (flags & 0x80U) != 0;
    outCfg.cmdC8 = (flags & 0x100U) != 0;
    return true;
}

bool CMtkBromSession::getMeid(std::vector<uint8_t> &outMeid, bool *outIsBrom) {
    uint8_t blCmd = 0xFEU;
    if (!m_transport.write(&blCmd, 1)) return false;
    uint8_t blResp = 0;
    if (!m_transport.readExact(&blResp, 1, 1000)) return false;
    const bool isBrom = (blResp == 0xFEU);
    if (outIsBrom) *outIsBrom = isBrom;
    if (!isBrom && blResp <= 2U) {
        return false;
    }

    if (!echoByte(0xE1U)) {
        m_lastError = "GET_ME_ID (0xE1) echo failed";
        return false;
    }
    uint32_t len = 0;
    if (!readBe32(len) || len == 0 || len > 128U) {
        m_lastError = "GET_ME_ID invalid length";
        return false;
    }
    outMeid.resize(len);
    if (!m_transport.readExact(outMeid.data(), len, 1000)) {
        outMeid.clear();
        return false;
    }
    uint8_t stBuf[2] = {};
    if (!m_transport.readExact(stBuf, 2, 1000)) return false;
    const uint16_t status = rdLe16(stBuf);
    if (status != 0) {
        m_lastError = "GET_ME_ID non-zero status";
        return false;
    }
    return true;
}

bool CMtkBromSession::getSocId(std::vector<uint8_t> &outSocId) {
    outSocId.clear();
    uint8_t blCmd = 0xFEU;
    if (!m_transport.write(&blCmd, 1)) return false;
    uint8_t blResp = 0;
    if (!m_transport.readExact(&blResp, 1, 1000)) return false;
    if (blResp != 0xFEU && blResp <= 2U) {
        return false;
    }
    if (!echoByte(0xE7U)) {
        m_lastError = "GET_SOC_ID (0xE7) echo failed";
        return false;
    }
    uint32_t len = 0;
    if (!readBe32(len) || len == 0 || len > 128U) {
        m_lastError = "GET_SOC_ID invalid length";
        return false;
    }
    outSocId.resize(len);
    if (!m_transport.readExact(outSocId.data(), len, 1000)) {
        outSocId.clear();
        return false;
    }
    uint8_t stBuf[2] = {};
    if (!m_transport.readExact(stBuf, 2, 1000)) return false;
    if (rdLe16(stBuf) != 0) {
        outSocId.clear();
        m_lastError = "GET_SOC_ID non-zero status";
        return false;
    }
    return true;
}

bool CMtkBromSession::write32(uint32_t addr, uint32_t value) {
    if (!echoByte(0xD4U) || !echoBe32(addr) || !echoBe32(1U)) {
        m_lastError = "BROM WRITE32 (0xD4) header echo failed";
        return false;
    }
    uint16_t st1 = 0;
    if (!readBe16(st1) || st1 > 3U) {
        m_lastError = "BROM WRITE32 rejected (status=" + std::to_string(st1) + ")";
        return false;
    }
    if (!echoBe32(value)) {
        m_lastError = "BROM WRITE32 value echo failed";
        return false;
    }
    uint16_t st2 = 0;
    if (!readBe16(st2) || st2 > 0xFFU) {
        m_lastError = "BROM WRITE32 commit status error (" + std::to_string(st2) + ")";
        return false;
    }
    return true;
}

bool CMtkBromSession::disableWatchdog(uint16_t hwCode, uint32_t watchdogAddr, uint32_t value) {
    /* Standard AP RGU watchdog disable (matches mtk_preloader.py:setreg_disablewatchdogtimer) */
    uint32_t addr = watchdogAddr;
    uint32_t val = value;
    if (hwCode == 0x6580U || hwCode == 0x6572U || hwCode == 0x6582U) {
        addr = 0x10007000U;
        val = 0x22000000U;
    }
    return write32(addr, val);
}

bool CMtkBromSession::probeDeviceInfo(SMtkBromDeviceInfo &outInfo) {
    if (!getHwCode(outInfo.hwCode, outInfo.hwVersion)) {
        return false;
    }
    getTargetConfig(outInfo.targetConfig);
    uint16_t sub = 0, hv = 0, sv = 0;
    if (getHwSwVer(sub, hv, sv)) {
        outInfo.hwSubCode = sub;
        outInfo.hwVersion = hv;
        outInfo.swVersion = sv;
    }
    getMeid(outInfo.meid, &outInfo.isBrom);
    return true;
}

bool CMtkBromSession::sendAuth(const std::vector<uint8_t> &authData) {
    if (authData.empty()) return false;
    std::vector<uint8_t> payload = authData;
    if ((payload.size() & 1U) != 0) payload.push_back(0);

    if (!echoByte(0xE2U) || !echoBe32(static_cast<uint32_t>(payload.size()))) {
        m_lastError = "SEND_AUTH (0xE2) header echo failed";
        return false;
    }
    uint16_t st = 0;
    if (!readBe16(st)) {
        m_lastError = "SEND_AUTH status read failed";
        return false;
    }
    if (st == 0x1D0CU) {
        return true; /* No auth needed */
    }
    if (st > 0xFFU) {
        m_lastError = "SEND_AUTH rejected by target (status=" + std::to_string(st) + ")";
        return false;
    }

    const size_t maxChunk = (std::max)(static_cast<size_t>(512),
                                       static_cast<size_t>(m_transport.maxWritePacketSize()));
    size_t pos = 0;
    while (pos < payload.size()) {
        const size_t step = (std::min)(maxChunk, payload.size() - pos);
        if (!m_transport.write(payload.data() + pos, step)) {
            m_lastError = "SEND_AUTH payload transfer failed";
            return false;
        }
        pos += step;
    }

    uint16_t devCs = 0, devStatus = 0;
    if (!readBe16(devCs) || !readBe16(devStatus)) {
        m_lastError = "SEND_AUTH completion checksum/status read failed";
        return false;
    }
    if (devStatus > 0xFFU) {
        m_lastError = "SEND_AUTH verification failed (status=" + std::to_string(devStatus) + ")";
        return false;
    }
    (void)devCs;
    return true;
}

bool CMtkBromSession::sendRootCert(const std::vector<uint8_t> &certData) {
    if (certData.empty()) return false;
    std::vector<uint8_t> payload = certData;
    if ((payload.size() & 1U) != 0) payload.push_back(0);

    if (!echoByte(0xE0U) || !echoBe32(static_cast<uint32_t>(payload.size()))) {
        m_lastError = "SEND_CERT (0xE0) header echo failed";
        return false;
    }
    uint16_t st = 0;
    if (!readBe16(st) || st > 0xFFU) {
        m_lastError = "SEND_CERT rejected by target (status=" + std::to_string(st) + ")";
        return false;
    }

    const size_t maxChunk = (std::max)(static_cast<size_t>(512),
                                       static_cast<size_t>(m_transport.maxWritePacketSize()));
    size_t pos = 0;
    while (pos < payload.size()) {
        const size_t step = (std::min)(maxChunk, payload.size() - pos);
        if (!m_transport.write(payload.data() + pos, step)) {
            m_lastError = "SEND_CERT payload transfer failed";
            return false;
        }
        pos += step;
    }

    uint16_t devCs = 0, devStatus = 0;
    if (!readBe16(devCs) || !readBe16(devStatus) || devStatus > 0xFFU) {
        m_lastError = "SEND_CERT verification failed";
        return false;
    }
    (void)devCs;
    return true;
}

bool CMtkBromSession::handleSlaChallenge(const MtkSlaSignFn &signer) {
    if (!signer) {
        m_lastError = "SLA challenge required (0x1D0D) but no authorized SLA signer configured";
        return false;
    }
    const uint8_t cmd = 0xE3U;
    if (!m_transport.write(&cmd, 1)) {
        m_lastError = "SLA (0xE3) USB write failed";
        return false;
    }
    uint8_t rx = 0;
    if (!m_transport.readExact(&rx, 1, 1000)) {
        m_lastError = "SLA (0xE3) echo timeout (target closed or ignored 0xE3 — likely Preloader mode or DAA/AUTH required first)";
        return false;
    }
    if (rx != cmd) {
        char buf[128];
        std::snprintf(buf, sizeof(buf),
                      "SLA (0xE3) echo mismatch: expected 0xE3, got 0x%02X",
                      static_cast<unsigned>(rx));
        m_lastError = buf;
        return false;
    }
    uint16_t st = 0;
    if (!readBe16(st)) {
        m_lastError = "SLA status read failed";
        return false;
    }
    if (st == 0x7017U) {
        return true; /* SLA already satisfied */
    }
    if (st > 0xFFU) {
        m_lastError = "SLA command rejected (status=" + std::to_string(st) + ")";
        return false;
    }

    uint32_t challengeLen = 0;
    if (!readBe32(challengeLen) || challengeLen == 0 || challengeLen > 4096U) {
        m_lastError = "SLA invalid challenge length";
        return false;
    }
    std::vector<uint8_t> challenge(challengeLen);
    if (!m_transport.readExact(challenge.data(), challengeLen, 2000)) {
        m_lastError = "SLA challenge read failed";
        return false;
    }

    std::vector<uint8_t> response;
    if (!signer(challenge, response) || response.empty()) {
        m_lastError = "SLA signer failed to produce response";
        return false;
    }

    uint8_t lenLe[4];
    wrLe32(lenLe, static_cast<uint32_t>(response.size()));
    if (!m_transport.write(lenLe, sizeof(lenLe))) return false;

    uint32_t echoedLen = 0;
    if (!readBe32(echoedLen)) return false;
    const uint32_t respLen = static_cast<uint32_t>(response.size());
    const uint32_t respLenSwapped =
        ((respLen & 0xFFU) << 24) | ((respLen & 0xFF00U) << 8) |
        ((respLen & 0xFF0000U) >> 8) | ((respLen >> 24) & 0xFFU);
    if (echoedLen != respLen && echoedLen != respLenSwapped) {
        m_lastError = "SLA response length echo mismatch";
        return false;
    }

    uint16_t lenSt = 0;
    if (!readBe16(lenSt) || lenSt > 0xFFU) {
        m_lastError = "SLA response length rejected";
        return false;
    }
    if (!m_transport.write(response.data(), response.size())) {
        m_lastError = "SLA response transfer failed";
        return false;
    }

    uint32_t finalSt = 0;
    if (!readBe32(finalSt) || finalSt > 0xFFU) {
        m_lastError = "SLA challenge verification failed (status=" + std::to_string(finalSt) + ")";
        return false;
    }
    return true;
}

bool CMtkBromSession::sendDa(uint32_t address, uint32_t size, uint32_t sigLen,
                             const std::vector<uint8_t> &daData,
                             const MtkSlaSignFn &slaSigner) {
    if (daData.empty()) return false;
    std::vector<uint8_t> payload = daData;
    if ((payload.size() & 1U) != 0) {
        payload.push_back(0);
    }
    const uint16_t expectedCs = computeXor16Checksum(payload.data(), payload.size());

    if (!echoByte(0xD7U) ||
        !echoBe32(address) ||
        !echoBe32(static_cast<uint32_t>(payload.size())) ||
        !echoBe32(sigLen)) {
        m_lastError = "SEND_DA header echo failed";
        return false;
    }
    uint16_t st = 0;
    if (!readBe16(st)) {
        m_lastError = "SEND_DA status read failed";
        return false;
    }
    if (st == 0x1D0DU) {
        if (!slaSigner) {
            m_lastError = "SEND_DA rejected by target (status=7437 / 0x1D0D: OEM DAA/SLA auth required; provide --auth/--cert/--sla-key)";
            return false;
        }
        if (!handleSlaChallenge(slaSigner)) {
            return false;
        }
        st = 0;
    }
    if (st > 0xFFU) {
        m_lastError = "SEND_DA rejected by target (status=" + std::to_string(st) + ")";
        return false;
    }

    const size_t maxChunk = (std::max)(static_cast<size_t>(512),
                                       static_cast<size_t>(m_transport.maxWritePacketSize()));
    size_t pos = 0;
    while (pos < payload.size()) {
        const size_t step = (std::min)(maxChunk, payload.size() - pos);
        if (!m_transport.write(payload.data() + pos, step)) {
            m_lastError = "SEND_DA payload transfer failed";
            return false;
        }
        pos += step;
    }

    uint16_t devCs = 0;
    uint16_t devStatus = 0;
    if (!readBe16(devCs) || !readBe16(devStatus)) {
        m_lastError = "SEND_DA completion checksum/status read failed";
        return false;
    }
    if (devStatus > 0xFFU) {
        m_lastError = "SEND_DA final status error";
        return false;
    }
    (void)expectedCs;
    (void)devCs;
    (void)size;
    return true;
}

bool CMtkBromSession::jumpDa(uint32_t address) {
    if (!echoByte(0xD5U)) {
        m_lastError = "JUMP_DA (0xD5) echo failed";
        return false;
    }
    if (!echoBe32(address)) {
        m_lastError = "JUMP_DA address echo failed";
        return false;
    }
    uint16_t st = 0;
    if (!readBe16(st) || st != 0) {
        m_lastError = "JUMP_DA non-zero status";
        return false;
    }
    return true;
}

/* ============================================================================
 * CMtkDaContainer
 * ============================================================================ */
bool CMtkDaContainer::loadFromFile(const std::string &path) {
    std::ifstream ifs(std::filesystem::u8path(path), std::ios::binary);
    if (!ifs.is_open()) {
        m_lastError = "Failed to open DA container: " + path;
        return false;
    }
    std::vector<uint8_t> buf((std::istreambuf_iterator<char>(ifs)),
                              std::istreambuf_iterator<char>());
    return loadFromMemory(buf.data(), buf.size(), path);
}

bool CMtkDaContainer::loadFromMemory(const uint8_t *data, size_t size, const std::string &sourceName) {
    m_entries.clear();
    m_fileBytes.clear();
    m_sourcePath = sourceName;
    if (!data || size < 0x6C + 0xD8) {
        m_lastError = "DA container too small";
        return false;
    }

    m_fileBytes.assign(data, data + size);
    const std::string hdrStr(reinterpret_cast<const char *>(data), 0x68);
    const bool isV6 = (hdrStr.find("MTK_DA_v6") != std::string::npos);
    const uint32_t countDa = rdLe32(data + 0x68);
    if (countDa == 0 || countDa > 4096U) {
        m_lastError = "Invalid DA entry count in container header";
        return false;
    }

    bool oldLdr = false;
    size_t stride = 0xDC;
    if (0x6C + 0xD8 + 2 <= size && data[0x6C + 0xD8] == 0xDA && data[0x6C + 0xD8 + 1] == 0xDA) {
        stride = 0xD8;
        oldLdr = true;
    }

    for (uint32_t i = 0; i < countDa; ++i) {
        const size_t off = 0x6C + static_cast<size_t>(i) * stride;
        if (off + stride > size) break;

        const uint8_t *p = data + off;
        size_t cur = 0;
        SMtkDaEntry entry;
        entry.loaderPath = sourceName;
        entry.isV6 = isV6;
        entry.isOldLoader = oldLdr;
        entry.magic = rdLe16(p + cur); cur += 2;
        entry.hwCode = rdLe16(p + cur); cur += 2;
        entry.hwSubCode = rdLe16(p + cur); cur += 2;
        entry.hwVersion = rdLe16(p + cur); cur += 2;
        if (!oldLdr) {
            entry.swVersion = rdLe16(p + cur); cur += 2;
            cur += 2; /* reserved1 */
        }
        entry.pageSize = rdLe16(p + cur); cur += 2;
        cur += 2; /* reserved3 */
        entry.entryRegionIndex = rdLe16(p + cur); cur += 2;
        const uint16_t regionCount = rdLe16(p + cur); cur += 2;

        for (uint16_t r = 0; r < regionCount && cur + 20 <= stride; ++r) {
            SMtkDaRegion reg;
            reg.fileOffset = rdLe32(p + cur + 0);
            reg.length = rdLe32(p + cur + 4);
            reg.loadAddr = rdLe32(p + cur + 8);
            reg.startOffset = rdLe32(p + cur + 12);
            reg.sigLen = rdLe32(p + cur + 16);
            cur += 20;
            entry.regions.push_back(reg);
        }

        if (entry.hwCode != 0) {
            m_entries.push_back(std::move(entry));
        }
    }
    return !m_entries.empty();
}

uint16_t mapHwCodeToDaCode(uint16_t hwCode) {
    static const struct { uint16_t hw; uint16_t da; } kMap[] = {
        { 0x0633U, 0x6570U },
        { 0x0321U, 0x6735U },
        { 0x0335U, 0x6735U },
        { 0x0337U, 0x6735U },
        { 0x0699U, 0x6739U },
        { 0x0601U, 0x6755U },
        { 0x0326U, 0x6755U },
        { 0x0551U, 0x6757U },
        { 0x0688U, 0x6758U },
        { 0x0507U, 0x6758U },
        { 0x0717U, 0x6761U },
        { 0x0690U, 0x6763U },
        { 0x0766U, 0x6765U },
        { 0x0707U, 0x6768U },
        { 0x0788U, 0x6771U },
        { 0x0725U, 0x6779U },
        { 0x1066U, 0x6781U },
        { 0x0813U, 0x6785U },
        { 0x0279U, 0x6797U },
        { 0x0562U, 0x6799U },
        { 0x0989U, 0x6833U },
        { 0x0996U, 0x6853U },
        { 0x0886U, 0x6873U },
        { 0x0959U, 0x6877U },
        { 0x0816U, 0x6885U },
        { 0x0950U, 0x6893U },
        { 0x8172U, 0x8173U },
        { 0x8176U, 0x8173U },
        { 0x0930U, 0x8195U },
        { 0x0908U, 0x8696U }
    };
    for (const auto &m : kMap) {
        if (m.hw == hwCode) return m.da;
    }
    return hwCode;
}

const SMtkDaEntry *CMtkDaContainer::findMatchingDa(uint16_t hwCode, uint16_t hwVer, uint16_t swVer) const {
    const uint16_t daCode = mapHwCodeToDaCode(hwCode);
    const uint16_t targets[2] = { hwCode, daCode };
    const int targetCount = (daCode != hwCode) ? 2 : 1;

    for (int t = 0; t < targetCount; ++t) {
        const uint16_t code = targets[t];
        for (const auto &e : m_entries) {
            if (e.hwCode != code) continue;
            if (hwVer != 0 && e.hwVersion > hwVer) continue;
            if (swVer != 0 && e.swVersion > swVer) continue;
            return &e;
        }
        for (const auto &e : m_entries) {
            if (e.hwCode == code) return &e;
        }
    }
    return nullptr;
}

bool CMtkDaContainer::extractRegion(const SMtkDaRegion &region, std::vector<uint8_t> &outBytes) const {
    if (static_cast<uint64_t>(region.fileOffset) + static_cast<uint64_t>(region.length) > m_fileBytes.size()) {
        return false;
    }
    outBytes.assign(m_fileBytes.begin() + region.fileOffset,
                    m_fileBytes.begin() + region.fileOffset + region.length);
    return true;
}

bool extractEmiFromPreloader(const uint8_t *data, size_t size,
                             int &outVersion, std::vector<uint8_t> &outEmi,
                             bool wholeBufferWhenTagAtStart) {
    outVersion = 0;
    outEmi.clear();
    if (!data || size < 0x40) return false;

    std::vector<uint8_t> buf(data, data + size);

    /* Strip GFH container header `MMM\x01\x38\x00\x00\x00` if present */
    static const uint8_t kGfhMagic[8] = { 0x4DU, 0x4DU, 0x4DU, 0x01U, 0x38U, 0x00U, 0x00U, 0x00U };
    auto itGfh = std::search(buf.begin(), buf.end(), std::begin(kGfhMagic), std::end(kGfhMagic));
    if (itGfh != buf.end()) {
        const size_t gfhPos = static_cast<size_t>(std::distance(buf.begin(), itGfh));
        if (gfhPos + 0x30 <= buf.size()) {
            const uint32_t mlen = rdLe32(buf.data() + gfhPos + 0x20);
            const uint32_t siglen = rdLe32(buf.data() + gfhPos + 0x2C);
            if (mlen > siglen && gfhPos + (mlen - siglen) <= buf.size()) {
                size_t endPos = gfhPos + (mlen - siglen);
                if (endPos >= gfhPos + 4) {
                    uint32_t dramSize = rdLe32(buf.data() + endPos - 4);
                    if (dramSize == 0 && endPos >= gfhPos + 0x804) {
                        endPos -= 0x800;
                        dramSize = rdLe32(buf.data() + endPos - 4);
                    }
                    if (dramSize > 0 && dramSize + 4 <= endPos - gfhPos) {
                        const size_t emiStart = endPos - dramSize - 4;
                        buf.assign(buf.begin() + static_cast<std::ptrdiff_t>(emiStart),
                                   buf.begin() + static_cast<std::ptrdiff_t>(endPos - 4));
                    }
                }
            }
        }
    }

    static const char kBldrTag[] = "MTK_BLOADER_INFO_v";
    const size_t tagLen = sizeof(kBldrTag) - 1;
    auto itTag = std::search(buf.begin(), buf.end(), kBldrTag, kBldrTag + tagLen);
    if (itTag == buf.end()) {
        return false;
    }
    const size_t tagPos = static_cast<size_t>(std::distance(buf.begin(), itTag));
    if (tagPos + tagLen + 2 <= buf.size()) {
        char verBuf[3] = {
            static_cast<char>(buf[tagPos + tagLen]),
            static_cast<char>(buf[tagPos + tagLen + 1]),
            '\0'
        };
        outVersion = std::atoi(verBuf);
    }

    if (tagPos == 0 && wholeBufferWhenTagAtStart) {
        /* daconfig.py:137 — XFLASH damode returns the whole (GFH-stripped)
         * buffer when the tag sits at offset 0. Other damodes fall through
         * to the MTK_BIN search below. */
        outEmi = buf;
        return !outEmi.empty();
    }

    static const char kMtkBin[] = "MTK_BIN";
    auto itBin = std::search(buf.begin(), buf.end(), kMtkBin, kMtkBin + 7);
    if (itBin != buf.end()) {
        const size_t binPos = static_cast<size_t>(std::distance(buf.begin(), itBin));
        if (binPos + 0x0C < buf.size()) {
            outEmi.assign(buf.begin() + static_cast<std::ptrdiff_t>(binPos + 0x0C), buf.end());
            return !outEmi.empty();
        }
    }
    return false;
}

/* ============================================================================
 * CMtkXflashSession (Strictly Read-Only)
 * ============================================================================ */
bool CMtkXflashSession::xsend(const uint8_t *data, size_t len, uint32_t dataType) {
    uint8_t hdr[12];
    wrLe32(hdr + 0, kMagic);
    wrLe32(hdr + 4, dataType);
    wrLe32(hdr + 8, static_cast<uint32_t>(len));
    if (!m_transport.write(hdr, sizeof(hdr))) {
        return false;
    }
    if (len > 0 && data) {
        return m_transport.write(data, len);
    }
    return true;
}

bool CMtkXflashSession::xsendU32(uint32_t value, uint32_t dataType) {
    uint8_t buf[4];
    wrLe32(buf, value);
    return xsend(buf, sizeof(buf), dataType);
}

bool CMtkXflashSession::xread(std::vector<uint8_t> &outData, uint32_t timeoutMs) {
    outData.clear();
    uint8_t hdr[12] = {};
    if (!m_transport.readExact(hdr, sizeof(hdr), timeoutMs)) {
        m_lastError = "xread header short read";
        return false;
    }
    const uint32_t magic = rdLe32(hdr + 0);
    const uint32_t len = rdLe32(hdr + 8);
    if (magic != kMagic) {
        m_lastError = "xread wrong magic";
        return false;
    }
    if (len > 64U * 1024U * 1024U) {
        m_lastError = "xread oversized packet";
        return false;
    }
    outData.resize(len);
    if (len > 0 && !m_transport.readExact(outData.data(), len, timeoutMs)) {
        outData.clear();
        m_lastError = "xread payload short read";
        return false;
    }
    return true;
}

uint32_t CMtkXflashSession::status(uint32_t timeoutMs) {
    uint8_t hdr[12] = {};
    if (!m_transport.readExact(hdr, sizeof(hdr), timeoutMs)) {
        /* Guard against stalled USB link: return sentinel error instead of throwing */
        m_lastError = "Status short read (USB link stalled)";
        return 0xFFFFFFFFU;
    }
    const uint32_t magic = rdLe32(hdr + 0);
    const uint32_t len = rdLe32(hdr + 8);
    if (magic != kMagic) {
        m_lastError = "Status error: wrong magic";
        return 0xFFFFFFFFU;
    }
    if (len == 0 || len > 1024U) {
        m_lastError = "Status error: invalid length";
        return 0xFFFFFFFFU;
    }
    std::vector<uint8_t> body(len);
    if (!m_transport.readExact(body.data(), len, timeoutMs)) {
        m_lastError = "Status payload short read";
        return 0xFFFFFFFFU;
    }
    if (len == 2) {
        return static_cast<uint32_t>(rdLe16(body.data()));
    }
    const uint32_t val = rdLe32(body.data());
    if (len == 4 && val == kMagic) {
        return 0;
    }
    return val;
}

bool CMtkXflashSession::ack(bool readStatus) {
    uint8_t hdr[12];
    wrLe32(hdr + 0, kMagic);
    wrLe32(hdr + 4, kDataTypeFlow);
    wrLe32(hdr + 8, 4U);
    uint8_t zero[4] = { 0, 0, 0, 0 };
    if (!m_transport.write(hdr, sizeof(hdr)) || !m_transport.write(zero, sizeof(zero))) {
        return false;
    }
    if (readStatus) {
        return status() == 0;
    }
    return true;
}

bool CMtkXflashSession::sendParam(const std::vector<uint8_t> &param) {
    return sendParams({ param });
}

bool CMtkXflashSession::sendParams(const std::vector<std::vector<uint8_t>> &params) {
    for (const auto &param : params) {
        uint8_t hdr[12];
        wrLe32(hdr + 0, kMagic);
        wrLe32(hdr + 4, kDataTypeFlow);
        wrLe32(hdr + 8, static_cast<uint32_t>(param.size()));
        if (!m_transport.write(hdr, sizeof(hdr))) return false;
        size_t pos = 0;
        while (pos < param.size()) {
            const size_t step = (std::min)(static_cast<size_t>(0x200U), param.size() - pos);
            if (!m_transport.write(param.data() + pos, step)) return false;
            pos += step;
        }
    }
    return status() == 0;
}

bool CMtkXflashSession::sendDevCtrl(uint32_t ctrlCmd, std::vector<uint8_t> *outResp,
                                    const std::vector<uint8_t> *param) {
    if (!xsendU32(kCmdDeviceCtrl) || status() != 0) {
        return false;
    }
    if (!xsendU32(ctrlCmd) || status() != 0) {
        return false;
    }
    if (param != nullptr) {
        return sendParam(*param);
    }
    std::vector<uint8_t> resp;
    if (!xread(resp)) return false;
    if (status() != 0) return false;
    if (outResp) *outResp = std::move(resp);
    return true;
}

bool CMtkXflashSession::syncAndSetupStage1() {
    uint8_t c0 = 0;
    if (!m_transport.readExact(&c0, 1, 2000) || c0 != 0xC0U) {
        m_lastError = "DA Stage 1 sync byte 0xC0 not received";
        return false;
    }
    if (!xsendU32(kSyncSignal)) return false;

    /* SETUP_ENVIRONMENT */
    if (!xsendU32(kCmdSetupEnv)) return false;
    std::vector<uint8_t> envParam(20, 0);
    wrLe32(envParam.data() + 0, 4U); /* log level */
    wrLe32(envParam.data() + 4, 1U); /* UART */
    wrLe32(envParam.data() + 8, 1U); /* OS_LINUX */
    if (!sendParam(envParam)) return false;

    /* SETUP_HW_INIT_PARAMS */
    if (!xsendU32(kCmdSetupHwInit)) return false;
    std::vector<uint8_t> hwParam(4, 0);
    if (!sendParam(hwParam)) return false;

    std::vector<uint8_t> syncResp;
    if (!xread(syncResp) || syncResp.size() < 4 || rdLe32(syncResp.data()) != kSyncSignal) {
        m_lastError = "DA Stage 1 SYNC_SIGNAL verification failed";
        return false;
    }
    return true;
}

bool CMtkXflashSession::setResetKey(uint32_t key) {
    std::vector<uint8_t> p(4, 0);
    wrLe32(p.data(), key);
    return sendDevCtrl(kDevSetResetKey, nullptr, &p);
}

bool CMtkXflashSession::setBatteryOpt(uint32_t opt) {
    std::vector<uint8_t> p(4, 0);
    wrLe32(p.data(), opt);
    return sendDevCtrl(kDevSetBatteryOpt, nullptr, &p);
}

bool CMtkXflashSession::setChecksumLevel(uint32_t level) {
    std::vector<uint8_t> p(4, 0);
    wrLe32(p.data(), level);
    return sendDevCtrl(kDevSetChecksumLevel, nullptr, &p);
}

std::string CMtkXflashSession::getConnectionAgent() {
    std::vector<uint8_t> resp;
    if (!sendDevCtrl(kDevGetConnAgent, &resp) || resp.empty()) {
        return std::string();
    }
    std::string agent(reinterpret_cast<const char *>(resp.data()), resp.size());
    while (!agent.empty() && agent.back() == '\0') {
        agent.pop_back();
    }
    return agent;
}

bool CMtkXflashSession::sendEmi(const std::vector<uint8_t> &emiBytes) {
    if (emiBytes.empty()) return false;
    if (!xsendU32(kCmdInitExtRam) || status() != 0) {
        m_lastError = "INIT_EXT_RAM command rejected";
        return false;
    }
    if (!xsendU32(static_cast<uint32_t>(emiBytes.size()))) {
        m_lastError = "INIT_EXT_RAM length send failed";
        return false;
    }
    if (!sendParam(emiBytes)) {
        m_lastError = "INIT_EXT_RAM EMI parameter rejected";
        return false;
    }
    return true;
}

bool CMtkXflashSession::bootToStage2(uint64_t addr, const std::vector<uint8_t> &da2Data) {
    if (!xsendU32(kCmdBootTo) || status() != 0) return false;

    uint8_t param[16];
    wrLe64(param + 0, addr);
    wrLe64(param + 8, static_cast<uint64_t>(da2Data.size()));
    if (!xsend(param, sizeof(param))) return false;

    /* Send Stage 2 DA payload */
    uint8_t hdr[12];
    wrLe32(hdr + 0, kMagic);
    wrLe32(hdr + 4, kDataTypeFlow);
    wrLe32(hdr + 8, static_cast<uint32_t>(da2Data.size()));
    if (!m_transport.write(hdr, sizeof(hdr))) return false;

    const size_t maxOut = (std::max)(static_cast<size_t>(512),
                                     static_cast<size_t>(m_transport.maxWritePacketSize()));
    size_t pos = 0;
    while (pos < da2Data.size()) {
        const size_t step = (std::min)(maxOut, da2Data.size() - pos);
        if (!m_transport.write(da2Data.data() + pos, step)) return false;
        pos += step;
    }
    if (status() != 0) return false;

    const uint32_t bootSt = status(5000);
    return (bootSt == 0 || bootSt == kSyncSignal);
}

bool CMtkXflashSession::querySlaEnabledStatus(uint32_t &outStatus) {
    outStatus = 0;
    std::vector<uint8_t> resp;
    if (!sendDevCtrl(kDevSlaEnabledStatus, &resp) || resp.empty()) {
        return false;
    }
    if (resp.size() >= 4) {
        outStatus = rdLe32(resp.data());
    } else if (resp.size() >= 2) {
        outStatus = rdLe16(resp.data());
    } else {
        outStatus = resp[0];
    }
    return true;
}

bool CMtkXflashSession::queryDevFwInfo(std::vector<uint8_t> &outInfo) {
    outInfo.clear();
    return sendDevCtrl(kDevGetDevFwInfo, &outInfo) && !outInfo.empty();
}

bool CMtkXflashSession::setRemoteSecPolicy(const std::vector<uint8_t> &signature) {
    if (signature.empty()) return false;
    return sendDevCtrl(kDevSetRemoteSecPolicy, nullptr, &signature);
}

bool CMtkXflashSession::handleDaSla(const MtkDaSlaSignFn &signer) {
    if (signer) {
        std::vector<uint8_t> fwInfo;
        if (!queryDevFwInfo(fwInfo) || fwInfo.size() < 20) {
            m_lastError = "DA SLA queryDevFwInfo failed or response shorter than 20 bytes";
            return false;
        }
        std::vector<uint8_t> challenge(fwInfo.begin() + 4, fwInfo.begin() + 20);
        std::vector<uint8_t> signature;
        if (!signer(challenge, signature) || signature.empty()) {
            m_lastError = "DA SLA RSA-OAEP-SHA256 signer failed";
            return false;
        }
        if (!setRemoteSecPolicy(signature)) {
            m_lastError = "DA SLA SET_REMOTE_SEC_POLICY rejected signature";
            return false;
        }
        return true;
    }

    /* Dummy auth fallback (256 zero bytes), matching mtkclient xflash_lib.py:handle_sla */
    std::vector<uint8_t> dummySig(0x100U, 0x00U);
    if (!setRemoteSecPolicy(dummySig)) {
        m_lastError = "DA SLA dummy SET_REMOTE_SEC_POLICY rejected";
        return false;
    }
    return true;
}

bool CMtkXflashSession::shutdown(uint32_t bootMode, uint32_t asyncMode, uint32_t dlBit) {
    if (!xsendU32(kCmdShutdown) || status() != 0) {
        m_lastError = "XFlash SHUTDOWN command rejected";
        return false;
    }
    const uint32_t hasFlags = (asyncMode != 0 || dlBit != 0 || bootMode != 0) ? 1U : 0U;
    uint8_t param[32] = {};
    wrLe32(param + 0,  hasFlags);
    wrLe32(param + 4,  0U);       /* enablewdt = 0 */
    wrLe32(param + 8,  asyncMode);
    wrLe32(param + 12, bootMode); /* 0=normal, 1=home_screen, 2=fastboot */
    wrLe32(param + 16, dlBit);
    wrLe32(param + 20, 0U);       /* dont_resetrtc = 0 */
    wrLe32(param + 24, 0U);       /* leaveusb = 0 */
    wrLe32(param + 28, 0U);
    if (!xsend(param, sizeof(param)) || status() != 0) {
        m_lastError = "XFlash SHUTDOWN parameter rejected";
        return false;
    }
    return true;
}

bool CMtkXflashSession::queryStorageInfo(SMtkStorageInfo &outInfo) {
    std::vector<uint8_t> resp;
    if (sendDevCtrl(kDevGetEmmcInfo, &resp) && resp.size() >= 88) {
        const uint32_t type = rdLe32(resp.data() + 0);
        if (type != 0) {
            outInfo.type = EMtkStorageType::Emmc;
            outInfo.blockSize = rdLe32(resp.data() + 4);
            if (outInfo.blockSize == 0) outInfo.blockSize = 512;
            outInfo.boot1Size = rdLe64(resp.data() + 8);
            outInfo.boot2Size = rdLe64(resp.data() + 16);
            outInfo.rpmbSize = rdLe64(resp.data() + 24);
            outInfo.userSize = rdLe64(resp.data() + 64);
            outInfo.cid.assign(resp.begin() + 72, resp.begin() + 88);
            return true;
        }
    }
    if (sendDevCtrl(kDevGetUfsInfo, &resp) && resp.size() >= 48) {
        const uint32_t type = rdLe32(resp.data() + 0);
        if (type != 0) {
            outInfo.type = EMtkStorageType::Ufs;
            outInfo.blockSize = rdLe32(resp.data() + 4);
            if (outInfo.blockSize == 0) outInfo.blockSize = 4096;
            outInfo.userSize = rdLe64(resp.data() + 8);  /* lu2_size */
            outInfo.boot2Size = rdLe64(resp.data() + 16); /* lu1_size */
            outInfo.boot1Size = rdLe64(resp.data() + 24); /* lu0_size */
            outInfo.cid.assign(resp.begin() + 32, resp.begin() + 48);
            return true;
        }
    }
    return false;
}

bool CMtkXflashSession::queryPacketLength(uint32_t &outWriteLen, uint32_t &outReadLen) {
    std::vector<uint8_t> resp;
    if (!sendDevCtrl(kDevGetPktLen, &resp) || resp.size() < 8) {
        return false;
    }
    outWriteLen = rdLe32(resp.data() + 0);
    outReadLen = rdLe32(resp.data() + 4);
    if (outWriteLen > 0) {
        m_writePacketLen = outWriteLen;
    }
    if (outReadLen > 0) {
        m_readPacketLen = outReadLen;
    }
    return true;
}

bool CMtkXflashSession::queryChipId(SMtkChipId &outChipId) {
    std::vector<uint8_t> resp;
    if (!sendDevCtrl(kDevGetChipId, &resp) || resp.size() < 10) {
        return false;
    }
    outChipId.hwCode = rdLe16(resp.data() + 0);
    outChipId.hwSubCode = rdLe16(resp.data() + 2);
    outChipId.hwVersion = rdLe16(resp.data() + 4);
    outChipId.swVersion = rdLe16(resp.data() + 6);
    outChipId.chipEvolution = rdLe16(resp.data() + 8);
    return true;
}

bool CMtkXflashSession::queryRandomId(std::vector<uint8_t> &outRandomId) {
    outRandomId.clear();
    return sendDevCtrl(0x040008U /* GET_RANDOM_ID */, &outRandomId) && !outRandomId.empty();
}

bool CMtkXflashSession::queryHrid(std::vector<uint8_t> &outHrid) {
    outHrid.clear();
    return sendDevCtrl(0x040014U /* GET_HRID */, &outHrid) && !outHrid.empty();
}

bool CMtkXflashSession::cmdReadData(uint64_t addr, uint64_t size,
                                    uint32_t storageType, uint32_t partType) {
    if (!xsendU32(kCmdReadData) || status() != 0) {
        return false;
    }
    /* struct { uint32 storage; uint32 parttype; uint64 addr; uint64 size; uint32 nandExt[8]; } */
    std::vector<uint8_t> param(24 + 32, 0);
    wrLe32(param.data() + 0, storageType);
    wrLe32(param.data() + 4, partType);
    wrLe64(param.data() + 8, addr);
    wrLe64(param.data() + 16, size);
    if (!sendParam(param)) {
        return false;
    }
    return status() == 0;
}

bool CMtkXflashSession::readFlash(uint64_t byteAddr,
                                  uint64_t byteLength,
                                  const MtkReadChunkFn &onChunk,
                                  uint32_t storageType,
                                  uint32_t partType) {
    if (byteLength == 0) return true;
    if (!onChunk) return false;

    static constexpr uint64_t kDaTxMax = 0x1000000ULL; /* 16 MB per DA transaction */
    uint64_t curAddr = byteAddr;
    uint64_t remainingTotal = byteLength;

    while (remainingTotal > 0) {
        const uint64_t txLen = (std::min)(remainingTotal, kDaTxMax);
        if (!cmdReadData(curAddr, txLen, storageType, partType)) {
            m_lastError = "cmdReadData failed";
            return false;
        }

        uint64_t bytesToRead = txLen;
        while (bytesToRead > 0) {
            uint8_t hdr[12] = {};
            if (!m_transport.readExact(hdr, sizeof(hdr), 5000)) {
                m_lastError = "Short read on XFlash data packet header";
                return false;
            }
            const uint32_t magic = rdLe32(hdr + 0);
            const uint32_t slength = rdLe32(hdr + 8);
            if (magic != kMagic) {
                m_lastError = "Invalid magic in XFlash data packet";
                return false;
            }
            if (slength == 0 || slength > 16U * 1024U * 1024U) {
                m_lastError = "Invalid XFlash data packet length";
                return false;
            }

            std::vector<uint8_t> chunkBuf(slength);
            size_t gotTotal = 0;
            while (gotTotal < slength) {
                const size_t step = (std::min)({
                    static_cast<size_t>(slength - gotTotal),
                    static_cast<size_t>(m_readPacketLen),
                    kWinSafeBulkUrbSize
                });
                if (!m_transport.readExact(chunkBuf.data() + gotTotal, step, 2000)) {
                    m_lastError = "USB read failed mid-packet";
                    return false;
                }
                gotTotal += step;
            }

            if (slength > 4) {
                if (!onChunk(chunkBuf.data(), chunkBuf.size())) {
                    m_lastError = "Read consumer callback aborted transfer";
                    return false;
                }
                if (!ack(false)) {
                    m_lastError = "Failed to send XFlash packet ACK";
                    return false;
                }
                bytesToRead = (chunkBuf.size() <= bytesToRead) ? (bytesToRead - chunkBuf.size()) : 0;
            } else if (slength == 4) {
                const uint32_t flag = rdLe32(chunkBuf.data());
                if (flag != 0) {
                    m_lastError = "DA read returned non-zero status flag";
                    return false;
                }
            }
        }

        const uint32_t endSt = status(5000);
        if (endSt != 0) {
            m_lastError = "XFlash read transaction final status error";
            return false;
        }
        curAddr += txLen;
        remainingTotal -= txLen;
    }
    return true;
}

bool CMtkXflashSession::readFlashToBuffer(uint64_t byteAddr,
                                          uint64_t byteLength,
                                          std::vector<uint8_t> &outBuf,
                                          uint32_t storageType,
                                          uint32_t partType) {
    outBuf.clear();
    outBuf.reserve(static_cast<size_t>(byteLength));
    return readFlash(
        byteAddr,
        byteLength,
        [&](const uint8_t *data, size_t len) {
            outBuf.insert(outBuf.end(), data, data + len);
            return true;
        },
        storageType,
        partType);
}

bool CMtkXflashSession::readFlashToFile(uint64_t byteAddr,
                                        uint64_t byteLength,
                                        const std::string &outPath,
                                        bool allowResume,
                                        uint32_t storageType,
                                        uint32_t partType) {
    std::filesystem::path p = std::filesystem::u8path(outPath);
    std::error_code ec;
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path(), ec);
    }

    uint64_t resumeOffset = 0;
    std::ios::openmode mode = std::ios::binary | std::ios::out;

    if (allowResume && std::filesystem::is_regular_file(p, ec)) {
        bool isSparse = false;
#if defined(_WIN32)
        const DWORD attrs = GetFileAttributesW(p.c_str());
        if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_SPARSE_FILE) != 0) {
            isSparse = true;
        }
#endif
        if (isSparse) {
            std::filesystem::remove(p, ec);
            mode |= std::ios::trunc;
        } else {
            const uint64_t existingSz = std::filesystem::file_size(p, ec);
            if (existingSz >= byteLength) {
                return true;
            }
            const uint64_t aligned = (existingSz / 0x10000ULL) * 0x10000ULL;
            if (aligned > 0) {
                if (aligned != existingSz) {
                    std::filesystem::resize_file(p, aligned, ec);
                }
                resumeOffset = aligned;
                mode |= std::ios::app;
            } else {
                mode |= std::ios::trunc;
            }
        }
    } else {
        mode |= std::ios::trunc;
    }

    std::ofstream ofs(p, mode);
    if (!ofs.is_open()) {
        m_lastError = "Failed to open output file: " + outPath;
        return false;
    }

    return readFlash(
        byteAddr + resumeOffset,
        byteLength - resumeOffset,
        [&](const uint8_t *data, size_t len) {
            ofs.write(reinterpret_cast<const char *>(data), static_cast<std::streamsize>(len));
            return ofs.good();
        },
        storageType,
        partType);
}

/* ============================================================================
 * GPT Partition Table Parser
 * ============================================================================ */
bool parseGptBuffer(const uint8_t *data, size_t len, uint32_t sectorSize,
                    std::vector<SMtkGptPartition> &outParts) {
    outParts.clear();
    if (!data || sectorSize < 512 || len < static_cast<size_t>(sectorSize) * 2) {
        return false;
    }

    const uint8_t *hdr = data + sectorSize;
    if (std::memcmp(hdr, "EFI PART", 8) != 0) {
        return false;
    }

    const uint64_t partEntriesLba = rdLe64(hdr + 72);
    const uint32_t numPartEntries = rdLe32(hdr + 80);
    const uint32_t partEntrySize = rdLe32(hdr + 84);
    if (partEntrySize < 128 || numPartEntries == 0 || numPartEntries > 1024U) {
        return false;
    }

    const uint64_t tableOffset = partEntriesLba * sectorSize;
    if (tableOffset >= len) {
        return false;
    }

    for (uint32_t i = 0; i < numPartEntries; ++i) {
        const uint64_t eOff = tableOffset + static_cast<uint64_t>(i) * partEntrySize;
        if (eOff + 128 > len) break;
        const uint8_t *e = data + eOff;

        /* Skip empty type GUID */
        bool allZero = true;
        for (int k = 0; k < 16; ++k) {
            if (e[k] != 0) { allZero = false; break; }
        }
        if (allZero) continue;

        const uint64_t firstLba = rdLe64(e + 32);
        const uint64_t lastLba = rdLe64(e + 40);
        if (lastLba < firstLba) continue;

        /* UTF-16LE partition name at offset 56 (up to 36 UTF-16 code units) */
        std::string name;
        for (int c = 0; c < 36; ++c) {
            const uint16_t ch = rdLe16(e + 56 + c * 2);
            if (ch == 0) break;
            if (ch < 0x80U) {
                name.push_back(static_cast<char>(ch));
            }
        }
        if (name.empty()) continue;

        SMtkGptPartition part;
        part.name = std::move(name);
        part.firstLba = firstLba;
        part.lastLba = lastLba;
        part.sectorCount = (lastLba - firstLba) + 1ULL;
        part.byteOffset = firstLba * sectorSize;
        part.byteSize = part.sectorCount * sectorSize;
        part.sectorSize = sectorSize;
        outParts.push_back(std::move(part));
    }

    return !outParts.empty();
}

bool CMtkXflashSession::readGptPartitions(std::vector<SMtkGptPartition> &outParts,
                                          uint32_t sectorSize,
                                          uint32_t storageType,
                                          uint32_t partType) {
    /* Read first 64 KB (or 34 sectors * sectorSize) covering protective MBR + GPT header + 128 entries */
    const uint64_t gptBytes = (std::max)(static_cast<uint64_t>(sectorSize) * 34ULL, 0x10000ULL);
    std::vector<uint8_t> gptBuf;
    if (!readFlashToBuffer(0, gptBytes, gptBuf, storageType, partType)) {
        return false;
    }
    return parseGptBuffer(gptBuf.data(), gptBuf.size(), sectorSize, outParts);
}

bool CMtkXflashSession::readRpmbToFile(uint64_t rpmbSize,
                                       const std::string &outPath,
                                       uint32_t storageType) {
    if (rpmbSize == 0) return false;
    /* EMMC_PART_RPMB = 3 */
    return readFlashToFile(0ULL, rpmbSize, outPath, false, storageType, 3U);
}

bool CMtkXflashSession::verifyWriteAllowed(const char *opName, const SMtkWriteAuthorization &auth) {
    if (m_strictReadOnly || !auth.allowFlashMutation || auth.auditReason.empty()) {
        m_lastError = std::string("Strict Read-Only guard blocked ") + opName +
                      ": flash mutation is disabled";
        std::fprintf(stderr, "[STRICT-READ-ONLY] Blocked XFlash %s (strict=%d, optIn=%d, reason='%s')\n",
                     opName,
                     m_strictReadOnly ? 1 : 0,
                     auth.allowFlashMutation ? 1 : 0,
                     auth.auditReason.c_str());
        return false;
    }
    return true;
}

bool CMtkXflashSession::cmdWriteData(uint64_t addr, uint64_t size,
                                     uint32_t storageType, uint32_t partType) {
    if (!xsendU32(kCmdWriteData) || status() != 0) {
        return false;
    }
    std::vector<uint8_t> param(24 + 32, 0);
    wrLe32(param.data() + 0, storageType);
    wrLe32(param.data() + 4, partType);
    wrLe64(param.data() + 8, addr);
    wrLe64(param.data() + 16, size);
    return sendParam(param);
}

bool CMtkXflashSession::writeFlash(uint64_t byteAddr,
                                   const uint8_t *data,
                                   size_t byteLength,
                                   const SMtkWriteAuthorization &auth,
                                   uint32_t storageType,
                                   uint32_t partType) {
    if (!verifyWriteAllowed("writeFlash", auth)) {
        return false;
    }
    if (byteLength == 0) return true;
    if (!data) {
        m_lastError = "XFlash writeFlash null buffer";
        return false;
    }

    const size_t alignedLen = ((byteLength + 511U) / 512U) * 512U;
    if (!cmdWriteData(byteAddr, static_cast<uint64_t>(alignedLen), storageType, partType)) {
        m_lastError = "XFlash cmdWriteData failed";
        return false;
    }

    const size_t writePktSize = (m_writePacketLen >= 512U) ? static_cast<size_t>(m_writePacketLen) : 0x100000U;
    std::vector<uint8_t> zeroHdr(4, 0);
    std::vector<uint8_t> csHdr(4, 0);

    size_t pos = 0;
    while (pos < alignedLen) {
        const size_t step = (std::min)(writePktSize, alignedLen - pos);
        std::vector<uint8_t> chunk(step, 0);
        if (pos < byteLength) {
            const size_t copyLen = (std::min)(step, byteLength - pos);
            std::memcpy(chunk.data(), data + pos, copyLen);
        }
        uint32_t checksum = 0;
        for (uint8_t b : chunk) {
            checksum += b;
        }
        wrLe32(csHdr.data(), checksum & 0xFFFFU);
        if (!sendParams({ zeroHdr, csHdr, chunk })) {
            m_lastError = "XFlash writeFlash chunk sendParams failed";
            return false;
        }
        pos += step;
    }

    if (status(5000) != 0) {
        m_lastError = "XFlash writeFlash final status error";
        return false;
    }
    /* Optional post-download action matching mtkclient xflash_lib.py:953 */
    (void)sendDevCtrl(kDevOptionalDownloadAct);
    return true;
}

bool CMtkXflashSession::writeFlashFromFile(uint64_t byteAddr,
                                           uint64_t maxLength,
                                           const std::string &inPath,
                                           const SMtkWriteAuthorization &auth,
                                           uint64_t fileOffset,
                                           uint32_t storageType,
                                           uint32_t partType) {
    if (!verifyWriteAllowed("writeFlashFromFile", auth)) {
        return false;
    }
    std::ifstream ifs(std::filesystem::u8path(inPath), std::ios::binary);
    if (!ifs.is_open()) {
        m_lastError = "XFlash writeFlashFromFile cannot open: " + inPath;
        return false;
    }
    ifs.seekg(0, std::ios::end);
    const std::streamoff totalSize = ifs.tellg();
    if (totalSize < 0 || fileOffset >= static_cast<uint64_t>(totalSize)) {
        m_lastError = "XFlash writeFlashFromFile invalid file offset";
        return false;
    }
    const uint64_t avail = static_cast<uint64_t>(totalSize) - fileOffset;
    const uint64_t toWrite = (maxLength > 0) ? (std::min)(avail, maxLength) : avail;
    ifs.seekg(static_cast<std::streamoff>(fileOffset), std::ios::beg);
    std::vector<uint8_t> buf(static_cast<size_t>(toWrite));
    if (toWrite > 0 && !ifs.read(reinterpret_cast<char *>(buf.data()), static_cast<std::streamsize>(toWrite))) {
        m_lastError = "XFlash writeFlashFromFile read error";
        return false;
    }
    return writeFlash(byteAddr, buf.data(), buf.size(), auth, storageType, partType);
}

bool CMtkXflashSession::formatFlash(uint64_t byteAddr,
                                    uint64_t byteLength,
                                    const SMtkWriteAuthorization &auth,
                                    uint32_t storageType,
                                    uint32_t partType) {
    if (!verifyWriteAllowed("formatFlash", auth)) {
        return false;
    }
    if (!xsendU32(kCmdFormat) || status() != 0) {
        m_lastError = "XFlash FORMAT command rejected";
        return false;
    }
    std::vector<uint8_t> param(24 + 32, 0);
    wrLe32(param.data() + 0, storageType);
    wrLe32(param.data() + 4, partType);
    wrLe64(param.data() + 8, byteAddr);
    wrLe64(param.data() + 16, byteLength);
    if (!sendParam(param)) {
        m_lastError = "XFlash FORMAT parameter rejected";
        return false;
    }

    uint32_t st = status(5000);
    while (st == kStatusContinue) {
        const uint32_t waitMs = status(5000);
#if defined(_WIN32)
        if (waitMs > 0 && waitMs <= 5000U) {
            Sleep(waitMs);
        }
#else
        (void)waitMs;
#endif
        if (!ack(false)) {
            m_lastError = "XFlash FORMAT continue ACK failed";
            return false;
        }
        st = status(5000);
    }
    if (st == kStatusComplete || st == 0) {
        return true;
    }
    m_lastError = "XFlash FORMAT failed with status " + std::to_string(st);
    return false;
}

} // namespace mtk
} // namespace qunlocking
