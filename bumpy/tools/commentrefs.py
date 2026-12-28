#!/usr/bin/env python3
"""commentrefs.py: C function comments that cite a function with no visible link to the one they describe.

For every C function with a comment right above it, each function name in the comment must be called or
mentioned in the body, or must itself mention the function (a caller), or both must appear together in one
initialiser table (a table of handlers). What is left is printed for a reader to judge: a list, not a
verdict (an earlier pass found one wrong comment out of 13 candidates this way). Changes nothing."""
import glob, os, re
txt = {f: open(f).read() for f in sorted(glob.glob('src/*/*.C'))}
PAT = r'^[a-z][\w \*]*\b(\w+)\([^;{]*\)\s*\n\{(.*?)^\}'
body = {}
for f, s in txt.items():
    for m in re.finditer(PAT, s, re.S | re.M):
        body[m.group(1)] = m.group(2)
tables = [m.group(0) for s in txt.values() for m in re.finditer(r'^[\w \*\(\)\[\]]+=\s*\{.*?^\};', s, re.S | re.M)]
n = 0
for f, s in txt.items():
    for m in re.finditer(r'/\*((?:(?!\*/).)*)\*/\s*\n' + PAT[1:], s, re.S | re.M):
        com, name, b = m.groups()
        for x in sorted(set(re.findall(r'\b[a-z_][a-z0-9_]{3,}\b', com))):
            if x == name or x not in body or re.search(r'\b%s\b' % x, b) or re.search(r'\b%s\b' % name, body[x]):
                continue
            if any(re.search(r'\b%s\b' % x, t) and re.search(r'\b%s\b' % name, t) for t in tables):
                continue
            n += 1
            print('%s %s: cites %s | %s' % (os.path.basename(f), name, x, ' '.join(com.split())[:140]))
print('%d citations to judge, %d functions read' % (n, len(body)))
