#!/usr/bin/env python3
r"""Per-routine coverage of the port's assembly routines (M7's exit test, docs/PORT.md: "coverage
shows each routine on one side only").

Every routine of the assembly modules is hand-written C in the port, reached through one row of the
glue table (src/port/sys/glue.c's table and the sys/*.glue files it includes). This tool reads the
rows and checks, for each:

  - one side only: no translated module is left (src/port/asm2c_spec.py's MODULES is empty), no two
    rows name the same entry point (segment, offset), and every row's function is defined once in
    src/port/sys;
  - reached (its row's function, or the static *_body it wraps, which the module's own C calls
    directly): by the replay sessions (each identical to its DOS golden), or else by the routine
    fuzzing (each case compared with the original bytes in DOS), read from the profiles Exhume's
    tools/coverage.py leaves in build/coverage (replay.profdata: the sessions; all.profdata: the
    sessions and the fuzzing);
  - a row reached by neither fails, unless UNREACHED below lists it with the reason.

It writes docs/ROUTINES.md (one line per routine: how it is proved) and exits non-zero on a failure.
`--plant NAME` takes NAME out of UNREACHED and writes nothing (tests/routinecov.sh: must fail).
Run Exhume's tools/coverage.py first (the coverage build, the sessions and the fuzzing: about 25
minutes); this tool only reads its profiles (tests/routinecov.sh runs both).
"""
import collections, glob, json, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYS = os.path.join(ROOT, 'src', 'port', 'sys')
COV = os.path.join(ROOT, 'build', 'coverage')
OBJS = [os.path.join(ROOT, 'build', 'port-cov', 'bumpyport'), os.path.join(ROOT, 'build', 'fuzz-cov', 'fuzzhost')]
DOC = os.path.join(ROOT, 'docs', 'ROUTINES.md')

# Rows that neither the sessions nor the fuzzing reach, each with the reason it is accepted. A row
# leaves this list when a session or a fuzz target reaches it (the tool then says the entry is stale).
UNREACHED = {
    'gfxmode_video_menu_far': 'the start-up video menu (int 10h text mode, BIOS keys): the sessions replay the recorded '
                              'choice; tests/textmenu.sh checks its screen in the port (Linux and Windows) cell by '
                              'cell against the text the game prints; the fuzz\'s DOS side stops at BIOS calls',
    'gfxs_video_menu': 'the stub of _video_menu_far (a far call and retn): reached only through the menu, as above',
    'sndmenu_sound_menu_far': 'the start-up sound menu (BIOS text and keys): controls/sndmenu.sh checks its screen and '
                              'each choice (F5-F8) against SNDMENU.ASM\'s code and data; the sessions replay the choice',
    'fars_sound_menu': 'the stub of _sound_menu_far: reached only through the menu, as above',
    'joykey_kbhit_dos': 'dead in the original: nothing calls it (JOYKEY.ASM, kbhit_dos; no caller in the game or the '
                        'assembly); int 21h 0Bh, which the fuzz\'s DOS side does not model',
    'joykey_dos_getch': 'called only by kbhit_dos (dead, above); int 21h 08h, not modelled by the fuzz\'s DOS side',
    'sprites_spr_mode_abort': 'the end of the program (text mode, int 21h 02h, int 20h) on a sprite step the EGA '
                              'blitter does not know, or in video mode 4 (every table\'s fifth entry), which the game never sets: its menu '
                              'sets 1 (F2) or 2 (F3)',
}

ROW = re.compile(r'\{\s*(0x[0-9A-Fa-f]+),\s*(0x[0-9A-Fa-f]+),\s*(\w+),\s*"([^"]*)"\s*\}')
GLUE = re.compile(r'^GLUE\(\s*(0x[0-9A-Fa-f]+),\s*(0x[0-9A-Fa-f]+),\s*(\w+),\s*"([^"]*)"\s*\)', re.M)


