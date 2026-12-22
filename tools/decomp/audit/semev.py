#!/usr/bin/env python3
"""semev.py <unit> <symbol> [--ctx N] [--wide] [--file ours.o] | --list queue.tsv: what a function does, original against ours. MIT licence.

Lists the effects of a function in order (stores outside the stack, calls with the values of their arguments,
comparisons with the branch that follows, returns; and where every branch leads) with the values as expressions (symex.py, DEEP mode: no
registers, no stack slots) and prints the ones that differ (difflib).  What is not printed does the same in both,
up to the `phi` of a merge.  For reading a big NONMATCHING function when registers and stack hide the real
differences.  Loads into the stack only show through the values that use them.
"""
import sys, os, re, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
symex.DEEP = True
import args as A
import argorder as G

def split(e):
    return G.vec('&{%s}' % e)

CALL = re.compile(r'(fadds|fsubs|fmuls|fmadds|fmsubs|fnmsubs|fnmadds|frsp|phi)([({])')

def norm(e):
    """drops frsp and the register of an out(), sorts the two factors of a multiply-add and the values of a phi"""
    e = re.sub(r'out\(([^()]*)\.r\d+\)', r'out(\1)', e)
    i = 0
    while True:
        m = CALL.search(e, i)
        if not m:
            return e
        d, j = 0, m.end() - 1
        while j < len(e):
            d += e[j] in '([{'
            d -= e[j] in ')]}'
            j += 1
            if d == 0:
                break
        body = e[m.end():j - 1]
        if m.group(1) == 'frsp':
            e = e[:m.start()] + body + e[j:]
            i = m.start()
            continue
        if m.group(1) != 'phi':
            v = [norm(x) for x in split(body)]
            op = m.group(1)
            if op != 'fsubs':
                v = sorted(v[:2]) + v[2:]
            # a fused multiply-add or its two instructions: the same
            if op in ('fadds', 'fsubs') and len(v) == 2:
                k = 0 if v[0].startswith('fmuls(') else 1 if v[1].startswith('fmuls(') else None
                if k is not None:
                    f = split(v[k][6:-1])
                    op = 'fmadds' if op == 'fadds' else 'fmsubs' if k == 0 else 'fnmsubs'
                    v = sorted(f) + [v[1 - k]]
            t = '%s(%s)' % (op, ','.join(v))
            e = e[:m.start()] + t + e[j:]
            i = m.start() + len(t)
            continue
        else:
            v, d, cur = [], 0, ''
            for ch in body + '|':
                d += ch in '([{'
                d -= ch in ')]}'
                if ch == '|' and d == 0:
                    x = norm(cur)
                    v += x[4:-1].split('|') if x.startswith('phi{') and x.count('{') == 1 else [x]
                    cur = ''
                else:
                    cur += ch
            v = sorted(set(v))
            t = v[0] if len(v) == 1 else 'phi{%s}' % '|'.join(v)
            e = e[:m.start()] + t + e[j:]
            i = m.start() + len(t)
            continue
        i = m.end()

def short(e, n=150):
    e = e.replace('lfs[', '[').replace('lwz[', 'w[').replace('fret(', 'f(')
    return e if len(e) <= n else e[:n - 2] + '..'

def events(F, m):
    ev = []
    pos = {x[0]: i for i, x in enumerate(F.insns)}
    for mn, ad, v, off in F.stores:
        ad, v = A.canon(ad, m), A.canon(v, m)
        if '&stk@' in ad:
            continue
        if mn == 'psq_st':
            mn = 'stfs'
            q = re.match(r'^ps\((.*)\)(\.1)?$', v)
            if q:
                c = G.vec('&{%s}' % q.group(1))
                v = c[1 if q.group(2) else 0] if len(c) == 2 else v
        ev.append((off, 'st %s %s = %s' % (mn.replace('stfs', 'f').replace('stw', 'w'), ad, v)))
    for c in F.calls:
        v = G.values(c, m)
        ev.append((c.off, 'call %s(%s)' % (c.target, ', '.join('%s=%s' % (r, v[r]) for r in v if not (v[r].startswith('p') and v[r][1:] == r[1:])))))
    for mn, v, off in F.cmps:
        br = ''
        for x in F.insns[pos[off] + 1:pos[off] + 8]:
            if x[1].startswith('b'):
                br = x[1].rstrip('+-'); break
            if x[1].startswith('cror'):
                br = 'cror ' + x[2] + ' '
        ev.append((off, 'cmp %s %s %s' % (mn, ' , '.join(A.canon(e, m) for e in v), br)))
    for r in F.rets:
        ev.append((F.insns[r[4]][0], 'ret r3=%s f1=%s' % (A.canon(r[0], m) if r[1] else '-', A.canon(r[2], m) if r[3] else '-')))
    ev.sort(key=lambda x: x[0])
    return [(o, norm(e)) for o, e in ev]

NEG = {'beq': 'bne', 'bne': 'beq', 'blt': 'bge', 'bge': 'blt', 'bgt': 'ble', 'ble': 'bgt', 'bdnz': 'bdz', 'bdz': 'bdnz'}

