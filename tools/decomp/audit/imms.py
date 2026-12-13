#!/usr/bin/env python3
"""imms.py [--unit U] [--max P]: integer immediates that only one side uses, per function below 100 % (auditoria-20261212).
MIT licence.

In a NONMATCHING function objdiff mixes a wrong immediate (a motion number, a state, a chapter limit) with the
register and stack differences. This compares the multisets of immediates of li/lis/cmpwi/cmplwi/mulli/andi./ori
and addi/subi on a register other than r1 (lis + addi pairs folded), and prints the functions where the original
has values ours lacks and ours has values the original lacks:
  unit func pct  orig-only {values} | ours-only {values}
"""
import os, sys, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

def imms(insns):
    out = collections.Counter()
    his = {}
    for off, mn, ops, rel in insns:
        if rel:
            continue
        m0 = mn.rstrip('.+-')
        o = [x.strip() for x in ops.split(',')]
        try:
            if m0 == 'lis' and len(o) == 2:
                his[o[0]] = int(o[1], 0) << 16
                continue
            if m0 in ('addi', 'subi') and len(o) == 3 and o[1] != 'r1':
                v = int(o[2], 0) * (-1 if m0 == 'subi' else 1)
                if o[1] in his:
                    out[(his.pop(o[1]) + v) & 0xffffffff] += 1
                else:
                    out[('+', v)] += 1
                continue
            if m0 == 'li' and len(o) == 2:
                out[int(o[1], 0)] += 1
            elif m0 in ('cmpwi', 'cmplwi', 'mulli', 'andi', 'ori', 'xori') and len(o) >= 2:
                out[(m0[:3], int(o[-1], 0))] += 1
        except ValueError:
            pass
    for r, v in his.items():
        out[('lis', v)] += 1
    return out

def main():
    a = sys.argv[1:]
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    mx = float(a[a.index('--max') + 1]) if '--max' in a else 99.999
    for n, ours, orig, pct in symex.units():
        if unit and n != unit:
            continue
        want = [f for f, p in pct.items() if 50.0 <= p <= mx]
        if not want:
            continue
        try:
            O = symex.disasm(orig); U = symex.disasm(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f in want:
            if f not in O or f not in U:
                continue
            co, cu = imms(O[f][1]), imms(U[f][1])
            mo, mu = co - cu, cu - co
            if mo and mu:
                fmt = lambda c: ' '.join('%sx%d' % (k if not isinstance(k, int) else ('%d' % (k - (1 << 32) if k >= 0x80000000 else k)), v) for k, v in sorted(c.items(), key=str))
                print('%s\t%s\t%.2f\torig-only %s\t|\tours-only %s' % (n, f, pct[f], fmt(mo), fmt(mu)))

if __name__ == '__main__':
    main()
