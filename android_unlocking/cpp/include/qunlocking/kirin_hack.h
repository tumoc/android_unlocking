/*
 * kirin_hack.h
 * Reconstructed C++17 declarations for CKirinHack and CKirinFastbootHack.
 *
 * Original units:
 *   qme\src\qunlocking\KirinHack.h
 *   qme\src\qunlocking\KirinHack.cpp (0x1403dfa80..0x1403e7950, 0x141584650..0x141585b80)
 *   qme\src\qunlocking\KirinFastbootHack.cpp (0x14156e900..0x14156f370)
 */
#ifndef MOBILEDIT_QUNLOCKING_KIRIN_HACK_H
#define MOBILEDIT_QUNLOCKING_KIRIN_HACK_H

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/device_crypto_engine.h"

namespace qunlocking {

/* ============================================================================
 * SFunctionBounds
 * Represents a 64-bit packed [startOffset, endOffset) range in a firmware image
 * (Ghidra: uint64_t where low32 = startOffset, high32 = endOffset).
 * ============================================================================ */
struct SFunctionBounds {
    int32_t startOffset = -1;
    int32_t endOffset   = -1;

    constexpr bool isValid() const noexcept {
        return startOffset >= 0 && endOffset >= 0 && startOffset < endOffset;
    }

    constexpr uint64_t toPackedU64() const noexcept {
        return (static_cast<uint64_t>(static_cast<uint32_t>(endOffset)) << 32) |
               static_cast<uint64_t>(static_cast<uint32_t>(startOffset));
    }

    static constexpr SFunctionBounds fromPackedU64(uint64_t packed) noexcept {
        return SFunctionBounds{
            static_cast<int32_t>(static_cast<uint32_t>(packed & 0xFFFFFFFFULL)),
            static_cast<int32_t>(static_cast<uint32_t>(packed >> 32))
        };
    }
};

/* ============================================================================
 * SKirinImageAnalysisContext
 * Reconstructed from SImageContext (+0x00 initialized, +0x08 imageData,
 * +0x10 downloadAddr, +0x14 runtimeAddr, +0x18 functionBounds vector,
 * +0x30 functionsByName map, +0x38 operatorOffsets map).
 * ============================================================================ */
struct SKirinImageAnalysisContext {
    bool                                  isInitialized   = false; /* +0x00 */
    QByteArray                            imageBytes;              /* +0x08 */
    uint32_t                              downloadAddress = 0;     /* +0x10 */
    uint32_t                              runtimeAddress  = 0;     /* +0x14 */
    std::vector<SFunctionBounds>          functionRanges;          /* +0x18..+0x2F */
    std::map<std::string, SFunctionBounds> functionsByName;        /* +0x30 */
    std::map<std::string, int32_t>        operatorOffsets;         /* +0x38 */
};

/* ============================================================================
 * SKirinWorkflowContext
 * Reconstructed from kirin::CHackContext (0xC8 B: 3 action callback maps +
 * heap state holding 3 image buffers and 2 SKirinImageAnalysisContext instances).
 * ============================================================================ */
struct SKirinWorkflowState {
    QByteArray                 xloaderImage;    /* +0x00 */
    QByteArray                 uceImage;        /* +0x08 */
    QByteArray                 fastbootImage;   /* +0x10 */
    SKirinImageAnalysisContext fastbootContext; /* +0x18 */
    SKirinImageAnalysisContext xloaderContext;  /* +0x58 */
};

using KirinModifierFn = std::function<bool(uint32_t *inOutAddress, QByteArray *inOutData)>;
using KirinListenerFn = std::function<bool(const QByteArray &chunk, int *outRemainingBytes)>;
using KirinInvokerFn  = std::function<bool(uint32_t address, QByteArray *data)>;

struct SKirinWorkflowContext {
    std::map<std::string, KirinModifierFn> modifiers; /* +0x00..+0x3F */
    std::map<std::string, KirinListenerFn> listeners; /* +0x40..+0x7F */
    std::map<std::string, KirinInvokerFn>  invokers;  /* +0x80..+0xBF */
    std::unique_ptr<SKirinWorkflowState>   state;     /* +0xC0 */
};

/* ============================================================================
 * CKirinHack
 * Static & instance helpers for ARM64/Thumb little-endian instruction decoding,
 * firmware symbol resolution, CryptoCell DX_UTIL_CmacDeriveKey discovery,
 * and Fastboot command table dispatch relocation.
 * ============================================================================ */
class CKirinHack {
public:
    /* ---- Little-endian bit & alignment utilities ---- */

