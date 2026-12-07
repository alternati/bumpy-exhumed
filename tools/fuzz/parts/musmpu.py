# MUSIC's MPU-401 and PC speaker drivers (sys/musmpu.c): every routine of the part, run in
# fuzz_targets.py's namespace (T, base_regs, _near_args, SCRATCH, STACK, DGROUP, _TEXT0, _SREGS ...).
# The port reads (IN) are scripted per case (r['ins'] = {port: [values]}, the last one repeated):
# the MPU-401's status port 331h busy for a while, timing out, its data port 330h answering the
# acknowledge or not; port 61h's value under the speaker's gate bits. Every target compares the
# registers, all the flags, the memory below SP (stack=True: the pushes and the return addresses of
# the internal calls) and the port reads and writes, in order.

_MPU_PRESENT = DGROUP * 16 + 0x557C       # DGROUP word mpu_present
_SPK_CHAN_NOTE = 0x83CC                   # cs: 16 bytes (+16 unused), the note of each channel
_SPK_TURN = 0x83EC                        # cs: word, 0/1
_SPK_GATE_ON = 0x83EE                     # cs: byte
_SPK_CUR_DIV = 0x83EF                     # cs: word
_SPK_PROG_TRANSP = 0x83F1                 # cs: 130 bytes
_SPK_CHAN_PROG = 0x8473                   # cs: 16 bytes
_SPK_DIV_TAB = 0x8489                     # cs: words
_TRACKS_LIVE = 0x85A1                     # cs: word song_tracks_live


def _mpu_live(rng):
    """mpu_present (DGROUP) and song_tracks_live (cs:) set to something an mpu_write timeout clears."""
    return [(_MPU_PRESENT, struct.pack('<H', rng.choice((1, 0, rng.getrandbits(16))))),
            (_TEXT0 + _TRACKS_LIVE, struct.pack('<H', rng.choice((1, 4, rng.getrandbits(16)))))]


def _mpu_status(rng, writes=1, timeout=True):
    """Answers of the status port 331h for `writes` mpu_writes: busy (bit 40h, with other bits) for
    a few reads before some. The fuzz host keeps 256 answers per port (the last one repeated), so a
    timeout (65536 busy reads) is the last answer busy: that write and every later one time out
    (each 65536 reads: only where the writes are few)."""
    seq = []
    for i in range(writes):
        seq += [0x40 | rng.getrandbits(8)] * rng.choice((0, 0, 0, 1, 2, rng.randrange(0, 6)))
        seq.append(rng.getrandbits(8) & ~0x40)
    seq = seq[:255]
    if timeout and rng.random() < 0.3:
        seq = seq[:rng.randrange(0, len(seq) + 1)] + [0x40 | rng.choice((0, 0x80, 0x3F))]
    return seq


def g_mpu_write_busy(rng, k):
    """mpu_write with the status port busy for n reads (n < 256: the host's limit), then ready, or
    busy for ever: 65536 reads, the timeout that clears mpu_present and song_tracks_live."""
    r, mem = _near_args(rng)
    n = rng.choice((0, 1, 2, rng.randrange(0, 255), 254))
    last = rng.choice((0x00, 0x40, 0x80, 0xBF, 0xC0, 0x7F))
    r['ins'] = {0x331: [0x40 | rng.choice((0, 0x80, rng.getrandbits(8)))] * n + [last]}
    return r, mem + _mpu_live(rng)


def g_mpu_send_run(rng, k):
    """al then cx bytes from ds:si; cx 1..40, sometimes 0 (65536 bytes); si near the segment's end."""
    r, mem = _near_args(rng)
    r['ds'] = SCRATCH
    si = rng.choice((0x100, 0xFFF0, rng.getrandbits(16)))
    cx = rng.choice((1, 2, 3, rng.randrange(1, 41), rng.randrange(1, 41), 0)) if k % 50 else 0
    r['esi'] = (r['esi'] & ~0xFFFF) | si
    r['ecx'] = (r['ecx'] & ~0xFFFF) | cx
    _wrap_bytes(mem, si, rng.randbytes(0x10000 if cx == 0 else 0x40))
    if cx and rng.random() < 0.3:
        r['ins'] = {0x331: _mpu_status(rng, cx + 1, timeout=cx < 8)}
    return r, mem + _mpu_live(rng)


def g_mpu_send_ctrl_7f(rng, k):
    r, mem = _near_args(rng)
    if rng.random() < 0.3:
        r['ins'] = {0x331: _mpu_status(rng, 3)}
    return r, mem + _mpu_live(rng)


