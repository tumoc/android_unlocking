/*
 * include/qunlocking/mtk/mtk_storage.h
 * DA storage info structs, flashtype/parttype resolution and Legacy DA
 * info parsers in C++17.
 *
 * Ports:
 *   - `Library/DA/storage.py`  (StorageType, DaStorage, EmmcPartitionType,
 *     UFSPartitionType, Memory, NandCellUsage, EmmcInfo, NandInfo, NorInfo,
 *     UfsInfo, RamInfo, Storage, Legacy_Storage)
 *   - `Library/DA/legacy/dalegacy_flash_param.py` (Legacy_SdcInfo,
 *     Legacy_ConfigInfo, Legacy_NandInfo64, Legacy_NandInfo2,
 *     Legacy_NandInfo32, Legacy_EmmcInfo, Legacy_NorInfo)
 *
 * Python quirks preserved (documented inline at each site):
 *   - Storage/EmmcInfo/... class-level defaults are *shared class attributes*
 *     in Python (instance writes mutate the class); C++ members are
 *     per-instance -- strictly better, behaviour-compatible for one client.
 *   - `NandCellUsage.CELL_UNI = 0,` trailing comma -> Python tuple; modelled
 *     as plain 0.
 *   - Storage emmc branch: flashtype != "emmc" (e.g. "sdc") with an
 *     EMMC/SDMMC storage selector falls into the *error* branch.
 *   - UFS xml "boot2" branch sets flashsize = lu0_size (storage.py:311).
 *   - UFS "user" xml branch maps to "UFS-LUA2" (not LUA0).
 *   - Unknown parttype -> invalid result (Python `return []`).
 *   - Legacy_Storage.partitiontype_and_size reads the *CStorage* flashtype
 *     (Python `self.daconfig.storage.flashtype`) but sizes from Legacy info.
 *   - Legacy parsers are big-endian (structhelper_io direction='big');
 *     `bytes(rlen=1)` reads raw bytes; truncated input zero-fills (Python
 *     int.from_bytes(b'') == 0).
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_STORAGE_H
#define MOBILEDIT_QUNLOCKING_MTK_STORAGE_H

#include "qunlocking/mtk/mtk_config.h"

#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

/* ============================================================================
 * storage.py enums & constants
 * ========================================================================== */

/* `DaStorage` (MTK_DA_STORAGE_*). */
enum class EMtkDaStorage : uint32_t {
    Emmc        = 0x1,
    Sdmmc       = 0x2,
    Nand        = 0x10,
    NandSlc     = 0x11,
    NandMlc     = 0x12,
    NandTlc     = 0x13,
    NandAmlc    = 0x14,
    NandSpi     = 0x15,
    Nor         = 0x20,
    NorSerial   = 0x21,
    NorParallel = 0x22,
    Ufs         = 0x30
};

/* `EmmcPartitionType` (MTK_DA_EMMC_PART_*). */
enum class EMtkEmmcPartType : int {
    Boot1      = 1,
    Boot2      = 2,
    Rpmb       = 3,
    Gp1        = 4,
    Gp2        = 5,
    Gp3        = 6,
    Gp4        = 7,
    User       = 8,
    End        = 9,
    Boot1Boot2 = 10
};

/* `UFSPartitionType`. */
enum class EMtkUfsPartType : int {
    Boot1 = 1,
    Boot2 = 2,
    User  = 3,
    Rpmb  = 4
};

/* `StorageType` (MTK_DA_HW_STORAGE_*). */
enum class EMtkHwStorageType : int {
    Nor   = 0,
    Nand  = 1,
    Emmc  = 2,
    Sdmmc = 3,
    Ufs   = 4
};

/* `Memory` (M_*). */
enum class EMtkMemory : int {
    Emmc = 1,
    Nand = 2,
    Nor  = 3
};

/* `NandCellUsage` (CELL_*; Python CELL_UNI is a 0-tuple quirk). */
enum class EMtkNandCellUsage : int {
    Uni    = 0,
    Binary = 1,
    Tri    = 2,
    Quad   = 3,
    Penta  = 4,
    Hex    = 5,
    Hept   = 6,
    Oct    = 7
};

/* ============================================================================
 * storage.py info structs
 * ========================================================================== */

struct SEmmcInfo {
    int type = 1;              /* emmc / sdmmc / none */
    uint32_t blockSize = 0x200;
    uint64_t boot1Size = 0;
    uint64_t boot2Size = 0;
    uint64_t rpmbSize = 0;
    uint64_t gp1Size = 0;
    uint64_t gp2Size = 0;
    uint64_t gp3Size = 0;
    uint64_t gp4Size = 0;
    uint64_t userSize = 0;
    std::vector<uint8_t> cid;
    uint32_t fwver = 0;
    std::vector<uint8_t> unknown;
};

struct SNandInfo {
    int type = 1;             /* slc, mlc, spi, none */
    uint32_t pageSize = 0;
    uint32_t blockSize = 0x200;
    uint32_t spareSize = 0;
    uint64_t totalSize = 0;
    uint64_t availableSize = 0;
    uint32_t nandBmtExist = 0;
    uint32_t nandId = 0;
};

