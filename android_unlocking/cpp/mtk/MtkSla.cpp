/*
 * mtk/MtkSla.cpp
 * `Library/Auth/sla.py` RSA helpers + generated key tables.
 *
 * Bignum: fixed little-endian uint32-limb schoolbook multiply with
 * bit-at-a-time modular reduction (obviously-correct; the widest table key
 * is 1024-bit so modpow cost stays in the milliseconds).
 */
#include "qunlocking/mtk/mtk_sla.h"

#include "mtk_sla_keys_data.inc" /* detail::kBromSlaKeyData / kDaSlaKeyData */

#include <algorithm>
#include <stdexcept>

namespace qunlocking {
namespace mtk {

namespace {

/* Little-endian uint32 limbs (limb[0] = least significant). */
using SBigNum = std::vector<uint32_t>;

SBigNum bnFromBe(const std::vector<uint8_t> &be) {
    SBigNum v;
    v.reserve((be.size() + 3) / 4);
    /* Consume 4 bytes at a time from the TAIL so the least-significant
     * chunk is pushed first (limb[0] = least significant). */
    size_t pos = be.size();
    while (pos > 0) {
        const size_t chunk = (pos >= 4) ? 4 : pos;
        pos -= chunk;
        uint32_t limb = 0;
        for (size_t b = 0; b < chunk; ++b) {
            limb = (limb << 8) | be[pos + b];
        }
        v.push_back(limb);
    }
    return v;
}

std::vector<uint8_t> bnToBe(const SBigNum &v, size_t k) {
    /* long_to_bytes(m, k): big-endian, left zero-pad to k, keep low k bytes.
     * v[0] is the LEAST-significant limb -> it occupies the LAST 4 bytes;
     * each limb's bytes are emitted LSB-first at descending addresses. */
    std::vector<uint8_t> out(k, 0u);
    size_t pos = k;
    for (size_t i = 0; i < v.size(); ++i) {
        uint32_t limb = v[i];
        for (int b = 0; b < 4 && pos > 0; ++b) {
            out[--pos] = static_cast<uint8_t>(limb & 0xFFu);
            limb >>= 8;
        }
    }
    return out;
}

bool bnIsZero(const SBigNum &v) {
    for (const uint32_t l : v) {
        if (l != 0u) return false;
    }
    return true;
}

int bnBitLen(const SBigNum &v) {
    for (size_t i = v.size(); i-- > 0;) {
        if (v[i] != 0u) {
            int bits = 0;
            for (uint32_t l = v[i]; l; l >>= 1) ++bits;
            return static_cast<int>(i) * 32 + bits;
        }
    }
    return 0;
}

size_t bnByteLen(const SBigNum &v) {
    const int bits = bnBitLen(v);
    return (bits + 7) / 8; /* ceil_div(size(n), 8) -- Cryptodome `size` */
}

SBigNum bnMul(const SBigNum &a, const SBigNum &b) {
    SBigNum r(a.size() + b.size(), 0u);
    for (size_t i = 0; i < a.size(); ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < b.size(); ++j) {
            const uint64_t cur =
                static_cast<uint64_t>(a[i]) * b[j] + r[i + j] + carry;
            r[i + j] = static_cast<uint32_t>(cur & 0xFFFFFFFFull);
            carry = cur >> 32;
        }
        size_t k = i + b.size();
        while (carry != 0u && k < r.size()) {
            const uint64_t cur = static_cast<uint64_t>(r[k]) + carry;
            r[k] = static_cast<uint32_t>(cur & 0xFFFFFFFFull);
            carry = cur >> 32;
            ++k;
        }
        if (carry != 0u && k == r.size()) r.push_back(static_cast<uint32_t>(carry));
    }
    return r;
}

/* r >= m (both normalized to the same limb count, zero-extended). */
bool bnCmpGE(const SBigNum &r, const SBigNum &m) {
    const size_t n = (std::max)(r.size(), m.size());
    for (size_t i = n; i-- > 0;) {
        const uint32_t rv = (i < r.size()) ? r[i] : 0u;
        const uint32_t mv = (i < m.size()) ? m[i] : 0u;
        if (rv != mv) return rv > mv;
    }
    return true; /* equal */
}

SBigNum bnSub(const SBigNum &r, const SBigNum &m) {
    SBigNum out = r;
    /* Guard: bnCmpGE may report r >= m when m carries leading zero limbs
     * (r.size() < m.size()); zero-extend `out` so out[j] stays in bounds. */
    if (out.size() < m.size()) out.resize(m.size(), 0u);
    uint64_t borrow = 0;
    for (size_t j = 0; j < m.size(); ++j) {
        const uint64_t mv = static_cast<uint64_t>(m[j]) + borrow;
        if (static_cast<uint64_t>(out[j]) >= mv) {
            out[j] = static_cast<uint32_t>(static_cast<uint64_t>(out[j]) - mv);
            borrow = 0u;
        } else {
            out[j] = static_cast<uint32_t>(
                static_cast<uint64_t>(out[j]) + (1ull << 32) - mv);
            borrow = 1u;
        }
    }
    /* bnCmpGE guarantees r >= m, so borrow must end at 0; the loop is a
     * safety net propagating it through the high zero limbs. */
    for (size_t j = m.size(); borrow != 0u && j < out.size(); ++j) {
        if (out[j] != 0u) {
            out[j] -= 1u;
            borrow = 0u;
        } else {
            out[j] = 0xFFFFFFFFu;
        }
    }
    return out;
}

SBigNum bnMod(const SBigNum &v, const SBigNum &m) {
    if (bnIsZero(m)) return v; /* mod 0 -> identity (never hit in practice) */
    SBigNum r{ 0u };
    const int totalBits = static_cast<int>(v.size()) * 32;
    for (int bit = totalBits - 1; bit >= 0; --bit) {
        /* r = (r << 1) | bit(v, bit) */
        const uint32_t vBit = (v[static_cast<size_t>(bit / 32)] >>
                               (bit % 32)) & 1u;
        uint32_t carry = vBit;
        for (uint32_t &l : r) {
            const uint32_t next = l >> 31;
            l = (l << 1) | carry;
            carry = next;
        }
        if (carry != 0u) r.push_back(carry);
        if (bnCmpGE(r, m)) r = bnSub(r, m);
    }
    return r;
}

SBigNum bnModMul(const SBigNum &a, const SBigNum &b, const SBigNum &m) {
    return bnMod(bnMul(a, b), m);
}

/* pow(base, exp, m) -- square-and-multiply from the exponent MSB. */
SBigNum bnModPow(const SBigNum &base, const SBigNum &exp, const SBigNum &m) {
    SBigNum result{ 1u };
    if (bnIsZero(m)) return result;
    SBigNum acc = bnMod(base, m);
    int top = -1;
    for (size_t i = exp.size(); i-- > 0;) {
        if (exp[i] != 0u) {
            int bits = -1;
            for (int b = 31; b >= 0; --b) {
                if ((exp[i] >> b) & 1u) { bits = b; break; }
            }
            top = static_cast<int>(i) * 32 + bits;
            break;
        }
    }
    if (top < 0) return bnMod(result, m); /* exp == 0 */
    for (int bit = top; bit >= 0; --bit) {
        result = bnModMul(result, result, m);
        const uint32_t eLimb = exp[static_cast<size_t>(bit / 32)];
        if ((eLimb >> (bit % 32)) & 1u) {
            result = bnModMul(result, acc, m);
        }
    }
    return result;
}

std::vector<uint8_t> hexToBe(const std::string &hex) {
    std::vector<uint8_t> out;
    const size_t pairs = hex.size() / 2;
    out.reserve(pairs);
    auto nib = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
        if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
        return -1;
    };
    for (size_t i = 0; i + 1 < hex.size(); i += 2) {
        const int hi = nib(hex[i]);
        const int lo = nib(hex[i + 1]);
        if (hi < 0 || lo < 0) throw std::invalid_argument("sla key: bad hex");
        out.push_back(static_cast<uint8_t>((hi << 4) | lo));
    }
    return out;
}

std::vector<SMtkSlaKey> parseKeyTable(const SSlaKeyData *rows, size_t count) {
    std::vector<SMtkSlaKey> keys;
    keys.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        SMtkSlaKey k;
        k.vendor = rows[i].vendor;
        k.name = rows[i].name;
        k.d = hexToBe(rows[i].dHex);
        k.n = hexToBe(rows[i].nHex);
        k.e = hexToBe(rows[i].eHex);
        keys.push_back(std::move(k));
    }
    return keys;
}