def g_midi_drum_on(rng, k):
    r, mem = _near_args(rng, rng.getrandbits(16), rng.getrandbits(16))
    if rng.random() < 0.3:
        r['ins'] = {0x331: _mpu_status(rng, 3)}
    return r, mem + _mpu_live(rng)


def g_mpu_detect(rng, k):
    """The probe: mpu_present 0 (skipped), absent (busy for ever: 1388h reads; no data for ever:
    three waits of 1388h reads), present (ready, FEh on 330h), with busy reads before each wait
    and other bytes before the acknowledge (each costs one of the three tries), or the last wait
    (before the UART command) busy for ever. The host keeps 256 answers per port, so a wait that
    ends after 1388h reads is not reachable, only one that never ends."""
    r, mem = _near_args(rng)
    pres = rng.choice((1, 1, 1, 0, rng.getrandbits(16)))
    mem.append((_MPU_PRESENT, struct.pack('<H', pres)))
    kind = k % 6
    busy = lambda: 0x40 | rng.getrandbits(8)
    if kind == 0:       # busy for ever
        st, data = [busy()], [rng.getrandbits(8)]
    elif kind == 1:     # present at once
        st, data = [rng.getrandbits(8) & 0x3F], [0xFE]
    elif kind == 2:     # busy for a while, then present; or no data for ever after the reset
        st = [busy()] * rng.randrange(0, 200) + [rng.getrandbits(8) & 0x3F]
        if rng.random() < 0.3: st.append(0x80 | rng.getrandbits(8))
        data = [0xFE]
    elif kind == 3:     # no data for a while (bit 80h), then data, then busy for a while
        st = [0] + [0x80 | rng.getrandbits(8) & 0xBF] * rng.randrange(0, 120) + [rng.getrandbits(8) & 0x3F]
        st += [busy()] * rng.randrange(0, 100) + [rng.choice((0, 0x80, 0x40))]
        data = [0xFE]
    elif kind == 4:     # other bytes before the acknowledge (each costs a try), or never one
        data = [rng.choice((0x00, 0xFF, 0xFD, rng.getrandbits(8))) for _ in range(rng.randrange(0, 4))]
        data += [0xFE] if rng.random() < 0.7 else [0x55]
        st = [0]
    else:               # random status answers
        st = [rng.choice((0x00, 0x40, 0x80, 0xC0, rng.getrandbits(8))) for _ in range(rng.randrange(1, 60))]
        data = [rng.choice((0xFE, 0xFE, rng.getrandbits(8))) for _ in range(rng.randrange(1, 4))]
    r['ins'] = {0x331: st[:256], 0x330: data}
    return r, mem


def g_mpu_notes_off(rng, k):
    """Statuses 99h..91h, notes 7Fh..1: 3429 writes, busy reads before the first ones (no timeout:
    the host's last answer is repeated, so every later write would time out too, 3429 * 65536 reads)."""
    r, mem = _near_args(rng)
    if rng.random() < 0.5:
        r['ins'] = {0x331: _mpu_status(rng, rng.randrange(1, 60), timeout=False)}
    return r, mem + _mpu_live(rng)


def _wrap_bytes(mem, si, data):
    """data at SCRATCH:si, wrapping at the segment's end as lodsb does."""
    head = data[:0x10000 - si]
    mem.append((SCRATCH * 16 + si, head))
    if len(head) < len(data): mem.append((SCRATCH * 16, data[len(head):]))


def _len_event(rng, r, mem):
    """ds:si -> a length byte (0..small, sometimes any) and the bytes after it."""
    r['ds'] = SCRATCH
    si = rng.choice((0x100, 0x100, 0xFFFE, 0xFFFF, rng.getrandbits(16)))
    r['esi'] = (r['esi'] & ~0xFFFF) | si
    n = rng.choice((0, 1, 2, 3, rng.randrange(0, 12), rng.randrange(0, 12), rng.getrandbits(8)))
    _wrap_bytes(mem, si, bytes([n]) + rng.randbytes(0x101))
    return n


def g_mpu_ev_escape(rng, k):
    """F7: length n, cl = n - 1 bytes after the first one; ch is the caller's (0 mostly: a length 1
    sends 65536 bytes with ch = 0)."""
    r, mem = _near_args(rng)
    n = _len_event(rng, r, mem)
    ch = rng.choice((0, 0, 0, 0, 1)) if k % 40 else rng.getrandbits(8)
    r['ecx'] = (r['ecx'] & ~0xFF00) | ch << 8
    if rng.random() < 0.2:      # a timeout only where the writes are few (each later one times out too)
        r['ins'] = {0x331: _mpu_status(rng, 8, timeout=ch == 0 and 2 <= n <= 8)}
    return r, mem + _mpu_live(rng)


