/*
 * mtk/MtkBromConfig.cpp
 * Lookup API over the generated hwconfig / Efuse tables.
 *
 * The data tables themselves live in `mtk_brom_config_data.inc`
 * (GENERATED — tools/gen_mtk_brom_config.py, source of truth
 * mtkclient/config/brom_config.py). This file only exposes them through
 * the stable API declared in include/qunlocking/mtk/mtk_brom_config.h.
 */
#include "qunlocking/mtk/mtk_brom_config.h"

#include "mtk_brom_config_data.inc"

namespace qunlocking {
namespace mtk {

const std::unordered_map<uint16_t, SMtkChipConfig> &chipConfigTable() {
    return detail::ChipConfigTable();
}

const SMtkChipConfig *findChipConfig(uint16_t hwCode) {
    const std::unordered_map<uint16_t, SMtkChipConfig> &table = detail::ChipConfigTable();
    const auto it = table.find(hwCode);
    return (it == table.end()) ? nullptr : &it->second;
}

SMtkChipConfig defaultChipConfig() {
    /* Python `Chipconfig()` constructor defaults: damode = DAmodes.LEGACY,
     * cc_clk_base = 0x10000000, everything else None / "" / false. */
    SMtkChipConfig config;
    config.damode = EMtkDaMode::Legacy;
    return config;
}

const SMtkEfuseRow *findEfuseRow(uint16_t hwCode) {
    for (const SMtkEfuseRow &row : detail::EfuseRows()) {
        if (row.hwCode == hwCode)
            return &row;
    }
    return nullptr;
}

std::vector<uint32_t> resolveEfuses(uint32_t base, uint16_t hwCode) {
    std::vector<uint32_t> out;
    const SMtkEfuseRow *row = findEfuseRow(hwCode);
    if (row == nullptr)
        return out;
    out.reserve(row->efuses.size());
    for (const SMtkEfuseSlot &slot : row->efuses)
        out.push_back(slot.baseRelative ? (base + slot.value) : slot.value);
    return out;
}

SMtkEfuseLayout resolveEfuseLayout(uint32_t base, uint16_t hwCode) {
    SMtkEfuseLayout layout;
    const SMtkEfuseRow *row = findEfuseRow(hwCode);
    if (row == nullptr)
        return layout;

    const auto resolveSlots = [base](const std::vector<SMtkEfuseSlot> &slots) {
        std::vector<uint32_t> out;
        out.reserve(slots.size());
        for (const SMtkEfuseSlot &slot : slots)
            out.push_back(slot.baseRelative ? (base + slot.value) : slot.value);
        return out;
    };
    const auto resolveTupleSlots = [base](const std::vector<std::vector<SMtkEfuseSlot>> &rows) {
        std::vector<std::vector<uint32_t>> out;
        out.reserve(rows.size());
        for (const std::vector<SMtkEfuseSlot> &row : rows) {
            std::vector<uint32_t> resolved;
            resolved.reserve(row.size());
            for (const SMtkEfuseSlot &slot : row)
                resolved.push_back(slot.baseRelative ? (base + slot.value) : slot.value);
            out.push_back(std::move(resolved));
        }
        return out;
    };

    layout.efuses = resolveSlots(row->efuses);
    layout.internalFuses = resolveTupleSlots(row->internalFuses);
    layout.externalFuses = resolveSlots(row->externalFuses);
    return layout;
}

} // namespace mtk
} // namespace qunlocking
