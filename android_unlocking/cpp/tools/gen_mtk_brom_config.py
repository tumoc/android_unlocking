#!/usr/bin/env python3
"""
gen_mtk_brom_config.py — sinh `mtk/mtk_brom_config_data.inc` từ
`F:\\tools\\mtkclient\\mtkclient\\config\\brom_config.py`.

Dùng cho bản port C++ của mtkclient (xem PLAN_MTKCLIENT_CPP.md, giai đoạn P1):
  - `hwconfig` (chip entries)   -> bảng `SMtkChipConfig` trong `detail::ChipConfigTable()`
  - `Efuse` (layout OTP theo hwcode) -> `detail::EfuseRows()`

Chiến lược trung thực hoá quirk Python:
  - `Chipconfig.__init__` bọc 1 số field vào tuple 1 phần tử
    (`self.send_ptr = send_ptr,` v.t.l.) -> consumer đọc `send_ptr[0][1]`,
    `brom_register_access[0][1]`, `ctrl_buffer[0]`. Bản C++ giữ pair/scalar và
    ghi chú quirk trong `mtk_brom_config.h`.
  - Efuse: instantiate 2 lần với base=0 và base=0x100000 rồi diff từng slot:
    slot đổi theo base -> base-relative (lưu offset), còn lại -> hằng tuyệt đối.

Tái sinh khi brom_config.py upstream đổi:
    python tools/gen_mtk_brom_config.py --mtk-root F:\\tools\\mtkclient
"""
import argparse
import inspect
import io
import os
import re
import sys

DEFAULT_MTK_ROOT = r"F:\tools\mtkclient"
DEFAULT_OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                          "..", "mtk", "mtk_brom_config_data.inc")

# (python field, C++ member) — cả hai đều std::optional<uint32_t> (None -> nullopt)
U32_FIELDS = [
    ("var1", "var1"),
    ("watchdog", "watchdog"),
    ("uart", "uart"),
    ("brom_payload_addr", "bromPayloadAddr"),
    ("da_payload_addr", "daPayloadAddr"),
    ("pl_payload_addr", "plPayloadAddr"),
    ("cqdma_base", "cqdmaBase"),
    ("ap_dma_mem", "apDmaMem"),
    ("sej_base", "sejBase"),
    ("dxcc_base", "dxccBase"),
    ("ssr_base", "ssrBase"),
    ("ssr_clk_base", "ssrClkBase"),
    ("gcpu_base", "gcpuBase"),
    ("dacode", "dacode"),
    ("meid_addr", "meidAddr"),
    ("socid_addr", "socidAddr"),
    ("prov_addr", "provAddr"),
    ("misc_lock", "miscLock"),
    ("efuse_addr", "efuseAddr"),
]

DAMODE_NAMES = {3: "Legacy", 5: "XFlash", 6: "Xml"}


def cpp_escape(s: str) -> str:
    out = io.StringIO()
    for ch in s:
        if ch == '"':
            out.write('\\"')
        elif ch == "\\":
            out.write("\\\\")
        elif ch == "\n":
            out.write("\\n")
        elif ch == "\r":
            out.write("\\r")
        elif ch == "\t":
            out.write("\\t")
        elif ord(ch) < 0x20:
            out.write("\\x%02x" % ord(ch))
        else:
            out.write(ch)
    return out.getvalue()


def emit_u32(v: int) -> str:
    return "0x%08Xu" % (v & 0xFFFFFFFF)


