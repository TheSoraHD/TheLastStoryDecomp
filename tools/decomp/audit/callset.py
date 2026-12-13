#!/usr/bin/env python3
"""callset.py [--unit U] [--min P]: calls that only one side makes, per function below 100 % (auditoria-20261212).
MIT licence.

A forgotten call (a state change, an effect, a sound) or a call to another function of the same shape does not
always lower objdiff much. This compares the multisets of call targets (bl and tail b, not the save/restore
helpers) of each NONMATCHING function in the original and in our object. Calls through pointers are counted by
their vtable offset. Prints:  unit func pct  orig-only {targets} | ours-only {targets}
"""
import os, sys, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

def targets(F):
    c = collections.Counter()
    for x in F.calls:
        t = x.target
        if t.startswith('ptr:'):
            m = re.search(r'\+(\d+)\]$', t)
            t = 'vcall+%s' % (m.group(1) if m else '?')
        c[t] += 1
    return c

def main():
    a = sys.argv[1:]
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    mn = float(a[a.index('--min') + 1]) if '--min' in a else 0.0
    for n, ours, orig, pct in symex.units():
        if unit and n != unit:
            continue
        want = [f for f, p in pct.items() if mn <= p < 100.0]
        if not want:
            continue
        try:
            O = symex.load(orig); U = symex.load(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f in want:
            if f not in O or f not in U:
                continue
            co, cu = targets(O[f]), targets(U[f])
            mo, mu = co - cu, cu - co
            if mo or mu:
                fmt = lambda c: ' '.join('%sx%d' % (k[:60], v) for k, v in sorted(c.items()))
                print('%s\t%s\t%.2f\torig-only %s\t|\tours-only %s' % (n, f, pct[f], fmt(mo), fmt(mu)))

if __name__ == '__main__':
    main()
