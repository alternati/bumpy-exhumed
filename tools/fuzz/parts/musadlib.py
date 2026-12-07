# MUSIC's AdLib (OPL2) driver (src/port/sys/musadlib.c): every routine of MUSIC.ASM's AdLib
# part, 8B2Ah-9240h and 9241h-927Bh. Run in fuzz_targets.py's namespace (T, base_regs, _near_args,
# SCRATCH, STACK, DGROUP, LOAD, _SREGS, _TRACKS, _TEXT0, _midi_bytes, struct ...).
#
# Every OUT (388h register, 389h value) and every IN (the status reads adlib_write makes as its delay,
# adlib_status's) is compared in order; the stack below SP too (the return addresses, the saved
# registers and the flags adlib_write's pushf leaves there). The patch bank is in the scratch segment:
# DGROUP's adlib_bank_off/seg (5580h/5582h) point at it, its header words +0Ch (the 12-byte entry list)
# and +10h (the 30-byte patches) random, and the whole segment random bytes, half of them 0, so that the
# entry a program picks and the patch an index picks land anywhere in it (patch[0] zero: melodic, else
# percussion; the flag bytes zero and nonzero).
_AD_PRESENT, _AD_BANK = 0x557E, 0x5580
_AD_STATUS = 0x388
_AD_SFX_BUF = 0x9272


# The flags: every target compares CF, ZF, SF, OF, DF at the end (the C computes the flags of each
# instruction; the translation, which skips the flags nothing tests, passed these targets with only ZF
# of detect and probe, the flags of adlib_write and the two skips compared).
# The flags adlib_write's pushf leaves on the stack are not compared: the port's asm_flags() gives the
# reserved bits and IF as 7202h (the CPU in Unicorn: 0002h, IF clear), and the translation does not
# compute the flags of an instruction whose flags nothing tests (`and al,0C0h` before a write). Each
# target ignores the words where the last pushf of adlib_write to stay there lands, as offsets below the
# entry SP (FDFEh, the return address the harness pushes): a call to adlib_write at stack depth d puts
# its flags at d + 4; later pushes overwrite some (found by running the translation without the ignores:
# exactly these words differ, in every case, as the high byte is always 72h against 00h or 08h).
_AD_SP = 0xFDFE


def _flag_slots(*below):
    return [(STACK * 16 + _AD_SP - b, STACK * 16 + _AD_SP - b + 2) for b in below]


def _ad_bytes(rng, n):
    return bytes(0 if rng.random() < 0.5 else rng.getrandbits(8) for _ in range(n))


def _ad_bank(rng):
    """the whole scratch segment a patch bank: (memory, bank offset)"""
    off = rng.choice((0, 0, 0x100, rng.randrange(0, 0x10000), 0xFFF8))
    seg = bytearray(_ad_bytes(rng, 0x10000))
    for w, v in ((0x0C, rng.choice((0x20, 0x100, rng.getrandbits(16)))),
                 (0x10, rng.choice((0x400, 0x1000, rng.getrandbits(16))))):
        for i in range(2):
            seg[(off + w + i) & 0xFFFF] = (v >> 8 * i) & 0xFF
    return [(SCRATCH * 16, bytes(seg)), (DGROUP * 16 + _AD_BANK, struct.pack('<HH', off, SCRATCH))]


def _ad_shadow(rng):
    """the register shadow (cs:80CCh, 256 bytes): random, as play leaves it"""
    return [(_TEXT0 + 0x80CC, bytes(rng.getrandbits(8) for _ in range(0x100)))]


def _ad_voice(rng):
    return rng.choice((rng.randrange(0, 9), rng.randrange(0, 9), rng.randrange(0, 9), 9, rng.randrange(0, 0x100)))


def _ad_program(rng):
    return rng.choice((rng.randrange(0, 0x80), rng.randrange(0, 0x100), 0, 0xFF))


# the probe's reads of 388h: adlib_write makes 6 + 35 per write; reads 82 (the first status) and 364
# (the second, after the 199 of the delay loop) are the two it tests. fuzzhost takes 256 answers a port
# (IN_VALUES), the last one repeated: the second status is the 256th answer, which every read from the
# 256th on gives (the delay loop's last reads, the second status, the writes after it)
_PROBE_FIRST, _PROBE_READS = 82, 256


