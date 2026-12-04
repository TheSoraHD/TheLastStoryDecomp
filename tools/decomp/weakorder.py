#!/usr/bin/env python3
"""weakorder.py [-v] <unit...>: order of ALL the functions of our .o (weak copies, implicit destructors and
template instances included) against the original split .o. ordercheck.py only checks the named functions of
the source; an inline destructor or a template instance emitted somewhere else (end of the file) also stops a
unit from linking. Prints the units whose common functions are in another order (first difference) and, with
-v, the whole side-by-side list. Run from the repo root after a build. MIT licence."""
import subprocess, sys


def funcs(path):
    out = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-t', path], capture_output=True, text=True).stdout
    l = []
    for line in out.splitlines():
        if ' F .text' in line:
            p = line.split()
            l.append((int(p[0], 16), p[-1]))
    return [n for a, n in sorted(l)]


args = sys.argv[1:]
verbose = '-v' in args
args = [a for a in args if a != '-v']
for u in args:
    try:
        o = funcs('build/SLSP01/obj/%s.o' % u)
        s = funcs('build/SLSP01/src/%s.o' % u)
    except Exception:
        continue
    so, ss = set(o), set(s)
    o2 = [n for n in o if n in ss]
    s2 = [n for n in s if n in so]
    if o2 == s2:
        if verbose:
            print(u, 'same order')
        continue
    first = next(i for i, (a, b) in enumerate(zip(o2, s2)) if a != b)
    print('%s: misordered at %d: orig %s | ours %s' % (u, first, o2[first], s2[first]))
    if verbose:
        for a, b in zip(o2, s2):
            print(('   ' if a == b else '>> ') + a[:60].ljust(61) + b[:60])
