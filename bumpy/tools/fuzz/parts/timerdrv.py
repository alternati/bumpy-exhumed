# TIMER, the 500 Hz timer driver (sys/timerdrv.c): every routine of TIMER.ASM the fuzz host can
# run to its end, in fuzz_targets.py's namespace (T, base_regs, _near_args, SCRATCH, STACK, DGROUP, _TEXT0,
# _SREGS, struct ...). Every target compares the registers, all the flags, the memory below SP
# (stack=True: the pushes and the return addresses of the internal calls), the port writes and reads in
# order, DGROUP (the channel table, the counters, the timeout slots, the driver's variables) and _TEXT's
# code block (the int 8 handler's cs: save area).
#
# An earlier pass proved the int 21h paths and the interrupt frames against the translation only (port against
# port), as neither side could run them to the end. Now they run against DOS (the targets after
# "the int 21h paths" below): int 21h's set and get vector are modelled on the vector table on both sides
# (fuzz_targets.py's DOS_INTS, x86/dgwin.c's asm_int), the kind 'int' enters a handler as an interrupt,
# the runtime counts an iret's flags, and timerdrv.c follows the int 8 chain into its trampolines.
# Not seen here: the flags a timeout handler is entered with (the cmp's: tick_counters_tick's
# handlers below set their own before anything reads them).
_TD_CHANNELS = 0x549C           # 6 channels x 8 bytes: rate, accumulator, handler seg, handler off
_TD_OLD_INT8 = 0x54D0
_TD_INSTALLED = 0x54D4
_TD_COUNTERS = 0x54F6           # 16 words
_TD_TIMEOUTS = 0x5516           # 4 slots x 8 bytes: count (FFFFh off), limit, far handler
_TD_TEXT = LOAD                 # _TEXT as the program is loaded (handler segments)


def _td_w(rng):
    return rng.choice((0, 1, 0x7FFF, 0x8000, 0xFFFF, 0xFFFE, rng.getrandbits(16), rng.getrandbits(16)))


def _td_dg(off, data):
    return (DGROUP * 16 + off, bytes(data))


def _td_tables(rng):
    """the channel table, the counters and the timeout slots: random, as play leaves them"""
    chans = b''.join(struct.pack('<4H', rng.choice((0, rng.randrange(0, 500), _td_w(rng))),
                                 rng.choice((0, rng.randrange(0, 500), _td_w(rng))),
                                 rng.choice((_TD_TEXT, _td_w(rng))), _td_w(rng)) for _ in range(6))
    counters = b''.join(struct.pack('<H', _td_w(rng)) for _ in range(16))
    slots = b''.join(struct.pack('<4H', rng.choice((0xFFFF, _td_w(rng))), _td_w(rng), _td_w(rng), _td_w(rng))
                     for _ in range(4))
    return [_td_dg(_TD_CHANNELS, chans), _td_dg(_TD_COUNTERS, counters), _td_dg(_TD_TIMEOUTS, slots)]


def _td_vars(rng):
    """the driver's own variables (old vectors, installed, depth, divisors) and the cs: save area"""
    return [_td_dg(_TD_OLD_INT8, bytes(rng.getrandbits(8) for _ in range(14))),
            (_TEXT0 + 0x7CCE, bytes(rng.getrandbits(8) for _ in range(16)))]


def _td_installed(rng, on):
    return _td_dg(_TD_INSTALLED, bytes([rng.randrange(1, 256) if on else 0]))


def _td_args(rng, *words):
    r, mem = _near_args(rng, *words)
    return r, mem + _td_tables(rng) + _td_vars(rng)


def _td_reg(r, name, v):
    e = {'ax': 'eax', 'bx': 'ebx', 'cx': 'ecx', 'dx': 'edx'}[name]
    r[e] = (r[e] & ~0xFFFF) | (v & 0xFFFF)


def _td_chan(rng):
    return rng.choice((-1, 0, 1, 2, 3, 4, rng.randrange(0, 4), rng.randrange(0, 4), rng.getrandbits(16))) & 0xFFFF


