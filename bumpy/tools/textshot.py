"""Checks a screenshot of the port's text screen (src/port/sys/textmode.c) against the text
the game printed, as the port's log has it ("bumpy: text ROW,COL: TEXT" lines, int 21h AH=9 at the
cursor). The picture must be 640 by 400, and every one of its 80 by 25 cells must show, pixel for
pixel, the glyph of the runtime's font (Exhume's runtime/port/ui/font.c, Spleen 8x16) for the
character the log puts there (a blank for the rest): foreground where the glyph has a bit, the
background elsewhere. The last screen in the log counts (from its last line at row 1, column 1,
the title each menu prints first).

    python3 tools/textshot.py SHOT.png PORT.LOG [FONT_C]

Exit status 0 when it matches; prints the first cell that does not."""
import re, sys, zlib, struct, os


def png(path):
    d = open(path, 'rb').read()
    assert d[:8] == b'\x89PNG\r\n\x1a\n', 'not a PNG'
    i, idat, pal = 8, b'', None
    while i < len(d):
        n, t = struct.unpack('>I4s', d[i:i + 8]); c = d[i + 8:i + 8 + n]; i += 12 + n
        if t == b'IHDR': w, h, depth, ctype = struct.unpack('>IIBB', c[:10])
        elif t == b'PLTE': pal = [tuple(c[k:k + 3]) for k in range(0, len(c), 3)]
        elif t == b'IDAT': idat += c
    bpp = {2: 3, 6: 4, 3: 1, 0: 1, 4: 2}[ctype]
    assert depth == 8, 'only 8-bit PNGs'
    raw, stride, out, prev = zlib.decompress(idat), w * bpp, [], bytearray(w * bpp)
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            a = line[x - bpp] if x >= bpp else 0; b = prev[x]; c = prev[x - bpp] if x >= bpp else 0
            if f == 1: line[x] = (line[x] + a) & 255
            elif f == 2: line[x] = (line[x] + b) & 255
            elif f == 3: line[x] = (line[x] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c; pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        out.append([tuple(line[x * bpp:x * bpp + 3]) if ctype in (2, 6) else pal[line[x]] if ctype == 3 else (line[x],) * 3
                    for x in range(w)])
        prev = line
    return w, h, out


def font(path):
    # the table's rows in index order, 0..255 (labelled by number, or by the character itself)
    rows = re.findall(r'^\s*/\*.*?\*/\s*\{([^}]*)\}', open(path).read(), re.M)
    return {k: [int(v, 16) for v in body.split(',')] for k, body in enumerate(rows)}


def main(a):
    if len(a) < 2: sys.exit(__doc__)
    fpath = a[2] if len(a) > 2 else os.path.join(os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume'),
                                                    'runtime/port/ui/font.c')
    F = font(fpath)
    lines = [m.groups() for m in re.finditer(r'text (\d+),(\d+): (.*?)\r?$', open(a[1], errors='replace').read(), re.M)]
    starts = [i for i, (r, c, _) in enumerate(lines) if (r, c) == ('1', '1')]
    if not starts: sys.exit('textshot: no text in the log')
    screen = [[' '] * 80 for _ in range(25)]
    for r, c, t in lines[starts[-1]:]:
        for k, ch in enumerate(t):
            if int(c) + k < 80: screen[int(r)][int(c) + k] = ch
    w, h, px = png(a[0])
    if (w, h) != (640, 400): sys.exit(f'textshot: the picture is {w}x{h}, not the text screen\'s 640x400')
    bg = px[399][639]
    for r in range(25):
        for c in range(80):
            g = F.get(ord(screen[r][c]), [0] * 16)
            for y in range(16):
                for x in range(8):
                    on = px[r * 16 + y][c * 8 + x] != bg
                    if on != bool(g[y] & (0x80 >> x)):
                        sys.exit(f'textshot: cell {r},{c} ({screen[r][c]!r}) differs at pixel {x},{y}')
    text = [''.join(row).rstrip() for row in screen]
    print('textshot: identical: ' + ' | '.join(t.strip() for t in text if t.strip()))


if __name__ == '__main__':
    main(sys.argv[1:])
