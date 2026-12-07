"""Differential fuzz of the port's hand-written RANDOM (src/port/sys/random.c) against the
original's bytes (docs/PORT.md, M4): RANDOM.ASM's rnd_seed_far and rnd_word_far run from
the user's EXE in Unicorn, the port's C through ctypes, on the same seeds and the same three state
words, and every result and state word compared.

    python3 tools/fuzzrandom.py [--cases N] [--seed S]

Exhume's tools/fuzzasm.py is the general tool; it needs the port's x86 runtime and glue, which
BUMPY's port does not build yet. This one needs only Unicorn and a host C compiler.
"""
import os, sys, random, struct, subprocess, tempfile, ctypes, argparse
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16
from unicorn import x86_const as X

here = os.path.dirname(os.path.abspath(__file__)); root = os.path.dirname(here)
EXE = os.path.expanduser(os.environ.get('BUMPY_EXE', '~/game/BUMPY.EXE'))
SEG, DGROUP = 0x0CE5, 0x103B            # RANDOM's code paragraph and DGROUP's, as the EXE has them
SEED_OFF, WORD_OFF = 0x00, 0x1F         # targets/RANDOM.tsv: rnd_seed_far, rnd_word_far


def load():
    d = open(EXE, 'rb').read()
    hdr = struct.unpack_from('<H', d, 8)[0] * 16
    img = d[hdr:]
    # the three state words: their DGROUP offsets from the original's map
    m = open(os.path.join(root, 'build', 'LINK', 'out', 'BUMPY.MAP'), encoding='latin1').read()
    offs = {}
    for l in m.splitlines():
        p = l.split()
        if len(p) >= 2 and p[-1] in ('_rnd_value', '_rnd_mix_b', '_rnd_mix_c') and p[0].startswith('103B:'):
            offs[p[-1]] = int(p[0].split(':')[1], 16)
    return img, offs


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--cases', type=int, default=2000)
    ap.add_argument('--seed', type=int, default=None); a = ap.parse_args()
    seed = a.seed if a.seed is not None else random.randrange(1 << 30)
    rng = random.Random(seed)
    img, offs = load()
    if len(offs) != 3: sys.exit(f'fuzzrandom: the map lacks the state words ({offs}): run make check first')
    so = os.path.join(tempfile.mkdtemp(), 'random.so')
    subprocess.run([os.environ.get('CC', 'cc'), '-O1', '-shared', '-fPIC', '-o', so,
                    os.environ.get('FUZZRANDOM_C', os.path.join(root, 'src', 'port', 'sys', 'random.c'))], check=True)
    lib = ctypes.CDLL(so); lib.rnd_word.restype = ctypes.c_int
    st = {n: ctypes.c_uint16.in_dll(lib, n[1:]) for n in offs}
    uc = Uc(UC_ARCH_X86, UC_MODE_16); uc.mem_map(0, 0x110000)
    uc.mem_write(0, img[:0x100000])
    STK = 0x9000
    def call(off, ax):
        uc.reg_write(X.UC_X86_REG_SS, STK); uc.reg_write(X.UC_X86_REG_SP, 0xFFF0)
        uc.mem_write(STK * 16 + 0xFFF0, struct.pack('<HH', 0xFFFF, 0x0000))   # far return to 0000:FFFF
        uc.reg_write(X.UC_X86_REG_CS, SEG); uc.reg_write(X.UC_X86_REG_AX, ax)
        uc.emu_start(SEG * 16 + off, 0xFFFF, count=200)
        return uc.reg_read(X.UC_X86_REG_AX)
    def dstate(): return {n: struct.unpack('<H', uc.mem_read(DGROUP * 16 + o, 2))[0] for n, o in offs.items()}
    def dset(v):
        for n, o in offs.items(): uc.mem_write(DGROUP * 16 + o, struct.pack('<H', v[n]))
    edge = [0, 1, 0xFFFF, 0x7FFF, 0x8000, 0x2432, 0x3812, 0x1C12]
    bad = 0
    for k in range(a.cases):
        if k % 2:       # rnd_seed, then a run of rnd_word: the game's way
            s = edge[k // 2 % len(edge)] if k < 2 * len(edge) else rng.randrange(0x10000)
            call(SEED_OFF, s); lib.rnd_seed(ctypes.c_int(s - 0x10000 if s & 0x8000 else s))
        else:           # arbitrary state words, which no seed may reach
            v = {n: rng.randrange(0x10000) for n in offs}; dset(v)
            for n in offs: st[n].value = v[n]
        for i in range(rng.randrange(1, 20)):
            want = call(WORD_OFF, 0); got = lib.rnd_word() & 0xFFFF
            ds, cs = dstate(), {n: st[n].value for n in offs}
            if want != got or ds != cs:
                bad += 1
                if bad <= 5: print(f'DIFF case {k} call {i}: original AX {want:04X} {ds}, port {got:04X} {cs}')
                break
    print(f'fuzzrandom: seed {seed}, {a.cases} cases: ' + ('all identical' if not bad else f'{bad} differ'))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
