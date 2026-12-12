#!/usr/bin/env python3
"""fieldset.py [--unit U] [--max P]: fields read or written by only one side, next to one of the other side
(auditoria-20261212). MIT licence.

A wrong member (mParts.mData[1] for [0], m658 for m654) keeps the code shape. For each function below 100 %
this collects the addresses (base expression + offset, symex.py) of every load and store in both objects and
prints the ones that only one side uses when the other side uses the same base at an offset at most 8 bytes
away and not used by the first one:  unit func pct  kind base  orig {offsets} | ours {offsets}
"""
import os, sys, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

NOISY = re.compile(r'phi|clob|\?|stk|sp\b|sp\+|lmw|ret\(')

def addrs(F):
    out = collections.defaultdict(set)
    for pre, a, off in F.loads:
        m = re.match(r'^(.*)\+(-?\d+)$', a)
        if m and not NOISY.search(m.group(1)):
            out[('L' + pre[1:2], m.group(1))].add(int(m.group(2)))
    for m0, a, v, off in F.stores:
        m = re.match(r'^(.*)\+(-?\d+)$', a)
        if m and not NOISY.search(m.group(1)):
            out[('S' + m0[2:3], m.group(1))].add(int(m.group(2)))
    return out

def main():
    a = sys.argv[1:]
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    mx = float(a[a.index('--max') + 1]) if '--max' in a else 99.999
    for n, ours, orig, pct in symex.units():
        if unit and n != unit:
            continue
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
            ao, au = addrs(O[f]), addrs(U[f])
            for k in ao:
                if k not in au:
                    continue
                xo, xu = ao[k] - au[k], au[k] - ao[k]
                near = [(i, j) for i in xo for j in xu if 0 < abs(i - j) <= 8]
                if near:
                    print('%s\t%s\t%.2f\t%s %s\t|\torig %s\t|\tours %s' % (n, f, pct[f], k[0], k[1][:60],
                          sorted(xo), sorted(xu)))

if __name__ == '__main__':
    main()
