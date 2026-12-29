#!/usr/bin/env python3
"""enumcount.py [--ajusta] [--meta N]: number of the anonymous enum of chr/control_appear (@enum$N in its RTTI).

The compiler numbers an anonymous enum by the named parameters and inline bodies declared before it, so any change in a
header read by the unit moves it and main.dol stops matching. The headers that only serve to reach the number are in
include/chr/control_appear_headers_unk.h. Without options it prints the number and the difference with the original (24281);
exit code 1 if it is another. With --ajusta it fits the end of the list: takes headers off the end until the number is below
the original and adds small ones until it is exact (1-5 min). Then: rename the six @enum$ symbols of symbols.txt only if the
number is not the one of the original, and build. Needs the build configured (ninja)."""
import concurrent.futures as cf, itertools, os, re, shlex, subprocess, sys, tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
UNIT = 'chr/control_appear'
LIST = os.path.join(ROOT, 'include/chr/control_appear_headers_unk.h')
INC = '#include "chr/control_appear_headers_unk.h"\n'
RX = re.compile(r'^#include "([^"]+)"$', re.M)


def command():
    out = subprocess.run(['ninja', '-t', 'commands', 'build/SLSP01/src/%s.o' % UNIT], cwd=ROOT, capture_output=True, text=True).stdout
    a = shlex.split(out.strip().split('\n')[-1].split(' && ')[0])
    i = a.index('-c')
    return [x for x in a[:i] if x != '-MMD']


def count(headers, cmd, src):
    with tempfile.TemporaryDirectory() as d:
        f = os.path.join(d, 'control_appear.cpp')
        with open(f, 'w') as h:
            h.write(src.replace(INC, ''.join('#include "%s"\n' % x for x in headers)))
        subprocess.run(cmd + ['-c', f, '-o', d], cwd=ROOT, capture_output=True)
        o = os.path.join(d, 'control_appear.o')
        m = re.search(rb'enum\$(\d+)control_appear', open(o, 'rb').read()) if os.path.exists(o) else None
        return int(m.group(1)) if m else None


def fit(sel, goal, cmd, src):
    ex = cf.ThreadPoolExecutor(os.cpu_count() or 1)
    c = lambda s: count(s, cmd, src)
    cur = c(sel)
    if cur is None:
        sys.exit('la lista actual no compila')
    while cur >= goal and sel:
        sel = sel[:-1]
        cur = c(sel)
    allh = []
    for r, _, fs in os.walk(os.path.join(ROOT, 'include')):
        allh += [os.path.relpath(os.path.join(r, f), os.path.join(ROOT, 'include')) for f in fs if f.endswith('.h')]
    rest = sorted(h for h in allh if h not in sel and not h.endswith('_unk.h') and h.split('/')[0] in ('atn', 'chr', 'db', 'game', 'gmk', 'Event', 'MP'))
    gain = {h: (n - cur) if n else 0 for h, n in zip(rest, ex.map(lambda h: c(sel + [h]), rest))}
    while True:
        need = goal - cur
        v = [h for h in gain if h not in sel and 0 < gain[h] <= need]
        cand = [[a] for a in v if gain[a] == need] + [[a, b] for a, b in itertools.combinations(v, 2) if gain[a] + gain[b] == need]
        for s in cand[:80]:
            if c(sel + s) == goal:
                return sel + s
        if not v:
            sys.exit('sin combinacion: faltan %d' % need)
        h = max(v, key=lambda x: gain[x])
        n = c(sel + [h]) or cur
        gain[h] = n - cur
        if 0 < gain[h] < need:
            sel, cur = sel + [h], n
            print('+ %s -> %d' % (h, cur), flush=True)


def main():
    goal = int(sys.argv[sys.argv.index('--meta') + 1]) if '--meta' in sys.argv else 24281
    cmd, src = command(), open(os.path.join(ROOT, 'src', UNIT + '.cpp')).read()
    if INC not in src:
        sys.exit('falta %s en el fuente' % INC.strip())
    text = open(LIST).read()
    sel = RX.findall(text)
    n = count(sel, cmd, src)
    print('@enum$%s, original @enum$%d%s' % (n, goal, '' if n == goal else ' (diferencia %+d)' % ((n or 0) - goal)))
    if n == goal:
        return 0
    if '--ajusta' not in sys.argv:
        return 1
    sel = fit(sel, goal, cmd, src)
    a = text.index('#include "'); b = text.rindex('#include "'); b = text.index('\n', b) + 1
    open(LIST, 'w').write(text[:a] + ''.join('#include "%s"\n' % h for h in sel) + text[b:])
    print('lista de %d cabeceras escrita' % len(sel))
    return 0


if __name__ == '__main__':
    sys.exit(main())
