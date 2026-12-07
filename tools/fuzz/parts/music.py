# MUSIC, the player (sys/music.c: the dispatchers, the song's tick,
# the timer start, the track step and prime, the MIDI file parse and start, the C entries
# (music_detect, set/force_device, play, playing, stop), song_ptr_norm and the two blit wrappers.
# Run in fuzz_targets.py's namespace (T, _near_args, _SREGS, _TRACKS, _TEXT0, _MUSIC_DEV, _midi_bytes,
# g_blit_mm, ...). Written against the translation first (0 differ), then run against the C.
#
# Song data lives in the scratch segment; song_ptr_norm moves DS:SI to SCRATCH + SI / 16, still in
# the scratch region while a song stays below 64 KB. Every track's events end with end-of-track
# events (00 FF 2F 00) behind them, as every MIDI track ends, so a song never reads on through
# memory. The device is chosen at random (0 speaker, 1 AdLib, 4 MPU-401; others do nothing); the
# AdLib's patch bank pointer (DGROUP adlib_bank_off/seg) points at random bytes in the scratch
# segment, so a program change loads a patch from there.

_CS = _TEXT0                     # linear address of _TEXT's offset 0
_V_PLAYS_LEFT = 0x8483
_V_BASE_OFF = 0x8485
_V_BASE_SEG = 0x8487
_V_TRACKS_LIVE = 0x85A1
_V_DIVISION = 0x85A3
_V_TEMPO_LO = 0x85A5
_V_TEMPO_HI = 0x85A7
_DG_MUSIC_STATE = 0x557A
_DG_MPU_PRESENT = 0x557C
_DG_ADLIB_PRESENT = 0x557E
_DG_BANK_OFF = 0x5580
_DG_DETECT_RAN = 0x5584
_DG_DEV_COPY = 0x5586
_BANK = 0xC000                   # the patch bank in the scratch segment
_EOT_FILL = b'\x00\xff\x2f\x00'


def _dg(off, data):
    return (DGROUP * 16 + off, data)


def _cs(off, data):
    return (_CS + off, data)


def _w(v):
    return struct.pack('<H', v & 0xFFFF)


_NO_ADLIB = [False]   # set while a target with stack=True draws its case: the AdLib's adlib_write
                      # pushes the flags (pushf), whose PF and upper bits the port does not model


def _dev(rng):
    if _NO_ADLIB[0]:
        return rng.choice((0, 4, 0, 4, rng.choice((2, 8, 0x8000, 0x8004))))
    return rng.choice((0, 1, 4, 0, 1, 4, rng.choice((2, 8, 0x8000, rng.getrandbits(16)))))


def _stk(gen):
    """the generator with the AdLib left out, for the targets that compare the stack"""
    def g(rng, k):
        _NO_ADLIB[0] = True
        try:
            return gen(rng, k)
        finally:
            _NO_ADLIB[0] = False
    return g


def _common(rng):
    """The device, the patch bank and the memory every song case needs."""
    return [(_MUSIC_DEV, _w(_dev(rng))),
            _dg(_DG_BANK_OFF, struct.pack('<HH', _BANK, SCRATCH)),
            (SCRATCH * 16 + _BANK, bytes(rng.getrandbits(8) for _ in range(0x1000)))]


