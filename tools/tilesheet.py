#!/usr/bin/env python3
"""tilesheet.py [OUT.png]: a picture of every tile, wall and item, from the game's sprite bank.

Reads BUMSPJEU.BIN in ~/game/data (the bank files_load_game loads: 4-byte big-endian offsets, each to an
image with a 12-byte big-endian header before its pixels, rows of 8-byte groups = four 16-pixel plane
words; see _ega_spr_image_fixup in SPRITES.ASM) and the tables of the sources (tileframe0 -> animframes ->
frames for tiles, wallframe0 -> wallframes for walls, sprite 179h + n for items: board_draw in GAME.C).
Writes a PNG (default build/tilesheet.png): three bands, tiles 1..21h, walls 1..15h, items 1..30h, 12 to a
row in number order (PER), each in a 40 x 40 pixel box drawn 3 times enlarged (ZOOM); TILES='5 6 13' draws
only those tiles, with the standard 16 EGA
colours (the game's own palettes are not applied). A wall's sprite is its frame's number + F1h, as
wallanim_render in GAME.C adds it (an earlier pass's wall band lacked the F1h and was wrong).
The picture is game data: it stays in build/."""
import os, re, struct, sys, zlib, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import names
out = sys.argv[1] if len(sys.argv) > 1 else 'build/tilesheet.png'
bank = open(os.path.expanduser('~/game/data/BUMSPJEU.BIN'), 'rb').read()
src = ''.join(open(f).read() for f in glob.glob('src/game/*.C'))
def nums(name, kind=r'unsigned char'):
    m = re.search(kind + r' ' + name + r'\[[^=]*=\s*\{(.*?)\};', src, re.S)
    return m.group(1)
tileframe0 = [int(x, 16) for x in re.findall(r'0x[0-9A-F]+', nums(names.TILE_FRAME0))]
wallframe0 = [int(x, 16) for x in re.findall(r'0x[0-9A-F]+', nums(names.WALL_FRAME0))]
def frametab(arr, name):
    flat = [int(x, 16) for x in re.findall(r'0x[0-9A-F]+', nums(arr + r'\[\d+\]', r'u?int(?:16)?'))]
    pairs = [(flat[i], flat[i + 1]) for i in range(0, len(flat), 2)]
    ptrs = []
    for x in nums(r'\*' + name, r'u?int(?:16)?').replace('\n', ' ').split(','):
        x = x.strip()
        m = re.match(arr + r'\[(\d+)\]', x)
        ptrs.append(pairs[int(m.group(1))] if m else None)
    return ptrs
wf = re.search(r'u?int(?:16)? \*' + names.WALL_FRAME_PTRS + r'\[\d+\] = \{\s*[^,]*,\s*(\w+)\[', src).group(1)
animframes = frametab(names.TILE_FRAMES, names.TILE_FRAME_PTRS)
wallframes = frametab(wf, names.WALL_FRAME_PTRS)
def image(n):
    off = struct.unpack('>I', bank[n * 4:n * 4 + 4])[0]
    if not off: return None
    off += 0x800          # ega_bank_fixup: the offsets count from 800h, the end of the 512-entry table
    if off > len(bank): return None
    recs, flags, oy, ox, w, h = struct.unpack('>6h', bank[off - 12:off])
    if w <= 0 or h <= 0 or (flags & 0xC0) or w > 80 or h > 100: return None
    px = [[0] * (w * 4) for _ in range(h)]
    p = off
    for y in range(h):
        for g in range(w // 4):
            grp = bank[p:p + 8]; p += 8
            if len(grp) < 8: return None
            for pl in range(4):
                word = (grp[2 * pl] << 8) | grp[2 * pl + 1]
                for b in range(16):
                    if word & (0x8000 >> b): px[y][g * 16 + b] |= 1 << pl
    return px, ox, oy
EGA = [(0,0,0),(0,0,170),(0,170,0),(0,170,170),(170,0,0),(170,0,170),(170,85,0),(170,170,170),
       (85,85,85),(85,85,255),(85,255,85),(85,255,255),(255,85,85),(255,85,255),(255,255,85),(255,255,255)]
BOX, Z, PER = 40, int(os.environ.get('ZOOM', '3')), int(os.environ.get('PER', '12'))
ONLY = [int(x, 16) for x in os.environ.get('TILES', '').split()]   # TILES='5 6 13': only these tiles, no walls or items
bands = [('tile', [(n, animframes[tileframe0[n]][1] if tileframe0[n] and animframes[tileframe0[n]] else None) for n in range(1, 0x22)]),
         ('wall', [(n, wallframes[wallframe0[n]][1] + 0xF1 if wallframe0[n] and wallframes[wallframe0[n]] else None) for n in range(1, 0x16)]),
         ('item', [(n, 0x179 + n) for n in range(1, 0x31)])]
if ONLY:
    bands = [('tile', [(n, spr) for n, spr in bands[0][1] if n in ONLY])]
rows = sum((len(b) + PER - 1) // PER for _, b in bands) + len(bands)
W, Hh = PER * BOX * Z, rows * BOX * Z
img = [[(40, 40, 60)] * W for _ in range(Hh)]
r = 0
for name, items in bands:
    for k, (n, spr) in enumerate(items):
        cx, cy = (k % PER) * BOX * Z, (r + k // PER) * BOX * Z
        for i in range(BOX * Z):              # box frame
            img[cy][cx + i] = img[cy + i][cx] = (90, 90, 110)
        got = image(spr) if spr is not None else None
        print('%s %02Xh sprite %s %s' % (name, n, '%Xh' % spr if spr is not None else '-', '%dx%d' % (len(got[0][0]), len(got[0])) if got else 'none'))
        if not got: continue
        px = got[0]
        for y in range(min(len(px), BOX - 2)):
            for x in range(min(len(px[0]), BOX - 2)):
                c = px[y][x]
                if c:
                    for dy in range(Z):
                        for dx in range(Z):
                            img[cy + (y + 1) * Z + dy][cx + (x + 1) * Z + dx] = EGA[c]
    r += (len(items) + PER - 1) // PER + 1
raw = b''.join(b'\0' + bytes(v for p in row for v in p) for row in img)
def chunk(t, d): return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
open(out, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', W, Hh, 8, 2, 0, 0, 0)) + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))
print('wrote', out, W, 'x', Hh)