def build_chip_config_block(code: int, cc, out: list) -> None:
    out.append("        /* 0x%04X %s */" % (code, cpp_escape(getattr(cc, "name", "") or "")))
    out.append("        {")
    out.append("            SMtkChipConfig& c = t[0x%04X];" % code)

    name = getattr(cc, "name", "") or ""
    desc = getattr(cc, "description", "") or ""
    loader = getattr(cc, "loader", None)
    out.append('            c.name = "%s";' % cpp_escape(name))
    if desc:
        out.append('            c.description = "%s";' % cpp_escape(desc))
    if loader:
        out.append('            c.loader = "%s";' % cpp_escape(loader))

    for py_field, cpp_field in U32_FIELDS:
        v = getattr(cc, py_field, None)
        if v is not None:
            out.append("            c.%s = %s;" % (cpp_field, emit_u32(v)))

    # blacklist: list/tuple of (addr, mask) pairs
    bl = getattr(cc, "blacklist", ()) or ()
    if bl:
        items = ", ".join("{ %s, %s }" % (emit_u32(a), emit_u32(m)) for a, m in bl)
        out.append("            c.blacklist = { %s };" % items)

    # Tuple-wrapped quirk fields (Chipconfig.__init__ trailing commas):
    #   self.blacklist_count = blacklist_count,
    #   self.send_ptr = send_ptr,
    #   self.ctrl_buffer = ctrl_buffer,
    #   self.cmd_handler = cmd_handler,
    #   self.brom_register_access = brom_register_access,
    v = getattr(cc, "blacklist_count", None)
    if isinstance(v, tuple) and v and isinstance(v[0], int):
        out.append("            c.blacklistCount = %s;" % emit_u32(v[0]))
    v = getattr(cc, "send_ptr", None)
    if isinstance(v, tuple) and v and isinstance(v[0], tuple) and len(v[0]) == 2:
        out.append("            /* Python quirk: send_ptr[0][1] -> pair.second */")
        out.append("            c.sendPtr = { %s, %s };" % (emit_u32(v[0][0]), emit_u32(v[0][1])))
    v = getattr(cc, "ctrl_buffer", None)
    if isinstance(v, tuple) and v and isinstance(v[0], int):
        out.append("            c.ctrlBuffer = %s;" % emit_u32(v[0]))
    v = getattr(cc, "cmd_handler", None)
    if isinstance(v, tuple) and v and isinstance(v[0], int):
        out.append("            c.cmdHandler = %s;" % emit_u32(v[0]))
    v = getattr(cc, "brom_register_access", None)
    if isinstance(v, tuple) and v and isinstance(v[0], tuple) and len(v[0]) == 2:
        out.append("            /* Python quirk: brom_register_access[0][1] -> pair.second */")
        out.append("            c.bromRegisterAccess = { %s, %s };"
                   % (emit_u32(v[0][0]), emit_u32(v[0][1])))

    damode = getattr(cc, "damode", None)
    if damode is not None:
        mode = DAMODE_NAMES.get(int(damode))
        if mode is None:
            raise ValueError("unknown damode %r for hwcode 0x%04X" % (damode, code))
        out.append("            c.damode = EMtkDaMode::%s;" % mode)

    if getattr(cc, "has64bit", False):
        out.append("            c.has64bit = true;")
    if getattr(cc, "iot", False):
        out.append("            c.iot = true;")

    ccclk = getattr(cc, "cc_clk_base", 0x10000000)
    if ccclk != 0x10000000:
        out.append("            /* cc_clk_base override (non-default!) */")
        out.append("            c.ccClkBase = %s;" % emit_u32(ccclk))

    out.append("        }")


def collect_efuse_hwcodes(efuse_source: str):
    """Parse `hwcode in [0x..., 0x...]` branch lists inside Efuse.__init__."""
    codes = []
    for m in re.finditer(r"hwcode in \[([^\]]+)\]", efuse_source):
        for tok in m.group(1).split(","):
            tok = tok.strip()
            if tok:
                codes.append(int(tok, 0))
    seen = set()
    result = []
    for c in codes:
        if c not in seen:
            seen.add(c)
            result.append(c)
    return result


def build_efuse_row(hwcode: int, efuse_cls, out: list) -> None:
    e0 = efuse_cls(0, hwcode)
    e1 = efuse_cls(0x100000, hwcode)
    if not (e0.efuses or e0.internal_fuses or e0.external_fuses):
        return

    def enc(v0, v1):
        # Same slot evaluated at base=0 / base=0x100000:
        #   v0 == v1  -> absolute constant
        #   v0 != v1  -> `base + offset`, offset == v0
        if v0 == v1:
            return "{ %s, false }" % emit_u32(v0)
        return "{ %s, true }" % emit_u32(v0)

    out.append("        /* efuse layout 0x%04X */" % hwcode)
    out.append("        {")
    out.append("            SMtkEfuseRow r;")
    out.append("            r.hwCode = 0x%04X;" % hwcode)
    out.append("            r.efuses = { %s };"
               % ", ".join(enc(a, b) for a, b in zip(e0.efuses, e1.efuses)))
    if e0.internal_fuses:
        rows = ", ".join(
            "{ %s }" % ", ".join(enc(s0, s1) for s0, s1 in zip(r0, r1))
            for r0, r1 in zip(e0.internal_fuses, e1.internal_fuses))
        out.append("            r.internalFuses = { %s };" % rows)
    if e0.external_fuses:
        out.append("            r.externalFuses = { %s };"
                   % ", ".join(enc(a, b) for a, b in zip(e0.external_fuses, e1.external_fuses)))
    out.append("            rows.push_back(r);")
    out.append("        }")