def _probe_ins(rng, k):
    """status answers: a probe that passes (first & E0h = 0, second & E0h = C0h) or fails by its first
    status, its second, both; or no script at all (every read 0: fails)"""
    mode = k % 5
    if mode == 4:
        return None
    seq = [rng.getrandbits(8) for _ in range(_PROBE_READS - 1)]
    first = rng.randrange(0, 0x20) if mode in (0, 2) else (rng.randrange(1, 8) << 5 | rng.randrange(0, 0x20))
    second = (0xC0 | rng.randrange(0, 0x20)) if mode in (0, 1) else \
        rng.choice([v << 5 for v in range(8) if v != 6]) | rng.randrange(0, 0x20)
    seq[_PROBE_FIRST] = first
    seq.append(second)
    return seq


def g_ad_probe(rng, k):
    r, mem = _near_args(rng)
    r['ds'] = rng.choice((DGROUP, SCRATCH))
    ins = _probe_ins(rng, k)
    if ins: r['ins'] = {_AD_STATUS: ins}
    return r, mem + _ad_shadow(rng)


def g_ad_detect(rng, k):
    r, mem = _near_args(rng)       # DS = DGROUP: adlib_present
    ins = _probe_ins(rng, k)
    if ins: r['ins'] = {_AD_STATUS: ins}
    return r, mem + _ad_shadow(rng) + [(DGROUP * 16 + _AD_PRESENT, struct.pack('<H', rng.getrandbits(16)))]


def g_ad_plain(rng, k):
    """reset, notes_off, status, write: random registers, the shadow, random status answers"""
    r, mem = _near_args(rng)
    r['ds'] = rng.choice((DGROUP, SCRATCH, rng.getrandbits(16)))
    if k & 1: r['ins'] = {_AD_STATUS: [rng.getrandbits(8) for _ in range(rng.randrange(1, 64))]}
    return r, mem + _ad_shadow(rng)


def g_ad_write(rng, k):
    r, mem = g_ad_plain(rng, k)
    r['ds'] = rng.choice((DGROUP, SCRATCH))
    return r, mem


def g_ad_program(rng, k):
    """adlib_program: al = program, ah = voice"""
    r, mem = _near_args(rng)
    r['ds'] = rng.choice((DGROUP, SCRATCH, rng.getrandbits(16)))
    r['eax'] = (r['eax'] & ~0xFFFF) | _ad_voice(rng) << 8 | _ad_program(rng)
    return r, mem + _ad_shadow(rng) + _ad_bank(rng)


def g_ad_bank_patch(rng, k):
    """adlib_bank_patch: bx = program (a word: bx * 12 wraps), ah = voice"""
    r, mem = g_ad_program(rng, k)
    r['ebx'] = (r['ebx'] & ~0xFFFF) | rng.choice((_ad_program(rng), _ad_program(rng), rng.getrandbits(16)))
    return r, mem


def g_ad_load_patch(rng, k):
    """adlib_load_patch: ds:[bx+di] the patch (bx any word), al = voice, ah anything"""
    r, mem = _near_args(rng)
    r['ds'] = SCRATCH
    r['eax'] = (r['eax'] & ~0xFF) | _ad_voice(rng)
    if rng.random() < 0.5: r['ebx'] &= ~0xFFFF
    r['edi'] = (r['edi'] & ~0xFFFF) | rng.choice((0, 0x100, 0xFFF0, rng.getrandbits(16)))
    pat = bytearray(_ad_bytes(rng, 0x10000))
    p = ((r['ebx'] & 0xFFFF) + (r['edi'] & 0xFFFF)) & 0xFFFF
    pat[p] = rng.choice((0, 0, rng.randrange(1, 0x100)))
    return r, mem + _ad_shadow(rng) + [(SCRATCH * 16, bytes(pat))]


def _ad_note_val(rng):
    """notes 0-95 (the tables), 96-127 and up to FFh (past them: octavetab runs into semitonetab, semitonetab
    into the DGROUP bytes after it). adlib_note takes the note as a word, but a word past FFh reads DGROUP
    anywhere (55B4h + note), and where the port has a C object there (rnd_value at 5676h, the game's
    variables below 5000h) its bytes are the port's, not the image's: not modelled, as play gives bytes"""
    return rng.choice((rng.randrange(0, 0x60), rng.randrange(0, 0x80), rng.randrange(0x60, 0x100),
                       rng.randrange(0, 12)))


