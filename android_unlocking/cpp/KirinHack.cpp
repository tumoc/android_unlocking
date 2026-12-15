/*
 * KirinHack.cpp
 * Reconstructed C++17 implementation for CKirinHack (ARM64/Thumb instruction
 * decoders, firmware function & string scanners, CryptoCell DX_UTIL_CmacDeriveKey
 * locator, Fastboot command table analyzer, and HiSilicon VRL header parser).
 *
 * Original units:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\KirinHack.cpp
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\KirinHack.h
 * Carved source:
 *   ../src/13_soc_hardware_key_manager_and_kirin.c (0x1403dece0..0x1403e7950,
 *   0x14157c730..0x14157cfb0, 0x141584650..0x141585b80)
 *
 * VA Ledger (100% accounted):
 *   Domain functions reconstructed below:
 *     - 0x1403dfa80 (FUN_1403dfa80): CKirinHack::readLeU32Checked
 *     - 0x1403dfc80 (FUN_1403dfc80): matchFirstFunctionByPredicates (folded into findFunctionByStringSets)
 *     - 0x1403dfd40 (FUN_1403dfd40): CKirinHack::scanArm64Functions / scanThumbFunctions
 *     - 0x1403dfe70 (FUN_1403dfe70): SImageStringScanner init (folded into findFunctionByStringSets)
 *     - 0x1403dff30 (FUN_1403dff30): CKirinHack::byteArrayToU32Checked
 *     - 0x1403e0090 (FUN_1403e0090): CKirinHack::validateArm64CodeRange (ctor)
 *     - 0x1403e0470 (FUN_1403e0470): SKirinWorkflowContext default ctor (folded into buildWorkflowContext)
 *     - 0x1403e1290 (FUN_1403e1290): CKirinHack::findFunctionByStringSets
 *     - 0x1403e14b0 (FUN_1403e14b0): CKirinHack::relocateHandlerSymbolSlot
 *     - 0x1403e1760 (FUN_1403e1760): CKirinHack::applyDisableVerifiedBoot
 *     - 0x1403e1a40 (FUN_1403e1a40): CKirinHack::prepareFastbootCommandHandler
 *     - 0x1403e1da0 (FUN_1403e1da0): CKirinHack::applyFunctionStartAddress
 *     - 0x1403e1f50 (FUN_1403e1f50): CKirinHack::applyFastbootOperatorHook
 *     - 0x1403e2280 (FUN_1403e2280): CKirinHack::initializeFastbootContext
 *     - 0x1403e32c0 (FUN_1403e32c0): CKirinHack::initializeXloaderContext
 *     - 0x1403e44e0 (FUN_1403e44e0): deviceImageListener lambda body
 *     - 0x1403e4570..0x1403e45f0   : std::function invoke thunks for 9 workflow callbacks
 *     - 0x1403e57c0 (FUN_1403e57c0): CKirinHack::attachVrlHeaderFromPartition
 *     - 0x1403e59d0 (FUN_1403e59d0): CKirinHack::locateCryptoCellCmacDeriveKey
 *     - 0x1403e5b50 (FUN_1403e5b50): CKirinHack::locateFastbootOperator
 *     - 0x1403e6040 (FUN_1403e6040): CKirinHack::buildWorkflowContext
 *     - 0x1403e7050 (FUN_1403e7050): CKirinHack::matchCryptoCellCmacDeriveKey
 *     - 0x1403e74e0 (FUN_1403e74e0): CKirinHack::extractVrlCertSection
 *     - 0x1403e7630 (FUN_1403e7630): CKirinHack::validateArm64CodeRange (alignment guard)
 *     - 0x1403e76d0 (FUN_1403e76d0): CKirinHack::verifyVrlProtectedImage
 *     - 0x1403e7940 (FUN_1403e7940): CKirinHack::thumbFunctionReferencesString adapter
 *   Folded STL / Qt container / std::function / EH unwind thunks:
 *     - 0x1403dece0..0x1403dfa70: unique_ptr/vector/unordered_map internal helpers
 *     - 0x1403dfad0..0x1403dfc70: std::fill bucket initializers
 *     - 0x1403e0120..0x1403e1280: vector/unordered_map/QHash copy/move/dtor/detach helpers
 *     - 0x1403e3e40..0x1403e44d0: bucket resize & std::_Func_impl_no_alloc clone/delete vtable slots
 *     - 0x1403e4610..0x1403e57b0: unordered_map rehash/erase & lambda RTTI type-info getters
 *     - 0x1403e5950..0x1403e5990, 0x1403e5f20..0x1403e5fb0: QHash node copy & findNode helpers
 *     - 0x14157c730..0x14157cfb0: KirinHack.h catch/rethrow & invalid callback exception thunks
 *     - 0x141584650..0x141585b70: KirinHack.cpp / ARMParser.h MSVC catch & EH vector unwind thunks
 */

#include "qunlocking/kirin_hack.h"
#include "../include/android_unlocking_structs.h"

#include <cstring>
#include <stdexcept>

