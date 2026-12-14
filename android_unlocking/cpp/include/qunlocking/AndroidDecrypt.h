/*
 * AndroidDecrypt.h
 * Reconstructed C++ — khai báo dùng chung cho đơn vị REE↔TEE orchestrator:
 *   - 7 lớp con CAndroidDecryptTee + CAndroidDecryptCommonTrustletsTee
 *     (symbol Ghidra: qunlocking::CAndroidDecrypt<Name>::vftable — xuất hiện
 *      trong các ctor FUN_1403e9280..FUN_1403e9b80 thuộc AndroidDecrypt.cpp)
 *   - CAndroidDecrypt          (REE orchestrator + 4-tier FBE state machine;
 *                               alias structs.h §7: AndroidDecrypt_initAndDetectTee =
 *                               FUN_1403ecf60, AndroidDecrypt_unlockFbeHierarchy =
 *                               FUN_1403efcc0)
 *   - CAndroidDecryptOperations (symbol Ghidra: qunlocking::CAndroidDecryptOperations::vftable,
 *                               ctor FUN_140448050 — AndroidDecryptOperations.cpp)
 * Original unit: qme\src\qunlocking\AndroidDecrypt.h (INFERRED — header riêng
 *   của agent cho 3 tệp output AndroidDecrypt.cpp / AndroidDecryptRee.cpp /
 *   AndroidDecryptOperations.cpp; lớp base CAndroidDecryptTee + vft slot map đã
 *   có trong qunlocking/android_decrypt_tee.h).
 * Style: xem ../STYLE_GUIDE.md (marker INFERRED / UNKNOWN / EVIDENCE).
 */
#ifndef MOBILEDIT_QUNLOCKING_ANDROID_DECRYPT_H
#define MOBILEDIT_QUNLOCKING_ANDROID_DECRYPT_H

#include "android_decrypt_tee.h"
#include "crypto_engine.h"

