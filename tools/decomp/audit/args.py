#!/usr/bin/env python3
"""args.py [--all] [--unit U] [--min P] [--max P]: audit types 2 and 3 (auditoria-20261212). MIT licence.

For each function present in our object and in the original one, pairs the calls (same target, in order;
replaced runs of equal length pair by position) and compares where each argument register (r3-r10,
f1-f8) comes from, with symex.py. Prints one line per suspicious call:
  unit func pct kind call detail
kinds: swap (two argument registers exchanged), miss (the original sets a register that ours does not),
extra (ours sets one the original does not), val (different value), cr6 (variadic float flag differs),
retuse (the original uses r3/f1 after the call and ours does not, or the reverse), retfn (the function
returns a fresh r3/f1 in one object only).
By default functions below 100 %; --all includes the 100 % ones. Output sorted by kind priority.
"""
import sys, os, re, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

def norm_t(t):
    return t

def pair_calls(A, B):
    ta = [norm_t(c.target) for c in A]
    tb = [norm_t(c.target) for c in B]
    sm = difflib.SequenceMatcher(None, ta, tb, autojunk=False)
    out = []
    for op, a0, a1, b0, b1 in sm.get_opcodes():
        if op == 'equal' or (op == 'replace' and a1 - a0 == b1 - b0):
            out += list(zip(A[a0:a1], B[b0:b1]))
    return out

VARIADIC = {'sprintf', 'swprintf', 'snprintf', 'printf', 'fprintf', 'OSReport', 'OSPanic', 'fn_800DD3FC', 'fn_801170C8', 'fn_800DC980', 'fn_8006BD78', 'fn_8050E62C'}
NOISY = re.compile(r'phi|clob|\?|stk\?|lmw|&lbl_|&\.data:|&\.rodata:|&\.sdata')

RET = re.compile(r'(f?ret2?)\(([^()#]*)#(\d+)\)')

def canon(expr, m):
    if 'ret' not in expr:
        return expr
    return RET.sub(lambda x: '%s(%s#%s)' % ((x.group(1),) + m.get((x.group(2), int(x.group(3))), (x.group(2), int(x.group(3))))), expr)

def cmp_call(o, u, m):
    res = []
    u_args = {r: (canon(v[0], m), v[1]) for r, v in u.args.items()}
    class _U: pass
    uu = _U(); uu.args = u_args; uu.cr6 = u.cr6; u = uu
    regs = symex.ARGR + symex.ARGF
    # registers that matter: fresh in either side
    rel = [r for r in regs if o.args[r][1] or u.args[r][1]]
    ar = arity(o.target) if not o.target.startswith('ptr:') else None
    if ar is not None and o.target not in VARIADIC:
        regs_used = set(reg_of(t) for t in ar)
        rel = [r for r in rel if r in regs_used]
    if not rel:
        return res
    diffs = [r for r in rel if o.args[r][0] != u.args[r][0] or o.args[r][1] != u.args[r][1]]
    if not diffs:
        if o.cr6 != u.cr6 and o.cr6 and u.cr6:
            res.append(('cr6', '%s->%s' % (o.cr6, u.cr6)))
        return res
    # swap
    used = set()
    for a in diffs:
        for b in diffs:
            if a < b and a not in used and b not in used:
                oa, ob, ua, ub = o.args[a][0], o.args[b][0], u.args[a][0], u.args[b][0]
                if oa == ub and ob == ua and oa != ob and not NOISY.search(oa + ob):
                    res.append(('swap', '%s<->%s orig %s=%s %s=%s' % (a, b, a, oa, b, ob)))
                    used |= {a, b}
    for r in diffs:
        if r in used:
            continue
        of, uf = o.args[r][1], u.args[r][1]
        ov, uv = o.args[r][0], u.args[r][0]
        if of and not uf and ov != uv:
            res.append(('miss', '%s orig=%s ours=%s' % (r, ov, uv)))
        elif uf and not of and ov != uv:
            res.append(('extra', '%s orig=%s ours=%s' % (r, ov, uv)))
        elif ov != uv and (NOISY.search(ov) or NOISY.search(uv)):
            res.append(('valn', '%s orig=%s ours=%s' % (r, ov, uv)))
        elif ov != uv:
            res.append(('val', '%s orig=%s ours=%s' % (r, ov, uv)))
    if o.cr6 != u.cr6 and o.cr6 and u.cr6:
        res.append(('cr6', '%s->%s' % (o.cr6, u.cr6)))
    return res

