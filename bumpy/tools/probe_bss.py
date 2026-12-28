"""Compile small C files with Turbo C 1.01 (emu2, Exhume dosrun.mjs) and print each file's _BSS publics
in offset order. Usage: probe.py NAME=SOURCE ... (SOURCE: C text, ';' joins lines)"""
import os, sys, subprocess, tempfile
X = os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume')
E = os.path.join(X, 'tools'); sys.path.insert(0, E); import omf
TC = os.path.abspath(os.environ.get('EXHUME_TC') or os.path.join(X, 'toolchain/borland-tc101/TC'))
tmp = tempfile.mkdtemp(prefix='probe-'); cmd = ['node', os.path.join(E, 'dosrun.mjs'), tmp, '-t', '120', '--stage', TC]
cases = [a.split('=', 1) for a in sys.argv[1:]]
for i, (n, src) in enumerate(cases):
    p = os.path.join(tmp, f'src{i}.c'); open(p, 'w').write(src.replace(';;', ';\n') + '\n')
    cmd += ['-f', f'{p}=P{i}.C', '-c', f'TCC -c -mc -G -O -N -Z -IC:\\ P{i}.C > P{i}.LOG', '-O', f'P{i}.OBJ', '-O', f'P{i}.LOG']
r = subprocess.run(cmd, capture_output=True, text=True)
for i, (n, src) in enumerate(cases):
    o = os.path.join(tmp, f'P{i}.OBJ')
    if not os.path.exists(o): print(n, 'NO OBJ', open(os.path.join(tmp, f'P{i}.LOG')).read()[-300:] if os.path.exists(os.path.join(tmp, f'P{i}.LOG')) else r.stdout[-300:]); continue
    pub = omf.publics(open(o, 'rb').read())
    print(n + ': ' + ' '.join(f'{k.lstrip("_")}@{v[1]}' for k, v in sorted(pub.items(), key=lambda kv: kv[1][1]) if not k.startswith('_f')))
