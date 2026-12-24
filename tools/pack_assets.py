#!/usr/bin/env python3
"""Compresses the large files in assets/ for faster start-up (the game reads both forms). Run after any tool that writes assets.
python3 tools/pack_assets.py [ASSETS_DIR]      needs: pip install lz4
Format: b"ZLZ4", u32 size, u32 packed size, one LZ4 block. Already packed files are skipped, so it is safe to run again.
Also imported by the tools that read assets back: read_asset(path) returns the unpacked bytes."""
import array, os, struct, sys

def read_asset(path):
    with open(path, 'rb') as f:
        d = f.read()
    if d[:4] != b'ZLZ4':
        return d
    import lz4.block
    size, n = struct.unpack('<2I', d[4:12])
    return lz4.block.decompress(d[12:12 + n], uncompressed_size=size)

MASK = 0xF79E   # 1.03: the zombie sheets are stored with 4 bits per colour channel (they were 5/6/5), so they pack much smaller

def lighten(name, d):
    """Drops the low colour bits of zombie sheets (not the death close-ups: they band). The key 0xF81F is kept; safe to run again."""
    if name.startswith('zombie') and name.endswith('.zs'):
        n, w, h, levels = struct.unpack('<4H', d[4:12])
        start, end = 18, 18 + 2 * n * sum((w >> l) * (h >> l) for l in range(levels))   # the eye table follows
    else:
        return d
    px = array.array('H', d[start:end])
    px = array.array('H', (c if c == 0xF81F else c & MASK for c in px))
    return d[:start] + px.tobytes() + d[end:]

def main(root):
    import lz4.block
    before = after = 0
    for dp, _, names in os.walk(root):
        for name in sorted(names):
            path = os.path.join(dp, name)
            with open(path, 'rb') as f:
                d = f.read()
            before += len(d)
            packed = d[:4] == b'ZLZ4'
            raw = read_asset(path)
            light = lighten(name, raw)
            if (light != raw or not packed) and len(light) > 100000 and not name.endswith('.raw'):   # sounds hardly shrink
                c = lz4.block.compress(light, mode='high_compression', compression=12, store_size=False)
                if len(c) < 0.8 * len(light):
                    d = b'ZLZ4' + struct.pack('<2I', len(light), len(c)) + c
                    with open(path, 'wb') as f:
                        f.write(d)
            after += len(d)
    print(f'assets: {before / 1e6:.1f} MB -> {after / 1e6:.1f} MB')

if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else 'assets')
