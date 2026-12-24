"""Recover string literals passed to H10ISPGetCFPreferenceNumber from quiet disassembly."""
import re
from pathlib import Path

DIS = Path(__file__).parent / "analysis/out13_H10ISP.disasm.txt"
STR = Path(__file__).parent / "analysis/out13_H10ISP.strings.txt"

strings = {}
for l in STR.read_text(errors="replace").splitlines():
    m = re.match(r"0x([0-9a-f]+):\s+\"(.*)\"$", l)
    if m:
        strings[int(m.group(1), 16)] = m.group(2)

lines = DIS.read_text(errors="replace").splitlines()
# regs hold page base from adrp; add reg, reg, #imm -> address
pages = {}
for i, l in enumerate(lines):
    pass

call_idxs = [i for i, l in enumerate(lines) if "bl\t0x1f3f1e964" in l]
print("calls:", len(call_idxs))
keys = []
for idx in call_idxs:
    local_pages = {}
    cands = []
    for j in range(max(0, idx - 20), idx):
        m = re.match(r"0x[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+)+adrp\s+(x\d+),\s*0x([0-9a-f]+)", lines[j])
        if m:
            local_pages[m.group(1)] = int(m.group(2), 16)
        m = re.match(r"0x[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+)+add\s+(x\d+),\s*(x\d+),\s*#0x([0-9a-f]+)", lines[j])
        if m and m.group(2) in local_pages:
            a = local_pages[m.group(2)] + int(m.group(3), 16)
            if a in strings:
                cands.append((m.group(1), strings[a]))
    # x0 = key, x1 = domain typically
    key = next((s for r, s in cands if r == "x0"), None)
    dom = next((s for r, s in cands if r == "x1"), None)
    keys.append((key, dom))

from collections import Counter
for (k, d), n in Counter(keys).most_common():
    if k or d:
        print(f"  {n:3d}  key={k!r} domain={d!r}")
