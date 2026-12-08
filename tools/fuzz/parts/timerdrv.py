# TIMER, the 500 Hz timer driver (sys/timerdrv.c): every routine of TIMER.ASM the fuzz host can
# run to its end, in fuzz_targets.py's namespace (T, base_regs, _near_args, SCRATCH, STACK, DGROUP, _TEXT0,
# _SREGS, struct ...). Every target compares the registers, all the flags, the memory below SP
# (stack=True: the pushes and the return addresses of the internal calls), the port writes and reads in
# order, DGROUP (the channel table, the counters, the timeout slots, the driver's variables) and _TEXT's
# code block (the int 8 handler's cs: save area).
#
# What the fuzz host cannot run to the end, on either side, and why (an earlier pass proved sys/timerdrv.c
# there against the translation, port against port: two fuzz hosts, one built without the glue rows,
# on the same cases, the stop, registers, flags, regions and port writes compared; and, where the
# DOS side does end (the int 8 handler with no channel due, tick_handler_back, int0f_handler), against
# DOS too):
# - every int 21h (timer_install's path when not installed, timer_remove's when installed,
#   tick_int8_replace's when installed): Unicorn stops at the interrupt, the port's asm_int skips it;
# - the int 8 handler, tick_trampoline, tick_handler_back and int0f_handler: they leave by a retf or
#   an iret whose frame is not the caller's (the interrupt frame, the queued trampolines), which the
#   runtime does not follow (it stops: "a return with SP ...");
# - tick_chain_old_int8: pushf + call far, an interrupt call the runtime cannot return from.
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
