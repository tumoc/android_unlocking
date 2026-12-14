/*
 * BlockDecryptor.cpp
 * Reconstructed C++ — đơn vị biên dịch gốc:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\BlockDecryptor.cpp
 *   (EVIDENCE: cả 3 literal QMessageLogger trong dải đều mang đường dẫn trên:
 *    - dòng 39 (0x27) trong CFdeBlockDecryptor::decryptSector     [0x140469650]
 *    - dòng 58 (0x3a) trong CFdeMtkBlockDecryptor::decryptSector  [0x140469880]
 *    - dòng 72 (0x48) trong CFbeMetadataBlockDecryptor::decryptSector [0x140469550]
 *    ⇒ QMessageLogger dòng 72 (0x48) chứng minh trực tiếp rằng
 *    CFbeMetadataBlockDecryptor cũng được định nghĩa ngay trong đơn vị
 *    BlockDecryptor.cpp, KHÔNG phải một tệp .cpp riêng!)
 *
 * Nguồn tái tạo: ../src/07_fde_fulldisk_and_mtk_lba.c (lines 1694–2315) — 8 hàm:
 *   6 hàm mang marker VA chuẩn (`0x140468df0..0x140469ac0`):
 *     - 0x140468df0 (FUN_140468df0): CFbeMetadataBlockDecryptor::CFbeMetadataBlockDecryptor
 *     - 0x140468fa0 (FUN_140468fa0): CFdeBlockDecryptor::CFdeBlockDecryptor
 *     - 0x140469180 (FUN_140469180): CFdeMtkBlockDecryptor::CFdeMtkBlockDecryptor
 *     - 0x140469540 (FUN_140469540): CBlockDecryptor::getSectorSize
 *     - 0x140469550 (FUN_140469550): CFbeMetadataBlockDecryptor::decryptSector
 *     - 0x140469ac0 (FUN_140469ac0): CFdeMtkBlockDecryptor::setPartitionByteOffset
 *   + 2 hàm mang nguyên văn REA banner (KHÔNG nhúng chuỗi marker VA vào banner
 *     để tổng số marker khớp 1:1 với src/07):
 *     - 0x140469650 (FUN_140469650): CFdeBlockDecryptor::decryptSector
 *     - 0x140469880 (FUN_140469880): CFdeMtkBlockDecryptor::decryptSector
 *
 * Subsystem: Android FBE Metadata Block Decryptor (AES-256-XTS, 4096 B sector,
 *   16-byte LE sector tweak) & Android FDE dm-crypt Sector Decryptors (512 B
 *   sector, AES-CBC-ESSIV:SHA256 — chuẩn AOSP dùng relative sector index vs
 *   MediaTek FDE cộng thêm physical partition start LBA tại +0x10).
 *
 * Namespace: filesystem_library — EVIDENCE trực tiếp từ 3 Ghidra vftable symbols:
 *   - filesystem_library::CFbeMetadataBlockDecryptor::vftable (src/07:1709)
 *   - filesystem_library::CFdeBlockDecryptor::vftable         (src/07:1799)
 *   - filesystem_library::CFdeMtkBlockDecryptor::vftable      (src/07:1901)
 *
 * Bằng chứng layout: ../include/android_unlocking_structs.h §2
 *   (CFdeBlockDecryptorLayout) & §7 (CFdeBlockDecryptor_decryptSector,
 *   CFdeMtkBlockDecryptor_decryptSector) + call-sites cấp phát trong
 *   src/02_ree_tee_orchestrator.c:
 *   - CFbeMetadataBlockDecryptor: operator new(0x58) @ src/02:11322, deleter FUN_1404176f0
 *   - CFdeBlockDecryptor:         operator new(0x78) @ src/02:11057, deleter FUN_1404177c0
 *   - CFdeMtkBlockDecryptor:      operator new(0x78) @ src/02:10962, deleter FUN_1404178e0
 *
 * Style: xem STYLE_GUIDE.md. Mã QtMsgType = 2 → fold thành qWarning() << ...
 */

#include "../include/android_unlocking_structs.h"

#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* ---- ext khai báo (hàm ngoài tập carved — MSVC CRT / STL / Qt5 / Crypto) ---- */

void *FUN_140e361a4(size_t size);                /* ext: MSVC operator new */
void  thunk_FUN_140e3676c(void *block);          /* ext: MSVC operator delete */
void  FUN_1400e7ad0(void);                       /* ext: MSVC std::_Xlength_error / size guard (noreturn) */
void  FUN_1400eab20(void);                       /* ext: MSVC std::_Throw_bad_array_new_length (noreturn) */
void  _invalid_parameter_noinfo_noreturn(void);  /* ext: MSVC noreturn alignment/parameter assert */