struct SNorInfo {
    int type = 1;             /* nor, none */
    uint32_t pageSize = 0;
    uint64_t availableSize = 0;
};

struct SUfsInfo {
    int type = 1;             /* nor, none (Python comment) */
    uint32_t blockSize = 0;
    uint64_t lu0Size = 0;
    uint64_t lu1Size = 0;
    uint64_t lu2Size = 0;
    uint64_t lu3Size = 0;
    std::vector<uint8_t> cid;
    std::vector<uint8_t> fwver;
    std::vector<uint8_t> serial;
};

struct SRamInfo {
    int type = 0;
    uint32_t baseAddress = 0;
    uint64_t size = 0;
};

/* ============================================================================
 * Storage / parttype resolution
 * ========================================================================== */

/* Result of `Storage.partitiontype_and_size` / `get_storage`.
 * Python returns `[storage, parttype, length]` where parttype is an
 * EmmcPartitionType/UFSPartitionType *int* (legacy damode) or a string
 * ("EMMC-USER", "EMMC-GP{n}", "EMMC-BOOT1/2", "EMMC-RPMB", "UFS-LUA0..3",
 * "NAND-WHOLE", "NOR-WHOLE") when `chipconfig.damode == DAmodes.XML`.
 * Modelled as: xmlPartType non-empty <=> XML string result; otherwise
 * enumPartType holds the numeric enum. `valid == false` mirrors Python's
 * `return []` (unknown parttype / sdc-in-emmc-branch). */
struct SMtkStoragePartInfo {
    uint32_t storage = 0;      /* EMtkDaStorage value (storage[0]) */
    int enumPartType = 0;      /* Emmc/Ufs partition type when !xmlPartType.empty() */
    std::string xmlPartType;   /* XML-mode part name */
    uint64_t length = 0;      /* length[2], clamped against the part size */
    bool valid = false;
};

class CStorage {
public:
    explicit CStorage(const SMtkClientConfig &config) : m_config(&config) {}

    SEmmcInfo emmc;
    SUfsInfo ufs;
    SNandInfo nand;
    SNorInfo nor;
    SRamInfo sram;
    SRamInfo dram;
    std::optional<std::string> flashType;   /* "emmc"/"ufs"/"nand"/"nor"/"sdc"/None */
    std::optional<uint64_t> flashSize;      /* Python None until set */

    const SMtkClientConfig &config() const { return *m_config; }

    /* `Storage.get_storage(parttype, length)`: flashtype -> storage enum
     * (else EMMC), then partitionTypeAndSize. */
    SMtkStoragePartInfo getStorage(const std::optional<std::string> &partType,
                                   uint64_t length);

    /* `Storage.set_flash_size`: max of part sizes per flashtype. */
    void setFlashSize();

    /* `Storage.partitiontype_and_size(storage, parttype, length)`.
     * `storage` nullopt -> derive from flashType. Mutates flashSize in the
     * emmc/ufs/nand/nor branches (Python behaviour). */
    SMtkStoragePartInfo partitionTypeAndSize(std::optional<EMtkDaStorage> storage,
                                             const std::optional<std::string> &partType,
                                             uint64_t length);

private:
    bool isXmlMode() const {
        return m_config && m_config->chipConfig.damode &&
               *m_config->chipConfig.damode == EMtkDaMode::Xml;
    }

    const SMtkClientConfig *m_config = nullptr;
};

/* Result of `Legacy_Storage.partitiontype_and_size` (Python returns
 * `(length, parttype)` -- note the reversed tuple order; C++ uses named
 * members). `partType` nullopt mirrors Python `None`: in the "emmc" branch
 * an unknown parttype string falls through every elif without assignment. */
struct SMtkLegacyPartInfo {
    std::optional<int> partType; /* EmmcPartitionType value; nullopt = None */
    uint64_t length = 0;
};