def _td_rate(rng):
    return rng.choice((-1, 0, 1, 50, 499, 500, rng.randrange(0, 500), rng.randrange(0, 500), rng.getrandbits(16))) & 0xFFFF


# ---- the install, the remove, the int 8 replacement: the paths with no int 21h -------------------
def g_timerdrv_installed(rng, k):
    """timer_install when installed already: AX = the flag byte (any nonzero); timer_remove and
    tick_int8_replace when not installed: nothing done"""
    r, mem = _td_args(rng, *(_td_w(rng) for _ in range(4)))
    return r, mem + [_td_installed(rng, True)]


def g_timerdrv_not_installed(rng, k):
    r, mem = _td_args(rng, *(_td_w(rng) for _ in range(4)))
    r['ds'] = rng.choice((DGROUP, DGROUP, SCRATCH))     # tick_int8_replace loads DGROUP itself
    return r, mem + [_td_installed(rng, False)]


def g_timerdrv_remove_not(rng, k):
    r, mem = _td_args(rng)
    return r, mem + [_td_installed(rng, False)]


# ---- the channels -----------------------------------------------------------------------------
def g_timerdrv_chan_start_c(rng, k):
    """_timer_chan_start(channel, rate, far handler)"""
    return _td_args(rng, _td_chan(rng), _td_rate(rng), _td_w(rng), rng.choice((_TD_TEXT, _td_w(rng))))


def g_timerdrv_chan_start(rng, k):
    """_tick_chan_start: BX channel, AX rate, DX:CX handler"""
    r, mem = _td_args(rng)
    _td_reg(r, 'bx', _td_chan(rng)); _td_reg(r, 'ax', _td_rate(rng))
    _td_reg(r, 'dx', rng.choice((_TD_TEXT, _td_w(rng)))); _td_reg(r, 'cx', _td_w(rng))
    return r, mem


def g_timerdrv_chan_stop_c(rng, k):
    return _td_args(rng, _td_chan(rng))


def g_timerdrv_chan_stop(rng, k):
    r, mem = _td_args(rng)
    _td_reg(r, 'ax', _td_chan(rng))
    return r, mem


def g_timerdrv_chan_rate(rng, k):
    return _td_args(rng, _td_chan(rng))


def g_timerdrv_slot_set(rng, k):
    """_tick_slot_set: BX 0-5 mostly, and any channel whose 8 bytes stay in TIMER's own DGROUP bytes
    (5492h-5535h: -1..18); the rest of DGROUP is the C's objects in the port, outside the fuzz region"""
    r, mem = _td_args(rng)
    bx = rng.choice((0, 1, 2, 3, 4, 5, rng.randrange(0, 6), rng.randrange(-1, 19))) & 0xFFFF
    _td_reg(r, 'bx', bx); _td_reg(r, 'ax', _td_rate(rng))
    _td_reg(r, 'dx', rng.choice((_TD_TEXT, _td_w(rng)))); _td_reg(r, 'cx', _td_w(rng))
    return r, mem


# ---- channel 1's handler: the counters and the timeout slots ----------------------------------
_TD_HANDLERS = (0x7E80, 0x7E80, 0x7E80, 0x95B5)   # tick_counters_tick itself (it recurses; the slot that
                                                  # fires is disarmed first), SPEAKER's noise_isr


def g_timerdrv_counters_tick(rng, k):
    """tick_counters_tick (far): the 16 counters, the 4 slots off (FFFFh), counting below, at or past
    their limit (a signed compare of the count before the increment), each firing a far handler that
    returns: tick_counters_tick again, or SPEAKER's noise_isr (port 61h read and written)"""
    r = base_regs(rng); r['ds'] = DGROUP
    mem = _td_tables(rng) + _td_vars(rng)
    slots = []
    for _ in range(4):
        lim = _td_w(rng)
        cnt = rng.choice((0xFFFF, 0xFFFF, (lim - 1) & 0xFFFF, lim, (lim + 1) & 0xFFFF,
                          (lim - rng.randrange(1, 5)) & 0xFFFF, _td_w(rng)))
        if rng.random() < 0.15: lim, cnt = rng.choice(((0x7FFF, 0x7FFF), (0x7FFF, 0x8000), (0x8000, 0x7FFF), (0, 0xFFFE)))
        slots.append(struct.pack('<4H', cnt, lim, rng.choice(_TD_HANDLERS), _TD_TEXT))
    mem.append(_td_dg(_TD_TIMEOUTS, b''.join(slots)))
    mem.append(_td_dg(0x683E, struct.pack('<H', rng.choice((0, 0, 1)))))   # _snd_disabled, for noise_isr
    r['ins'] = {0x61: [rng.getrandbits(8)]}
    return r, mem


