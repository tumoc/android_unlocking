/*
 * include/qunlocking/mtk/mtk_sla.h
 * OEM SLA (Serial Link Authentication) RSA helpers in C++17.
 *
 * Ports:
 *   - `Library/Auth/sla.py`      (`customized_sign`,
 *                                 `generate_brom_sla_challenge`)
 *   - `Library/Auth/sla_keys.py` (`brom_sla_keys` -> generated .inc table;
 *                                 `da_sla_keys` table reserved for the Ext
 *                                 layer / P4 OAEP signer)
 *
 * `generate_da_sla_signature` (PKCS#1 v1.5-OAEP-SHA256) is consumed by
 * xflash_lib/xml_lib only, so it lands with the Ext layer (P4) -- the key
 * table is generated here already.
 *
 * Python quirks preserved (documented inline at each site):
 *   - `customized_sign` padding: `b'\xFF' * (k - len(msg) - 3)`; a negative
 *     count yields NO padding bytes (Python negative repetition == b'').
 *   - `generate_brom_sla_challenge` byte-swaps the challenge AND the
 *     response (adjacent pair swap; Python indexes data[i + 1] so an odd
 *     length would IndexError -- device challenges are even, C++ clamps).
 *   - `handle_sla` calls `customized_sign(d, e, data)` with the ARGUMENT
 *     SWAP `d=key.n, e=key.d`: modulus = key.n, exponent = key.d. The swap
 *     lives in the consumer (MtkPreloader), not here.
 *   - Bignum is a fixed little-endian uint32-limb schoolbook implementation
 *     (no OpenSSL dependency in the acquisition layer); `long_to_bytes(m, k)`
 *     maps to `bnToBe(m, k)` (zero-pad left / keep low k bytes).
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_SLA_H
#define MOBILEDIT_QUNLOCKING_MTK_SLA_H

#include <cstdint>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

/* Raw generated key row (big-endian lowercase hex strings).
 * `dHex` private exponent, `nHex` modulus, `eHex` public exponent
 * ("010001" == 65537). */
struct SSlaKeyData {
    const char *vendor;
    const char *name;
    const char *dHex;
    const char *nHex;
    const char *eHex;
};

/* Parsed SLA key: big-endian byte blobs (same width as the hex source). */
struct SMtkSlaKey {
    std::string vendor;
    std::string name;
    std::vector<uint8_t> d; /* private exponent */
    std::vector<uint8_t> n; /* modulus          */
    std::vector<uint8_t> e; /* public exponent  */
};

/* `brom_sla_keys` (36 entries, Python source order). */
const std::vector<SMtkSlaKey> &bromSlaKeys();

/* `da_sla_keys` (8 entries) -- consumed by the Ext layer (P4). */
const std::vector<SMtkSlaKey> &daSlaKeys();

/* `sla.py customized_sign(n, e, msg)`: em = 00 01 FF..FF 00 msg,
 * sig = long_to_bytes(em^e mod n, k) with k = ceil(bitlen(n)/8). */
std::vector<uint8_t> customizedSign(const std::vector<uint8_t> &modulusBe,
                                    const std::vector<uint8_t> &exponentBe,
                                    const std::vector<uint8_t> &msgBe);

/* `sla.py generate_brom_sla_challenge(data, d, e)`: pair-swap `data`,
 * customized_sign(mod, exp, data), pair-swap the signature.
 * NOTE: handle_sla passes d=key.n, e=key.d (argument swap) -- callers wire
 * that; this function takes the raw (modulus, exponent) pair. */
std::vector<uint8_t> generateBromSlaChallenge(const std::vector<uint8_t> &modulusBe,
                                              const std::vector<uint8_t> &exponentBe,
                                              const std::vector<uint8_t> &data);

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_SLA_H */
