#!/usr/bin/env python3
"""storecmp.py [--unit U] [--min P]: constants stored to the same place and compared with the same value, original
against our object (auditoria-20261212). MIT licence.

With symex.py each store gets (address expression, value expression) and each compare (operand expressions).
Per function, for every address that receives constants in both objects, prints the constants that only one side
stores there (a wrong 0.0f/1.0f/state number); for every expression compared with a constant in both objects,
the constants that only one side compares with (a test against 0.0f instead of 1.0f). objdiff does not see
float constants (it compares labels), and with other registers it may not see the integer ones.
  unit func pct STORE|CMP  where  orig {values} | ours {values}
"""
import os, sys, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

CONST = re.compile(r'^#')
NOISY = re.compile(r'phi|clob|\?|&stk|stk\?|lmw|ret')

def groups(F):
    st = collections.defaultdict(collections.Counter)
    for m0, addr, val, off in F.stores:
        if (CONST.match(val) or ('--values' in sys.argv and not NOISY.search(val))) and not NOISY.search(addr):
            st[(m0[:3], addr)][val] += 1
    cm = collections.defaultdict(collections.Counter)
    for m0, vals, off in F.cmps:
        if len(vals) == 2:
            a, b = vals
            if CONST.match(b) and not CONST.match(a) and not NOISY.search(a):
                cm[(m0[:4], a)][b] += 1
            elif CONST.match(a) and not CONST.match(b) and not NOISY.search(b):
                cm[(m0[:4], b)][a] += 1
    return st, cm

def main():
    a = sys.argv[1:]
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    mn = float(a[a.index('--min') + 1]) if '--min' in a else 0.0
    for n, ours, orig, pct in symex.units():
        if unit and n != unit:
            continue
        try:
            O = symex.load(orig); U = symex.load(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f, p in pct.items():
            if p < mn or f not in O or f not in U:
                continue
            so, co = groups(O[f]); su, cu = groups(U[f])
            for kind, A, B in (('STORE', so, su), ('CMP', co, cu)):
                for k in A:
                    if k not in B:
                        continue
                    x, y = A[k], B[k]
                    if set(x) != set(y):
                        print('%s\t%s\t%.2f\t%s\t%s %s\t|\torig %s\t|\tours %s' % (n, f, p, kind, k[0], k[1][:70],
                              ' '.join(sorted(x)), ' '.join(sorted(y))))

if __name__ == '__main__':
    main()