# ---- the counters, the waits, the timeouts ----------------------------------------------------
def g_timerdrv_counter_set(rng, k):
    r, mem = _td_args(rng, rng.choice((-1, 0, 1, 13, 14, rng.randrange(0, 14), rng.getrandbits(16))) & 0xFFFF, _td_w(rng))
    return r, mem


def g_timerdrv_counter_get(rng, k):
    return _td_args(rng, rng.choice((-1, 0, 1, 13, 14, rng.randrange(0, 14), rng.getrandbits(16))) & 0xFFFF)


def g_timerdrv_tick_sync(rng, k):
    """_tick_sync(n): counter 0 already above n (unsigned), so the wait ends at once (in the port the
    counter moves only when sys/timer.c ticks)"""
    n = rng.choice((0, 1, 0x7FFF, 0x8000, 0xFFFE, rng.getrandbits(16) & 0xFFFE))
    c0 = rng.choice((n + 1, 0xFFFF, rng.randrange(n + 1, 0x10000)))
    r, mem = _td_args(rng, n)
    return r, mem + [_td_dg(_TD_COUNTERS, struct.pack('<H', c0))]


def g_timerdrv_tick_delay(rng, k):
    """_tick_delay(n): counter 1 cleared, the wait (n > counter 1, signed) ends at once: n <= 0"""
    return _td_args(rng, rng.choice((0, 0, 0xFFFF, 0x8000, rng.randrange(0x8000, 0x10000))))


def g_timerdrv_timeout_set(rng, k):
    return _td_args(rng, _td_chan(rng), _td_w(rng), _td_w(rng), _td_w(rng))


def g_timerdrv_timeout_cancel(rng, k):
    return _td_args(rng, _td_chan(rng))


# ---- the PIT --------------------------------------------------------------------------------------
def g_timerdrv_plain(rng, k):
    r, mem = _td_args(rng)
    _td_reg(r, 'ax', _td_w(rng))
    return r, mem


def g_timerdrv_pit_measure(rng, k):
    """_pit_measure: port 40h's answers scripted, low then high byte, 25 counted reads; a high byte
    below the last kept one is read again uncounted. The last answer FFh (repeated) ends any run."""
    r, mem = _td_args(rng)
    seq = []
    hi = rng.getrandbits(8)
    for _ in range(rng.choice((0, 1, 5, 25, 26, rng.randrange(0, 80)))):
        lo = rng.choice((rng.getrandbits(8), 0, 0xFF))
        style = rng.random()
        if style < 0.4: hi = (hi - rng.randrange(0, 3)) & 0xFF      # counting down, wrapping
        elif style < 0.6: hi = (hi + rng.randrange(0, 3)) & 0xFF
        elif style < 0.8: pass
        else: hi = rng.getrandbits(8)
        seq += [lo, hi]
    if rng.random() < 0.5 and seq: seq = seq[:-1]                  # end on a low byte
    seq.append(0xFF)
    r['ins'] = {0x40: seq}
    return r, mem