    /* [VA: 0x1403dfa80 | FUN_1403dfa80] — reads uint32 LE from non-null ptr */
    static uint32_t readLeU32Checked(const void *ptr);

    /* [VA: 0x1403dff30 | FUN_1403dff30] — converts 4-byte QByteArray to uint32 LE */
    static uint32_t byteArrayToU32Checked(const QByteArray &bytes);

    /* [VA: 0x1403e0090 & 0x1403e7630 | FUN_1403e0090 / FUN_1403e7630] —
     * validates 4-byte aligned ARM64 code slice [startOffset, endOffset). */
    static void validateArm64CodeRange(size_t totalSize, int32_t startOffset,
                                       int32_t endOffset);

    /* ---- ARM64 little-endian instruction decoders (ARMParser.h) ---- */

    /* FUN_1405e3dd0: ADD (immediate) — sf[31], sh[22], imm12[21:10], Rn[9:5], Rd[4:0] */
    static bool decodeArm64AddImm(uint32_t insn, uint32_t *outSf, uint32_t *outShift,
                                  uint32_t *outImm12, uint32_t *outRn, uint32_t *outRd) noexcept;

    /* FUN_1405e44b0: SUB (immediate) — sf[31], sh[22], imm12[21:10], Rn[9:5], Rd[4:0] */
    static bool decodeArm64SubImm(uint32_t insn, uint32_t *outSf, uint32_t *outShift,
                                  uint32_t *outImm12, uint32_t *outRn, uint32_t *outRd) noexcept;

    /* FUN_1405e4160: MOV (to/from SP, alias of ADD imm12==0, sh==0) */
    static bool decodeArm64MovSp(uint32_t insn, uint32_t *outSf,
                                 uint32_t *outRn, uint32_t *outRd) noexcept;

    /* FUN_1405e4290: MOVZ (wide immediate) — sf[31], hw[22:21], imm16[20:5], Rd[4:0] */
    static bool decodeArm64Movz(uint32_t insn, uint32_t *outSf, uint32_t *outHw,
                                uint32_t *outImm16, uint32_t *outRd) noexcept;

    /* FUN_1405e4420: STP/LDP (register pair) — opc[31:30], imm7[21:15], Rt2[14:10], Rn[9:5], Rt[4:0], L[22] */
    static bool decodeArm64LoadStorePair(uint32_t insn, uint32_t *outOpc, uint32_t *outImm7,
                                         uint32_t *outRt2, uint32_t *outRn, uint32_t *outRt,
                                         uint32_t *outIsLoad) noexcept;

    /* FUN_1405e3f00: BL (branch with link) — imm26[25:0] */
    static bool decodeArm64Bl(uint32_t insn, int32_t *outByteDisplacement = nullptr) noexcept;

    /* FUN_1405e3fc0: BLR (branch with link to register) — Rn[9:5] */
    static bool decodeArm64Blr(uint32_t insn, uint32_t *outRn) noexcept;

    /* ADRP (PC-relative page address) — Rd[4:0], signed page offset */
    static bool decodeArm64Adrp(uint32_t insn, uint32_t pcOffset,
                                uint32_t *outRd, uint64_t *outPageOffset) noexcept;

    /* LDR (literal, 32-bit or 64-bit PC-relative pool load) */
    static bool decodeArm64LdrLiteral(uint32_t insn, uint32_t pcOffset,
                                      uint32_t *outRt, int64_t *outTargetOffset) noexcept;

    /* ---- Function boundary & string reference scanners ---- */

    /* [VA: 0x1403dfd40 | FUN_1403dfd40] — scans ARM64 image for function prologues/epilogues */
    static std::vector<SFunctionBounds> scanArm64Functions(const QByteArray &image,
                                                           uint32_t startOffset = 0);

    /* Scans Thumb-2 xloader image for PUSH/POP function boundaries (FUN_1405e3860) */
    static std::vector<SFunctionBounds> scanThumbFunctions(const QByteArray &image,
                                                           uint32_t startOffset = 0);

