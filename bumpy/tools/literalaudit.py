"""Every place a
string literal reaches a `char *` in the game's C, compiled for the host with clang's
-Wwrite-strings and portcheck.py's flags. A literal is writable in DOS and read-only on the host,
so each place is one to read: does anything write through that pointer?

    ../exhume/.venv/bin/python tools/literalaudit.py            the places, by file
    ... --check                                               exit 1 if a place is not in tools/literalaudit.txt

tools/literalaudit.txt is the list as read (file, line's text, verdict); a new place fails --check
until it is read and added."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXH = (os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume'))
sys.path.insert(0, os.path.join(EXH, 'tools'))
os.chdir(ROOT)
import portcheck                                              # noqa: E402
READ = os.path.join(ROOT, 'tools', 'literalaudit.txt')


def main(a):
    cc = os.environ.get('CC', 'clang')
    import glob
    srcs = sorted(glob.glob(os.path.join(ROOT, 'src', 'game', '*.C')))      # the C the port compiles
    found = []
    for s in srcs:
        r = subprocess.run([cc] + portcheck.FLAGS + ['-Wno-everything', '-Wwrite-strings',
                            '-Wincompatible-pointer-types-discards-qualifiers', '-fsyntax-only', s],
                           capture_output=True, text=True)
        L = open(s, encoding='latin1').read().split('\n')
        for m in re.finditer(r'^(\S+?):(\d+):\d+: warning: .*discards qualifiers', r.stderr, re.M):
            if os.path.abspath(m.group(1)) != os.path.abspath(s): continue
            found.append((os.path.relpath(s, ROOT), int(m.group(2)), L[int(m.group(2)) - 1].strip()))
        if r.returncode: print(f'{s}: did not compile: {r.stderr.strip().splitlines()[-1] if r.stderr.strip() else ""}')
    read = {}
    if os.path.exists(READ):
        for l in open(READ, encoding='latin1'):
            p = l.rstrip('\n').split('\t')
            if len(p) == 3 and not l.startswith('#'): read[(p[0], p[1])] = p[2]
    new = [f for f in found if (f[0], f[2]) not in read]
    if '--check' in a:
        print(f'{len(found)} places a literal reaches a char *, {len(new)} not read' + ''.join(f'\n  {f[0]}:{f[1]}: {f[2]}' for f in new[:10]))
        return 1 if new else 0
    for f in found: print(f'{f[0]}\t{f[1]}\t{f[2]}\t{read.get((f[0], f[2]), "NOT READ")}')
    print(f'{len(found)} places, {len(new)} not read')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