# ---- the int 21h paths and the interrupt frames, against DOS ----------------------------
# fuzz_targets.py's DOS_INTS has fuzzasm's DOS side do int 21h's set and get vector on the vector table
# at linear 0 as DOS does, and the port's asm_int does the same on its SEG0 (both compared: the IVT
# region); the kind 'int' enters a routine as an interrupt (the flags, then RET_CS:RET_IP), and it ends
# at RET_CS:RET_IP by its iret or its retf. The flags of these cases are a pushf's own form (bits 12-14,
# IF; no TF), as the port's asm_flags() gives them, so the words pushf leaves on the stack match; PF and
# AF random since an earlier pass (the runtime keeps both: Exhume); int8_depth is 0 (as between ticks), so the trampoline's inc leaves PF and AF clear, and the
# installed flag is 1 (the and al,al before tick_int8_replace's pushf: odd parity).
_TD_INT8 = 0x7C02
_TD_CHAIN_OLD_INT8 = 0x7E7A
_TD_COUNTERS_TICK = 0x7E80
_TD_INT0F = 0x8086
_TD_DEPTH = 0x54D5


def _timerdrv_flags(rng):
    return 0x7202 | rng.choice((0, 1)) | rng.choice((0, 0x40)) | rng.choice((0, 0x80)) | rng.choice((0, 0x800)) \
        | (0x400 if rng.random() < 0.1 else 0) | rng.choice((0, 4)) | rng.choice((0, 0x10))


def _timerdrv_ivt(rng):
    """the vectors of int 8 and int 0Fh, and a few others, random"""
    v = lambda: struct.pack('<HH', _td_w(rng), rng.choice((_TD_TEXT, _td_w(rng))))
    return [(0x20, v()), (0x3C, v())] + [(rng.randrange(0, 256) * 4, v()) for _ in range(rng.randrange(0, 4))]


def _timerdrv_pit_answers(rng):
    """port 40h's answers for _pit_measure (as g_timerdrv_pit_measure scripts them)"""
    seq, hi = [], rng.getrandbits(8)
    for _ in range(rng.choice((0, 1, 25, 26, rng.randrange(0, 60)))):
        hi = rng.choice(((hi - rng.randrange(0, 3)) & 0xFF, hi, rng.getrandbits(8)))
        seq += [rng.choice((rng.getrandbits(8), 0, 0xFF)), hi]
    return seq + [0xFF]                                  # the last answer, repeated, ends the measure


def _timerdrv_old_int8(handler):
    return _td_dg(_TD_OLD_INT8, struct.pack('<HH', handler, _TD_TEXT))


def g_timerdrv_install(rng, k):
    """timer_install, not installed: the divisor measured (port 40h scripted), the channels, counters
    and slots reset, int 8 and int 0Fh read (35h) and int 8 set (25h) in the vector table"""
    r, mem = _td_args(rng, *(_td_w(rng) for _ in range(4)))
    r['flags'] = _timerdrv_flags(rng)
    r['ins'] = {0x40: _timerdrv_pit_answers(rng)}
    return r, mem + [_td_installed(rng, False)] + _timerdrv_ivt(rng)


def g_timerdrv_remove(rng, k):
    """timer_remove, installed: the measured divisor back in the PIT, int 8 set back (25h)"""
    r, mem = _td_args(rng)
    r['flags'] = _timerdrv_flags(rng)
    return r, mem + [_td_dg(_TD_INSTALLED, bytes([rng.randrange(1, 256)]))] + _timerdrv_ivt(rng)


def g_timerdrv_int8_replace_on(rng, k):
    """_timer_int8_replace(rate index, far handler) / _tick_int8_replace (AX, DX:CX), installed: int 8
    set (25h), int 0Fh read (35h) and set to int0f_handler (25h), the PIT at pit_div_by_rate[AX]; the
    index 0..11 and past the table (TIMER's own DGROUP bytes up to 18)"""
    idx = rng.choice((0, 1, 5, 11, rng.randrange(0, 12), rng.randrange(0, 12), rng.randrange(12, 19)))
    r, mem = _td_args(rng, idx, _td_w(rng), rng.choice((_TD_TEXT, _td_w(rng))))
    _td_reg(r, 'ax', idx); _td_reg(r, 'cx', _td_w(rng)); _td_reg(r, 'dx', rng.choice((_TD_TEXT, _td_w(rng))))
    r['ds'] = rng.choice((DGROUP, DGROUP, SCRATCH))
    r['flags'] = _timerdrv_flags(rng)
    return r, mem + [_td_dg(_TD_INSTALLED, b'\x01')] + _timerdrv_ivt(rng)