/* Adjacent-pair byte swap (Python `data[i], data[i+1] = data[i+1], data[i]`
 * for i in range(0, len, 2)). Odd tail: Python would IndexError; clamp. */
void swapPairs(std::vector<uint8_t> &v) {
    for (size_t i = 0; i + 1 < v.size(); i += 2) {
        std::swap(v[i], v[i + 1]);
    }
}

} // namespace

const std::vector<SMtkSlaKey> &bromSlaKeys() {
    static const std::vector<SMtkSlaKey> keys =
        parseKeyTable(detail::kBromSlaKeyData, detail::kBromSlaKeyDataCount);
    return keys;
}

const std::vector<SMtkSlaKey> &daSlaKeys() {
    static const std::vector<SMtkSlaKey> keys =
        parseKeyTable(detail::kDaSlaKeyData, detail::kDaSlaKeyDataCount);
    return keys;
}

std::vector<uint8_t> customizedSign(const std::vector<uint8_t> &modulusBe,
                                   const std::vector<uint8_t> &exponentBe,
                                   const std::vector<uint8_t> &msgBe) {
    const SBigNum mod = bnFromBe(modulusBe);
    const size_t k = bnByteLen(mod);
    /* em = 00 01 || FF * (k - len(msg) - 3) || 00 || msg
     * (negative padding count -> no padding, Python quirk). */
    std::vector<uint8_t> em;
    em.reserve(k + 3);
    em.push_back(0x00);
    em.push_back(0x01);
    if (msgBe.size() + 3 <= k) {
        em.insert(em.end(), k - msgBe.size() - 3, 0xFFu);
    }
    em.push_back(0x00);
    em.insert(em.end(), msgBe.begin(), msgBe.end());

    const SBigNum sig = bnModPow(bnFromBe(em), bnFromBe(exponentBe), mod);
    return bnToBe(sig, k);
}

std::vector<uint8_t> generateBromSlaChallenge(const std::vector<uint8_t> &modulusBe,
                                              const std::vector<uint8_t> &exponentBe,
                                              const std::vector<uint8_t> &data) {
    std::vector<uint8_t> swapped = data;
    swapPairs(swapped);
    std::vector<uint8_t> msg = customizedSign(modulusBe, exponentBe, swapped);
    swapPairs(msg);
    return msg;
}

} // namespace mtk
} // namespace qunlocking
