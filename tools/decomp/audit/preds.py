#!/usr/bin/env python3
"""preds.py [--max P] [--unit U]: compare predicates that only one side has (auditoria-20261212). MIT licence.

An off-by-one in a condition (`>` for `>=`, `<` for `<=`) keeps the code shape: one branch mnemonic changes.
For each compare (cmp*/fcmp*) symex.py gives the two operands; the next conditional branch (through a cror
for the float >= and <=) gives the relation. The predicate is made canonical (operands sorted, relation and
its negation merged, since the block layout may invert the branch) and the multisets of both sides are
compared. Prints the predicates over the same operands whose relation differs:
  unit func pct  operands  orig {relations} | ours {relations}
"""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from collections import Counter, defaultdict

NEG = {'lt': 'ge', 'ge': 'lt', 'gt': 'le', 'le': 'gt', 'eq': 'ne', 'ne': 'eq'}
SWAP = {'lt': 'gt', 'gt': 'lt', 'le': 'ge', 'ge': 'le', 'eq': 'eq', 'ne': 'ne'}
NOISY = re.compile(r'phi|clob|\?|stk|ret\(|sp\b|sp\+')

def rel_after(insns, k):
    cror = None
    for off, mn, ops, rel in insns[k + 1:k + 6]:
        m = mn.rstrip('+-')
        if m in ('cror', 'crnor'):
            # cror 2, 1, 2 -> eq := gt|eq ; cror 2, 0, 2 -> eq := lt|eq
            o = [x.strip() for x in ops.split(',')]
            s = set(o[1:])
            if s in ({'1', '2'}, {'cr0gt', 'cr0eq'}, {'gt', 'eq'}):
                cror = 'ge'
            elif s in ({'0', '2'}, {'cr0lt', 'cr0eq'}, {'lt', 'eq'}):
                cror = 'le'
            else:
                return None
            if m == 'crnor':
                cror = NEG[cror]
            continue
        if m.startswith(('bl', 'bctr')) or m == 'b':
            return None
        if m.startswith('b') and m[1:3] in ('lt', 'gt', 'eq', 'ne', 'le', 'ge'):
            r = m[1:3]
            if cror:
                return cror if r == 'eq' else NEG[cror] if r == 'ne' else None
            return r
        if m.startswith(('cmp', 'fcmp')):
            return None
    return None

def preds(F):
    out = defaultdict(Counter)
    idx = {off: k for k, (off, mn, ops, rel) in enumerate(F.insns)}
    for m0, vals, off in F.cmps:
        if len(vals) != 2 or any(NOISY.search(v) for v in vals):
            continue
        k = idx.get(off)
        if k is None:
            continue
        r = rel_after(F.insns, k)
        if r is None:
            continue
        a, b = vals
        if m0.startswith('cmpl'):
            sg = 'u'
        elif m0.startswith('fcmp'):
            sg = 'f'
        else:
            sg = 's'
        if b < a:
            a, b, r = b, a, SWAP[r]
        c = min(r, NEG[r])
        out[(sg, a, b)][c] += 1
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
            po, pu = preds(O[f]), preds(U[f])
            for k in po:
                if k in pu and set(po[k]) != set(pu[k]):
                    print('%s\t%s\t%.2f\t%s %s ? %s\t|\torig %s\t|\tours %s' % (n, f, pct[f], k[0], k[1][:50], k[2][:30],
                          dict(po[k]), dict(pu[k])))

if __name__ == '__main__':
    main()