def g_timerdrv_int8(rng, k):
    """the int 8 handler as an interrupt: each channel's rate added to its accumulator; the channels
    that reach 500 queued (0 to 6 of them), each run through the trampoline and tick_handler_back:
    channel handlers TIMER's own, tick_chain_old_int8 (the old int 8: int0f_handler, an EOI and an
    iret, as the BIOS's) and tick_counters_tick (the counters, the timeout slots firing their far
    handlers); then the retf into the interrupted code"""
    r = base_regs(rng)
    r['ds'] = rng.choice((DGROUP, SCRATCH, _td_w(rng)))
    r['es'] = rng.choice((DGROUP, SCRATCH))
    r['flags'] = _timerdrv_flags(rng)
    due = rng.choice((0, 1, 2, 6, rng.randrange(0, 7)))
    chans = []
    for i in range(6):
        h = rng.choice((_TD_CHAIN_OLD_INT8, _TD_COUNTERS_TICK))
        if rng.random() < due / 6:
            rate = rng.choice((500, rng.randrange(1, 500), 0x7FFF))
            acc = rng.choice((0, 500 - rate if rate < 500 else 0, rng.randrange(max(0, 500 - rate), 500)))
        else:
            rate = rng.choice((0, rng.randrange(0, 500)))
            acc = rng.randrange(0, max(1, 500 - rate))
            if rng.random() < 0.2: rate, acc = 0x8000 | rng.getrandbits(14), rng.getrandbits(15)   # a negative sum: not due
        chans.append(struct.pack('<4H', rate & 0xFFFF, acc & 0xFFFF, _TD_TEXT, h))
    mem = _td_tables(rng) + _td_vars(rng)
    mem.append(_td_dg(_TD_CHANNELS, b''.join(chans)))
    mem.append(_td_dg(0x54CC, struct.pack('<HH', _TD_CHANNELS, DGROUP)))       # _tick_channels_ptr
    mem.append(_timerdrv_old_int8(_TD_INT0F))
    mem.append(_td_dg(_TD_DEPTH, b'\x00'))
    slots = []
    for _ in range(4):
        lim = _td_w(rng)
        cnt = rng.choice((0xFFFF, 0xFFFF, lim, (lim + 1) & 0xFFFF, _td_w(rng)))
        slots.append(struct.pack('<4H', cnt, lim, rng.choice(_TD_HANDLERS), _TD_TEXT))
    mem.append(_td_dg(_TD_TIMEOUTS, b''.join(slots)))
    mem.append(_td_dg(0x683E, struct.pack('<H', rng.choice((0, 0, 1)))))   # _snd_disabled, for noise_isr
    r['ins'] = {0x61: [rng.getrandbits(8)]}
    return r, mem


def g_timerdrv_int0f(rng, k):
    """int0f_handler as an interrupt: the EOI and the iret"""
    r, mem = _td_args(rng)
    r['flags'] = _timerdrv_flags(rng)
    return r, mem


def g_timerdrv_chain_old_int8(rng, k):
    """tick_chain_old_int8 (far, as the trampoline calls it): pushf and a far call of the old int 8
    (int0f_handler: the EOI, the iret takes the flags back), then the retf"""
    r, mem = _td_args(rng)
    r['flags'] = _timerdrv_flags(rng)
    return r, mem + [_timerdrv_old_int8(_TD_INT0F)]



# ---- the int 8 handler with the game's own channel handlers --------------------------------
# In play the channels hold MUSIC's song_tick (channel 0 of the callers, the song's rate) and spk_tick
# (100 Hz, the speaker as music device), and SPEAKER's effects' noise_isr, sweep_isr and nsweep_isr
# (channel 2). Their states come from their own targets' generators (song_tick's song and tracks,
# spk_tick's channels and note tables, the effects' cs: state), each dropped of its stack words (the
# handlers take no arguments; the interrupt frame and the trampolines use the stack here).
_TD_GAME_HANDLERS = (0x864C, 0x9136, 0x95B5, 0x9631, 0x96C4)   # song_tick, spk_tick, noise, sweep, nsweep isr


