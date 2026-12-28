"""BUMPY's targets for Exhume's tools/fuzzasm.py ([fuzz] targets; docs/PORT.md, M4): the
HUGEPTR (hand-written C, src/port/sys/hugeptr.c; before, the translation) against the original's bytes in Unicorn. The three
routines take ES:DI and BX:AX and return a normalised DX:AX; DS is pointed at DGROUP and back."""
from fuzzasm import T, base_regs, word, EDGE16, ALLFLAGS

HUGEPTR = 0x0CDA
REGIONS = []            # the scratch and stack segments only (fuzzhost-bumpy.c)


def g_ptr(rng, k):
    """ES:DI any far pointer, BX:AX a 32-bit count: edge words first, then random ones."""
    r = base_regs(rng)
    n = len(EDGE16)
    r['es'] = word(rng, k % (n * 2) if k < n * 4 else 99)
    r['edi'] = (r['edi'] & ~0xFFFF) | word(rng, (k // 2) % (n * 2) if k < n * 4 else 99)
    r['eax'] = (r['eax'] & ~0xFFFF) | word(rng, (k // 3) % (n * 2) if k < n * 4 else 99)
    r['ebx'] = (r['ebx'] & ~0xFFFF) | word(rng, (k // 5) % (n * 2) if k < n * 4 else 99)
    return r, []


# Flags and the stack below SP compared too (sys/hugeptr.c leaves both as the original)
OUT = ('eax', 'edx', 'ebx', 'ecx', 'esi', 'edi', 'ebp', 'esp', 'ds', 'es')
TARGETS = [
    T('farptr_add', HUGEPTR, 0x0000, 'far', g_ptr, regs=OUT, stack=True, what='DX:AX = ES:DI + BX:AX, normalised'),
    T('farptr_sub', HUGEPTR, 0x0045, 'far', g_ptr, regs=OUT, stack=True, what='DX:AX = ES:DI - BX:AX, normalised'),
    T('farptr_norm', HUGEPTR, 0x0089, 'far', g_ptr, regs=OUT, stack=True, what='DX:AX = ES:DI normalised'),
]


# ---- UNPACK: unpack_chunks_far on the user's own packed files -------------------------
# DI:SI the buffer (the scratch segment, offset 0, as a DOS block starts), BX:AX the bytes
# read, DX:CX the buffer's capacity; DS = DGROUP, as the C calls it. The files are the user's
# ($BUMPY_DATA or ~/game/data: every .VEC picture); none is in the repository. Even cases take a file
# as it is, odd ones with a few random bytes changed (a bad header must fail the same way, and bad
# packed data must go wrong the same way). DGROUP holds UNPACK's own work variables, which the
# port keeps outside fuzzhost's regions: not compared.
import glob, os, struct
from fuzzasm import LOAD, SCRATCH, STACK
UNPACK = 0x0C28
DGROUP = 0x103B + LOAD
_DATA = os.path.expanduser(os.environ.get('BUMPY_DATA', '~/game/data'))
_PACKED = sorted(glob.glob(os.path.join(_DATA, '*.VEC')))
REGIONS = [(SCRATCH * 16, SCRATCH * 16 + 0x10000), (STACK * 16, STACK * 16 + 0x10000),
           (DGROUP * 16, DGROUP * 16 + 0x10000)]
_DG = [(DGROUP * 16, DGROUP * 16 + 0x10000)]
# The interrupt vectors (fuzzhost-bumpy.c's IVT region), and DOS's set and get vector modelled
# on them on the DOS side as the port's asm_int does (fuzzasm's DOS_INTS): TIMER's install, remove and
# int 8 replace run to their end on both sides
REGIONS += [(0, 0x400)]
DOS_INTS = {(0x21, 0x25), (0x21, 0x35)}
# And standard input (int 21h 0Bh, 07h, 08h) on the case's characters (regs['stdin']), which the
# port's asm_int reads from the runtime's asm_stdin (Exhume fuzzasm, fuzzhost; src/port/x86/dgwin.c)
DOS_INTS |= {(0x21, 0x0B), (0x21, 0x07), (0x21, 0x08)}


def g_unpack(rng, k):
    r = base_regs(rng)
    d = bytearray(open(_PACKED[(k // 2) % len(_PACKED)], 'rb').read()) if _PACKED else bytearray(64)
    if k & 1:
        for _ in range(rng.randrange(1, 4)):
            d[rng.randrange(len(d) if rng.random() < 0.5 else 12)] = rng.getrandbits(8)
    cap = 0x7D63
    r['ds'] = DGROUP
    r['edi'] = SCRATCH; r['esi'] = 0
    r['ebx'] = 0; r['eax'] = len(d)
    r['edx'] = 0; r['ecx'] = cap
    return r, [(SCRATCH * 16, bytes(d))]


TARGETS += [
    T('unpack_chunks', UNPACK, 0x0000, 'far', g_unpack, regs=('esp', 'ds', 'es', 'esi', 'edi', 'ebp'), flags=(),
      what='the packed pictures, as they are and with bytes changed: the unpacked buffer, byte for byte',
      ignore=_DG, heavy=True),
]


# ---- the memory-to-memory blitter: _blit_mem_to_mem_far (GFXBLTMM, 0AB9:0A73) ----------
# DX:AX = the request block (BLTREQ.INC) in the scratch segment; the source image at SCRATCH:1000h
# and the destination at SCRATCH:8000h, four planes each, random bytes; _video_mode = 1 (EGA) on
# both sides (the DOS side as memory at DGROUP:541Dh, the port through the call kind "farmode1" of
# fuzzhost-bumpy.c). Ops 0 (copy), 3 (or), 4 (and), 5 (xor) and 6 (masked), with and without flag
# 100h (the source skip word after the record). The blitter patches its own and/or/xor, so its
# code segment is not compared, nor DGROUP (the _blt_* variables).
GFX = 0x0AB9
# The segment's code block only (fuzzhost-bumpy.c's CODE_GFX region, up to UNPACK at 0C28h);
# it was 64 KB, which took in UNPACK, SPRITES and DGROUP from offset 27E0h, so the targets that ignore
# it did not compare most of DGROUP
_GFXSEG = [((GFX + LOAD) * 16, (0x0C28 + LOAD) * 16)]
REGIONS += _GFXSEG
VIDEO_MODE = 0x541D


def g_blit_mm(rng, k):
    r = base_regs(rng)
    op = rng.choice((0, 0, 3, 4, 5, 6))
    skip = rng.randrange(0, 3) if rng.random() < 0.25 else None
    sw, sh = 16 * rng.randrange(1, 5), rng.randrange(1, 17)
    dw, dh = 16 * rng.randrange(1, 5), rng.randrange(1, 17)
    w = 16 * rng.randrange(1, min(sw, dw) // 16 + 1)
    h = rng.randrange(1, min(sh, dh) + 1)
    sx = 16 * rng.randrange(0, (sw - w) // 16 + 1); sy = rng.randrange(0, sh - h + 1)
    dx = 16 * rng.randrange(0, (dw - w) // 16 + 1); dy = rng.randrange(0, dh - h + 1)
    if skip is not None: sy = 0; skip = min(skip, sh - h)
    req = struct.pack('<HHHHHHHHHHHHHHHHH4BH', 0, 0x1000, SCRATCH, sx, sy, sw, sh,
                      0, 0x8000, SCRATCH, dx, dy, dw, dh, op | (0x100 if skip is not None else 0), w, h,
                      *(rng.getrandbits(8) for _ in range(4)), skip or 0)
    r['edx'] = SCRATCH; r['eax'] = 0x0100
    return r, [(SCRATCH * 16 + 0x0100, req),
               (SCRATCH * 16 + 0x1000, bytes(rng.getrandbits(8) for _ in range(0x1000))),
               (SCRATCH * 16 + 0x8000, bytes(rng.getrandbits(8) for _ in range(0x1000))),
               (DGROUP * 16 + VIDEO_MODE, b'\x01\x00')]


TARGETS += [
    T('blit_mem_to_mem', GFX, 0x07F0 + 0x283, 'far', g_blit_mm, port='farmode1',
      regs=('esp', 'ds', 'es', 'esi', 'edi', 'ebp'), flags=(),
      what='the memory-to-memory blit, ops 0, 3, 4, 5, 6: the destination image, byte for byte',
      ignore=_DG + _GFXSEG),
]


# ---- TIMER (M5): the tick channels, counters and timeout slots the C and the sound code set --
# Near routines of _TEXT. tick_chan_start: BX = channel, AX = rate, DX:CX = handler, in registers;
# the others take C arguments on the stack. Their tables (_tick_channels, _tick_counters,
# _timeout_slots) are the assembly's own DGROUP bytes, which fuzzhost-bumpy.c gives the port as a
# region: compared byte for byte.
def _near_args(rng, *words):
    r = base_regs(rng)
    r['ds'] = DGROUP
    sp = 0xFE00
    r['esp'] = sp
    return r, [(STACK * 16 + sp, struct.pack('<%dH' % len(words), *words))]


def _pick(rng, lo, hi):
    return rng.choice((lo - 1, lo, hi - 1, hi, rng.randrange(lo, hi), rng.randrange(0, 0x10000)))


def g_chan_start(rng, k):
    r = base_regs(rng); r['ds'] = DGROUP
    r['ebx'] = _pick(rng, 0, 4) & 0xFFFF; r['eax'] = _pick(rng, 0, 500) & 0xFFFF
    r['ecx'] = rng.getrandbits(16); r['edx'] = rng.getrandbits(16)
    return r, []


def g_chan_stop(rng, k):
    r = base_regs(rng); r['ds'] = DGROUP
    r['ebx'] = _pick(rng, 0, 4) & 0xFFFF
    return r, []


def g_counter_set(rng, k): return _near_args(rng, _pick(rng, 0, 14) & 0xFFFF, rng.getrandbits(16))
def g_counter_get(rng, k): return _near_args(rng, _pick(rng, 0, 14) & 0xFFFF)
def g_timeout_set(rng, k): return _near_args(rng, _pick(rng, 0, 4) & 0xFFFF, rng.getrandbits(16), rng.getrandbits(16), rng.getrandbits(16))
def g_timeout_cancel(rng, k): return _near_args(rng, _pick(rng, 0, 4) & 0xFFFF)


# SPRITES keeps its blit variables in its code segment (CODE_SPRITES; a region of the fuzz host,
# reset before each case and compared, with the jumps its blitters patch)
_SPRSEG = [((0x0CEC + LOAD) * 16, (0x103B + LOAD) * 16)]       # up to DGROUP
REGIONS += _SPRSEG
REGIONS += [(0xB800 * 16, 0xB800 * 16 + 0x8000)]     # B800h, the CGA and Tandy rect_show's screen
_TREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
TARGETS += [
    T('tick_chan_start', 0x0000, 0x7DF9, 'near', g_chan_start, regs=_TREGS, flags=(), what='a tick channel set (BX, AX, DX:CX): the table and AX'),
    T('tick_chan_stop', 0x0000, 0x7E1F, 'near', g_chan_stop, regs=_TREGS, flags=(), what='a tick channel cleared'),
    T('tick_counter_set', 0x0000, 0x7EB5, 'near', g_counter_set, regs=_TREGS, flags=(), what='a tick counter stored'),
    T('tick_counter_get', 0x0000, 0x7EDE, 'near', g_counter_get, regs=_TREGS, flags=(), what='a tick counter read'),
    T('timeout_set', 0x0000, 0x7F2B, 'near', g_timeout_set, regs=_TREGS, flags=(), what='a timeout slot armed'),
    T('timeout_cancel', 0x0000, 0x7F65, 'near', g_timeout_cancel, regs=_TREGS, flags=(), what='a timeout slot disarmed'),
]

# ---- SPEAKER (M5): the effects' entries, C arguments on the stack. They keep their state in
# cs: words (_TEXT's code block, a fuzzhost region: compared) and start tick channel 2 through
# _tick_chan_start (TIMER, compared in DGROUP). Their port writes (61h, 42h, 43h) are compared
# too, write for write (ports=True: fuzzasm logs the DOS side's OUTs, fuzzhost the port's; every IN
# reads 0 on both sides).
REGIONS += [(LOAD * 16, LOAD * 16 + 0x10000)]
_SREGS = _TREGS     # Every IN reads 0 on both sides now (fuzzhost's asm_in_hook)


def g_tone(rng, k):
    return _near_args(rng, _pick(rng, 0, 8) & 0xFFFF, *(rng.getrandbits(16) for _ in range(7)))


def g_noise(rng, k):
    return _near_args(rng, _pick(rng, 0, 8) & 0xFFFF, *(rng.getrandbits(16) for _ in range(5)))


def g_silence(rng, k):
    return _near_args(rng)


TARGETS += [
    T('snd_tone_sweep', 0x0000, 0x9488, 'near', g_tone, regs=_TREGS, flags=(), ports=True,
      what='a tone sweep started: the tick channel it sets and AX'),
    T('snd_noise_sweep', 0x0000, 0x9502, 'near', g_noise, regs=_TREGS, flags=(), ports=True,
      what='a noise sweep started: the tick channel it sets and AX'),
    T('snd_silence', 0x0000, 0x946E, 'near', g_silence, regs=_SREGS, flags=(), ports=True,
      what='the speaker silenced: the priority and the channel'),
]


# SPEAKER as readable C (sys/speaker.c). _snd_noise, and the three tick handlers the starters
# install on tick channel 2 (far, no arguments): their state is the cs: words at 9788h..97A2h, set here
# with small counts so that every branch (a step due, a sweep ended, the effect over) is reached.
_SPK_STATE = LOAD * 16 + 0x9788


def g_snd_noise(rng, k):
    return _near_args(rng, _pick(rng, 0, 8) & 0xFFFF, rng.getrandbits(16), rng.getrandbits(16))


def g_spk_isr(rng, k):
    r, mem = _near_args(rng)
    w = [rng.choice((0, 1, 2, rng.randrange(0, 8), rng.getrandbits(16))) for _ in range(9)]
    st = struct.pack('<9H', *w) + bytes([rng.choice((0, 1, rng.getrandbits(8)))]) + rng.randbytes(4)
    st += struct.pack('<HH', rng.getrandbits(16), rng.getrandbits(16))
    return r, mem + [(_SPK_STATE, st)]


TARGETS += [
    T('snd_noise', 0x0000, 0x956D, 'near', g_snd_noise, regs=_TREGS, flags=(), ports=True,
      what='noise started: the channel, the state and its port writes'),
    T('snd_noise_isr', 0x0000, 0x95B5, 'far', g_spk_isr, regs=_SREGS, flags=(), ports=True,
      what='one noise tick: the state and the port writes'),
    T('snd_sweep_isr', 0x0000, 0x9631, 'far', g_spk_isr, regs=_SREGS, flags=(), ports=True,
      what='one tone-sweep tick: the state and the port writes'),
    T('snd_nsweep_isr', 0x0000, 0x96C4, 'far', g_spk_isr, regs=_SREGS, flags=(), ports=True,
      what='one noise-sweep tick: the state and the port writes'),
]

# SPEAKER's five helpers, each on its own (an earlier pass covered them only through the starters).
# Their state: _snd_disabled (DGROUP 683Eh: 0 sound on, else off; compared) and the cs: priority
# (946Ch: lower wins, 0FFh idle); AX the priority asked (priority_claim). Flags: off_test's ZF,
# priority_claim's CF (refused).
def g_spk_helper(rng, k):
    r, mem = _near_args(rng)
    r['eax'] = (r['eax'] & 0xFFFF0000) | rng.choice((0, 1, 2, 0xFF, 0xFE, 0x100, rng.getrandbits(16)))
    mem += [(DGROUP * 16 + 0x683E, struct.pack('<H', rng.choice((0, 0, 1, rng.getrandbits(16))))),
            (LOAD * 16 + 0x946C, struct.pack('<H', rng.choice((0, 1, 2, 0xFF, rng.getrandbits(16)))))]
    return r, mem


TARGETS += [
    T('snd_io_delay', 0x0000, 0x9434, 'near', g_spk_helper, regs=_TREGS, flags=(), ports=True, what='the port delay: nothing changes'),
    T('snd_off_test', 0x0000, 0x9439, 'near', g_spk_helper, regs=_TREGS, flags=('zf',), what='AX = _snd_disabled, ZF when sound is on'),
    T('snd_spk_on', 0x0000, 0x9440, 'near', g_spk_helper, regs=_TREGS, flags=(), ports=True, what='the speaker on (or off when sound is off): port 61h'),
    T('snd_spk_off', 0x0000, 0x9451, 'near', g_spk_helper, regs=_TREGS, flags=(), ports=True, what='the speaker off: port 61h'),
    T('snd_priority_claim', 0x0000, 0x945B, 'near', g_spk_helper, regs=_TREGS, flags=('cf',), what='a priority claimed or refused (CF): the cs: priority'),
]

# MUSIC: music_silence dispatches on cs:music_dev_word (0 speaker, 4 MPU-401, 1 AdLib, else
# nothing) to the device's notes-off routine. Every OUT is compared write for write; IN answers 0 on
# both sides (the MPU-401 reads ready, the AdLib's delay reads return 0).
_MUSIC_DEV = LOAD * 16 + 0x85B3


def g_music_silence(rng, k):
    r, mem = _near_args(rng)
    dev = rng.choice((0, 1, 4, rng.randrange(0, 0x10000)))
    return r, mem + [(_MUSIC_DEV, struct.pack('<H', dev))]


TARGETS += [
    T('music_silence', 0x0000, 0x85B5, 'near', g_music_silence, regs=_SREGS, flags=(), ports=True,
      what='the current device silenced: its port writes, write for write'),
]


# MUSIC, second part: the MIDI parser, the device writers, the channel events and the song
# player. Data in the scratch segment (DS:SI); a track entry BX is song_track_tab + 4 * track (cs:81CCh).
_TRACKS = 0x81CC
_TEXT0 = LOAD * 16


def _midi_bytes(rng, n):
    """MIDI-ish bytes: data bytes (00-7F) mostly, some status bytes and FFh metas."""
    return bytes(rng.choice((rng.randrange(0, 0x80), rng.randrange(0, 0x80), rng.randrange(0x80, 0x100),
                             0xFF, 0x2F, 0x51, 0x00, 0x90, 0x80, 0xC0, 0xF0, 0xF7)) for _ in range(n))


def g_varlen(rng, k):
    r = base_regs(rng); r['ds'] = SCRATCH
    si = rng.choice((0, 0x10, rng.randrange(0, 0xFFF0), 0xFFFC)); r['esi'] = (r['esi'] & ~0xFFFF) | si
    n = rng.randrange(0, 6)    # n bytes with bit 7 set, then one without
    d = bytes(rng.randrange(0x80, 0x100) for _ in range(n)) + bytes([rng.randrange(0, 0x80)]) + bytes(rng.getrandbits(8) for _ in range(4))
    if si + len(d) > 0x10000: d = d[:0x10000 - si]
    return r, [(SCRATCH * 16 + si, d)]


def g_mpu_write(rng, k):
    r, mem = _near_args(rng)
    return r, mem


def g_msg3(rng, k):
    return _near_args(rng, rng.getrandbits(16), rng.getrandbits(16))


def g_adlib_write(rng, k):
    r, mem = _near_args(rng)
    return r, mem


def _ev(rng):
    r, mem = _near_args(rng)
    r['ds'] = SCRATCH; r['esi'] = (r['esi'] & ~0xFFFF) | 0x100
    st = rng.choice((rng.randrange(0x80, 0xF0), rng.randrange(0x80, 0xF0), 0x90 | rng.randrange(16), 0x80 | rng.randrange(16), 0xC0 | rng.randrange(16)))
    r['eax'] = (r['eax'] & ~0xFF) | st
    t = rng.randrange(16); r['ebx'] = (r['ebx'] & ~0xFFFF) | (_TRACKS + 4 * t)
    return r, mem + [(SCRATCH * 16 + 0x100, _midi_bytes(rng, 8)),
                     (_TEXT0 + _TRACKS + 0x80 + 4 * t, bytes([rng.choice((0, 0, rng.randrange(16)))]))]


def g_ev(rng, k):
    return _ev(rng)


def g_song_tick(rng, k):
    """A song of 1-4 tracks, each a far pointer into the scratch segment, a small delta time and
    MIDI-ish events; the rest of the 16 tracks ended. song_tracks_live (cs:85A1h) is the number of
    live tracks and song_plays_left (cs:8483h) is not 0, as song_parse leaves them: song_tick's
    loop counts live tracks down and skips ended ones without counting, with no bound at the table's
    end, so a count above the live tracks walks the code segment for ever (an earlier pass's hang: the
    generator left the count at the image's 0, which also sends the tick into song_parse on no
    song). Behind each track's random events the scratch segment holds end-of-track events (00 FF
    2F 00), as every MIDI track ends: a track that never ends is read on through all of memory by
    song_track_step (the second cause). The device chosen at random."""
    r = base_regs(rng); r['ds'] = DGROUP; r['esp'] = 0xFE00
    n = rng.randrange(1, 5)
    tab = bytearray(0xC0)
    for t in range(16):
        if t < n:
            tab[4 * t:4 * t + 4] = struct.pack('<HH', 0x200 * (t + 1), SCRATCH)
            tab[0x40 + 4 * t:0x44 + 4 * t] = struct.pack('<HH', rng.choice((0, 1, 2, rng.randrange(0, 40))), 0)
        else:
            tab[0x40 + 4 * t:0x44 + 4 * t] = b'\xff\xff\xff\xff'
    mem = [(_TEXT0 + _TRACKS, bytes(tab)), (SCRATCH * 16, b'\x00\xff\x2f\x00' * 0x4000)]
    for t in range(n):
        mem.append((SCRATCH * 16 + 0x200 * (t + 1), _midi_bytes(rng, 0x40)))
    mem.append((_MUSIC_DEV, struct.pack('<H', rng.choice((0, 1, 4)))))
    mem.append((_TEXT0 + 0x85A1, struct.pack('<H', n)))
    mem.append((_TEXT0 + 0x8483, struct.pack('<H', rng.randrange(1, 4))))
    return r, mem


TARGETS += [
    T('midi_read_varlen', 0x0000, 0x8891, 'near', g_varlen, regs=_SREGS, flags=('zf',),
      what='a MIDI variable-length number: DX:AX, SI past it, ZF'),
    T('mpu_write', 0x0000, 0x89E2, 'near', g_mpu_write, regs=_SREGS, flags=(), ports=True,
      what='a byte to the MPU-401: its port writes, write for write'),
    T('midi_send_msg3', 0x0000, 0x8A0D, 'near', g_msg3, regs=_SREGS, flags=(), ports=True,
      what='a three-byte MIDI message to the MPU-401'),
    T('adlib_write', 0x0000, 0x9007, 'near', g_adlib_write, regs=_SREGS, ports=True,
      what='an OPL2 register write: the shadow copy and the port writes; all registers and flags kept'),
    T('adlib_ev_channel', 0x0000, 0x8E58, 'near', g_ev, regs=_SREGS, flags=(), ports=True,
      what='a channel event on the AdLib (program, note on, note off, skipped)'),
    T('spk_ev_channel', 0x0000, 0x91DF, 'near', g_ev, regs=_SREGS, flags=(), ports=True,
      what='a channel event on the speaker (the note table)'),
    T('mpu_ev_channel', 0x0000, 0x8B0D, 'near', g_ev, regs=_SREGS, flags=(), ports=True,
      what='a channel event on the MPU-401 (sent as it is)'),
    T('song_tick', 0x0000, 0x864C, 'far', g_song_tick, regs=_SREGS, flags=(), ports=True,
      what='one tick of the song player on a random song: the tracks, the events played, the port writes'),
]


# ---- GFXRECT (M7: hand-written C, src/port/sys/gfxrect.c): _rect_fill_far (0AB9:0179) ------
# DX:AX = the request block (BLTREQ.INC) in the scratch segment. The fill always draws into a screen
# page (_blt_dst_kind 1), whose far pointer comes from _screen_pages (DGROUP:5415h, DGROUP's own bytes,
# not a C object): pages 0 and 1 are pointed at SCRATCH:2000h and SCRATCH:6000h, random bytes, so both
# sides fill plain memory (the four planes' writes land on the same bytes, in order). _video_mode = 1
# (farmode1). Ops 0-6 and a few out of the table; small and edge rectangles (a width under 2 bytes
# runs the loops' 65536 words). The op entries patch the code segment: not compared, nor DGROUP.
_SCREEN_PAGES = 0x5415


def g_rect_fill(rng, k):
    r = base_regs(rng)
    op = rng.choice((0, 1, 2, 3, 4, 5, 6, k % 7))
    w = rng.choice((1, 1, 2, rng.randrange(1, 21), rng.randrange(1, 21), 0))
    h = rng.choice((1, rng.randrange(1, 9), rng.randrange(1, 26), 0))
    x = rng.randrange(0, 21 - min(w, 20)); y = rng.randrange(0, 26 - min(h, 25))
    page = rng.randrange(0, 2)
    req = struct.pack('<HHHHHHHHHHHHHHHHH4BH', 0, 0, 0, 0, 0, 0, 0,
                      page, 0, 0, x, y, 0, 0, op, w, h,
                      *(rng.getrandbits(8) for _ in range(4)), 0)
    r['edx'] = SCRATCH; r['eax'] = 0x0100
    return r, [(SCRATCH * 16 + 0x0100, req),
               (SCRATCH * 16 + 0x2000, bytes(rng.getrandbits(8) for _ in range(0x8000))),
               (DGROUP * 16 + _SCREEN_PAGES, struct.pack('<HHHH', 0x2000, SCRATCH, 0x6000, SCRATCH)),
               (DGROUP * 16 + VIDEO_MODE, b'\x01\x00')]


TARGETS += [
    T('rect_fill_far', GFX, 0x0179, 'far', g_rect_fill, port='farmode1',
      regs=('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp'), flags=(), ports=True,
      what='a rectangle fill into a screen page, ops 0-6: the page bytes, the registers and the map mask writes',
      ignore=_DG + _GFXSEG),
]

# ---- VSYNC (M7: hand-written C, src/port/sys/vsync.c): _vsync_wait_far (1036:0000) ---------
# DS = DGROUP. The far entry calls _vsync_wait_jt[_video_mode] (DGROUP:6976h, DGROUP's own bytes). The
# port's _video_mode is a C object (farmode1 sets it to 1); the colour wait it names would loop for ever
# with every IN reading 0, so the case points the table's entry 1 at the Tandy or MCGA return (the
# same bytes on both sides). Compared: the registers kept and changed, the stack, DGROUP. The retrace
# loops themselves (in reading 3DAh/3BAh) are proved by the sessions only.
VSYNC = 0x1036
_VSYNC_JT = 0x6976


def g_vsync_far(rng, k):
    r = base_regs(rng)
    r['ds'] = DGROUP
    r['es'] = rng.choice((SCRATCH, DGROUP, rng.getrandbits(16)))
    tgt = (0x0023, 0x0024)[k & 1]
    return r, [(DGROUP * 16 + _VSYNC_JT + 2, struct.pack('<H', tgt)),
               (DGROUP * 16 + VIDEO_MODE, b'\x01\x00')]


_VREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
TARGETS += [
    T('vsync_wait_far', VSYNC, 0x0000, 'far', g_vsync_far, port='farmode1', regs=_VREGS, flags=(), ports=True,
      what='the far frame wait through the table (Tandy, MCGA entries): registers kept, BX, the stack'),
    T('vsync_none_tandy', VSYNC, 0x0023, 'near', lambda rng, k: (base_regs(rng), []), regs=_VREGS,
      what='Tandy: nothing to wait for, a near return'),
    T('vsync_none_mcga', VSYNC, 0x0024, 'near', lambda rng, k: (base_regs(rng), []), regs=_VREGS,
      what='MCGA: nothing to wait for, a near return'),
]

# ---- GFXSTUBS (M7: hand-written C, src/port/sys/gfxstubs.c): near stubs in CODE_TEXT ----
# The C's arguments on the stack (random words at SS:SP+2.., after the return address), DS = DGROUP.
# The stub loads them into registers and calls the far routine; compared: the registers, the stack
# bytes (BP pushed and the far return address CS:7B85h/7B92h left below SP), DGROUP not.
def g_gfxstub(rng, k):
    r = base_regs(rng)
    r['ds'] = DGROUP
    return r, [(STACK * 16 + (r['esp'] & 0xFFFF), bytes(rng.getrandbits(8) for _ in range(16)))]


TARGETS += [
    T('gfxstubs_gfx_nop', 0x0000, 0x7B76, 'near', g_gfxstub, regs=_VREGS, flags=(),
      what='_gfx_nop: DX:AX from the stack, a far call to the driver\'s no-op, the stack bytes', ignore=_DG, stack=True),
    T('gfxstubs_rect_queue_clear', 0x0000, 0x7B86, 'near', g_gfxstub, regs=_VREGS, flags=(),
      what='_rect_queue_clear: BX from the stack, _rect_queue_clear_far', ignore=_DG, stack=True),
]

# ---- BLITSTUB (M7: hand-written C, src/port/sys/blitstub.c): the near stubs at 0000:93B8h.. --
# Each stub calls a SPRITES far entry (translated) with the original's return address; compared: the
# registers, the stack (the stub's frame and far return address) and DGROUP. Only the entries that do
# not dispatch by _video_mode (a C object in the port) are fuzzed here; the rest by the sessions.
_BREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
TARGETS += [
    T('blitstub_flip_table_init', 0x0000, 0x9424, 'near', lambda rng, k: _near_args(rng), regs=_BREGS, flags=(),
      what='flip_table_init(): the far call and its table', stack=True),
    T('blitstub_draw_page_set', 0x0000, 0x9410, 'near', lambda rng, k: _near_args(rng, _pick(rng, 0, 3) & 0xFFFF),
      regs=_BREGS, flags=(), what='draw_page_set(n): the frame at [bp+4] and the page chosen', stack=True),
]

# ---- FARSTUBS (M7: hand-written C, src/port/sys/farstubs.c): the near stubs at 0000:97A4h.. --
# The C's arguments on the stack after the return address (random words), DS = DGROUP. Each stub loads
# them into registers (AL, AX/BX/CX/DX) and calls GFXTEXT's far routine (translated) with the original's
# return address; compared: the registers, the stack bytes (BP pushed, CS:97xxh left below SP), DGROUP.
_FREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
TARGETS += [
    T('farstubs_text_x_get', 0x0000, 0x97E5, 'near', g_gfxstub, regs=_FREGS, flags=(),
      what='_text_x_get: no frame, a far call, AX back', stack=True),
    T('farstubs_text_colors_set', 0x0000, 0x97C5, 'near', g_gfxstub, regs=_FREGS, flags=(),
      what='_text_colors_set(fg, bg): AX, DX from [bp+4], [bp+6]', stack=True),
    T('farstubs_text_goto', 0x0000, 0x9837, 'near', g_gfxstub, regs=_FREGS, flags=(),
      what='_text_goto(x, y): AX, DX from [bp+4], [bp+6]', stack=True),
    T('farstubs_text_window_set', 0x0000, 0x9821, 'near', g_gfxstub, regs=_FREGS, flags=(),
      what='_text_window_set(l, t, r, b): AX, BX, CX, DX from [bp+4..0Ah]', stack=True),
    T('farstubs_text_line_h_set', 0x0000, 0x9847, 'near', g_gfxstub, regs=_FREGS, flags=(),
      what='_text_line_h_set(h): AL from [bp+4], AH kept', stack=True),
    T('farstubs_text_page_set', 0x0000, 0x9814, 'near', g_gfxstub, regs=_FREGS, flags=(),
      what='_text_page_set(n): BX from [bp+4]', stack=True),
]

# VSYNC's retrace waits. fuzzasm's DOS side and fuzzhost answer 3DAh/3BAh with a retrace
# pattern (three reads out, three in) and log every IN with the port writes (ports=True), so the two
# loops (wait while in retrace, then until in retrace) end and their reads are compared read for read.
TARGETS += [
    T('vsync_wait_crt', VSYNC, 0x0015, 'near', lambda rng, k: (base_regs(rng), []), regs=_VREGS, flags=(), ports=True, stack=True,
      what='the colour retrace wait (3DAh): its reads, read for read, and the registers'),
    T('vsync_wait_mono', VSYNC, 0x0025, 'near', lambda rng, k: (base_regs(rng), []), regs=_VREGS, flags=(), ports=True, stack=True,
      what='the mono retrace wait (3BAh): its reads, read for read, and the registers'),
]


# Stubs that had no target (BLITSTUB, GFXSTUBS, FARSTUBS), on random stack arguments (g_gfxstub),
# DS = DGROUP; compared: registers, memory, the stack below SP (the return addresses pushed: a wrong one
# differs) and the port I/O, read for read. Left without a target, as random arguments make the routine
# they call crash the fuzz host, wait forever or differ on garbage (they need set-up generators):
# _blit_page_to_mem, _blit_page_to_page, _sprite_bank_fixup, _blit_desc_draw, _rect_show, _sprite_list_draw,
# _sprite_list_prep, _sprite_draw, _rect_fill, _unpack_chunks, _gfx_mode_set, _page_flip, _rect_queue_add,
# _key_test_retf, _kbd_flush_retf, _key_test_far, _kbd_flush_far, _font_set, _text_print, _text_str_w;
# _sound_menu and _video_menu make BIOS calls, which stop fuzzasm's DOS side.
# _blit_desc_draw, _rect_show, _sprite_list_draw, _sprite_list_prep, _rect_queue_add, _key_test_retf,
# _kbd_flush_retf, _key_test_far, _kbd_flush_far and _text_str_w have targets, on their callees' generators
# (tools/fuzz/parts/stubs.py).
TARGETS += [
    T('blitstub_clip_rect_set', 0x0000, 0x9406, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_clip_rect_set: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('gfxstubs_palette_store', 0x0000, 0x7B93, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_palette_store: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('gfxstubs_palette_table_set', 0x0000, 0x7BAD, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_palette_table_set: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('gfxstubs_screen_pages_init', 0x0000, 0x7BBD, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_screen_pages_init: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('gfxstubs_palette_apply', 0x0000, 0x7BCA, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_palette_apply: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('farstubs_text_char_w', 0x0000, 0x97B2, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_text_char_w: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('farstubs_text_widest_char', 0x0000, 0x97BF, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_text_widest_char: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('farstubs_text_y_get', 0x0000, 0x97EB, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_text_y_get: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('farstubs_text_reset', 0x0000, 0x97F1, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_text_reset: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('farstubs_text_putc', 0x0000, 0x97F7, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_text_putc: the stub (arguments from the stack, the far call and its return address) and what it calls'),
    T('farstubs_vsync_wait', 0x0000, 0x9864, 'near', g_gfxstub, regs=_VREGS, flags=(), ports=True, stack=True,
      what='_vsync_wait: the stub (arguments from the stack, the far call and its return address) and what it calls'),
]

# ---- JOYKEY (M7: hand-written C, src/port/sys/joykey.c): CODE_TEXT 7532h-7B49h ----------
# The key-down table (DGROUP:4D44h, through keytab_ptr), the logical joystick table (4CF2h), the
# sticks' modes (4DCAh, 4DCBh), limits and buttons, random. Every IN reads 0 on both sides, so a
# stick in mode 1 would wait for the PIT forever: the modes are never 1 here (0 probes: the stick is
# marked present and the read fails; any other mode fails); a stick in mode 0 is read at most once
# per case (the probe leaves it in mode 1). _joy_init and _joy_calibrate set mode 1 and read: not
# fuzzed (the sessions run them, every IN 201h reading FFh in the port). The DOS calls (_dos_getch,
# kbhit_dos, _key_wait_down) neither (_key_wait_down has a target, parts/stubs.py). Compared: the registers, the flags, DGROUP, _TEXT (kb_hook),
# the stack below SP, the port reads and writes.
from fuzzasm import setw
_JK_KEYTAB, _JK_DEFS, _JK_MODES, _JK_LIM = 0x4D44, 0x4CF2, 0x4DCA, 0x4D34
def _pushf_form(gen):
    """The generator with the flags word a pushf gives in the port: bits 1 and 12-14 and IF
    set, as the runtime's asm_flags() has them, the status flags (PF and AF too) random; the targets
    whose routines push the flags compare those words with DOS's"""
    def g(rng, k):
        r, mem = gen(rng, k)
        r['flags'] = 0x7202 | rng.choice((0, 1)) | rng.choice((0, 4)) | rng.choice((0, 0x10)) | rng.choice((0, 0x40)) \
            | rng.choice((0, 0x80)) | rng.choice((0, 0x800))
        return r, mem
    return g


_JREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')


def _jk_state(rng, modes=None):
    """The key table (mostly up, some down, some odd bytes), the modes, buttons and limits."""
    keys = bytes(rng.choice((0, 0, 0, 1, rng.getrandbits(8))) for _ in range(128))
    modes = modes or [rng.choice((0, 2, 0x80, 0xFF, rng.randrange(2, 0x100))) for _ in range(2)]
    lim = bytes(rng.getrandbits(8) for _ in range(10))
    return [(DGROUP * 16 + _JK_KEYTAB, keys), (DGROUP * 16 + _JK_MODES, bytes(modes)),
            (DGROUP * 16 + _JK_LIM, lim)], modes


def g_key_test(rng, k):
    r = base_regs(rng)
    mem, _ = _jk_state(rng)
    return r, mem


def g_key_down(rng, k):
    r, mem = _near_args(rng, rng.getrandbits(16))
    return r, mem + _jk_state(rng)[0]


def g_stdin(rng, k, least=0):
    """DOS's standard input for kbhit_dos and _dos_getch: none (kbhit_dos's case only), one
    character or a few, any byte (0 too: an extended key's first byte)"""
    r = base_regs(rng)
    n = rng.choice((least, 1, 1, 2, rng.randrange(max(least, 1), 9)))
    r['stdin'] = bytes(rng.choice((0, rng.getrandbits(8), rng.randrange(0x20, 0x7F))) for _ in range(n))
    return r, []


def g_def_set(rng, k):
    r = base_regs(rng)
    setw(r, 'ax', rng.randrange(16))   # AH 0, as _joy_define gives it (a high AH writes anywhere in DGROUP)
    setw(r, 'si', rng.getrandbits(16)); r['es'] = rng.getrandbits(16)
    return r, []


def g_define(rng, k):
    return _near_args(rng, rng.randrange(16) | rng.getrandbits(8) << 8, rng.getrandbits(16), rng.getrandbits(16))


def g_status(rng, k):
    r, mem = _near_args(rng, rng.getrandbits(16))
    m = [rng.choice((0, 1, 0x7F, 0x80, 0xFF, rng.getrandbits(8))) for _ in range(2)]
    return r, mem + [(DGROUP * 16 + _JK_MODES, bytes(m))]


def g_port_read(rng, k):
    r = base_regs(rng)
    return r, _jk_state(rng)[0]


def g_read_pos(rng, k):
    r, mem = _near_args(rng, rng.getrandbits(16))
    return r, mem + _jk_state(rng)[0]


def _jk_def(rng, modes):
    """A logical joystick: stick bytes (a stick in mode 0 once at most), then FFh, or FDh/FEh and
    key groups (a result byte and scan codes, FDh between groups) closed by FEh."""
    d, read = bytearray(), set()
    for _ in range(rng.randrange(0, 4)):
        b = rng.randrange(0, 0xFD)
        if modes[b & 1] == 0 and (b & 1) in read: continue
        read.add(b & 1); d.append(b)
    if rng.random() < 0.25: return d + b'\xff'
    d.append(rng.choice((0xFD, 0xFE)))
    for g in range(rng.randrange(0, 4)):
        if g: d.append(0xFD)
        d.append(rng.choice((1, 2, 4, 8, 0x10, 0x20, rng.randrange(0, 0xFD))))
        for _ in range(rng.randrange(0, 6)): d.append(rng.randrange(0, 0xFD))
    return d + b'\xfe'


def g_joy_test(rng, k):
    n = rng.randrange(16)
    r, mem = _near_args(rng, n | rng.getrandbits(8) << 8)
    st, modes = _jk_state(rng)
    off = rng.randrange(0x100, 0xF000)
    defs = bytearray(rng.getrandbits(8) for _ in range(64))
    defs[n * 4:n * 4 + 4] = struct.pack('<HH', off, SCRATCH)
    return r, mem + st + [(DGROUP * 16 + _JK_DEFS, bytes(defs)), (SCRATCH * 16 + off, bytes(_jk_def(rng, modes)))]


def g_stick_bits(rng, k):
    r = base_regs(rng)
    return r, _jk_state(rng)[0]


def g_hook_set(rng, k):
    return _near_args(rng, rng.getrandbits(16), rng.getrandbits(16))


# _joy_port_read's pushf compared too (the ignore of an earlier pass gone): the port's runtime keeps PF
# and AF (Exhume), and the cases start with the flags word in the form a pushf
# gives in the port (_pushf_form), so the two words agree


TARGETS += [
    T('joykey_key_test', 0x0000, 0x7ABB, 'near', g_key_test, regs=_JREGS, stack=True,
      what='_key_test: AX = keytab[AL & 7Fh], and ax,ax'),
    T('joykey_key_down', 0x0000, 0x7AB4, 'near', g_key_down, regs=_JREGS, stack=True,
      what='_key_down(scan): the frame, then _key_test'),
    T('joykey_kbhit_dos', 0x0000, 0x7AE4, 'near', g_stdin, regs=_JREGS, stack=True,
      what='kbhit_dos (dead in the game): AX = the character DOS has waiting (int 21h 0Bh, then 08h), else 0; flags of and ax,ax'),
    T('joykey_dos_getch', 0x0000, 0x7AF8, 'near', lambda rng, k: g_stdin(rng, k, 1), regs=_JREGS, stack=True,
      what='_dos_getch: AL = the next character of standard input (int 21h 08h), the rest kept'),
    T('joykey_kbd_flush', 0x0000, 0x7B01, 'near', lambda rng, k: (base_regs(rng), []), regs=_JREGS, stack=True,
      what='_kbd_flush: the registers kept (the BIOS data area is in neither side\'s compared memory)'),
    T('joykey_joy_def_set', 0x0000, 0x757B, 'near', g_def_set, regs=_JREGS, stack=True,
      what='_joy_def_set: joy_defs[AL] = ES:SI (AL below 16), flags of add bx,ax'),
    T('joykey_joy_define', 0x0000, 0x7563, 'near', g_define, regs=_JREGS, stack=True,
      what='_joy_define(n, far def): the frame and the call to _joy_def_set'),
    T('joykey_joy_status', 0x0000, 0x7717, 'near', g_status, regs=_JREGS, stack=True,
      what='_joy_status(n): the mode byte of stick n & 1'),
    T('joykey_joy_port_read', 0x0000, 0x7861, 'near', _pushf_form(g_port_read), regs=_JREGS, stack=True, ports=True,
      what='_joy_port_read: the probe (mode 0) and the failures (other modes), flags kept'),
    T('joykey_joy_read_pos', 0x0000, 0x785A, 'near', _pushf_form(g_read_pos), regs=_JREGS, stack=True, ports=True,
      what='_joy_read_pos(n): the frame, then _joy_port_read'),
    T('joykey_joy_stick_bits', 0x0000, 0x773C, 'near', _pushf_form(g_stick_bits), regs=_JREGS, stack=True, ports=True,
      what='_joy_stick_bits: a failed read, CH = 0'),
    T('joykey_joy_test', 0x0000, 0x75A2, 'near', _pushf_form(g_joy_test), regs=_JREGS, stack=True, ports=True,
      what='_joy_test(n): a random definition: sticks probed, key groups against the random key table'),
    T('joykey_kb_hook_set', 0x0000, 0x7B1A, 'near', g_hook_set, regs=_JREGS, stack=True,
      what='_kb_hook_set(far hook): kb_hook in _TEXT'),
    T('joykey_set_hook_regs', 0x0000, 0x7B36, 'near', lambda rng, k: (base_regs(rng), []), regs=_JREGS, stack=True,
      what='set_hook_regs: kb_hook = DX:AX'),
]

# ---- GFXMODE (M7: hand-written C, src/port/sys/gfxmode.c): the near helpers and the far entries ----
# The near helpers in registers, as the fill and blit modules call them: _blt_setup (ES:DI = a request
# of random words, CX = the x scale, the kinds in DGROUP), _blt_set_ptrs (the _blt_* variables and
# pages 0 and 1 of _screen_pages random, the request's far pointers random: both normalised by
# HUGEPTR), _palette_entry_ofs, _fill_plane_pattern, _vga_regs_load and _palette_apply_vga (their
# OUTs), _page_flip_crtc (the CRTC read answers 0) and _palette_store_ega (the palette table pointed
# at the scratch segment). The far entries that read _video_mode run as farmode1 (EGA): the page
# flip, the page set-up, the queue add and _palette_store_far; the queue clear and the table set
# need no mode. Not fuzzed: the int 10h/21h ones (_gfx_mode_set_far, _palette_apply_far's EGA path,
# _video_menu_far: the sessions and tests/textmenu.sh) and _palette_store_vga (reads _video_mode
# near; a target, parts/stubs.py). Compared: the registers, the flags, the stack below SP, DGROUP's own bytes, the scratch.
from fuzzasm import setw
_GM = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
_BLT_VARS = 0x541F          # _blt_src_kind .. _blt_h: 22 bytes
_PAL_TABLE = 0x5311
_RQ_CNT = 0x5310


def _rw(rng):
    return rng.choice((0, 1, 2, rng.randrange(0, 64), rng.getrandbits(16), 0xFFFF))


def g_blt_setup(rng, k):
    r = base_regs(rng)
    r['ds'] = DGROUP; r['es'] = SCRATCH
    r['edi'] = (r['edi'] & ~0xFFFF) | 0x0100
    setw(r, 'cx', rng.choice((1, 2, 4, 8, 0, rng.getrandbits(16))))
    req = bytearray(rng.getrandbits(8) for _ in range(0x28))
    for off in (6, 8, 0x0A, 0x0C, 0x14, 0x16, 0x18, 0x1A, 0x1E, 0x20, 0x26):
        req[off:off + 2] = struct.pack('<H', _rw(rng))
    req[0x1C:0x1E] = struct.pack('<H', rng.choice((0, 0x100, 0x200, 0x400, 0x700)) | rng.randrange(0, 7)
                                 if rng.random() < 0.8 else rng.getrandbits(16))
    kinds = bytes((rng.randrange(0, 3), rng.randrange(0, 3)))
    return r, [(SCRATCH * 16 + 0x0100, bytes(req)), (DGROUP * 16 + _BLT_VARS, kinds)]


def g_blt_set_ptrs(rng, k, kinds=None):
    r = base_regs(rng)
    r['ds'] = DGROUP; r['es'] = SCRATCH
    r['edi'] = (r['edi'] & ~0xFFFF) | 0x0100
    req = bytearray(rng.getrandbits(8) for _ in range(0x28))
    req[0:2] = struct.pack('<H', rng.randrange(0, 2)); req[0x0E:0x10] = struct.pack('<H', rng.randrange(0, 2))
    pages = bytes(rng.getrandbits(8) for _ in range(8))
    v = bytearray(rng.getrandbits(8) for _ in range(0x16))
    v[0], v[1] = kinds or (rng.randrange(0, 3), rng.randrange(0, 3))
    return r, [(SCRATCH * 16 + 0x0100, bytes(req)), (DGROUP * 16 + _SCREEN_PAGES, pages),
               (DGROUP * 16 + _BLT_VARS, bytes(v))]


def g_regs_word(name, gen):
    def g(rng, k):
        r = base_regs(rng)
        setw(r, name, gen(rng))
        return r, [(SCRATCH * 16, bytes(rng.getrandbits(8) for _ in range(0x100)))]
    return g


def g_fill_pattern(rng, k):
    r = base_regs(rng)
    setw(r, 'si', rng.choice((0, 0x40, rng.randrange(0, 0xFF00))))
    setw(r, 'bh', rng.choice((1, 2, 4, 8, rng.getrandbits(8))))
    return r, [(SCRATCH * 16, bytes(rng.getrandbits(8) for _ in range(0x10000)))]


def g_pal_near(rng, k):
    """DS = DGROUP, _palette_table = SCRATCH:0000 (or a random offset), BX = record 0-7, DX:AX = a
    source record in the scratch segment"""
    r = base_regs(rng)
    r['ds'] = DGROUP
    setw(r, 'bx', rng.choice((0, 1, 2, 3, rng.randrange(0, 8), rng.randrange(0, 600))))
    setw(r, 'dx', SCRATCH); setw(r, 'ax', rng.randrange(0, 0x8000))
    tbl = rng.choice((0, rng.randrange(0, 0x100)))
    return r, [(DGROUP * 16 + _PAL_TABLE, struct.pack('<HH', tbl, SCRATCH)),
               (SCRATCH * 16, bytes(rng.getrandbits(8) for _ in range(0x10000)))]


def g_page_flip_crtc(rng, k):
    r = base_regs(rng)
    setw(r, 'bx', rng.choice((0, 1, 2, rng.getrandbits(16))))
    setw(r, 'si', rng.randrange(0, 0x8000))
    return r, [(SCRATCH * 16, bytes(rng.getrandbits(8) for _ in range(0x10000)))]


def g_gm_far(rng, k):
    """the far entries: BX = page (0, 1, 2 or a random positive word: a negative page passes the
    signed test and writes below the queue, into DGROUP's C objects, which the window keeps apart), CL = pages, DX:AX = SCRATCH:0100 holding
    five words (page, x, y, w, h); the queue count and the pages random"""
    r = base_regs(rng)
    r['ds'] = DGROUP
    setw(r, 'bx', rng.choice((0, 1, 1, 2, rng.randrange(2, 0x8000))))
    setw(r, 'cl', rng.choice((0, 1, 2, 3, 0x80, rng.getrandbits(8))))
    setw(r, 'dx', SCRATCH); setw(r, 'ax', 0x0100)
    rec = struct.pack('<5H', rng.choice((0, 1, 1, 2, rng.randrange(2, 0x8000))), *(_rw(rng) for _ in range(4)))
    return r, [(SCRATCH * 16 + 0x0100, rec), (SCRATCH * 16 + 0x0200, bytes(rng.getrandbits(8) for _ in range(0x200))),
               (DGROUP * 16 + _RQ_CNT, bytes((rng.randrange(0, 32),))),
               (DGROUP * 16 + _SCREEN_PAGES, bytes(rng.getrandbits(8) for _ in range(8))),
               (DGROUP * 16 + _PAL_TABLE, struct.pack('<HH', 0x0200, SCRATCH)),
               (DGROUP * 16 + VIDEO_MODE, b'\x01\x00')]


TARGETS += [
    T('gfxmode_blt_setup', GFX, 0x0427, 'near', g_blt_setup, regs=_GM, stack=True,
      what='_blt_setup: the _blt_* variables, the op flags cleared in the request, CX kept, the flags'),
    T('gfxmode_blt_set_ptrs_page', GFX, 0x052D, 'near', lambda rng, k: g_blt_set_ptrs(rng, k, (2, 1)), regs=_GM,
      stack=True, what='_blt_set_ptrs, a fill into a page (no HUGEPTR call): ES:DI, the flags, the stack'),
    T('gfxmode_blt_set_ptrs', GFX, 0x052D, 'near', g_blt_set_ptrs, regs=_GM, flags=(),
      what='_blt_set_ptrs (neither the stack nor the flags compared: HUGEPTR\'s C, the callee, leaves its own pushes out and its flags differ): DS:SI and ES:DI for each kind, pages and memory (normalised), AX-DX and BP kept'),
    T('gfxmode_palette_entry_ofs', GFX, 0x05B6, 'near', g_regs_word('bx', lambda rng: rng.getrandbits(16)),
      regs=_GM, stack=True, what='_palette_entry_ofs: AX = BX * 99, DX, the flags of the sub'),
    T('gfxmode_fill_plane_pattern', GFX, 0x05CF, 'near', g_fill_pattern, regs=_GM, stack=True,
      what='_fill_plane_pattern: AX the plane word, DL, the flags'),
    T('gfxmode_vga_regs_load', GFX, 0x064D, 'near', g_regs_word('si', lambda rng: rng.randrange(0, 0xF0)),
      regs=_GM, ports=True, stack=True, what='_vga_regs_load: the eight OUTs, word for word, SI, CX, DX'),
    T('gfxmode_page_flip_crtc', GFX, 0x06C1, 'near', g_page_flip_crtc, regs=_GM, ports=True, stack=True,
      what='_page_flip_crtc: the CRTC writes, the segments swapped, BX'),
    T('gfxmode_palette_apply_vga', GFX, 0x0677, 'near', g_pal_near, regs=_GM, ports=True, stack=True,
      what='_palette_apply_vga: the 50 DAC writes in order, SI, ES'),
    T('gfxmode_palette_store_ega', GFX, 0x0606, 'near', g_pal_near, regs=_GM, stack=True,
      what='_palette_store_ega: the 16 bytes copied into record BX, DS, ES, SI, DI'),
    T('gfxmode_rect_queue_clear_far', GFX, 0x01C1, 'far', g_gm_far, regs=_GM, stack=True,
      what='_rect_queue_clear_far: the count for page 1 only'),
    T('gfxmode_palette_table_set_far', GFX, 0x021B, 'far', g_gm_far, regs=_GM, stack=True,
      what='_palette_table_set_far: DX:AX stored'),
    T('gfxmode_page_flip_far', GFX, 0x0351, 'far', g_gm_far, port='farmode1', regs=_GM, ports=True, stack=True,
      what='_page_flip_far (EGA): the count taken, the CRTC toggle, the pages swapped'),
    T('gfxmode_screen_pages_init_far', GFX, 0x0232, 'far', g_gm_far, port='farmode1', regs=_GM, stack=True,
      what='_screen_pages_init_far (EGA): the count cleared, pages A000h and A200h'),
    T('gfxmode_rect_queue_add_far', GFX, 0x0384, 'far', g_gm_far, port='farmode1', regs=_GM, stack=True,
      what='_rect_queue_add_far (EGA): the entry scaled and stored, the count'),
    T('gfxmode_palette_store_far', GFX, 0x01E1, 'far', g_gm_far, port='farmode1', regs=_GM, stack=True,
      what='_palette_store_far (EGA): the table call, _palette_store_ega\'s copy'),
]

# ---- GFXTEXT (M7: hand-written C, src/port/sys/gfxtext.c): the text renderer at 0AB9:12B0h.. -------
# A random font at SCRATCH:1000h (first..last characters, baseline, height, spacing, the big-endian
# glyph table, glyphs of width 0-16 and up to 16 rows), _text_font pointed at it (DGROUP:68A2h,
# DGROUP's own bytes, as are the pen, the window, the page and the colour planes, all set at random
# here). Strings at SCRATCH:0100h. The draw targets run with _video_mode 1 (farmode1) and the two
# screen pages at SCRATCH:8000h and SCRATCH:A000h, so _blit_desc_draw_far (SPRITES, translated)
# draws into plain memory on both sides. Compared: the registers, the flags where the routine leaves
# them, the stack below SP (the internal calls' return addresses), DGROUP and the scratch bytes.
_FONT = 0x1000
_STR = 0x0100
_DG_TEXT_FONT = 0x68A2
_DG_TEXT_PLANES = 0x68A6
_DG_TEXT_WIN = 0x6936


def _font(rng):
    first = rng.choice((0x20, 0x00, rng.randrange(0, 200)))
    n = rng.choice((1, 2, rng.randrange(1, 40)))
    height = rng.choice((8, rng.randrange(1, 15)))
    hdr = bytes((first, first + n, rng.randrange(0, 12), height, rng.choice((0, 1, rng.randrange(0, 8))), 0))
    glyphs = b''
    table = b''
    base = 6 + 2 * n
    for _ in range(n):
        table += struct.pack('>H', base + len(glyphs))
        w = rng.choice((0, 8, 16, rng.randrange(0, 17), rng.randrange(1, 17)))
        rows = rng.randrange(0, height + 1)
        top = rng.randrange(0, height - rows + 1)
        glyphs += bytes((w, rows, top)) + bytes(rng.getrandbits(8) for _ in range(rows * ((w + 7) // 8 or 1)))
    return first, n, hdr + table + glyphs


def _text_state(rng):
    """the pen, the clip window, the line height, the page (0 or 1), the colour planes"""
    planes = bytes(rng.choice((0, 0xFF, 0xFF, rng.getrandbits(8))) for _ in range(8))
    win = (rng.choice((0, 0, 0, rng.randrange(0, 160))), rng.choice((0, 0, 0, rng.randrange(0, 100))),
           rng.choice((0x13F, 0x13F, 0x13F, rng.randrange(0, 330))), rng.choice((0xC7, 0xC7, 0xC7, rng.randrange(0, 210))))
    st = struct.pack('<hhhhHHHH', *win, rng.getrandbits(16), rng.randrange(0, 2),
                     rng.choice((rng.randrange(0, 300), rng.randrange(0, 300), rng.randrange(-20, 0) & 0xFFFF, 0xFC)),
                     rng.choice((rng.randrange(12, 185), rng.randrange(12, 185), rng.randrange(0, 210), rng.randrange(0, 30))))
    return [(DGROUP * 16 + _DG_TEXT_PLANES, planes), (DGROUP * 16 + _DG_TEXT_WIN, st)]


def _text_case(rng, string=False):
    r = base_regs(rng)
    first, n, font = _font(rng)
    mem = [(SCRATCH * 16 + _FONT, font),
           (DGROUP * 16 + _DG_TEXT_FONT, struct.pack('<HH', _FONT, SCRATCH)),
           (DGROUP * 16 + _SCREEN_PAGES, struct.pack('<HHHH', 0x8000, SCRATCH, 0xA000, SCRATCH)),
           (SCRATCH * 16 + 0x8000, bytes(rng.getrandbits(8) for _ in range(0x4000))),
           (DGROUP * 16 + VIDEO_MODE, b'\x01\x00')] + _text_state(rng)
    ch = first + rng.randrange(0, n + 1) if rng.randrange(4) else rng.getrandbits(8)
    r['eax'] = (r['eax'] & ~0xFF) | (ch & 0xFF)
    if string:
        s = bytes((first + rng.randrange(0, n + 1)) & 0xFF or 1 for _ in range(rng.randrange(0, 12))) + b'\0'
        mem.append((SCRATCH * 16 + _STR, s))
        r['edx'] = SCRATCH; r['eax'] = _STR
    return r, mem


def g_text_char(rng, k): return _text_case(rng)
def g_text_str(rng, k): return _text_case(rng, string=True)


def g_text_colors(rng, k):
    r, mem = _text_case(rng)
    r['eax'] = rng.choice((rng.getrandbits(32), rng.randrange(0, 16)))
    r['edx'] = rng.choice((rng.getrandbits(32), rng.randrange(0, 16)))
    return r, mem


def g_text_font_set(rng, k):
    r, mem = _text_case(rng)
    r['edx'] = SCRATCH; r['eax'] = _FONT
    return r, mem


def g_text_clip(rng, k):
    """_text_clip_test: DS = DGROUP, AX, DX, BH, BL at the window's edges"""
    r, mem = _text_case(rng)
    r['ds'] = DGROUP
    r['eax'] = rng.choice((rng.getrandbits(16), rng.randrange(0, 330), 0x00F8, 0x7FFF, 0x8000))
    r['edx'] = rng.choice((rng.getrandbits(16), rng.randrange(0, 210), 0x00FE))
    r['ebx'] = rng.getrandbits(16)
    if rng.randrange(2):                        # A box ending on the window's edge, +-1
        x0, y0, x1, y1 = struct.unpack('<hhhh', dict(mem)[DGROUP * 16 + _DG_TEXT_WIN][:8])
        w, h = rng.randrange(1, 33), rng.randrange(1, 33)
        r['ebx'] = (w << 8) | h
        r['eax'] = (x1 - w + 1 + rng.choice((-1, 0, 0, 1)) if rng.randrange(2) else x0 + rng.choice((-1, 0, 1))) & 0xFFFF
        r['edx'] = (y1 - h + 1 + rng.choice((-1, 0, 0, 1)) if rng.randrange(2) else y0 + rng.choice((-1, 0, 1))) & 0xFFFF
    return r, mem


def g_text_planes(rng, k):
    """_text_color_to_planes: AX a colour, DS:SI four bytes in the scratch segment"""
    r = base_regs(rng)
    r['esi'] = rng.randrange(0, 0x100)
    return r, []


def g_text_edge(rng, k):
    """_text_glyph_edge_mask: ES:DI a buffer in the scratch segment, CL width, BH advance, BL rows"""
    r = base_regs(rng)
    r['edi'] = 0x2000
    r['ecx'] = (r['ecx'] & ~0xFF) | rng.randrange(0, 17)
    r['ebx'] = (r['ebx'] & ~0xFFFF) | rng.getrandbits(8) << 8 | rng.choice((0, 1, rng.randrange(0, 17)))
    return r, [(SCRATCH * 16 + 0x2000, bytes(rng.getrandbits(8) for _ in range(0x100)))]


def g_text_buf_clear(rng, k):
    r, mem = _text_case(rng)
    r['ds'] = DGROUP
    return r, mem


def g_text_glyph_ptr(rng, k):
    r, mem = _text_case(rng)
    r['es'] = SCRATCH; r['edi'] = _FONT
    return r, mem


_TREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
TARGETS += [
    T('gfxtext_char_w', GFX, 0x12B0, 'far', g_text_char, regs=_TREGS, stack=True,
      what='_text_char_w_far: the advance of AL (no range check)'),
    T('gfxtext_widest_char', GFX, 0x12D5, 'far', g_text_char, regs=_TREGS, stack=True,
      what='_text_widest_char_far: the widest character, first..last'),
    T('gfxtext_str_w', GFX, 0x146B, 'far', g_text_str, regs=_TREGS, stack=True,
      what='_text_str_w_far: the sum of a string\'s advances'),
    T('gfxtext_font_set', GFX, 0x132B, 'far', g_text_font_set, regs=_TREGS, stack=True,
      what='_font_set_far: _text_font and the line height'),
    T('gfxtext_colors_set', GFX, 0x1311, 'far', g_text_colors, port='farmode1', regs=_TREGS, flags=(), stack=True,
      what='_text_colors_set_far through the mode table: the two sets of plane bytes'),
    T('gfxtext_color_to_planes', GFX, 0x14FF, 'near', g_text_planes, regs=_TREGS, stack=True,
      what='_text_color_to_planes: four plane bytes from AX'),
    T('gfxtext_clip_test', GFX, 0x1530, 'near', g_text_clip, regs=_TREGS, stack=True,
      what='_text_clip_test: CF and the compare flags, AX, DX kept'),
    T('gfxtext_glyph_edge_mask', GFX, 0x15BD, 'near', g_text_edge, regs=_TREGS, stack=True,
      what='_text_glyph_edge_mask: the masked plane bytes, every register kept'),
    T('gfxtext_glyph_buf_clear', GFX, 0x155F, 'near', g_text_buf_clear, regs=_TREGS, stack=True,
      what='_text_glyph_buf_clear: the buffer filled with the background'),
    T('gfxtext_font_glyph_ptr', GFX, 0x14D3, 'near', g_text_glyph_ptr, regs=_TREGS, stack=True,
      what='_font_glyph_ptr: DS:SI = the glyph'),
    T('gfxtext_putc', GFX, 0x13BC, 'far', g_text_char, port='farmode1', regs=_TREGS, ports=True, stack=True,
      what='_text_putc_far: a character built, clipped and blitted into page 0 or 1; the pen moved'),
    T('gfxtext_print', GFX, 0x13EC, 'far', g_text_str, port='farmode1', regs=_TREGS, ports=True, stack=True,
      what='_text_print_far: a string drawn character by character'),
    T('gfxtext_reset', GFX, 0x137B, 'far', g_text_char, port='farmode1', regs=_TREGS, flags=(), stack=True,
      what='_text_reset_far: the defaults through the far entries'),
]


# ---- SPRITES: the sprite and blit drivers, 0CECh -----------------------------------------
# Shared set-up for every SPRITES target. The scratch segment holds: a list of far pointers at 0100h, the
# sprite objects (SPROBJ, 2Ch bytes) from 0200h, image-pointer tables from 0800h, images (each after its
# 12-byte header, IMGH_*) from 1000h to 6FFFh, a blit descriptor (BLITD) at 0080h, and the two pages at
# 8000h and A000h (_screen_pages[0] and [1]). SPRITES's own DGROUP variables (_clip_*, _spr_*, _blit_*,
# _flip_table, _spr_work_buf) and its code block (cs: variables, patched jumps) are compared.
# The handlers that a far entry calls through a per-mode table: modes 1 and 2 (EGA, VGA) here, modes
# 0 (CGA) and 3 (Tandy) with their own parts; mode 4 (spr_mode_abort: int 10h, 21h, 20h) is not
# fuzzed (the DOS side stops at an interrupt), mode 5 is a bare retn.
SPR = 0x0CEC
_SPR_LIST, _SPR_OBJS, _SPR_TABS, _SPR_IMGS, _SPR_DESC = 0x0100, 0x0200, 0x0800, 0x1000, 0x0080
_SPR_PAGE0, _SPR_PAGE1 = 0x8000, 0xA000
_DG_DRAW_PAGE_PTR, _DG_SPR_WORK_PTR, _DG_SPR_WORK_BUF, _DG_FLIP_TABLE = 0x56DE, 0x56EE, 0x56F0, 0x66F0
_DG_CLIP = 0x680D          # _clip_left, _clip_x2_or_w, _clip_top, _clip_y2_or_h, _clip_w_or_x2, _clip_h_or_y2
SPROBJ_SIZE = 0x2C
_SREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')


def _spr_mode(n):
    """_video_mode = n on the DOS side (the port's farmodeN / nearmodeN sets the C object)"""
    return (DGROUP * 16 + VIDEO_MODE, struct.pack('<H', n))


def _spr_pages(rng, page=None):
    """_screen_pages = the two scratch pages (random bytes), _draw_page_ptr at entry page (0 or 1)"""
    page = rng.randrange(2) if page is None else page
    return [(DGROUP * 16 + _SCREEN_PAGES, struct.pack('<HHHH', _SPR_PAGE0, SCRATCH, _SPR_PAGE1, SCRATCH)),
            (DGROUP * 16 + _DG_DRAW_PAGE_PTR, struct.pack('<HH', _SCREEN_PAGES + 4 * page, DGROUP)),
            (SCRATCH * 16 + _SPR_PAGE0, bytes(rng.getrandbits(8) for _ in range(0x4000)))]


def _spr_clip(rng):
    """the clip window as ega_clip_rect_set leaves it (bytes and rows), mostly the whole screen"""
    if rng.randrange(3):
        l, t, r, b = 0, 0, 319, 199
    else:
        l, t = rng.randrange(0, 160), rng.randrange(0, 100)
        r, b = rng.randrange(l, 320), rng.randrange(t, 200)
    x0, x2 = (l >> 3) & 0xFFFE, ((r + 1) >> 3) & 0xFFFE
    return (DGROUP * 16 + _DG_CLIP, struct.pack('<6H', x0, x2, t, b, x2 - x0, b - t)), (l, t, r, b)


def _spr_flip_table(rng):
    """_flip_table as _flip_table_init_far builds it for EGA (bits reversed), or random bytes"""
    if rng.randrange(4):
        t = bytes(int('{:08b}'.format(i)[::-1], 2) for i in range(256))
    else:
        t = bytes(rng.getrandbits(8) for _ in range(256))
    return (DGROUP * 16 + _DG_FLIP_TABLE, t)


def _spr_image(rng, w, h, packed=False, flags=None, recs=None):
    """an image's 12-byte header (rec count, flags, origin y, origin x, width, height) and its bytes:
    plain, 2 * w * h bytes (four plane bytes for each 8-pixel column; w counts half-columns), or packed
    (a control byte per 8-byte group, (w / 4) * h of them in 8-bit arithmetic, then the bytes present)"""
    recs = rng.choice((0, 1, 2, 3, 4, rng.getrandbits(16))) if recs is None else recs
    if flags is None:
        flags = 0x40 if packed else rng.choice((0, 0, 0, 0x80, rng.getrandbits(8) & 0x3F))
    hdr = struct.pack('<6H', recs & 0xFFFF, flags, rng.randrange(-8, 24) & 0xFFFF, rng.randrange(-8, 40) & 0xFFFF, w, h)
    if packed:
        n = ((w & 0xFF) >> 2) * (h & 0xFF)       # the groups, as unpack_packed counts them (8-bit mul)
        ctl = bytes(rng.choice((0, 0xFF, rng.getrandbits(8))) for _ in range(n))
        body = ctl + bytes(rng.getrandbits(8) for _ in range(sum(bin(c).count('1') for c in ctl)))
    else:
        body = bytes(rng.getrandbits(8) for _ in range(2 * w * h))
    pre = bytes(rng.getrandbits(8) for _ in range(18))     # the three-word records lie below the header
    return pre + hdr, body


class _SprMem:
    """the scratch layout: images placed one after the other, objects and tables in their areas"""

    def __init__(self, rng):
        self.rng, self.mem, self.img, self.obj, self.tab = rng, [], _SPR_IMGS + 0x20, _SPR_OBJS, _SPR_TABS

    def image(self, w, h, **kw):
        pre, body = _spr_image(self.rng, w, h, **kw)
        at = self.img + len(pre)
        if at + len(body) > 0x7F00: return 0
        self.mem.append((SCRATCH * 16 + self.img, pre + body))
        self.img = (at + len(body) + 0x20) & ~0xF
        return at

    def table(self, ptrs):
        at = self.tab
        self.mem.append((SCRATCH * 16 + at, b''.join(struct.pack('<HH', o, s) for o, s in ptrs)))
        self.tab += 4 * len(ptrs)
        return at

    def object(self, x, y, img_no, table, flags, image=(0, 0), w=0, h=0, ox=0, oy=0):
        at = self.obj
        self.mem.append((SCRATCH * 16 + at, struct.pack('<3HHHBBHHHHHHH', x & 0xFFFF, y & 0xFFFF, img_no, table, SCRATCH,
                         flags, 0, image[0], image[1], w, h, ox & 0xFFFF, oy & 0xFFFF, 0)
                         + bytes(self.rng.getrandbits(8) for _ in range(18))))
        self.obj += SPROBJ_SIZE
        return at

    def list(self, objs):
        self.mem.append((SCRATCH * 16 + _SPR_LIST, b''.join(struct.pack('<HH', o, SCRATCH) for o in objs) + b'\0\0\0\0'))
        return _SPR_LIST


def _bp_args(r, mem, *words):
    """the far entries read their arguments at the caller's [bp+4..]: BP = SP - 100h, the words there"""
    bp = 0xFE00
    r['ebp'] = (r['ebp'] & ~0xFFFF) | bp
    mem.append((STACK * 16 + bp + 4, struct.pack('<%dH' % len(words), *(w & 0xFFFF for w in words))))



_CS_SPR_VIDEO_MODE_SAVE, _CS_SPR_MODE_BYTE = 0x0DED, 0x320E      # SPRITES's cs: variables


def _spr_cs(at, data):
    return ((SPR + LOAD) * 16 + at, data)


def _spr_cs_vars(rng):
    """the cs: variables a case does not set itself: spr_video_mode_save (the CGA byte order of the
    flipped unpack if 0) and spr_mode_byte (bit 40h: the other plane order of _ega_blit)"""
    return [_spr_cs(_CS_SPR_VIDEO_MODE_SAVE, struct.pack('<H', rng.choice((0, 1, 1, 2, 3)))),
            _spr_cs(_CS_SPR_MODE_BYTE, bytes((rng.getrandbits(8),)))]


def _moded(gen, mode):
    """a generator for one video mode (the port's call kind farmodeN/nearmodeN sets the same)"""
    def g(rng, k):
        r, mem = gen(rng, k, mode)
        return r, mem + [_spr_mode(mode)]
    g.__doc__ = gen.__doc__
    return g


def g_spr_flip_init(rng, k, mode):
    """_flip_table_init_far: _flip_table rebuilt (2-bit pairs reversed in mode 0, bits otherwise)"""
    return base_regs(rng), [_spr_flip_table(rng)]


def g_spr_page_set(rng, k):
    """_draw_page_set_far(page): _draw_page_ptr = &_screen_pages[page], any page word"""
    r = base_regs(rng); mem = []
    _bp_args(r, mem, rng.choice((0, 1, 2, 3, rng.getrandbits(16))))
    return r, mem


def g_spr_clip_set(rng, k, mode):
    """_clip_rect_set_far(left, top, right, bottom): on the screen, or any words"""
    r = base_regs(rng); mem = []
    if rng.randrange(4):
        l, t = rng.randrange(0, 320), rng.randrange(0, 200)
        _bp_args(r, mem, l, t, rng.randrange(l, 320), rng.randrange(t, 200))
    else:
        _bp_args(r, mem, *(rng.getrandbits(16) for _ in range(4)))
    return r, mem


def _spr_objects(rng, m, n, prep):
    """n sprite objects: for prep, an image table and images to resolve (plain, packed, null; flipped or
    not); else objects already resolved (image, size and origin set), placed around and across the clip"""
    objs = []
    for _ in range(n):
        w = rng.choice((4, 8, 16, 24, 2 * rng.randrange(1, 25)))
        h = rng.choice((1, 8, 16, rng.randrange(1, 40)))
        flags = rng.choice((0x80, 0x80, 0xA0, 0x81, 0xA1, 0, rng.getrandbits(8)))
        x, y = rng.randrange(-60, 360), rng.randrange(-50, 240)
        if prep:
            imgs = []
            for _ in range(rng.randrange(1, 4)):
                packed = rng.randrange(3) == 0
                at = m.image(w if not packed else rng.choice((4, 8, 16)), h if not packed else rng.randrange(1, 12), packed=packed)
                # no null image: _sprite_list_prep_far reads a null image's header all the same, at
                # 0000:FFF4h, memory that DOS and the port do not share (the sessions cover it)
                if at: imgs.append((at, SCRATCH))
            imgs = imgs or [(_SPR_IMGS, SCRATCH)]
            tab = m.table(imgs)
            objs.append(m.object(x, y, rng.randrange(len(imgs)), tab, flags))
        else:
            at = m.image(w, h)
            objs.append(m.object(x, y, rng.getrandbits(16), 0, flags, (at, SCRATCH), w, h,
                                 rng.randrange(-8, 40), rng.randrange(-8, 24)))
    return objs


def _spr_work_ptr(rng, m):
    # unpack_packed reads _spr_work_ptr through the object's segment (es:56EEh, the scratch here): an
    # offset in DGROUP's _spr_work_buf, as the game's objects (in DGROUP) give it
    m.mem.append((SCRATCH * 16 + _DG_SPR_WORK_PTR, struct.pack('<H', _DG_SPR_WORK_BUF + 2 * rng.randrange(0, 64))))


def g_spr_list_prep(rng, k):
    """_sprite_list_prep_far(list): each object's image resolved, its header copied, packed images
    unpacked into _spr_work_buf (flipped through _flip_table or not)"""
    r = base_regs(rng); m = _SprMem(rng)
    m.list(_spr_objects(rng, m, rng.randrange(0, 4), True))
    _spr_work_ptr(rng, m)
    m.mem.append(_spr_flip_table(rng))
    _bp_args(r, m.mem, _SPR_LIST, SCRATCH)
    return r, m.mem + _spr_cs_vars(rng)


def g_spr_list_draw(rng, k, mode):
    """_sprite_list_draw_far(list): the page base loaded, each object walked, culled, clipped, blitted"""
    r = base_regs(rng); m = _SprMem(rng)
    m.list(_spr_objects(rng, m, rng.randrange(0, 4), False))
    clip, _ = _spr_clip(rng)
    _bp_args(r, m.mem, *((0, 0) if rng.randrange(16) == 0 else (_SPR_LIST, SCRATCH)))
    return r, m.mem + _spr_pages(rng) + [clip] + _spr_cs_vars(rng)


def g_spr_draw(rng, k, mode):
    """_sprite_draw_far(object): one object prepared (its image resolved, unpacked) and drawn"""
    r = base_regs(rng); m = _SprMem(rng)
    obj = _spr_objects(rng, m, 1, True)[0]
    _spr_work_ptr(rng, m)
    m.mem.append(_spr_flip_table(rng))
    clip, _ = _spr_clip(rng)
    _bp_args(r, m.mem, obj, SCRATCH)
    return r, m.mem + _spr_pages(rng) + [clip] + _spr_cs_vars(rng)


def g_spr_bank_fixup(rng, k, mode):
    """_sprite_bank_fixup_far(bank): a bank at SCRATCH+10h:0000h (in the list area, scratch 0100h) of
    4-byte big-endian offsets from its segment, ended by 0; each becomes a far pointer (offset + 800h)
    and its image (header big-endian, any format) is fixed up"""
    r = base_regs(rng); m = _SprMem(rng)
    ents = []
    for _ in range(rng.randrange(0, 4)):
        w, h = rng.choice((4, 8, 16, 2 * rng.randrange(1, 12))), rng.choice((0, rng.randrange(1, 12)))
        pre, body = _spr_image(rng, w, h, flags=rng.choice((0, 0, 0x40, 0x80)))
        pre = pre[:-12] + struct.pack('>6H', *struct.unpack('<6H', pre[-12:]))
        at = m.img + len(pre)
        m.mem.append((SCRATCH * 16 + m.img, pre + body))
        m.img = (at + len(body) + 0x20) & ~0xF
        ents.append(at - 0x0100 - 0x800)
    m.mem.append((SCRATCH * 16 + 0x0100, b''.join(struct.pack('>I', e) for e in ents) + bytes(4)))
    _bp_args(r, m.mem, 0x0000, SCRATCH + 0x10)
    return r, m.mem


def g_spr_blit_desc(rng, k, mode):
    """_blit_desc_draw_far: DX:AX = a blit descriptor (BLITD) at SCRATCH:0080h; for EGA blit mode 0 (4
    bytes a column, at most 40 columns: eblt_col_handlers) or 1 (2 bytes a column, at most 27)"""
    r = base_regs(rng)
    bm = rng.choice((0, 0, 0, 1))
    w = rng.choice((0, 1, 2, rng.randrange(0, 41 if bm == 0 else 28)))
    rows = rng.choice((0, 1, rng.randrange(-2, 30), 0x8001, 0xFFFF))   # (from 8001h, rows - 1 < 0: none; 8000h would be 7FFFh rows, past the port-write log)
    desc = struct.pack('<10H4B', _SPR_IMGS, SCRATCH, rng.getrandbits(16), rng.getrandbits(16),
                       _SPR_PAGE0 + rng.randrange(0, 0x1000), SCRATCH, rng.randrange(w, 48),
                       rng.choice((40, 40, rng.randrange(w, 80))), w, rows & 0xFFFF,
                       rng.getrandbits(8), bm, rng.randrange(8), rng.getrandbits(8))
    r['edx'] = SCRATCH; r['eax'] = _SPR_DESC
    # _blit_desc_draw_far reads _video_mode with DS = the descriptor's segment (DX), not DGROUP: the
    # mode word is put at the scratch's 541Dh too (the game's descriptors are in DGROUP)
    return r, [(SCRATCH * 16 + _SPR_DESC, desc), (SCRATCH * 16 + _SPR_IMGS, bytes(rng.getrandbits(8) for _ in range(0x2000)))] \
        + _spr_pages(rng) + _spr_cs_vars(rng) + [(SCRATCH * 16 + VIDEO_MODE, struct.pack('<H', mode))]


def g_spr_no_args(rng, k, mode):
    """a far entry whose handler does nothing (video mode 5, or rect_show in EGA/VGA): DX = DGROUP, as
    _blit_desc_draw_far reads _video_mode through DX"""
    r = base_regs(rng); mem = []
    r['edx'] = DGROUP
    _bp_args(r, mem, _SPR_LIST, SCRATCH, 0, 0)
    return r, mem


_SPR_FAR = [  # name, offset, generator, its modes
    ('flip_table_init', 0x3137, g_spr_flip_init, (0, 1, 2)),
    ('clip_rect_set', 0x2DA8, g_spr_clip_set, (1, 2)),
    ('sprite_list_draw', 0x2D6D, g_spr_list_draw, (1, 2)),
    ('sprite_draw', 0x31B7, g_spr_draw, (1, 2)),
    ('sprite_bank_fixup', 0x2CED, g_spr_bank_fixup, (1, 2)),
    ('blit_desc_draw', 0x2D15, g_spr_blit_desc, (1, 2)),
    ('rect_show', 0x2D43, g_spr_no_args, (1, 2, 5)),
]
TARGETS += [
    T('sprites_draw_page_set', SPR, 0x2DD2, 'far', g_spr_page_set, regs=_SREGS, flags=(), stack=True,
      what='_draw_page_set_far: _draw_page_ptr'),
    T('sprites_sprite_list_prep', SPR, 0x2DED, 'far', g_spr_list_prep, regs=_SREGS, flags=(), stack=True,
      what='_sprite_list_prep_far: the objects resolved, the packed images unpacked'),
] + [T('sprites_%s_m%d' % (n, md), SPR, off, 'far', _moded(g, md), port='farmode%d' % md, regs=_SREGS,
       flags=(), stack=True, ports=True, what='%s, video mode %d' % (n, md))
     for n, off, g, modes in _SPR_FAR for md in modes] + [
    T('sprites_%s_m5' % n, SPR, off, 'far', _moded(g_spr_no_args, 5), port='farmode5', regs=_SREGS, flags=(), stack=True,
      what='%s, video mode 5: a bare retn' % n)
    for n, off in (('sprite_bank_fixup', 0x2CED), ('blit_desc_draw', 0x2D15), ('sprite_list_draw', 0x2D6D),
                   ('clip_rect_set', 0x2DA8))]


# SPRITES: the EGA/VGA near handlers of sys/sprites.c called directly, the flags compared
# (each routine's last flag-setting instruction), DS = DGROUP as the far entries leave it.
def _spr_near(rng):
    r = base_regs(rng); r['ds'] = DGROUP
    return r


def g_spr_n_clip_set(rng, k, mode):
    """ega_clip_rect_set: left, top, right, bottom at [bp+4..]"""
    r = _spr_near(rng); mem = []
    _bp_args(r, mem, *(rng.choice((rng.randrange(0, 320), rng.getrandbits(16), 0, 0xFFFF)) for _ in range(4)))
    return r, mem


def _spr_obj_case(rng, n=1):
    m = _SprMem(rng)
    objs = _spr_objects(rng, m, n, False)
    clip, _ = _spr_clip(rng)
    return m, objs, m.mem + _spr_pages(rng) + [clip] + _spr_cs_vars(rng)


def g_spr_n_clip(rng, k, mode):
    """_ega_spr_clip: ES:DI = an object, _spr_col/_spr_row around and across the clip window"""
    r = _spr_near(rng); m, objs, mem = _spr_obj_case(rng)
    r['es'] = SCRATCH; setw(r, 'di', objs[0])
    mem.append((DGROUP * 16 + 0x6821, struct.pack('<HH', rng.randrange(-30, 60) & 0xFFFF, rng.randrange(-120, 260) & 0xFFFF)))
    mem.append((DGROUP * 16 + 0x56E2, struct.pack('<HH', rng.choice((_SPR_PAGE0, _SPR_PAGE1, rng.getrandbits(16))), SCRATCH)))
    return r, mem


def g_spr_n_draw(rng, k, mode):
    """_ega_spr_draw: ES:DI = an object that the walk's cull lets through (else the width can be
    negative and _ega_blit jumps through its handler table to garbage, in the original too),
    blt_x_shift any; the clip, the descriptor, _ega_blit"""
    r = _spr_near(rng); m = _SprMem(rng)
    objs = _spr_objects(rng, m, 1, False)
    clip, (l, t, rr, b) = _spr_clip(rng)
    x0, x2 = (l >> 3) & 0xFFFE, ((rr + 1) >> 3) & 0xFFFE
    w, h = struct.unpack('<HH', [d for a, d in m.mem if a == SCRATCH * 16 + objs[0]][0][0x10:0x14])
    col = rng.randrange(max(x0 - w // 2, -(w // 2)), max(x2, max(x0 - w // 2, -(w // 2)) + 1))
    row = rng.randrange(max(t - h, -h), max(b, max(t - h, -h) + 1))
    r['es'] = SCRATCH; setw(r, 'di', objs[0])
    mem = m.mem + _spr_pages(rng) + [clip] + _spr_cs_vars(rng)
    mem.append((DGROUP * 16 + 0x6821, struct.pack('<HH', col & 0xFFFF, row & 0xFFFF)))
    mem.append((DGROUP * 16 + 0x56E2, struct.pack('<HH', rng.choice((_SPR_PAGE0, _SPR_PAGE1)), SCRATCH)))
    mem.append(_spr_cs(0x3216, bytes((rng.randrange(8),))))
    return r, mem


def g_spr_n_list(rng, k, mode):
    """_ega_spr_list_draw: the list at _sprite_list (DGROUP), objects culled, clipped, drawn"""
    r = _spr_near(rng); m, objs, mem = _spr_obj_case(rng, rng.randrange(0, 5))
    m.list(objs)
    return r, mem + m.mem[len(m.mem) - 1:] + [(DGROUP * 16 + 0x6809, struct.pack('<HH', _SPR_LIST, SCRATCH)),
                                             (DGROUP * 16 + 0x56E2, struct.pack('<HH', rng.choice((_SPR_PAGE0, _SPR_PAGE1)), SCRATCH))]


def g_spr_n_fixup(rng, k, mode):
    """_ega_spr_image_fixup: ES:DI -> a far pointer to a big-endian image (any format, height
    and width, some 0 or negative); in mode 0 the CGA reordering (unreachable in the game)"""
    r = _spr_near(rng); m = _SprMem(rng)
    w = rng.choice((0, 2, 4, 8, 16, 2 * rng.randrange(1, 12), 0xFFFC))
    h = rng.choice((0, 1, rng.randrange(1, 12), 0x8000 | rng.randrange(1, 4)))
    pre, body = _spr_image(rng, w & 0x3F if w < 0x100 else 4, h & 0xFF if h < 0x8000 else 1,
                           flags=rng.choice((0, 0, 0x40, 0x80, rng.getrandbits(8))))
    hdr = list(struct.unpack('<6H', pre[-12:])); hdr[4], hdr[5] = w, h
    pre = pre[:-12] + struct.pack('>6H', *hdr)
    at = m.img + len(pre)
    m.mem.append((SCRATCH * 16 + m.img, pre + body + bytes(rng.getrandbits(8) for _ in range(64))))
    m.mem.append((SCRATCH * 16 + 0x0100, struct.pack('<HH', at, SCRATCH)))
    r['es'] = SCRATCH; setw(r, 'di', 0x0100)
    return r, m.mem


TARGETS += [
    T('sprites_n_clip_rect_set', SPR, 0x0DEF, 'near', _moded(g_spr_n_clip_set, 1), regs=_SREGS, stack=True,
      what='ega_clip_rect_set: the six clip words'),
    T('sprites_n_spr_clip', SPR, 0x0F50, 'near', _moded(g_spr_n_clip, 1), regs=_SREGS, stack=True,
      what='_ega_spr_clip: skips, width, rows, destination offset, clip flags, AX'),
    T('sprites_n_spr_draw', SPR, 0x103D, 'near', _moded(g_spr_n_draw, 1), regs=_SREGS, stack=True, ports=True,
      what='_ega_spr_draw: the descriptor and the blit'),
    T('sprites_n_spr_list_draw', SPR, 0x0E48, 'near', _moded(g_spr_n_list, 1), regs=_SREGS, stack=True, ports=True,
      what='_ega_spr_list_draw: the walk, the cull, the draws'),
    T('sprites_n_image_fixup_m1', SPR, 0x0C77, 'near', _moded(g_spr_n_fixup, 1), port='nearmode1', regs=_SREGS, stack=True,
      what='_ega_spr_image_fixup in EGA: the header swapped, the groups permuted'),
    T('sprites_n_image_fixup_m0', SPR, 0x0C77, 'near', _moded(g_spr_n_fixup, 0), port='nearmode0', regs=_SREGS, stack=True,
      what='_ega_spr_image_fixup in mode 0: the CGA reordering (unreachable in the game)'),
]

# ---- SPRITES CGA ----
# The CGA code (video mode 0, 0CECh:0000h-0C23h; src/port/sys/sprcga.c). Not live in this release, so
# these targets are its only proof. Layout: DS = DGROUP for everything but the blit descriptor's own
# cases. The CGA draw page is DGROUP itself (cga_list_draw's walker passes si = offset _draw_base_off,
# the address, not the page: an original bug), so the blits write DGROUP from 56E2h on; every case keeps
# them below 6200h (the clip's bottom at most 30: rows of 80 bytes, from 56E2h + at most 100h), in bytes no C object of the port holds
# (567Ch-689Bh are SPRITES's own). _cga_spr_draw reads the object's image pointer through DS (no es:
# override, an original bug), and then the word at the image's offset + 8 through DS too: each object
# at scratch offset o (from 6200h) has its image pointer at DGROUP:o+0Ch, and its image (scratch,
# offset i in 6300h-65FFh) the word at DGROUP:i+8, both in _spr_work_buf above the blits (which stay
# below 6200h), and the CGA code never writes them. The mask's segment is the image's - DGROUP:[i+8]
# + _cga_mask_seg_add: a case picks one word for every image and _cga_mask_seg_add so it is the
# scratch + 0, 100h or 180h paragraphs. Images and masks: random bytes, scratch 5000h-8FFFh. Row widths stay 0..55 bytes: cblt_and_by_words and cblt_or_by_words have 28
# entries (0..27 words); a wider row reads past the AND table into the OR table (the AND pass would
# jump into the OR pass's chain) and past the OR table into cblt_edge_masks, which the C does not
# model (port_halt). Rows: blt_rows_left = rows - 1, tested after each row with dec/js, so 0 and any
# count from 8002h on draw one row, 8000h and 8001h 32768 or more (not used).
# Not fuzzed: _sprite_list_draw_far and _sprite_draw_far in mode 0: cga_list_draw ends in retf though
# it is called near (an original bug: execution leaves for DGROUP:2D96h); cga_list_draw is fuzzed as
# a far call instead, which its retf returns from.
_CGA_DST = 0x56E2                 # offset _draw_base_off: the walker's si
_CGA_OBJS = 0x6200                # objects in the scratch, their DGROUP shadows at the same offsets
_DG_SPRITE_LIST, _DG_CGA_MASK_SEG_ADD = 0x6809, 0x56EC
_DG_SPR_COL, _DG_BLIT_SHIFT = 0x6821, 0x683B


def _cga_mem(rng):
    """images and masks (random bytes, scratch 5000h-8FFFh)"""
    return [(SCRATCH * 16 + 0x5000, bytes(rng.getrandbits(8) for _ in range(0x4000)))]


def _cga_clip(rng, top0=True):
    """the clip window in CGA units (bytes, rows), as cga_clip_rect_set leaves it or any small one:
    _clip_left, _clip_x2_or_w (width), _clip_top, _clip_y2_or_h (height), _clip_w_or_x2 (right),
    _clip_h_or_y2 (bottom); the bottom at most 30. Row 0 of the page (DGROUP 56E2h-5731h) holds
    _spr_dst_off, _cga_mask_seg_add and _spr_work_ptr: a list of several objects keeps the top at 1 or
    more, or a blit's bytes there would send the next object's mask anywhere in memory"""
    t0 = 0 if top0 else 1
    if rng.randrange(3) == 0:
        l, t, r, b = 0, t0, 80, 30
    else:
        l = rng.randrange(0, 24) & (0xFFFE if rng.randrange(4) else 0xFFFF)
        r = min(80, l + rng.randrange(1, 60))
        t = rng.randrange(t0, 12)
        b = rng.randrange(t + 1, 31)
    return (l, t, r, b), (DGROUP * 16 + _DG_CLIP, struct.pack('<6H', l, r - l, t, b - t, r, b))


def _cga_object(rng, mem, at, clip, k, draw=None):
    """one resolved object at scratch `at`, across or around the clip window; its DGROUP shadow"""
    l, t, r, b = clip
    w = rng.choice((1, 2, 3, 4, 8, 16, 55, rng.randrange(1, 56)))
    h = rng.choice((1, 2, 8, rng.randrange(1, 21)))
    col = rng.choice((l - w, l - w + 1, l - 1, l, r - w, r - w + 1, r - 1, r, rng.randrange(l - w - 2, r + 3)))
    row = rng.choice((t - h, t - h + 1, t - 1, t, b - h, b - h + 1, b - 1, b, rng.randrange(t - h - 2, b + 3)))
    ox, oy = rng.randrange(-8, 40), rng.randrange(-8, 24)
    x, y = 4 * col + rng.randrange(4) + ox, row + oy
    flags = rng.choice((0x80, 0x80, 0x80, 0xA0, 0x81, 0, rng.getrandbits(8))) if draw is None else draw
    img = rng.randrange(0x6300, 0x6600)
    mem.append((SCRATCH * 16 + at, struct.pack('<3HHHBBHHHHHHH', x & 0xFFFF, y & 0xFFFF, rng.getrandbits(16),
                rng.getrandbits(16), rng.getrandbits(16), flags, rng.getrandbits(8), rng.getrandbits(16),
                rng.getrandbits(16), w, h, ox & 0xFFFF, oy & 0xFFFF, 0) + bytes(rng.getrandbits(8) for _ in range(18))))
    mem.append((DGROUP * 16 + at + 0x0C, struct.pack('<HH', img, SCRATCH)))
    mem.append((DGROUP * 16 + img + 8, struct.pack('<H', k)))
    return col, row, x, ox


def _cga_list(rng, n):
    """a clip window, n objects and the list (scratch 0100h), _cga_mask_seg_add"""
    clip, cm = _cga_clip(rng, n <= 1)
    mem = _cga_mem(rng) + [cm]
    k = _cga_mask(rng, mem)
    objs = []
    for i in range(n):
        at = _CGA_OBJS + i * SPROBJ_SIZE
        _cga_object(rng, mem, at, clip, k)
        objs.append(at)
    mem.append((SCRATCH * 16 + _SPR_LIST, b''.join(struct.pack('<HH', o, SCRATCH) for o in objs) + b'\0\0\0\0'))
    return mem


def _cga_mask(rng, mem):
    """the word at each image + 8 (DGROUP) and _cga_mask_seg_add: the masks 0, 100h or 180h
    paragraphs above the images"""
    k = rng.getrandbits(16)
    mem.append((DGROUP * 16 + _DG_CGA_MASK_SEG_ADD, struct.pack('<H', (k + rng.choice((0, 0x100, 0x180))) & 0xFFFF)))
    return k


def g_cga_rect_show(rng, k, mode=None, near=False):
    """_cga_rect_show(x0, x1, y0, y1): the page (DGROUP at 56E2h + ..., the original's bug) to B800h in
    row pairs; widths 0 words (x1 just left of x0) to 41, 1 to 27 row pairs, odd and even edges"""
    r = base_regs(rng); mem = []
    if near: r['ds'] = DGROUP
    x0 = rng.randrange(0, 320)
    x1 = rng.choice((x0, rng.randrange(x0, 320), 319, (x0 & ~7) + rng.randrange(0, 3) if (x0 & 7) >= 4 else x0))
    y0 = rng.randrange(0, 40)
    y1 = rng.randrange((y0 & ~1) + 2, 55)
    _bp_args(r, mem, x0, x1, y0, y1)
    mem.append((DGROUP * 16 + 0x5700, bytes(rng.getrandbits(8) for _ in range(0x1100))))
    return r, mem


def g_cga_bank_fixup(rng, k, mode=None, near=False):
    """cga_bank_fixup: a bank of big-endian 32-bit offsets (any high word too) ended by a zero entry,
    each turned into a far pointer from the bank's segment (offset low nibble + 800h)"""
    r = base_regs(rng); mem = []
    ents = [rng.choice((rng.getrandbits(16), rng.getrandbits(20), rng.getrandbits(32), 1, 0x10000, 0xFFFFFFFF))
            for _ in range(rng.randrange(0, 6))]
    ents = [e for e in ents if e]
    seg = rng.choice((SCRATCH + 0x10, SCRATCH, SCRATCH + 0x123))
    mem.append((seg * 16 + 0x0000, b''.join(struct.pack('>I', e) for e in ents) + bytes(4)))
    if near:
        r['es'] = seg; r['edi'] = (r['edi'] & ~0xFFFF)
    else:
        _bp_args(r, mem, 0x0000, seg)
    return r, mem


def g_cga_clip_set(rng, k, mode=None, near=False):
    """cga_clip_rect_set(left, top, right, bottom): read as left, right, top, bottom; on the screen or
    any words"""
    r, mem = g_spr_clip_set(rng, k, mode)
    if near: r['ds'] = DGROUP
    return r, mem


def _cga_desc(rng):
    """a blit descriptor (BLITD) at SCRATCH:0080h: source and mask in 5000h-8FFFh, destination in the
    page at 9000h; widths 0..55 (odd, even, every word count), shifts 0, 2, 4, 6 or any byte (the
    edge mask then read from the code at cblt_edge_masks + shift), any clip flags, rows 0..30, or
    counts from 8002h (one row each pass)"""
    w = rng.choice((0, 1, 2, 3, 54, 55, rng.randrange(0, 56)))
    rows = rng.choice((0, 1, 2, rng.randrange(1, 31), rng.randrange(0x8002, 0x10000)))
    shift = rng.choice((0, 2, 4, 6, rng.getrandbits(8)))
    return struct.pack('<10H4B', rng.randrange(0x5001, 0x7000), SCRATCH, rng.randrange(0x5001, 0x7000), SCRATCH,
                       0x9000 + rng.randrange(0, 0x1000), SCRATCH, rng.randrange(max(w, 1), 90),
                       rng.choice((80, 80, rng.randrange(max(w, 1), 100))), w, rows & 0xFFFF,
                       rng.getrandbits(8), rng.getrandbits(8), shift, rng.getrandbits(8))


def g_cga_blit_desc(rng, k, mode=None, near=False):
    """cga_blit: DS:SI (near) or DX:AX (_blit_desc_draw_far) = a descriptor; the AND pass (mask) then
    the OR pass (image) into the page"""
    r = base_regs(rng)
    mem = [(SCRATCH * 16 + _SPR_DESC, _cga_desc(rng)), (SCRATCH * 16 + 0x9000, bytes(rng.getrandbits(8) for _ in range(0x1C00)))] \
        + _cga_mem(rng) + _spr_cs_vars(rng)
    if near:
        r['ds'] = SCRATCH; r['esi'] = _SPR_DESC
    else:
        r['edx'] = SCRATCH; r['eax'] = _SPR_DESC
        mem.append((SCRATCH * 16 + VIDEO_MODE, struct.pack('<H', 0)))
    return r, mem


def g_cga_list_draw(rng, k):
    """cga_list_draw (called far: its retf), _cga_spr_list_set: the list (or a null pointer) walked"""
    r = base_regs(rng); r['ds'] = DGROUP
    mem = _cga_list(rng, rng.choice((0, 1, 2, 3, 4)))
    lst = (0, rng.choice((0, SCRATCH))) if rng.randrange(10) == 0 else (_SPR_LIST, SCRATCH)
    _bp_args(r, mem, *lst)
    r['es'] = lst[1]; r['ebx'] = (r['ebx'] & ~0xFFFF) | lst[0]
    return r, mem + _spr_cs_vars(rng)


def g_cga_walk(rng, k):
    """_cga_spr_list_draw: the list at _sprite_list walked: skipped, culled on each side, drawn"""
    r = base_regs(rng); r['ds'] = DGROUP
    mem = _cga_list(rng, rng.choice((0, 1, 2, 3, 4)))
    mem.append((DGROUP * 16 + _DG_SPRITE_LIST, struct.pack('<HH', _SPR_LIST, SCRATCH)))
    return r, mem + _spr_cs_vars(rng)


def _cga_one(rng, wide):
    """one object at es:di, the clip, _spr_col/_spr_row/_blit_shift as the walker leaves them"""
    r = base_regs(rng); r['ds'] = DGROUP; r['es'] = SCRATCH
    clip, cm = _cga_clip(rng)
    mem = _cga_mem(rng) + [cm]
    col, row, x, ox = _cga_object(rng, mem, _CGA_OBJS, clip, _cga_mask(rng, mem), draw=0x80)
    if wide:            # the clip alone: any words
        col, row = rng.choice((col, rng.getrandbits(16))), rng.choice((row, rng.getrandbits(16)))
        if rng.randrange(3) == 0:
            mem.append((DGROUP * 16 + _DG_CLIP, bytes(rng.getrandbits(8) for _ in range(12))))
        if rng.randrange(3) == 0:
            mem.append((SCRATCH * 16 + _CGA_OBJS + 0x10, bytes(rng.getrandbits(8) for _ in range(4))))
        r['esi'] = rng.getrandbits(16)
    else:               # the draw: a width 0..55 (col at most the right edge), dst below 6200h
        l, t, rt, b = clip
        col = max(min(col, rt), l - (struct.unpack('<H', dict(mem)[SCRATCH * 16 + _CGA_OBJS][0x10:0x12])[0]))
        r['esi'] = _CGA_DST + rng.choice((0, 0, rng.randrange(0, 0x100)))
    r['edi'] = _CGA_OBJS
    mem.append((DGROUP * 16 + _DG_SPR_COL, struct.pack('<hh', col, row) if -0x8000 <= col < 0x8000 and -0x8000 <= row < 0x8000
                else struct.pack('<HH', col & 0xFFFF, row & 0xFFFF)))
    mem.append((DGROUP * 16 + _DG_BLIT_SHIFT, bytes((2 * ((x - ox) & 3),))))
    return r, mem + _spr_cs_vars(rng)


def g_cga_clip(rng, k): return _cga_one(rng, True)
def g_cga_draw(rng, k): return _cga_one(rng, False)


def _near(gen):
    def g(rng, k): return gen(rng, k, near=True)
    g.__doc__ = gen.__doc__
    return g


TARGETS += [
    T('sprcga_%s_m0' % n, SPR, off, 'far', _moded(g, 0), port='farmode0', regs=_SREGS, flags=(), stack=True, ports=True,
      what='%s, video mode 0 (CGA)' % n)
    for n, off, g in (('rect_show', 0x2D43, g_cga_rect_show), ('sprite_bank_fixup', 0x2CED, g_cga_bank_fixup),
                      ('clip_rect_set', 0x2DA8, g_cga_clip_set), ('blit_desc_draw', 0x2D15, g_cga_blit_desc))
] + [
    T('sprcga_rect_show', SPR, 0x0000, 'near', _near(g_cga_rect_show), regs=_SREGS, stack=True, ports=True,
      what='_cga_rect_show: the page to B800h, even and odd rows interleaved'),
    T('sprcga_bank_fixup', SPR, 0x006A, 'near', _near(g_cga_bank_fixup), regs=_SREGS, stack=True,
      what='cga_bank_fixup: big-endian offsets to far pointers, to the zero entry'),
    T('sprcga_clip_rect_set', SPR, 0x0228, 'near', _near(g_cga_clip_set), regs=_SREGS, stack=True,
      what='cga_clip_rect_set: the clip in bytes and rows'),
    T('sprcga_list_draw', SPR, 0x0262, 'far', g_cga_list_draw, regs=_SREGS, stack=True, ports=True,
      what='cga_list_draw (its retf: called far here), _cga_spr_list_set and the walk'),
    T('sprcga_list_set', SPR, 0x026D, 'near', g_cga_list_draw, regs=_SREGS, stack=True, ports=True,
      what='_cga_spr_list_set: ES:BX the list, or null'),
    T('sprcga_list_walk', SPR, 0x0281, 'near', g_cga_walk, regs=_SREGS, stack=True, ports=True,
      what='_cga_spr_list_draw: skip, cull on each side, draw'),
    T('sprcga_clip', SPR, 0x034C, 'near', g_cga_clip, regs=_SREGS, stack=True,
      what='_cga_spr_clip: the window on every side, any words, reject or not'),
    T('sprcga_draw', SPR, 0x0426, 'near', g_cga_draw, regs=_SREGS, stack=True, ports=True,
      what='_cga_spr_draw: the clip, the descriptor, the blit'),
    T('sprcga_blit', SPR, 0x048E, 'near', _near(g_cga_blit_desc), regs=_SREGS, stack=True, ports=True,
      what='cga_blit: every row width, shift, clip flag, row count; the patched jumps'),
]
# ---- SPRITES Tandy ----
# The Tandy code (video mode 3, 0CECh:25E6h-2CE7h; hand-written C, src/port/sys/sprtdy.c). Not live in
# this release, so these targets are its only proof. The far entries with _video_mode = 3 (farmode3) and
# every routine of the part called near on its own. What the original does that shapes the inputs:
# - tdy_spr_clip computes the destination as offset _draw_base_off (DGROUP:56E2h, the variable's
#   address, a latent bug) + row * 160 + column, and the blit writes there in DGROUP: the clip window is
#   kept to 24 rows by 160 bytes, so the draws stay in SPRITES's own DGROUP bytes (56E2h-65E1h; DGROUP's
#   C objects start at 689Ch, and _clip_*/_blit_* at 680Dh must not be drawn over);
# - tdy_draw_desc reads the object's image pointer through DS (no es: override, a latent bug): the
#   objects lie at scratch 6600h.. and their image pointers are put at DGROUP:6600h + 0Ch.. too (in
#   _spr_work_buf's tail and _flip_table, which the Tandy code does not read otherwise);
# - tdy_spr_draw ignores tdy_spr_clip's verdict: a clip whose right edge is left of its left edge would
#   give a negative width, and _tdy_blit's handler table (96 entries) read out of range: not generated;
# - _tdy_blit's handler table holds widths 0-95 (0: no byte, the next row); a mode byte above 0 picks a
#   step-mode entry inside the handler table (modes 1-32, rows 1 only: a second row would take the
#   patched jump to whatever code bytes the table read gave);
# - tdy_rect_show runs (y1 - y0 rounded down to 4) / 4 turns of four rows, 65536 if 0, and copies to
#   B800h from DGROUP at 56E2h + x / 2 + 80 * y0 (rows 160 apart).
_DG_SPR_COL, _DG_SPR_ROW, _DG_SPRITE_LIST = 0x6821, 0x6823, 0x6809
_CS_BLT_X_SHIFT = 0x3216
_TDY_OBJS = 0x6600                  # scratch offset of the objects, and of their image pointers in DGROUP


def _tdy_ds(r):
    r['ds'] = DGROUP
    return r


def _tdy_rect(rng):
    """x0, x1, y0, y1 of a rectangle on the 320x200 Tandy screen (x1 >= x0 - 3 with a width of 0 or
    more words); 1 in 16 with no turns at all (dx 0: 65536 empty turns, a width of 0 words)"""
    if rng.randrange(16) == 0:
        x0 = rng.randrange(4, 320); x1 = x0 - 2 if (x0 >> 1) & 1 == 0 else x0 - 3
        while ((((x1 >> 1) + 1) & ~1) - ((x0 >> 1) & ~1)) != 0: x1 += 1
        y0 = rng.randrange(0, 200); y1 = (y0 & ~3) + rng.randrange(0, 4)
        return x0, x1, y0, y1
    while True:
        x0 = rng.choice((0, 1, 2, 3, 318, 319, rng.randrange(0, 320)))
        x1 = rng.choice((x0, x0 + 1, 319, rng.randrange(max(0, x0 - 3), 320)))
        if ((((x1 >> 1) + 1) & ~1) - ((x0 >> 1) & ~1)) >= 0: break
    y0 = rng.choice((0, 3, 4, 195, 196, rng.randrange(0, 197)))
    y1 = rng.randrange((y0 & ~3) + 4, max((y0 & ~3) + 5, 200))
    return x0, x1, y0, y1


def g_tdy_rect_show(rng, k, mode=3):
    """rect_show(x0, x1, y0, y1): four rows a turn into the four banks of B800h"""
    r = base_regs(rng); mem = []
    _bp_args(r, mem, *_tdy_rect(rng))
    return r, mem + [(0xB800 * 16, bytes(rng.getrandbits(8) for _ in range(0x8000)))]


def _tdy_image(rng, mem, seg_lin, at):
    """a Tandy bank image at linear seg_lin + at: big-endian header words 24h (rows), 22h (bytes: / 4 the
    8-byte groups a row) and 16h (3: four planes to convert) bytes before it, then rows * groups * 8 bytes"""
    rows = rng.choice((1, 1, 2, 3, rng.randrange(1, 7), 0, 0x8000 | rng.getrandbits(15)))
    nbytes = rng.choice((0, 1, 3, 4, 8, rng.randrange(4, 48), rng.randrange(0, 0x80)))
    fmt = rng.choice((3, 3, 3, 3, 0, 2, 0x0300, rng.getrandbits(16)))
    hdr = bytearray(rng.getrandbits(8) for _ in range(0x24))
    struct.pack_into('>H', hdr, 0, rows); struct.pack_into('>H', hdr, 2, nbytes); struct.pack_into('>H', hdr, 0x0E, fmt)
    n = (rows if rows < 0x8000 else 0) * (nbytes >> 2) * 8
    mem.append((seg_lin + at - 0x24, bytes(hdr) + bytes(rng.getrandbits(8) for _ in range(n + 16))))
    return at + n + 16


def g_tdy_bank(rng, k, mode=3):
    """sprite_bank_fixup(bank) with the bank at SCRATCH+10h:0000h: 4-byte big-endian offsets from the
    bank's segment (+ 800h: the image), a first word FFFFh skipped, a zero entry ending it; images in the
    scratch, and one in the stack segment (an offset over 64 KB: the high word's ror)"""
    r = base_regs(rng); mem = []
    ents = []; at = 0x1000; in_stack = False
    for _ in range(rng.randrange(0, 5)):
        kind = rng.randrange(8)
        if kind == 1 and in_stack: kind = 2       # one there: two would overlap (a header converted)
        if kind == 0:
            ents.append(struct.pack('<HH', 0xFFFF, rng.getrandbits(16)))
        elif kind == 1:          # in the stack segment: bank E010h + 1000h + low / 16
            in_stack = True
            low = rng.randrange(0, 0x40) * 0x10 + rng.randrange(16)
            _tdy_image(rng, mem, STACK * 16, 0x100 + 0x800 + low)
            ents.append(struct.pack('>I', 0x10000 + low))
        else:
            at = (at + 0x30 + rng.randrange(16))
            nxt = _tdy_image(rng, mem, SCRATCH * 16, at)
            ents.append(struct.pack('>I', at - 0x100 - 0x800))
            at = nxt
    mem.append((SCRATCH * 16 + 0x0100, b''.join(ents) + struct.pack('<HH', 0, 0)))
    _bp_args(r, mem, 0x0000, SCRATCH + 0x10)
    return r, mem


def g_tdy_image_fixup(rng, k):
    """tdy_image_fixup: ES:DI = a bank entry (already a far pointer) to one image"""
    r = base_regs(rng); mem = []
    at = 0x1000 + rng.randrange(0, 0x100)
    _tdy_image(rng, mem, SCRATCH * 16, at)
    mem.append((SCRATCH * 16 + 0x0100, struct.pack('<HH', at, SCRATCH)))
    r['es'] = SCRATCH; setw(r, 'di', 0x0100)
    return r, mem


def g_tdy_clip_set(rng, k, mode=3):
    """clip_rect_set(left, top, right, bottom), read as left, right, top, bottom: on screen, or any words"""
    r = base_regs(rng); mem = []
    if rng.randrange(4):
        _bp_args(r, mem, rng.randrange(0, 320), rng.randrange(0, 320), rng.randrange(0, 200), rng.randrange(0, 200))
    else:
        _bp_args(r, mem, *(rng.choice((0, 1, 0x7FFF, 0x8000, 0xFFFF, rng.getrandbits(16))) for _ in range(4)))
    return r, mem


def _tdy_clip(rng):
    """the clip variables the Tandy code reads (_clip_left, _clip_top, _clip_w_or_x2, _clip_h_or_y2:
    bytes and rows), in the 160-byte by 24-row window that keeps the draws in SPRITES's DGROUP bytes;
    _clip_x2_or_w and _clip_y2_or_h (not read) random"""
    left = rng.choice((0, 0, rng.randrange(0, 60)))
    right = rng.choice((160, rng.randrange(left + 1, 161)))
    top = rng.choice((0, 0, rng.randrange(0, 12)))
    bottom = rng.choice((24, rng.randrange(top + 1, 25)))
    return (DGROUP * 16 + _DG_CLIP, struct.pack('<6H', left, rng.getrandbits(16), top, rng.getrandbits(16), right, bottom))


def _tdy_objects(rng, mem, n, shared=None):
    """n resolved sprite objects at scratch 6600h.. (image, width up to 190: at most 95 bytes a row,
    height, origins), across and around the clip window; each image pointer also at DGROUP:obj+0Ch (read
    through DS), mostly the object's own image, else another"""
    objs = []; img = 0x1000
    for i in range(n):
        w = rng.choice((0, 1, 2, 3, 4, 8, 16, 190, 191, rng.randrange(0, 192)))
        h = rng.choice((0, 1, 8, 24, rng.randrange(1, 40)))
        size = ((w >> 1) & 0xFF) * h + 0x40
        at = img + 0x10; img = (at + size + 0x10) & ~0xF
        if img > 0x6000: at = 0x1010; img = 0x1010
        mem.append((SCRATCH * 16 + at - 0x10, bytes(rng.getrandbits(8) for _ in range(size + 0x10))))
        o = _TDY_OBJS + SPROBJ_SIZE * i
        x, y = rng.randrange(-60, 360), rng.randrange(-40, 50)
        flags = rng.choice((0x80, 0x80, 0x80, 0xA0, 0x81, 0, rng.getrandbits(8)))
        ox, oy = rng.randrange(-8, 40), rng.randrange(-8, 24)
        mem.append((SCRATCH * 16 + o, struct.pack('<3HHHBBHHHHHHH', x & 0xFFFF, y & 0xFFFF, rng.getrandbits(16), 0, SCRATCH,
                    flags, rng.getrandbits(8), at, SCRATCH, w, h, ox & 0xFFFF, oy & 0xFFFF, 0)
                    + bytes(rng.getrandbits(8) for _ in range(18))))
        objs.append((o, at))
    for o, at in objs:
        src = at if rng.randrange(4) or not objs else rng.choice(objs)[1] + rng.randrange(0, 8)
        mem.append((DGROUP * 16 + o + 0x0C, struct.pack('<HH', src, SCRATCH)))
    return [o for o, _ in objs]


def _tdy_list(mem, objs):
    mem.append((SCRATCH * 16 + _SPR_LIST, b''.join(struct.pack('<HH', o, SCRATCH) for o in objs) + b'\0\0\0\0'))


def g_tdy_list_draw(rng, k, mode=3):
    """sprite_list_draw(list): each object walked, culled against the clip, clipped, blitted into DGROUP;
    1 in 16 a null list"""
    r = base_regs(rng); mem = []
    _tdy_list(mem, _tdy_objects(rng, mem, rng.randrange(0, 5)))
    _bp_args(r, mem, *((0, rng.getrandbits(16)) if rng.randrange(16) == 0 else (_SPR_LIST, SCRATCH)))
    return r, mem + _spr_pages(rng) + [_tdy_clip(rng)] + _spr_cs_vars(rng)


def g_tdy_list_set(rng, k):
    """tdy_spr_list_set: ES:BX = the list (stored in _sprite_list), null or not; 0 offset with a segment
    (SCRATCH+10h:0000h, the same list) is drawn"""
    r, mem = g_tdy_list_draw(rng, k)
    c = rng.randrange(8)
    r['es'], bx = ((0, 0) if c == 0 else (SCRATCH + 0x10, 0) if c == 1 else (SCRATCH, _SPR_LIST))
    setw(r, 'bx', bx)
    return _tdy_ds(r), mem


def g_tdy_walk(rng, k):
    """tdy_spr_list_draw: the list from _sprite_list"""
    r, mem = g_tdy_list_draw(rng, k)
    return _tdy_ds(r), mem + [(DGROUP * 16 + _DG_SPRITE_LIST, struct.pack('<HH', _SPR_LIST, SCRATCH))]


def g_tdy_sprite_draw(rng, k, mode=3):
    """sprite_draw(object): one object at scratch 6600h prepared (image from its table, packed or not) and
    drawn by the Tandy walker; its image pointer at DGROUP:660Ch too"""
    r = base_regs(rng); m = _SprMem(rng)
    m.obj = _TDY_OBJS
    obj = _spr_objects(rng, m, 1, True)[0]
    _spr_work_ptr(rng, m)
    m.mem.append(_spr_flip_table(rng))
    m.mem.append((DGROUP * 16 + obj + 0x0C, struct.pack('<HH', rng.choice((_SPR_IMGS + 0x20 + 0x1E, 0x1100, 0x2000)), SCRATCH)))
    _bp_args(r, m.mem, obj, SCRATCH)
    return r, m.mem + _spr_pages(rng) + [_tdy_clip(rng)] + _spr_cs_vars(rng)


def g_tdy_spr_clip(rng, k):
    """tdy_spr_clip on its own: ES:DI = an object (width, height any), _spr_col/_spr_row and the clip
    edges any words (edges and random): every cut and every reject, rows 100 or more included"""
    r = base_regs(rng); mem = []
    e = lambda: rng.choice((rng.choice(EDGE16), rng.randrange(-40, 200) & 0xFFFF, rng.randrange(0, 200), rng.getrandbits(16)))
    o = _TDY_OBJS
    if k % 3:
        # on the edges: each edge of the clip at the sprite's edge, one off or random (the cut tests
        # differ only there: a sprite that ends on the right edge is cut or not, with the same width)
        d = lambda: rng.choice((-1, 0, 0, 1, 2, rng.randrange(-30, 30)))
        w = rng.choice((0, 1, 2, 3, rng.randrange(0, 200), rng.getrandbits(16)))
        h = rng.choice((0, 1, 98, 99, 100, 101, rng.randrange(0, 120), rng.getrandbits(16)))
        col, row = rng.randrange(-60, 200), rng.randrange(-60, 200)
        left, top = col + d(), row + d()
        right, bottom = col + (w >> 1) + d(), row + h + d()
        clip = [left, e(), top, e(), right, bottom]
        if rng.randrange(4) == 0: clip[rng.choice((0, 2, 4, 5))] = e()
        clip = [v & 0xFFFF for v in clip]; col &= 0xFFFF; row &= 0xFFFF; h &= 0xFFFF
    else:
        w, h = e(), e()
        clip = [e(), e(), e(), e(), e(), e()]
        col, row = e(), e()
    mem.append((SCRATCH * 16 + o, bytes(rng.getrandbits(8) for _ in range(0x10)) + struct.pack('<HH', w, h)))
    mem.append((DGROUP * 16 + _DG_CLIP, struct.pack('<6H', *clip)))
    mem.append((DGROUP * 16 + _DG_SPR_COL, struct.pack('<HH', col, row)))
    mem.append((DGROUP * 16 + 0x6819, bytes(rng.getrandbits(8) for _ in range(8))))
    r['es'] = SCRATCH; setw(r, 'di', o)
    return _tdy_ds(r), mem


def g_tdy_spr_draw(rng, k):
    """tdy_spr_draw on its own: ES:DI = an object, _spr_col/_spr_row inside the clip window (as the
    walker's cull leaves them), cs:blt_x_shift any byte"""
    r = base_regs(rng); mem = []
    o = _tdy_objects(rng, mem, 1)[0]
    clip = _tdy_clip(rng)
    left, _, top, _, right, bottom = struct.unpack('<6H', clip[1])
    w, h = struct.unpack('<HH', next(b for a, b in mem if a == SCRATCH * 16 + o)[0x10:0x14])
    w = max(w, 2); h = max(h, 1)
    mem.append((SCRATCH * 16 + o + 0x10, struct.pack('<HH', w, h)))
    col = rng.randrange(left - (w >> 1) + 1, right)
    row = rng.randrange(top - h + 1, bottom)
    if rng.randrange(2):      # ending on the right or bottom edge, or one off it (cut or not)
        col = min(max(right - (w >> 1) + rng.choice((-1, 0, 1)), left - (w >> 1) + 1), right - 1)
        row = min(max(bottom - h + rng.choice((-1, 0, 1)), top - h + 1), bottom - 1)
    mem += [clip, (DGROUP * 16 + _DG_SPR_COL, struct.pack('<HH', col & 0xFFFF, row & 0xFFFF)),
            _spr_cs(_CS_BLT_X_SHIFT, bytes((rng.choice((0, 4, rng.getrandbits(8))),)))]
    r['es'] = SCRATCH; setw(r, 'di', o)
    return _tdy_ds(r), mem + _spr_cs_vars(rng)


def _tdy_desc(rng):
    """a blit descriptor (BLITD) at SCRATCH:0080h: source in the scratch, destination in the scratch page
    or (1 in 4) B800h with a 160-byte row; widths 0-95; mode 0, or 1-32 for one row; any shift and flags"""
    mode = 0 if rng.randrange(6) else rng.randrange(1, 33)
    w = rng.choice((0, 1, 2, 95, rng.randrange(0, 96)))
    rows = rng.choice((0, 1, 2, rng.randrange(-2, 30), 0x8001, 0xFFFF)) if mode == 0 else rng.choice((1, 1, 1, 0, -1))
    vid = rng.randrange(4) == 0
    dst = (rng.randrange(0, 0x1000), 0xB800) if vid else (_SPR_PAGE0 + rng.randrange(0, 0x1000), SCRATCH)
    dstride = 160 if vid else rng.choice((160, 160, rng.randrange(0, 320), rng.getrandbits(16)))
    sstride = rng.choice((w, w >> 1, rng.randrange(0, 200), rng.getrandbits(16)))
    shift = rng.choice((0, 4, rng.randrange(8), rng.getrandbits(8)))
    desc = struct.pack('<10H4B', _SPR_IMGS + rng.randrange(1, 0x400), SCRATCH, rng.getrandbits(16), rng.getrandbits(16),
                       dst[0], dst[1], sstride, dstride, w, rows & 0xFFFF, rng.getrandbits(8), mode, shift, rng.getrandbits(8))
    return [(SCRATCH * 16 + _SPR_DESC, desc), (SCRATCH * 16 + _SPR_IMGS, bytes(rng.getrandbits(8) for _ in range(0x4000))),
            (SCRATCH * 16 + _SPR_PAGE0, bytes(rng.getrandbits(8) for _ in range(0x2000)))] \
        + ([(0xB800 * 16, bytes(rng.getrandbits(8) for _ in range(0x2000)))] if vid else [])


def g_tdy_blit_desc(rng, k, mode=3):
    """blit_desc_draw: DX:AX = the descriptor; _video_mode read through DS = DX (put at the scratch's 541Dh)"""
    r = base_regs(rng)
    r['edx'] = SCRATCH; r['eax'] = _SPR_DESC
    return r, _tdy_desc(rng) + _spr_cs_vars(rng) + [(SCRATCH * 16 + VIDEO_MODE, struct.pack('<H', mode))]


def g_tdy_blit(rng, k):
    """_tdy_blit on its own: DS:SI = the descriptor"""
    r = base_regs(rng)
    r['ds'] = SCRATCH; setw(r, 'si', _SPR_DESC)
    return r, _tdy_desc(rng) + _spr_cs_vars(rng)


_TDY_FAR = [  # name, offset of the far entry, generator
    ('sprite_bank_fixup', 0x2CED, g_tdy_bank),
    ('blit_desc_draw', 0x2D15, g_tdy_blit_desc),
    ('rect_show', 0x2D43, g_tdy_rect_show),
    ('sprite_list_draw', 0x2D6D, g_tdy_list_draw),
    ('clip_rect_set', 0x2DA8, g_tdy_clip_set),
    ('sprite_draw', 0x31B7, g_tdy_sprite_draw),
]
_TDY_NEAR = [  # name, offset, generator (DS = DGROUP unless the routine takes it), what
    ('rect_show', 0x25E6, lambda rng, k: (lambda r, m: (_tdy_ds(r), m))(*g_tdy_rect_show(rng, k)), 'tdy_rect_show: B800h'),
    ('image_fixup', 0x266A, g_tdy_image_fixup, 'tdy_image_fixup: the planes of one image converted'),
    ('bank_fixup', 0x27F2, lambda rng, k: (lambda r, m: (_tdy_ds(r), m))(*g_tdy_bank(rng, k)), 'tdy_bank_fixup: a bank'),
    ('clip_rect_set', 0x283D, lambda rng, k: (lambda r, m: (_tdy_ds(r), m))(*g_tdy_clip_set(rng, k)), 'tdy_clip_rect_set'),
    ('list_draw', 0x286B, lambda rng, k: (lambda r, m: (_tdy_ds(r), m))(*g_tdy_list_draw(rng, k)), 'tdy_list_draw'),
    ('spr_list_set', 0x2876, g_tdy_list_set, 'tdy_spr_list_set: ES:BX'),
    ('spr_list_draw', 0x288A, g_tdy_walk, 'tdy_spr_list_draw: the walker'),
    ('spr_clip', 0x2975, g_tdy_spr_clip, 'tdy_spr_clip: every cut and reject, AX and the flags'),
    ('spr_draw', 0x2A59, g_tdy_spr_draw, 'tdy_spr_draw: one object clipped and blitted'),
    ('blit', 0x2AF0, g_tdy_blit, '_tdy_blit: the descriptor, the patched handler jump'),
]
TARGETS += [T('sprtdy_far_%s' % n, SPR, off, 'far', _moded(g, 3), port='farmode3', regs=_SREGS, flags=(), stack=True,
              ports=True, what='%s, video mode 3 (Tandy)' % n) for n, off, g in _TDY_FAR] + \
           [T('sprtdy_%s' % n, SPR, off, 'near', g, regs=_SREGS, stack=True, ports=True, what=w)
            for n, off, g, w in _TDY_NEAR]


# ---- SPRITES EGA blit ----
# _ega_blit (0CECh:10E1h) called directly, near, DS:SI = a blit descriptor (BLITD) at SCRATCH:0080h: the
# source in the scratch from 1000h (random bytes), the destination in the scratch too (a page at 8000h
# and on, or near the segment's end: SI wraps to 0000h), spr_mode_byte random (bit 40h: the other plane
# order). Blit mode 0 (four bytes a column, the 40 eblt_col_N) over every width 0..40 and every shift
# 0-7 in turn; mode 1 (two bytes a column, the 27 eblt_m1_col_N) over every width 0..27. The "mix" cases
# are widths that index past their table into the other one (mode 0, 41..68: eblt_m1_col_handlers;
# mode 1, FFD7h..FFFFh: eblt_col_handlers), which the original runs too: one mode's row entry and step,
# the other's column code. Row counts 0, 1, a few, many, negative (none drawn); clip bytes with bits 0
# (no byte after the row) and 1 (the carry from the column before) in every combination; source and
# destination strides equal to the width, larger, smaller (a negative row step). Compared: registers,
# flags, the code block (blt_* cs: variables, eblt_mapmask_*, the patched jump at 25E2h), the scratch,
# the port writes in order and the stack below SP (the column code's pushes).
_EBLT_SHIFTS = 8


def g_ega_blit(rng, k, bm, mix=False):
    r = base_regs(rng)
    if mix:
        w = (41 + k % 28) if bm == 0 else (0x10000 - 41 + k % 41)
    else:
        n = 41 if bm == 0 else 28
        w = k % n if k < n * _EBLT_SHIFTS else rng.choice((0, 1, 2, n - 1, rng.randrange(n)))
    shift = (k // (41 if bm == 0 else 28)) % _EBLT_SHIFTS if k < 400 else rng.randrange(_EBLT_SHIFTS)
    rows = rng.choice((0, 1, 2, rng.randrange(3, 12), rng.randrange(12, 60), -1, -5, 0x8001, 0xFFFF))
    wl = w if w < 0x8000 else w - 0x10000
    sstride = rng.choice((wl, wl + rng.randrange(1, 9), rng.randrange(0, 48), wl - rng.randrange(1, 4))) & 0xFFFF
    dstride = rng.choice((40, 40, wl, wl + rng.randrange(1, 40), rng.randrange(0, 80), wl - rng.randrange(1, 4))) & 0xFFFF
    src = 0x2000 + rng.randrange(0, 0x800)
    dst = rng.choice((0x8000 + rng.randrange(0, 0x1000), 0x8000 + rng.randrange(0, 0x1000), 0x10000 - rng.randrange(1, 0x60)))
    clip = rng.choice((0, 1, 2, 3, rng.getrandbits(8)))
    desc = struct.pack('<10H4B', src, SCRATCH, rng.getrandbits(16), rng.getrandbits(16), dst & 0xFFFF, SCRATCH,
                       sstride, dstride, w, rows & 0xFFFF, rng.getrandbits(8), bm, shift, clip)
    r['ds'] = SCRATCH
    r['esi'] = (r['esi'] & ~0xFFFF) | _SPR_DESC
    mem = [(SCRATCH * 16 + _SPR_DESC, desc),
           (SCRATCH * 16 + 0x0100, bytes(rng.getrandbits(8) for _ in range(0x7F00))),
           (SCRATCH * 16 + 0x8000, bytes(rng.getrandbits(8) for _ in range(0x2000))),
           (SCRATCH * 16 + 0xF000, bytes(rng.getrandbits(8) for _ in range(0x1000))),
           _spr_cs(_CS_SPR_MODE_BYTE, bytes((rng.getrandbits(8),)))]
    return r, mem


def _eblt_gen(bm, mix=False):
    def g(rng, k):
        return g_ega_blit(rng, k, bm, mix)
    return g


TARGETS += [
    T('sprites_ega_blit_m0', SPR, 0x10E1, 'near', _eblt_gen(0), regs=_SREGS, ports=True, stack=True,
      what='_ega_blit, blit mode 0: widths 0..40, shifts 0-7, clip bits, plane orders, row counts and strides'),
    T('sprites_ega_blit_m1', SPR, 0x10E1, 'near', _eblt_gen(1), regs=_SREGS, ports=True, stack=True,
      what='_ega_blit, blit mode 1: widths 0..27, row counts and strides'),
    T('sprites_ega_blit_mix', SPR, 0x10E1, 'near', _eblt_gen(0, True), regs=_SREGS, ports=True, stack=True,
      what='_ega_blit, mode 0 widths 41..68: the handler from eblt_m1_col_handlers'),
    T('sprites_ega_blit_mix1', SPR, 0x10E1, 'near', _eblt_gen(1, True), regs=_SREGS, ports=True, stack=True,
      what='_ega_blit, mode 1 widths FFD7h..FFFFh: the handler from eblt_col_handlers'),
]


# ---- one targets file per part: tools/fuzz/parts/*.py, in name order, each run in this
# file's namespace (T, the helpers and constants above; it adds to TARGETS and REGIONS). An agent
# writes its own part's file, so merging no longer edits this one (an earlier pass's merges each lost a
# bracket or put a block inside a function here).
# A part that rebinds a name already defined (another part's helper, or this file's) is refused:
# the parts share one namespace (two parts' _spk_state, the later one won).
for _part in sorted(glob.glob(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'parts', '*.py'))):
    _before = {k: v for k, v in globals().items() if k not in ('TARGETS', 'REGIONS')}
    with open(_part) as _f:
        exec(compile(_f.read(), _part, 'exec'))
    _clash = sorted(k for k, v in _before.items() if k in globals() and globals()[k] is not v and not k.startswith('_part') and k not in ('_f', '_before'))
    if _clash:
        raise SystemExit(f'fuzz_targets.py: {os.path.basename(_part)} rebinds {", ".join(_clash)}: prefix its own names')
