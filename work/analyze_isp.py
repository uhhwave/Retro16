"""Compare symbol/string inventories of two ISP .mediacapture dylibs."""
import re
import sys
from collections import Counter
from pathlib import Path

ANALYSIS = Path(__file__).parent / "analysis"


def load(tag, kind):
    p = ANALYSIS / f"{tag}.{kind}.txt"
    return p.read_text(encoding="utf-8", errors="replace").splitlines() if p.exists() else []


def symbols(tag):
    out = []
    for line in load(tag, "symbols"):
        m = re.match(r"0x[0-9a-f]+:\s+\([^)]+\)\s+\S+\s+(.*)", line)
        if m:
            out.append(m.group(1).strip())
    return out


def strings(tag):
    out = []
    for line in load(tag, "strings"):
        m = re.match(r"0x[0-9a-f]+:\s+\"(.*)\"$", line)
        if m:
            out.append(m.group(1))
    return out


def classes(syms):
    c = Counter()
    for s in syms:
        for m in re.finditer(r"\b(H\d+ISP)::([A-Za-z_][A-Za-z0-9_]*)", s):
            c[f"{m.group(1)}::{m.group(2)}"] += 1
    return c


def norm(s, gen):
    s = re.sub(r"\bH\d+ISP\b", "HXISP", s)
    s = re.sub(r"\bh\d+_isp\b", "hx_isp", s)
    return s


def main(a, b):
    sa, sb = symbols(a), symbols(b)
    stra, strb = strings(a), strings(b)
    print(f"=== {a} vs {b} ===")
    print(f"symbols: {len(sa)} vs {len(sb)} | strings: {len(stra)} vs {len(strb)}")
    print("\n--- H10/H13 C++ classes (top 40 by symbol count) ---")
    for name, n in classes(sa).most_common(40):
        print(f"  {n:4d}  {name}")
    print("\n--- C++ classes ---")
    for name, n in classes(sb).most_common(40):
        print(f"  {n:4d}  {name}")

    na = {norm(x, a) for x in sa}
    nb = {norm(x, b) for x in sb}
    print(f"\n--- Normalized symbols: only in {a} ({len(na - nb)}), only in {b} ({len(nb - na)}), shared ({len(na & nb)}) ---")
    for x in sorted(na - nb)[:60]:
        print(f"  - {x}")
    for x in sorted(nb - na)[:60]:
        print(f"  + {x}")

    ka = {norm(x, a) for x in stra if re.search(r"com\.apple\.|/usr/local/share|CISP_|Set[A-Z]|Enable[A-Z]|LTM|ToneCurve|MBNR|SmartHDR|Fusion|DeepFusion", x)}
    kb = {norm(x, b) for x in strb if re.search(r"com\.apple\.|/usr/local/share|CISP_|Set[A-Z]|Enable[A-Z]|LTM|ToneCurve|MBNR|SmartHDR|Fusion|DeepFusion", x)}
    print(f"\n--- Tuning-related strings: only in {a} ({len(ka - kb)}), only in {b} ({len(kb - ka)}) ---")
    for x in sorted(ka - kb)[:80]:
        print(f"  - {x}")
    for x in sorted(kb - ka)[:80]:
        print(f"  + {x}")
    print("\n--- Shared tuning-related strings (sample) ---")
    for x in sorted(ka & kb)[:60]:
        print(f"  = {x}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
