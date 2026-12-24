"""Recover key, domain and default int passed to H10ISPGetCFPreferenceNumber."""
import re
from collections import Counter
from pathlib import Path

DIS = Path(__file__).parent / "analysis/out13_H10ISP.disasm.txt"
STR = Path(__file__).parent / "analysis/out13_H10ISP.strings.txt"

strings = {}
for l in STR.read_text(errors="replace").splitlines():
    m = re.match(r"0x([0-9a-f]+):\s+\"(.*)\"$", l)
    if m:
        strings[int(m.group(1), 16)] = m.group(2)

lines = DIS.read_text(errors="replace").splitlines()
call_idxs = [i for i, l in enumerate(lines) if "bl\t0x1f3f1e964" in l]
rows = []
for idx in call_idxs:
    pages, cands, w2 = {}, {}, None
    for j in range(max(0, idx - 20), idx):
        l = lines[j]
        m = re.match(r"0x[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+)+adrp\s+(x\d+),\s*0x([0-9a-f]+)", l)
        if m:
            pages[m.group(1)] = int(m.group(2), 16)
        m = re.match(r"0x[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+)+add\s+(x\d+),\s*(x\d+),\s*#0x([0-9a-f]+)", l)
        if m and m.group(2) in pages:
            a = pages[m.group(2)] + int(m.group(3), 16)
            if a in strings:
                cands[m.group(1)] = strings[a]
        m = re.match(r"0x[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+)+mov\s+(w2|w2|w8|w9),\s*#0x([0-9a-f]+)", l)
        if m and m.group(1) == "w2":
            w2 = int(m.group(2), 16)
        m = re.match(r"0x[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+)+mov\s+w2,\s*#(\d+)", l)
        if m:
            w2 = int(m.group(1))
    key = cands.get("x0")
    dom = cands.get("x1")
    rows.append((key, dom, w2))

for k, d, defv in sorted((r for r in rows if r[0]), key=lambda r: (r[0] or "")):
    print(f"{str(k):46s} dom={str(d):20s} default={defv}")