    /* Checks if ARM64 function [bounds] references targetString via ADRP+ADD or LDR literal */
    static bool arm64FunctionReferencesString(const uint8_t *imageData, size_t imageSize,
                                              SFunctionBounds bounds,
                                              const std::string &targetString) noexcept;

    /* Checks if Thumb-2 function [bounds] references targetString via LDR literal / ADR (FUN_1405e4640) */
    static bool thumbFunctionReferencesString(const uint8_t *imageData, size_t imageSize,
                                              SFunctionBounds bounds,
                                              const std::string &targetString) noexcept;

    /* [VA: 0x1403e1290 | FUN_1403e1290] — locates function matching any string-set candidate */
    static bool findFunctionByStringSets(
        SKirinImageAnalysisContext *ctx,
        const QString &functionName,
        const std::vector<std::vector<std::string>> &candidateStringSets,
        bool isThumbMode = false);

    /* [VA: 0x1403e7050 | FUN_1403e7050] — matches ARM64 instruction signature of
     * ARM CryptoCell DX_UTIL_CmacDeriveKey (SUB SP,#0x210/#0x250; STP X29,X30; MOV X29,SP;
     * ADD X0,X29,#0x40; MOV W1,#0x20C; MOV W2,#0x100; BL ...). */
    static bool matchCryptoCellCmacDeriveKey(const uint8_t *imageData, size_t imageSize,
                                             SFunctionBounds bounds);

    /* [VA: 0x1403e59d0 | FUN_1403e59d0] — scans all discovered fastboot functions for
     * DX_UTIL_CmacDeriveKey, logging exact Found / not found diagnostic messages. */
    static SFunctionBounds locateCryptoCellCmacDeriveKey(
        const SKirinImageAnalysisContext &ctx);

    /* [VA: 0x1403e5b50 | FUN_1403e5b50] — locates fastboot command operator registration
     * entry (e.g. "storage", "rescue" -> "getvar:" prefix table). */
    static bool locateFastbootOperator(SKirinImageAnalysisContext *ctx,
                                       const QString &operatorName);

    /* ---- Bootloader context initializers & modifiers ---- */

    /* [VA: 0x1403e2280 | FUN_1403e2280] — analyzes fastboot image: locates
     * "storage"/"rescue" operators, "hisi_get_lock_state", "usbcmd_upload_memory_func",
     * "__storage_read", "get_rescue_version", "oem_check_root_info", and
     * "DX_UTIL_CmacDeriveKey". */
    static bool initializeFastbootContext(SKirinImageAnalysisContext *ctx,
                                          uint32_t downloadAddr,
                                          const QByteArray &runtimeAddrBytes);

    /* [VA: 0x1403e32c0 | FUN_1403e32c0] — analyzes xloader image: locates
     * "load_fastboot" and "verify_fastboot". */
    static bool initializeXloaderContext(SKirinImageAnalysisContext *ctx,
                                         uint32_t downloadAddr,
                                         const QByteArray &runtimeAddrBytes);

    /* [VA: 0x1403e1da0 | FUN_1403e1da0] — adds function start offset to *inOutAddress */
    static bool applyFunctionStartAddress(const SKirinImageAnalysisContext &ctx,
                                          const QString &functionName,
                                          uint32_t *inOutAddress);

    /* [VA: 0x1403e1760 | FUN_1403e1760] — locates BLR inside hisi_get_lock_state */
    static bool applyDisableVerifiedBoot(const SKirinImageAnalysisContext &ctx,
                                         uint32_t *inOutAddress);

    /* [VA: 0x1403e1f50 | FUN_1403e1f50] — redirects fastboot operator entry to
     * relocated oem_check_root_info handler */
    static bool applyFastbootOperatorHook(const SKirinImageAnalysisContext &ctx,
                                          const QString &operatorName,
                                          uint32_t *inOutAddress,
                                          QByteArray *inOutPointerBytes);

    /* [VA: 0x1403e14b0 | FUN_1403e14b0] — relocates 64-bit placeholder slot
     * (0x4E534C504D430000ULL | index) in handler trailer to runtime VA */
    static bool relocateHandlerSymbolSlot(const SKirinImageAnalysisContext &ctx,
                                          QByteArray *trailerBytes,
                                          const QString &functionName,
                                          uint16_t slotIndex);

