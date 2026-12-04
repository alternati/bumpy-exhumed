#!/usr/bin/env python3
"""Decoder for BUMPY level files D?.BUM (and other chunk-packed data files).

Unpacker: port of S0C28.ASM (_sub_1C280, called through unpack_chunks in A7B4A.ASM).
A packed block is a list of chunks, each unpacked in place; every chunk's output may be
another chunk header. Header, 12 bytes, big-endian:
  +0 dword  unpacked size
  +4 dword  (stored word-swapped; only enters the checksum)
  +8 word   type: low bits pick the handler (_g_4E37[type-1]); bit 15 = last chunk
  +A word   checksum = XOR of the five words +0,+2,+4,+6,+8
  type 4  (_sub_1C414): RLE. +C escape byte; then: b != esc -> b; esc esc -> esc;
          esc v n -> v repeated n times (n = 0 -> 256, 8-bit dec loop).
  type 12 (_sub_1C730): zero suppression. +C word fill byte; then a bitmap of
          ceil(size/32)*4 bytes, 32-bit big-endian words, MSB first: bit 1 -> fill byte,
          bit 0 -> next literal byte (literals follow the bitmap); when literals run out
          the rest is the fill byte.
  other types: no handler (data stored as is).
A file that is not a valid chunk (bad checksum) is used as is (unpack returns 3).

Level layout (T0203.C / bumpy.h): unpacked D?.BUM = 2 bytes, then records of 0xC2 bytes
(struct s_A0D8): tile[48], wall[48], item[48], startcell, exitcell, nitems, moncell,
path, monturn, monkind, pad[0x2B]. Board 6 rows x 8 columns (cell = row*8+col, assumed).
"""
import sys, struct, glob, os

def be16(b, o): return (b[o] << 8) | b[o + 1]

def check_header(b):
    if len(b) < 12: return None
    size = (be16(b, 0) << 16) | be16(b, 2)
    if size > 0xFFFFF: return None
    w4, w6, typ, ck = be16(b, 4), be16(b, 6), be16(b, 8), be16(b, 10)
    if typ & 0x7F00: return None
    tbl = [-1,0,0,0,0,0,0,1,1,1,2,2,0,1,3,3,-1,-1,1,-1,-1,-1,-1,-1,-1,3,-1,-1,3,3]
    t = typ & 0x3F
    if t > 0x1E or t >= len(tbl) or tbl[t] < 0: return None
    if (typ ^ be16(b, 0) ^ be16(b, 2) ^ w4 ^ w6) != ck: return None
    return size, typ

def unrle(b, size):
    esc = b[12]; i = 13; out = bytearray()
    while i < len(b) and len(out) < size:
        c = b[i]; i += 1
        if c != esc: out.append(c); continue
        v = b[i]; i += 1
        if v == esc: out.append(esc); continue
        n = b[i]; i += 1
        out += bytes([v]) * (n if n else 256)
    return bytes(out)

def unzero(b, size):
    fill = be16(b, 12) & 0xFF
    nmap = ((size + 31) // 32) * 4
    bm = b[14:14 + nmap]; lit = 14 + nmap; out = bytearray()
    for k in range(size):
        if lit >= len(b): break
        bit = (bm[k >> 3] >> (7 - (k & 7))) & 1
        if bit: out.append(fill)
        else: out.append(b[lit]); lit += 1
    out += bytes([fill]) * (size - len(out))
    return bytes(out)

def unpack(b, verbose=False):
    b = bytes(b)
    while True:
        h = check_header(b)
        if not h: return b
        size, typ = h
        t = typ & 0x7FFF
        if verbose: print('chunk type %04X size %d from %d' % (typ, size, len(b)), file=sys.stderr)
        if t == 4: b = unrle(b, size)
        elif t == 12: b = unzero(b, size)
        else: return b
        if typ & 0x8000: return b

RECLEN = 0xC2
def levels(data):
    n = (len(data) - 2) // RECLEN
    out = []
    for i in range(n):
        r = data[2 + i * RECLEN: 2 + (i + 1) * RECLEN]
        out.append(dict(tile=r[0:48], wall=r[48:96], item=r[96:144], start=r[144], exit=r[145],
                        nitems=r[146], moncell=r[147], path=r[148], monturn=r[149], monkind=r[150]))
    return out

def grid(a):
    return '\n'.join(' '.join('%02X' % a[r * 8 + c] for c in range(8)) for r in range(6))

def main():
    args = sys.argv[1:]
    find = None
    if '--find' in args:
        k = args.index('--find'); find = int(args[k + 1], 16); del args[k:k + 2]
    if not args:
        args = sorted(glob.glob(os.path.expanduser('~/game/data/D?.BUM')))
    for f in args:
        data = unpack(open(f, 'rb').read(), verbose=find is None)
        name = os.path.basename(f)
        lv = levels(data)
        if find is not None:
            for i, L in enumerate(lv):
                cells = [c for c in range(48) if L['tile'][c] == find]
                if cells: print('%s level %d: tile %02X at cells %s' % (name, i + 1, find, cells))
            continue
        print('== %s: unpacked %d bytes, header word %s, %d levels' % (name, len(data), data[:2].hex(), len(lv)))
        for i, L in enumerate(lv):
            print('-- level %d  start %d exit %d nitems %d moncell %d path %d monturn %d monkind %d'
                  % (i + 1, L['start'], L['exit'], L['nitems'], L['moncell'], L['path'], L['monturn'], L['monkind']))
            print('tiles:'); print(grid(L['tile']))
            print('walls:'); print(grid(L['wall']))
            print('items:'); print(grid(L['item']))

if __name__ == '__main__':
    main()