def g_mpu_ev_sysex(rng, k):
    """F0: al sent, then the length's bytes; ch the caller's (0 from song_track_step)."""
    r, mem = _near_args(rng)
    n = _len_event(rng, r, mem)
    ch = rng.choice((0, 0, 0, 0, 1)) if k % 40 else rng.getrandbits(8)
    r['ecx'] = (r['ecx'] & ~0xFF00) | ch << 8
    r['eax'] = (r['eax'] & ~0xFF) | rng.choice((0xF0, rng.getrandbits(8)))
    if rng.random() < 0.2:
        r['ins'] = {0x331: _mpu_status(rng, 8, timeout=ch == 0 and 1 <= n <= 8)}
    return r, mem + _mpu_live(rng)


def g_mpu_ev_channel_busy(rng, k):
    r, mem = _ev(rng)
    r['ins'] = {0x331: _mpu_status(rng, 3)}
    return r, mem + _mpu_live(rng)


def g_spk_len_event(rng, k):
    r, mem = _near_args(rng)
    _len_event(rng, r, mem)
    return r, mem


def g_spk_ev_program(rng, k):
    r, mem = _near_args(rng)
    r['ds'] = SCRATCH
    si = rng.choice((0x100, 0xFFFF, rng.getrandbits(16)))
    r['esi'] = (r['esi'] & ~0xFFFF) | si
    r['eax'] = (r['eax'] & ~0xFFFF) | rng.choice((0xC0 | rng.randrange(16), rng.getrandbits(16)))
    mem.append((SCRATCH * 16 + si, bytes([rng.choice((0x44, 0x45, 0x58, 0x6C, rng.randrange(0x80), rng.getrandbits(8)))])))
    return r, mem


def _spk_state(rng, mem):
    """The speaker's cs: state: the notes, the turn, the gate, the divisor programmed, the programs."""
    notes = bytes(rng.choice((0, 0, rng.randrange(1, 0x0A), 0x09, 0x0A, rng.randrange(0x0A, 0x80), rng.getrandbits(8)))
                  for _ in range(32))
    mem.append((_TEXT0 + _SPK_CHAN_NOTE, notes))
    mem.append((_TEXT0 + _SPK_TURN, struct.pack('<H', rng.choice((0, 1, 0, 1, 2, 0xFFFF, rng.getrandbits(16))))))
    mem.append((_TEXT0 + _SPK_GATE_ON, bytes([rng.choice((0, 1, 0, rng.getrandbits(8)))])))
    mem.append((_TEXT0 + _SPK_CUR_DIV, struct.pack('<H', rng.choice((0, 1, rng.getrandbits(16))))))
    progs = bytes(rng.choice((0, 0, 0x44, 0x45, 0x58, 0x6C, rng.randrange(0x80), rng.getrandbits(8))) for _ in range(16))
    mem.append((_TEXT0 + _SPK_CHAN_PROG, progs))
    return notes, progs


def g_spk_tick(rng, k):
    """One speaker tick: channel 1 or 2 by the turn (any word in it), its note (none, below 0Ah,
    in the table, past it), its program's transposition (the table's own, or a byte set here), the
    divisor already programmed or not, the gate open or closed; port 61h answers any byte."""
    r, mem = _near_args(rng)
    notes, progs = _spk_state(rng, mem)
    if rng.random() < 0.3:      # a transposition of its own for each program the two channels have
        for c in (1, 2):
            mem.append((_TEXT0 + ((_SPK_PROG_TRANSP + progs[c]) & 0xFFFF), bytes([rng.choice((0, 0x18, 0x30, rng.getrandbits(8)))])))
    if rng.random() < 0.4:      # the divisor programmed is the one this tick reads (no PIT writes)
        turn = struct.unpack('<H', [b for a, b in mem if a == _TEXT0 + _SPK_TURN][0])[0]
        ch = (turn + 1) & 0xFFFF
        ch = (0 if ch >= 2 else ch) + 1
        note = notes[ch]
        t = rng.getrandbits(8)
        mem.append((_TEXT0 + ((_SPK_PROG_TRANSP + progs[ch]) & 0xFFFF), bytes([t])))
        if note >= 0x0A:
            at = (_SPK_DIV_TAB + 2 * note + 0x30 + t) & 0xFFFF
            if at <= 0xFFFE:
                d = rng.getrandbits(16)
                mem.append((_TEXT0 + at, struct.pack('<H', d)))
                mem.append((_TEXT0 + _SPK_CUR_DIV, struct.pack('<H', d)))
    r['ins'] = {0x61: [rng.getrandbits(8)]}
    return r, mem


