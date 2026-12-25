/*
 * mtk_brom_config_data.inc — GENERATED FILE — DO NOT EDIT.
 * Regenerate: python tools/gen_mtk_brom_config.py --mtk-root F:\\tools\\mtkclient
 *
 * Source of truth: mtkclient/config/brom_config.py
 *   - hwconfig : 89 chip entries -> detail::ChipConfigTable()
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_DATA_INC
#define MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_DATA_INC

#include "qunlocking/mtk/mtk_brom_config.h"

namespace qunlocking {
namespace mtk {
namespace detail {

/* Port of `hwconfig`, sorted by hwcode. */
inline const std::unordered_map<uint16_t, SMtkChipConfig>& ChipConfigTable() {
    static const std::unordered_map<uint16_t, SMtkChipConfig> table = [] {
        std::unordered_map<uint16_t, SMtkChipConfig> t;
        /* 0x0279 MT6797/MT6767 */
        {
            SMtkChipConfig& c = t[0x0279];
            c.name = "MT6797/MT6767";
            c.description = "Helio X23/X25/X27";
            c.loader = "mt6797_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006797u;
            c.meidAddr = 0x001030ACu;
            c.miscLock = 0x10002050u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x0010276Cu, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027B0u, 0x00009EACu };
            c.ctrlBuffer = 0x00103058u;
            c.cmdHandler = 0x0000AA3Fu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000A18Cu, 0x0000A354u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0321 MT6735/T,MT8735A */
        {
            SMtkChipConfig& c = t[0x0321];
            c.name = "MT6735/T,MT8735A";
            c.loader = "mt6735_payload.bin";
            c.var1 = 0x00000028u;
            c.watchdog = 0x10212000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10217C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x10008000u;
            c.gcpuBase = 0x10216000u;
            c.dacode = 0x00006735u;
            c.meidAddr = 0x001030B0u;
            c.miscLock = 0x10001838u;
            c.efuseAddr = 0x11C50000u;
            c.blacklist = { { 0x00102760u, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A0u, 0x000095F8u };
            c.ctrlBuffer = 0x0010305Cu;
            c.cmdHandler = 0x0000A17Fu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x000098CCu, 0x00009A94u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x0326 MT6755/MT6750/M/T/S */
        {
            SMtkChipConfig& c = t[0x0326];
            c.name = "MT6755/MT6750/M/T/S";
            c.description = "Helio P10/P15/P18";
            c.loader = "mt6755_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006755u;
            c.meidAddr = 0x001030ACu;
            c.miscLock = 0x10001838u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x0010276Cu, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027B0u, 0x00009A6Cu };
            c.ctrlBuffer = 0x00103058u;
            c.cmdHandler = 0x0000A5FFu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x00009D4Cu, 0x00009F14u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0335 MT6737M/MT6735G */
        {
            SMtkChipConfig& c = t[0x0335];
            c.name = "MT6737M/MT6735G";
            c.loader = "mt6737_payload.bin";
            c.var1 = 0x00000028u;
            c.watchdog = 0x10212000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10217C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x10008000u;
            c.gcpuBase = 0x10216000u;
            c.dacode = 0x00006735u;
            c.meidAddr = 0x001030B0u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102760u, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A0u, 0x00009608u };
            c.ctrlBuffer = 0x0010305Cu;
            c.cmdHandler = 0x0000A18Fu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x000098DCu, 0x00009AA4u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x0337 MT6753 */
        {
            SMtkChipConfig& c = t[0x0337];
            c.name = "MT6753";
            c.loader = "mt6753_payload.bin";
            c.var1 = 0x00000028u;
            c.watchdog = 0x10212000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10217C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x10008000u;
            c.gcpuBase = 0x10216000u;
            c.dacode = 0x00006735u;
            c.meidAddr = 0x001030B0u;
            c.miscLock = 0x10001838u;
            c.blacklist = { { 0x00102760u, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A0u, 0x00009668u };
            c.ctrlBuffer = 0x0010305Cu;
            c.cmdHandler = 0x0000A1EFu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000993Cu, 0x00009B04u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x0507 MT6759 */
        {
            SMtkChipConfig& c = t[0x0507];
            c.name = "MT6759";
            c.description = "Helio P30";
            c.watchdog = 0x10210000u;
            c.uart = 0x11020000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.apDmaMem = 0x010301A0u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006758u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x0551 MT6757/MT6757D */
        {
            SMtkChipConfig& c = t[0x0551];
            c.name = "MT6757/MT6757D";
            c.description = "Helio P20";
            c.loader = "mt6757_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006757u;
            c.meidAddr = 0x001030B4u;
            c.miscLock = 0x10001838u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102774u, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027B8u, 0x00009C2Cu };
            c.ctrlBuffer = 0x00103060u;
            c.cmdHandler = 0x0000A8FBu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000A030u, 0x0000A0E8u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0562 MT6799 */
        {
            SMtkChipConfig& c = t[0x0562];
            c.name = "MT6799";
            c.description = "Helio X30/X35";
            c.loader = "mt6799_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10211000u;
            c.uart = 0x11020000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x11B30000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x11B20000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006799u;
            c.meidAddr = 0x001033B8u;
            c.socidAddr = 0x001033C8u;
            c.efuseAddr = 0x11F10000u;
            c.blacklist = { { 0x00102870u, 0x00000000u }, { 0x00107070u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001028B4u, 0x0000F5ACu };
            c.ctrlBuffer = 0x001032F0u;
            c.cmdHandler = 0x000102C3u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000F9C0u, 0x0000FA78u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0571 MT0571 */
        {
            SMtkChipConfig& c = t[0x0571];
            c.name = "MT0571";
            c.watchdog = 0x10007000u;
            c.dacode = 0x00000571u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x0598 ELBRUS/MT0598 */
        {
            SMtkChipConfig& c = t[0x0598];
            c.name = "ELBRUS/MT0598";
            c.watchdog = 0x10211000u;
            c.uart = 0x11020000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10224000u;
            c.dacode = 0x00000598u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x0601 MT6750 */
        {
            SMtkChipConfig& c = t[0x0601];
            c.name = "MT6750";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006755u;
            c.miscLock = 0x10001838u;
            c.efuseAddr = 0x10206000u;
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0633 MT6570/MT8321 */
        {
            SMtkChipConfig& c = t[0x0633];
            c.name = "MT6570/MT8321";
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x80001000u;
            c.cqdmaBase = 0x1020AC00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x1020D000u;
            c.dacode = 0x00006570u;
            c.efuseAddr = 0x10009000u;
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0688 MT6758 */
        {
            SMtkChipConfig& c = t[0x0688];
            c.name = "MT6758";
            c.description = "Helio P30";
            c.loader = "mt6758_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10211000u;
            c.uart = 0x11020000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10200000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x10080000u;
            c.dxccBase = 0x11240000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006758u;
            c.meidAddr = 0x00102BF8u;
            c.socidAddr = 0x00102C08u;
            c.efuseAddr = 0x10450000u;
            c.blacklist = { { 0x00102830u, 0x00000000u }, { 0x00106A60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102874u, 0x0000D860u };
            c.ctrlBuffer = 0x00102B28u;
            c.cmdHandler = 0x0000E58Du;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000DC74u, 0x0000DD2Cu };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0690 MT6763 */
        {
            SMtkChipConfig& c = t[0x0690];
            c.name = "MT6763";
            c.description = "Helio P23";
            c.loader = "mt6763_payload.bin";
            c.var1 = 0x0000007Fu;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006763u;
            c.meidAddr = 0x00102B78u;
            c.socidAddr = 0x00102B88u;
            c.provAddr = 0x00106804u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11F10000u;
            c.blacklist = { { 0x00102834u, 0x00000000u }, { 0x00106CA4u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102878u, 0x0000D66Cu };
            c.ctrlBuffer = 0x00102A90u;
            c.cmdHandler = 0x0000E383u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000DA80u, 0x0000DB38u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0699 MT6739/MT6731/MT8765 */
        {
            SMtkChipConfig& c = t[0x0699];
            c.name = "MT6739/MT6731/MT8765";
            c.loader = "mt6739_payload.bin";
            c.var1 = 0x000000B4u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006739u;
            c.meidAddr = 0x00102AF8u;
            c.socidAddr = 0x00102B08u;
            c.provAddr = 0x0010720Cu;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C00000u;
            c.blacklist = { { 0x0010282Cu, 0x00000000u }, { 0x001076ACu, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102870u, 0x0000DF1Cu };
            c.ctrlBuffer = 0x00102A28u;
            c.cmdHandler = 0x0000EC49u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000E330u, 0x0000E3E8u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0707 MT6768/MT6769 */
        {
            SMtkChipConfig& c = t[0x0707];
            c.name = "MT6768/MT6769";
            c.description = "Helio P65/G85 k68v1";
            c.loader = "mt6768_payload.bin";
            c.var1 = 0x00000025u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006768u;
            c.meidAddr = 0x00102AF8u;
            c.socidAddr = 0x00102B08u;
            c.provAddr = 0x001054F4u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11CE0000u;
            c.blacklist = { { 0x0010282Cu, 0x00000000u }, { 0x00105994u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x0010286Cu, 0x0000C190u };
            c.ctrlBuffer = 0x00102A28u;
            c.cmdHandler = 0x0000CF15u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000C598u, 0x0000C650u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0717 MT6761/MT6762/MT3369/MT8766B/MT8761/AC8259/AC8257 */
        {
            SMtkChipConfig& c = t[0x0717];
            c.name = "MT6761/MT6762/MT3369/MT8766B/MT8761/AC8259/AC8257";
            c.description = "Helio A20/P22/A22/A25/G25";
            c.loader = "mt6761_payload.bin";
            c.var1 = 0x00000025u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006761u;
            c.meidAddr = 0x00102AF8u;
            c.socidAddr = 0x00102B08u;
            c.provAddr = 0x001054F4u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C50000u;
            c.blacklist = { { 0x00102828u, 0x00000000u }, { 0x00105994u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x0010286Cu, 0x0000BC8Cu };
            c.ctrlBuffer = 0x00102A28u;
            c.cmdHandler = 0x0000C9B9u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000C0A0u, 0x0000C158u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0725 MT6779 */
        {
            SMtkChipConfig& c = t[0x0725];
            c.name = "MT6779";
            c.description = "Helio P90 k79v1";
            c.loader = "mt6779_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000158u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006779u;
            c.meidAddr = 0x00102B38u;
            c.socidAddr = 0x00102B48u;
            c.provAddr = 0x001065C0u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x00102838u, 0x00000000u }, { 0x00106A60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102878u, 0x0000E04Cu };
            c.ctrlBuffer = 0x00102A80u;
            c.cmdHandler = 0x0000ED6Du;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000E454u, 0x0000E50Cu };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0766 MT6765/MT8768t */
        {
            SMtkChipConfig& c = t[0x0766];
            c.name = "MT6765/MT8768t";
            c.description = "Helio P35/G35";
            c.loader = "mt6765_payload.bin";
            c.var1 = 0x00000025u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006765u;
            c.meidAddr = 0x00102AF8u;
            c.socidAddr = 0x00102B08u;
            c.provAddr = 0x001054F4u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C50000u;
            c.blacklist = { { 0x00102828u, 0x00000000u }, { 0x00105994u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x0010286Cu, 0x0000BDC0u };
            c.ctrlBuffer = 0x00102A28u;
            c.cmdHandler = 0x0000CAEDu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000C1D4u, 0x0000C28Cu };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0788 MT6771/MT8385/MT8183/MT8666 */
        {
            SMtkChipConfig& c = t[0x0788];
            c.name = "MT6771/MT8385/MT8183/MT8666";
            c.description = "Helio P60/P70/G80";
            c.loader = "mt6771_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000158u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006771u;
            c.meidAddr = 0x00102B38u;
            c.socidAddr = 0x00102B48u;
            c.provAddr = 0x001065C0u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11F10000u;
            c.blacklist = { { 0x00102834u, 0x00000000u }, { 0x00106A60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102878u, 0x0000DEBCu };
            c.ctrlBuffer = 0x00102A80u;
            c.cmdHandler = 0x0000EBE9u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000E2D0u, 0x0000E388u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0813 MT6785 */
        {
            SMtkChipConfig& c = t[0x0813];
            c.name = "MT6785";
            c.description = "Helio G90";
            c.loader = "mt6785_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000158u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006785u;
            c.meidAddr = 0x00102B38u;
            c.socidAddr = 0x00102B48u;
            c.provAddr = 0x001065C0u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x00102838u, 0x00000000u }, { 0x00106A60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102878u, 0x0000E2A4u };
            c.ctrlBuffer = 0x00102A80u;
            c.cmdHandler = 0x0000F029u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000E6ACu, 0x0000E764u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0816 MT6885/MT6883/MT6889/MT6880/MT6890 */
        {
            SMtkChipConfig& c = t[0x0816];
            c.name = "MT6885/MT6883/MT6889/MT6880/MT6890";
            c.description = "Dimensity 1000L/1000";
            c.loader = "mt6885_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006885u;
            c.meidAddr = 0x00102B78u;
            c.socidAddr = 0x00102B88u;
            c.provAddr = 0x001066C0u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x00102848u, 0x00000000u }, { 0x00106B60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102888u, 0x0000E6FCu };
            c.ctrlBuffer = 0x00102A9Cu;
            c.cmdHandler = 0x0000F481u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000EB04u, 0x0000EBBCu };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0886 MT6873 */
        {
            SMtkChipConfig& c = t[0x0886];
            c.name = "MT6873";
            c.description = "Dimensity 800/820 5G";
            c.loader = "mt6873_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x10217C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006873u;
            c.meidAddr = 0x00102B78u;
            c.socidAddr = 0x00102B88u;
            c.provAddr = 0x001066C0u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x0010284Cu, 0x00000000u }, { 0x00106B60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x0010288Cu, 0x0000EA78u };
            c.ctrlBuffer = 0x00102AA0u;
            c.cmdHandler = 0x0000F7FDu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000EE80u, 0x0000EF38u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0907 MT6983 */
        {
            SMtkChipConfig& c = t[0x0907];
            c.name = "MT6983";
            c.description = "Dimensity 9000/9000+";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C007000u;
            c.uart = 0x11001000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x113009A0u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00000907u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x11EE0000u;
            c.damode = EMtkDaMode::Xml;
            c.has64bit = true;
        }
        /* 0x0908 MT8696 */
        {
            SMtkChipConfig& c = t[0x0908];
            c.name = "MT8696";
            c.watchdog = 0x10007000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.dacode = 0x00008696u;
            c.efuseAddr = 0x11C10000u;
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0930 MT8195 Chromebook */
        {
            SMtkChipConfig& c = t[0x0930];
            c.name = "MT8195 Chromebook";
            c.watchdog = 0x10007000u;
            c.uart = 0x11001200u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.dacode = 0x00008195u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C10000u;
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0950 MT6891/MT6893 */
        {
            SMtkChipConfig& c = t[0x0950];
            c.name = "MT6891/MT6893";
            c.description = "Dimensity 1200";
            c.loader = "mt6893_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006893u;
            c.meidAddr = 0x00102B98u;
            c.socidAddr = 0x00102BA8u;
            c.provAddr = 0x001066C0u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x00102848u, 0x00000000u }, { 0x00106B60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102888u, 0x0000E79Cu };
            c.ctrlBuffer = 0x00102A9Cu;
            c.cmdHandler = 0x0000F569u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000EBA4u, 0x0000EC5Cu };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0959 MT6877/MT6877V/MT8791N */
        {
            SMtkChipConfig& c = t[0x0959];
            c.name = "MT6877/MT6877V/MT8791N";
            c.description = "Dimensity 900/1080/7050";
            c.loader = "mt6877_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x10217C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006877u;
            c.meidAddr = 0x00102B98u;
            c.socidAddr = 0x00102BA8u;
            c.provAddr = 0x001066C0u;
            c.efuseAddr = 0x11F10000u;
            c.blacklist = { { 0x00102848u, 0x00000000u }, { 0x00106B60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102888u, 0x0000E8D0u };
            c.ctrlBuffer = 0x00102A9Cu;
            c.cmdHandler = 0x0000F69Du;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000ECD8u, 0x0000ED90u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0989 MT6833 */
        {
            SMtkChipConfig& c = t[0x0989];
            c.name = "MT6833";
            c.description = "Dimensity 700 5G k6833";
            c.loader = "mt6833_payload.bin";
            c.var1 = 0x00000073u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x10217C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006833u;
            c.meidAddr = 0x00102B98u;
            c.socidAddr = 0x00102BA8u;
            c.provAddr = 0x001066B4u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x00102844u, 0x00000000u }, { 0x00106B54u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102884u, 0x0000DFE0u };
            c.ctrlBuffer = 0x00102AA4u;
            c.cmdHandler = 0x0000EDADu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000E3E8u, 0x0000E4A0u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0992 MT6880/MT6890 Modem */
        {
            SMtkChipConfig& c = t[0x0992];
            c.name = "MT6880/MT6890 Modem";
            c.watchdog = 0x10007000u;
            c.uart = 0x11003000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10360000u;
            c.dacode = 0x00000992u;
            c.efuseAddr = 0x11EC0000u;
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x0996 MT6853 */
        {
            SMtkChipConfig& c = t[0x0996];
            c.name = "MT6853";
            c.description = "Dimensity 720 5G";
            c.loader = "mt6853_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x10217C20u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006853u;
            c.meidAddr = 0x00102B78u;
            c.socidAddr = 0x00102B88u;
            c.provAddr = 0x001066C0u;
            c.miscLock = 0x1001A100u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x0010284Cu, 0x00000000u }, { 0x00106B60u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x0010288Cu, 0x0000EA64u };
            c.ctrlBuffer = 0x00102AA0u;
            c.cmdHandler = 0x0000F831u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000EE6Cu, 0x0000EF24u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x1066 MT6781 */
        {
            SMtkChipConfig& c = t[0x1066];
            c.name = "MT6781";
            c.description = "Helio G96";
            c.loader = "mt6781_payload.bin";
            c.var1 = 0x00000073u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00006781u;
            c.meidAddr = 0x00102B98u;
            c.socidAddr = 0x00102BA8u;
            c.efuseAddr = 0x11CB0000u;
            c.blacklist = { { 0x0010284Cu, 0x00106B54u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00102890u, 0x0000E5D8u };
            c.ctrlBuffer = 0x00102AB4u;
            c.cmdHandler = 0x0000F3C1u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000E9DCu, 0x0000EA94u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x1129 MT6855 */
        {
            SMtkChipConfig& c = t[0x1129];
            c.name = "MT6855";
            c.description = "Dimensity 8100";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C007000u;
            c.uart = 0x11001000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x113009A0u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00001129u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.damode = EMtkDaMode::Xml;
        }
        /* 0x1172 MT6895 */
        {
            SMtkChipConfig& c = t[0x1172];
            c.name = "MT6895";
            c.description = "Dimensity 8200";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C007000u;
            c.uart = 0x11001000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x113009A0u;
            c.sejBase = 0x1C009000u;
            c.dxccBase = 0x1C807000u;
            c.gcpuBase = 0x10050000u;
            c.dacode = 0x00001172u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x11F10000u;
            c.damode = EMtkDaMode::Xml;
        }
        /* 0x1203 MT6897 */
        {
            SMtkChipConfig& c = t[0x1203];
            c.name = "MT6897";
            c.description = "Dimensity 8300 Ultra";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1040E000u;
            c.ssrBase = 0x10400000u;
            c.ssrClkBase = 0x10400000u;
            c.gcpuBase = 0x1000D000u;
            c.dacode = 0x00001203u;
            c.socidAddr = 0x020E7090u;
            c.damode = EMtkDaMode::Xml;
        }
        /* 0x1208 MT6789/MT8781V */
        {
            SMtkChipConfig& c = t[0x1208];
            c.name = "MT6789/MT8781V";
            c.description = "MTK Helio G99";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.dacode = 0x00001208u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x11C10000u;
            c.blacklist = { { 0x00102D5Cu, 0x00000000u } };
            c.ctrlBuffer = 0x00103024u;
            c.cmdHandler = 0x000101E8u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000F99Au, 0x0000FA0Cu };
            c.damode = EMtkDaMode::Xml;
        }
        /* 0x1209 MT6835V/ZA */
        {
            SMtkChipConfig& c = t[0x1209];
            c.name = "MT6835V/ZA";
            c.description = "MTK Dimensity 6100+";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C007000u;
            c.uart = 0x11002000u;
            c.daPayloadAddr = 0x02001000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1000A000u;
            c.dxccBase = 0x10210000u;
            c.dacode = 0x00001209u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x11C10000u;
            c.damode = EMtkDaMode::Xml;
        }
        /* 0x1229 MT6886 */
        {
            SMtkChipConfig& c = t[0x1229];
            c.name = "MT6886";
            c.description = "Dimensity 7200 Ultra";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x02001000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1C009000u;
            c.dxccBase = 0x1C807000u;
            c.gcpuBase = 0x1000D000u;
            c.dacode = 0x00001229u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x11E30000u;
            c.damode = EMtkDaMode::Xml;
            c.has64bit = true;
        }
        /* 0x1236 MT6989W */
        {
            SMtkChipConfig& c = t[0x1236];
            c.name = "MT6989W";
            c.description = "Dimensity 9300 Plus";
            c.watchdog = 0x1C00B000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x02001000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1040E000u;
            c.ssrBase = 0x10400000u;
            c.ssrClkBase = 0x10400000u;
            c.dacode = 0x00001236u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x11F10000u;
            c.damode = EMtkDaMode::Xml;
            c.has64bit = true;
        }
        /* 0x1296 MT6985 */
        {
            SMtkChipConfig& c = t[0x1296];
            c.name = "MT6985";
            c.description = "Dimensity 9200/9200+";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C007000u;
            c.uart = 0x1C011000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1C009000u;
            c.dxccBase = 0x1C807000u;
            c.dacode = 0x00001296u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x11E80000u;
            c.damode = EMtkDaMode::Xml;
            c.has64bit = true;
        }
        /* 0x1357 MT6991 */
        {
            SMtkChipConfig& c = t[0x1357];
            c.name = "MT6991";
            c.description = "Dimensity 9400 Ultra";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C010000u;
            c.uart = 0x16000000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1800E000u;
            c.ssrBase = 0x18003000u;
            c.ssrClkBase = 0x18000000u;
            c.dacode = 0x00001357u;
            c.damode = EMtkDaMode::Xml;
        }
        /* 0x1375 MT6878 */
        {
            SMtkChipConfig& c = t[0x1375];
            c.name = "MT6878";
            c.description = "Dimensity 7300";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C00A000u;
            c.uart = 0x11001000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x02010000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1040E000u;
            c.dxccBase = 0x1040C000u;
            c.ssrBase = 0x10400000u;
            c.ssrClkBase = 0x10400000u;
            c.dacode = 0x00001375u;
            c.efuseAddr = 0x11F10000u;
            c.damode = EMtkDaMode::Xml;
            c.has64bit = true;
        }
        /* 0x1471 MT6993 */
        {
            SMtkChipConfig& c = t[0x1471];
            c.name = "MT6993";
            c.description = "Dimensity 9500";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C010000u;
            c.uart = 0x16010000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1800E000u;
            c.ssrBase = 0x18003000u;
            c.ssrClkBase = 0x18000000u;
            c.dacode = 0x00001471u;
            c.meidAddr = 0x001008ECu;
            c.socidAddr = 0x00100934u;
            c.efuseAddr = 0x10160000u;
            c.damode = EMtkDaMode::Xml;
            c.has64bit = true;
        }
        /* 0x2523 MT2523 */
        {
            SMtkChipConfig& c = t[0x2523];
            c.name = "MT2523";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11005000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x02008000u;
            c.plPayloadAddr = 0x81E00000u;
            c.sejBase = 0x1000A000u;
            c.dacode = 0x00002523u;
            c.meidAddr = 0x11142C34u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x11141F4Cu, 0x0000BA68u };
            c.ctrlBuffer = 0x11142BE0u;
            c.cmdHandler = 0x0040C5AFu;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x2601 MT2601 */
        {
            SMtkChipConfig& c = t[0x2601];
            c.name = "MT2601";
            c.loader = "mt2601_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11005000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x02008000u;
            c.plPayloadAddr = 0x81E00000u;
            c.sejBase = 0x1000A000u;
            c.dacode = 0x00002601u;
            c.meidAddr = 0x11142C34u;
            c.blacklist = { { 0x11141F0Cu, 0x00000000u }, { 0x11144BC4u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x11141F4Cu, 0x0000BA68u };
            c.ctrlBuffer = 0x11142BE0u;
            c.cmdHandler = 0x0040C5AFu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0040BD48u, 0x0040BEFCu };
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x2625 MT2625 */
        {
            SMtkChipConfig& c = t[0x2625];
            c.name = "MT2625";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11005000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x04001000u;
            c.sejBase = 0x1000A000u;
            c.dacode = 0x00002625u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x3967 MT3967 */
        {
            SMtkChipConfig& c = t[0x3967];
            c.name = "MT3967";
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40020000u;
            c.dacode = 0x00003967u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x5932 MT5932 */
        {
            SMtkChipConfig& c = t[0x5932];
            c.name = "MT5932";
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40020000u;
            c.dacode = 0x00005932u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6225 MT6225 */
        {
            SMtkChipConfig& c = t[0x6225];
            c.name = "MT6225";
            c.sejBase = 0x80140000u;
            c.dacode = 0x00006225u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6226 MT6226 */
        {
            SMtkChipConfig& c = t[0x6226];
            c.name = "MT6226";
            c.sejBase = 0x80140000u;
            c.dacode = 0x00006226u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6236 MT6236 */
        {
            SMtkChipConfig& c = t[0x6236];
            c.name = "MT6236";
            c.dacode = 0x00006236u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6238 MT6238 */
        {
            SMtkChipConfig& c = t[0x6238];
            c.name = "MT6238";
            c.dacode = 0x00006238u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6253 MT6253 */
        {
            SMtkChipConfig& c = t[0x6253];
            c.name = "MT6253";
            c.dacode = 0x00006253u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6255 MT6255 */
        {
            SMtkChipConfig& c = t[0x6255];
            c.name = "MT6255";
            c.sejBase = 0x80140000u;
            c.dacode = 0x00006255u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6256 MT6256 */
        {
            SMtkChipConfig& c = t[0x6256];
            c.name = "MT6256";
            c.dacode = 0x00006256u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x625A MT625a */
        {
            SMtkChipConfig& c = t[0x625A];
            c.name = "MT625a";
            c.dacode = 0x0000625Au;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6261 MT6261/MT2503 */
        {
            SMtkChipConfig& c = t[0x6261];
            c.name = "MT6261/MT2503";
            c.loader = "mt6261_payload.bin";
            c.var1 = 0x00000028u;
            c.watchdog = 0xA0030000u;
            c.uart = 0xA0080000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.sejBase = 0xA0110000u;
            c.dacode = 0x00006261u;
            c.blacklist = { { 0xE003FC83u, 0x00000000u } };
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x700044B0u, 0x700058ECu };
            c.ctrlBuffer = 0x700041A8u;
            c.cmdHandler = 0x700061F6u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6268 MT6268 */
        {
            SMtkChipConfig& c = t[0x6268];
            c.name = "MT6268";
            c.dacode = 0x00006268u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6270 MT6270 */
        {
            SMtkChipConfig& c = t[0x6270];
            c.name = "MT6270";
            c.dacode = 0x00006270u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6276 MT6276 */
        {
            SMtkChipConfig& c = t[0x6276];
            c.name = "MT6276";
            c.dacode = 0x00006276u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6280 MT6280 */
        {
            SMtkChipConfig& c = t[0x6280];
            c.name = "MT6280";
            c.sejBase = 0x80080000u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6291 MT6291 */
        {
            SMtkChipConfig& c = t[0x6291];
            c.name = "MT6291";
            c.dacode = 0x00006291u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x6516 MT6516 */
        {
            SMtkChipConfig& c = t[0x6516];
            c.name = "MT6516";
            c.watchdog = 0x10003000u;
            c.uart = 0x10023000u;
            c.daPayloadAddr = 0x00201000u;
            c.sejBase = 0x1002D000u;
            c.dacode = 0x00006516u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6571 MT6571 */
        {
            SMtkChipConfig& c = t[0x6571];
            c.name = "MT6571";
            c.watchdog = 0x10007400u;
            c.daPayloadAddr = 0x02009000u;
            c.plPayloadAddr = 0x80001000u;
            c.dacode = 0x00006571u;
            c.miscLock = 0x1000141Cu;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6572 MT6572 */
        {
            SMtkChipConfig& c = t[0x6572];
            c.name = "MT6572";
            c.loader = "mt6572_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11005000u;
            c.bromPayloadAddr = 0x010036A0u;
            c.daPayloadAddr = 0x02008000u;
            c.plPayloadAddr = 0x81E00000u;
            c.apDmaMem = 0x1100019Cu;
            c.dacode = 0x00006572u;
            c.meidAddr = 0x11142C34u;
            c.miscLock = 0x1000141Cu;
            c.efuseAddr = 0x10009000u;
            c.blacklist = { { 0x11141F0Cu, 0x00000000u }, { 0x11144BC4u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x11141F4Cu, 0x0040BA68u };
            c.ctrlBuffer = 0x11142BE0u;
            c.cmdHandler = 0x0040C5AFu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0040BD48u, 0x0040BEFCu };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6573 MT6573/MT6260 */
        {
            SMtkChipConfig& c = t[0x6573];
            c.name = "MT6573/MT6260";
            c.watchdog = 0x70025000u;
            c.daPayloadAddr = 0x90006000u;
            c.plPayloadAddr = 0xF1020000u;
            c.sejBase = 0x7002A000u;
            c.dacode = 0x00006573u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6575 MT6575/MT8317 */
        {
            SMtkChipConfig& c = t[0x6575];
            c.name = "MT6575/MT8317";
            c.loader = "mt6575_payload.bin";
            c.watchdog = 0xC0000000u;
            c.uart = 0xC1009000u;
            c.bromPayloadAddr = 0xF0000A00u;
            c.daPayloadAddr = 0xC2001000u;
            c.plPayloadAddr = 0xC2058000u;
            c.apDmaMem = 0xC100119Cu;
            c.sejBase = 0xC101A000u;
            c.dacode = 0x00006575u;
            c.meidAddr = 0xF0002AF4u;
            c.efuseAddr = 0xC1019000u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0xF00025FCu, 0xFFFFA0A0u };
            c.cmdHandler = 0xFFFFAD5Cu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0xFFFFA3AAu, 0xFFFFA4C4u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6577 MT6577 */
        {
            SMtkChipConfig& c = t[0x6577];
            c.name = "MT6577";
            c.watchdog = 0xC0000000u;
            c.uart = 0xC1009000u;
            c.daPayloadAddr = 0xC2001000u;
            c.plPayloadAddr = 0xC2058000u;
            c.apDmaMem = 0xC100119Cu;
            c.sejBase = 0xC101A000u;
            c.dacode = 0x00006577u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6580 MT6580 */
        {
            SMtkChipConfig& c = t[0x6580];
            c.name = "MT6580";
            c.loader = "mt6580_payload.bin";
            c.var1 = 0x000000ACu;
            c.watchdog = 0x10007000u;
            c.uart = 0x11005000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x80001000u;
            c.cqdmaBase = 0x1020AC00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.dacode = 0x00006580u;
            c.meidAddr = 0x001030B4u;
            c.miscLock = 0x10001838u;
            c.efuseAddr = 0x10009000u;
            c.blacklist = { { 0x00102764u, 0x00000000u }, { 0x001071D4u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A4u, 0x0000B60Cu };
            c.ctrlBuffer = 0x00103060u;
            c.cmdHandler = 0x0000C113u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000B8E0u, 0x0000BA94u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6582 MT6582/MT6574/MT8382 */
        {
            SMtkChipConfig& c = t[0x6582];
            c.name = "MT6582/MT6574/MT8382";
            c.loader = "mt6582_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x80001000u;
            c.apDmaMem = 0x11000320u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x1101B000u;
            c.dacode = 0x00006582u;
            c.meidAddr = 0x001030CCu;
            c.miscLock = 0x10002050u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102788u, 0x00000000u }, { 0x00105BE4u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027C8u, 0x0000A5FCu };
            c.ctrlBuffer = 0x00103078u;
            c.cmdHandler = 0x0000B2E7u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000A8D0u, 0x0000AA84u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6583 MT6583/6589 */
        {
            SMtkChipConfig& c = t[0x6583];
            c.name = "MT6583/6589";
            c.watchdog = 0x10000000u;
            c.uart = 0x11006000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x12001000u;
            c.plPayloadAddr = 0x80001000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000320u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006583u;
            c.miscLock = 0x10002050u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6592 MT6592/MT8392 */
        {
            SMtkChipConfig& c = t[0x6592];
            c.name = "MT6592/MT8392";
            c.loader = "mt6592_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00111000u;
            c.plPayloadAddr = 0x80001000u;
            c.cqdmaBase = 0x10212000u;
            c.apDmaMem = 0x11000320u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006592u;
            c.meidAddr = 0x001030A8u;
            c.miscLock = 0x10002050u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102764u, 0x00000000u }, { 0x00105BF0u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A4u, 0x0000A564u };
            c.ctrlBuffer = 0x00103054u;
            c.cmdHandler = 0x0000B09Fu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000A838u, 0x0000A9ECu };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6595 MT6595 */
        {
            SMtkChipConfig& c = t[0x6595];
            c.name = "MT6595";
            c.loader = "mt6595_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00111000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.dacode = 0x00006595u;
            c.meidAddr = 0x001030A4u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102768u, 0x00000000u }, { 0x00106C88u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A8u, 0x0000B218u };
            c.ctrlBuffer = 0x00103050u;
            c.cmdHandler = 0x0000BD53u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000B4ECu, 0x0000B6A0u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6752 MT6752 */
        {
            SMtkChipConfig& c = t[0x6752];
            c.name = "MT6752";
            c.loader = "mt6752_payload.bin";
            c.var1 = 0x00000028u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40001000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006752u;
            c.meidAddr = 0x001030B4u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102764u, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A4u, 0x0000990Cu };
            c.ctrlBuffer = 0x00103060u;
            c.cmdHandler = 0x0000A493u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x00009BE0u, 0x00009DA8u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6795 MT6795 */
        {
            SMtkChipConfig& c = t[0x6795];
            c.name = "MT6795";
            c.description = "Helio X10";
            c.loader = "mt6795_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00110000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00006795u;
            c.meidAddr = 0x001030A0u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102764u, 0x00000000u }, { 0x00105704u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001027A4u, 0x0000978Cu };
            c.ctrlBuffer = 0x0010304Cu;
            c.cmdHandler = 0x0000A313u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x00009A60u, 0x00009C28u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x6899 MT6899 */
        {
            SMtkChipConfig& c = t[0x6899];
            c.name = "MT6899";
            c.description = "Dimensity 8400 Turbo/Ultra";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x1C00B000u;
            c.uart = 0x11001000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40200000u;
            c.sejBase = 0x1040E000u;
            c.ssrBase = 0x10400000u;
            c.ssrClkBase = 0x10000000u;
            c.dacode = 0x00006899u;
            c.efuseAddr = 0x11F10000u;
            c.damode = EMtkDaMode::Xml;
            c.has64bit = true;
        }
        /* 0x7682 MT7682 */
        {
            SMtkChipConfig& c = t[0x7682];
            c.name = "MT7682";
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40020000u;
            c.dacode = 0x00007682u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x7686 MT7686 */
        {
            SMtkChipConfig& c = t[0x7686];
            c.name = "MT7686";
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40020000u;
            c.dacode = 0x00007686u;
            c.damode = EMtkDaMode::Legacy;
            c.iot = true;
        }
        /* 0x8127 MT8127/MT3367/AC8227L */
        {
            SMtkChipConfig& c = t[0x8127];
            c.name = "MT8127/MT3367/AC8227L";
            c.loader = "mt8127_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x80001000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x11010000u;
            c.dacode = 0x00008127u;
            c.meidAddr = 0x001031CCu;
            c.miscLock = 0x10002050u;
            c.blacklist = { { 0x00102870u, 0x00000000u }, { 0x00106C7Cu, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001028B0u, 0x0000B2B8u };
            c.ctrlBuffer = 0x00103178u;
            c.cmdHandler = 0x0000BDF3u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000B58Cu, 0x0000B740u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x8135 MT8135 */
        {
            SMtkChipConfig& c = t[0x8135];
            c.name = "MT8135";
            c.watchdog = 0x10000000u;
            c.uart = 0x11002000u;
            c.daPayloadAddr = 0x12001000u;
            c.plPayloadAddr = 0x80001000u;
            c.gcpuBase = 0x11018000u;
            c.dacode = 0x00008135u;
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x8163 MT8163 */
        {
            SMtkChipConfig& c = t[0x8163];
            c.name = "MT8163";
            c.loader = "mt8163_payload.bin";
            c.var1 = 0x000000B1u;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40001000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00008163u;
            c.meidAddr = 0x001031C0u;
            c.miscLock = 0x10002050u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00102868u, 0x00000000u }, { 0x001072DCu, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001028A8u, 0x0000C12Cu };
            c.ctrlBuffer = 0x0010316Cu;
            c.cmdHandler = 0x0000CCB3u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000C400u, 0x0000C5C8u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x8167 MT8167/MT8516/MT8362 */
        {
            SMtkChipConfig& c = t[0x8167];
            c.name = "MT8167/MT8516/MT8362";
            c.loader = "mt8167_payload.bin";
            c.var1 = 0x000000CCu;
            c.watchdog = 0x10007000u;
            c.uart = 0x11005000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40001000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x1020D000u;
            c.dacode = 0x00008167u;
            c.meidAddr = 0x00103478u;
            c.socidAddr = 0x00103488u;
            c.efuseAddr = 0x10009000u;
            c.blacklist = { { 0x00102968u, 0x00000000u }, { 0x00107954u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001029ACu, 0x0000D2E4u };
            c.ctrlBuffer = 0x0010339Cu;
            c.cmdHandler = 0x0000DFF7u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000D6F2u, 0x0000D7ACu };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x8168 MT8168/MT6357 */
        {
            SMtkChipConfig& c = t[0x8168];
            c.name = "MT8168/MT6357";
            c.loader = "mt8168_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40001000u;
            c.apDmaMem = 0x11000420u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10241000u;
            c.dacode = 0x00008168u;
            c.meidAddr = 0x00106438u;
            c.socidAddr = 0x00106448u;
            c.efuseAddr = 0x10009000u;
            c.blacklist = { { 0x0010303Cu, 0x00000000u }, { 0x0010A540u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00103080u, 0x00013834u };
            c.ctrlBuffer = 0x0010637Cu;
            c.cmdHandler = 0x0001436Fu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x00013C18u, 0x00013D78u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x8172 MT8173 */
        {
            SMtkChipConfig& c = t[0x8172];
            c.name = "MT8173";
            c.loader = "mt8173_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00120A00u;
            c.daPayloadAddr = 0x000C0000u;
            c.plPayloadAddr = 0x40001000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00008173u;
            c.meidAddr = 0x001230B0u;
            c.miscLock = 0x01202050u;
            c.blacklist = { { 0x00122774u, 0x00000000u }, { 0x00125904u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001227B4u, 0x0000A0E4u };
            c.ctrlBuffer = 0x0012305Cu;
            c.cmdHandler = 0x0000AC6Bu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000A3B8u, 0x0000A580u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x8176 MT8176 */
        {
            SMtkChipConfig& c = t[0x8176];
            c.name = "MT8176";
            c.loader = "mt8176_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00120A00u;
            c.daPayloadAddr = 0x000C0000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10212C00u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x10210000u;
            c.dacode = 0x00008173u;
            c.meidAddr = 0x001230B0u;
            c.miscLock = 0x01202050u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00122774u, 0x00000000u }, { 0x00125904u, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001227B4u, 0x0000A0E4u };
            c.ctrlBuffer = 0x0012305Cu;
            c.cmdHandler = 0x0000AC6Bu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000A3B8u, 0x0000A580u };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x8512 MT8512 */
        {
            SMtkChipConfig& c = t[0x8512];
            c.name = "MT8512";
            c.loader = "mt8512_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00111000u;
            c.plPayloadAddr = 0x40200000u;
            c.cqdmaBase = 0x10214000u;
            c.apDmaMem = 0x110001A0u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x1020F000u;
            c.dacode = 0x00008512u;
            c.meidAddr = 0x00104638u;
            c.socidAddr = 0x00104648u;
            c.efuseAddr = 0x11C50000u;
            c.blacklist = { { 0x001041E4u, 0x00000000u }, { 0x0010AA84u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00104258u, 0x0000CC44u };
            c.ctrlBuffer = 0x00104570u;
            c.cmdHandler = 0x0000D7ABu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000D034u, 0x0000D194u };
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x8518 MT8518 VoiceAssistant */
        {
            SMtkChipConfig& c = t[0x8518];
            c.name = "MT8518 VoiceAssistant";
            c.dacode = 0x00008518u;
            c.efuseAddr = 0x10009000u;
            c.damode = EMtkDaMode::XFlash;
        }
        /* 0x8590 MT8590/MT7683/MT8521/MT7623 */
        {
            SMtkChipConfig& c = t[0x8590];
            c.name = "MT8590/MT7683/MT8521/MT7623";
            c.loader = "mt8590_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x80001000u;
            c.sejBase = 0x1000A000u;
            c.gcpuBase = 0x1101B000u;
            c.dacode = 0x00008590u;
            c.meidAddr = 0x001031D8u;
            c.blacklist = { { 0x00102870u, 0x00000000u }, { 0x00106C7Cu, 0x00000000u } };
            c.blacklistCount = 0x00000008u;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x001028B0u, 0x0000BBE4u };
            c.ctrlBuffer = 0x00103184u;
            c.cmdHandler = 0x0000C71Fu;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000BEB8u, 0x0000C06Cu };
            c.damode = EMtkDaMode::Legacy;
        }
        /* 0x8695 MT8695 */
        {
            SMtkChipConfig& c = t[0x8695];
            c.name = "MT8695";
            c.loader = "mt8695_payload.bin";
            c.var1 = 0x0000000Au;
            c.watchdog = 0x10007000u;
            c.uart = 0x11002000u;
            c.bromPayloadAddr = 0x00100A00u;
            c.daPayloadAddr = 0x00201000u;
            c.plPayloadAddr = 0x40001000u;
            c.apDmaMem = 0x11000420u;
            c.sejBase = 0x1000A000u;
            c.dacode = 0x00008695u;
            c.meidAddr = 0x001032B8u;
            c.efuseAddr = 0x10206000u;
            c.blacklist = { { 0x00103048u, 0x00000000u }, { 0x00106EC4u, 0x00000000u } };
            c.blacklistCount = 0x0000000Au;
            /* Python quirk: send_ptr[0][1] -> pair.second */
            c.sendPtr = { 0x00103088u, 0x0000BEECu };
            c.ctrlBuffer = 0x001031ECu;
            c.cmdHandler = 0x0000CAA7u;
            /* Python quirk: brom_register_access[0][1] -> pair.second */
            c.bromRegisterAccess = { 0x0000C298u, 0x0000C3F8u };
            c.damode = EMtkDaMode::XFlash;
        }
        return t;
    }();
    return table;
}

/* Efuse(base, hwcode) layouts; entries tagged baseRelative are `base + offset`,
 * others are absolute constants (diff-encoded via base=0 vs base=0x100000). */
inline const std::vector<SMtkEfuseRow>& EfuseRows() {
    static const std::vector<SMtkEfuseRow> rows = [] {
        std::vector<SMtkEfuseRow> rows;
        /* efuse layout 0x6570 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6570;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x00000198u, true }, { 0x0000019Cu, true }, { 0x000001A0u, true }, { 0x08000000u, false }, { 0x000001A4u, true }, { 0x000001A8u, true }, { 0x000001ACu, true }, { 0x000001B0u, true }, { 0x00000270u, true }, { 0x00000300u, true }, { 0x00000304u, true }, { 0x00000308u, true }, { 0x0000030Cu, true }, { 0x00000310u, true }, { 0x00000314u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6580 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6580;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x00000198u, true }, { 0x0000019Cu, true }, { 0x000001A0u, true }, { 0x08000000u, false }, { 0x000001A4u, true }, { 0x000001A8u, true }, { 0x000001ACu, true }, { 0x000001B0u, true }, { 0x00000270u, true }, { 0x00000300u, true }, { 0x00000304u, true }, { 0x00000308u, true }, { 0x0000030Cu, true }, { 0x00000310u, true }, { 0x00000314u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0321 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0321;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x00000198u, true }, { 0x0000019Cu, true }, { 0x000001A0u, true }, { 0x08000000u, false }, { 0x000001A4u, true }, { 0x000001A8u, true }, { 0x000001ACu, true }, { 0x000001B0u, true }, { 0x00000270u, true }, { 0x00000300u, true }, { 0x00000304u, true }, { 0x00000308u, true }, { 0x0000030Cu, true }, { 0x00000310u, true }, { 0x00000314u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0335 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0335;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x00000198u, true }, { 0x0000019Cu, true }, { 0x000001A0u, true }, { 0x08000000u, false }, { 0x000001A4u, true }, { 0x000001A8u, true }, { 0x000001ACu, true }, { 0x000001B0u, true }, { 0x00000270u, true }, { 0x00000300u, true }, { 0x00000304u, true }, { 0x00000308u, true }, { 0x0000030Cu, true }, { 0x00000310u, true }, { 0x00000314u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x1209 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x1209;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x00000C3Cu, true }, { 0x08000000u, false }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x00000008u, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x00000284u, true }, { 0x08000000u, false }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x00000090u, true }, { 0x00000094u, true }, { 0x00000098u, true }, { 0x0000009Cu, true }, { 0x000000A0u, true }, { 0x000000A4u, true }, { 0x000000A8u, true }, { 0x000000ACu, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x000004A0u, true }, { 0x000004E0u, true }, { 0x000004A8u, true }, { 0x00000810u, true }, { 0x00000814u, true }, { 0x00000818u, true }, { 0x0000081Cu, true }, { 0x00000820u, true }, { 0x00000824u, true }, { 0x00000828u, true }, { 0x0000082Cu, true }, { 0x000005E4u, true }, { 0x000005E8u, true }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0551 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0551;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000026Cu, true }, { 0x00000270u, true }, { 0x00000274u, true }, { 0x00000760u, true }, { 0x000007A0u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000007A4u, true }, { 0x000007B0u, true }, { 0x00000278u, true }, { 0x0000027Cu, true }, { 0x00000280u, true }, { 0x00000284u, true }, { 0x00000058u, true }, { 0x00000054u, true }, { 0x00000288u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000008u, false }, { 0x00000580u, true }, { 0x000007C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x1208 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x1208;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true }, { 0x000005E4u, true }, { 0x000005E8u, true }, { 0x00000090u, true }, { 0x00000094u, true }, { 0x00000098u, true }, { 0x0000009Cu, true }, { 0x000000A0u, true }, { 0x000000A4u, true }, { 0x000000A8u, true }, { 0x000000ACu, true }, { 0x00000810u, true }, { 0x00000814u, true }, { 0x00000818u, true }, { 0x0000081Cu, true }, { 0x00000820u, true }, { 0x00000824u, true }, { 0x00000828u, true }, { 0x0000082Cu, true }, { 0x00000964u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6582 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6582;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000000u, false }, { 0x00000188u, true }, { 0x00000504u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x00000528u, true }, { 0x0000052Cu, true }, { 0x00000530u, true }, { 0x00000534u, true }, { 0x00000538u, true }, { 0x00000540u, true }, { 0x00000544u, true }, { 0x00000548u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6595 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6595;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000000u, false }, { 0x00000188u, true }, { 0x00000504u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x00000528u, true }, { 0x0000052Cu, true }, { 0x00000530u, true }, { 0x00000534u, true }, { 0x00000538u, true }, { 0x00000540u, true }, { 0x00000544u, true }, { 0x00000548u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6752 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6752;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000000u, false }, { 0x00000188u, true }, { 0x00000504u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x00000528u, true }, { 0x0000052Cu, true }, { 0x00000530u, true }, { 0x00000534u, true }, { 0x00000538u, true }, { 0x00000540u, true }, { 0x00000544u, true }, { 0x00000548u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6795 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6795;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000000u, false }, { 0x00000188u, true }, { 0x00000504u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x00000528u, true }, { 0x0000052Cu, true }, { 0x00000530u, true }, { 0x00000534u, true }, { 0x00000538u, true }, { 0x00000540u, true }, { 0x00000544u, true }, { 0x00000548u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6592 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6592;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000000u, false }, { 0x00000188u, true }, { 0x00000504u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x00000528u, true }, { 0x0000052Cu, true }, { 0x00000530u, true }, { 0x00000534u, true }, { 0x00000538u, true }, { 0x00000540u, true }, { 0x00000544u, true }, { 0x00000548u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6572 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6572;
            r.efuses = { { 0x00000040u, false }, { 0x00100000u, false }, { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000008u, false }, { 0x0000010Cu, true }, { 0x00000110u, true }, { 0x00000114u, true }, { 0x00000118u, true }, { 0x0000011Cu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0601 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0601;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x0000027Cu, true }, { 0x00000540u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x0000004Cu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0326 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0326;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x0000027Cu, true }, { 0x00000540u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x0000004Cu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x6757 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x6757;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x0000027Cu, true }, { 0x00000540u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x0000004Cu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x8695 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x8695;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x0000027Cu, true }, { 0x00000540u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x0000004Cu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0688 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0688;
            r.efuses = { { 0x00000514u, true }, { 0xFFFFFFFFu, false }, { 0x0E030312u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false }, { 0x00000518u, true }, { 0xFFFFFFFFu, false }, { 0x0F030313u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0x00000002u, false }, { 0x0000051Cu, true }, { 0xFFFFFFFFu, false }, { 0x10030314u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0x00000003u, false }, { 0x00000520u, true }, { 0xFFFFFFFFu, false }, { 0x11030315u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0x00000004u, false }, { 0x00000524u, true }, { 0xFFFFFFFFu, false }, { 0x12030316u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0x00000005u, false }, { 0x00000850u, true }, { 0xFFFFFFFFu, false }, { 0x13040317u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0xFFFFFFFFu, false }, { 0x00000854u, true }, { 0xFFFFFFFFu, false }, { 0x14040318u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0xFFFFFFFFu, false }, { 0x00000858u, true }, { 0xFFFFFFFFu, false }, { 0x15040319u, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0xFFFFFFFFu, false }, { 0x0000085Cu, true }, { 0xFFFFFFFFu, false }, { 0x1604031Au, false }, { 0x00000408u, true }, { 0xFFFFFFFFu, false }, { 0xFFFFFFFFu, false }, { 0x00000830u, true }, { 0x0000007Fu, false }, { 0x1805012Au, false }, { 0x0000052Cu, true }, { 0x7F000000u, false }, { 0xFFFFFFFFu, false }, { 0x0000080Cu, true }, { 0xFFFFFFFFu, false }, { 0x0005012Bu, false }, { 0x00000554u, true }, { 0xFFFFFFFFu, false }, { 0xFFFFFFFFu, false }, { 0x00000020u, true }, { 0x00001417u, false }, { 0x0005011Bu, false }, { 0x0000052Cu, true }, { 0x00001417u, false }, { 0xFFFFFFFFu, false }, { 0x00000060u, true }, { 0x0000027Fu, false }, { 0x0005011Cu, false }, { 0x00000530u, true }, { 0x0000027Fu, false }, { 0xFFFFFFFFu, false }, { 0x000004A0u, true }, { 0x00000003u, false }, { 0x1405011Du, false }, { 0x00000530u, true }, { 0x00300000u, false }, { 0xFFFFFFFFu, false }, { 0x000004C4u, true }, { 0xFFFFFFFFu, false }, { 0x0005011Eu, false }, { 0x00000540u, true }, { 0xFFFFFFFFu, false }, { 0x00000006u, false }, { 0x000004C8u, true }, { 0xFFFFFFFFu, false }, { 0x0005011Fu, false }, { 0x00000544u, true }, { 0xFFFFFFFFu, false }, { 0x00000007u, false }, { 0x00000808u, true }, { 0x00008000u, false }, { 0x00050120u, false }, { 0x00000A48u, true }, { 0x00008000u, false }, { 0xFFFFFFFFu, false }, { 0x000004A4u, true }, { 0x00000008u, false }, { 0x1C050121u, false }, { 0x00000550u, true }, { 0x80000000u, false }, { 0xFFFFFFFFu, false }, { 0x000004C0u, true }, { 0x00000001u, false }, { 0x0F050122u, false }, { 0x00000534u, true }, { 0x00008000u, false }, { 0xFFFFFFFFu, false }, { 0x000004CCu, true }, { 0x000001FFu, false }, { 0x10050123u, false }, { 0x00000534u, true }, { 0x01FF0000u, false }, { 0xFFFFFFFFu, false }, { 0x00000068u, true }, { 0x0000001Fu, false }, { 0x07050124u, false }, { 0x00000534u, true }, { 0x00000F80u, false }, { 0xFFFFFFFFu, false }, { 0x00000028u, true }, { 0x00000006u, false }, { 0x1C050125u, false }, { 0x00000530u, true }, { 0x60000000u, false }, { 0xFFFFFFFFu, false }, { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0699 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0699;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x08000000u, false }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x00000100u, true }, { 0x00000120u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005BCu, true }, { 0x000005A8u, true }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0766 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0766;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x08000000u, false }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x00000100u, true }, { 0x00000120u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005BCu, true }, { 0x000005A8u, true }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0788 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0788;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005BCu, true }, { 0x00000580u, true }, { 0x00000928u, true }, { 0x00000810u, true }, { 0x00000430u, true }, { 0x0000040Cu, true }, { 0x00020200u, false }, { 0x00000430u, true }, { 0x0000040Cu, true }, { 0x00030301u, false }, { 0x00000430u, true }, { 0x0000040Cu, true }, { 0x00040402u, false }, { 0x00000430u, true }, { 0x0000040Cu, true }, { 0x00050503u, false }, { 0x00000430u, true }, { 0x0000040Cu, true }, { 0x00060604u, false }, { 0x00000070u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0717 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0717;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x08000000u, false }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x00000100u, true }, { 0x00000120u, true }, { 0x00000598u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005BCu, true }, { 0x000005A8u, true }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0690 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0690;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x08000000u, false }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x00000100u, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0707 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0707;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0725 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0725;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0813 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0813;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0279 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0279;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x0000071Cu, true }, { 0x00000720u, true }, { 0x00000710u, true }, { 0x08000000u, false }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x00000054u, true }, { 0x00000058u, true }, { 0x00000198u, true }, { 0x0000019Cu, true }, { 0x000001A0u, true }, { 0x000001A4u, true }, { 0x000001A8u, false }, { 0x00000714u, true }, { 0x00000718u, true }, { 0x00000724u, true }, { 0x000008D8u, true }, { 0x08000008u, false } };
            rows.push_back(r);
        }
        /* efuse layout 0x0562 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0562;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x0000000Au, false }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x000007A0u, true }, { 0x0000011Cu, true }, { 0x08000000u, false }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000007A4u, true }, { 0x000007B0u, true }, { 0x00000120u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000288u, true }, { 0x000007CCu, true }, { 0x00000770u, true }, { 0x08000008u, false }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x0000094Cu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0989 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0989;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true }, { 0x000005E4u, true }, { 0x000005E8u, true } };
            r.internalFuses = { { { 0x00000810u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000558u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000814u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x0000055Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000818u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000560u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x0000081Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000564u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000820u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000568u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000824u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x0000056Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000828u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000570u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x0000082Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000574u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000160u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Bu, false }, { 0x00000A18u, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000164u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Cu, false }, { 0x00000A18u, true }, { 0x00003F80u, false }, { 0x00000001u, false } }, { { 0x00000168u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Du, false }, { 0x00000A18u, true }, { 0x001FC000u, false }, { 0x00000001u, false } }, { { 0x0000016Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Eu, false }, { 0x00000A18u, true }, { 0x0FE00000u, false }, { 0x00000001u, false } }, { { 0x00000170u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Fu, false }, { 0x00000A1Cu, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000174u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000020u, false }, { 0x00000A1Cu, true }, { 0x00003F80u, false }, { 0x00000001u, false } }, { { 0x00000178u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000021u, false }, { 0x00000A1Cu, true }, { 0x001FC000u, false }, { 0x00000001u, false } }, { { 0x0000017Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000022u, false }, { 0x00000A1Cu, true }, { 0x0FE00000u, false }, { 0x00000001u, false } }, { { 0x00000070u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000000u, false }, { 0x00000528u, true }, { 0x0000007Fu, false }, { 0x00000000u, false } }, { { 0x00000074u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000528u, true }, { 0x00003F80u, false }, { 0x00000000u, false } }, { { 0x00000078u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000002u, false }, { 0x00000528u, true }, { 0x001FC000u, false }, { 0x00000000u, false } }, { { 0x0000007Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000528u, true }, { 0x0FE00000u, false }, { 0x00000000u, false } }, { { 0x00000850u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000013u, false }, { 0x00000550u, true }, { 0x0000007Fu, false }, { 0x00000000u, false } }, { { 0x00000854u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000014u, false }, { 0x00000550u, true }, { 0x00003F80u, false }, { 0x00000000u, false } }, { { 0x00000858u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000015u, false }, { 0x00000550u, true }, { 0x001FC000u, false }, { 0x00000000u, false } }, { { 0x0000085Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000016u, false }, { 0x00000550u, true }, { 0x0FE00000u, false }, { 0x00000000u, false } }, { { 0x00000808u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A48u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x0000080Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000554u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000830u, true }, { 0x0000007Fu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000018u, false }, { 0x0000052Cu, true }, { 0x7F000000u, false }, { 0x00000000u, false } }, { { 0x00000800u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A40u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x00000804u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A44u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x00000870u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000053u, false }, { 0x00000A30u, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000874u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000054u, false }, { 0x00000A30u, true }, { 0x00003F80u, false }, { 0x00000001u, false } } };
            r.externalFuses = { { 0x00000510u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0996 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0996;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true }, { 0x000005E4u, true }, { 0x000005E8u, true } };
            r.internalFuses = { { { 0x00000810u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000558u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000814u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x0000055Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000818u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000560u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x0000081Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000564u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000820u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000568u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000824u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x0000056Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000828u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000570u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x0000082Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000574u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000160u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Bu, false }, { 0x00000A18u, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000164u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Cu, false }, { 0x00000A18u, true }, { 0x00003F80u, false }, { 0x00000001u, false } }, { { 0x00000168u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Du, false }, { 0x00000A18u, true }, { 0x001FC000u, false }, { 0x00000001u, false } }, { { 0x0000016Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Eu, false }, { 0x00000A18u, true }, { 0x0FE00000u, false }, { 0x00000001u, false } }, { { 0x00000170u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Fu, false }, { 0x00000A1Cu, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000174u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000020u, false }, { 0x00000A1Cu, true }, { 0x00003F80u, false }, { 0x00000001u, false } }, { { 0x00000178u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000021u, false }, { 0x00000A1Cu, true }, { 0x001FC000u, false }, { 0x00000001u, false } }, { { 0x0000017Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000022u, false }, { 0x00000A1Cu, true }, { 0x0FE00000u, false }, { 0x00000001u, false } }, { { 0x00000070u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000000u, false }, { 0x00000528u, true }, { 0x0000007Fu, false }, { 0x00000000u, false } }, { { 0x00000074u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000528u, true }, { 0x00003F80u, false }, { 0x00000000u, false } }, { { 0x00000078u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000002u, false }, { 0x00000528u, true }, { 0x001FC000u, false }, { 0x00000000u, false } }, { { 0x0000007Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000528u, true }, { 0x0FE00000u, false }, { 0x00000000u, false } }, { { 0x00000850u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000013u, false }, { 0x00000550u, true }, { 0x0000007Fu, false }, { 0x00000000u, false } }, { { 0x00000854u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000014u, false }, { 0x00000550u, true }, { 0x00003F80u, false }, { 0x00000000u, false } }, { { 0x00000858u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000015u, false }, { 0x00000550u, true }, { 0x001FC000u, false }, { 0x00000000u, false } }, { { 0x0000085Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000016u, false }, { 0x00000550u, true }, { 0x0FE00000u, false }, { 0x00000000u, false } }, { { 0x00000808u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A48u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x0000080Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000554u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000830u, true }, { 0x0000007Fu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000018u, false }, { 0x0000052Cu, true }, { 0x7F000000u, false }, { 0x00000000u, false } }, { { 0x00000800u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A40u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x00000804u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A44u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x00000870u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000053u, false }, { 0x00000A30u, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000874u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000054u, false }, { 0x00000A30u, true }, { 0x00003F80u, false }, { 0x00000001u, false } } };
            r.externalFuses = { { 0x00000510u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x0816 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0816;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x000006A0u, true }, { 0x000006A4u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000011Cu, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000006A8u, true }, { 0x000006ACu, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true }, { 0x000005E4u, true }, { 0x000005E8u, true } };
            r.internalFuses = { { { 0x00000810u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000558u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000814u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x0000055Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000818u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000560u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x0000081Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000564u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000820u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000568u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000824u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x0000056Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000828u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000570u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x0000082Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000574u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000160u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Bu, false }, { 0x00000A18u, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000164u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Cu, false }, { 0x00000A18u, true }, { 0x00003F80u, false }, { 0x00000001u, false } }, { { 0x00000168u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Du, false }, { 0x00000A18u, true }, { 0x001FC000u, false }, { 0x00000001u, false } }, { { 0x0000016Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Eu, false }, { 0x00000A18u, true }, { 0x0FE00000u, false }, { 0x00000001u, false } }, { { 0x00000170u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x0000001Fu, false }, { 0x00000A1Cu, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000174u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000020u, false }, { 0x00000A1Cu, true }, { 0x00003F80u, false }, { 0x00000001u, false } }, { { 0x00000178u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000021u, false }, { 0x00000A1Cu, true }, { 0x001FC000u, false }, { 0x00000001u, false } }, { { 0x0000017Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000022u, false }, { 0x00000A1Cu, true }, { 0x0FE00000u, false }, { 0x00000001u, false } }, { { 0x00000070u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000000u, false }, { 0x00000528u, true }, { 0x0000007Fu, false }, { 0x00000000u, false } }, { { 0x00000074u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000528u, true }, { 0x00003F80u, false }, { 0x00000000u, false } }, { { 0x00000078u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000002u, false }, { 0x00000528u, true }, { 0x001FC000u, false }, { 0x00000000u, false } }, { { 0x0000007Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000528u, true }, { 0x0FE00000u, false }, { 0x00000000u, false } }, { { 0x00000850u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000013u, false }, { 0x00000550u, true }, { 0x0000007Fu, false }, { 0x00000000u, false } }, { { 0x00000854u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000014u, false }, { 0x00000550u, true }, { 0x00003F80u, false }, { 0x00000000u, false } }, { { 0x00000858u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000015u, false }, { 0x00000550u, true }, { 0x001FC000u, false }, { 0x00000000u, false } }, { { 0x0000085Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000004u, false }, { 0x00000016u, false }, { 0x00000550u, true }, { 0x0FE00000u, false }, { 0x00000000u, false } }, { { 0x00000808u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A48u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x0000080Cu, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000554u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false } }, { { 0x00000830u, true }, { 0x0000007Fu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000018u, false }, { 0x0000052Cu, true }, { 0x7F000000u, false }, { 0x00000000u, false } }, { { 0x00000800u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A40u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x00000804u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000001u, false }, { 0x00000005u, false }, { 0x00000000u, false }, { 0x00000A44u, true }, { 0xFFFFFFFFu, false }, { 0x00000001u, false } }, { { 0x00000870u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000053u, false }, { 0x00000A30u, true }, { 0x0000007Fu, false }, { 0x00000001u, false } }, { { 0x00000874u, true }, { 0xFFFFFFFFu, false }, { 0x00000000u, false }, { 0x00000003u, false }, { 0x00000005u, false }, { 0x00000054u, false }, { 0x00000A30u, true }, { 0x00003F80u, false }, { 0x00000001u, false } } };
            r.externalFuses = { { 0x00000510u, true }, { 0x00000514u, true }, { 0x00000518u, true }, { 0x0000051Cu, true }, { 0x00000520u, true }, { 0x00000524u, true }, { 0x000004C4u, true }, { 0x000004C8u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x8163 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x8163;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000000u, false }, { 0x00000188u, true }, { 0x000001B0u, true }, { 0x000001B4u, true }, { 0x000001B8u, true }, { 0x000001BCu, true }, { 0x000001C0u, true }, { 0x000001C4u, true }, { 0x000001C8u, true }, { 0x000001CCu, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x00000054u, true }, { 0x00000090u, true }, { 0x00000094u, true }, { 0x00000098u, true }, { 0x0000009Cu, true }, { 0x000000A0u, true }, { 0x000000A4u, true }, { 0x000000A8u, true }, { 0x000000ACu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x8167 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x8167;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x08000000u, false }, { 0x00000060u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x0000026Cu, true }, { 0x00000270u, true }, { 0x00000274u, true }, { 0x00000278u, true }, { 0x0000027Cu, true }, { 0x00000280u, true }, { 0x08000000u, false }, { 0x00000284u, true }, { 0x00000850u, true }, { 0x00000854u, true }, { 0x00000858u, true }, { 0x0000085Cu, true }, { 0x00000860u, true }, { 0x00000864u, true }, { 0x00000868u, true }, { 0x0000086Cu, true }, { 0x00000320u, true }, { 0x08000008u, false }, { 0x00000560u, true }, { 0x00000090u, true }, { 0x00000094u, true }, { 0x00000098u, true }, { 0x0000009Cu, true }, { 0x000000A0u, true }, { 0x000000A4u, true }, { 0x000000A8u, true }, { 0x000000ACu, true }, { 0x00000250u, true }, { 0x00000254u, true }, { 0x00000258u, true }, { 0x0000025Cu, true }, { 0x00000300u, true }, { 0x00000304u, true }, { 0x00000308u, true }, { 0x0000030Cu, true }, { 0x08000000u, false }, { 0x00000310u, true }, { 0x00000540u, true }, { 0x00000544u, true }, { 0x00000548u, true }, { 0x0000054Cu, true }, { 0x00000550u, true }, { 0x00000558u, true }, { 0x0000055Cu, true }, { 0x00000050u, true }, { 0x08000000u, false }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x00000188u, true }, { 0x0000018Cu, true }, { 0x00000190u, true }, { 0x00000194u, true }, { 0x00000198u, true }, { 0x00000580u, true }, { 0x00000584u, true }, { 0x00000588u, true }, { 0x0000058Cu, true }, { 0x00000590u, true }, { 0x00000594u, true }, { 0x00000598u, true }, { 0x00000068u, true }, { 0x00000028u, true }, { 0x00000070u, true }, { 0x00000074u, true }, { 0x00000078u, true }, { 0x0000007Cu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x8176 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x8176;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000274u, true }, { 0x00000060u, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x00000120u, true }, { 0x00000130u, true }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000170u, true }, { 0x00000174u, true }, { 0x00000178u, true }, { 0x0000017Cu, true }, { 0x00000180u, true }, { 0x00000184u, true }, { 0x08000000u, false }, { 0x00000188u, true }, { 0x00000504u, true }, { 0x00000514u, true }, { 0x00000700u, true }, { 0x00000704u, true }, { 0x00000708u, true }, { 0x0000070Cu, true }, { 0x00000528u, true }, { 0x0000052Cu, true }, { 0x00000530u, true }, { 0x00000534u, true }, { 0x00000538u, true }, { 0x00000540u, true }, { 0x00000544u, true }, { 0x00000548u, true }, { 0x000004C4u, true }, { 0x000004C8u, true }, { 0x000004B0u, true }, { 0x000004B8u, true }, { 0x00000090u, true }, { 0x00000094u, true }, { 0x00000098u, true }, { 0x0000009Cu, true }, { 0x000000A0u, true }, { 0x000000A4u, true }, { 0x000000A8u, true }, { 0x000000ACu, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x1172 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x1172;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x00000054u, true }, { 0x00000058u, true }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x00000008u, true }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x000008F8u, true }, { 0x00000810u, true }, { 0x000005B4u, true }, { 0x000005B8u, true }, { 0x000005BCu, true }, { 0x000005C0u, true }, { 0x000005C4u, true }, { 0x000005C8u, true }, { 0x000005CCu, true }, { 0x000005D0u, true }, { 0x000005D4u, true }, { 0x000005D8u, true }, { 0x000005DCu, true }, { 0x000005E0u, true }, { 0x00000580u, true }, { 0x000005E4u, true }, { 0x000005E8u, true }, { 0x00000064u, true }, { 0x000004A0u, true }, { 0x000004E0u, true }, { 0x000004A8u, true }, { 0x00000090u, true }, { 0x00000094u, true }, { 0x00000098u, true }, { 0x0000009Cu, true }, { 0x000000A0u, true }, { 0x000000A4u, true }, { 0x000000A8u, true }, { 0x000000ACu, true }, { 0x00000810u, true }, { 0x00000814u, true }, { 0x00000818u, true }, { 0x0000081Cu, true }, { 0x00000820u, true }, { 0x00000824u, true }, { 0x00000828u, true }, { 0x0000082Cu, true }, { 0x00000CB8u, true }, { 0x00000D74u, true } };
            rows.push_back(r);
        }
        /* efuse layout 0x1471 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x1471;
            r.efuses = { { 0x00000020u, true }, { 0x00000030u, true }, { 0x00000038u, true }, { 0x00001000u, true }, { 0x00001004u, true }, { 0x00001008u, true }, { 0x0000100Cu, true }, { 0x00001010u, true }, { 0x00001014u, true }, { 0x00001018u, true }, { 0x0000000Au, false }, { 0x00F00008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x00004000u, true }, { 0x00004004u, true }, { 0x00004008u, true }, { 0x0000400Cu, true }, { 0x00F00000u, false }, { 0x00004010u, true }, { 0x00004014u, true }, { 0x00004018u, true }, { 0x0000401Cu, true }, { 0x00004020u, true }, { 0x00004024u, true }, { 0x00004028u, true }, { 0x0000402Cu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x0000A000u, true }, { 0x00F00000u, false }, { 0x00007500u, true }, { 0x00007504u, true }, { 0x00007508u, true }, { 0x0000A51Cu, true }, { 0x0000A520u, true }, { 0x00005034u, true }, { 0x00005038u, true }, { 0x0000503Cu, true }, { 0x00005040u, true }, { 0x00005044u, true }, { 0x00005048u, true }, { 0x0000504Cu, true }, { 0x00005050u, true }, { 0x00005054u, true }, { 0x00005058u, true }, { 0x0000505Cu, true }, { 0x00005060u, true }, { 0x00005000u, true }, { 0x00005064u, true }, { 0x00005068u, true }, { 0x00000064u, true }, { 0x00000090u, true }, { 0x00000094u, true }, { 0x00000098u, true }, { 0x0000009Cu, true }, { 0x000000A0u, true }, { 0x000000A4u, true }, { 0x000000A8u, true }, { 0x000000ACu, true }, { 0x000000B0u, true }, { 0x000000BCu, true }, { 0x000000C0u, true }, { 0x000000C4u, true }, { 0x000000C8u, true }, { 0x000000CCu, true }, { 0x000000D0u, true }, { 0x000000D4u, true }, { 0x000000D8u, true }, { 0x000000DCu, true }, { 0x000000E0u, true }, { 0x000000E4u, true }, { 0x000000E8u, true }, { 0x000000ECu, true }, { 0x000000F0u, true }, { 0x000000F4u, true }, { 0x000000F8u, true }, { 0x000000FCu, true }, { 0x00000100u, true }, { 0x00000104u, true }, { 0x00000108u, true }, { 0x0000010Cu, true }, { 0x00000110u, true }, { 0x00000114u, true }, { 0x00000118u, true }, { 0x0000011Cu, true }, { 0x00F00000u, false }, { 0x00F00000u, false }, { 0x00F00000u, false } };
            rows.push_back(r);
        }
        /* efuse layout 0x0992 */
        {
            SMtkEfuseRow r;
            r.hwCode = 0x0992;
            r.efuses = { { 0x00000020u, true }, { 0x00000038u, true }, { 0x00000030u, true }, { 0x00000040u, true }, { 0x00000044u, true }, { 0x00000048u, true }, { 0x0000004Cu, true }, { 0x00000050u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x0000000Au, false }, { 0x08000008u, false }, { 0x00000140u, true }, { 0x00000144u, true }, { 0x00000148u, true }, { 0x0000014Cu, true }, { 0x000007A0u, true }, { 0x000007A4u, true }, { 0x000007A8u, true }, { 0x000007ACu, true }, { 0x08000000u, false }, { 0x000007B0u, true }, { 0x000007B4u, true }, { 0x000007B8u, true }, { 0x000007BCu, true }, { 0x000007C0u, true }, { 0x000007C4u, true }, { 0x000007C8u, true }, { 0x000007CCu, true }, { 0x0000001Du, false }, { 0x0000001Eu, false }, { 0x00000060u, true }, { 0x00000130u, true }, { 0x08000000u, false }, { 0x00000120u, true }, { 0x00000260u, true }, { 0x00000264u, true }, { 0x00000268u, true }, { 0x00000664u, true }, { 0x00000668u, true }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x08000000u, false }, { 0x00000580u, true } };
            rows.push_back(r);
        }
        return rows;
    }();
    return rows;
}

} // namespace detail
} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_DATA_INC */