def flow(F, ev):
    """for every conditional branch: (index of the last effect before it, mnemonic, effect reached when taken, effect reached when not)"""
    ins = F.insns
    pos = {x[0]: i for i, x in enumerate(ins)}
    at = {}
    for i, x in enumerate(ev):
        at.setdefault(x[0], i)
    def tgt(x):
        t = x[2].split(',')[-1].strip()
        return pos.get(int(t, 16)) if re.match(r'^[0-9a-f]+$', t) else None
    def reach(i):
        seen = 0
        while i is not None and i < len(ins) and seen < 4000:
            x = ins[i]
            seen += 1
            if x[0] in at:
                return at[x[0]]
            if x[1] == 'b' and not x[3]:
                i = tgt(x); continue
            if x[1] == 'bctr':
                return 'bctr'
            if x[1] in NEG or x[1].rstrip('+-') in NEG:
                return ('br', x[0])
            i += 1
        return 'end'
    out = []
    last = -1
    for i, x in enumerate(ins):
        if x[0] in at:
            last = at[x[0]]
        mn = x[1].rstrip('+-')
        if mn in NEG and tgt(x) is not None:
            out.append((last, mn, reach(tgt(x)), reach(i + 1), x[0]))
    return out

def cmpflow(fo, fu, eo, eu, match):
    """branches after the same comparison that lead to other effects"""
    bo = {}
    for r in flow(fo, eo):
        bo.setdefault(r[0], []).append(r)
    n = 0
    res = []
    for r in flow(fu, eu):
        if r[0] < 0 or r[0] not in match:
            continue
        c = bo.get(match[r[0]], [])
        k = [q for q in c if q[1] in (r[1], NEG[r[1]])]
        if not k:
            if c:
                res.append((c[0][4], r[4], c[0][1], 'MNEMONIC, ours %s' % r[1], match[r[0]], r[0]))
            continue
        q = k[0]; c.remove(q)
        a, b = (q[2], q[3]) if q[1] == r[1] else (q[3], q[2])
        n += 1
        for name, x, y in (('taken', a, r[2]), ('not taken', b, r[3])):
            if isinstance(x, int) and isinstance(y, int) and match.get(y) != x:
                res.append((q[4], r[4], q[1], name, x, y))
    return n, res

def main():
    a = sys.argv[1:]
    if a[0] == '--list':  # a queue: unit <tab> address <tab> bytes <tab> pct <tab> symbol
        for l in open(a[1]).read().split('\n')[1:]:
            c = l.split('\t')
            if len(c) > 4:
                run([c[0], c[4]])
        return
    run(a)

def run(a):
    unit, sym = a[0], a[1]
    ours = a[a.index('--file') + 1] if '--file' in a else 'build/SLSP01/src/%s.o' % unit
    ctx = int(a[a.index('--ctx') + 1]) if '--ctx' in a else 1
    if not A.GLOBAL:
        A.build_global()
    O = symex.load('build/SLSP01/obj/%s.o' % unit); U = symex.load(ours)
    f = ([x for x in O if x == sym and x in U] or [x for x in O if sym in x and x in U] or [None])[0]
    if f is None:
        print('%s: not in both objects' % sym); return
    fo, fu = O[f], U[f]
    m = {(cu.target, cu.k): (co.target, co.k) for co, cu in A.pair_calls(fo.calls, fu.calls)}
    eo, eu = events(fo, {}), events(fu, m)
    bo, bu = fo.insns[0][0], fu.insns[0][0]
    n = 100000 if '--wide' in a else 210
    sm = difflib.SequenceMatcher(None, [x[1] for x in eo], [x[1] for x in eu], autojunk=False)
    same = sum(b.size for b in sm.get_matching_blocks())
    print('%s: %d effects in the original, %d in ours, %d equal' % (f, len(eo), len(eu), same))
    match = {b.b + t: b.a + t for b in sm.get_matching_blocks() for t in range(b.size)}
    for op, i, j, k, l in sm.get_opcodes():
        if op == 'replace' and j - i == l - k:
            for t in range(j - i):
                if eo[i + t][1].split(' ')[0] == eu[k + t][1].split(' ')[0]:
                    match.setdefault(k + t, i + t)
    nb, bad = cmpflow(fo, fu, eo, eu, match)
    print('  branches compared: %d, to another effect: %d' % (nb, len(bad)))
    for a, b, mn, nm, x, y in bad:
        print('  FLOW %04X/%04X %s %s: orig -> %04X %s  | ours -> %04X %s' % (a - bo, b - bu, mn, nm, eo[x][0] - bo, short(eo[x][1], 70), eu[y][0] - bu, short(eu[y][1], 70)))
    for op, i, j, k, l in sm.get_opcodes():
        if op == 'equal':
            continue
        for x in eo[max(0, i - ctx):i]:
            print('   %04X   %s' % (x[0] - bo, short(x[1], 110)))
        for x in eo[i:j]:
            print(' - %04X   %s' % (x[0] - bo, short(x[1], n)))
        for x in eu[k:l]:
            print(' + %04X   %s' % (x[0] - bu, short(x[1], n)))
        print()

if __name__ == '__main__':
    main()