/* ext: MsvcStdString copy-constructor từ MsvcStdString khác (0x20 B) —
 * precedent AndroidDecrypt.cpp:38, AndroidDecryptKinibiTee.cpp:31. */
void *FUN_140293c50(MsvcStdString *dst, const MsvcStdString *src);

/* ext: MsvcStdString::append(size_t count, char ch) trên SSO string đã khởi tạo —
 * trong 469650/469880 nối thêm 8 byte '\0' vào 8 byte LE sector index để tạo
 * khối 16 byte đưa vào AES-ECB ESSIV. Precedent TrustedCoreTee.cpp:62. */
void FUN_14030e3d0(MsvcStdString *str, uint64_t count, uint64_t reservedNoise,
                   uint64_t count2, char ch);

/* ext: span descriptor {data, size} dùng bởi FUN_1403e88e0 (cipher wrapper
 * nhận con trỏ span trong Ghidra: &local_68 input, &local_78 key, &local_88 iv). */
struct SpanView {
    const void *data; /* +0x00 */
    uint64_t    size; /* +0x08 */
};

/* ext: AES cipher helper trả MsvcStdString (sret) —
 * mode = 0: AES-ECB encrypt 16-byte sector index dưới key ESSIV (SHA-256) với
 *           empty IV (&local_88 = {0, 0}) để sinh 16-byte ESSIV IV cho AES-CBC.
 * (Đối chiếu AndroidDecrypt.cpp:338 / FUN_1405db950.) */
MsvcStdString *FUN_1403e88e0(MsvcStdString *out, int mode,
                             const SpanView *inSpan, const SpanView *keySpan,
                             const SpanView *ivSpan, uint8_t paddingFlag);

/* ext: Low-level symmetric block decryptor (OpenSSL EVP wrapper) —
 * mode = 1: AES-CBC decrypt (dùng trong CFdeBlockDecryptor / CFdeMtkBlockDecryptor)
 * mode = 2: AES-XTS decrypt (dùng trong CFbeMetadataBlockDecryptor với 16-byte LE tweak)
 * Trả về số byte giải mã được (khớp m_sectorSize khi thành công).
 * Precedent TrustedCoreTee.cpp:81. */
longlong FUN_1405db000(int cipherMode, const void *inBuf, uint64_t inLen,
                       const void *keyData, uint64_t keyLen,
                       void *outBuf, uint64_t outSize,
                       const void *ivData, int paddingFlag);

QByteArray    QByteArray_fromStdString(const MsvcStdString &str);
MsvcStdString QByteArray_toStdString(const QByteArray &ba);

/* ============================================================================
 * Anonymous helpers — MSVC x64 std::string (MsvcStdString) memory idioms
 * giữ đúng kiểm tra capacity / big-allocation alignment (> 0xFFF, guard 0x1F)
 * của MSVC v143 như Ghidra decompile.
 * ============================================================================ */
