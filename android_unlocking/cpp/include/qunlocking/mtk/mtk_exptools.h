/*
 * include/qunlocking/mtk/mtk_exptools.h
 * Exploitation instruction-decoding helpers (pure bitmask decode, no
 * disassembler) in C++17.
 *
 * Ports:
 *   - `Library/Exploit/exptools/arch.py`        (ArchTools)
 *   - `Library/Exploit/exptools/arm_tools.py`    (ArmTools)
 *   - `Library/Exploit/exptools/aarch_tools.py`  (Aarch64Tools)
 *
 * Python quirks preserved (documented inline at each site):
 *   - Python `assert False, "Not implemented"` in ArchTools -> pure virtual
 *     here (decodeBl / isBxLr / resolveRegisterValue(Back)).
 *   - `read_u32/read_u64` with a NEGATIVE offset: Python's bytes slicing
 *     wraps (data[-8:-4] = last 4 bytes) and an empty slice yields 0, NOT
 *     None. readU32At/readU64At replicate that exactly (used by
 *     findFunctionStartFromOff when off-4 / off-8 go negative).
 *   - Aarch64Tools.find_string is byte-identical to ArchTools.find_string;
 *     the duplicate override is dropped (behaviour-compatible).
 *   - decodeBl: ARM32 target = pc + 8 + imm24*4; AArch64 target = pc +
 *     imm26*4 (NO +8 bias). Both may go negative (Python int) -> int64_t.
 *   - Aarch64Tools.decodeAdrp returns (page, rd) -- page FIRST (opposite of
 *     the other decoders); decodeAdrp sign-extends the 21-bit immediate.
 *   - Aarch64Tools.resolveRegisterValueBack ACCUMULATES ADRP pages
 *     (reg += page when the register already has a value) and its ADD branch
 *     stores the absolute imm when rn is unknown; the forward
 *     resolveRegisterValue does NEITHER (documented at each site).
 *   - ArmTools.resolve_register_value tracks 16 x uint32 registers with
 *     &0xFFFFFFFF wrap; AArch64Tools tracks 32 x optional<int64>.
 *   - findFunctionStartFromOff: ARM32 scans range(offset, start-1) (INCLUSIVE
 *     of start); AArch64 scans range(from, end) (EXCLUSIVE of end) with a
 *     different limit (0x2000 vs 0x5000) -- both preserved.
 *   - isPointerAuth: only AArch64 has it (PACIASP family); ArmTools hardcodes
 *     false; the base default is false (ArchTools has no such method).
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_EXPTOOLS_H
#define MOBILEDIT_QUNLOCKING_MTK_EXPTOOLS_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

/* ============================================================================
 * Decoder result structs (Python `Optional[Tuple[...]]` returns)
 * ========================================================================== */

/* MOVW/MOVT (both ISAs share the encoding): rd + imm16. */
struct SMovwResult {
    uint32_t rd = 0;
    uint32_t imm16 = 0;
};

/* ADD/SUB immediate: rn, rd, imm12 (aarch64: imm already shifted). */
struct SMovImmResult {
    uint32_t rn = 0;
    uint32_t rd = 0;
    uint32_t imm = 0;
};

/* ADD/SUB register (no shift): rn, rm, rd. */
struct SMovRegResult {
    uint32_t rn = 0;
    uint32_t rm = 0;
    uint32_t rd = 0;
};

/* MOV register: rm (source), rd (dest). */
struct SMovRdRmResult {
    uint32_t rm = 0;
    uint32_t rd = 0;
};

/* LDR literal (PC-relative, ARM32 only): rd + literal-pool address. */
struct SLdrPcResult {
    uint32_t rd = 0;
    int64_t addr = 0;
};

/* ADRP (AArch64 only): page FIRST, then rd (Python tuple order!). */
struct SAdrpResult {
    uint64_t page = 0;
    uint32_t rd = 0;
};

/* ============================================================================
 * CArchTools -- base helpers shared by both ISAs (arch.py)
 * ========================================================================== */
class CArchTools {
public:
    CArchTools() = default;
    CArchTools(std::vector<uint8_t> data, uint64_t baseAddr)
        : m_data(std::move(data)), m_baseAddr(baseAddr) {}
    virtual ~CArchTools() = default;

