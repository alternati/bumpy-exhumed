#!/usr/bin/env python3
"""hostaudit.py [write-strings | null | all]: two of the port's host-hazard audits (docs/PORT.md, M6,
Exhume's docs/port.md, "Host hazards" and "Null pointers"), over every game source as the port
compiles it (Exhume's portcheck flags):

  write-strings   clang -Wwrite-strings: each place a string literal goes to a pointer the code may
                  write through. DOS lets the write happen; the host faults. (tools/literalaudit.py,
                  lists the literals that ARE written; this lists every place one could be.)
  null            clang's static analyzer (--analyze, the core checkers): each path on which a null
                  or undefined pointer is dereferenced. In DOS a near null reads DS:0; the host faults.

Prints one line a finding, "KIND file:line: message", sorted, then a count for each kind. Exit status 0
always: tests/hostaudit.sh compares the list with the places tools/literalaudit.py has decided."""
import os, re, sys
EX = (os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume'))
sys.path.insert(0, os.path.join(EX, 'tools'))
argv = sys.argv[1:]; sys.argv = sys.argv[:1]
import portcheck, sources

def run(kind, extra, pick):
    out = set()
    for src in sources.all_sources(portcheck.CFG):
        if not src.upper().endswith('.C'): continue
        _, rc, err, _ = portcheck.compile_one(portcheck.host_cc(), src, extra)
        for m in re.finditer(r'^(\S+?):(\d+):\d+: warning: (.*)$', err, re.M):
            if pick(m.group(3)):
                out.add(f'{kind} {os.path.relpath(os.path.join(portcheck.root, m.group(1)), portcheck.root)}:{m.group(2)}: {m.group(3)}')
    return sorted(out)

what = argv[0] if argv else 'all'
res = []
if what in ('write-strings', 'all'):
    res += run('write-strings', ['-Wwrite-strings'], lambda w: 'Wincompatible-pointer-types-discards-qualifiers' in w or 'Wwrite-strings' in w or 'discards qualifiers' in w)
if what in ('null', 'all'):
    res += run('null', ['--analyze', '-Xclang', '-analyzer-output=text'], lambda w: re.search(r'null|[Uu]ninitialized|undefined|garbage', w) is not None)
for r in res: print(r)
for k in ('write-strings', 'null'):
    if what in (k, 'all'): print(f'hostaudit: {k}: {sum(1 for r in res if r.startswith(k + " "))} findings')