namespace {

inline const char *msvcStringData(const MsvcStdString &str)
{
    return (str.capacity > 0xFU) ? str.u.heap_ptr : str.u.inline_buf;
}

inline void initEmptyMsvcString(MsvcStdString *str)
{
    memset(str->u.inline_buf, 0, sizeof(str->u.inline_buf));
    str->size = 0;
    str->capacity = 0xFU;
    str->u.inline_buf[0] = '\0';
}

/* Ghidra idiom: giải phóng heap buffer của MsvcStdString (nếu capacity > 0xF)
 * kèm big-allocation header check ((cap + 1) > 0xFFF ⇒ raw ptr tại data - 8,
 * lệch tối đa 0x1F), sau đó reset về empty SSO {size = 0, cap = 0xF, buf[0] = 0}. */
inline void destroyAndResetMsvcString(MsvcStdString *str)
{
    if (str->capacity > 0xFU) {
        void *ptr = str->u.heap_ptr;
        void *rawBlock = ptr;
        if ((0xFFFU < str->capacity + 1U) &&
            (rawBlock = *reinterpret_cast<void **>(
                 reinterpret_cast<char *>(ptr) - 8),
             0x1FU < static_cast<uint64_t>(
                 reinterpret_cast<uintptr_t>(ptr) - 8U -
                 reinterpret_cast<uintptr_t>(rawBlock)))) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(rawBlock);
    }
    str->size = 0;
    str->capacity = 0xFU;
    str->u.inline_buf[0] = '\0';
}

/* Ghidra idiom: move-assign MsvcStdString (src/07:1815-1836 & 1978-1999). */
inline void moveAssignMsvcString(MsvcStdString *dst, MsvcStdString *src)
{
    if (dst != src) {
        destroyAndResetMsvcString(dst);
        memcpy(&dst->u, &src->u, sizeof(dst->u));
        dst->size = src->size;
        dst->capacity = src->capacity;
        src->size = 0;
        src->capacity = 0xFU;
        src->u.inline_buf[0] = '\0';
    }
}

/* Ghidra idiom: cấp phát MsvcStdString độ dài `len` điền byte '\0'
 * (src/07:1712-1761 — std::string(size_t, '\0')). */
inline void initZeroedMsvcString(MsvcStdString *str, uint64_t len)
{
    memset(str, 0, sizeof(*str));
    if (0x7FFFFFFFFFFFFFFFULL < len) {
        /* WARNING: Subroutine does not return */
        FUN_1400e7ad0(); /* ext: MSVC std::_Xlength_error */
    }
    if (len < 0x10U) {
        str->size = len;
        str->capacity = 0xFU;
        memset(str->u.inline_buf, 0, static_cast<size_t>(len));
        str->u.inline_buf[len] = '\0';
        return;
    }

    uint64_t cap = len | 0xFU;
    void *buf = nullptr;
    uint64_t bigAllocSize = 0;
    bool useBigAlloc = false;

    if (cap < 0x8000000000000000ULL) {
        if (cap < 0x16U) {
            cap = 0x16U;
        }
        const uint64_t allocBytes = cap + 1U;
        if (allocBytes != 0U) {
            if (0xFFFU < allocBytes) {
                bigAllocSize = cap + 0x28U;
                if (bigAllocSize <= allocBytes) {
                    /* WARNING: Subroutine does not return */
                    FUN_1400eab20(); /* ext: MSVC bad_array_new_length */
                }
                useBigAlloc = true;
            } else {
                buf = FUN_140e361a4(static_cast<size_t>(allocBytes));
            }
        }
    } else {
        bigAllocSize = 0x8000000000000027ULL;
        cap = 0x7FFFFFFFFFFFFFFFULL;
        useBigAlloc = true;
    }

    if (useBigAlloc) {
        void *raw = FUN_140e361a4(static_cast<size_t>(bigAllocSize));
        if (raw == nullptr) {
            /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
        }
        uintptr_t aligned =
            (reinterpret_cast<uintptr_t>(raw) + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
        buf = reinterpret_cast<void *>(aligned);
        *reinterpret_cast<void **>(aligned - 8U) = raw;
    }

    str->u.heap_ptr = static_cast<char *>(buf);
    str->size = len;
    str->capacity = cap;
    memset(buf, 0, static_cast<size_t>(len));
    static_cast<char *>(buf)[len] = '\0';
}

/* Ghidra idiom: nối 2 MsvcStdString (lhs || rhs) vào MsvcStdString mới
 * (src/07:1914-1974 — operator+(const std::string&, const std::string&)). */
inline void initConcatMsvcString(MsvcStdString *out,
                                 const MsvcStdString &lhs,
                                 const MsvcStdString &rhs)
{
    const uint64_t lhsSize = lhs.size;
    const uint64_t rhsSize = rhs.size;
    if (0x7FFFFFFFFFFFFFFFULL - lhsSize < rhsSize) {
        /* WARNING: Subroutine does not return */
        FUN_1400e7ad0(); /* ext: MSVC std::_Xlength_error */
    }

    const char *lhsPtr = msvcStringData(lhs);
    const char *rhsPtr = msvcStringData(rhs);

    memset(out, 0, sizeof(*out));
    const uint64_t totalSize = lhsSize + rhsSize;
    uint64_t cap = 0xFU;
    char *dst = out->u.inline_buf;

    if (0xFU < totalSize) {
        cap = totalSize | 0xFU;
        uint64_t bigAllocSize = 0;
        bool useBigAlloc = false;

        if (cap < 0x8000000000000000ULL) {
            if (cap < 0x16U) {
                cap = 0x16U;
            }
            const uint64_t allocBytes = cap + 1U;
            if (allocBytes == 0U) {
                dst = nullptr;
                out->u.heap_ptr = nullptr;
            } else if (0xFFFU < allocBytes) {
                bigAllocSize = cap + 0x28U;
                if (bigAllocSize <= allocBytes) {
                    /* WARNING: Subroutine does not return */
                    FUN_1400eab20();
                }
                useBigAlloc = true;
            } else {
                dst = static_cast<char *>(
                    FUN_140e361a4(static_cast<size_t>(allocBytes)));
                out->u.heap_ptr = dst;
            }
        } else {
            cap = 0x7FFFFFFFFFFFFFFFULL;
            bigAllocSize = 0x8000000000000027ULL;
            useBigAlloc = true;
        }

        if (useBigAlloc) {
            void *raw = FUN_140e361a4(static_cast<size_t>(bigAllocSize));
            if (raw == nullptr) {
                /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
            }
            uintptr_t aligned =
                (reinterpret_cast<uintptr_t>(raw) + 0x27U) & ~static_cast<uintptr_t>(0x1FU);
            dst = reinterpret_cast<char *>(aligned);
            *reinterpret_cast<void **>(aligned - 8U) = raw;
            out->u.heap_ptr = dst;
        }
    }

    out->size = totalSize;
    out->capacity = cap;
    memcpy(dst, lhsPtr, static_cast<size_t>(lhsSize));
    memcpy(dst + lhsSize, rhsPtr, static_cast<size_t>(rhsSize));
    dst[totalSize] = '\0';
}

} // namespace

namespace filesystem_library {

/* ============================================================================
 * Class Hierarchy & Exact Memory Layouts (MSVC x64)
 * Evidence:
 *   - android_unlocking_structs.h §2 (CFdeBlockDecryptorLayout)
 *   - Ghidra vftable symbols:
 *       filesystem_library::CFbeMetadataBlockDecryptor::vftable
 *       filesystem_library::CFdeBlockDecryptor::vftable
 *       filesystem_library::CFdeMtkBlockDecryptor::vftable
 *   - Heap allocation sizes & field destructors in 02_ree_tee_orchestrator.c:
 *       CFbeMetadataBlockDecryptor = 0x58 bytes (FUN_1404176f0 frees +0x38, +0x18)
 *       CFdeBlockDecryptor         = 0x78 bytes (FUN_1404177c0 frees +0x58, +0x38, +0x18)
 *       CFdeMtkBlockDecryptor      = 0x78 bytes (FUN_1404178e0 frees +0x58, +0x38, +0x18)
 * ============================================================================ */

class CBlockDecryptor {
public:
    /* +0x00: vftable pointer (implicit via virtual methods) */
    virtual void decryptSector(void *sectorBuf, uint64_t sectorIndex) = 0;

