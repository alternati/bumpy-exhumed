"""map/structs/<tag>_s.py for every struct of src/include/bumpy.h (structrec.py's spec files).

    python3 tools/structspecs.py --write    regenerate every spec from the header
    python3 tools/structspecs.py --check    exit 1 unless every struct has a spec that is the header's
                                            text (comment and definition), and no spec is left for a struct that is gone

A spec is `KIND = 'struct'; TAG = ...; HEADER = 'bumpy.h'` and TEXT = the comment block right above the
definition (if any) and the definition line with its trailing comment. The header is the truth: a struct
renamed or changed there (s_A0D8 -> s_level) is followed by --write; --check is the control
(controls/structspecs.sh). map/structs/* is in [rename] also: the comments name symbols.
"""
import os, re, sys, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HDR = os.path.join(ROOT, 'src', 'include', 'bumpy.h'); OUT = os.path.join(ROOT, 'map', 'structs')


def specs():
    L = open(HDR, encoding='latin1').read().split('\n'); out = {}
    for i, l in enumerate(L):
        m = re.match(r'struct (\w+) \{.*\};', l)
        if not m: continue
        j = i
        if i and L[i - 1].rstrip().endswith('*/'):           # the comment block right above
            j = i - 1
            while not L[j].lstrip().startswith('/*'): j -= 1
        text = '\n'.join(L[j:i + 1])
        out[m.group(1)] = (f"KIND = 'struct'; TAG = '{m.group(1)}'; HEADER = 'bumpy.h'\nTEXT = r'''{text}'''\n", l)
    return out


def main(argv):
    want = specs(); have = {os.path.basename(p)[:-5]: p for p in glob.glob(os.path.join(OUT, '*_s.py'))}
    if '--write' in argv:
        for tag, (body, _) in want.items(): open(os.path.join(OUT, tag + '_s.py'), 'w', encoding='latin1').write(body)
        for tag in set(have) - set(want): os.remove(have[tag])
        print(f'{len(want)} specs written'); return 0
    bad = [f'no spec for {t}' for t in sorted(set(want) - set(have))] + [f'spec without a struct: {t}' for t in sorted(set(have) - set(want))]
    for tag in sorted(set(want) & set(have)):
        if want[tag][0] != open(have[tag], encoding='latin1').read(): bad.append(f'{tag}: the spec is not the header\'s text')
    print('; '.join(bad) if bad else f'{len(want)} structs, {len(want)} specs agree with bumpy.h')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