def _events(rng, n):
    """n MIDI events with delta times: channel events, sysex/escape with a short length, metas
    (tempo, channel prefix, other), running-status data bytes; the end-of-track fill follows."""
    out = bytearray()
    for _ in range(n):
        k = rng.randrange(10)
        if k < 5:
            st = rng.choice((0x80, 0x90, 0x90, 0xB0, 0xC0, 0xE0, 0xA0, 0xD0)) | rng.choice((0, rng.randrange(16)))
            out += bytes((st, rng.randrange(0x80), rng.randrange(0x80)))
        elif k == 5:
            ln = rng.randrange(0, 6)
            out += bytes((rng.choice((0xF0, 0xF7)), ln)) + bytes(rng.randrange(0x80) for _ in range(ln))
        elif k == 6:
            out += bytes((0xFF, 0x51, 3, rng.getrandbits(8), rng.getrandbits(8), rng.getrandbits(8)))
        elif k == 7:
            out += bytes((0xFF, 0x20, 1, rng.randrange(16)))
        elif k == 8:
            ln = rng.randrange(0, 8)
            out += bytes((rng.choice((0xFF, 0xF1, 0xF8, 0xFE)), rng.choice((0x01, 0x03, 0x58, 0x7F)), ln)) + bytes(rng.getrandbits(8) for _ in range(ln))
        else:
            out += bytes((rng.randrange(0x80), rng.randrange(0x80)))    # running status: dropped
        d = rng.choice((0, 0, 0, 1, rng.randrange(0x80)))
        out += _varlen(d) if rng.random() < 0.9 else bytes((0x81, 0x80, 0x00))
    return bytes(out)


def _varlen(v):
    b = [v & 0x7F]; v >>= 7
    while v:
        b.append(0x80 | (v & 0x7F)); v >>= 7
    return bytes(reversed(b))


def _midi_file(rng, ntracks, fmt=1, division=None, first=None):
    """A standard MIDI file: MThd and ntracks MTrk chunks; each track a first delta and events,
    ended by 00 FF 2F 00 (sometimes without its delta, the track's last event)."""
    division = rng.choice((96, 120, 192, 480, rng.randrange(1, 0x8000))) if division is None else division
    d = bytearray(b'MThd' + struct.pack('>IHHH', 6, fmt, ntracks, division))
    for t in range(ntracks):
        body = _varlen(first(rng) if first else rng.choice((0, 0, 1, rng.randrange(200)))) + _events(rng, rng.randrange(0, 12)) + b'\xff\x2f\x00'
        d += b'MTrk' + struct.pack('>I', len(body)) + body
    return d


def _mutate(rng, d):
    d = bytearray(d)
    for _ in range(rng.randrange(1, 3)):
        i = rng.randrange(min(len(d), 40)) if rng.random() < 0.7 else rng.randrange(len(d))
        d[i] = rng.choice((0, 0x80, 0xFF, rng.getrandbits(8)))
    return d


def _song_mem(rng, at=0x0100, good=False):
    n = rng.choice((1, 1, 2, 3, 4, rng.randrange(1, 17)))
    # a good song's tracks start after a nonzero delta: a song whose every track ends at time 0
    # leaves song_tracks_live at 0 too
    d = _midi_file(rng, n, fmt=0 if good else rng.choice((0, 1, 1, 2)) if rng.random() < 0.1 else 1,
                   first=(lambda rng: rng.randrange(1, 200)) if good else None)
    if not good and rng.random() < 0.25: d = _mutate(rng, d)
    return d, [(SCRATCH * 16 + at, bytes(d)), (SCRATCH * 16 + at + len(d), _EOT_FILL * 0x200)]


# ---- the dispatchers ---------------------------------------------------------------------------
def g_dispatch(rng, k):
    r, mem = _ev(rng)
    return r, mem + _common(rng) + [(SCRATCH * 16 + 0x100, bytes((rng.randrange(0, 6),)) + _midi_bytes(rng, 7))]


# ---- song_track_step, song_tracks_prime ------------------------------------------------------
def g_track_step(rng, k):
    r = base_regs(rng); r['esp'] = 0xFE00
    t = rng.randrange(16)
    si = rng.choice((0x100, 0x10F, 0x2345))
    r['ds'] = SCRATCH; r['esi'] = (r['esi'] & ~0xFFFF) | si
    r['ebx'] = (r['ebx'] & ~0xFFFF) | (_TRACKS + 4 * t)
    ev = _events(rng, rng.randrange(1, 10))
    return r, _common(rng) + [(SCRATCH * 16 + si, ev + _EOT_FILL * 0x40),
                             _cs(_V_TRACKS_LIVE, _w(rng.randrange(1, 17))),
                             _cs(_TRACKS + 0x80 + 4 * t, bytes((rng.choice((0, 0, rng.randrange(16))),)))]