    void setData(std::vector<uint8_t> data, uint64_t baseAddr) {
        m_data = std::move(data);
        m_baseAddr = baseAddr;
    }
    const std::vector<uint8_t> &getData() const { return m_data; }
    uint64_t baseAddr() const { return m_baseAddr; }

    /* va_to_offset / offset_to_va: None outside [base, base+len). */
    std::optional<size_t> vaToOffset(uint64_t va) const;
    std::optional<uint64_t> offsetToVa(size_t offset) const;

    /* read_u32 / read_u64 (little endian; None past the end). */
    std::optional<uint32_t> readU32(size_t offset) const;
    std::optional<uint64_t> readU64(size_t offset) const;
    /* Python-negative-offset variants (slice wrap + empty-slice == 0). */
    std::optional<uint32_t> readU32At(int64_t offset) const;
    std::optional<uint64_t> readU64At(int64_t offset) const;

    /* find_string: null-terminated needle first, plain needle second. */
    std::optional<size_t> findString(const std::string &s) const;

    std::optional<int64_t> getBlTarget(size_t offset) const;
    std::optional<size_t> getNextBlFromOff(size_t offset) const;
    std::optional<size_t> getNextBFromOff(size_t offset) const { /* alias */
        return getNextBlFromOff(offset);
    }
    std::optional<int64_t> getBTarget(size_t offset) const { /* alias */
        return getBlTarget(offset);
    }
    /* Backward scan, 4 KB limit (Python: limit = max(0, offset - 0x1000)). */
    std::optional<size_t> getPreviousBlFromOff(size_t offset) const;

    /* ---- ISA-specific (Python `assert False` in the base) ---- */
    virtual bool isBxLr(uint32_t instr) const = 0;
    virtual std::optional<int64_t> decodeBl(uint32_t instr, int64_t pc) const = 0;
    virtual bool isPointerAuth(uint32_t instr) const { (void)instr; return false; }
    virtual void forceReturn(std::vector<uint8_t> &data, size_t offset,
                             uint32_t value, bool thumb = false) const = 0;
    virtual std::optional<size_t> findStringXref(const std::string &s) const = 0;
    virtual std::optional<size_t> findFunctionFromString(const std::string &s) const = 0;
    virtual std::optional<size_t> findFunctionStartFromOff(size_t offset) const = 0;
    /* ARM32: registers are 16 x uint32 (wrap); AArch64: 32 x optional<int64>. */
    virtual std::optional<int64_t> resolveRegisterValue(size_t at, uint32_t reg,
                                                        uint32_t lookahead) const = 0;
    virtual std::optional<int64_t> resolveRegisterValueBack(size_t at, uint32_t reg,
                                                            uint32_t lookback) const = 0;

protected:
    /* bytes.find needle; returns first index or nullopt. */
    std::optional<size_t> findSub(const uint8_t *needle, size_t n) const;

    std::vector<uint8_t> m_data;
    uint64_t m_baseAddr = 0;
};

/* ============================================================================
 * CArmTools -- ARM32 decode helpers (arm_tools.py)
 * ========================================================================== */
class CArmTools : public CArchTools {
public:
    using CArchTools::CArchTools;

    /* Python hardcodes false (the AArch64 class is the only PAC user). */
    bool isPointerAuth(uint32_t instr) const override;

    /* Patch `data` in place: MOV R0,#v (low byte + rotated bits) + BX LR.
     * thumb: 16-bit MOVS + 16-bit BX LR; arm: 32-bit MOV + 32-bit BX LR. */
    void forceReturn(std::vector<uint8_t> &data, size_t offset,
                     uint32_t value, bool thumb = false) const override;

    std::optional<int64_t> decodeBl(uint32_t instr, int64_t pc) const override;
    bool isBxLr(uint32_t instr) const override;

    /* PUSH {..LR} prologue: STMDB SP! with bit 14 set. */
    static bool isPrologue(uint32_t instr);

    static uint32_t getMovwReg(uint32_t instr);
    static uint32_t getMovtReg(uint32_t instr);

    bool isMovwImm(uint32_t instr, uint32_t imm16) const;
    bool isMovtImm(uint32_t instr, uint32_t imm16) const;

