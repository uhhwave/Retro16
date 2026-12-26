"""Extract iPhone 8 (D20/D21) camera setfiles from Apple's 14.5 IPSW over HTTP ranges.

Uses Orchard's UDIF/APFS reader for byte-range access without downloading the IPSW.
Offsets and SHA-256s from OrchardLinux/orchard PR #915 and #938.
"""
import hashlib
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), 'orchard_src', 'src'))

from orchard.apple.remote_ipsw import RemoteZip, Member
from orchard.apple import udif, apfs

URL = ('https://updates.cdn-apple.com/2021SpringFCS/fullrestores/071-17716/'
       'B8F4C604-0526-4A46-83B3-B956078C574D/iPhone_4.7_P3_14.5_18E199_Restore.ipsw')
SIZE = 5060151546
CACHE_PATH = 'System/Library/Caches/com.apple.dyld/dyld_shared_cache_arm64'

TARGETS = [
    ('isp-set-5221_02', 1469329408, 18544, '4df3ff76e02b52012cb7a046efe7784a8d1b9467fed93d35deb9d3abf4a20a80'),
    ('isp-set-9251_02', 1469476864, 42476, '7e031b6700d217e3504cd63b9505a106e9b1587831736d2f0da89e5f95a01f5c'),
]


def read_volume_range(volume, private_id, offset, length):
    bs = volume.nx.block_size
    result = bytearray()
    pos = offset
    end = offset + length
    extents = volume.extents(private_id)
    for logical, elen, block in extents:
        estart, eend = logical, logical + elen
        if eend <= pos or estart >= end:
            continue
        lo = max(pos, estart)
        hi = min(end, eend)
        if len(result) < lo - offset:
            result += bytes((lo - offset) - len(result))
        if block == 0:
            result += bytes(hi - lo)
        else:
            result += volume.nx.source.read(volume.nx.offset + block * bs + (lo - estart), hi - lo)
        pos = max(pos, hi)
    if len(result) < length:
        result += bytes(length - len(result))
    return bytes(result[:length])


class LocalFile:
    def __init__(self, path):
        self.f = open(path, 'rb')
        self.size = os.path.getsize(path)
        self.downloaded = 0

    def read(self, offset, length):
        self.f.seek(offset)
        data = self.f.read(length)
        self.downloaded += len(data)
        return data


def main():
    local = LocalFile(os.path.join(os.path.dirname(__file__), 'iphone8_14.5.ipsw'))
    if local.size != SIZE:
        raise SystemExit(f'IPSW size mismatch: {local.size} != {SIZE}')
    archive = RemoteZip(local)
    images = [n for n in archive.members if n.lower().endswith('.dmg')]
    dmg = max(images, key=lambda n: archive.members[n][2])
    print('using DMG', dmg, archive.members[dmg], flush=True)
    source = Member(archive, dmg)
    image = udif.Udif(source)
    partition = [p for p in image.partitions if 'APFS' in p[0]][0]
    volume = apfs.Volume(apfs.Container(image, partition[1] * udif.SECTOR))
    oid = volume.lookup(CACHE_PATH)
    info = volume.inode(oid)
    print('dyld cache inode size', info['size'], 'flags', hex(info['bsd_flags']), flush=True)
    if info['bsd_flags'] & 0x20:
        raise SystemExit('dyld cache is decmpfs-compressed; need resource fork path')
    out_dir = os.path.join(os.path.dirname(__file__), 'd20_setfiles')
    os.makedirs(out_dir, exist_ok=True)
    for name, off, size, sha in TARGETS:
        data = read_volume_range(volume, info['private_id'], off, size)
        got = hashlib.sha256(data).hexdigest()
        ok = got == sha
        print(f'{name}: {len(data)} bytes sha256={got} MATCH={ok}', flush=True)
        with open(os.path.join(out_dir, name), 'wb') as f:
            f.write(data)
    print('total bytes read from local IPSW:', local.downloaded)


if __name__ == '__main__':
    main()