namespace qunlocking {

namespace {

inline uint16_t readLe16Unchecked(const uint8_t *p) noexcept {
    uint16_t v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

inline uint32_t readLe32Unchecked(const uint8_t *p) noexcept {
    uint32_t v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

inline int byteArrayIndexOf(const QByteArray &haystack,
                            const void *needleData,
                            int needleLen,
                            int fromOffset = 0) noexcept {
    if (!needleData || needleLen < 0 || fromOffset < 0) {
        return -1;
    }
    const int hayLen = haystack.size();
    if (needleLen == 0) {
        return (fromOffset <= hayLen) ? fromOffset : -1;
    }
    if (fromOffset + needleLen > hayLen) {
        return -1;
    }
    const char *h = haystack.constData();
    for (int i = fromOffset; i + needleLen <= hayLen; ++i) {
        if (std::memcmp(h + i, needleData, static_cast<size_t>(needleLen)) == 0) {
            return i;
        }
    }
    return -1;
}

} // namespace

/* ============================================================================
 * Little-Endian Bit & Alignment Guards
 * ============================================================================ */

/* [VA: 0x1403dfa80 | MOBILeditForensic.exe.c:629052 | FUN_1403dfa80]
 * Reconstructed: qunlocking::CKirinHack::readLeU32Checked
 * Original unit: KirinHack.cpp
 */
uint32_t CKirinHack::readLeU32Checked(const void *ptr) {
    if (ptr == nullptr) {
        throw std::runtime_error("Cannot bitConstruct from null");
    }
    uint32_t val = 0;
    std::memcpy(&val, ptr, sizeof(val));
    return val;
}

/* [VA: 0x1403dff30 | MOBILeditForensic.exe.c:629299 | FUN_1403dff30]
 * Reconstructed: qunlocking::CKirinHack::byteArrayToU32Checked
 * Original unit: KirinHack.cpp
 */
uint32_t CKirinHack::byteArrayToU32Checked(const QByteArray &bytes) {
    if (bytes.size() == 4) {
        return readLeU32Checked(bytes.constData());
    }
    QString errMsg = QString::fromLatin1(
                         "Cannot convert QByteArray to integer: size %1, expected %2")
                         .arg(static_cast<int64_t>(bytes.size()))
                         .arg(static_cast<int64_t>(4));
    throw std::runtime_error(errMsg.toUtf8().constData());
}

/* [VA: 0x1403e0090 | MOBILeditForensic.exe.c:629339 | FUN_1403e0090]
 * [VA: 0x1403e7630 | MOBILeditForensic.exe.c:634392 | FUN_1403e7630]
 * Reconstructed: qunlocking::CKirinHack::validateArm64CodeRange
 * Original unit: KirinHack.cpp / ARMParser.h
 */
void CKirinHack::validateArm64CodeRange(size_t totalSize,
                                        int32_t startOffset,
                                        int32_t /*endOffset*/) {
    if (totalSize >= 0x80000000ULL) {
        throw std::runtime_error("Unexpectedly large code");
    }
    if (startOffset < 0) {
        throw std::runtime_error("Machine code position cannot be negative");
    }
    if ((static_cast<uint32_t>(startOffset) & 3U) != 0U) {
        throw std::runtime_error("Machine code position has to be aligned");
    }
}

/* ============================================================================
 * ARM64 Little-Endian Instruction Decoders (ARMParser.h)
 * ============================================================================ */

bool CKirinHack::decodeArm64AddImm(uint32_t insn, uint32_t *outSf, uint32_t *outShift,
                                   uint32_t *outImm12, uint32_t *outRn,
                                   uint32_t *outRd) noexcept {
    if ((insn & 0x7F800000U) != 0x11000000U) {
        return false;
    }
    if (outSf)    *outSf    = (insn >> 31) & 1U;
    if (outShift) *outShift = (insn >> 22) & 1U;
    if (outImm12) *outImm12 = (insn >> 10) & 0xFFFU;
    if (outRn)    *outRn    = (insn >> 5)  & 0x1FU;
    if (outRd)    *outRd    = insn & 0x1FU;
    return true;
}

bool CKirinHack::decodeArm64SubImm(uint32_t insn, uint32_t *outSf, uint32_t *outShift,
                                   uint32_t *outImm12, uint32_t *outRn,
                                   uint32_t *outRd) noexcept {
    if ((insn & 0x7F800000U) != 0x51000000U) {
        return false;
    }
    if (outSf)    *outSf    = (insn >> 31) & 1U;
    if (outShift) *outShift = (insn >> 22) & 1U;
    if (outImm12) *outImm12 = (insn >> 10) & 0xFFFU;
    if (outRn)    *outRn    = (insn >> 5)  & 0x1FU;
    if (outRd)    *outRd    = insn & 0x1FU;
    return true;
}

bool CKirinHack::decodeArm64MovSp(uint32_t insn, uint32_t *outSf,
                                  uint32_t *outRn, uint32_t *outRd) noexcept {
    if ((insn & 0x7F800000U) != 0x11000000U) {
        return false;
    }
    if (((insn >> 22) & 1U) != 0U || (insn & 0x003FFC00U) != 0U) {
        return false;
    }
    if (outSf) *outSf = (insn >> 31) & 1U;
    if (outRn) *outRn = (insn >> 5)  & 0x1FU;
    if (outRd) *outRd = insn & 0x1FU;
    return true;
}

bool CKirinHack::decodeArm64Movz(uint32_t insn, uint32_t *outSf, uint32_t *outHw,
                                 uint32_t *outImm16, uint32_t *outRd) noexcept {
    if ((insn & 0x7F800000U) != 0x52800000U) {
        return false;
    }
    if (outSf)    *outSf    = (insn >> 31) & 1U;
    if (outHw)    *outHw    = (insn >> 21) & 3U;
    if (outImm16) *outImm16 = (insn >> 5)  & 0xFFFFU;
    if (outRd)    *outRd    = insn & 0x1FU;
    return true;
}

bool CKirinHack::decodeArm64LoadStorePair(uint32_t insn, uint32_t *outOpc,
                                          uint32_t *outImm7, uint32_t *outRt2,
                                          uint32_t *outRn, uint32_t *outRt,
                                          uint32_t *outIsLoad) noexcept {
    if ((insn & 0x7E400000U) != 0x28000000U) {
        return false;
    }
    if (outOpc)    *outOpc    = (insn >> 30) & 3U;
    if (outImm7)   *outImm7   = (insn >> 15) & 0x7FU;
    if (outRt2)    *outRt2    = (insn >> 10) & 0x1FU;
    if (outRn)     *outRn     = (insn >> 5)  & 0x1FU;
    if (outRt)     *outRt     = insn & 0x1FU;
    if (outIsLoad) *outIsLoad = (insn >> 23) & 1U; /* Ghidra bit 23 = pre-index/offset variant */
    return true;
}

bool CKirinHack::decodeArm64Bl(uint32_t insn, int32_t *outByteDisplacement) noexcept {
    if ((insn & 0xFC000000U) != 0x94000000U) {
        return false;
    }
    if (outByteDisplacement) {
        int32_t imm26 = static_cast<int32_t>(insn & 0x03FFFFFFU);
        if ((imm26 & 0x02000000) != 0) {
            imm26 |= static_cast<int32_t>(0xFC000000U);
        }
        *outByteDisplacement = imm26 * 4;
    }
    return true;
}

bool CKirinHack::decodeArm64Blr(uint32_t insn, uint32_t *outRn) noexcept {
    if ((insn & 0xFFFFFC1FU) != 0xD63F0000U) {
        return false;
    }
    if (outRn) {
        *outRn = (insn >> 5) & 0x1FU;
    }
    return true;
}

bool CKirinHack::decodeArm64Adrp(uint32_t insn, uint32_t pcOffset,
                                 uint32_t *outRd, uint64_t *outPageOffset) noexcept {
    if ((insn & 0x9F000000U) != 0x90000000U) {
        return false;
    }
    const uint32_t immlo = (insn >> 29) & 3U;
    const uint32_t immhi = (insn >> 5) & 0x7FFFFU;
    int32_t imm21 = static_cast<int32_t>((immhi << 2) | immlo);
    if ((imm21 & 0x00100000) != 0) {
        imm21 |= static_cast<int32_t>(0xFFE00000U);
    }
    const int64_t basePage = static_cast<int64_t>(pcOffset & 0xFFFFF000U);
    const int64_t targetPage = basePage + (static_cast<int64_t>(imm21) << 12);
    if (outRd) {
        *outRd = insn & 0x1FU;
    }
    if (outPageOffset) {
        *outPageOffset = static_cast<uint64_t>(targetPage);
    }
    return true;
}

bool CKirinHack::decodeArm64LdrLiteral(uint32_t insn, uint32_t pcOffset,
                                       uint32_t *outRt, int64_t *outTargetOffset) noexcept {
    /* LDR Wt/Xt, label: opc[31:30] in {00, 01}, bits [29:24] == 011000 (0x18000000) */
    if ((insn & 0xBF000000U) != 0x18000000U) {
        return false;
    }
    int32_t imm19 = static_cast<int32_t>((insn >> 5) & 0x7FFFFU);
    if ((imm19 & 0x00040000) != 0) {
        imm19 |= static_cast<int32_t>(0xFFF80000U);
    }
    if (outRt) {
        *outRt = insn & 0x1FU;
    }
    if (outTargetOffset) {
        *outTargetOffset = static_cast<int64_t>(pcOffset) + static_cast<int64_t>(imm19) * 4;
    }
    return true;
}

/* ============================================================================
 * Function Boundary & String Reference Scanners
 * ============================================================================ */

/* [VA: 0x1403dfd40 | MOBILeditForensic.exe.c:629198 | FUN_1403dfd40]
 * Reconstructed: qunlocking::CKirinHack::scanArm64Functions
 * Original unit: KirinHack.cpp / ARMParser.h (paired with FUN_1405e34b0)
 *
 * Scans an ARM64 binary image for standard frame-pointer prologues (STP X29, X30, [SP, ...])
 * and terminator branches (B / BLR / BR / RET) to partition the image into
 * `[startOffset, endOffset)` function spans.
 */
std::vector<SFunctionBounds> CKirinHack::scanArm64Functions(const QByteArray &image,
                                                            uint32_t startOffset) {
    std::vector<SFunctionBounds> funcs;
    const int totalLen = image.size();
    if (totalLen < 8 || static_cast<int>(startOffset) >= totalLen) {
        return funcs;
    }

    const auto *code = reinterpret_cast<const uint8_t *>(image.constData());
    uint32_t cursor = startOffset & ~3U;

    auto isPrologueStpFpLr = [](uint32_t insn) noexcept -> bool {
        /* STP X29, X30, [SP, #imm] or SUB SP, SP, #imm followed by STP X29, X30, [SP, #imm] */
        return (insn & 0x7E400000U) == 0x28000000U &&
               (insn & 0x1FU) == 29U &&
               ((insn >> 10) & 0x1FU) == 30U &&
               ((insn >> 5) & 0x1FU) == 31U;
    };

    auto isTerminatorBranch = [](uint32_t insn) noexcept -> bool {
        /* Unconditional B (0x14000000), BR (0xD61F0000), BLR (0xD63F0000), RET (0xD65F0000) */
        if ((insn & 0xFC000000U) == 0x14000000U) {
            return true;
        }
        const uint32_t masked = insn & 0xFFFFFC1FU;
        return masked == 0xD61F0000U || masked == 0xD63F0000U || masked == 0xD65F0000U;
    };

    int32_t currentStart = -1;
    while (static_cast<int>(cursor + 4U) <= totalLen) {
        const uint32_t insn = readLe32Unchecked(code + cursor);
        if (isPrologueStpFpLr(insn)) {
            int32_t candidateStart = static_cast<int32_t>(cursor);
            /* If preceded immediately by SUB SP, SP, #imm (like DX_UTIL_CmacDeriveKey!),
             * include the SUB SP instruction as the true function start. */
            if (cursor >= 4U) {
                const uint32_t prevInsn = readLe32Unchecked(code + cursor - 4U);
                uint32_t sf = 0, rn = 0, rd = 0;
                if (decodeArm64SubImm(prevInsn, &sf, nullptr, nullptr, &rn, &rd) &&
                    sf == 1U && rn == 31U && rd == 31U) {
                    candidateStart = static_cast<int32_t>(cursor - 4U);
                }
            }

            if (currentStart == -1) {
                currentStart = candidateStart;
            } else if (candidateStart > currentStart) {
                /* Walk backward from candidateStart to the last terminator instruction
                 * (matches FUN_1405e34b0 lines 992068..992100). */
                int32_t endPos = candidateStart;
                for (int32_t back = candidateStart - 4; back > currentStart; back -= 4) {
                    if (isTerminatorBranch(readLe32Unchecked(code + back))) {
                        endPos = back + 4;
                        break;
                    }
                }
                funcs.push_back(SFunctionBounds{currentStart, endPos});
                currentStart = candidateStart;
            }
        }
        cursor += 4U;
    }

    if (currentStart != -1 && currentStart < totalLen) {
        int32_t endPos = totalLen & ~3;
        for (int32_t back = endPos - 4; back > currentStart; back -= 4) {
            if (isTerminatorBranch(readLe32Unchecked(code + back))) {
                endPos = back + 4;
                break;
            }
        }
        if (endPos > currentStart) {
            funcs.push_back(SFunctionBounds{currentStart, endPos});
        }
    }

    return funcs;
}

std::vector<SFunctionBounds> CKirinHack::scanThumbFunctions(const QByteArray &image,
                                                            uint32_t startOffset) {
    /* Reconstructed from FUN_1405e3860: Thumb-2 PUSH {.., LR} (0xB5xx or 0xE92D)
     * to next PUSH prologue boundary. */
    std::vector<SFunctionBounds> funcs;
    const int totalLen = image.size();
    if (totalLen < 4 || static_cast<int>(startOffset) >= totalLen) {
        return funcs;
    }

    const auto *code = reinterpret_cast<const uint8_t *>(image.constData());
    uint32_t cursor = startOffset & ~1U;
    int32_t currentStart = -1;

    while (static_cast<int>(cursor + 2U) <= totalLen) {
        const uint16_t hw = readLe16Unchecked(code + cursor);
        const bool isPush = ((hw & 0xFE00U) == 0xB400U && ((hw >> 8) & 1U) != 0U) ||
                            (hw == 0xE92DU);
        if (isPush) {
            if (currentStart != -1 && static_cast<int32_t>(cursor) > currentStart) {
                funcs.push_back(SFunctionBounds{currentStart, static_cast<int32_t>(cursor)});
            }
            currentStart = static_cast<int32_t>(cursor);
        }

        const bool is32BitThumb = static_cast<uint16_t>((hw >> 11) - 0x1DU) < 3U;
        if (is32BitThumb && static_cast<int>(cursor + 4U) <= totalLen) {
            cursor += 4U;
        } else {
            cursor += 2U;
        }
    }

    if (currentStart != -1 && currentStart < totalLen) {
        funcs.push_back(SFunctionBounds{currentStart, totalLen & ~1});
    }
    return funcs;
}

bool CKirinHack::arm64FunctionReferencesString(const uint8_t *imageData,
                                               size_t imageSize,
                                               SFunctionBounds bounds,
                                               const std::string &targetString) noexcept {
    /* Reconstructed from FUN_1405e2bf0 / LAB_1403e7950:
     * Scans [bounds.startOffset, bounds.endOffset) for ADRP Xd, page followed within
     * 0x2C bytes by ADD Xd, Xd, #imm (or direct match at page) pointing to targetString. */
    if (!imageData || !bounds.isValid() ||
        static_cast<size_t>(bounds.endOffset) > imageSize) {
        return false;
    }

    const size_t strLen = targetString.size();
    for (int32_t pc = bounds.startOffset; pc + 4 <= bounds.endOffset; pc += 4) {
        const uint32_t insn = readLe32Unchecked(imageData + pc);

        uint32_t adrpRd = 0;
        uint64_t pageOff = 0;
        if (decodeArm64Adrp(insn, static_cast<uint32_t>(pc), &adrpRd, &pageOff)) {
            const int32_t windowEnd = (pc + 0x2C < bounds.endOffset)
                ? (pc + 0x2C)
                : bounds.endOffset;
            uint64_t runningAddr = pageOff;

            for (int32_t subPc = pc + 4; subPc + 4 <= windowEnd; subPc += 4) {
                if (runningAddr + strLen <= imageSize) {
                    if (strLen == 0 ||
                        std::memcmp(imageData + runningAddr,
                                    targetString.data(), strLen) == 0) {
                        return true;
                    }
                }

                const uint32_t nextInsn = readLe32Unchecked(imageData + subPc);
                uint32_t addShift = 0, addImm12 = 0, addRn = 0, addRd = 0;
                if (!decodeArm64AddImm(nextInsn, nullptr, &addShift, &addImm12,
                                       &addRn, &addRd)) {
                    if ((nextInsn & 0x1FU) == adrpRd) {
                        break;
                    }
                    continue;
                }
                const uint32_t addDelta = (addShift != 0U) ? (addImm12 << 12) : addImm12;
                if (addRn == adrpRd) {
                    runningAddr += addDelta;
                    if (runningAddr + strLen <= imageSize &&
                        (strLen == 0 ||
                         std::memcmp(imageData + runningAddr,
                                     targetString.data(), strLen) == 0)) {
                        return true;
                    }
                }
                if (addRd == adrpRd && addRn != adrpRd) {
                    break;
                }
            }
        }

        /* Also support PC-relative LDR literal string pool references */
        int64_t litOff = 0;
        if (decodeArm64LdrLiteral(insn, static_cast<uint32_t>(pc), nullptr, &litOff)) {
            if (litOff >= 0 && static_cast<size_t>(litOff) + strLen <= imageSize) {
                if (strLen == 0 ||
                    std::memcmp(imageData + litOff, targetString.data(), strLen) == 0) {
                    return true;
                }
            }
        }
    }

    return false;
}

/* [VA: 0x1403e7940 | MOBILeditForensic.exe.c:634505 | FUN_1403e7940]
 * Reconstructed: qunlocking::CKirinHack::thumbFunctionReferencesString
 * Original unit: KirinHack.cpp / ARMParser.h (paired with FUN_1405e4640 / FUN_1405e2e30)
 */
bool CKirinHack::thumbFunctionReferencesString(const uint8_t *imageData,
                                               size_t imageSize,
                                               SFunctionBounds bounds,
                                               const std::string &targetString) noexcept {
    if (!imageData || !bounds.isValid() ||
        static_cast<size_t>(bounds.endOffset) > imageSize) {
        return false;
    }

    const size_t strLen = targetString.size();
    int32_t pc = bounds.startOffset;
    while (pc + 2 <= bounds.endOffset) {
        const uint16_t hw = readLe16Unchecked(imageData + pc);
        const bool is32Bit = static_cast<uint16_t>((hw >> 11) - 0x1DU) < 3U;

        /* 16-bit Thumb LDR Rt, [PC, #imm8*4] (opcode 01001xxx = 0x4800..0x4FFF) */
        if (!is32Bit && (hw & 0xF800U) == 0x4800U) {
            const uint32_t poolOff = (static_cast<uint32_t>(pc + 4) & ~3U) +
                                     static_cast<uint32_t>(hw & 0xFFU) * 4U;
            if (poolOff + 4U <= imageSize) {
                const uint32_t relVal = readLe32Unchecked(imageData + poolOff);
                /* Check both PIC ADD Rt, PC (+pc+4 / +pc+6) and direct offset */
                if (static_cast<size_t>(relVal) + strLen <= imageSize &&
                    std::memcmp(imageData + relVal, targetString.data(), strLen) == 0) {
                    return true;
                }
                const int32_t windowEnd = (pc + 0x18 < bounds.endOffset)
                    ? (pc + 0x18)
                    : bounds.endOffset;
                for (int32_t addPc = pc + 2; addPc + 2 <= windowEnd; addPc += 2) {
                    const uint16_t addHw = readLe16Unchecked(imageData + addPc);
                    /* ADD Rd, PC (0x4478 | Rd) */
                    if ((addHw & 0xFF78U) == 0x4478U &&
                        (addHw & 7U) == ((hw >> 8) & 7U)) {
                        const uint64_t picOff = static_cast<uint64_t>(relVal) +
                                                static_cast<uint64_t>(addPc + 4);
                        if (picOff + strLen < imageSize &&
                            imageData[picOff + strLen] == '\0' &&
                            std::memcmp(imageData + picOff, targetString.data(), strLen) == 0) {
                            return true;
                        }
                    }
                }
            }
        }

        pc += (is32Bit && pc + 4 <= bounds.endOffset) ? 4 : 2;
    }

    return false;
}

/* [VA: 0x1403e1290 | MOBILeditForensic.exe.c:630292 | FUN_1403e1290]
 * [VA: 0x1403dfc80 | MOBILeditForensic.exe.c:629162 | FUN_1403dfc80]
 * [VA: 0x1403dfe70 | MOBILeditForensic.exe.c:629259 | FUN_1403dfe70]
 * Reconstructed: qunlocking::CKirinHack::findFunctionByStringSets
 * Original unit: KirinHack.cpp (QMessageLogger lines 0xe1 = 225, 0xe6 = 230)
 */
bool CKirinHack::findFunctionByStringSets(
    SKirinImageAnalysisContext *ctx,
    const QString &functionName,
    const std::vector<std::vector<std::string>> &candidateStringSets,
    bool isThumbMode) {
    if (!ctx) {
        return false;
    }

    const auto *imgPtr = reinterpret_cast<const uint8_t *>(ctx->imageBytes.constData());
    const size_t imgSize = static_cast<size_t>(ctx->imageBytes.size());

    for (const auto &stringSet : candidateStringSets) {
        for (const SFunctionBounds &fnBounds : ctx->functionRanges) {
            bool allMatched = true;
            for (const std::string &needle : stringSet) {
                const bool refs = isThumbMode
                    ? thumbFunctionReferencesString(imgPtr, imgSize, fnBounds, needle)
                    : arm64FunctionReferencesString(imgPtr, imgSize, fnBounds, needle);
                if (!refs) {
                    allMatched = false;
                    break;
                }
            }

            if (allMatched) {
                if (fnBounds.isValid()) {
                    const std::string key = functionName.toUtf8().constData();
                    ctx->functionsByName[key] = fnBounds;
                    /* KirinHack.cpp:225 (0xe1, QtMsgType 5 / qDebug-qInfo) */
                    qInfo() << "Found function " << functionName << " at "
                            << QString::number(fnBounds.startOffset);
                    return true;
                }
                break;
            }
        }
    }

    /* KirinHack.cpp:230 (0xe6, QtMsgType 3 = qCritical) */
    qCritical() << "Function " << functionName << " not found";
    return false;
}

/* ============================================================================
 * CryptoCell DX_UTIL_CmacDeriveKey Signature Matcher & Fastboot Operator Finder
 * ============================================================================ */

/* [VA: 0x1403e7050 | MOBILeditForensic.exe.c:634161 | FUN_1403e7050]
 * Reconstructed: qunlocking::CKirinHack::matchCryptoCellCmacDeriveKey
 * Original unit: KirinHack.cpp
 *
 * Exact ARM64 prologue & call-setup signature of ARM CryptoCell `DX_UTIL_CmacDeriveKey`:
 *   +0x00: SUB SP, SP, #0x210 (or #0x250: `(imm12 - 0x210) & 0xFFFFFFBF == 0`, sf=1, sh=0)
 *   +0x04: STP X29, X30, [SP, #...] (opc=2, isLoad/mode=1, Rt2=30, Rn=31, Rt=29)
 *   +0x08: MOV X29, SP              (ADD X29, SP, #0: sf=1, Rn=31, Rd=29)
 *   Within [start+0x0C, start+0x84):
 *     ADD X0, X29, #0x40            (sf=1, sh=0, imm12=0x40, Rn=29, Rd=0)
 *     followed within 0x2C bytes by:
 *       MOVZ X1, #0x20C             (sf=1, hw=0, imm16=0x20C, Rd=1)
 *       MOVZ X2, #0x100             (sf=1, hw=0, imm16=0x100, Rd=2)
 *       ... followed by BL <cmac_helper> (0x94xxxxxx).
 */
bool CKirinHack::matchCryptoCellCmacDeriveKey(const uint8_t *imageData,
                                              size_t imageSize,
                                              SFunctionBounds bounds) {
    if (!imageData || !bounds.isValid() ||
        static_cast<size_t>(bounds.endOffset) > imageSize) {
        return false;
    }

    validateArm64CodeRange(imageSize, bounds.startOffset, bounds.endOffset);
    if (bounds.startOffset + 12 >= bounds.endOffset) {
        return false;
    }

    const uint32_t insn0 = readLe32Unchecked(imageData + bounds.startOffset);
    const uint32_t insn1 = readLe32Unchecked(imageData + bounds.startOffset + 4);
    const uint32_t insn2 = readLe32Unchecked(imageData + bounds.startOffset + 8);

    /* 1. SUB SP, SP, #0x210 or #0x250 */
    uint32_t sf = 0, sh = 0, imm12 = 0, rn = 0, rd = 0;
    if (!decodeArm64SubImm(insn0, &sf, &sh, &imm12, &rn, &rd) ||
        sf != 1U || sh != 0U || rn != 31U || rd != 31U ||
        ((imm12 - 0x210U) & 0xFFFFFFBFU) != 0U) {
        return false;
    }

    /* 2. STP X29, X30, [SP, ...] */
    uint32_t opc = 0, rt2 = 0, stpRn = 0, rt = 0, modeBit = 0;
    if (!decodeArm64LoadStorePair(insn1, &opc, nullptr, &rt2, &stpRn, &rt, &modeBit) ||
        opc != 2U || modeBit != 1U || rt2 != 30U || stpRn != 31U || rt != 29U) {
        return false;
    }

    /* 3. MOV X29, SP */
    uint32_t movSf = 0, movRn = 0, movRd = 0;
    if (!decodeArm64MovSp(insn2, &movSf, &movRn, &movRd) ||
        movSf != 1U || movRn != 31U || movRd != 29U) {
        return false;
    }

    /* 4. Scan [start + 0x0C, min(end, start + 0x84)) for ADD X0, X29, #0x40 */
    const int32_t outerEnd = (bounds.startOffset + 0x84 < bounds.endOffset)
        ? (bounds.startOffset + 0x84)
        : bounds.endOffset;

    for (int32_t pc = bounds.startOffset + 0x0C; pc + 4 < outerEnd; pc += 4) {
        uint32_t addSf = 0, addSh = 0, addImm = 0, addRn = 0, addRd = 0;
        if (!decodeArm64AddImm(readLe32Unchecked(imageData + pc),
                               &addSf, &addSh, &addImm, &addRn, &addRd)) {
            continue;
        }
        if (addSf != 1U || addSh != 0U || addImm != 0x40U || addRn != 29U || addRd != 0U) {
            continue;
        }

        const int32_t innerEnd = (pc + 0x2C < outerEnd) ? (pc + 0x2C) : outerEnd;
        int32_t subPc = pc + 4;
        if (subPc + 8 >= innerEnd) {
            continue;
        }

        const uint32_t mov1 = readLe32Unchecked(imageData + subPc);
        subPc += 4;
        uint32_t m1Sf = 0, m1Hw = 0, m1Imm = 0, m1Rd = 0;
        if (!decodeArm64Movz(mov1, &m1Sf, &m1Hw, &m1Imm, &m1Rd) ||
            m1Sf != 1U || m1Hw != 0U || m1Imm != 0x20CU || m1Rd != 1U) {
            continue;
        }

        const uint32_t mov2 = readLe32Unchecked(imageData + subPc);
        subPc += 4;
        uint32_t m2Sf = 0, m2Hw = 0, m2Imm = 0, m2Rd = 0;
        if (!decodeArm64Movz(mov2, &m2Sf, &m2Hw, &m2Imm, &m2Rd) ||
            m2Sf != 1U || m2Hw != 0U || m2Imm != 0x100U || m2Rd != 2U) {
            continue;
        }

        for (; subPc + 4 < innerEnd; subPc += 4) {
            if (decodeArm64Bl(readLe32Unchecked(imageData + subPc), nullptr)) {
                return true;
            }
        }
    }

    return false;
}

/* [VA: 0x1403e59d0 | MOBILeditForensic.exe.c:633412 | FUN_1403e59d0]
 * Reconstructed: qunlocking::CKirinHack::locateCryptoCellCmacDeriveKey
 *   (EVIDENCE: structs.h §7 alias KirinHack_locateCryptoCellCmacDeriveKey)
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x151 = 337, 0x156 = 342)
 */
SFunctionBounds CKirinHack::locateCryptoCellCmacDeriveKey(
    const SKirinImageAnalysisContext &ctx) {
    const auto *imgPtr = reinterpret_cast<const uint8_t *>(ctx.imageBytes.constData());
    const size_t imgSize = static_cast<size_t>(ctx.imageBytes.size());

    for (const SFunctionBounds &bounds : ctx.functionRanges) {
        if (matchCryptoCellCmacDeriveKey(imgPtr, imgSize, bounds)) {
            /* KirinHack.cpp:337 (0x151) */
            qInfo() << "Found DX_UTIL_CmacDeriveKey at "
                    << QString::number(bounds.startOffset);
            return bounds;
        }
    }

    /* KirinHack.cpp:342 (0x156) */
    qCritical() << "Function DX_UTIL_CmacDeriveKey not found";
    return SFunctionBounds{-1, -1};
}

/* [VA: 0x1403e5b50 | MOBILeditForensic.exe.c:633477 | FUN_1403e5b50]
 * Reconstructed: qunlocking::CKirinHack::locateFastbootOperator
 * Original unit: KirinHack.cpp (QMessageLogger lines 0xcf = 207, 0xd5 = 213)
 *
 * Locates `\0<operatorName>\0` in the fastboot binary, computes its 32-bit runtime
 * string pointer (`strIdx + runtimeAddress + 1`), finds the operator registration
 * struct referencing that 32-bit pointer, verifies `*(uint32*)(entry + 0x18) == runtimeAddress + entry + 0x20`,
 * and records `entry + 0x20` under `"getvar:" + operatorName`.
 */
bool CKirinHack::locateFastbootOperator(SKirinImageAnalysisContext *ctx,
                                        const QString &operatorName) {
    if (!ctx) {
        return false;
    }

    QByteArray needle("\0", 1);
    needle.append(operatorName.toUtf8());
    needle.append('\0');

    const int strIdx = byteArrayIndexOf(ctx->imageBytes, needle.constData(),
                                        needle.size(), 0);
    if (strIdx != -1) {
        const uint32_t strRuntimeVa =
            static_cast<uint32_t>(strIdx) + ctx->runtimeAddress + 1U;
        const int refIdx = byteArrayIndexOf(ctx->imageBytes, &strRuntimeVa,
                                            static_cast<int>(sizeof(uint32_t)), 0);
        if (refIdx >= 0 && refIdx + 0x20 <= ctx->imageBytes.size()) {
            const uint32_t nextTablePtr =
                readLeU32Checked(ctx->imageBytes.constData() + refIdx + 0x18);
            const int32_t fnSlotOffset = refIdx + 0x20;
            if (nextTablePtr == ctx->runtimeAddress + static_cast<uint32_t>(fnSlotOffset)) {
                /* KirinHack.cpp:207 (0xcf) */
                qInfo() << "Operator " << operatorName << " functions found at "
                        << QString::number(fnSlotOffset);

                std::string fullOpKey = "getvar:";
                fullOpKey += operatorName.toUtf8().constData();
                ctx->operatorOffsets[fullOpKey] = fnSlotOffset;
                return true;
            }
        }
    }

    /* KirinHack.cpp:213 (0xd5) */
    qWarning() << "Cannot find operator " << operatorName << " functions";
    return false;
}

/* ============================================================================
 * Bootloader Context Initializers & Patch Modifiers
 * ============================================================================ */

/* [VA: 0x1403e2280 | MOBILeditForensic.exe.c:630931 | FUN_1403e2280]
 * Reconstructed: qunlocking::CKirinHack::initializeFastbootContext
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x1a6..0x1a8 = 422..424)
 */
bool CKirinHack::initializeFastbootContext(SKirinImageAnalysisContext *ctx,
                                           uint32_t downloadAddr,
                                           const QByteArray &runtimeAddrBytes) {
    if (!ctx) {
        return false;
    }

    ctx->downloadAddress = downloadAddr;
    ctx->runtimeAddress  = byteArrayToU32Checked(runtimeAddrBytes);
    ctx->functionRanges  = scanArm64Functions(ctx->imageBytes, 0);

    /* KirinHack.cpp:422..424 (0x1a6..0x1a8) */
    qInfo() << "Fastboot download address: "
            << QString::number(static_cast<int32_t>(ctx->downloadAddress));
    qInfo() << "Fastboot runtime address: "
            << QString::number(static_cast<int32_t>(ctx->runtimeAddress));
    qInfo() << "Found " << static_cast<int64_t>(ctx->functionRanges.size())
            << " fastboot functions";

    locateFastbootOperator(ctx, QString::fromLatin1("storage"));
    locateFastbootOperator(ctx, QString::fromLatin1("rescue"));

    findFunctionByStringSets(ctx, QString::fromLatin1("hisi_get_lock_state"), {
        {"hisi_get_lock_state"},
        {"no_module: can not get fastboot_ctrl_ops!\n",
         "[%d ms]no_module: can not get fastboot_ctrl_ops!\n"}
    });

    findFunctionByStringSets(ctx, QString::fromLatin1("usbcmd_upload_memory_func"), {
        {"FAIL memupload failed"}
    });

    findFunctionByStringSets(ctx, QString::fromLatin1("__storage_read"), {
        {"__storage_read", "partition"},
        {"storage_read", "partition"}
    });

    findFunctionByStringSets(ctx, QString::fromLatin1("get_rescue_version"), {
        {"rescue mode enter..", "OKAY"}
    });

    findFunctionByStringSets(ctx, QString::fromLatin1("oem_check_root_info"), {
        {"huawei_sec_cmd: cannot get oeminfo root type info\n", "oem_check_root_info"},
        {"[%d ms]usbloader: cannot get oeminfo_ops\n",
         "FAILread persist data failed", "INFOcurrent status: %s"},
        {"common_oem_check_root_info",
         "FAILread persist data failed", "INFOcurrent status: %s"}
    });

    const SFunctionBounds cmacBounds = locateCryptoCellCmacDeriveKey(*ctx);
    ctx->functionsByName["DX_UTIL_CmacDeriveKey"] = cmacBounds;
    ctx->isInitialized = true;
    return true;
}

/* [VA: 0x1403e32c0 | MOBILeditForensic.exe.c:631389 | FUN_1403e32c0]
 * Reconstructed: qunlocking::CKirinHack::initializeXloaderContext
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x187..0x189 = 391..393)
 */
bool CKirinHack::initializeXloaderContext(SKirinImageAnalysisContext *ctx,
                                          uint32_t downloadAddr,
                                          const QByteArray &runtimeAddrBytes) {
    if (!ctx) {
        return false;
    }

    ctx->downloadAddress = downloadAddr;
    ctx->runtimeAddress  = byteArrayToU32Checked(runtimeAddrBytes);
    ctx->functionRanges  = scanThumbFunctions(ctx->imageBytes, 0);

    /* KirinHack.cpp:391..393 (0x187..0x189) */
    qInfo() << "Xloader download address: "
            << QString::number(static_cast<int32_t>(ctx->downloadAddress));
    qInfo() << "Xloader runtime address: "
            << QString::number(static_cast<int32_t>(ctx->runtimeAddress));
    qInfo() << "Found " << static_cast<int64_t>(ctx->functionRanges.size())
            << " xloader functions";

    findFunctionByStringSets(ctx, QString::fromLatin1("load_fastboot"), {
        {"Flash boot mode to read fastboot"},
        {"SecErr:0x%x 0x%x\n", "FsLdCk fail!\n"}
    }, /*isThumbMode=*/true);

    findFunctionByStringSets(ctx, QString::fromLatin1("verify_fastboot"), {
        {"%s %s sec verify begin\n",
         "%s %s sec verify end, lasted %dms\n",
         "%s %s error lcs!\n"},
        {"%s %s sec verify err(0x%x)!\n",
         "%s %s sec verify end, lasted %dms\n",
         "%s %s error lcs!\n"}
    }, /*isThumbMode=*/true);

    ctx->isInitialized = true;
    return true;
}

/* [VA: 0x1403e1da0 | MOBILeditForensic.exe.c:630741 | FUN_1403e1da0]
 * Reconstructed: qunlocking::CKirinHack::applyFunctionStartAddress
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x174 = 372, 0x179 = 377)
 */
bool CKirinHack::applyFunctionStartAddress(const SKirinImageAnalysisContext &ctx,
                                           const QString &functionName,
                                           uint32_t *inOutAddress) {
    if (!inOutAddress) {
        return false;
    }

    const std::string key = functionName.toUtf8().constData();
    const auto it = ctx.functionsByName.find(key);
    if (it != ctx.functionsByName.end() && it->second.isValid()) {
        *inOutAddress += static_cast<uint32_t>(it->second.startOffset);
        /* KirinHack.cpp:377 (0x179) */
        qInfo() << "Got address of function " << functionName << " at "
                << QString::number(static_cast<int32_t>(*inOutAddress));
        return true;
    }

    /* KirinHack.cpp:372 (0x174) */
    qWarning() << "Function " << functionName << " not found";
    return false;
}

/* [VA: 0x1403e1760 | MOBILeditForensic.exe.c:630474 | FUN_1403e1760]
 * Reconstructed: qunlocking::CKirinHack::applyDisableVerifiedBoot
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x1d8 = 472, 0x1e8 = 488, 0x1ee = 494)
 */
bool CKirinHack::applyDisableVerifiedBoot(const SKirinImageAnalysisContext &ctx,
                                          uint32_t *inOutAddress) {
    if (!inOutAddress) {
        return false;
    }

    const auto it = ctx.functionsByName.find("hisi_get_lock_state");
    if (it == ctx.functionsByName.end() || !it->second.isValid() ||
        it->second.endOffset > ctx.imageBytes.size()) {
        /* KirinHack.cpp:472 (0x1d8) */
        qWarning() << "Cannot disable verified boot - function hisi_get_lock_state is invalid";
        return false;
    }

    const SFunctionBounds bounds = it->second;
    validateArm64CodeRange(static_cast<size_t>(ctx.imageBytes.size()),
                           bounds.startOffset, bounds.endOffset);

    const auto *code = reinterpret_cast<const uint8_t *>(ctx.imageBytes.constData());
    for (int32_t pc = bounds.startOffset; pc + 4 < bounds.endOffset; pc += 4) {
        uint32_t blrRn = 0xFFFFFFFFU;
        if (decodeArm64Blr(readLe32Unchecked(code + pc), &blrRn) && blrRn <= 7U) {
            *inOutAddress += static_cast<uint32_t>(pc);
            /* KirinHack.cpp:488 (0x1e8) */
            qInfo() << "Disabling verified boot at "
                    << QString::number(static_cast<int32_t>(*inOutAddress));
            return true;
        }
    }

    /* KirinHack.cpp:494 (0x1ee) */
    qWarning() << "Cannot disable verified boot - instruction blr not found";
    return false;
}

/* [VA: 0x1403e1f50 | MOBILeditForensic.exe.c:630806 | FUN_1403e1f50]
 * Reconstructed: qunlocking::CKirinHack::applyFastbootOperatorHook
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x1fa = 506, 0x202 = 514, 0x209 = 521)
 */
bool CKirinHack::applyFastbootOperatorHook(const SKirinImageAnalysisContext &ctx,
                                           const QString &operatorName,
                                           uint32_t *inOutAddress,
                                           QByteArray *inOutPointerBytes) {
    if (!inOutAddress || !inOutPointerBytes) {
        return false;
    }

    std::string opKey = "getvar:";
    opKey += operatorName.toUtf8().constData();

    const auto opIt = ctx.operatorOffsets.find(opKey);
    if (opIt == ctx.operatorOffsets.end() || opIt->second == -1) {
        /* KirinHack.cpp:506 (0x1fa) */
        qWarning() << "Cannot hook fastboot operator " << operatorName
                   << " - offset is invalid";
        return false;
    }

    const auto fnIt = ctx.functionsByName.find("oem_check_root_info");
    if (fnIt == ctx.functionsByName.end() || !fnIt->second.isValid()) {
        /* KirinHack.cpp:514 (0x202) */
        qWarning() << "Cannot hook fastboot operator " << operatorName
                   << " - invalid address of payload function oem_check_root_info";
        return false;
    }

    const uint32_t relOffset = byteArrayToU32Checked(*inOutPointerBytes);
    const uint32_t targetVa  = relOffset + ctx.runtimeAddress +
                               static_cast<uint32_t>(fnIt->second.startOffset);

    *inOutPointerBytes = QByteArray(reinterpret_cast<const char *>(&targetVa), 4);
    *inOutAddress += static_cast<uint32_t>(opIt->second);

    /* KirinHack.cpp:521 (0x209) */
    qInfo() << "Operator " << operatorName << " hook at "
            << QString::number(static_cast<int32_t>(*inOutAddress));
    return true;
}

/* [VA: 0x1403e14b0 | MOBILeditForensic.exe.c:630372 | FUN_1403e14b0]
 * Reconstructed: qunlocking::CKirinHack::relocateHandlerSymbolSlot
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x224..0x22e = 548..558)
 */
bool CKirinHack::relocateHandlerSymbolSlot(const SKirinImageAnalysisContext &ctx,
                                           QByteArray *trailerBytes,
                                           const QString &functionName,
                                           uint16_t slotIndex) {
    if (!trailerBytes ||
        static_cast<size_t>(trailerBytes->size()) < (static_cast<size_t>(slotIndex) + 1U) * 8U) {
        return false;
    }

    char *rawTrailer = trailerBytes->data();
    uint64_t currentSlotVal = 0;
    std::memcpy(&currentSlotVal, rawTrailer + static_cast<size_t>(slotIndex) * 8U,
                sizeof(uint64_t));

    /* Magic placeholder: 'CMPLSN\0\0' | slotIndex (0x4E534C504D430000ULL | slotIndex) */
    const uint64_t expectedPlaceholder = 0x4E534C504D430000ULL |
                                         static_cast<uint64_t>(slotIndex);
    if (currentSlotVal != expectedPlaceholder) {
        /* KirinHack.cpp:548..549 (0x224..0x225) */
        qWarning() << "Cannot inject fastboot command handler - relocation failed";
        qWarning() << "Expected placeholder "
                   << QString::number(static_cast<int32_t>(expectedPlaceholder))
                   << ", got "
                   << QString::number(static_cast<int32_t>(currentSlotVal));
        return false;
    }

    const std::string key = functionName.toUtf8().constData();
    const auto fnIt = ctx.functionsByName.find(key);
    uint64_t relocatedVa = 0;
    if (fnIt != ctx.functionsByName.end() && fnIt->second.isValid()) {
        relocatedVa = static_cast<uint64_t>(
            ctx.runtimeAddress + static_cast<uint32_t>(fnIt->second.startOffset));
        std::memcpy(rawTrailer + static_cast<size_t>(slotIndex) * 8U,
                    &relocatedVa, sizeof(uint64_t));
        /* KirinHack.cpp:555 (0x22b) */
        qInfo() << "Function " << functionName << " successfully relocated";
    } else {
        std::memcpy(rawTrailer + static_cast<size_t>(slotIndex) * 8U,
                    &relocatedVa, sizeof(uint64_t));
        /* KirinHack.cpp:558 (0x22e) */
        qCritical() << "Cannot relocate function " << functionName;
    }

    return true;
}

/* [VA: 0x1403e1a40 | MOBILeditForensic.exe.c:630608 | FUN_1403e1a40]
 * Reconstructed: qunlocking::CKirinHack::prepareFastbootCommandHandler
 * Original unit: KirinHack.cpp (QMessageLogger lines 0x217 = 535, 0x23e = 574, 0x243 = 579)
 */
bool CKirinHack::prepareFastbootCommandHandler(const SKirinImageAnalysisContext &ctx,
                                               uint32_t *inOutAddress,
                                               QByteArray *inOutPayload) {
    if (!inOutAddress || !inOutPayload || inOutPayload->size() < 0x18) {
        /* KirinHack.cpp:535 (0x217) */
        qWarning() << "Cannot inject fastboot command handler - payload too small";
        return false;
    }

    QByteArray trailer = inOutPayload->mid(inOutPayload->size() - 0x18, 0x18);
    if (trailer.isEmpty()) {
        qWarning() << "Cannot inject fastboot command handler - payload too small";
        return false;
    }

    static const char *const kRelocSymbols[3] = {
        "__storage_read",
        "usbcmd_upload_memory_func",
        "DX_UTIL_CmacDeriveKey"
    };

    for (uint16_t i = 0; i < 3; ++i) {
        if (!relocateHandlerSymbolSlot(ctx, &trailer,
                                       QString::fromLatin1(kRelocSymbols[i]), i)) {
            return false;
        }
    }

    std::memcpy(inOutPayload->data() + (inOutPayload->size() - 0x18),
                trailer.constData(), 0x18);

    const auto fnIt = ctx.functionsByName.find("oem_check_root_info");
    if (fnIt == ctx.functionsByName.end() || !fnIt->second.isValid()) {
        /* KirinHack.cpp:574 (0x23e) */
        qWarning() << "Cannot inject fastboot command handler - function oem_check_root_info is invalid";
        return false;
    }

    *inOutAddress += static_cast<uint32_t>(fnIt->second.startOffset);
    /* KirinHack.cpp:579 (0x243) */
    qInfo() << "Fastboot command handler injected at "
            << QString::number(static_cast<int32_t>(*inOutAddress));
    return true;
}

/* ============================================================================
 * HiSilicon VRL Secure Header Parser & Verifier
 * ============================================================================ */

/* [VA: 0x1403e74e0 | MOBILeditForensic.exe.c:634342 | FUN_1403e74e0]
 * Reconstructed: qunlocking::CKirinHack::extractVrlCertSection
 * Original unit: KirinHack.cpp
 */
QByteArray CKirinHack::extractVrlCertSection(QByteArray *inOutHeader,
                                             const char *expectedName) {
    if (!inOutHeader || inOutHeader->size() <= 0x8F) {
        return QByteArray();
    }

    const auto *raw = reinterpret_cast<const uint8_t *>(inOutHeader->constData());
    /* Magic 0xE291F358 (signed int32: -0x1D6E0CA8) at offset +0x80 */
    if (readLe32Unchecked(raw + 0x80) != 0xE291F358U) {
        return QByteArray();
    }

    if (expectedName != nullptr) {
        const char *hdrName = inOutHeader->constData() + 0x1C;
        if (std::strcmp(hdrName, expectedName) != 0 && hdrName[0] != '\0') {
            return QByteArray();
        }
    }

    const uint16_t wordCount = readLe16Unchecked(raw + 0x88);
    const uint32_t sectionBytes = static_cast<uint32_t>(wordCount + 0x40U) * 4U;
    if (static_cast<int>(sectionBytes) > inOutHeader->size()) {
        return QByteArray();
    }

    QByteArray section = inOutHeader->left(static_cast<int>(sectionBytes));
    *inOutHeader = inOutHeader->mid(static_cast<int>(sectionBytes));
    return section;
}

/* [VA: 0x1403e76d0 | MOBILeditForensic.exe.c:634420 | FUN_1403e76d0]
 * Reconstructed: qunlocking::CKirinHack::verifyVrlProtectedImage
 * Original unit: KirinHack.cpp
 */
bool CKirinHack::verifyVrlProtectedImage(QByteArray *inOutCombinedImage,
                                         const char *expectedName,
                                         bool enforceHashMatch) {
    if (!inOutCombinedImage || inOutCombinedImage->size() < 0x1000) {
        return false;
    }

    QByteArray vrlRemainder = inOutCombinedImage->left(0x1000);
    const QByteArray cert1 = extractVrlCertSection(&vrlRemainder, expectedName);
    if (cert1.isEmpty()) {
        return false;
    }
    const QByteArray cert2 = extractVrlCertSection(&vrlRemainder, expectedName);
    if (cert2.isEmpty()) {
        return false;
    }
    const QByteArray cert3 = extractVrlCertSection(&vrlRemainder, expectedName);
    if (vrlRemainder.size() < 0x0C) {
        return false;
    }

    const uint32_t payloadWords = readLe32Unchecked(
        reinterpret_cast<const uint8_t *>(vrlRemainder.constData()) + 8);
    const int expectedPayloadBytes = static_cast<int>(payloadWords * 4U);

    QByteArray body = inOutCombinedImage->mid(0x1000);
    if (body.size() < expectedPayloadBytes) {
        return false;
    }
    if (body.size() > expectedPayloadBytes) {
        body.resize(expectedPayloadBytes);
    }

    const QByteArray sha256Digest =
        QCryptographicHash::hash(body, QCryptographicHash::Sha256);
    const int digestIdx = byteArrayIndexOf(cert3, sha256Digest.constData(),
                                           sha256Digest.size(), 0);
    if (digestIdx == -1 && enforceHashMatch) {
        return false;
    }

    inOutCombinedImage->resize(0x1000 + expectedPayloadBytes);
    return true;
}

/* [VA: 0x1403e57c0 | MOBILeditForensic.exe.c:633299 | FUN_1403e57c0]
 * Reconstructed: qunlocking::CKirinHack::attachVrlHeaderFromPartition
 * Original unit: KirinHack.cpp
 */
QByteArray CKirinHack::attachVrlHeaderFromPartition(const QByteArray &rawImage,
                                                    const char *expectedName,
                                                    const QByteArray &vrlPartition) {
    for (int offset = 0; offset <= vrlPartition.size() - 0x1000; offset += 0x1000) {
        QByteArray candidate = vrlPartition.mid(offset, 0x1000);
        candidate.append(rawImage);
        if (verifyVrlProtectedImage(&candidate, expectedName, /*enforceHashMatch=*/true)) {
            return candidate;
        }
    }
    return QByteArray();
}

/* ============================================================================
 * Workflow Context Builder (Modifiers, Listeners & Invokers)
 * ============================================================================ */

/* [VA: 0x1403e0470 | MOBILeditForensic.exe.c:629509 | FUN_1403e0470]
 * [VA: 0x1403e44e0 | MOBILeditForensic.exe.c:632203 | FUN_1403e44e0]
 * [VA: 0x1403e6040 | MOBILeditForensic.exe.c:633675 | FUN_1403e6040]
 * Reconstructed: qunlocking::CKirinHack::buildWorkflowContext
 * Original unit: KirinHack.cpp
 */
bool CKirinHack::buildWorkflowContext(SKirinWorkflowContext *outCtx,
                                      bool isNormalBootMode) {
    if (!outCtx) {
        return false;
    }

    outCtx->modifiers.clear();
    outCtx->listeners.clear();
    outCtx->invokers.clear();
    outCtx->state = std::make_unique<SKirinWorkflowState>();
    SKirinWorkflowState *st = outCtx->state.get();

    /* Image load modifiers (FUN_1403e45f0) */
    outCtx->modifiers["load-xloader"] = [st](uint32_t *, QByteArray *data) -> bool {
        if (!data) return false;
        *data = st->xloaderImage;
        return true;
    };
    outCtx->modifiers["load-uce"] = [st](uint32_t *, QByteArray *data) -> bool {
        if (!data) return false;
        *data = st->uceImage;
        return true;
    };
    outCtx->modifiers["load-fastboot"] = [st](uint32_t *, QByteArray *data) -> bool {
        if (!data) return false;
        *data = st->fastbootImage;
        return true;
    };

    /* Device image read listeners (FUN_1403e44e0): first 4-byte chunk sets expected size */
    auto makeDeviceImageListener = [](QByteArray *targetBuf) -> KirinListenerFn {
        auto expectedTotal = std::make_shared<int32_t>(0);
        return [targetBuf, expectedTotal](const QByteArray &chunk, int *outRem) -> bool {
            if (!targetBuf || !outRem) {
                return false;
            }
            if (*expectedTotal != 0) {
                targetBuf->append(chunk);
                *outRem = *expectedTotal - targetBuf->size();
                return true;
            }
            if (chunk.isEmpty()) {
                *outRem = 4;
                return true;
            }
            if (chunk.size() == 4) {
                int32_t len = 0;
                std::memcpy(&len, chunk.constData(), sizeof(int32_t));
                *expectedTotal = len;
                *outRem = len;
                return true;
            }
            return false;
        };
    };

    outCtx->listeners["device-fastboot"] =
        makeDeviceImageListener(&st->fastbootContext.imageBytes);
    outCtx->listeners["device-xloader"] =
        makeDeviceImageListener(&st->xloaderContext.imageBytes);
    outCtx->listeners["device-uce"] =
        makeDeviceImageListener(&st->uceImage);

    /* Context analysis invokers (FUN_1403e45d0 / FUN_1403e45e0) */
    outCtx->invokers["initialize-xloader-context"] =
        [st](uint32_t addr, QByteArray *runtimeBytes) -> bool {
            return runtimeBytes &&
                   initializeXloaderContext(&st->xloaderContext, addr, *runtimeBytes);
        };
    outCtx->invokers["initialize-fastboot-context"] =
        [st](uint32_t addr, QByteArray *runtimeBytes) -> bool {
            return runtimeBytes &&
                   initializeFastbootContext(&st->fastbootContext, addr, *runtimeBytes);
        };

    /* Conditional boot-mode modifiers (FUN_1403e4580 / FUN_1403e45b0) */
    outCtx->modifiers["normalboot-fastboot"] =
        [st, isNormalBootMode](uint32_t *addr, QByteArray *data) -> bool {
            if (!isNormalBootMode) {
                if (data) data->clear();
                return true;
            }
            return applyFunctionStartAddress(st->xloaderContext,
                                             QString::fromLatin1("load_fastboot"), addr);
        };

    outCtx->modifiers["downloadboot-fastboot"] =
        [st, isNormalBootMode](uint32_t *addr, QByteArray *data) -> bool {
            if (isNormalBootMode) {
                if (data) data->clear();
                return true;
            }
            return applyFunctionStartAddress(st->xloaderContext,
                                             QString::fromLatin1("load_fastboot"), addr);
        };

    outCtx->modifiers["disable-fastboot-verification"] =
        [st](uint32_t *addr, QByteArray *) -> bool {
            return applyFunctionStartAddress(st->xloaderContext,
                                             QString::fromLatin1("verify_fastboot"), addr);
        };

    outCtx->modifiers["disable-verified-boot"] =
        [st](uint32_t *addr, QByteArray *) -> bool {
            return applyDisableVerifiedBoot(st->fastbootContext, addr);
        };

    outCtx->modifiers["hook-read-partition"] =
        [st](uint32_t *addr, QByteArray *data) -> bool {
            return applyFastbootOperatorHook(st->fastbootContext,
                                             QString::fromLatin1("storage"), addr, data);
        };

    outCtx->modifiers["hook-get-rescue-version"] =
        [st](uint32_t *addr, QByteArray *data) -> bool {
            return applyFastbootOperatorHook(st->fastbootContext,
                                             QString::fromLatin1("rescue"), addr, data);
        };

    outCtx->modifiers["fastboot-command-handler"] =
        [st](uint32_t *addr, QByteArray *data) -> bool {
            return prepareFastbootCommandHandler(st->fastbootContext, addr, data);
        };

    return true;
}

} // namespace qunlocking