    std::optional<size_t> findStringXref(const std::string &s) const override;
    std::optional<size_t> findFunctionFromString(const std::string &s) const override;
    /* Backward scan (limit 0x2000, INCLUSIVE of the start offset) for the
     * first PUSH prologue; special case: CMP/CMN + BX LR pair -> off-8. */
    std::optional<size_t> findFunctionStartFromOff(size_t offset) const override;

    std::optional<SMovImmResult> decodeSubImm(uint32_t instr) const;
    std::optional<SMovImmResult> decodeAddImm(uint32_t instr) const;
    std::optional<SMovRegResult> decodeSubReg(uint32_t instr) const;
    std::optional<SMovRegResult> decodeAddReg(uint32_t instr) const;
    std::optional<SMovRdRmResult> decodeMov(uint32_t instr) const;
    std::optional<SMovwResult> decodeMovt(uint32_t instr) const;
    std::optional<SMovwResult> decodeMovw(uint32_t instr) const;
    std::optional<SLdrPcResult> decodeLdrPc(uint32_t instr, int64_t pc) const;

    /* find_string_xref then the first BL from there -> resolve arg_idx. */
    std::optional<int64_t> findCallArgFromString(const std::string &s,
                                                 uint32_t argIdx) const;

    std::optional<int64_t> resolveRegisterValue(size_t at, uint32_t reg,
                                               uint32_t lookahead) const override;
    std::optional<int64_t> resolveRegisterValueBack(size_t at, uint32_t reg,
                                                    uint32_t lookback) const override;
};

/* ============================================================================
 * CAarch64Tools -- AArch64 decode helpers (aarch_tools.py)
 * ========================================================================== */
class CAarch64Tools : public CArchTools {
public:
    using CArchTools::CArchTools;

    /* PACIASP / PACIASPB / PACIA1716 subset (exact three encodings). */
    bool isPointerAuth(uint32_t instr) const override;

    /* MOV X0,#(v&0xFFFF)<<5 + RET; `thumb` is ignored (Python `_ = thumb`). */
    void forceReturn(std::vector<uint8_t> &data, size_t offset,
                     uint32_t value, bool thumb = false) const override;

    std::optional<int64_t> decodeBl(uint32_t instr, int64_t pc) const override;
    bool isBxLr(uint32_t instr) const override; /* not used by the ISA code */

    /* MOVT/MOVW share the ARM32 encoding (fields at identical positions). */
    std::optional<SMovwResult> decodeMovt(uint32_t instr) const;
    std::optional<SMovwResult> decodeMovw(uint32_t instr) const;

    std::optional<SMovImmResult> decodeAddImm(uint32_t instr) const;
    std::optional<SMovImmResult> decodeSubImm(uint32_t instr) const;
    std::optional<SMovRegResult> decodeSubReg(uint32_t instr) const;
    /* MOV (register): (rm, rd); mask 0xFFE0FFE0 == 0xAA0003E0. */
    std::optional<SMovRdRmResult> decodeMovRegister(uint32_t instr) const;

    /* ADRP: sign-extends the 21-bit imm; result page FIRST. */
    std::optional<SAdrpResult> decodeAdrp(uint32_t instr, int64_t pc) const;

    std::optional<size_t> findStringXref(const std::string &s) const override;
    std::optional<size_t> findFunctionFromString(const std::string &s) const override;
    /* Backward scan (limit 0x5000, EXCLUSIVE of the end offset) for STP
     * prologue / PACIASP / SUB-SP+STP patterns. */
    std::optional<size_t> findFunctionStartFromOff(size_t offset) const override;
    /* ADRP page + imm for `reg`, scanning backward from from_off (exclusive
     * of `limit`). */
    std::optional<int64_t> resolveAdrpPart(size_t fromOff, size_t limit,
                                           uint32_t reg, uint32_t imm) const;

    /* Forward stub simulation (max 100 instructions; stops at B/BL/RET). */
    std::optional<int64_t> resolveRegisterValue(size_t at, uint32_t reg,
                                                uint32_t lookahead) const override;
    /* Backward scan tracking a 32-entry optional register file. */
    std::optional<int64_t> resolveRegisterValueBack(size_t at, uint32_t reg,
                                                    uint32_t lookback) const override;

private:
    /* findStringXref helper: ADD Xd,Xn,#imm matching (page+imm == va). */
    std::optional<size_t> findMatchingAdd(size_t baseOff, uint32_t reg,
                                          uint64_t va) const;
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_EXPTOOLS_H */