def g_tracks_prime(rng, k):
    r = base_regs(rng); r['esp'] = 0xFE00
    n = rng.randrange(1, 17)
    tab = bytearray(0xC0)
    mem = _common(rng)
    for t in range(n):
        tab[4 * t:4 * t + 4] = struct.pack('<HH', 0x400 * (t + 1) + rng.randrange(16), SCRATCH)
        mem.append((SCRATCH * 16 + struct.unpack_from('<H', tab, 4 * t)[0],
                    _varlen(rng.choice((0, 0, 5, rng.randrange(0x4000)))) + _events(rng, rng.randrange(0, 6)) + _EOT_FILL * 0x40))
    return r, [_cs(_TRACKS, bytes(tab)), _cs(_V_TRACKS_LIVE, _w(n))] + mem


# ---- song_parse, song_start, music_play ------------------------------------------------------
def g_parse(rng, k):
    r = base_regs(rng); r['esp'] = 0xFE00
    d, mem = _song_mem(rng)
    if k % 4 == 3:
        # the track count's edges (0, 16, 17, 8000h-FFFFh pass the signed test): as many MTrk
        # chunks as the table can be written with, then end-of-track fill
        n = rng.choice((0, 16, 17, 18, 0x20, 0x8000, 0xFFFF))
        d = bytearray(_midi_file(rng, min(n, 18) or 1))
        d[10:12] = struct.pack('>H', n)
        mem = [(SCRATCH * 16 + 0x100, bytes(d)), (SCRATCH * 16 + 0x100 + len(d), b'MTrk\0\0\0\x04\0\xff\x2f\0' * 0x100)]
    r['ds'] = SCRATCH; r['esi'] = (r['esi'] & ~0xFFFF) | 0x100
    return r, mem + _common(rng)


def _play_args(rng):
    d, mem = _song_mem(rng)
    plays = rng.choice((1, 2, 3, 0, 0xFFFF))
    r, st = _near_args(rng, 0x100, SCRATCH, _BANK, SCRATCH, plays)
    return r, st + mem + _common(rng)


def g_song_start(rng, k):
    return _play_args(rng)


def g_music_play(rng, k):
    r, mem = _play_args(rng)
    return r, mem + [_dg(_DG_DEV_COPY, _w(rng.choice((0, 1, 4, 0x8000, 0x8000))))]


# ---- song_tick: the song's end (replay or stop) -------------------------------------------------
def g_tick_end(rng, k):
    """song_tracks_live 0 (or negative): one play less; at 0 the tick channel stops, else the file
    at song_base is parsed again and played from the start (its time-0 events), then the tick. The
    file is a good one: a refused one leaves song_tracks_live at 0, and the tick's loop then walks
    the code segment for ever, skipping ended tracks without counting (the game's songs parse)."""
    r = base_regs(rng); r['ds'] = DGROUP; r['esp'] = 0xFE00
    d, mem = _song_mem(rng, good=True)
    return r, mem + _common(rng) + [
        _cs(_V_TRACKS_LIVE, _w(rng.choice((0, 0, 0, 0x8000, 0xFFFF)))),
        _cs(_V_PLAYS_LEFT, _w(rng.choice((1, 1, 2, 3, 0)))),
        _cs(_V_BASE_OFF, struct.pack('<HH', 0x100, SCRATCH))]


# ---- song_timer_start / restart -----------------------------------------------------------------
def g_timer_start(rng, k):
    r = base_regs(rng); r['ds'] = rng.choice((DGROUP, SCRATCH)); r['esp'] = 0xFE00
    div = rng.choice((96, 120, 192, 480, 1, 0x7FFF, rng.getrandbits(15)))
    tempo = rng.choice((0x07A120, 0x0F4240, 0x00FF00, 0x000100, 0x0100FF, rng.getrandbits(24)))
    if tempo >> 8 == 0 and rng.random() < 0.8: tempo |= 0x100          # a divide by 0 faults on both sides
    return r, [_cs(_V_DIVISION, _w(div)), _cs(_V_TEMPO_LO, _w(tempo & 0xFFFF)),
               _cs(_V_TEMPO_HI, bytes((tempo >> 16, rng.getrandbits(8))))]


