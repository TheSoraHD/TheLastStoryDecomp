#!/usr/bin/env python3
# selfcount.py [-v] [--class C]: extern "C" definitions whose first parameter is a pointer to a class defined in
# include/ (fase 6 of the regla 10: methods as members). Prints totals (inline / not inline) and the count per class;
# -v lists every definition as "file fn class self inline". (miembros-20261130)
import re, glob, sys, collections, os
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
classes = set()
for f in glob.glob('include/**/*.h', recursive=True) + glob.glob('include/**/*.hpp', recursive=True):
    for m in re.finditer(r'^\s*(?:class|struct)\s+(\w+)\b[^;\n]*?(?:\{|$)', open(f, errors='ignore').read(), re.M):
        classes.add(m.group(1))
rx = re.compile(r'^extern "C" (inline )?[^\n;(=]*?\b(fn_8[0-9A-F]{7}|\w+)\(\s*(?:const )?((?:\w+::)*(\w+))\s*\*\s*(\w+)\s*[,)][^;{]*\{', re.M)
rows = []
for f in sorted(glob.glob('src/**/*.cpp', recursive=True) + glob.glob('src/**/*.c', recursive=True)):
    s = open(f, errors='ignore').read()
    for m in rx.finditer(s):
        if m.group(4) in classes:
            rows.append((f, m.group(2), m.group(3), m.group(5), bool(m.group(1))))
if '--class' in sys.argv:
    c = sys.argv[sys.argv.index('--class') + 1]
    rows = [r for r in rows if r[2].split('::')[-1] == c]
if '-v' in sys.argv:
    for r in rows:
        print(r[0], r[1], r[2], r[3], 'inline' if r[4] else '-')
ni = [r for r in rows if not r[4]]
print('total %d (not inline %d, inline %d)' % (len(rows), len(ni), len(rows) - len(ni)))
cnt = collections.Counter(r[2] for r in ni)
print('not inline by class:', ', '.join('%s %d' % kv for kv in cnt.most_common(40)))
