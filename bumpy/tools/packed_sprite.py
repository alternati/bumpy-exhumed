#!/usr/bin/env python3
"""The engine's packed-sprite path, which the game's own data never takes (BUMSPJEU.BIN has no packed
sprite), shown in one session:

    python3 tools/packed_sprite.py [--out build/packed/] [--sprite 392]

Held at PRETTY level 1's start, a packed copy (format bit 40h) of a plain 16-pixel-wide sprite is written
over the data of sprite 473 (660 bytes, used as scratch room) and the monster's three frames (table entries
363..365) are pointed at it: a 12-byte header, one control byte FFh per group (w/4 * h groups of 8 bytes),
then each group's bytes in the order B0 B4 B1 B5 B2 B6 B3 B7. sprite_draw's sprite_list_prep_far then
unpacks it into spr_work_buf at every draw and leaves the buffer's address in the record (+0Ch). The tool
reads the unpacked image back from the game's memory:
  - flags 80h (no flip): every group of 8 bytes is 00 00 00 00 00 0F 00 00. SPRITES's unpack_noflip_group (was L3003) loads the control
    byte into CL and tests the carries of `shl cx,1`, which are CH's bits (the group count's high byte, 0):
    no image byte is read. The 0Fh is the control byte's bits 4..1, shifted into CH and stored where the
    group's fourth odd byte belongs (on screen: a block 4 pixels wide). Likely an original bug.
  - flags A0h (flip): the buffer is the plain image mirrored: each row's two 4-byte halves change places and
    every byte's bits are reversed (flip_table, EGA/VGA).
Prints one `packed:` line per finding and ends with `packed: as expected` (status 0) or `packed: NOT as
expected` (status 1). Shots noflip.png and flip.png are saved in --out (game state: build/ only)."""
import os, sys, time, struct
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import play_pretty as P
import frames, names as N
from play_pretty import ds

MON = (363, 364, 365)          # the monster's frames in PRETTY level 1
SCRATCH = 473                  # the sheet's largest sprite (12 + 648 bytes): room for the packed copy


