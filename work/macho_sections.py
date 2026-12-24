"""Compare Mach-O section bytes between two extracted dylibs."""
import hashlib
import struct
import sys
from pathlib import Path


def sections(path):
    data = Path(path).read_bytes()
    magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, reserved = struct.unpack_from("<IiiIIIII", data, 0)
    assert magic == 0xFEEDFACF, hex(magic)
    out = {}
    off = 32
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from("<II", data, off)
        if cmd == 0x19:  # LC_SEGMENT_64
            segname = data[off + 8:off + 24].rstrip(b"\x00").decode("ascii", "replace")
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            soff = off + 72
            for i in range(nsects):
                sectname = data[soff:soff + 16].rstrip(b"\x00").decode("ascii", "replace")
                addr, size, sect_off = struct.unpack_from("<QQI", data, soff + 32)
                out[(segname, sectname)] = (data[sect_off:sect_off + size], addr, size)
                soff += 80
        off += cmdsize
    return out


def main(a, b):
    sa, sb = sections(a), sections(b)
    print(f"sections: {len(sa)} vs {len(sb)} | only A: {set(sa)-set(sb)} | only B: {set(sb)-set(sa)}")
    total_diff = 0
    for k in sorted(set(sa) & set(sb)):
        da, aa, la = sa[k]
        db, ab, lb = sb[k]
        same = da == db
        nd = sum(x != y for x, y in zip(da, db)) if la == lb else -1
        if la != lb or not same:
            total_diff += max(nd, 0)
            print(f"  DIFF {k[0]},{k[1]}: size {la} vs {lb}, differing bytes {nd}, sha {hashlib.sha256(da).hexdigest()[:12]} vs {hashlib.sha256(db).hexdigest()[:12]}")
    print(f"total differing bytes in shared sections: {total_diff}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