    uint64_t getSectorSize() const;                       /* FUN_140469540 */
    void setPartitionByteOffset(uint64_t byteOffset);     /* FUN_140469ac0 */

protected:
    uint64_t      m_sectorSize;       /* +0x08: 0x1000 (FBE metadata) or 0x200 (FDE) */
    int64_t       m_mtkPartitionLba;  /* +0x10: Physical partition start LBA (MTK FDE) */
    MsvcStdString m_masterKey;        /* +0x18..+0x37: Raw AES disk/metadata master key */
};

/* sizeof(CFbeMetadataBlockDecryptor) == 0x58 */
class CFbeMetadataBlockDecryptor : public CBlockDecryptor {
public:
    /* FUN_140468df0 — takes by-value MsvcStdString masterKey (destroys arg at exit) */
    explicit CFbeMetadataBlockDecryptor(MsvcStdString *masterKey);

    /* FUN_140469550 — AES-XTS 4096-byte metadata block decrypt */
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;

private:
    MsvcStdString m_zeroBuffer;       /* +0x38..+0x57: 0x1000-byte zeroed buffer */
};

/* sizeof(CFdeBlockDecryptor) == 0x78 */
class CFdeBlockDecryptor : public CBlockDecryptor {
public:
    /* FUN_140468fa0 — takes by-value MsvcStdString masterKey (destroys arg at exit) */
    explicit CFdeBlockDecryptor(MsvcStdString *masterKey);

    /* FUN_140469650 — Standard AOSP dm-crypt AES-CBC-ESSIV:SHA256 sector decrypt */
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;

protected:
    CFdeBlockDecryptor() = default;