def pack(header, data):
    """the packed (40h) form of a plain sprite: every byte kept (control FFh)"""
    w, h = struct.unpack('<HH', header[8:12]); hd = bytearray(header); hd[2] |= 0x40
    groups = [data[i:i + 8] for i in range(0, 8 * (w // 4) * h, 8)]
    return bytes(hd) + b'\xff' * len(groups) + b''.join(bytes([g[0], g[4], g[1], g[5], g[2], g[6], g[3], g[7]]) for g in groups)


def mirror(data, w):
    """a plain image mirrored (EGA/VGA): a row is w/4 groups of 8 bytes, each group two 4-byte halves (8 pixels
    each, 4 planes): the groups and the halves change places and each byte's bits are reversed"""
    rev = lambda b: int('{:08b}'.format(b)[::-1], 2); n = 8 * (w // 4); out = b''
    for y in range(0, len(data), n):
        gs = [data[y + i:y + i + 8] for i in range(0, n, 8)][::-1]
        out += b''.join(bytes(rev(b) for b in g[4:8]) + bytes(rev(b) for b in g[0:4]) for g in gs)
    return out


def run(s, log, sprite):
    sym = {l.split('\t')[0][1:]: int(l.split('\t')[1][3:], 16) for l in open(os.path.join(ROOT, 'symbols.tsv')) if '\tDS:' in l}
    hold = P.hold_at_start(s, N.LOOP_A, log); ob = P.code_phys(s, frames.exit_ip(N.LOOP_B))[0]; st, ln = P.stack_area(s)
    rec = lambda: s.dump('rec', ds(sym[N.MON_SPR]), 24)
    far = lambda b: struct.unpack('<H', b[2:4])[0] * 16 + struct.unpack('<H', b[0:2])[0]
    table = far(rec()[6:10]); ent = lambda k: s.dump('ent', '%X' % (table + 4 * k), 4)
    a = far(ent(sprite)); header = s.dump('hd', '%X' % (a - 12), 12); w, h = struct.unpack('<HH', header[8:12])
    if w != 4 or header[2] & 0xC0: raise RuntimeError('sprite %d: w %d, format %02X: a plain 16-pixel-wide sprite is wanted' % (sprite, w, header[2]))
    plain = s.dump('dat', '%X' % a, 8 * (w // 4) * h); pk = pack(header, plain); e = ent(SCRATCH); q = far(e) - 12
    for o in range(0, len(pk), 32): s.step('p:%X:%s' % (q + o, pk[o:o + 32].hex().upper()))
    if s.dump('rb', '%X' % q, len(pk)) != pk: raise RuntimeError('the packed copy did not read back')
    for k in MON: s.step('p:%X:%s' % (table + 4 * k, e.hex().upper()))
    print('packed: sprite %d (16 x %d, %d bytes plain) packed into %d bytes at %X; the monster\'s frames point at it' % (sprite, h, len(plain), len(pk), q), flush=True)
    s.step('D:ArrowRight')                        # the ball leaves the start cell (a bounce crumbles it)
    got = {}
    for name, flags in (('noflip', 0x80), ('flip', 0xA0)):
        s.step('p:' + ds(sym[N.MON_SPR] + 10) + ':%02X' % flags)
        for i in range(3):
            if not s.step_loop(hold, ob, st, ln): raise RuntimeError('not held')
        r = rec(); buf = far(r[12:16]); got[name] = (r[11], s.dump('buf', '%X' % buf, len(plain)), buf); s.step('s:' + name)
        log('%s: flags %02X, the record\'s format byte %02X, image at %X' % (name, r[10], r[11], buf))
    s.step('U:ArrowRight')
    ok = True
    for name in ('noflip', 'flip'):
        if got[name][0] & 0x40 == 0 or got[name][2] == a: print('packed: %s: the unpack path was not taken (format %02X)' % (name, got[name][0])); ok = False
    want = bytes([0, 0, 0, 0, 0, (0xFF >> 1) & 15, 0, 0]) * (len(plain) // 8); z = got['noflip'][1] == want; same = got['noflip'][1] == plain
    print('packed: no flip (80h): every group is 00 00 00 00 00 0F 00 00 (no image byte read): %s; equal to the plain image: %s; first groups %s' % (
        z, same, got['noflip'][1][:16].hex()), flush=True)
    m = got['flip'][1] == mirror(plain, w); d = sum(1 for x, y in zip(got['flip'][1], mirror(plain, w)) if x != y)
    print('packed: flip (A0h): equal to the plain image mirrored: %s (%d bytes differ); equal to the plain image: %s' % (m, d, got['flip'][1] == plain), flush=True)
    return ok and z and not same and m and any(plain) and mirror(plain, w) != plain


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(prog='packed_sprite.py')
    ap.add_argument('--exe', default='build/LINK/out/BUMPY.EXE')
    ap.add_argument('--out', default='build/packed/')
    ap.add_argument('--sprite', type=int, default=392, help='a plain 16-pixel-wide sprite that is not symmetric (392: an ice-cream cup)')
    ap.add_argument('--video', help='the video menu key: F2 (EGA) or F3 (VGA, the default); the emulator\'s menu offers no other')
    a = ap.parse_args(argv)
    P.in_build(a.out, '--out'); os.makedirs(a.out, exist_ok=True); t0 = time.time()
    def log(*x): print('%5.0fs' % (time.time() - t0), *x, flush=True)
    try:
        with P.started(a.exe, a.out, log, video=a.video) as s: ok = run(s, log, a.sprite)
    except P.NotOffered as e: raise SystemExit('packed: ' + str(e))      # At once, no retry
    print('packed: as expected' if ok else 'packed: NOT as expected', flush=True)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
