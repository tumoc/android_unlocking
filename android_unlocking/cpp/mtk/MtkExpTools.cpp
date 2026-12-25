/*
 * mtk/MtkExpTools.cpp
 * Pure bitmask ARM32 / AArch64 instruction decoding helpers.
 * Ports `Library/Exploit/exptools/{arch,arm_tools,aarch_tools}.py`.
 */
#include "qunlocking/mtk/mtk_exptools.h"

#include <algorithm>
#include <array>
#include <cstring>

namespace qunlocking {
namespace mtk {

namespace {

void wrLe32(std::vector<uint8_t> &data, size_t offset, uint32_t v) {
    if (offset + 4 > data.size())
        data.resize(offset + 4, 0);
    data[offset]     = static_cast<uint8_t>(v & 0xFFU);
    data[offset + 1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
    data[offset + 2] = static_cast<uint8_t>((v >> 16) & 0xFFU);
    data[offset + 3] = static_cast<uint8_t>((v >> 24) & 0xFFU);
}

void wrLe16(std::vector<uint8_t> &data, size_t offset, uint16_t v) {
    if (offset + 2 > data.size())
        data.resize(offset + 2, 0);
    data[offset]     = static_cast<uint8_t>(v & 0xFFU);
    data[offset + 1] = static_cast<uint8_t>((v >> 8) & 0xFFU);
}

uint32_t rdLe32Raw(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

/* Python slice `data[start:stop]` -> clamped/wrapped byte range. */
std::vector<uint8_t> pySlice(const std::vector<uint8_t> &data,
                             int64_t start, int64_t stop) {
    const int64_t n = static_cast<int64_t>(data.size());
    if (start < 0) start += n;
    if (start < 0) start = 0;
    if (start > n) start = n;
    if (stop < 0) stop += n;
    if (stop < 0) stop = 0;
    if (stop > n) stop = n;
    if (stop < start) stop = start;
    return std::vector<uint8_t>(data.begin() + static_cast<ptrdiff_t>(start),
                                data.begin() + static_cast<ptrdiff_t>(stop));
}

} // namespace

/* ============================================================================
 * CArchTools (arch.py)
 * ========================================================================== */

std::optional<size_t> CArchTools::vaToOffset(uint64_t va) const {
    if (va < m_baseAddr)
        return std::nullopt;
    const uint64_t off = va - m_baseAddr;
    if (off >= m_data.size())
        return std::nullopt;
    return static_cast<size_t>(off);
}

std::optional<uint64_t> CArchTools::offsetToVa(size_t offset) const {
    if (offset >= m_data.size())
        return std::nullopt;
    return m_baseAddr + offset;
}

std::optional<uint32_t> CArchTools::readU32(size_t offset) const {
    if (offset + 4 > m_data.size())
        return std::nullopt;
    return rdLe32Raw(m_data.data() + offset);
}

std::optional<uint64_t> CArchTools::readU64(size_t offset) const {
    if (offset + 8 > m_data.size())
        return std::nullopt;
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i)
        v |= static_cast<uint64_t>(m_data[offset + static_cast<size_t>(i)]) << (8 * i);
    return v;
}

std::optional<uint32_t> CArchTools::readU32At(int64_t offset) const {
    if (offset >= 0)
        return readU32(static_cast<size_t>(offset));
    if (offset + 4 > static_cast<int64_t>(m_data.size()))
        return std::nullopt;
    const std::vector<uint8_t> s = pySlice(m_data, offset, offset + 4);
    uint32_t v = 0;
    for (size_t i = 0; i < s.size(); ++i)
        v |= static_cast<uint32_t>(s[i]) << (8u * i);
    return v;
}

std::optional<uint64_t> CArchTools::readU64At(int64_t offset) const {
    if (offset >= 0)
        return readU64(static_cast<size_t>(offset));
    if (offset + 8 > static_cast<int64_t>(m_data.size()))
        return std::nullopt;
    const std::vector<uint8_t> s = pySlice(m_data, offset, offset + 8);
    uint64_t v = 0;
    for (size_t i = 0; i < s.size(); ++i)
        v |= static_cast<uint64_t>(s[i]) << (8u * i);
    return v;
}

std::optional<size_t> CArchTools::findSub(const uint8_t *needle, size_t n) const {
    if (n == 0 || m_data.size() < n)
        return std::nullopt;
    for (size_t i = 0; i + n <= m_data.size(); ++i) {
        if (std::memcmp(m_data.data() + i, needle, n) == 0)
            return i;
    }
    return std::nullopt;
}

std::optional<size_t> CArchTools::findString(const std::string &s) const {
    std::vector<uint8_t> withNull(s.begin(), s.end());
    withNull.push_back(0);
    if (const auto pos = findSub(withNull.data(), withNull.size()))
        return pos;
    if (!s.empty()) {
        if (const auto pos = findSub(reinterpret_cast<const uint8_t *>(s.data()), s.size()))
            return pos;
    }
    return std::nullopt;
}

std::optional<int64_t> CArchTools::getBlTarget(size_t offset) const {
    const auto instr = readU32(offset);
    if (!instr)
        return std::nullopt;
    const auto pc = offsetToVa(offset);
    if (!pc)
        return std::nullopt;
    return decodeBl(*instr, static_cast<int64_t>(*pc));
}

std::optional<size_t> CArchTools::getNextBlFromOff(size_t offset) const {
    for (size_t off = offset; off < m_data.size(); off += 4) {
        if (getBlTarget(off).has_value())
            return off;
    }
    return std::nullopt;
}

std::optional<size_t> CArchTools::getPreviousBlFromOff(size_t offset) const {
    if (offset < 4)
        return std::nullopt;
    const size_t limit = (offset > 0x1000u) ? (offset - 0x1000u) : 0u;
    size_t scanOff = offset - 4;
    while (true) {
        if (getBlTarget(scanOff).has_value())
            return scanOff;
        if (scanOff < limit + 4)
            break;
        scanOff -= 4;
    }
    return std::nullopt;
}

/* ============================================================================
 * CArmTools (arm_tools.py)
 * ========================================================================== */

bool CArmTools::isPointerAuth(uint32_t instr) const {
    (void)instr;
    return false;
}

void CArmTools::forceReturn(std::vector<uint8_t> &data, size_t offset,
                            uint32_t value, bool thumb) const {
    if (thumb) {
        const uint16_t movR0 = static_cast<uint16_t>(0x2000u | (value & 0xFFu));
        const uint16_t bxLr = 0x4770u;
        wrLe16(data, offset, movR0);
        wrLe16(data, offset + 2, bxLr);
        return;
    }
    const uint32_t movR0 = 0xE3A00000u | (value & 0xFFu) | ((value << 4) & 0xF00u);
    const uint32_t bxLr = 0xE12FFF1Eu;
    wrLe32(data, offset, movR0);
    wrLe32(data, offset + 4, bxLr);
}

std::optional<int64_t> CArmTools::decodeBl(uint32_t instr, int64_t pc) const {
    const uint32_t opcode = instr & 0xFF000000u;
    if (opcode != 0xEB000000u && opcode != 0xEA000000u)
        return std::nullopt;
    int64_t imm24 = static_cast<int64_t>(instr & 0x00FFFFFFu);
    if ((imm24 & 0x00800000LL) != 0)
        imm24 -= 0x01000000LL;
    return (pc + 8) + (imm24 * 4);
}

bool CArmTools::isBxLr(uint32_t instr) const {
    return (instr & 0x0FFFFFFFu) == 0x012FFF1Eu;
}

bool CArmTools::isPrologue(uint32_t instr) {
    return (instr & 0xFFFF0000u) == 0xE92D0000u && (instr & (1u << 14)) != 0;
}

uint32_t CArmTools::getMovwReg(uint32_t instr) {
    return (instr >> 12) & 0xFu;
}

uint32_t CArmTools::getMovtReg(uint32_t instr) {
    return (instr >> 12) & 0xFu;
}

bool CArmTools::isMovwImm(uint32_t instr, uint32_t imm16) const {
    const auto d = decodeMovw(instr);
    return d.has_value() && d->imm16 == imm16;
}

bool CArmTools::isMovtImm(uint32_t instr, uint32_t imm16) const {
    const auto d = decodeMovt(instr);
    return d.has_value() && d->imm16 == imm16;
}

std::optional<SMovImmResult> CArmTools::decodeSubImm(uint32_t instr) const {
    const uint32_t op = instr & 0x0FF00000u;
    if (op == 0x02400000u || op == 0x00400000u) {
        SMovImmResult r;
        r.rn = (instr >> 16) & 0xFu;
        r.rd = (instr >> 12) & 0xFu;
        r.imm = instr & 0xFFFu;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovImmResult> CArmTools::decodeAddImm(uint32_t instr) const {
    const uint32_t op = instr & 0x0FF00000u;
    if (op == 0x02800000u || op == 0x00800000u) {
        SMovImmResult r;
        r.rn = (instr >> 16) & 0xFu;
        r.rd = (instr >> 12) & 0xFu;
        r.imm = instr & 0xFFFu;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovRegResult> CArmTools::decodeSubReg(uint32_t instr) const {
    if ((instr & 0x0FE00FF0u) == 0x00400000u) {
        SMovRegResult r;
        r.rn = (instr >> 16) & 0xFu;
        r.rd = (instr >> 12) & 0xFu;
        r.rm = instr & 0xFu;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovRegResult> CArmTools::decodeAddReg(uint32_t instr) const {
    if ((instr & 0x0FE00FF0u) == 0x00800000u) {
        SMovRegResult r;
        r.rn = (instr >> 16) & 0xFu;
        r.rd = (instr >> 12) & 0xFu;
        r.rm = instr & 0xFu;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovRdRmResult> CArmTools::decodeMov(uint32_t instr) const {
    if ((instr & 0x0FE00FF0u) == 0x01A00000u) {
        SMovRdRmResult r;
        r.rd = (instr >> 12) & 0xFu;
        r.rm = instr & 0xFu;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovwResult> CArmTools::decodeMovt(uint32_t instr) const {
    if ((instr & 0x0FF00000u) == 0x03400000u) {
        SMovwResult r;
        r.rd = (instr >> 12) & 0xFu;
        const uint32_t imm4 = (instr >> 16) & 0xFu;
        const uint32_t imm12 = instr & 0xFFFu;
        r.imm16 = (imm4 << 12) | imm12;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovwResult> CArmTools::decodeMovw(uint32_t instr) const {
    if ((instr & 0x0FF00000u) == 0x03000000u) {
        SMovwResult r;
        r.rd = (instr >> 12) & 0xFu;
        const uint32_t imm4 = (instr >> 16) & 0xFu;
        const uint32_t imm12 = instr & 0xFFFu;
        r.imm16 = (imm4 << 12) | imm12;
        return r;
    }
    return std::nullopt;
}

std::optional<SLdrPcResult> CArmTools::decodeLdrPc(uint32_t instr, int64_t pc) const {
    if ((instr & 0x0C5F0000u) == 0x041F0000u) {
        const uint32_t uBit = (instr >> 23) & 1u;
        SLdrPcResult r;
        r.rd = (instr >> 12) & 0xFu;
        const int64_t imm12 = static_cast<int64_t>(instr & 0xFFFu);
        const int64_t armPc = pc + 8;
        r.addr = (uBit == 1u) ? (armPc + imm12) : (armPc - imm12);
        return r;
    }
    return std::nullopt;
}

std::optional<size_t> CArmTools::findStringXref(const std::string &s) const {
    const auto strOff = findString(s);
    if (!strOff)
        return std::nullopt;
    const uint64_t strVa = m_baseAddr + *strOff;
    const uint32_t low16 = static_cast<uint32_t>(strVa & 0xFFFFu);
    const uint32_t high16 = static_cast<uint32_t>((strVa >> 16) & 0xFFFFu);

    if (m_data.size() > 8) {
        for (size_t off = 0; off + 8 < m_data.size(); off += 4) {
            const auto instr1 = readU32(off);
            if (!instr1)
                continue;
            if (isMovwImm(*instr1, low16)) {
                const uint32_t reg = getMovwReg(*instr1);
                const size_t lookaheadEnd = std::min(off + 80, m_data.size());
                for (size_t la = off + 4; la < lookaheadEnd; la += 4) {
                    const auto instr2 = readU32(la);
                    if (!instr2)
                        break;
                    if (isMovtImm(*instr2, high16) && getMovtReg(*instr2) == reg)
                        return off;
                }
            }
        }
    }

    if (m_data.size() > 4) {
        for (size_t off = 0; off + 4 < m_data.size(); off += 4) {
            const auto instr = readU32(off);
            if (!instr)
                continue;
            const auto pc = offsetToVa(off);
            if (!pc)
                continue;
            const auto ldr = decodeLdrPc(*instr, static_cast<int64_t>(*pc));
            if (ldr && static_cast<uint64_t>(ldr->addr) == strVa)
                return off;
        }
    }
    return std::nullopt;
}

std::optional<size_t> CArmTools::findFunctionFromString(const std::string &s) const {
    const auto xref = findStringXref(s);
    if (!xref)
        return std::nullopt;
    return findFunctionStartFromOff(*xref);
}

std::optional<size_t> CArmTools::findFunctionStartFromOff(size_t offset) const {
    constexpr size_t kLimit = 0x2000u;
    const size_t searchStart = (offset > kLimit) ? (offset - kLimit) : 0u;
    int64_t off = static_cast<int64_t>(offset);
    const int64_t end = static_cast<int64_t>(searchStart);
    for (; off >= end; off -= 4) {
        const auto instr = readU32At(off);
        if (!instr)
            continue;
        if (isPrologue(*instr)) {
            const auto tmp = readU32At(off - 4);
            const auto tmp2 = readU32At(off - 8);
            if (tmp2.has_value() && tmp.has_value() &&
                *tmp2 == 0xE3510000u && *tmp == 0x012FFF1Eu && off >= 8) {
                return static_cast<size_t>(off - 8);
            }
            return static_cast<size_t>(off);
        }
    }
    return std::nullopt;
}

std::optional<int64_t> CArmTools::findCallArgFromString(const std::string &s,
                                                        uint32_t argIdx) const {
    const auto start = findStringXref(s);
    if (!start)
        return std::nullopt;
    for (size_t off = *start; off < m_data.size(); off += 4) {
        if (getBlTarget(off).has_value())
            return resolveRegisterValue(off, argIdx, 50);
    }
    return std::nullopt;
}

std::optional<int64_t> CArmTools::resolveRegisterValue(size_t at, uint32_t reg,
                                                       uint32_t lookahead) const {
    if (reg >= 16)
        return std::nullopt;
    std::array<uint32_t, 16> registers{};
    size_t currentOff = at;
    for (uint32_t step = 0; step < lookahead; ++step) {
        const auto instr = readU32(currentOff);
        if (!instr)
            return std::nullopt;

        if (const auto movw = decodeMovw(*instr))
            registers[movw->rd] = movw->imm16;
        if (const auto movt = decodeMovt(*instr))
            registers[movt->rd] |= (movt->imm16 << 16);
        if (const auto subReg = decodeSubReg(*instr))
            registers[subReg->rd] = registers[subReg->rn] - registers[subReg->rm];
        else if (const auto subImm = decodeSubImm(*instr))
            registers[subImm->rd] = registers[subImm->rn] - subImm->imm;
        if (const auto addReg = decodeAddReg(*instr))
            registers[addReg->rd] = registers[addReg->rn] + registers[addReg->rm];
        else if (const auto addImm = decodeAddImm(*instr))
            registers[addImm->rd] = registers[addImm->rn] + addImm->imm;
        if (const auto mov = decodeMov(*instr))
            registers[mov->rd] = registers[mov->rm];
        if (const auto ldr = decodeLdrPc(*instr, static_cast<int64_t>(currentOff) + 8)) {
            if (ldr->addr >= 0) {
                if (const auto poolOff = vaToOffset(static_cast<uint64_t>(ldr->addr))) {
                    if (const auto val = readU32(*poolOff))
                        registers[ldr->rd] = *val;
                }
            }
        }
        if ((*instr & 0xFF000000u) == 0xEA000000u)
            return static_cast<int64_t>(registers[reg]);
        if (isBxLr(*instr))
            return static_cast<int64_t>(registers[reg]);
        currentOff += 4;
    }
    return std::nullopt;
}

std::optional<int64_t> CArmTools::resolveRegisterValueBack(size_t at, uint32_t reg,
                                                           uint32_t lookback) const {
    const int64_t start = std::max<int64_t>(
        0, static_cast<int64_t>(at) - static_cast<int64_t>(lookback) * 4);
    uint32_t curReg = reg;
    for (int64_t off = static_cast<int64_t>(at) - 4; off >= start; off -= 4) {
        const auto instr = readU32(static_cast<size_t>(off));
        if (!instr)
            continue;
        const auto pc = offsetToVa(static_cast<size_t>(off));
        if (!pc)
            continue;

        if (const auto ldr = decodeLdrPc(*instr, static_cast<int64_t>(*pc))) {
            if (ldr->rd == curReg && ldr->addr >= 0) {
                if (const auto poolOff = vaToOffset(static_cast<uint64_t>(ldr->addr))) {
                    if (const auto v = readU32(*poolOff))
                        return static_cast<int64_t>(*v);
                }
            }
        }
        if (const auto subReg = decodeSubReg(*instr)) {
            if (subReg->rd == curReg) {
                const auto rnVal = resolveRegisterValue(static_cast<size_t>(off), subReg->rn, lookback);
                const auto rmVal = resolveRegisterValue(static_cast<size_t>(off), subReg->rm, lookback);
                if (rnVal && rmVal)
                    return *rnVal - *rmVal;
            }
        }
        if (const auto mov = decodeMov(*instr)) {
            if (mov->rd == curReg)
                curReg = mov->rm;
        }
        if (const auto movw = decodeMovw(*instr)) {
            if (movw->rd == curReg)
                continue;
        }
        if (const auto movt = decodeMovt(*instr)) {
            if (movt->rd == curReg) {
                const auto lowVal = resolveRegisterValue(static_cast<size_t>(off), movt->rd, lookback);
                if (lowVal)
                    return static_cast<int64_t>((movt->imm16 << 16) | (static_cast<uint32_t>(*lowVal) & 0xFFFFu));
                return static_cast<int64_t>(movt->imm16 << 16);
            }
        }
    }
    return std::nullopt;
}

/* ============================================================================
 * CAarch64Tools (aarch_tools.py)
 * ========================================================================== */

bool CAarch64Tools::isPointerAuth(uint32_t instr) const {
    return instr == 0xD503233Fu || instr == 0xD503237Fu || instr == 0xD50303BFu;
}

void CAarch64Tools::forceReturn(std::vector<uint8_t> &data, size_t offset,
                                uint32_t value, bool thumb) const {
    (void)thumb;
    const uint32_t movX0 = 0xD2800000u | ((value & 0xFFFFu) << 5);
    const uint32_t ret = 0xD65F03C0u;
    wrLe32(data, offset, movX0);
    wrLe32(data, offset + 4, ret);
}

std::optional<int64_t> CAarch64Tools::decodeBl(uint32_t instr, int64_t pc) const {
    const uint32_t opcode = instr & 0xFC000000u;
    if (opcode != 0x94000000u && opcode != 0x14000000u)
        return std::nullopt;
    int64_t off = static_cast<int64_t>(instr & 0x03FFFFFFu);
    if ((off & 0x02000000LL) != 0)
        off -= 0x04000000LL;
    return pc + (off * 4);
}

bool CAarch64Tools::isBxLr(uint32_t instr) const {
    (void)instr;
    return false;
}

std::optional<SMovwResult> CAarch64Tools::decodeMovt(uint32_t instr) const {
    if ((instr & 0x0FF00000u) == 0x03400000u) {
        SMovwResult r;
        r.rd = (instr >> 12) & 0xFu;
        const uint32_t imm4 = (instr >> 16) & 0xFu;
        const uint32_t imm12 = instr & 0xFFFu;
        r.imm16 = (imm4 << 12) | imm12;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovwResult> CAarch64Tools::decodeMovw(uint32_t instr) const {
    if ((instr & 0x0FF00000u) == 0x03000000u) {
        SMovwResult r;
        r.rd = (instr >> 12) & 0xFu;
        const uint32_t imm4 = (instr >> 16) & 0xFu;
        const uint32_t imm12 = instr & 0xFFFu;
        r.imm16 = (imm4 << 12) | imm12;
        return r;
    }
    return std::nullopt;
}

std::optional<SMovImmResult> CAarch64Tools::decodeAddImm(uint32_t instr) const {
    if ((instr & 0xFF000000u) != 0x91000000u)
        return std::nullopt;
    SMovImmResult r;
    r.rn = (instr >> 5) & 0x1Fu;
    r.rd = instr & 0x1Fu;
    const uint32_t imm12 = (instr >> 10) & 0xFFFu;
    const uint32_t shift = (instr >> 22) & 1u;
    r.imm = (shift != 0u) ? (imm12 << 12) : imm12;
    return r;
}

std::optional<SMovImmResult> CAarch64Tools::decodeSubImm(uint32_t instr) const {
    if ((instr & 0xFF000000u) != 0xD1000000u)
        return std::nullopt;
    SMovImmResult r;
    r.rn = (instr >> 5) & 0x1Fu;
    r.rd = instr & 0x1Fu;
    const uint32_t imm12 = (instr >> 10) & 0xFFFu;
    const uint32_t shift = (instr >> 22) & 1u;
    r.imm = (shift != 0u) ? (imm12 << 12) : imm12;
    return r;
}

std::optional<SMovRegResult> CAarch64Tools::decodeSubReg(uint32_t instr) const {
    if ((instr & 0xFF200000u) != 0xCB000000u)
        return std::nullopt;
    SMovRegResult r;
    r.rm = (instr >> 16) & 0x1Fu;
    r.rn = (instr >> 5) & 0x1Fu;
    r.rd = instr & 0x1Fu;
    return r;
}

std::optional<SMovRdRmResult> CAarch64Tools::decodeMovRegister(uint32_t instr) const {
    if ((instr & 0xFFE0FFE0u) != 0xAA0003E0u)
        return std::nullopt;
    SMovRdRmResult r;
    r.rm = (instr >> 16) & 0x1Fu;
    r.rd = instr & 0x1Fu;
    return r;
}

std::optional<SAdrpResult> CAarch64Tools::decodeAdrp(uint32_t instr, int64_t pc) const {
    if ((instr & 0x9F000000u) != 0x90000000u)
        return std::nullopt;
    const uint32_t rd = instr & 0x1Fu;
    const uint32_t immlo = (instr >> 29) & 0x3u;
    const uint32_t immhi = (instr >> 5) & 0x7FFFFu;
    int64_t imm = static_cast<int64_t>((immhi << 2) | immlo);
    if ((imm & 0x100000LL) != 0)
        imm -= 0x200000LL;
    const int64_t page = pc & ~0xFFFLL;
    SAdrpResult r;
    r.page = static_cast<uint64_t>(page + (imm << 12));
    r.rd = rd;
    return r;
}

std::optional<size_t> CAarch64Tools::findMatchingAdd(size_t baseOff, uint32_t reg,
                                                     uint64_t va) const {
    for (size_t off = baseOff + 4; off < baseOff + 64; off += 4) {
        const auto instr = readU32(off);
        if (!instr)
            continue;
        const auto add = decodeAddImm(*instr);
        if (!add)
            continue;
        if (add->rn == reg && ((va & ~0xFFFULL) + add->imm) == va)
            return off;
    }
    return std::nullopt;
}

std::optional<size_t> CAarch64Tools::findStringXref(const std::string &s) const {
    const auto strOff = findString(s);
    if (!strOff)
        return std::nullopt;
    const uint64_t va = m_baseAddr + *strOff;
    const uint64_t page = va & ~0xFFFULL;
    for (size_t off = 0; off < m_data.size(); off += 4) {
        const auto instr = readU32(off);
        if (!instr)
            continue;
        const int64_t pc = static_cast<int64_t>(m_baseAddr + off);
        const auto adrp = decodeAdrp(*instr, pc);
        if (!adrp || adrp->page != page)
            continue;
        if (const auto addOff = findMatchingAdd(off, adrp->rd, va))
            return addOff;
    }
    return std::nullopt;
}

std::optional<size_t> CAarch64Tools::findFunctionFromString(const std::string &s) const {
    const auto xref = findStringXref(s);
    if (!xref)
        return std::nullopt;
    return findFunctionStartFromOff(*xref);
}

std::optional<size_t> CAarch64Tools::findFunctionStartFromOff(size_t offset) const {
    constexpr uint32_t kMask = 0xFFC07FFFu;
    constexpr uint32_t kPattern = 0xA9807BFDu;
    constexpr uint32_t kMaskFallback = 0xFFC003FFu;
    constexpr uint32_t kPatternFallback = 0xA9007BFDu;
    constexpr size_t kLimit = 0x5000u;
    const size_t end = (offset > kLimit) ? (offset - kLimit) : 0u;
    for (size_t off = offset; off > end; off -= 4) {
        const auto instr = readU32(off);
        if (!instr)
            continue;
        if (off >= 4) {
            const auto prev = readU32(off - 4);
            if (!prev)
                continue;
            if (*prev == 0xD503233Fu || *prev == 0xD503237Fu)
                return off - 4;
            if ((*prev & kMaskFallback) == 0xD10003FFu &&
                (*instr & kMaskFallback) == (kPatternFallback & kMaskFallback))
                return off - 4;
        }
        if ((*instr & kMask) == kPattern)
            return off;
        if (off < 4)
            break;
    }
    return std::nullopt;
}

std::optional<int64_t> CAarch64Tools::resolveAdrpPart(size_t fromOff, size_t limit,
                                                      uint32_t reg, uint32_t imm) const {
    size_t off = fromOff;
    while (off > limit) {
        const auto instr = readU32(off);
        if (!instr)
            break;
        const int64_t pc = static_cast<int64_t>(m_baseAddr + off);
        if (const auto adrp = decodeAdrp(*instr, pc)) {
            if (adrp->rd == reg)
                return static_cast<int64_t>(adrp->page + imm);
        }
        if (off < 4)
            break;
        off -= 4;
    }
    return std::nullopt;
}

std::optional<int64_t> CAarch64Tools::resolveRegisterValueBack(size_t at, uint32_t reg,
                                                               uint32_t lookback) const {
    if (reg >= 32)
        return std::nullopt;
    const size_t start = (at > static_cast<size_t>(lookback) * 4u)
                             ? (at - static_cast<size_t>(lookback) * 4u)
                             : 0u;
    std::array<std::optional<int64_t>, 32> registers;
    size_t currentOff = at;
    while (currentOff > start) {
        const auto instr = readU32(currentOff);
        if (instr) {
            const auto pc = offsetToVa(currentOff);
            const int64_t pcVal = pc ? static_cast<int64_t>(*pc) : 0;
            if (const auto adrp = decodeAdrp(*instr, pcVal)) {
                const int64_t page = static_cast<int64_t>(adrp->page);
                if (!registers[adrp->rd].has_value())
                    registers[adrp->rd] = page;
                else
                    registers[adrp->rd] = *registers[adrp->rd] + page;
            } else if (const auto add = decodeAddImm(*instr)) {
                if (registers[add->rn].has_value()) {
                    registers[add->rd] = *registers[add->rn] + static_cast<int64_t>(add->imm);
                } else if (!registers[add->rd].has_value()) {
                    registers[add->rd] = static_cast<int64_t>(add->imm);
                }
            } else if (const auto subReg = decodeSubReg(*instr)) {
                if (registers[subReg->rn].has_value() && registers[subReg->rm].has_value())
                    registers[subReg->rd] = *registers[subReg->rn] - *registers[subReg->rm];
            }
        }
        if (currentOff < 4)
            break;
        currentOff -= 4;
    }
    return registers[reg];
}

std::optional<int64_t> CAarch64Tools::resolveRegisterValue(size_t at, uint32_t reg,
                                                           uint32_t lookahead) const {
    (void)lookahead;
    if (reg >= 32)
        return std::nullopt;
    std::array<std::optional<int64_t>, 32> registers;
    size_t currentOff = at;
    for (int step = 0; step < 100; ++step) {
        const auto instr = readU32(currentOff);
        if (!instr)
            return std::nullopt;
        const auto pc = offsetToVa(currentOff);
        const int64_t pcVal = pc ? static_cast<int64_t>(*pc) : 0;

        if (const auto adrp = decodeAdrp(*instr, pcVal)) {
            registers[adrp->rd] = static_cast<int64_t>(adrp->page);
            currentOff += 4;
            continue;
        }
        if (const auto add = decodeAddImm(*instr)) {
            if (registers[add->rn].has_value())
                registers[add->rd] = *registers[add->rn] + static_cast<int64_t>(add->imm);
            currentOff += 4;
            continue;
        }
        if (const auto subReg = decodeSubReg(*instr)) {
            if (registers[subReg->rn].has_value() && registers[subReg->rm].has_value())
                registers[subReg->rd] = *registers[subReg->rn] - *registers[subReg->rm];
            currentOff += 4;
            continue;
        }
        if ((*instr & 0xFC000000u) == 0x14000000u)
            return registers[reg];
        if ((*instr & 0xFC000000u) == 0x94000000u)
            return registers[reg];
        if (*instr == 0xC0035FD6u) /* RET X30 (Python literal) */
            return registers[reg];
        currentOff += 4;
    }
    return std::nullopt;
}

} // namespace mtk
} // namespace qunlocking