# ---- music_detect, music_set_device, music_force_device -----------------------------------------
def _ins_devices(rng):
    """the MPU-401's and the AdLib's answers: present, absent, or anything"""
    ins = {}
    c = rng.randrange(4)
    if c == 1: ins[0x331] = [0x00]; ins[0x330] = [rng.choice((0x00, 0x12)), 0xFE]
    elif c == 2: ins[0x331] = [0x40]
    elif c == 3: ins[0x331] = [rng.getrandbits(8) for _ in range(4)]; ins[0x330] = [rng.getrandbits(8), 0xFE]
    a = rng.randrange(3)
    if a == 1: ins[0x388] = [0x00, 0x00, 0x00, 0xC0]
    elif a == 2: ins[0x388] = [rng.choice((0x00, 0x20, 0xE0)) for _ in range(rng.randrange(1, 6))] + [rng.choice((0xC0, 0xE0))]
    return ins


def g_detect(rng, k):
    r, mem = _near_args(rng)
    r['ins'] = _ins_devices(rng)
    return r, mem + [_dg(_DG_MUSIC_STATE, _w(rng.choice((0, 0, 0, 1, 2)))),
                     _dg(_DG_MPU_PRESENT, _w(rng.choice((1, 1, 0)))),
                     _dg(_DG_ADLIB_PRESENT, _w(rng.choice((1, 0))))]


def _mask(rng):
    return rng.choice((0, 0, 1, 4, 5, 2, 0x8000, 0x10, rng.getrandbits(16)))


def g_set_device(rng, k):
    r, mem = _near_args(rng, _mask(rng))
    return r, mem + _music_spk_state(rng) + [_dg(_DG_MUSIC_STATE, _w(rng.choice((1, 1, 1, 0, 2))))]


def _music_spk_state(rng):
    """the speaker's gate and divisor as spk_tick may have left them"""
    return [_cs(0x83EE, bytes((rng.choice((0, 1, 0xFF)),))), _cs(0x83EF, _w(rng.getrandbits(16)))]


def g_force_device(rng, k):
    r, mem = _near_args(rng, _mask(rng))
    return r, mem + _music_spk_state(rng)


# ---- music_playing, music_stop, song_ptr_norm ----------------------------------------------------
def g_playing(rng, k):
    r, mem = _near_args(rng)
    return r, mem + [_cs(_V_TRACKS_LIVE, _w(rng.choice((0, 0, 1, 3, 0xFFFF)))),
                     _cs(_V_PLAYS_LEFT, _w(rng.choice((0, 0, 1, 2, 0xFFFF))))]


def g_stop(rng, k):
    r, mem = _near_args(rng)
    return r, mem + _common(rng)


def g_ptr_norm(rng, k):
    r = base_regs(rng)
    r['ds'] = rng.getrandbits(16); r['esi'] = rng.getrandbits(32)
    return r, []


def g_tick_play(rng, k):
    r, mem = g_song_tick(rng, k)
    return r, mem + [(_MUSIC_DEV, _w(_dev(rng)))]


def g_blit_wrap(rng, k):
    r, mem = g_blit_mm(rng, k)
    rs, st = _near_args(rng, r['eax'] & 0xFFFF, r['edx'] & 0xFFFF)
    rs['ds'] = r['ds']
    return rs, mem + st


# The dispatchers' flags are the handler's last (song_track_step and song_tick never test them;
# the translation drops some): not compared.
# Each target that can reach the AdLib comes twice: with the AdLib left out and the stack compared
# (the return addresses and saved registers of every internal call), and with the AdLib, without.
def _both(name, off, kind, gen, what, **kw):
    return [T(name, 0x0000, off, kind, _stk(gen), regs=_SREGS, ports=True, stack=True, what=what + ' (no AdLib; the stack compared)', **kw),
            T(name + '_al', 0x0000, off, kind, gen, regs=_SREGS, ports=True, what=what + ' (every device)', **kw)]


