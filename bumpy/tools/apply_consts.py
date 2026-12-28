#!/usr/bin/env python3
"""Name the constants of assembly sources from a list of places. One row per place:
    FILE<TAB>LINE<TAB>TOKEN<TAB>NAME<TAB>PROOF
TOKEN is the literal as written on that line (003C4h); NAME replaces it there and `NAME equ VALUE ; PROOF`
goes into a block before the file's first line that is not a comment. A row is REFUSED (and listed) when
- the token is not exactly once a whole word of the line's code part (before `;`), or the line is data
  (db/dw/dd);
- the name is not UPPER_SNAKE, is a word of the file already, or is a word TASM reserves;
- the name stands for two values in the file (the first value wins).
Line numbers are those of the file before the block is inserted: all the rows of a file are applied in
one run, and a second run on the same file is refused unless the list is marked with the line shift
(--shift N: the rows' line numbers + N). Names only: `make check` proves the bytes afterwards.
    python3 tools/apply_consts.py LIST.tsv [--only FILE] [--dry] [--shift N]"""
import re, sys, collections
RESERVED = set('''AX BX CX DX SI DI BP SP AL AH BL BH CL CH DL DH CS DS ES SS BYTE WORD DWORD PTR NEAR FAR SHORT OFFSET
SEG EQU DB DW DD DUP PROC ENDP SEGMENT ENDS END PUBLIC EXTRN ASSUME GROUP ORG INCLUDE LABEL MOD SHL SHR AND OR XOR NOT
HIGH LOW TYPE SIZE LENGTH THIS STRUC MACRO ENDM IF ELSE ENDIF JUMPS NOJUMPS LOCALS IDEAL MASM MODEL CODE DATA STACK
CONST NOTHING AT COMMON PRIVATE PARA PAGE WIDTH MASK EQ NE LT GT LE GE ST C PASCAL BASIC FORTRAN PROLOG NAME TITLE
RECORD UNION ARG LOCAL USES GLOBAL COMM INT OUT IN'''.split())


def val(tok):
    t = tok.lower()
    return int(t[:-1], 16) if t.endswith('h') else int(t)


def main(argv):
    opt = lambda k: argv[argv.index(k) + 1] if k in argv else None
    only, dry, shift = opt('--only'), '--dry' in argv, int(opt('--shift') or 0)
    rows = collections.defaultdict(list)
    for l in open(argv[0], encoding='latin1'):
        f = l.rstrip('\n').split('\t')
        if len(f) < 4 or l.startswith('#'): continue
        if only and f[0] != only: continue
        rows[f[0]].append((int(f[1]) + shift, f[2], f[3], f[4] if len(f) > 4 else ''))
    total = refused = 0
    for src, rr in rows.items():
        L = open(src, encoding='latin1').read().split('\n'); words = set(w.upper() for w in re.findall(r'\w+', '\n'.join(L)))
        if 'named constants (each proved' in '\n'.join(L) and not shift:
            print(f'{src}: REFUSED whole: it has a constants block already (use --shift)'); refused += len(rr); continue
        names = {}; proof = {}; places = collections.Counter(); bad = []
        for ln, tok, name, why in rr:
            if not (1 <= ln <= len(L)): bad.append((ln, tok, name, 'no such line')); continue
            code = L[ln - 1].split(';')[0]
            if re.match(r'\s*(\w+\s+)?(db|dw|dd)\b', code, re.I): bad.append((ln, tok, name, 'a data line')); continue
            if len(re.findall(r'(?<![\w$])%s(?![\w$])' % re.escape(tok), code)) != 1: bad.append((ln, tok, name, 'token not exactly once')); continue
            if not re.fullmatch(r'[A-Z][A-Z0-9_]*', name) or name in RESERVED: bad.append((ln, tok, name, 'not a usable name')); continue
            if name not in names and name in words: bad.append((ln, tok, name, 'a word of the file already')); continue
            try: v = val(tok)
            except ValueError: bad.append((ln, tok, name, 'not a number')); continue
            if names.setdefault(name, v) != v: bad.append((ln, tok, name, f'the name is {names[name]:X}h elsewhere')); continue
            proof.setdefault(name, why)
            L[ln - 1] = re.sub(r'(?<![\w$])%s(?![\w$])' % re.escape(tok), name, code, count=1) + L[ln - 1][len(code):]
            places[name] += 1
        for b in bad: print(f'{src}:{b[0]}: REFUSED {b[1]} -> {b[2]}: {b[3]}')
        refused += len(bad); total += sum(places.values())
        used = [n for n in names if places[n]]
        if used:
            at = next(i for i, l in enumerate(L) if l.strip() and not l.lstrip().startswith(';'))
            w = max(len(n) for n in used)
            blk = ['; named constants (each proved by the code that uses it)'] if not shift else ['; named constants (second list)']
            for n in sorted(used, key=lambda n: (n.split('_')[0], names[n], n)):
                v = names[n]; h = f'{v:X}h'; h = h if h[0].isdigit() else '0' + h
                blk.append(f'{n.ljust(w)}\tequ\t{h}' + (f'\t; {proof[n]}' if proof[n] else ''))
            L[at:at] = blk + ['']
            print(f'{src}: {len(used)} names at {sum(places.values())} places; {len(blk) + 1} lines inserted at line {at + 1}')
        if not dry: open(src, 'w', encoding='latin1').write('\n'.join(L))
    print(f'apply_consts: {total} places named, {refused} rows refused' + (' (dry run: nothing written)' if dry else ''))


if __name__ == '__main__':
    main(sys.argv[1:])
