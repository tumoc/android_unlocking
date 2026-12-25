/*
 * mtk/MtkStorage.cpp
 * Implementation of include/qunlocking/mtk/mtk_storage.h
 * (storage.py Storage/Legacy_Storage + dalegacy_flash_param.py parsers).
 */
#include "qunlocking/mtk/mtk_storage.h"

#include <algorithm>

namespace qunlocking {
namespace mtk {
namespace {

/* Big-endian readers with Python `int.from_bytes` zero-fill semantics:
 * truncated input reads the remaining bytes and zero-fills the rest
 * (Python int.from_bytes(b'') == 0; BytesIO.read past EOF returns b'').
 * `rem()` clamps `size - off` (no size_t underflow past EOF). */
inline size_t rem(size_t off, size_t size) { return (off < size) ? size - off : 0; }

inline uint16_t rdBe16(const uint8_t *p, size_t avail) {
    const uint8_t b0 = (avail > 0) ? p[0] : 0u;
    const uint8_t b1 = (avail > 1) ? p[1] : 0u;
    return static_cast<uint16_t>((static_cast<uint32_t>(b0) << 8) | b1);
}

inline uint32_t rdBe32(const uint8_t *p, size_t avail) {
    uint32_t v = 0;
    for (size_t i = 0; i < 4 && i < avail; ++i) {
        v = (v << 8) | p[i];
    }
    return v;
}

inline uint64_t rdBe64(const uint8_t *p, size_t avail) {
    uint64_t v = 0;
    for (size_t i = 0; i < 8 && i < avail; ++i) {
        v = (v << 8) | p[i];
    }
    return v;
}

} // namespace

/* ============================================================================
 * CStorage (storage.py `Storage`)
 * ========================================================================== */

SMtkStoragePartInfo CStorage::getStorage(const std::optional<std::string> &partType,
                                        uint64_t length) {
    /* flashtype -> storage enum; anything else (incl. None) -> EMMC. */
    EMtkDaStorage storage = EMtkDaStorage::Emmc;
    if (flashType) {
        if (*flashType == "nor") {
            storage = EMtkDaStorage::Nor;
        } else if (*flashType == "nand") {
            storage = EMtkDaStorage::Nand;
        } else if (*flashType == "ufs") {
            storage = EMtkDaStorage::Ufs;
        } else if (*flashType == "sdc") {
            storage = EMtkDaStorage::Sdmmc;
        }
    }
    return partitionTypeAndSize(storage, partType, length);
}

void CStorage::setFlashSize() {
    if (!flashType) return;
    if (*flashType == "emmc") {
        const uint64_t ms[5] = { emmc.gp1Size, emmc.gp2Size, emmc.gp3Size,
                                emmc.gp4Size, emmc.userSize };
        flashSize = *std::max_element(std::begin(ms), std::end(ms));
    } else if (*flashType == "ufs") {
        const uint64_t ms[4] = { ufs.lu0Size, ufs.lu1Size, ufs.lu2Size, ufs.lu3Size };
        flashSize = *std::max_element(std::begin(ms), std::end(ms));
    } else if (*flashType == "nand") {
        flashSize = nand.totalSize;
    } else if (*flashType == "nor") {
        flashSize = nor.availableSize;
    }
    /* Python: no else branch -- flashsize stays None. */
}

SMtkStoragePartInfo CStorage::partitionTypeAndSize(std::optional<EMtkDaStorage> storage,
                                                  const std::optional<std::string> &partType,
                                                  uint64_t length) {
    SMtkStoragePartInfo out;

    const bool xml = isXmlMode();
    const std::string pt = partType.value_or(std::string());

    if (!storage) {
        /* storage.py:217-227 — derive from flashtype; default EMMC. */
        if (flashType && *flashType == "sdc") {
            storage = EMtkDaStorage::Sdmmc;
        } else if (flashType && *flashType == "ufs") {
            storage = EMtkDaStorage::Ufs;
        } else if (flashType && *flashType == "nor") {
            storage = EMtkDaStorage::Nor;
        } else if (flashType && *flashType == "nand") {
            storage = EMtkDaStorage::Nand;
        } else {
            storage = EMtkDaStorage::Emmc;
        }
    }

    const EMtkDaStorage st = *storage;
    if (st == EMtkDaStorage::Emmc || st == EMtkDaStorage::Sdmmc) {
        /* storage.py:229-289 — EMMC/SDMMC branch. NOTE: Python resets the
         * returned storage value to 1 even when SDMMC (0x2) was passed. */
        out.storage = static_cast<uint32_t>(EMtkDaStorage::Emmc);
        if (flashType && *flashType == "emmc") {
            const uint64_t ms[5] = { emmc.gp1Size, emmc.gp2Size, emmc.gp3Size,
                                     emmc.gp4Size, emmc.userSize };
            flashSize = *std::max_element(std::begin(ms), std::end(ms));
            const uint64_t flashsize = flashSize.value_or(0);

            if (!partType || pt == "user") {
                /* Python: `parttype is None or parttype == "user"` -- NOTE:
                 * unlike Legacy_Storage, an empty string is NOT a match here
                 * (falls through to the error branch below). */
                /* idx = ms.index(flashsize) + 1 (first occurrence). */
                size_t idx = 5;
                for (size_t i = 0; i < 5; ++i) {
                    if (ms[i] == flashsize) { idx = i + 1; break; }
                }
                if (xml) {
                    if (idx == 5) {
                        out.xmlPartType = "EMMC-USER";
                    } else {
                        out.xmlPartType = "EMMC-GP" + std::to_string(idx);
                    }
                } else {
                    out.enumPartType = static_cast<int>(EMtkEmmcPartType::User);
                }
                /* Python quirk: the "user" branch does NOT clamp length here
                 * (the final min(length, flashsize) below still applies). */
            } else if (pt == "boot1") {
                if (xml) out.xmlPartType = "EMMC-BOOT1";
                else out.enumPartType = static_cast<int>(EMtkEmmcPartType::Boot1);
                length = (std::min)(length, emmc.boot1Size);
            } else if (pt == "boot2") {
                if (xml) out.xmlPartType = "EMMC-BOOT2";
                else out.enumPartType = static_cast<int>(EMtkEmmcPartType::Boot2);
                length = (std::min)(length, emmc.boot2Size);
            } else if (pt == "gp1" || pt == "gp2" || pt == "gp3" || pt == "gp4") {
                const int gp = pt[2] - '0';
                const uint64_t partSize[4] = { emmc.gp1Size, emmc.gp2Size,
                                              emmc.gp3Size, emmc.gp4Size };
                if (xml) out.xmlPartType = "EMMC-GP" + std::to_string(gp);
                else out.enumPartType = static_cast<int>(EMtkEmmcPartType::Gp1) + (gp - 1);
                length = (std::min)(length, partSize[gp - 1]);
            } else if (pt == "rpmb") {
                if (xml) out.xmlPartType = "EMMC-RPMB";
                else out.enumPartType = static_cast<int>(EMtkEmmcPartType::Rpmb);
                length = (std::min)(length, emmc.rpmbSize);
            } else {
                /* Unknown parttype under "emmc" -> Python `return []`. */
                return out;
            }
        } else {
            /* flashtype != "emmc" (e.g. "sdc"/None) with an EMMC/SDMMC
             * selector -> error branch (storage.py:286-289). */
            return out;
        }
    } else if (st == EMtkDaStorage::Ufs) {
        /* storage.py:290-356. Quirks: xml "boot2" sets flashsize = lu0_size
         * (line 311); xml "user" maps to "UFS-LUA2" (line 296). */
        out.storage = static_cast<uint32_t>(EMtkDaStorage::Ufs);
        /* Python: `parttype == "user" or parttype is None` -- NOTE: unlike
         * the emmc branch there is no `parttype == ""` match here. */
        const bool isUser = (!partType || pt == "user");
        if (isUser) {
            if (!xml) {
                out.enumPartType = static_cast<int>(EMtkUfsPartType::User);
                flashSize = ufs.lu0Size;
            } else {
                out.xmlPartType = "UFS-LUA2";
                flashSize = ufs.lu2Size;
            }
        } else if (pt == "boot1") {
            if (!xml) { out.enumPartType = static_cast<int>(EMtkUfsPartType::Boot1); flashSize = ufs.lu1Size; }
            else { out.xmlPartType = "UFS-LUA0"; flashSize = ufs.lu0Size; }
        } else if (pt == "boot2") {
            if (!xml) { out.enumPartType = static_cast<int>(EMtkUfsPartType::Boot2); flashSize = ufs.lu2Size; }
            else { out.xmlPartType = "UFS-LUA1"; flashSize = ufs.lu0Size; } /* quirk: lu0 */
        } else if (pt == "rpmb") {
            if (!xml) { out.enumPartType = static_cast<int>(EMtkUfsPartType::Rpmb); flashSize = ufs.lu3Size; }
            else { out.xmlPartType = "UFS-LUA3"; flashSize = ufs.lu3Size; }
        } else if (pt == "lu0" || pt == "lu1" || pt == "lu2" || pt == "lu3") {
            /* NOTE (storage.py:320-324): match the string FIRST, THEN assign
             * the enum -- lu0->USER, lu1->BOOT1, lu2->BOOT2, lu3->RPMB
             * (NOT linear: User+lu would give 3,4,5,6). */
            const int lu = pt[2] - '0';
            static const int kLuEnum[4] = {
                static_cast<int>(EMtkUfsPartType::User),  /* lu0 */
                static_cast<int>(EMtkUfsPartType::Boot1), /* lu1 */
                static_cast<int>(EMtkUfsPartType::Boot2), /* lu2 */
                static_cast<int>(EMtkUfsPartType::Rpmb)   /* lu3 */
            };
            const uint64_t luSize[4] = { ufs.lu0Size, ufs.lu1Size, ufs.lu2Size, ufs.lu3Size };
            if (!xml) {
                out.enumPartType = kLuEnum[lu];
                flashSize = luSize[lu];
            } else {
                out.xmlPartType = "UFS-LUA" + std::to_string(lu);
                flashSize = luSize[lu];
            }
        } else {
            return out; /* unknown parttype -> Python `return []` */
        }
    } else if (st == EMtkDaStorage::Nand || st == EMtkDaStorage::NandSlc ||
               st == EMtkDaStorage::NandMlc || st == EMtkDaStorage::NandTlc ||
               st == EMtkDaStorage::NandSpi || st == EMtkDaStorage::NandAmlc) {
        /* storage.py:357-364 */
        out.storage = static_cast<uint32_t>(st);
        if (xml) out.xmlPartType = "NAND-WHOLE";
        else out.enumPartType = static_cast<int>(EMtkEmmcPartType::User);
        flashSize = nand.totalSize;
    } else if (st == EMtkDaStorage::Nor || st == EMtkDaStorage::NorParallel ||
               st == EMtkDaStorage::NorSerial) {
        /* storage.py:365-371 */
        out.storage = static_cast<uint32_t>(st);
        if (xml) out.xmlPartType = "NOR-WHOLE";
        else out.enumPartType = static_cast<int>(EMtkEmmcPartType::User);
        flashSize = nor.availableSize;
    } else {
        /* Python falls through every branch; `min(length, None)` would raise.
         * Modelled as: no clamp, result marked valid (never hit in practice). */
        out.storage = static_cast<uint32_t>(st);
        out.valid = true;
        out.length = length;
        return out;
    }

    /* storage.py:372 — final clamp against the (now set) flashsize. */
    out.length = (std::min)(length, flashSize.value_or(0));
    out.valid = true;
    return out;
}

/* ============================================================================
 * CLegacyStorage (storage.py `Legacy_Storage`)
 * ========================================================================== */

SMtkLegacyPartInfo CLegacyStorage::partitionTypeAndSize(const CStorage &storage,
                                                        const std::optional<std::string> &partType,
                                                        uint64_t length) {
    SMtkLegacyPartInfo out;
    out.partType = static_cast<int>(EMtkEmmcPartType::User); /* default branches */

    const std::string pt = partType.value_or(std::string());
    const std::string flashtype = storage.flashType.value_or(std::string());

    if (flashtype == "emmc") {
        if (!partType || pt.empty() || pt == "user") {
            length = (std::min)(length, emmc.uaSize);
            out.partType = static_cast<int>(EMtkEmmcPartType::User);
        } else if (pt == "boot1") {
            length = (std::min)(length, emmc.boot1Size);
            out.partType = static_cast<int>(EMtkEmmcPartType::Boot1);
        } else if (pt == "boot2") {
            length = (std::min)(length, emmc.boot2Size);
            out.partType = static_cast<int>(EMtkEmmcPartType::Boot2);
        } else if (pt == "gp1" || pt == "gp2" || pt == "gp3" || pt == "gp4") {
            const int gp = pt[2] - '0';
            length = (std::min)(length, emmc.gpSize[gp - 1]);
            out.partType = static_cast<int>(EMtkEmmcPartType::Gp1) + (gp - 1);
        } else if (pt == "rpmb") {
            /* Quirk: RPMB does NOT clamp length (storage.py:157-158). */
            out.partType = static_cast<int>(EMtkEmmcPartType::Rpmb);
        } else {
            /* Unknown parttype: Python leaves parttype None, length untouched
             * (no else branch in the "emmc" chain). */
            out.partType.reset();
            out.length = length;
            return out;
        }
    } else if (flashtype == "nand") {
        out.partType = static_cast<int>(EMtkEmmcPartType::User);
        length = (std::min)(length, nand.nandFlashSize);
    } else if (flashtype == "nor") {
        out.partType = static_cast<int>(EMtkEmmcPartType::User);
        /* norFlashSize is uint32_t (Python int) -- widen for min(). */
        length = (std::min)(length, static_cast<uint64_t>(nor.norFlashSize));
    } else {
        /* "sdc" / None / anything else -> SDMMC sizes. */
        out.partType = static_cast<int>(EMtkEmmcPartType::User);
        length = (std::min)(length, sdc.sdmmcUaSize);
    }

    out.length = length;
    return out;
}

/* ============================================================================
 * dalegacy_flash_param.py parsers (big-endian, zero-fill on truncation)
 * ========================================================================== */

bool parseLegacySdcInfo(const uint8_t *data, size_t size, CLegacyStorage::SSdcInfo &out) {
    if (!data || size == 0) return false;
    size_t off = 0;
    out.sdmmcInfo = rdBe32(data + off, rem(off, size)); off += 4;
    out.sdmmcUaSize = rdBe64(data + off, rem(off, size)); off += 8;
    out.sdmmcCid[0] = rdBe64(data + off, rem(off, size)); off += 8;
    out.sdmmcCid[1] = rdBe64(data + off, rem(off, size));
    return true;
}

bool parseLegacyConfigInfo(const uint8_t *data, size_t size, SLegacyConfigInfo &out) {
    if (!data || size == 0) return false;
    size_t off = 0;
    out.intSramRet = rdBe32(data + off, rem(off, size)); off += 4;
    out.intSramSize = rdBe32(data + off, rem(off, size)); off += 4;
    out.extRamRet = rdBe32(data + off, rem(off, size)); off += 4;
    /* sh.bytes() with rlen == 1 -> single raw byte (0 on truncation). */
    out.extRamType = (off < size) ? data[off] : 0u; off += 1;
    out.extRamChipSelect = (off < size) ? data[off] : 0u; off += 1;
    out.extRamSize = rdBe64(data + off, rem(off, size)); off += 8;
    out.randomId[0] = rdBe64(data + off, rem(off, size)); off += 8;
    out.randomId[1] = rdBe64(data + off, rem(off, size));
    return true;
}

bool parseLegacyNandInfo64(const uint8_t *data, size_t size, CLegacyStorage::SNandInfo64 &out) {
    if (!data || size == 0) return false;
    size_t off = 0;
    out.nandInfo = rdBe32(data + off, rem(off, size)); off += 4;
    out.nandChipSelect = static_cast<uint8_t>((off < size) ? data[off] : 0u); off += 1;
    out.nandFlashId = rdBe16(data + off, rem(off, size)); off += 2;
    out.nandFlashSize = rdBe64(data + off, rem(off, size)); off += 8;
    out.nandFlashIdCount = rdBe16(data + off, rem(off, size));
    return true;
}

bool parseLegacyNandInfo2(const uint8_t *data, size_t size, SLegacyNandInfo2 &out) {
    if (!data || size == 0) return false;
    size_t off = 0;
    out.nandPageSize = rdBe16(data + off, rem(off, size)); off += 2;
    out.nandSpareSize = rdBe16(data + off, rem(off, size)); off += 2;
    out.nandPagesPerBlock = rdBe16(data + off, rem(off, size)); off += 2;
    out.nandIoInterface = static_cast<uint8_t>((off < size) ? data[off] : 0u); off += 1;
    out.nandAddrCycle = static_cast<uint8_t>((off < size) ? data[off] : 0u); off += 1;
    out.nandBmtExist = static_cast<uint8_t>((off < size) ? data[off] : 0u);
    return true;
}

bool parseLegacyNandInfo32(const uint8_t *data, size_t size, SLegacyNandInfo32 &out) {
    if (!data || size == 0) return false;
    size_t off = 0;
    out.nandInfo = rdBe32(data + off, rem(off, size)); off += 4;
    out.nandChipSelect = static_cast<uint8_t>((off < size) ? data[off] : 0u); off += 1;
    out.nandFlashId = rdBe16(data + off, rem(off, size)); off += 2;
    out.nandFlashSize = rdBe32(data + off, rem(off, size)); off += 4;
    out.nandFlashIdCount = rdBe16(data + off, rem(off, size));
    return true;
}

bool parseLegacyEmmcInfo(const uint8_t *data, size_t size, CLegacyStorage::SEmmcInfo &out) {
    if (!data || size == 0) return false;
    size_t off = 0;
    out.emmcRet = rdBe32(data + off, rem(off, size)); off += 4;
    out.boot1Size = rdBe64(data + off, rem(off, size)); off += 8;
    out.boot2Size = rdBe64(data + off, rem(off, size)); off += 8;
    out.rpmbSize = rdBe64(data + off, rem(off, size)); off += 8;
    for (int i = 0; i < 4; ++i) {
        out.gpSize[i] = rdBe64(data + off, rem(off, size));
        off += 8;
    }
    out.uaSize = rdBe64(data + off, rem(off, size)); off += 8;
    out.cid[0] = rdBe64(data + off, rem(off, size)); off += 8;
    out.cid[1] = rdBe64(data + off, rem(off, size)); off += 8;
    /* m_emmc_fwver = sh.bytes(8) -> 8 raw bytes (zero-filled on truncation). */
    out.fwver.assign(8u, 0u);
    for (size_t i = 0; i < 8u && off + i < size; ++i) {
        out.fwver[i] = data[off + i];
    }
    return true;
}

bool parseLegacyNorInfo(const uint8_t *data, size_t size, CLegacyStorage::SNorInfo &out) {
    if (!data || size == 0) return false;
    size_t off = 0;
    out.norRet = rdBe32(data + off, rem(off, size)); off += 4;
    /* m_nor_chip_select = sh.bytes(2) -> 2 raw bytes. */
    out.norChipSelect[0] = (off + 0 < size) ? data[off + 0] : 0u;
    out.norChipSelect[1] = (off + 1 < size) ? data[off + 1] : 0u;
    off += 2;
    out.norFlashId = rdBe16(data + off, rem(off, size)); off += 2;
    out.norFlashSize = rdBe32(data + off, rem(off, size)); off += 4;
    for (int i = 0; i < 4; ++i) {
        out.norFlashDevCode[i] = rdBe16(data + off, rem(off, size));
        off += 2;
    }
    out.norOtpStatus = rdBe32(data + off, rem(off, size)); off += 4;
    out.norOtpSize = rdBe32(data + off, rem(off, size));
    return true;
}

} // namespace mtk
} // namespace qunlocking