TARGETS += (
    _both('music_ev_escape', 0x85DB, 'near', g_dispatch, 'song_ev_escape: an F7h event on the current device', flags=()) +
    _both('music_ev_sysex', 0x8600, 'near', g_dispatch, 'song_ev_sysex: an F0h event on the current device', flags=()) +
    _both('music_ev_channel', 0x8626, 'near', g_dispatch, 'song_ev_channel: a channel event on the current device', flags=()) +
    _both('music_silence_dev', 0x85B5, 'near', g_stop, 'music_silence', flags=()) +
    _both('music_track_step', 0x873C, 'near', g_track_step, "song_track_step: one track's events up to a nonzero delta (channel, sysex, escape, metas, running status)") +
    _both('music_tracks_prime', 0x87A2, 'near', g_tracks_prime, 'song_tracks_prime: 1-16 tracks, first deltas, the time-0 events') +
    _both('music_song_parse', 0x8809, 'near', g_parse, 'song_parse: MIDI files of 1-16 tracks, good and with bytes changed') +
    _both('music_song_start', 0x87CD, 'near', g_song_start, "song_start (music_play's body): the file parsed, the timer started") +
    _both('music_play', 0x8977, 'near', g_music_play, 'music_play: no music (8000h), or the song stopped, silenced and started') +
    [T('music_tick_end', 0x0000, 0x864C, 'far', g_tick_end, regs=_SREGS, ports=True,
       what="song_tick at the song's end: the replay (parse again, silence) or the stop (the replay pushes the flags: the stack not compared)")] +
    _both('music_tick_play', 0x864C, 'far', g_tick_play, 'song_tick on a random song') +
    _both('music_stop', 0x89A8, 'near', g_stop, 'music_stop: tick channel 0 stopped, the device silenced') + [
    T('music_detect', 0x0000, 0x88E5, 'near', g_detect, regs=_SREGS, ports=True,
      what='music_detect: once only; the MPU-401 and the AdLib present or not (scripted INs; the AdLib probe pushes flags: the stack not compared)'),
    T('music_timer_start', 0x0000, 0x86E9, 'near', g_timer_start, regs=_SREGS, ports=True, stack=True,
      what='song_timer_start: division * 3906 / (tempo >> 8), tick channel 0 started'),
    T('music_timer_restart', 0x0000, 0x8722, 'near', g_timer_start, regs=_SREGS, ports=True, stack=True,
      what='song_timer_restart'),
    T('music_set_device', 0x0000, 0x891E, 'near', g_set_device, regs=_SREGS, ports=True, stack=True,
      what='music_set_device: only from state 1; the lowest bit of the mask, or the speaker'),
    T('music_force_device', 0x0000, 0x892F, 'near', g_force_device, regs=_SREGS, ports=True, stack=True,
      what='music_force_device: the lowest bit of the mask, or the speaker and its tick channel'),
    T('music_playing', 0x0000, 0x8999, 'near', g_playing, regs=_SREGS, stack=True,
      what='music_playing: the live tracks or the plays left, ZF'),
    T('music_ptr_norm', 0x0000, 0x8A23, 'near', g_ptr_norm, regs=_SREGS, stack=True,
      what='song_ptr_norm: DS:SI normalised'),
    T('music_blit_mm_wrap', 0x0000, 0x80AC, 'near', g_blit_wrap, port='nearmode1',
      regs=('esp', 'ds', 'es', 'esi', 'edi', 'ebp'), flags=(), ignore=_DG + _GFXSEG,
      what='blit_mem_to_mem (the wrapper): the far blitter on the stack argument (its own stack bytes differ: GFXBLTMM\'s C, not compared)'),
])
