#!/usr/bin/env python3
"""callorder.py [--max P]: functions below 100 % that make the same calls in another order (auditoria-20261212).
MIT licence.

callset.py looks for calls that only one side makes; two calls with side effects swapped (a sound before the
state change, a free before the last read) keep the same set. For each function whose multiset of call
targets is equal on both sides this prints the pairs of adjacent calls (in address order) of the original
that ours makes in the opposite order. Block layout also moves calls, so the output is a list to review.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from collections import Counter

def seq(F):
    return [c.target for c in sorted(F.calls, key=lambda c: c.off)]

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
            so, su = seq(O[f]), seq(U[f])
            if so == su or Counter(so) != Counter(su) or len(set(so)) < 2:
                continue
            # first position of each target in ours (by occurrence index)
            pos = {}
            cnt = Counter()
            for i, t in enumerate(su):
                pos[(t, cnt[t])] = i; cnt[t] += 1
            cnt = Counter(); keys = []
            for t in so:
                keys.append((t, cnt[t])); cnt[t] += 1
            sw = ['%s>%s' % (keys[i][0][:40], keys[i + 1][0][:40]) for i in range(len(keys) - 1)
                  if keys[i][0] != keys[i + 1][0] and pos[keys[i]] > pos[keys[i + 1]]]
            if sw:
                print('%s\t%s\t%.2f\t%d\t%s' % (n, f, pct[f], len(sw), ' '.join(sw[:6])))

if __name__ == '__main__':
    main()