    /* [VA: 0x1403e1a40 | FUN_1403e1a40] — relocates "__storage_read",
     * "usbcmd_upload_memory_func", and "DX_UTIL_CmacDeriveKey" in 24-byte trailer
     * and resolves injection target at oem_check_root_info */
    static bool prepareFastbootCommandHandler(const SKirinImageAnalysisContext &ctx,
                                              uint32_t *inOutAddress,
                                              QByteArray *inOutPayload);

    /* [VA: 0x1403e74e0 & 0x1403e76d0 & 0x1403e57c0] — HiSilicon VRL secure-boot
     * header parser & SHA-256 payload verifier */
    static QByteArray extractVrlCertSection(QByteArray *inOutHeader,
                                            const char *expectedName = nullptr);
    static bool verifyVrlProtectedImage(QByteArray *inOutCombinedImage,
                                        const char *expectedName,
                                        bool enforceHashMatch = true);
    static QByteArray attachVrlHeaderFromPartition(const QByteArray &rawImage,
                                                   const char *expectedName,
                                                   const QByteArray &vrlPartition);

    /* [VA: 0x1403e0470 & 0x1403e6040] — populates SKirinWorkflowContext with all
     * standard Kirin modifiers, listeners, and invokers */
    static bool buildWorkflowContext(SKirinWorkflowContext *outCtx,
                                     bool isNormalBootMode);
};

/* ============================================================================
 * CKirinFastbootHack
 * Chipset profile & Fastboot RAM patch / rescue recovery orchestrator.
 * Reconstructed from KirinFastbootHack.cpp (0x140398c70..0x14039a500 &
 * high-VA exception/filter helpers 0x14156e900..0x14156f360).
 * ============================================================================ */
class CKirinFastbootHack {
public:
    enum class EActionType : int32_t {
        ReadFromDevice = 0,
        WriteToDevice  = 1,
        InvokeLocal    = 2
    };

    struct SFlashableImage {
        EActionType action = EActionType::WriteToDevice; /* +0x00 */
        QByteArray  data;                                /* +0x08 */
        uint32_t    address = 0;                         /* +0x10 */
        QString     handlerName;                         /* +0x18 */
    };

    struct SAndroidBuildVersion {
        int32_t major = 0;
        int32_t minor = 0;
        int32_t patch = 0;
        int32_t build = 0;
    };

    explicit CKirinFastbootHack(
        std::shared_ptr<ISerialOrFastbootTransport> transport = nullptr);

    void setTransport(std::shared_ptr<ISerialOrFastbootTransport> transport) noexcept {
        m_transport = std::move(transport);
    }

    std::shared_ptr<ISerialOrFastbootTransport> transport() const noexcept {
        return m_transport;
    }

    /* Queries "oem get-build-number" / "oem oeminforead-ANDROID_VERSION" */
    SAndroidBuildVersion queryBuildVersion() const;

    /* Triggers "getvar:rescue_enter_recovery" via Fastboot transport */
    bool enterRescueRecovery() const;

    /* Reads partition via hooked "getvar:storage:<partitionName>" or 0x1000 command */
    QByteArray readPartitionViaHook(const QString &partitionName,
                                    uint64_t maxBytes = 0x400000ULL) const;

    /* Reads kernel + vrl + recovery_vendor for rescue recovery boot */
    bool readPartitionsForRescueRecovery(QByteArray *outRecoveryVendor,
                                         QByteArray *outKernel) const;

    /* Stages custom ramdisk, vendor, and kernel and boots rescue recovery */
    bool bootCustomRescueRecovery(const QByteArray &ramdisk,
                                  const QByteArray &recoveryVendor,
                                  const QByteArray &kernel) const;

    /* [VA: 0x14156ed40 | FUN_14156ed40] — checks if Fastboot error response is
     * "Command not allowed" (error code 0x0D) */
    static bool isDisallowedCommandResponse(int errorCode,
                                            const QByteArray &responseBytes) noexcept;

private:
    std::shared_ptr<ISerialOrFastbootTransport> m_transport;
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_KIRIN_HACK_H */
