#!/usr/bin/env python3
"""casemap.py [--max P]: switch cases compiled as compare chains that run another body (auditoria-20261212).
MIT licence.

jtcmp.py checks the jump tables; a small switch is a chain of `cmpwi rX, N; beq L`. Two case labels swapped
together with their bodies keep the same compares and the same bodies, and objdiff only sees moved code.
For each function below 100 % this maps (compared expression, N) to the first call of the block at L (until
an unconditional branch) in both objects and prints the values that reach a different first call:
  unit func pct  expr == N  orig call | ours call
"""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

NOISY = re.compile(r'phi|clob|\?|stk|ret\(')

def firstcall(ins, idx, k):
    for off, mn, ops, rel in ins[k:k + 40]:
        if mn == 'bl' and rel:
            return symex._plain(rel[1])
        if mn in ('b', 'blr', 'bctr', 'bctrl'):
            return None
    return None

def cases(F):
    ins = F.insns; idx = {off: k for k, (off, mn, ops, rel) in enumerate(ins)}
    cm = {off: vals for m0, vals, off in F.cmps}
    out = {}
    for k, (off, mn, ops, rel) in enumerate(ins):
        if not mn.startswith('cmp') or off not in cm:
            continue
        vals = cm[off]
        if len(vals) != 2 or not vals[1].startswith('#') or NOISY.search(vals[0]):
            continue
        for off2, mn2, ops2, rel2 in ins[k + 1:k + 3]:
            m2 = mn2.rstrip('+-')
            if m2 in ('beq', 'bne'):
                t = ops2.split(',')[-1].strip()
                try:
                    tgt = int(t, 16)
                except ValueError:
                    break
                if m2 == 'beq' and tgt in idx:
                    out[(vals[0], vals[1])] = firstcall(ins, idx, idx[tgt])
                elif m2 == 'bne':
                    out[(vals[0], vals[1])] = firstcall(ins, idx, k + 2)
                break
            if mn2.startswith('b'):
                break
    return out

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
            co, cu = cases(O[f]), cases(U[f])
            for key, v in co.items():
                w = cu.get(key)
                if v and w and v != w:
                    print('%s\t%s\t%.2f\t%s == %s\t%s | %s' % (n, f, pct[f], key[0][:50], key[1], v[:40], w[:40]))

if __name__ == '__main__':
    main()