# _TEXT's bytes a handler's state may set in an int 8 case: MUSIC's cs: data (the tracks, the
# speaker's notes, programs and divisor table, the song's words, music_device) and SPEAKER's state. The
# rest of _TEXT is code the case runs: g_spk_tick sets a divisor word at any offset its note and
# transposition reach past the table (its own target runs nothing there), and in an int 8 case with
# song_tick due too that word could land in song_tick's code (seed 4, case 16: cs:86A6h), which DOS
# ran damaged and the port's C does not read; Unicorn mostly ran the code it had translated before
# the write, so the case passed until another target's divide fault left the DOS side starting each
# case afresh (music_timer_start, then 2 of 200 int 8 cases differed on seeds 4 and 6).
_TD_HANDLER_DATA = ((_TEXT0 + 0x81CC, _TEXT0 + 0x85B5), (_TEXT0 + 0x9788, _TEXT0 + 0x97C5))


def _td_handler_write_ok(a, b):
    if not (_TEXT0 <= a < _TEXT0 + 0x10000): return not (STACK * 16 <= a < STACK * 16 + 0x10000)
    return any(lo <= a and a + len(b) <= hi for lo, hi in _TD_HANDLER_DATA)


def _timerdrv_handler_state(rng, h, r, mem):
    gen = {0x864C: g_song_tick, 0x9136: g_spk_tick}.get(h, g_spk_isr)
    hr, hm = gen(rng, 0)
    mem += [(a, b) for a, b in hm if _td_handler_write_ok(a, bytes(b))]
    for pt, seq in hr.get('ins', {}).items(): r.setdefault('ins', {}).setdefault(pt, seq)


def g_timerdrv_int8_game(rng, k):
    """the int 8 handler as an interrupt, 1-4 of the six channels due with the game's handlers (each at
    most once) and the rest with TIMER's or none: each run through the trampoline, the handler, its
    port writes, and tick_handler_back"""
    r = base_regs(rng)
    r['ds'] = rng.choice((DGROUP, SCRATCH)); r['es'] = rng.choice((DGROUP, SCRATCH))
    r['esp'] = 0xFE00
    r['flags'] = _timerdrv_flags(rng)
    mem = _td_tables(rng) + _td_vars(rng)
    game = rng.sample(_TD_GAME_HANDLERS, rng.randrange(1, 5))
    chans, due = [], set(rng.sample(range(6), len(game)))
    gi = iter(game)
    for i in range(6):
        if i in due:
            h = next(gi)
            rate = rng.choice((500, rng.randrange(1, 500)))
            acc = rng.randrange(max(0, 500 - rate), 500)
        else:
            h = rng.choice((_TD_COUNTERS_TICK, _TD_CHAIN_OLD_INT8))
            rate = rng.choice((0, rng.randrange(0, 500)))
            acc = rng.randrange(0, max(1, 500 - rate))
            if rng.random() < 0.3:      # TIMER's own handlers due too
                acc = max(0, 500 - rate) if rate else 0
                rate = rate or 500
        chans.append(struct.pack('<4H', rate & 0xFFFF, acc & 0xFFFF, _TD_TEXT, h))
    for h in game: _timerdrv_handler_state(rng, h, r, mem)
    mem.append(_td_dg(_TD_CHANNELS, b''.join(chans)))
    mem.append(_td_dg(0x54CC, struct.pack('<HH', _TD_CHANNELS, DGROUP)))
    mem.append(_timerdrv_old_int8(_TD_INT0F))
    mem.append(_td_dg(_TD_DEPTH, b'\x00'))
    slots = b''.join(struct.pack('<4H', 0xFFFF, _td_w(rng), _TD_COUNTERS_TICK, _TD_TEXT) for _ in range(4))
    mem.append(_td_dg(_TD_TIMEOUTS, slots))
    return r, mem


