#!/usr/bin/env python3
"""argorder.py [--all] [--strong] [--file ours.o orig.o] [unit...]: arguments given in another order. MIT licence.

For the functions below 100 % (--all: every one), compares where each argument of the same kind (r3-r10
between them, f1-f8 between them) comes from in the original and in our object, with symex.py in DEEP mode
(member offsets, constants, components of stack vectors).  Lines, the surest first:
  swap   the call has the same argument values in other registers (atan2(x, z) for atan2(z, x))
  perm   the same with three or more registers moved
  comp   a vector argument has the same three components in another order
  sub    a subtraction or division that only one object has, mirrored in the other: a - b / b - a
  leaf   as swap, but only the member offsets and constants of the values agree (weak; --strong hides it)
What args.py missed: it knows nothing of a value that went through a stack vector (every stack address is
the same '&stk', a paired copy loses the second word), pairs the calls only by position, and does not look
at inlined subtractions.
"""
import sys, os, re, itertools
from collections import Counter, defaultdict
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(os.path.abspath(os.path.join(HERE, '..', '..', '..')))
import symex
symex.DEEP = True
import args as A

BAD = re.compile(r'^(clob|\?.*|phi|stk\?|lmw)$')
LEAF = re.compile(r'\+(-?\d+)[\])]|(#f?-?[\d.e+-]+)|\)\+(\d+)')

def leaves(e):
    return tuple(sorted(x for t in LEAF.findall(e) for x in t if x))

def vec(e):
    """the three components of a stack vector shown by content"""
    if not (e.startswith('&{') and e.endswith('}')):
        return None
    out, d, cur = [], 0, ''
    for ch in e[2:-1]:
        d += ch in '([{'
        d -= ch in ')]}'
        if ch == ',' and d == 0:
            out.append(cur); cur = ''
        else:
            cur += ch
    return out + [cur]

def regs_of(target):
    ar = None if target.startswith('ptr:') else A.arity(target)
    if ar is None or target in A.VARIADIC:
        return None
    return set(A.reg_of(t) for t in ar)

def values(c, m):
    use = regs_of(c.target)
    if c.target in A.VARIADIC:
        # as many registers as conversions in the format string (the others are left over)
        for i, r in enumerate(symex.ARGR):
            if c.args[r][1] and c.args[r][0].startswith('&"'):
                conv = re.findall(r'%[-+ #0-9.*lh]*([a-zA-Z])', c.args[r][0])
                nf = sum(x in 'fgeEG' for x in conv)
                use = set(symex.ARGR[:i + 1 + len(conv) - nf]) | set(symex.ARGF[:nf])
                break
    return {r: A.canon(v[0], m) for r, v in c.args.items() if (r in use if use is not None else v[1])}

def moved(o, u, key=lambda e: e):
    """registers of the smallest group whose values are the same in both, in another order"""
    for grp in (symex.ARGR, symex.ARGF):
        d = [r for r in grp if r in o and r in u and key(o[r]) != key(u[r]) and not BAD.match(o[r]) and not BAD.match(u[r])]
        for n in range(2, min(len(d), 4) + 1):
            for c in itertools.combinations(d, n):
                ko = [key(o[r]) for r in c]; ku = [key(u[r]) for r in c]
                if all(ko) and sorted(ko) == sorted(ku):
                    return c
    return None

def cut(e):
    return e if len(e) <= 90 else e[:88] + '..'

def text(c, o, u):
    return '%s  | ours %s' % (' '.join('%s=%s' % (r, cut(o[r])) for r in c), ' '.join('%s=%s' % (r, cut(u[r])) for r in c))

