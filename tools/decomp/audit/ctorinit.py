#!/usr/bin/env python3
"""ctorinit.py: members that the original constructor writes and ours never writes (auditoria-20261212).
MIT licence.

A member left uninitialized in a constructor keeps whatever the heap had: on the Wii the arenas may come
back cleared, on PC not. For every constructor (`__ct__`) below 100 % this collects the offsets of `this`
written by each side (all stores, paired-single stores as two words; symex.py) and prints the words the
original writes that ours does not write at all:  unit ctor pct offsets
"""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

W = {'stb': 1, 'stbx': 1, 'stbu': 1, 'sth': 2, 'sthx': 2, 'sthu': 2, 'stfd': 8, 'stfdx': 8, 'stfdu': 8}

def words(F):
    out = set()
    for m0, a, v, off in F.stores:
        m = re.match(r'^p3\+(-?\d+)$', a)
        if not m:
            continue
        o = int(m.group(1))
        w = W.get(m0.rstrip('.'), 4)
        for b in range(o, o + w):
            out.add(b // 4 * 4)
    return out

for n, ours, orig, pct in symex.units():
    want = [f for f, p in pct.items() if p < 100 and f.startswith('__ct__')]
    if not want:
        continue
    try:
        O = symex.load(orig); U = symex.load(ours)
    except Exception as ex:
        sys.stderr.write('%s: %s\n' % (n, ex)); continue
    for f in want:
        if f not in O or f not in U:
            continue
        miss = sorted(words(O[f]) - words(U[f]))
        if miss:
            print('%s\t%s\t%.2f\t%s' % (n, f, pct[f], ' '.join('0x%X' % x for x in miss[:30])))
