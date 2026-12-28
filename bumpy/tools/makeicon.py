"""Draws the port's icon: an original design, no game artwork: a red ball lit from the
top left, with two eyes looking up and to the side. Written as tools/dist/icon/bumpy.ico (PNG
entries at 16, 24, 32, 48, 64 and 256 pixels, which Windows Vista and later read) and
tools/dist/icon/bumpy-256.png, both committed so that no build needs this script.

    python3 tools/makeicon.py"""
import math, os, struct, zlib

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'dist', 'icon')


def shade(x, y):
    """RGBA at (x, y) in the unit square, the ball centred."""
    cx, cy, r = 0.5, 0.53, 0.44
    dx, dy = (x - cx) / r, (y - cy) / r
    d2 = dx * dx + dy * dy
    if d2 > 1: return (0, 0, 0, 0)
    z = math.sqrt(1 - d2)
    lx, ly, lz = -0.45, -0.55, 0.7                      # the light, top left, towards the viewer
    n = (lx * dx + ly * dy + lz * z) / math.sqrt(lx * lx + ly * ly + lz * lz)
    lit = 0.25 + 0.75 * max(0.0, n)
    spec = max(0.0, n) ** 24 * 0.8
    col = [min(1.0, c * lit + spec) for c in (0.86, 0.12, 0.10)]
    for ex in (0.37, 0.61):                             # the eyes: white, a dark pupil looking up right
        ey, er = 0.40, 0.11
        if (x - ex) ** 2 + ((y - ey) / 1.25) ** 2 < er * er:
            px, py, pr = ex + 0.035, ey - 0.03, 0.05
            col = [0.05, 0.08, 0.25] if (x - px) ** 2 + (y - py) ** 2 < pr * pr else [0.97, 0.97, 0.97]
    return tuple(int(c * 255 + 0.5) for c in col) + (255,)


def render(n, ss=4):
    rows = []
    for j in range(n):
        row = bytearray(b'\0')
        for i in range(n):
            acc = [0, 0, 0, 0]
            for b in range(ss):
                for a in range(ss):
                    p = shade((i + (a + 0.5) / ss) / n, (j + (b + 0.5) / ss) / n)
                    for k in range(3): acc[k] += p[k] * p[3]
                    acc[3] += p[3]
            al = acc[3] / (ss * ss)
            row += bytes([int(acc[k] / acc[3]) if acc[3] else 0 for k in range(3)] + [int(al + 0.5)])
        rows.append(bytes(row))
    def chunk(t, d): return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', n, n, 8, 6, 0, 0, 0))
            + chunk(b'IDAT', zlib.compress(b''.join(rows), 9)) + chunk(b'IEND', b''))


def main():
    os.makedirs(OUT, exist_ok=True)
    sizes = (16, 24, 32, 48, 64, 256)
    pngs = [render(n) for n in sizes]
    head = struct.pack('<HHH', 0, 1, len(sizes))
    off, dirs = 6 + 16 * len(sizes), b''
    for n, p in zip(sizes, pngs):
        dirs += struct.pack('<BBBBHHII', n % 256, n % 256, 0, 0, 1, 32, len(p), off); off += len(p)
    open(os.path.join(OUT, 'bumpy.ico'), 'wb').write(head + dirs + b''.join(pngs))
    open(os.path.join(OUT, 'bumpy-256.png'), 'wb').write(pngs[-1])
    print('makeicon: tools/dist/icon/bumpy.ico (%d bytes), bumpy-256.png' % off)


if __name__ == '__main__':
    main()
