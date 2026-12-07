"""Compares two port-write logs device by device, write for write (docs/PORT.md, M5): the
lines "DEVICE PORT VALUE" that the port writes with BUMPY_PORTLOG (src/port/sys/portlog.c), and
that a DOS-side log in the same format would give. Each device's writes are compared in order;
the order between devices is not (a write to the speaker and one to the AdLib in the same tick may
come in either order without a difference a listener could hear).

    python3 tools/portlog.py A.LOG B.LOG

Writes to 43h that command the PIT's channel 0 or 1 (TIMER.ASM's install sets channel 0 to 500 Hz;
the port's timer is C and makes none) are left out: only channel 2 drives the speaker.

Writes to 61h are compared on bits 0-3: on an AT bits 4-7 of port B are read-only status (the
refresh toggle, timer 2's output), and a read-modify-write (in al,61h; and al,0FCh; out 61h,al)
writes back whatever it read there, which a write cannot change.

Prints one line a device (identical, or the first difference with its index) and exits 0 when
every device is identical."""
import sys


def load(p):
    d = {}
    for n, line in enumerate(open(p)):
        f = line.split()
        if len(f) != 3: sys.exit(f'portlog.py: {p}:{n + 1}: not "DEVICE PORT VALUE"')
        if f[1] == '43' and int(f[2], 16) >> 6 != 2: continue   # a PIT command for channel 0 or 1: the timer, not the speaker
        if f[1] == '61': f[2] = '%02X' % (int(f[2], 16) & 0x0F)   # port B: bits 4-7 are read-only on an AT; a read-modify-write carries what was read
        d.setdefault(f[0], []).append((f[1], f[2]))
    return d


def main():
    if len(sys.argv) != 3: sys.exit(__doc__)
    a, b = load(sys.argv[1]), load(sys.argv[2])
    ok = True
    for dev in sorted(set(a) | set(b)):
        x, y = a.get(dev, []), b.get(dev, [])
        i = next((i for i in range(min(len(x), len(y))) if x[i] != y[i]), None)
        if i is None and len(x) == len(y):
            print(f'{dev}: identical, {len(x)} writes')
            continue
        ok = False
        if i is None:
            print(f'{dev}: {len(x)} writes against {len(y)}; the first {min(len(x), len(y))} identical')
        else:
            print(f'{dev}: write {i} differs: {x[i][0]}<{x[i][1]} against {y[i][0]}<{y[i][1]} ({len(x)} and {len(y)} writes)')
    print('identical' if ok else 'differences')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