TARGETS += [
    # The stack compared too. song_tick and adlib_write push the flags after a dec or a cmp;
    # until the runtime kept PF (Exhume asmrt.h) DOS's word had it and the port's did not (4
    # of 200 cases differed in that byte only), so an earlier pass left the stack out.
    T('timerdrv_int8_game', 0x0000, _TD_INT8, 'int', g_timerdrv_int8_game, regs=_SREGS, ports=True, stack=True,
      what='the int 8 handler as an interrupt with the game\'s handlers due: song_tick, spk_tick, SPEAKER\'s isrs'),
]

TARGETS += [
    T('timerdrv_install', 0x0000, 0x7CDE, 'near', g_timerdrv_install, regs=_SREGS, ports=True, stack=True,
      what='timer_install, not installed: the int 21h get and set vector, the vector table, the PIT'),
    T('timerdrv_remove', 0x0000, 0x7DB9, 'near', g_timerdrv_remove, regs=_SREGS, ports=True, stack=True,
      what='timer_remove, installed: int 8 set back by int 21h, the PIT, the int 0Fh set-up with no int'),
    T('timerdrv_int8_replace_on_c', 0x0000, 0x7FDE, 'near', g_timerdrv_int8_replace_on, regs=_SREGS, ports=True, stack=True,
      what='_timer_int8_replace, installed: int 8 and int 0Fh set, int 0Fh read, the PIT by rate index'),
    T('timerdrv_int8_replace_on', 0x0000, 0x7FEF, 'near', g_timerdrv_int8_replace_on, regs=_SREGS, ports=True, stack=True,
      what='_tick_int8_replace, installed (AX, DX:CX)'),
    T('timerdrv_int8', 0x0000, _TD_INT8, 'int', g_timerdrv_int8, regs=_SREGS, ports=True, stack=True,
      what='the int 8 handler as an interrupt: 0-6 channels due, each through the trampoline, its handler and tick_handler_back'),
    T('timerdrv_int0f', 0x0000, _TD_INT0F, 'int', g_timerdrv_int0f, regs=_SREGS, ports=True, stack=True,
      what='int0f_handler as an interrupt: EOI, iret'),
    T('timerdrv_chain_old_int8', 0x0000, _TD_CHAIN_OLD_INT8, 'far', g_timerdrv_chain_old_int8, regs=_SREGS, ports=True, stack=True,
      what='tick_chain_old_int8: pushf, the old int 8 (int0f_handler) called as an interrupt, retf'),
]

