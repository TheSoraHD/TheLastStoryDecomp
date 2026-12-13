#!/usr/bin/env python3
"""onlystores.py [--max P] [--side orig|ours] [--globals] [--loads]: stores that only one side makes (auditoria-20261212). MIT licence.

storecmp.py compares the values stored at an address both sides write; a store the C left out (the original
clears a member that the decomp never touches) has no pair. For each function below 100 % this prints the
store addresses (base expression + offset, symex.py; stack and unresolved bases left out) that one side
writes and the other never writes nor reads (`--globals`: also through globals the other side never uses;
`--loads`: the loads instead of the stores, a test or a value the C left out):  unit func pct side address values
"""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from collections import defaultdict

NOISY = re.compile(r'phi|clob|\?|stk|ret\(|sp\b|sp\+|lq\[|mulli|add\(|slwi|subf|&bss')

def stores(F):
    out = defaultdict(set)
    if '--loads' in sys.argv:
        for pre, a, off in F.loads:
            if not NOISY.search(a):
                out[a].add(pre)
        return out
    for m0, a, v, off in F.stores:
        if not NOISY.search(a):
            out[a].add(v)
    return out

def touched(F):
    t = set(a for m0, a, v, off in F.stores)
    t |= set(a for pre, a, off in F.loads)
    return t

def main():
    a = sys.argv[1:]
    mx = float(a[a.index('--max') + 1]) if '--max' in a else 99.999
    side = a[a.index('--side') + 1] if '--side' in a else 'orig'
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
            A, B = (O[f], U[f]) if side == 'orig' else (U[f], O[f])
            sa, tb = stores(A), touched(B)
            # bases that the other side uses at all (an inline difference moves whole objects)
            bases = set(re.sub(r'\+-?\d+$', '', x) for x in tb)
            for addr, vals in sorted(sa.items()):
                if addr in tb:
                    continue
                base = re.sub(r'\+-?\d+$', '', addr)
                if base not in bases and not ('--globals' in sys.argv and base.startswith(('lwz[&', '&'))):
                    continue
                print('%s\t%s\t%.2f\t%s\t%s\t%s' % (n, f, pct[f], side, addr[:70], ' '.join(sorted(v[:40] for v in vals))[:120]))

if __name__ == '__main__':
    main()