def main() -> int:
    ap = argparse.ArgumentParser(description="Generate mtk_brom_config_data.inc from mtkclient.")
    ap.add_argument("--mtk-root", default=DEFAULT_MTK_ROOT,
                    help="root of the mtkclient checkout (contains mtkclient/config/brom_config.py)")
    ap.add_argument("--out", default=DEFAULT_OUT, help="output .inc path")
    args = ap.parse_args()

    sys.path.insert(0, args.mtk_root)
    from mtkclient.config import brom_config as bc

    out = io.StringIO()
    w = out.write
    w("/*\n")
    w(" * mtk_brom_config_data.inc — GENERATED FILE — DO NOT EDIT.\n")
    w(" * Regenerate: python tools/gen_mtk_brom_config.py --mtk-root %s\n"
      % args.mtk_root.replace("\\", "\\\\"))
    w(" *\n")
    w(" * Source of truth: mtkclient/config/brom_config.py\n")
    w(" *   - hwconfig : %d chip entries -> detail::ChipConfigTable()\n" % len(bc.hwconfig))
    w(" */\n")
    w("#ifndef MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_DATA_INC\n")
    w("#define MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_DATA_INC\n\n")
    w('#include "qunlocking/mtk/mtk_brom_config.h"\n\n')
    w("namespace qunlocking {\nnamespace mtk {\nnamespace detail {\n\n")

    # ---- hwconfig table ----------------------------------------------------
    w("/* Port of `hwconfig`, sorted by hwcode. */\n")
    w("inline const std::unordered_map<uint16_t, SMtkChipConfig>& ChipConfigTable() {\n")
    w("    static const std::unordered_map<uint16_t, SMtkChipConfig> table = [] {\n")
    w("        std::unordered_map<uint16_t, SMtkChipConfig> t;\n")
    chip_lines = []
    for code in sorted(bc.hwconfig.keys()):
        build_chip_config_block(code, bc.hwconfig[code], chip_lines)
    w("\n".join(chip_lines))
    w("\n")
    w("        return t;\n")
    w("    }();\n")
    w("    return table;\n")
    w("}\n\n")

    # ---- efuse rows ---------------------------------------------------------
    efuse_src = inspect.getsource(bc.Efuse)
    hwcodes = collect_efuse_hwcodes(efuse_src)
    w("/* Efuse(base, hwcode) layouts; entries tagged baseRelative are `base + offset`,\n")
    w(" * others are absolute constants (diff-encoded via base=0 vs base=0x100000). */\n")
    w("inline const std::vector<SMtkEfuseRow>& EfuseRows() {\n")
    w("    static const std::vector<SMtkEfuseRow> rows = [] {\n")
    w("        std::vector<SMtkEfuseRow> rows;\n")
    ef_lines = []
    for hw in hwcodes:
        build_efuse_row(hw, bc.Efuse, ef_lines)
    w("\n".join(ef_lines))
    w("\n")
    w("        return rows;\n")
    w("    }();\n")
    w("    return rows;\n")
    w("}\n\n")

    w("} // namespace detail\n")
    w("} // namespace mtk\n")
    w("} // namespace qunlocking\n\n")
    w("#endif /* MOBILEDIT_QUNLOCKING_MTK_BROM_CONFIG_DATA_INC */\n")

    out_path = os.path.normpath(args.out)
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(out.getvalue())

    efuse_count = sum(1 for l in ef_lines if l.strip().startswith("/* efuse layout"))
    print("Wrote %s" % out_path)
    print("  hwconfig entries : %d" % len(bc.hwconfig))
    print("  efuse layouts    : %d (hwcode branches scanned: %d)" % (efuse_count, len(hwcodes)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