class CLegacyStorage {
public:
    /* dalegacy_flash_param Legacy_*Info members (see below). */
    struct SEmmcInfo {
        uint32_t emmcRet = 0;
        uint64_t boot1Size = 0;
        uint64_t boot2Size = 0;
        uint64_t rpmbSize = 0;
        uint64_t gpSize[4] = { 0, 0, 0, 0 };
        uint64_t uaSize = 0;
        uint64_t cid[2] = { 0, 0 };
        std::vector<uint8_t> fwver; /* 8 raw bytes */
    };
    struct SNandInfo64 {
        uint32_t nandInfo = 0;
        uint8_t nandChipSelect = 0;
        uint16_t nandFlashId = 0;
        uint64_t nandFlashSize = 0;
        uint16_t nandFlashIdCount = 0;
    };
    struct SNorInfo {
        uint32_t norRet = 0;
        uint8_t norChipSelect[2] = { 0, 0 }; /* sh.bytes(2) -> 2 raw bytes */
        uint16_t norFlashId = 0;
        uint32_t norFlashSize = 0;
        uint16_t norFlashDevCode[4] = { 0, 0, 0, 0 };
        uint32_t norOtpStatus = 0;
        uint32_t norOtpSize = 0;
        /* IoT polymorphism: `NorInfoIoT`/`NorInfoIoT2523`
         * (dalegacy_iot_flash_param.py) also parse `m_nor_base_addr` (NOR
         * physical offset); plain `Legacy_NorInfo` does not have it.
         * `DAloader.writestate` + `mtk_da_handler` read it for IoT dacodes.
         * nullopt = non-IoT NOR info. */
        std::optional<uint32_t> baseAddr;
        /* `Legacy_NorInfo.m_sdmmc_ua_size` is declared but never parsed
         * (dead field in Python) -- omitted. */
    };
    struct SSdcInfo {
        uint32_t sdmmcInfo = 0;
        uint64_t sdmmcUaSize = 0;
        uint64_t sdmmcCid[2] = { 0, 0 };
    };

    SEmmcInfo emmc;
    SNandInfo64 nand;
    SNorInfo nor;
    SSdcInfo sdc;
    std::optional<std::string> flashType;    /* Python: flashtype = None */
    std::optional<uint64_t> flashSize;       /* Python: flashsize = None */
    std::optional<std::string> flashConfig;  /* Python: flashconfig = None */

    /* `Legacy_Storage.partitiontype_and_size(parttype, length)`.
     * Branches on `storage.flashType` (Python reads daconfig.storage, i.e.
     * the CStorage flashtype) and clamps against Legacy info sizes.
     * partType nullopt/""/"user" -> USER; "boot1"/"boot2"/"gp1".."gp4"/
     * "rpmb" -> matching EmmcPartitionType. RPMB does NOT clamp length
     * (Python quirk). Unknown flashtype -> SDMMC sizes. */
    SMtkLegacyPartInfo partitionTypeAndSize(const CStorage &storage,
                                            const std::optional<std::string> &partType,
                                            uint64_t length);
};

/* ============================================================================
 * dalegacy_flash_param.py info parsers (all big-endian)
 * ========================================================================== */

/* Legacy_SdcInfo: dword + qword + 2 qwords (28 bytes). */
bool parseLegacySdcInfo(const uint8_t *data, size_t size, CLegacyStorage::SSdcInfo &out);

/* Legacy_ConfigInfo: 3 dwords + 2 bytes + qword + 2 qwords (38 bytes). */
struct SLegacyConfigInfo {
    uint32_t intSramRet = 0;
    uint32_t intSramSize = 0;
    uint32_t extRamRet = 0;
    uint8_t extRamType = 0;        /* sh.bytes() -> 1 raw byte */
    uint8_t extRamChipSelect = 0;  /* sh.bytes() -> 1 raw byte */
    uint64_t extRamSize = 0;
    uint64_t randomId[2] = { 0, 0 };
};
bool parseLegacyConfigInfo(const uint8_t *data, size_t size, SLegacyConfigInfo &out);

/* Legacy_NandInfo64: dword + byte + word + qword + word (17 bytes). */
bool parseLegacyNandInfo64(const uint8_t *data, size_t size,
                           CLegacyStorage::SNandInfo64 &out);

/* Legacy_NandInfo2: 3 words + 3 bytes (9 bytes). */
struct SLegacyNandInfo2 {
    uint16_t nandPageSize = 0;
    uint16_t nandSpareSize = 0;
    uint16_t nandPagesPerBlock = 0;
    uint8_t nandIoInterface = 0;
    uint8_t nandAddrCycle = 0;
    uint8_t nandBmtExist = 0;
};
bool parseLegacyNandInfo2(const uint8_t *data, size_t size, SLegacyNandInfo2 &out);

/* Legacy_NandInfo32: like NandInfo64 but 32-bit flash size (13 bytes). */
struct SLegacyNandInfo32 {
    uint32_t nandInfo = 0;
    uint8_t nandChipSelect = 0;
    uint16_t nandFlashId = 0;
    uint32_t nandFlashSize = 0;
    uint16_t nandFlashIdCount = 0;
};
bool parseLegacyNandInfo32(const uint8_t *data, size_t size, SLegacyNandInfo32 &out);

/* Legacy_EmmcInfo: dword + 3 qwords + 4 qwords + qword + 2 qwords + 8 bytes
 * (92 bytes). fwver is raw bytes(8). */
bool parseLegacyEmmcInfo(const uint8_t *data, size_t size, CLegacyStorage::SEmmcInfo &out);

/* Legacy_NorInfo: dword + 2 bytes + word + dword + 4 words + 2 dwords
 * (28 bytes). Note: Python also declares `m_sdmmc_ua_size` but never parses
 * it (dead field -- omitted here). */
bool parseLegacyNorInfo(const uint8_t *data, size_t size, CLegacyStorage::SNorInfo &out);

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_STORAGE_H */