    MsvcStdString m_essivSha256Key;   /* +0x38..+0x57: SHA-256(master_key) or SHA-256(prefix||mk) */
    MsvcStdString m_extraBuffer;      /* +0x58..+0x77: Empty SSO MsvcStdString (cap = 0xF) */
};

/* sizeof(CFdeMtkBlockDecryptor) == 0x78 */
class CFdeMtkBlockDecryptor : public CFdeBlockDecryptor {
public:
    /* FUN_140469180 — takes by-value MsvcStdString essivPrefix & masterKey */
    CFdeMtkBlockDecryptor(MsvcStdString *essivPrefix, MsvcStdString *masterKey);

    /* FUN_140469880 — MediaTek FDE sector decrypt (sectorIndex + m_mtkPartitionLba) */
    void decryptSector(void *sectorBuf, uint64_t sectorIndex) override;
};

/* ============================================================================
 * Implementation of 8 Functions (0x140468df0 .. 0x140469ac0)
 * ============================================================================ */

/* [VA: 0x140468df0 | MOBILeditForensic.exe.c:732543 | FUN_140468df0]
 * Reconstructed: filesystem_library::CFbeMetadataBlockDecryptor::CFbeMetadataBlockDecryptor
 * Original unit: BlockDecryptor.cpp (proven by QMessageLogger line 72 in decryptSector)
 * Evidence:      *this = filesystem_library::CFbeMetadataBlockDecryptor::vftable;
 *                caller src/02:11322 allocates 0x58 B.
 * Layout init:
 *   +0x00 vftable          = CFbeMetadataBlockDecryptor::vftable
 *   +0x08 m_sectorSize     = 0x1000 (4096 bytes)
 *   +0x10 m_mtkPartitionLba = 0
 *   +0x18 m_masterKey      = copy(masterKey) via FUN_140293c50
 *   +0x38 m_zeroBuffer     = MsvcStdString(m_sectorSize = 0x1000, '\0')
 *   Consumes/frees by-value parameter `masterKey` before returning `this`.
 */
CFbeMetadataBlockDecryptor::CFbeMetadataBlockDecryptor(MsvcStdString *masterKey)
{
    m_sectorSize = 0x1000ULL;                     /* +0x08: Ghidra param_1[1] = 0x1000 */
    m_mtkPartitionLba = 0;                        /* +0x10: Ghidra param_1[2] = 0 */
    FUN_140293c50(&m_masterKey, masterKey);       /* +0x18: Ghidra FUN_140293c50(param_1 + 3, param_2) */

    /* +0x38: cấp phát chuỗi m_sectorSize (0x1000) byte điền 0 (Ghidra 1711-1761) */
    initZeroedMsvcString(&m_zeroBuffer, m_sectorSize);

    /* By-value MSVC ABI cleanup cho tham số masterKey (Ghidra 1763-1776) */
    destroyAndResetMsvcString(masterKey);
}

/* [VA: 0x140468fa0 | MOBILeditForensic.exe.c:732630 | FUN_140468fa0]
 * Reconstructed: filesystem_library::CFdeBlockDecryptor::CFdeBlockDecryptor
 * Original unit: BlockDecryptor.cpp
 * Evidence:      *this = filesystem_library::CFdeBlockDecryptor::vftable;
 *                structs.h §2 CFdeBlockDecryptorLayout; caller src/02:11057 allocates 0x78 B.
 * Layout init:
 *   +0x00 vftable           = CFdeBlockDecryptor::vftable
 *   +0x08 m_sectorSize      = 0x200 (512 bytes)
 *   +0x10 m_mtkPartitionLba = 0
 *   +0x18 m_masterKey       = copy(masterKey) via FUN_140293c50
 *   +0x38 m_essivSha256Key  = SHA-256(m_masterKey) via QCryptographicHash::hash
 *   +0x58 m_extraBuffer     = empty SSO MsvcStdString (size = 0, cap = 0xF)
 *   Consumes/frees by-value parameter `masterKey` before returning `this`.
 */
CFdeBlockDecryptor::CFdeBlockDecryptor(MsvcStdString *masterKey)
{
    m_sectorSize = 0x200ULL;                      /* +0x08: Ghidra param_1[1] = 0x200 */
    m_mtkPartitionLba = 0;                        /* +0x10: Ghidra param_1[2] = 0 */
    FUN_140293c50(&m_masterKey, masterKey);       /* +0x18: Ghidra FUN_140293c50(param_1 + 3, param_2) */

    initEmptyMsvcString(&m_essivSha256Key);       /* +0x38: Ghidra param_1[7..10] */
    initEmptyMsvcString(&m_extraBuffer);          /* +0x58: Ghidra param_1[0xb..0xe] */

    /* ESSIV key = SHA-256(masterKey) (Ghidra 1812-1850: fromStdString -> hash -> toStdString) */
    QByteArray mkBytes = QByteArray_fromStdString(m_masterKey);
    QByteArray digest = QCryptographicHash::hash(mkBytes, QCryptographicHash::Sha256);
    MsvcStdString digestStr = QByteArray_toStdString(digest);
    moveAssignMsvcString(&m_essivSha256Key, &digestStr);
    destroyAndResetMsvcString(&digestStr);

    /* By-value MSVC ABI cleanup cho tham số masterKey (Ghidra 1851-1864) */
    destroyAndResetMsvcString(masterKey);
}

/* [VA: 0x140469180 | MOBILeditForensic.exe.c:732719 | FUN_140469180]
 * Reconstructed: filesystem_library::CFdeMtkBlockDecryptor::CFdeMtkBlockDecryptor
 * Original unit: BlockDecryptor.cpp
 * Evidence:      *this = filesystem_library::CFdeMtkBlockDecryptor::vftable;
 *                caller src/02:10962-10978 allocates 0x78 B and passes
 *                (param_2 = essivPrefix / hardware key prefix, param_3 = masterKey).
 * Layout init:
 *   +0x00 vftable           = CFdeMtkBlockDecryptor::vftable
 *   +0x08 m_sectorSize      = 0x200 (512 bytes)
 *   +0x10 m_mtkPartitionLba = 0
 *   +0x18 m_masterKey       = copy(masterKey [param_3]) via FUN_140293c50
 *   +0x38 m_essivSha256Key  = SHA-256(essivPrefix || masterKey) via QCryptographicHash::hash
 *   +0x58 m_extraBuffer     = empty SSO MsvcStdString (size = 0, cap = 0xF)
 *   Consumes/frees both by-value parameters `essivPrefix` and `masterKey`.
 */
CFdeMtkBlockDecryptor::CFdeMtkBlockDecryptor(MsvcStdString *essivPrefix,
                                             MsvcStdString *masterKey)
{
    m_sectorSize = 0x200ULL;                      /* +0x08: Ghidra param_1[1] = 0x200 */
    m_mtkPartitionLba = 0;                        /* +0x10: Ghidra param_1[2] = 0 */
    FUN_140293c50(&m_masterKey, masterKey);       /* +0x18: Ghidra FUN_140293c50(param_1 + 3, param_3) */

    initEmptyMsvcString(&m_essivSha256Key);       /* +0x38: Ghidra param_1[7..10] */
    initEmptyMsvcString(&m_extraBuffer);          /* +0x58: Ghidra param_1[0xb..0xe] */

    /* Nối essivPrefix || masterKey vào chuỗi tạm rồi băm SHA-256 làm khóa ESSIV
     * (Ghidra 1914-2027) */
    MsvcStdString combinedKey;
    initConcatMsvcString(&combinedKey, *essivPrefix, *masterKey);

    QByteArray combinedBytes = QByteArray_fromStdString(combinedKey);
    QByteArray digest = QCryptographicHash::hash(combinedBytes, QCryptographicHash::Sha256);
    MsvcStdString digestStr = QByteArray_toStdString(digest);
    moveAssignMsvcString(&m_essivSha256Key, &digestStr);

    destroyAndResetMsvcString(&digestStr);
    destroyAndResetMsvcString(&combinedKey);

    /* By-value MSVC ABI cleanup cho cả 2 tham số param_2 và param_3 (Ghidra 2028-2055) */
    destroyAndResetMsvcString(essivPrefix);
    destroyAndResetMsvcString(masterKey);
}

/* [VA: 0x140469540 | MOBILeditForensic.exe.c:732911 | FUN_140469540]
 * Reconstructed: filesystem_library::CBlockDecryptor::getSectorSize
 * Original unit: BlockDecryptor.cpp (VA neighborhood 0x140468df0..0x140469ac0)
 * Evidence:      reads uint64_t at this + 0x08 (CFdeBlockDecryptorLayout::sector_size).
 */
uint64_t CBlockDecryptor::getSectorSize() const
{
    return m_sectorSize;                          /* +0x08: Ghidra *(undefined8 *)(param_1 + 8) */
}

/* [VA: 0x140469550 | MOBILeditForensic.exe.c:732919 | FUN_140469550]
 * Reconstructed: filesystem_library::CFbeMetadataBlockDecryptor::decryptSector
 * Original unit: BlockDecryptor.cpp (EVIDENCE: QMessageLogger line 72 = 0x48!)
 * Role:          Decrypts a 4096-byte FBE metadata block in-place using AES-XTS
 *                (cipherMode = 2) with 16-byte little-endian tweak {sectorIndex, 0}.
 */
void CFbeMetadataBlockDecryptor::decryptSector(void *sectorBuf, uint64_t sectorIndex)
{
    /* 16-byte LE tweak: low 64 bits = sectorIndex, high 64 bits = 0
     * (Ghidra 2080, 2085: local_18 = param_3; local_10 = 0) */
    uint64_t tweak[2];
    tweak[0] = sectorIndex;
    tweak[1] = 0ULL;

    const char *keyPtr = msvcStringData(m_masterKey); /* +0x18 (SSO-resolved) */
    const longlong decryptedBytes = FUN_1405db000(
        2,
        sectorBuf,
        m_sectorSize,
        keyPtr,
        m_masterKey.size,
        sectorBuf,
        m_sectorSize,
        tweak,
        0);

    if (static_cast<uint64_t>(decryptedBytes) != m_sectorSize) {
        /* QMessageLogger — BlockDecryptor.cpp:72 (0x48), QtMsgType 2 */
        qWarning() << "Cannot decrypt block "
                   << QString::number(static_cast<int>(sectorIndex));
    }
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFdeBlockDecryptor::decryptSector (VA: 0x140469650)
 * Original Unit : BlockDecryptor.cpp
 * Source Line   : MOBILeditForensic.exe.c:732958
 * REA Evidence  : ev_12e6c4b4cb3ec6104c48f2466e7031b50fc82a3ec82defde86b208952d00c2af
 * Role          : Standard AOSP dm-crypt FDE sector decryptor (ESSIV-SHA256 with relative partition sector index)
 * ========================================================================== */
void CFdeBlockDecryptor::decryptSector(void *sectorBuf, uint64_t sectorIndex)
{
    /* Bước 1: Tạo khối 16 byte {sectorIndex (8B LE), 0 (8B)} trong MsvcStdString:
     * khởi tạo SSO 8 byte chứa sectorIndex rồi nối thêm 8 byte '\0' qua FUN_14030e3d0
     * (Ghidra 2138-2142). */
    MsvcStdString sectorPlainBlock;
    memcpy(sectorPlainBlock.u.inline_buf, &sectorIndex, sizeof(sectorIndex));
    memset(sectorPlainBlock.u.inline_buf + sizeof(sectorIndex), 0, 8);
    sectorPlainBlock.size = 8ULL;
    sectorPlainBlock.capacity = 0xFULL;
    FUN_14030e3d0(&sectorPlainBlock, 8ULL, 0ULL, 8ULL, '\0');

    /* Bước 2: Tính ESSIV IV = AES-ECB-Encrypt(key = m_essivSha256Key, in = sectorPlainBlock)
     * qua FUN_1403e88e0(mode = 0) với empty IV {0, 0} (Ghidra 2143-2159). */
    const SpanView emptyIvSpan = { nullptr, 0ULL };
    const SpanView essivKeySpan = {
        msvcStringData(m_essivSha256Key),         /* +0x38 */
        m_essivSha256Key.size                     /* +0x48 */
    };
    const SpanView sectorBlockSpan = {
        msvcStringData(sectorPlainBlock),
        sectorPlainBlock.size
    };

    MsvcStdString essivIv;
    FUN_1403e88e0(&essivIv, 0, &sectorBlockSpan, &essivKeySpan, &emptyIvSpan, 0);

    /* Bước 3: Giải mã sector tại chỗ bằng AES-CBC (cipherMode = 1) với m_masterKey (+0x18)
     * và IV vừa sinh (Ghidra 2160-2166). */
    const char *ivPtr = msvcStringData(essivIv);
    const char *keyPtr = msvcStringData(m_masterKey);
    const longlong decryptedBytes = FUN_1405db000(
        1,
        sectorBuf,
        m_sectorSize,
        keyPtr,
        m_masterKey.size,
        sectorBuf,
        m_sectorSize,
        ivPtr,
        0);

    if (static_cast<uint64_t>(decryptedBytes) != m_sectorSize) {
        /* QMessageLogger — BlockDecryptor.cpp:39 (0x27), QtMsgType 2 */
        qWarning() << "Cannot decrypt block "
                   << QString::number(static_cast<int>(sectorIndex));
    }

    /* Dọn dẹp buffer MsvcStdString tạm (Ghidra 2179-2202) */
    destroyAndResetMsvcString(&essivIv);
    destroyAndResetMsvcString(&sectorPlainBlock);
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFdeMtkBlockDecryptor::decryptSector (VA: 0x140469880)
 * Original Unit : BlockDecryptor.cpp
 * Source Line   : MOBILeditForensic.exe.c:733055
 * REA Evidence  : ev_c4d195917d8e27d9d0bc4e5c665fe542f62ea37512b2acc6a57490f4a57cb640
 * Role          : MediaTek FDE sector decryptor (adds physical partition start LBA offset self+0x10 to sector index for ESSIV-SHA256)
 * ========================================================================== */
void CFdeMtkBlockDecryptor::decryptSector(void *sectorBuf, uint64_t sectorIndex)
{
    /* Khác biệt duy nhất của MediaTek FDE: cộng physical partition start LBA
     * m_mtkPartitionLba (+0x10) vào relative sectorIndex trước khi tính ESSIV!
     * (Ghidra 2240: local_58 = *(longlong *)(param_1 + 0x10) + param_3) */
    const uint64_t physicalLba =
        static_cast<uint64_t>(m_mtkPartitionLba) + sectorIndex;

    MsvcStdString sectorPlainBlock;
    memcpy(sectorPlainBlock.u.inline_buf, &physicalLba, sizeof(physicalLba));
    memset(sectorPlainBlock.u.inline_buf + sizeof(physicalLba), 0, 8);
    sectorPlainBlock.size = 8ULL;
    sectorPlainBlock.capacity = 0xFULL;
    FUN_14030e3d0(&sectorPlainBlock, 8ULL, 0ULL, 8ULL, '\0');

    /* Tính ESSIV IV = AES-ECB-Encrypt(key = m_essivSha256Key, in = physicalLba || 0^8)
     * (Ghidra 2245-2261). */
    const SpanView emptyIvSpan = { nullptr, 0ULL };
    const SpanView essivKeySpan = {
        msvcStringData(m_essivSha256Key),         /* +0x38 */
        m_essivSha256Key.size                     /* +0x48 */
    };
    const SpanView sectorBlockSpan = {
        msvcStringData(sectorPlainBlock),
        sectorPlainBlock.size
    };

    MsvcStdString essivIv;
    FUN_1403e88e0(&essivIv, 0, &sectorBlockSpan, &essivKeySpan, &emptyIvSpan, 0);

    /* Giải mã sector tại chỗ bằng AES-CBC (cipherMode = 1); lưu ý khi lỗi logger
     * vẫn in relative `sectorIndex` (param_3), đúng nguyên bản Ghidra dòng 2274! */
    const char *ivPtr = msvcStringData(essivIv);
    const char *keyPtr = msvcStringData(m_masterKey);
    const longlong decryptedBytes = FUN_1405db000(
        1,
        sectorBuf,
        m_sectorSize,
        keyPtr,
        m_masterKey.size,
        sectorBuf,
        m_sectorSize,
        ivPtr,
        0);

    if (static_cast<uint64_t>(decryptedBytes) != m_sectorSize) {
        /* QMessageLogger — BlockDecryptor.cpp:58 (0x3a), QtMsgType 2 */
        qWarning() << "Cannot decrypt block "
                   << QString::number(static_cast<int>(sectorIndex));
    }

    /* Dọn dẹp buffer MsvcStdString tạm (Ghidra 2281-2304) */
    destroyAndResetMsvcString(&essivIv);
    destroyAndResetMsvcString(&sectorPlainBlock);
}

/* [VA: 0x140469ac0 | MOBILeditForensic.exe.c:733152 | FUN_140469ac0]
 * Reconstructed: filesystem_library::CBlockDecryptor::setPartitionByteOffset
 *                (used by CFdeMtkBlockDecryptor to set m_mtkPartitionLba at +0x10)
 * Original unit: BlockDecryptor.cpp (VA neighborhood immediately after 0x140469880)
 * Evidence:      *(uint64_t *)(this + 0x10) = byteOffset / *(uint64_t *)(this + 0x08).
 */
void CBlockDecryptor::setPartitionByteOffset(uint64_t byteOffset)
{
    m_mtkPartitionLba = static_cast<int64_t>(byteOffset / m_sectorSize);
}

} // namespace filesystem_library