TARGETS += [
    T('timerdrv_install_again', 0x0000, 0x7CDE, 'near', g_timerdrv_installed, regs=_SREGS, ports=True, stack=True,
      what='timer_install when installed: AX = 00:flag byte, ZF clear'),
    T('timerdrv_pit_set_500hz', 0x0000, 0x7DB2, 'near', g_timerdrv_plain, regs=_SREGS, ports=True, stack=True,
      what='PIT channel 0, mode 3, divisor 0951h: 36h to 43h, 51h, 09h to 40h, the delays\' return addresses'),
    T('timerdrv_remove_not', 0x0000, 0x7DB9, 'near', g_timerdrv_remove_not, regs=_SREGS, ports=True, stack=True,
      what='timer_remove when not installed: AX = 0, ZF set'),
    T('timerdrv_chan_start_c', 0x0000, 0x7DE8, 'near', g_timerdrv_chan_start_c, regs=_SREGS, ports=True, stack=True,
      what='_timer_chan_start(channel, rate, handler): channels -1..4 and any, rates -1..500 and any'),
    T('timerdrv_chan_start', 0x0000, 0x7DF9, 'near', g_timerdrv_chan_start, regs=_SREGS, ports=True, stack=True,
      what='_tick_chan_start: BX, AX, DX:CX; the table, AX, the flags'),
    T('timerdrv_chan_stop_c', 0x0000, 0x7E18, 'near', g_timerdrv_chan_stop_c, regs=_SREGS, ports=True, stack=True,
      what='_timer_chan_stop(channel)'),
    T('timerdrv_chan_stop', 0x0000, 0x7E1F, 'near', g_timerdrv_chan_stop, regs=_SREGS, ports=True, stack=True,
      what='_tick_chan_stop: AX = channel'),
    T('timerdrv_chan_rate', 0x0000, 0x7E3D, 'near', g_timerdrv_chan_rate, regs=_SREGS, ports=True, stack=True,
      what='_timer_chan_rate(channel) from a random table'),
    T('timerdrv_slot_set', 0x0000, 0x7E62, 'near', g_timerdrv_slot_set, regs=_SREGS, ports=True, stack=True,
      what='_tick_slot_set: BX 0-5 and any, the 8 bytes written'),
    T('timerdrv_counters_tick', 0x0000, 0x7E80, 'far', g_timerdrv_counters_tick, regs=_SREGS, ports=True, stack=True,
      what='channel 1\'s handler: counters bumped, the slots counted and fired (far handlers called)'),
    T('timerdrv_counter_set', 0x0000, 0x7EB5, 'near', g_timerdrv_counter_set, regs=_SREGS, ports=True, stack=True,
      what='_tick_counter_set(n, value): n -1..14 and any'),
    T('timerdrv_counter_get', 0x0000, 0x7EDE, 'near', g_timerdrv_counter_get, regs=_SREGS, ports=True, stack=True,
      what='_tick_counter_get(n)'),
    T('timerdrv_tick_sync', 0x0000, 0x7EFE, 'near', g_timerdrv_tick_sync, regs=_SREGS, ports=True, stack=True,
      what='_tick_sync(n), counter 0 above n: counter 0 cleared'),
    T('timerdrv_tick_delay', 0x0000, 0x7F17, 'near', g_timerdrv_tick_delay, regs=_SREGS, ports=True, stack=True,
      what='_tick_delay(n), n <= 0: counter 1 cleared, the compare\'s flags'),
    T('timerdrv_timeout_set', 0x0000, 0x7F2B, 'near', g_timerdrv_timeout_set, regs=_SREGS, ports=True, stack=True,
      what='_timeout_set(slot, limit, handler): slots -1..4 and any'),
    T('timerdrv_timeout_cancel', 0x0000, 0x7F65, 'near', g_timerdrv_timeout_cancel, regs=_SREGS, ports=True, stack=True,
      what='_timeout_cancel(slot)'),
    T('timerdrv_io_delay', 0x0000, 0x7F90, 'near', g_timerdrv_plain, regs=_SREGS, ports=True, stack=True,
      what='_pit_io_delay: the nested calls\' return addresses on the stack'),
    T('timerdrv_io_delay_2', 0x0000, 0x7F93, 'near', g_timerdrv_plain, regs=_SREGS, ports=True, stack=True,
      what='_pit_io_delay_2'),
    T('timerdrv_io_delay_3', 0x0000, 0x7F96, 'near', g_timerdrv_plain, regs=_SREGS, ports=True, stack=True,
      what='_pit_io_delay_3'),
    T('timerdrv_io_delay_ret', 0x0000, 0x7F99, 'near', g_timerdrv_plain, regs=_SREGS, ports=True, stack=True,
      what='_pit_io_delay_ret'),
    T('timerdrv_pit_set_divisor', 0x0000, 0x7F9A, 'near', g_timerdrv_plain, regs=_SREGS, ports=True, stack=True,
      what='_pit_set_divisor(AX): 36h to 43h, AL, AH to 40h'),
    T('timerdrv_pit_measure', 0x0000, 0x7FB0, 'near', g_timerdrv_pit_measure, regs=_SREGS, ports=True, stack=True,
      what='_pit_measure with port 40h scripted: the highest count of 25 reads, re-reads uncounted'),
    T('timerdrv_int8_replace_c', 0x0000, 0x7FDE, 'near', g_timerdrv_not_installed, regs=_SREGS, ports=True, stack=True,
      what='_timer_int8_replace when not installed: nothing done, DS and ES kept'),
    T('timerdrv_int8_replace', 0x0000, 0x7FEF, 'near', g_timerdrv_not_installed, regs=_SREGS, ports=True, stack=True,
      what='_tick_int8_replace when not installed'),
]