def g_spk_notes_off(rng, k):
    r, mem = _near_args(rng)
    _spk_state(rng, mem)
    r['ins'] = {0x61: [rng.getrandbits(8)]}
    return r, mem


def g_spk_set_divisor(rng, k):
    r, mem = _near_args(rng)
    r['eax'] = (r['eax'] & ~0xFFFF) | rng.choice((0, 1, 0xFFFF, rng.getrandbits(16)))
    return r, mem


def g_spk_io_delay(rng, k):
    return _near_args(rng)


_MREGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
TARGETS += [
    T('mpu_write_busy', 0x0000, 0x89E2, 'near', g_mpu_write_busy, regs=_MREGS, ports=True, stack=True,
      what='a byte to the MPU-401 after n busy status reads, or the timeout (mpu_present, song_tracks_live cleared)'),
    T('mpu_send_run', 0x0000, 0x872E, 'near', g_mpu_send_run, regs=_MREGS, ports=True, stack=True,
      what='al and cx bytes from ds:si to the MPU-401 (cx 0: 65536), some busy reads and timeouts'),
    T('mpu_send_ctrl_7f', 0x0000, 0x8A65, 'near', g_mpu_send_ctrl_7f, regs=_MREGS, ports=True, stack=True,
      what='bh, bl, 7Fh to the MPU-401'),
    T('midi_drum_on', 0x0000, 0x8A07, 'near', g_midi_drum_on, regs=_MREGS, ports=True, stack=True,
      what='99h and the two stack arguments to the MPU-401 (through midi_send_msg3)'),
    T('midi_send_msg3_busy', 0x0000, 0x8A0D, 'near', g_midi_drum_on, regs=_MREGS, ports=True, stack=True,
      what='ah and the two stack arguments to the MPU-401, busy reads and timeouts'),
    T('mpu_detect', 0x0000, 0x8A75, 'near', g_mpu_detect, regs=_MREGS, ports=True, stack=True,
      what='the MPU-401 probe: skipped, absent, present, slow, wrong bytes; mpu_present, AX, ZF, CX (the caller\'s AX)'),
    T('mpu_notes_off', 0x0000, 0x8AD0, 'near', g_mpu_notes_off, regs=_MREGS, ports=True, stack=True,
      what='3429 note-offs to the MPU-401, busy reads, a timeout'),
    T('mpu_ev_escape', 0x0000, 0x8AF6, 'near', g_mpu_ev_escape, regs=_MREGS, ports=True, stack=True,
      what='an F7 event to the MPU-401: lengths 0..small, any ch'),
    T('mpu_ev_sysex', 0x0000, 0x8B04, 'near', g_mpu_ev_sysex, regs=_MREGS, ports=True, stack=True,
      what='an F0 event to the MPU-401: lengths 0..small, any ch'),
    T('mpu_ev_channel_busy', 0x0000, 0x8B0D, 'near', g_mpu_ev_channel_busy, regs=_MREGS, ports=True, stack=True,
      what='a channel event to the MPU-401, busy reads and timeouts, all flags and the stack'),
    T('spk_ev_channel_stack', 0x0000, 0x91DF, 'near', g_ev, regs=_MREGS, ports=True, stack=True,
      what='a channel event on the speaker, all flags and the stack'),
    T('spk_ev_escape', 0x0000, 0x91CF, 'near', g_spk_len_event, regs=_MREGS, ports=True, stack=True,
      what='an F7 event skipped: si past it'),
    T('spk_ev_sysex', 0x0000, 0x91D7, 'near', g_spk_len_event, regs=_MREGS, ports=True, stack=True,
      what='an F0 event skipped: si past it'),
    T('spk_ev_program', 0x0000, 0x922C, 'near', g_spk_ev_program, regs=_MREGS, ports=True, stack=True,
      what='a program change stored in spk_chan_prog'),
    T('spk_tick', 0x0000, 0x9136, 'far', g_spk_tick, regs=_MREGS, ports=True, stack=True,
      what='one speaker tick: turn, note, transposition, divisor kept or programmed, gate opened or not, silence'),
    T('spk_notes_off', 0x0000, 0x9115, 'near', g_spk_notes_off, regs=_MREGS, ports=True, stack=True,
      what='the notes cleared, the gate off: port 61h'),
    T('spk_set_divisor', 0x0000, 0x91B9, 'near', g_spk_set_divisor, regs=_MREGS, ports=True, stack=True,
      what='PIT channel 2 programmed with ax'),
    T('spk_io_delay', 0x0000, 0x8A3B, 'near', g_spk_io_delay, regs=_MREGS, ports=True, stack=True,
      what='the delay: cx kept, the stack'),
]
