"""Which of the music player's oddities (A80AC.ASM, an earlier pass's comments) the game's own songs meet.

    python3 tools/midcheck.py [SONG.MID ...]        default: every *.MID of BUMPY_DATA (~/game/data)

A80AC plays standard MIDI files but: (1) a tempo meta (FF 51) after the start is stored and never applied
(song_timer_start runs once); (2) running status is not decoded (a data byte where a status is due is
dropped with the next byte); (3) Dx (channel pressure) is read with two data bytes; (4) notes below 12 get
OPL block 7; (5) an F0 of length 0 or an F7 of length 1 makes mpu_send_run loop 65536 times; (6) the AdLib
handlers take channels 0-8 only. This counts, per song, the events that would meet each: counts only, no
song data is printed. A count of 0 means the oddity is latent for that song.
"""
import os, sys, glob, struct


def varlen(b, i):
    v = 0
    while True:
        c = b[i]; i += 1; v = (v << 7) | (c & 0x7F)
        if c < 0x80: return v, i


def check(path):
    b = open(path, 'rb').read()
    if b[:4] != b'MThd': return None
    fmt, ntrk, div = struct.unpack('>HHH', b[8:14]); i = 8 + struct.unpack('>I', b[4:8])[0]
    n = dict(tracks=0, events=0, tempo_at_0=0, tempo_later=0, running=0, dx=0, low_notes=0, sysex_wrap=0, chan_over_8=0, other_meta=0)
    while i < len(b) and b[i:i + 4] == b'MTrk':
        ln = struct.unpack('>I', b[i + 4:i + 8])[0]; j = i + 8; end = j + ln; i = end; n['tracks'] += 1; t = 0; st = 0
        while j < end:
            d, j = varlen(b, j); t += d; c = b[j]; n['events'] += 1
            if c == 0xFF:
                typ = b[j + 1]; l, j = varlen(b, j + 2)
                if typ == 0x51: n['tempo_later' if t else 'tempo_at_0'] += 1
                elif typ not in (0x2F, 0x20): n['other_meta'] += 1
                j += l
            elif c in (0xF0, 0xF7):
                l, j = varlen(b, j + 1)
                if (c == 0xF0 and l == 0) or (c == 0xF7 and l == 1): n['sysex_wrap'] += 1
                j += l
            else:
                if c < 0x80: n['running'] += 1
                else: st = c; j += 1
                hi = st & 0xF0
                if hi == 0xD0: n['dx'] += 1
                if (st & 0x0F) > 8 and hi in (0x80, 0x90, 0xC0): n['chan_over_8'] += 1
                if hi == 0x90 and b[j] < 12 and b[j + 1]: n['low_notes'] += 1
                j += 1 if hi in (0xC0, 0xD0) else 2
    return fmt, ntrk, div, n


def main(argv):
    files = argv or sorted(glob.glob(os.path.join(os.path.expanduser(os.environ.get('BUMPY_DATA', '~/game/data')), '*.MID')))
    for p in files:
        r = check(p)
        if r is None: print(f'{os.path.basename(p)}: not a standard MIDI file (MThd)'); continue
        fmt, ntrk, div, n = r
        print(f'{os.path.basename(p)}: format {fmt}, {ntrk} tracks, division {div}: ' + ', '.join(f'{k} {v}' for k, v in n.items()))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