def g_ad_note(rng, k):
    """adlib_note(voice, note, velocity, key-on) pushed in that order: voices 0-8 and beyond, notes 0..127,
    beyond the 96-entry tables and any word, velocities, key on (20h), off (0), any; dh is read unset"""
    voice = rng.choice((rng.randrange(0, 9), rng.randrange(0, 10), rng.getrandbits(16)))
    vel = rng.choice((0, rng.randrange(1, 0x80), 0x7F, rng.getrandbits(16)))
    key = rng.choice((0, 0x20, 0x20, rng.getrandbits(16)))
    r, mem = _near_args(rng, key, vel, _ad_note_val(rng), voice)
    r['ds'] = rng.choice((DGROUP, SCRATCH, rng.getrandbits(16)))
    if k & 1: r['edx'] &= ~0xFFFF
    return r, mem + _ad_shadow(rng)


def g_ad_skip(rng, k):
    """escape / sysex: a length byte at ds:si, si anywhere (the add wraps)"""
    r, mem = _near_args(rng)
    r['ds'] = SCRATCH
    si = rng.choice((0x100, rng.getrandbits(16), 0xFFFF, 0xFF80))
    r['esi'] = (r['esi'] & ~0xFFFF) | si
    return r, mem + [(SCRATCH * 16 + si, bytes([rng.getrandbits(8)]))]


def _ad_ev_data(rng, r):
    r['ds'] = SCRATCH
    si = rng.choice((0x100, 0x100, 0xFFFF, rng.getrandbits(16)))
    r['esi'] = (r['esi'] & ~0xFFFF) | si
    d = bytes([_ad_note_val(rng) & 0xFF, rng.choice((0, 0, rng.randrange(1, 0x80), rng.getrandbits(8)))])
    return [(SCRATCH * 16 + si, d[:1]), (SCRATCH * 16 + ((si + 1) & 0xFFFF), d[1:])]


def g_ad_ev_note_on(rng, k):
    """adlib_ev_note_on: al = status or channel (its low nibble the voice), ds:si -> note, velocity (0 = key off)"""
    r, mem = _near_args(rng)
    r['eax'] = (r['eax'] & ~0xFF) | rng.choice((0x90 | rng.randrange(9), rng.randrange(16), rng.getrandbits(8)))
    if k & 1: r['edx'] &= ~0xFFFF
    return r, mem + _ad_shadow(rng) + _ad_ev_data(rng, r)


def g_ad_ev_program(rng, k):
    """adlib_ev_program: al's low nibble the voice, [si] the program, a bank in the scratch segment"""
    r, mem = _near_args(rng)
    r['eax'] = (r['eax'] & ~0xFF) | rng.choice((0xC0 | rng.randrange(9), rng.getrandbits(8)))
    bank = _ad_bank(rng)
    ev = _ad_ev_data(rng, r)
    return r, mem + _ad_shadow(rng) + bank + ev


def g_ad_ev_channel(rng, k):
    """adlib_ev_channel with a bank: Cx, 9x (velocity 0 too), 8x, the others; channels 0-15, channel 0 with
    the track's prefix (any byte)"""
    r, mem = _near_args(rng)
    kind = rng.choice((0x80, 0x90, 0x90, 0xC0, 0xC0, rng.randrange(0x80, 0xF0) & 0xF0))
    ch = rng.choice((0, 0, rng.randrange(9), rng.randrange(16)))
    r['eax'] = (r['eax'] & ~0xFF) | kind | ch
    t = rng.randrange(16); r['ebx'] = (r['ebx'] & ~0xFFFF) | (_TRACKS + 4 * t)
    if k & 1: r['edx'] &= ~0xFFFF
    prefix = rng.choice((0, rng.randrange(16), rng.getrandbits(8)))
    bank = _ad_bank(rng)
    ev = _ad_ev_data(rng, r)
    return r, mem + _ad_shadow(rng) + bank + ev + [(_TEXT0 + _TRACKS + 0x80 + 4 * t, bytes([prefix]))]