GLOBAL = {}
_AR = {}

def build_global():
    for n, ours, orig, pct in symex.units():
        try:
            O = symex.load(orig)
        except Exception:
            continue
        for f, F in O.items():
            GLOBAL.setdefault(f, F)

def arity(name, depth=0):
    """argument registers the callee reads (with those it forwards untouched to callees that read them)"""
    if name in _AR:
        return _AR[name]
    F = GLOBAL.get(name)
    if F is None:
        return None
    _AR[name] = set(F.params)
    if depth < 4:
        for c in F.calls:
            if c.target in VARIADIC:  # it saves every register: nothing to learn from what is passed on
                continue
            sub = arity(c.target, depth + 1) if not c.target.startswith('ptr:') else None
            for r in symex.ARGR + symex.ARGF:
                v = c.args[r]
                # sub holds parameter tokens (p3, fp1): compare with the token of the register the value is passed in
                if sub is not None and not v[1] and re.match(r'^f?p\d+$', v[0]) and tok_of(r) in sub:
                    _AR[name].add(v[0])
    return _AR[name]

def tok_of(reg):
    return ('fp%s' if reg[0] == 'f' else 'p%s') % reg[1:]

def reg_of(tok):
    return ('f%s' % tok[2:]) if tok.startswith('fp') else ('r%s' % tok[1:])

def main():
    build_global()
    a = sys.argv[1:]
    allf = '--all' in a
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    mn = float(a[a.index('--min') + 1]) if '--min' in a else 0.0
    mx = float(a[a.index('--max') + 1]) if '--max' in a else 100.0
    for n, ours, orig, pct in symex.units():
        if unit and n != unit:
            continue
        want = [f for f, p in pct.items() if (allf or p < 100.0) and mn <= p <= mx]
        if not want:
            continue
        try:
            O = symex.load(orig); U = symex.load(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f in want:
            if f not in O or f not in U:
                continue
            fo, fu = O[f], U[f]
            pairs = pair_calls(fo.calls, fu.calls)
            m = {(cu.target, cu.k): (co.target, co.k) for co, cu in pairs if co.target != cu.target}
            for co, cu in pairs:
                for kind, det in cmp_call(co, cu, m):
                    print('%s\t%s\t%.2f\t%s\t%s#%d\t%s' % (n, f, pct[f], kind, co.target, co.k, det))
                if co.target.startswith('__ct__') or co.target.startswith('__nw'):
                    continue
                if co.used_r3 != cu.used_r3 and 'use' in (co.used_r3, cu.used_r3) and 'tail' not in (co.used_r3, cu.used_r3) and '?' not in (co.used_r3, cu.used_r3):
                    print('%s\t%s\t%.2f\tretuse\t%s#%d\tr3 orig=%s ours=%s' % (n, f, pct[f], co.target, co.k, co.used_r3, cu.used_r3))
                if co.used_f1 != cu.used_f1 and 'use' in (co.used_f1, cu.used_f1) and 'tail' not in (co.used_f1, cu.used_f1) and '?' not in (co.used_f1, cu.used_f1):
                    print('%s\t%s\t%.2f\tretuse\t%s#%d\tf1 orig=%s ours=%s' % (n, f, pct[f], co.target, co.k, co.used_f1, cu.used_f1))
            ro = any(r[1] for r in fo.rets); ru = any(r[1] for r in fu.rets)
            fo1 = any(r[3] for r in fo.rets); fu1 = any(r[3] for r in fu.rets)
            if fo.rets and fu.rets and ro != ru:
                print('%s\t%s\t%.2f\tretfn\t-\tr3 fresh at blr: orig=%s ours=%s' % (n, f, pct[f], ro, ru))
            if fo.rets and fu.rets and fo1 != fu1:
                print('%s\t%s\t%.2f\tretfn\t-\tf1 fresh at blr: orig=%s ours=%s' % (n, f, pct[f], fo1, fu1))

if __name__ == '__main__':
    main()
