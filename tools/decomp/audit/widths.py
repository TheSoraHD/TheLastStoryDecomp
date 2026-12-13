#!/usr/bin/env python3
"""widths.py [--max P]: the same field read or written with another width or kind (auditoria-20261212).
MIT licence.

A field typed u8 in the original and int here (or s16/u16, float/int) still loads from the same offset; the
other bytes come along on PC. For each function below 100 % this collects the access kinds (lbz, lha, lhz,
lwz, lfs, lfd; stb, sth, stw, stfs, stfd) per address (base expression + offset, symex.py) and prints the
addresses that both sides use with disjoint kinds:  unit func pct  address  orig {kinds} | ours {kinds}
"""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from collections import defaultdict

NOISY = re.compile(r'phi|clob|\?|stk|ret\(|sp\b|sp\+')
CLS = {'lbz': 'b', 'stb': 'b', 'lha': 'hs', 'lhz': 'h', 'sth': 'h', 'lwz': 'w', 'stw': 'w', 'lfs': 'fs', 'stfs': 'fs',
       'lfd': 'fd', 'stfd': 'fd', 'psq_l': 'ps', 'psq_st': 'ps'}

def kinds(F):
    out = defaultdict(set)
    for pre, a, off in F.loads:
        if not NOISY.search(a):
            out[a].add(pre)
    for m0, a, v, off in F.stores:
        if not NOISY.search(a):
            out[a].add(m0.rstrip('u').rstrip('x'))
    return out

def cls(s):
    return set(CLS.get(x, x) for x in s)

def main():
    a = sys.argv[1:]
    mx = float(a[a.index('--max') + 1]) if '--max' in a else 99.999
    for n, ours, orig, pct in symex.units():
        want = [f for f, p in pct.items() if p <= mx]
        if not want:
            continue
        try:
            O = symex.load(orig); U = symex.load(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f in want:
            if f not in O or f not in U:
                continue
            ko, ku = kinds(O[f]), kinds(U[f])
            for k in ko:
                if k in ku:
                    co, cu = cls(ko[k]) - {'ps'}, cls(ku[k]) - {'ps'}
                    if co and cu and not (co & cu) and not ({'h', 'hs'} >= co | cu):
                        print('%s\t%s\t%.2f\t%s\t|\torig %s\t|\tours %s' % (n, f, pct[f], k[:70], sorted(ko[k]), sorted(ku[k])))

if __name__ == '__main__':
    main()