def g_ad_sfx(rng, k):
    """adlib_sfx(patch, note, velocity): stack words, a bank in the scratch segment"""
    r, mem = _near_args(rng, rng.choice((_ad_program(rng), rng.getrandbits(16))), _ad_note_val(rng),
                        rng.choice((0, rng.randrange(1, 0x80), rng.getrandbits(16))))
    r['ds'] = rng.choice((DGROUP, SCRATCH))
    if k & 1: r['edx'] &= ~0xFFFF
    return r, mem + _ad_shadow(rng) + _ad_bank(rng) + [(_TEXT0 + _AD_SFX_BUF, bytes(rng.getrandbits(8) for _ in range(10)))]


TARGETS += [
    T('adlib_detect', 0x0000, 0x8B2A, 'near', g_ad_detect, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(8, 16),
      what='the probe passing (then the reset) or failing each way: adlib_present, AX, ZF'),
    T('adlib_probe', 0x0000, 0x8FB6, 'near', g_ad_probe, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(14),
      what='the timer test, its status answers scripted: passes, fails by the first status, the second, both'),
    T('adlib_reset', 0x0000, 0x8EEB, 'near', g_ad_plain, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(6),
      what='the OPL2 reset: 18 levels, 01h-3Fh, 60h-F5h, 04h, BDh: the shadow and the port writes'),
    T('adlib_status', 0x0000, 0x9056, 'near', g_ad_plain, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True,
      what='one status read into AL'),
    T('adlib_write_st', 0x0000, 0x9007, 'near', g_ad_write, regs=_SREGS, ports=True, stack=True, ignore=_flag_slots(2),
      what='an OPL2 register write with scripted status reads: registers, flags, the stack (pushf) kept'),
    T('adlib_program', 0x0000, 0x8B6B, 'near', g_ad_program, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(40),
      what='program al on voice ah from a random bank: all registers kept'),
    T('adlib_bank_patch', 0x0000, 0x8B81, 'near', g_ad_bank_patch, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(24),
      what='program bx (any word) on voice ah from a random bank: AX, BX, CX lost as the original leaves them'),
    T('adlib_load_patch', 0x0000, 0x8BC8, 'near', g_ad_load_patch, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(14),
      what='a 30-byte patch at ds:[bx+di] on voice al: melodic and percussion, flag bytes zero and not'),
    T('adlib_note', 0x0000, 0x905D, 'near', g_ad_note, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(14),
      what='a voice\'s level, pitch and key: voices 0-9 and any, notes in and past the tables, key on/off'),
    T('adlib_notes_off', 0x0000, 0x8E2F, 'near', g_ad_plain, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(26),
      what='voices 1-9 keyed off (voice 9 past adlib_op_ofs)'),
    T('adlib_ev_escape', 0x0000, 0x8E48, 'near', g_ad_skip, regs=_SREGS, ports=True, stack=True,
      what='an F7 event skipped: SI past it, the flags of the add'),
    T('adlib_ev_sysex', 0x0000, 0x8E50, 'near', g_ad_skip, regs=_SREGS, ports=True, stack=True,
      what='an F0 event skipped: SI past it, the flags of the add'),
    T('adlib_ev_note_on', 0x0000, 0x8EA3, 'near', g_ad_ev_note_on, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(36),
      what='a 9x event: voice from al, note and velocity at ds:si (velocity 0: key off)'),
    T('adlib_ev_program', 0x0000, 0x8E93, 'near', g_ad_ev_program, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(42),
      what='a Cx event: the program byte at ds:si on voice al & 0Fh from a random bank'),
    T('adlib_ev_channel_bank', 0x0000, 0x8E58, 'near', g_ad_ev_channel, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(10, 42, 48),
      what='a channel event with a bank: Cx, 9x, 8x and the rest; channels 0-15, channel 0 with the track prefix'),
    T('adlib_sfx', 0x0000, 0x9241, 'near', g_ad_sfx, regs=_SREGS, flags=ALLFLAGS, ports=True, stack=True, ignore=_flag_slots(44),
      what='adlib_sfx(patch, note, velocity): the bank patch on voice 1, the note through cs:sfx_note_buf'),
]