def compare(fo, fu, strong=False):
    pairs = A.pair_calls(fo.calls, fu.calls)
    m = {(cu.target, cu.k): (co.target, co.k) for co, cu in pairs}
    out, done = [], set()
    def check(co, cu):
        o, u = values(co, {}), values(cu, m)
        if o == u:
            return True
        c = moved(o, u)
        if c:
            out.append(('swap' if len(c) == 2 else 'perm', '%s#%d' % (co.target, co.k), text(c, o, u)))
            return True
        for r in symex.ARGR:
            if r in o and r in u and o[r] != u[r]:
                vo, vu = vec(o[r]), vec(u[r])
                if vo and vu and vo != vu and sorted(vo) == sorted(vu) and not any(BAD.match(x) for x in vo):
                    out.append(('comp', '%s#%d' % (co.target, co.k), text((r,), o, u)))
                    return True
        return False
    left = []
    for co, cu in pairs:
        if co.target == cu.target and not check(co, cu):
            left.append((co, cu))
    # by target, whatever the position: a call of ours that the original only has with the registers moved
    bo, bu = defaultdict(list), defaultdict(list)
    for c in fo.calls:
        bo[c.target].append(c)
    for c in fu.calls:
        bu[c.target].append(c)
    seen = set(x[1] for x in out)
    for t in bu:
        vo = [(c, values(c, {})) for c in bo.get(t, [])]
        vu = [(c, values(c, m)) for c in bu[t]]
        ro = [x for x in vo if not any(x[1] == y[1] for y in vu)]
        ru = [x for x in vu if not any(x[1] == y[1] for y in vo)]
        for cu, u in ru:
            for co, o in ro:
                if '%s#%d' % (t, co.k) in seen:
                    continue
                c = moved(o, u)
                if c and all(o[r] == u.get(r) for r in o if r not in c and r[0] == c[0][0]):
                    out.append(('swap' if len(c) == 2 else 'perm', '%s#%d' % (t, co.k), text(c, o, u)))
                    seen.add('%s#%d' % (t, co.k))
                    break
    if not strong:
        for co, cu in left:
            if '%s#%d' % (co.target, co.k) in seen:
                continue
            o, u = values(co, {}), values(cu, m)
            c = moved(o, u, leaves)
            if c:
                out.append(('leaf', '%s#%d' % (co.target, co.k), text(c, o, u)))
    so = Counter((s[0], s[1], s[2]) for s in fo.subs)
    su = Counter((s[0], A.canon(s[1], m), A.canon(s[2], m)) for s in fu.subs)
    for k in su:
        r = (k[0], k[2], k[1])
        if k[1] != k[2] and su[k] > so[k] and so[r] > su[r] and not BAD.match(k[1]) and not BAD.match(k[2]):
            out.append(('sub', k[0], 'orig (%s , %s)  | ours mirrored, %d of %d' % (cut(k[2]), cut(k[1]), su[k] - so[k], su[k] + su[r])))
    if not strong:
        lo = [k for k in so if so[k] > su[k]]
        for k in su:
            if su[k] > so[k]:
                x, y = leaves(k[1]), leaves(k[2])
                for q in lo:
                    if x and y and x != y and q[0] == k[0] and leaves(q[1]) == y and leaves(q[2]) == x and su[(k[0], k[2], k[1])] == 0 and (k[0], k[2], k[1]) != q:
                        out.append(('leaf', k[0], 'orig (%s , %s)  | ours (%s , %s)' % (cut(q[1]), cut(q[2]), cut(k[1]), cut(k[2]))))
                        break
    return out

ORDER = ['swap', 'perm', 'comp', 'sub', 'leaf']

def main():
    a = sys.argv[1:]
    allf = '--all' in a; strong = '--strong' in a
    A.build_global()
    if '--file' in a:
        i = a.index('--file')
        todo = [(a[i + 1], a[i + 1], a[i + 2], None)]
    else:
        want = [x for x in a if not x.startswith('--')]
        todo = [u for u in symex.units() if not want or u[0] in want]
    rows = []
    for n, ours, orig, pct in todo:
        try:
            O = symex.load(orig); U = symex.load(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f in (pct if pct is not None else U):
            p = pct[f] if pct is not None else 0.0
            if f in O and f in U and (allf or p < 100.0):
                rows += [(ORDER.index(k), n, f, p, k, t, d) for k, t, d in compare(O[f], U[f], strong)]
    for r in sorted(rows):
        print('%s\t%s\t%.2f\t%s\t%s\t%s' % (r[1], r[2], r[3], r[4], r[5], r[6]))

if __name__ == '__main__':
    main()