def rows():
    """(segment, offset, function, name, file) for every row of the glue table, in its order."""
    text = open(os.path.join(SYS, 'glue.c')).read()
    out = [(int(s, 16), int(o, 16), f, n, 'glue.c') for s, o, f, n in ROW.findall(text) if f != '0']
    for inc in dict.fromkeys(re.findall(r'^#include "(\w+\.glue)"', text, re.M)):   # each is included twice
        g = open(os.path.join(SYS, inc)).read()
        out += [(int(s, 16), int(o, 16), f, n, inc) for s, o, f, n in GLUE.findall(g)]
    return out


def llvm_cov():
    for c in ['llvm-cov'] + sorted(glob.glob('/usr/lib/llvm-*/bin/llvm-cov'), reverse=True) + \
             sorted(glob.glob('/usr/bin/llvm-cov-*'), reverse=True):
        p = shutil.which(c) or (c if os.path.isfile(c) else None)
        if p: return p
    sys.exit('routinecov.py: no llvm-cov')


def counts(profdata):
    """{(file, function): calls} for the functions defined in src/port/sys, over both objects (a
    static function's name is not unique: masked_body is in bltmm.c and bltpm.c)"""
    cmd = [llvm_cov(), 'export', '-format=text', '-skip-expansions', f'-instr-profile={profdata}', OBJS[0]]
    for o in OBJS[1:]: cmd += ['-object', o]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: sys.exit('routinecov.py: llvm-cov export failed\n' + r.stderr[-2000:])
    out = {}
    for fn in json.loads(r.stdout)['data'][0]['functions']:
        path = os.path.abspath(fn['filenames'][0])
        if not path.startswith(SYS + os.sep): continue
        key = (os.path.basename(path), fn['name'].split(':')[-1])
        out[key] = max(out.get(key, 0), fn['count'])
    return out


def definitions():
    """{function: [(file, the functions named *_body it calls)]} for the non-static functions of
    src/port/sys/*.c. A glue row's function is often a thin entry around a static body that the
    module's own C calls directly (GFXMODE's dispatcher calls palette_apply_ega_body, not the row's
    gfxmode_palette_apply_ega): the routine counts as reached when its entry or its body ran."""
    out = {}
    for path in sorted(glob.glob(os.path.join(SYS, '*.c'))):
        if path.endswith('glue.c'): continue
        text = open(path).read()
        for m in re.finditer(r'^(?!static)[A-Za-z_][\w \*]*?\b(\w+)\s*\(\s*void\s*\)\s*\{', text, re.M):
            depth, i = 1, m.end()
            while depth and i < len(text):
                depth += {'{': 1, '}': -1}.get(text[i], 0); i += 1
            calls = set(re.findall(r'\b(\w+_body)\s*\(', text[m.end():i]))
            out.setdefault(m.group(1), []).append((os.path.basename(path), calls))
    return out


