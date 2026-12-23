#!/usr/bin/env python3
"""semtext.py unit [symbol part] | --list queue.tsv | --all [min pct]: effects by value in the order of the text. MIT licence.

Like semev.py, but the state at a label is that of the previous instruction in the text and not the merge of the
branches (SYMEX_TEXT): the code layout of a function near 100 % is that of the original, so the comparison is fair,
and nothing is lost in phi/clob, loops included.  Prints, as multisets (the order of the instructions does not count),
the stores (indexed ones too), calls, comparisons and returns that only one side has, and:
  STK  a value that only one side ever writes to the stack (the 4th word on of a struct passed by pointer:
       end of a segment, radius of a sphere, mirrored component...), what semev.py does not see.
  FAR  a constant at another offset of a struct in the stack passed by pointer (two fields exchanged: the homing
       parameters of EnemyQuarkStand::fn_80349BA0); past the end of the struct it is only the neighbour
"""
import os, sys, re, collections
os.environ['SYMEX_TEXT'] = '1'
os.environ.setdefault('SYMEX_CACHE', os.environ.get('TMPDIR', '/tmp') + '/symex-text')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import symex, semev
import args as A
BAD = re.compile(r'^(\?|stk\?|clob|p\d|fp\d|lr|lmw)')

def one(unit, f, O, U, out):
    fo, fu = O[f], U[f]
    m = {(cu.target, cu.k): (co.target, co.k) for co, cu in A.pair_calls(fo.calls, fu.calls)}
    eo, eu = semev.events(fo, {}), semev.events(fu, m)
    bo, bu = fo.insns[0][0], fu.insns[0][0]
    clean = lambda e: re.sub(r'&stk@-?\d+', '&stk', e)
    res = []
    co = collections.Counter(clean(x[1]) for x in eo); cu = collections.Counter(clean(x[1]) for x in eu)
    for ev, c, d, b, sg in ((eo, co, cu, bo, '-'), (eu, cu, co, bu, '+')):
        left = c - d
        for o, e in ev:
            e = clean(e)
            if left.get(e, 0) > 0:
                left[e] -= 1
                res.append((o - b, sg, e))
    so = {}; su = {}
    for F, S, mm in ((fo, so, {}), (fu, su, m)):
        for o, a, v in F.stk:
            v = clean(semev.norm(A.canon(v, mm)))
            if not BAD.match(v):
                S.setdefault(v, o)
    res += [(so[v] - bo, '-', 'STK ' + v) for v in so if v not in su] + [(su[v] - bu, '+', 'STK ' + v) for v in su if v not in so]
    for c, d in A.pair_calls(fo.calls, fu.calls):
        for r, w in getattr(c, 'far', {}).items():
            v = getattr(d, 'far', {}).get(r)
            if v:
                for i, (x, y) in enumerate(zip(w, v)):
                    if x and y and x != y and i > 2 and '#' in (x[0], y[0]) and not (BAD.match(x) or BAD.match(y)):
                        x, y = clean(semev.norm(A.canon(x, {}))), clean(semev.norm(A.canon(y, m)))
                        if x != y:
                            res.append((c.off - bo, '*', 'FAR %s %s+0x%X: %s | %s' % (c.target[:50], r, 4 * i, x[:70], y[:70])))
    res.sort(key=lambda x: (x[0], x[1] == '+'))
    out.append('## %s %s: %d effects, %d differ' % (unit, f, len(eo), len(res)))
    for o, sg, e in res:
        out.append(' %s %04X %s' % (sg, o, semev.short(e, 260)))
    return len(res)

def main():
    a = sys.argv[1:]
    todo = []
    if a[0] == '--list':
        for l in open(a[1]).read().split('\n')[1:]:
            c = l.split('\t')
            if len(c) > 4:
                todo.append((c[0], c[4]))
    elif a[0] == '--all':
        lo = float(a[1]) if len(a) > 1 else 90.0
        for n, x, y, pct in symex.units():
            todo += [(n, f) for f, p in pct.items() if lo <= p < 100]
    else:
        O = symex.load('build/SLSP01/obj/%s.o' % a[0])
        todo = [(a[0], f) for f in O if len(a) > 1 and a[1] in f]
    A.build_global()
    last = None
    for u, f in todo:
        if u != last:
            O = symex.load('build/SLSP01/obj/%s.o' % u); U = symex.load('build/SLSP01/src/%s.o' % u); last = u
        if f in O and f in U:
            out = []
            one(u, f, O, U, out)
            print('\n'.join(out), flush=True)

if __name__ == '__main__':
    main()
