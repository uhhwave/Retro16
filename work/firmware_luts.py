"""Scan ISP firmware __TEXT.__const for 256-entry uint16 monotonic LUTs (tone/sharpen curves)."""
import struct
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
from macho_sections import sections


def scan(path):
    data = sections(path)[("__TEXT", "__const")][0]
    n = len(data)
    hits = []
    # look for 256-item uint16 runs that are mostly monotonic (tone/gamma/CTF LUTs)
    for off in range(0, n - 512, 2):
        vals = struct.unpack_from("<256H", data, off)
        inc = sum(1 for a, b in zip(vals, vals[1:]) if b >= a)
        dec = sum(1 for a, b in zip(vals, vals[1:]) if b <= a)
        if max(inc, dec) >= 245 and vals[-1] > vals[0]:
            # avoid all-zero/flat
            if vals[0] < vals[-1] and vals[-1] <= 65535:
                hits.append((off, inc, dec, vals[0], vals[16], vals[64], vals[128], vals[192], vals[255]))
    return n, hits


for p in sys.argv[1:]:
    n, hits = scan(p)
    print(f"=== {p}: __TEXT.__const={n} bytes, monotonic uint16 LUT candidates={len(hits)} ===")
    for h in hits[:25]:
        print("  off=0x%06x inc=%d dec=%d  vals[0,16,64,128,192,255]=%s" % (h[0], h[1], h[2], h[3:]))