def main(argv):
    if argv[:1] == ['--plant']:   # the control's planted failure: one listed routine taken out, no page written
        del UNREACHED[argv[1]]
    sys.path.insert(0, os.path.join(ROOT, 'src', 'port'))
    import asm2c_spec
    fails = []
    if asm2c_spec.MODULES:
        fails.append(f'{len(asm2c_spec.MODULES)} translated module(s) left in asm2c_spec.MODULES')
    rs = rows()
    seen = {}
    for s, o, f, n, src in rs:
        if (s, o) in seen: fails.append(f'{s:04X}:{o:04X} ({n}) has two rows: {seen[(s, o)]} and {f}')
        seen[(s, o)] = f
    defs = definitions()
    for f in sorted({r[2] for r in rs}):
        if len(defs.get(f, [])) != 1:
            fails.append(f'{f}: defined {len(defs.get(f, []))} times in src/port/sys ({", ".join(d[0] for d in defs.get(f, []))})')
    for p in ('replay', 'all'):
        if not os.path.exists(os.path.join(COV, p + '.profdata')):
            sys.exit(f'routinecov.py: no build/coverage/{p}.profdata: run Exhume\'s tools/coverage.py first')
    rep, allc = counts(os.path.join(COV, 'replay.profdata')), counts(os.path.join(COV, 'all.profdata'))
    table, tally = [], {'sessions': 0, 'fuzzing': 0, 'listed': 0, 'NONE': 0}
    # a body two rows wrap (bltmm.c's logic_body: and, or, xor) proves neither row on its own
    uses = collections.Counter((d[0][0], b) for f in {r[2] for r in rs} for d in [defs.get(f)] if d and len(d) == 1
                               for b in d[0][1])
    for s, o, f, n, src in rs:
        file, bodies = defs[f][0] if len(defs.get(f, [])) == 1 else (None, set())
        bodies = {b for b in bodies if uses[(file, b)] == 1}
        keys = [(file, f)] + [(file, b) for b in sorted(bodies)]
        via = lambda c: next((k[1] for k in keys if c.get(k)), None)
        if (file, f) not in allc:
            fails.append(f'{f} ({n}): not in the coverage build'); how, by = 'NONE', None
        elif via(rep): how, by = 'sessions', via(rep)
        elif via(allc): how, by = 'fuzzing', via(allc)
        elif f in UNREACHED: how, by = 'listed', None
        else:
            how, by = 'NONE', None
            fails.append(f'{f} ({n}, {s:04X}:{o:04X}): reached by no session and no fuzz target')
        if how in ('sessions', 'fuzzing') and f in UNREACHED:
            fails.append(f'{f}: listed in UNREACHED but the {how} reach it (stale entry)')
        tally[how] += 1
        table.append((s, o, n, f, src, how, by if by != f else None))
    for f in sorted(set(UNREACHED) - {r[2] for r in rs}):
        fails.append(f'{f}: listed in UNREACHED but no row names it')

    why = {'sessions': 'the sessions', 'fuzzing': 'the fuzzing only', 'listed': 'neither (listed)', 'NONE': 'NEITHER'}
    lines = ['# Routines', '',
             'Generated by tools/routinecov.py; do not edit. Every routine of the assembly modules, one row of the '
             'glue table each (src/port/sys/glue.c and the sys/*.glue files), and what proves its hand-written C: '
             'the replay sessions (each identical to its DOS golden), or else the routine fuzzing (each case '
             'compared with the original bytes in DOS), measured by Exhume\'s tools/coverage.py. No module is '
             'translated (src/port/asm2c_spec.py\'s MODULES is empty), so each routine has one implementation. '
             'A routine counts as reached when its row\'s function ran, or the `*_body` function it wraps, which '
             'the module\'s own C calls directly (named in the last column; a body two rows share counts for neither).', '',
             f'{len(rs)} routines: {tally["sessions"]} reached by the sessions, {tally["fuzzing"]} by the fuzzing only, '
             f'{tally["listed"]} by neither and listed with a reason, {tally["NONE"]} by neither and not listed.', '',
             '| Entry | Name | C function | Row in | Proved by |', '| --- | --- | --- | --- | --- |']
    for s, o, n, f, src, how, body in table:
        lines.append(f'| {s:04X}:{o:04X} | `{n}` | `{f}` | {src} | {why[how]}' + (f' (its body, `{body}`)' if body else '') + ' |')
    if UNREACHED:
        lines += ['', '## Reached by neither, and why', '']
        lines += [f'- `{f}`: {r}' for f, r in sorted(UNREACHED.items())]
    if not argv: open(DOC, 'w').write('\n'.join(lines) + '\n')
    print(f'routinecov: {len(rs)} routines, {tally["sessions"]} by the sessions, {tally["fuzzing"]} by the fuzzing only, '
          f'{tally["listed"]} listed, {tally["NONE"]} by neither' + ('' if argv else '; written to docs/ROUTINES.md'))
    for x in fails: print('  FAIL ' + x)
    print('routinecov: ' + ('FAILED' if fails else 'ok'))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