namespace qunlocking {

/* ============================================================================
 * Nhóm 1 — các lớp con CAndroidDecryptTee (ctor nằm trong AndroidDecrypt.cpp).
 * Tất cả ctor nhận 2 cặp shared_ptr (EngineRef-like: {object, controlBlock})
 * và move vào base CAndroidDecryptTee (+0x08/+0x10 và +0x18/+0x20) qua
 * FUN_1403e9870 (base ctor), rồi gán vftable riêng + zero/khởi tạo member.
 * Layout subclass theo structs.h §1B: size 0x38..0xA8 B.
 * ============================================================================ */

/* FUN_1403e9870 — base object memory prefix (+0x08..+0x27 = 2 shared_ptr pairs)
 * populated by CAndroidDecryptTee base ctor before subclass members at +0x28.
 * Kept in AndroidDecrypt.h so android_decrypt_tee.h remains a pure virtual
 * interface compatible with per-TEE .cpp local class layouts. */
class CAndroidDecryptTeeWithRefs : public CAndroidDecryptTee {
public:
    EngineRef m_baseRefA;                         /* +0x08..+0x17: pair #1 */
    EngineRef m_baseRefB;                         /* +0x18..+0x27: pair #2 (sizeof = 0x28) */
};

/* FUN_1403e9280 — base "common trustlets" (Kinibi/Teegris family).
 * Ghidra: gọi FUN_1403e9870 rồi gán vftable; zero +0x28..+0x50 (6 word).
 * sizeof object = 0x58. */
class CAndroidDecryptCommonTrustletsTee : public CAndroidDecryptTeeWithRefs {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptCommonTrustletsTee(EngineRef refA, EngineRef refB);
    uint64_t m_reserved0[6];                     /* +0x28..+0x57: zero-init */
};

/* FUN_1403e9380 — OP-TEE / Trusty / Beanpod (make_shared 0x60 B = 0x10 ctrl + 0x50 object). */
class CAndroidDecryptFuchsiaTee : public CAndroidDecryptTeeWithRefs {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptFuchsiaTee(EngineRef refA, EngineRef refB);
    void         *m_provider;                    /* +0x28: CFuchsiaKeymaster* */
    MsvcStdString m_gatekeeperKey;               /* +0x30..+0x4F: MsvcStdString */
};

/* FUN_1403e9480 — Trustonic Kinibi (make_shared 0xA8 B = 0x10 ctrl + 0x98 object).
 * Ghidra: gọi FUN_1403e9280 (CommonTrustletsTee) rồi gán vftable Kinibi;
 * 2 QByteArray rỗng tại +0x58/+0x60; SKeymasterParamsBlob (0x30 B) tại +0x68. */
class CAndroidDecryptKinibiTee : public CAndroidDecryptCommonTrustletsTee {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptKinibiTee(EngineRef refA, EngineRef refB);
    QByteArray m_kinibiBuf0;                     /* +0x58: QByteArray() */
    QByteArray m_kinibiBuf1;                     /* +0x60: QByteArray() */
    uint8_t    m_kmParamsBlob[0x30];             /* +0x68..+0x97: FUN_1403e95b0 kind=2 */
};

/* FUN_1403e9660 — MediaTek/Tencent Soter (make_shared 0x60 B = 0x10 ctrl + 0x50 object). */
class CAndroidDecryptSoterTee : public CAndroidDecryptTeeWithRefs {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptSoterTee(EngineRef refA, EngineRef refB);
    int64_t       m_soterSentinel;               /* +0x28: = -1 */
    MsvcStdString m_soterScratch;                /* +0x30..+0x4F: MsvcStdString rỗng */
};

/* FUN_1403e9760 — TrustKernel T6 (make_shared 0x70 B = 0x10 ctrl + 0x60 object). */
class CAndroidDecryptT6Tee : public CAndroidDecryptTeeWithRefs {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptT6Tee(EngineRef refA, EngineRef refB);
    MsvcStdString m_t6Scratch;                   /* +0x28..+0x47: MsvcStdString rỗng */
    uint64_t      m_t6Reserved[3];               /* +0x48..+0x5F: zero */
};

/* FUN_1403e9960 — Samsung Teegris (make_shared 0xA0 B = 0x10 ctrl + 0x90 object). */
class CAndroidDecryptTeegrisTee : public CAndroidDecryptCommonTrustletsTee {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptTeegrisTee(EngineRef refA, EngineRef refB);
    uint8_t    m_kmParamsBlob[0x30];             /* +0x58..+0x87: FUN_1403e95b0 kind=2 */
    QByteArray m_teegrisBuf;                     /* +0x88..+0x8F: QByteArray() */
};

/* FUN_1403e9a90 — Huawei Kirin TrustedCore (make_shared 0x38 B = 0x10 ctrl + 0x28 object). */
class CAndroidDecryptTrustedCoreTee : public CAndroidDecryptTeeWithRefs {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptTrustedCoreTee(EngineRef refA, EngineRef refB);
};

/* FUN_1403e9b80 — Unisoc/Spreadtrum TrustOS (make_shared 0x50 B = 0x10 ctrl + 0x40 object). */
class CAndroidDecryptUnisocTrustOsTee : public CAndroidDecryptTeeWithRefs {
public:
    static const CAndroidDecryptTeeVtbl vftable; /* EVIDENCE: Ghidra symbol */
    CAndroidDecryptUnisocTrustOsTee(EngineRef refA, EngineRef refB);
    uint64_t m_trustosReserved[3];               /* +0x28..+0x3F: zero */
};

/* ============================================================================
 * CAndroidDecryptOperations — runner operation keymaster (AndroidDecryptOperations.cpp).
 * EVIDENCE: ctor FUN_140448050 gán qunlocking::CAndroidDecryptOperations::vftable;
 *   +0x08/+0x10 = move từ param_2 (cặp shared_ptr #1);
 *   +0x18/+0x20 = move từ param_3 (cặp shared_ptr #2);
 *   nhả 2 cặp nguồn theo mẫu atomic _Uses/_Weak (releaseEngineRef).
 * ============================================================================ */
class CAndroidDecryptOperations {
public:
    static const CAndroidDecryptTeeVtbl vftable_placeholder; /* UNKNOWN: vft riêng */
    CAndroidDecryptOperations(EngineRef refA, EngineRef refB); /* FUN_140448050 */

    EngineRef m_engineRef;      /* +0x08: pair #1 (shared_ptr<CPhysicalCryptoEngine>) */
    EngineRef m_keystoreRef;    /* +0x18: pair #2 — UNKNOWN: ý nghĩa */
};

/* ============================================================================
 * CAndroidDecrypt — REE orchestrator (AndroidDecrypt.cpp).
 * EVIDENCE: alias structs.h §7 AndroidDecrypt_initAndDetectTee = FUN_1403ecf60,
 *   AndroidDecrypt_unlockFbeHierarchy = FUN_1403efcc0; FUN_1403ec3e0 đọc
 *   +0x18 (engine/keystore handle), +0x28/+0x30 (cặp shared_ptr, atomic refcount).
 * Layout đầy đủ: xem comment từng hàm trong AndroidDecrypt.cpp (INFERRED).
 * ============================================================================ */
class CAndroidDecrypt {
public:
    /* FUN_1403ecf60 — EVIDENCE: structs.h §7 alias AndroidDecrypt_initAndDetectTee */
    void *initAndDetectTee();
    /* FUN_1403efcc0 — EVIDENCE: structs.h §7 alias AndroidDecrypt_unlockFbeHierarchy */
    bool unlockFbeHierarchy();

    CPhysicalCryptoEngine *m_pEngine;    /* +0x18 — INFERRED từ FUN_1403ec3e0 */
    EngineRef              m_engineRef;   /* +0x28.. — INFERRED (atomic refcount pair) */
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_ANDROID_DECRYPT_H */
