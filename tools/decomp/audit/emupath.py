#!/usr/bin/env python3
"""emupath.py <unit> <symbol> [--seeds N] [--seed0 K] [--time S] [--v] | --list file (unit|x|symbol): emu.py with forced paths. MIT licence.

emu.py only covers what random values reach.  This one runs it first, then for every block of the original not yet
executed finds a path from the entry, forces each conditional branch (and switch) on it the first time it is met,
in the original and in the branch of ours that objdiff puts beside it, and compares the two runs the same way.
After the forced part both run freely.  Impossible combinations of conditions are run too: a difference has to be
read in the asm before it is called an error; `unpaired` = a branch of the path without a partner in ours.
"""
import sys, os, re, json, subprocess, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu, symex

INV = {'beq': 'bne', 'bne': 'beq', 'blt': 'bge', 'bge': 'blt', 'bgt': 'ble', 'ble': 'bgt', 'bso': 'bns', 'bns': 'bso', 'bun': 'bnu', 'bnu': 'bun', 'bdnz': 'bdz', 'bdz': 'bdnz'}
PLAN = [None]
EDGE = set()
Base = emu.Cpu

class PCpu(Base):
    def __init__(self, obj, sym, orc, other, steps):
        Base.__init__(self, obj, sym, orc, other, steps)
        self.jt = None
        self.nat = {}; self.cv = {}
        self.plan = dict(PLAN[0][0 if obj.base < 0xA0000000 else 1]) if PLAN[0] else {}

    def cmpset(self, cr, a, b):
        self.cv[cr] = (a, b)
        Base.cmpset(self, cr, a, b)

    def call(self, name, ptr=None):
        name = _canon(name)
        if emu.INTO and emu.INTO.search(name) and name not in self.o.funcs and name in self.other.funcs and self.depth < 4:
            # only the other object has the body: run that one
            mine, self.o = self.o, self.other
            try:
                self.sub(name)
            finally:
                self.o = mine
            return
        Base.call(self, name, ptr)

    def step(self, off, mn, ops, rel):
        q = self.step_(off, mn, ops, rel)
        if self.depth == 0 and off < 0xA0000000 and mn[0] == 'b' and (mn.rstrip('.+-') in emu.BR or mn[:3] == 'bdn'):
            EDGE.add((off - self.base, int(q is not None)))
        return q

    def step_(self, off, mn, ops, rel):
        b = mn.rstrip('.+-')
        if b in ('lwarx', 'stwcx'):
            # interlocked count: a plain load, and a store that always succeeds
            q = Base.step(self, off, 'lwzx' if b == 'lwarx' else 'stwx', ops, rel)
            if b == 'stwcx':
                self.cr[0] = [0, 0, 1, 0]
            return q
        if b == 'lwzx':
            p = ops.split(',')
            x, y = self.r[int(p[1][1:])], self.r[int(p[2][1:])]
            if 0x90000000 <= x < 0xB0000000 or 0x90000000 <= y < 0xB0000000:
                self.jt = x if 0x90000000 <= x < 0xB0000000 else y
        if self.plan and self.depth == 0:
            pc = off - self.base
            d = self.plan.get(pc)
            if d is not None:
                del self.plan[pc]
                if b == 'bctr':
                    if self.jt is not None:
                        t = self.rd(self.jt + 4 * d, 4, 'w')
                        self.ctr = t
                elif b in ('bdnz', 'bdz'):
                    self.ctr = (self.ctr - 1) & emu.M32
                    return int(ops.split(',')[-1], 16) if d else None
                else:
                    q = ops.split(','); cr = int(q[0][2:]) if q[0].startswith('cr') else 0
                    bit, want = emu.BR[b]
                    self.nat[pc] = (int(self.cr[cr][bit] == want), d, self.cv.get(cr))
                    if not d:
                        return None
                    return 'ret' if b.endswith('lr') else int(ops.split(',')[-1], 16)
        return Base.step(self, off, mn, ops, rel)
emu.Cpu = PCpu
SHARED = {}
class POracle(emu.Oracle):
    """what one run learnt about a value (pointer or number) serves the next ones: far fewer restarts"""
    def __init__(self, *a, **k):
        emu_Oracle.__init__(self, *a, **k)
        self.force = SHARED
emu_Oracle = emu.Oracle
emu.Oracle = POracle
import math
_fin = lambda f: lambda x: f(x) if x == x and abs(x) != math.inf else 0.0
class _M: pass
_m = _M(); _m.__dict__.update(math.__dict__); _m.sin = _fin(math.sin); _m.cos = _fin(math.cos)
emu.math = _m
def _memset(c):
    n = c.r[5]
    if n > 0x40000:
        raise emu.Stop('memset %x' % n)
    a, v = c.r[3], c.r[4] & 255
    for i in range(0, n, 4):
        if n - i >= 4 and not a & 3: c.wr(a + i, 4, v * 0x01010101)
        else:
            for j in range(min(4, n - i)): c.wr(a + i + j, 1, v)
emu.MATH['memset'] = _memset
def _memcpy(c):
    d, s, n = c.r[3], c.r[4], c.r[5]
    if n > 0x40000:
        raise emu.Stop('memcpy %x' % n)
    if not (d | s) & 3:
        for i in range(0, n & ~3, 4):
            c.wr(d + i, 4, c.rd(s + i, 4, 'w'))
        for i in range(n & ~3, n):
            c.wr(d + i, 1, c.rd(s + i, 1, 'b'))
    else:
        b = [c.rd(s + i, 1, 'b') for i in range(n)]
        for i, x in enumerate(b):
            c.wr(d + i, 1, x)
emu.MATH['memcpy'] = emu.MATH['memmove'] = _memcpy
_same = emu.same
_txt = lambda v: v.split(b'\0')[0] if isinstance(v, bytes) and b'\0' in v else None
def _litname(v):
    """the original refers to some literals by name: "text" """
    if isinstance(v, int) and v >= 0xB0000000 and not v & 0xFFFF:
        for n, a in emu.EXT.items():
            if a == v and n.startswith('@STRING@'):
                return True
            if a == v and n[:1] == '"':
                return n.strip('"').encode()
    return None
def same2(a, b):
    if _same(a, b):
        return True
    x, y = _txt(a), _txt(b)
    if x is not None and x == y and len(x) > 1:
        return True
    return (y is not None and _litname(a) in (y, True)) or (x is not None and _litname(b) in (x, True))
emu.same = same2
_cmpev = emu.cmpev
ADDR = {}
AT = {}
def _canon(n):
    """fn_<address> of a function that symbols.txt already names"""
    _alias('', '')
    return AT.get(n[3:], n) if n.startswith('fn_') and len(n) == 11 else n
def _alias(x, y):
    """two names of the same address (fn_<address> and the method)"""
    if not ADDR:
        for l in open('config/SLSP01/symbols.txt'):
            m = re.match(r'(.+?) = \.\w+:0x([0-9A-F]+);', l)
            if m:
                ADDR[m.group(1)] = m.group(2).upper()
                AT.setdefault(m.group(2).upper(), m.group(1))
    f = lambda n: ADDR.get(n) or (n[3:11] if re.match(r'fn_[0-9A-F]{8}', n) else n)
    return f(x) == f(y)
def cmpev2(a, b):
    if a[0] == b[0] == 'call' and a[1] != b[1] and _alias(a[1], b[1]):
        b = (b[0], a[1]) + tuple(b[2:])
    if a[0] == b[0] == 'call' and a[1] == b[1]:
        for i in range(8):
            x, y = a[2][i], b[2][i]
            if isinstance(x, int) and isinstance(y, tuple) and y[0] == 'dat' and _litname(x) in (_txt(y[1]), True):
                a[2][i] = y
        if a[1].startswith('ptr:'):
            # what the jump table or the vtable left in a register
            for i in range(8):
                x, y = a[2][i], b[2][i]
                if isinstance(x, int) and isinstance(y, int) and 0x90000000 <= x < 0xA0000000 <= y < 0xB0000000:
                    a[2][i] = y
    return _cmpev(a, b)
emu.cmpev = cmpev2

def align(u, sym):
    """offset in the original -> (offset in ours, same sense)"""
    j = json.loads(subprocess.run(['build/tools/objdiff-cli', 'diff', '-p', '.', '-u', 'main/' + u, sym, '-o', '-', '--format', 'json'], capture_output=True, text=True).stdout)
    R = {}
    for s in ('left', 'right'):
        for x in j[s]['symbols']:
            if x['name'] == sym:
                a = int(x.get('address', 0))
                R[s] = [(int(q['instruction'].get('address', 0)) - a) if q.get('instruction') else None for q in x.get('instructions', [])]
    return list(zip(R['left'], R['right']))

def graph(O, sym):
    base, ins = O.funcs[sym]
    G, tabs = {}, {}
    n = len(ins)
    offs = [x[0] - base for x in ins]
    lasttab = None
    for i, (off, mn, ops, rel) in enumerate(ins):
        b = mn.rstrip('.+-'); o = off - base; nx = offs[i + 1] if i + 1 < n else None
        if rel and rel[0] not in ('R_PPC_REL24', 'R_PPC_REL14'):
            k = int(rel[1].rsplit('@@', 1)[1]); s = O.sym[k]
            if isinstance(s[1], int) and s[1] and O.secname[s[1]].startswith('.data'):
                lasttab = (O.resolve(k, rel[2]), s[3])
        if b == 'b' and rel is None:
            G[o] = [(int(ops, 16) - base, None)]
        elif b == 'blr' or b == 'b':
            G[o] = []
        elif b == 'bctr':
            G[o] = []
            if lasttab:
                a, z = lasttab
                for k in range((z or 1024) // 4):
                    w = [O.initial(a + 4 * k + q) for q in range(4)]
                    if None in w: break
                    t = (int.from_bytes(bytes(w), 'big') - O.secb[[q for q in O.secb if O.secname[q].startswith('.text')][0]]) - base
                    if not 0 <= t < 4 * n: break
                    G[o].append((t, k))
        elif b in emu.BR or b in ('bdnz', 'bdz'):
            G[o] = [(nx, 0)] if nx is not None else []
            if not b.endswith('lr'):
                G[o].append((int(ops.split(',')[-1], 16) - base, 1))
        else:
            G[o] = [(nx, None)] if nx is not None else []
    return G

def path(G, tgt, bad=()):
    prev = {0: None}
    q = [0]
    for o in q:
        if o == tgt:
            break
        for t, d in sorted(G.get(o, ()), key=lambda z: z[1] is not None and (o in bad)):
            if t not in prev:
                prev[t] = (o, d); q.append(t)
    if tgt not in prev:
        return None
    P = {}
    while prev[tgt]:
        o, d = prev[tgt]
        if d is not None:
            P[o] = d
        tgt = o
    return P

LOOSE = [False]
_compare = emu.compare
def loose(a, b):
    """--loose: the two lists of events aligned by name; what is only in one of them is dropped (a call that the
    other side has inline, or in another order), so that the rest is still compared"""
    import difflib
    ka = [e[1] if isinstance(e[1], str) else 'hw' for e in a]; kb = [e[1] if isinstance(e[1], str) else 'hw' for e in b]
    ka = ['ptr' if k.startswith('ptr:') else k for k in ka]; kb = ['ptr' if k.startswith('ptr:') else k for k in kb]
    x, y = [], []
    for t, i, j, k, l in difflib.SequenceMatcher(None, ka, kb, False).get_opcodes():
        if t == 'equal':
            x += a[i:j]; y += b[k:l]
        else:
            for e in ka[i:j]: ONLY.setdefault(('orig', e), 0); ONLY[('orig', e)] += 1
            for e in kb[k:l]: ONLY.setdefault(('ours', e), 0); ONLY[('ours', e)] += 1
    return x, y
ONLY = {}
_run = PCpu.run
COND = {}
PAIR = [{}]
NATO = [None]
def run2(self):
    q = _run(self)
    if self.depth == 0 and PLAN[0]:
        # the forced branches: would both sides have gone the same way?
        if self.o.base < 0xA0000000: NATO[0] = self.nat
        elif NATO[0] is not None:
            for pc, (n, d, v) in NATO[0].items():
                z = PAIR[0].get(pc)
                w = self.nat.get(z[0]) if z else None
                if w:
                    c = COND.setdefault(pc, [0, 0, None])
                    c[0] += 1
                    if (n == d) != (w[0] == w[1]):
                        c[1] += 1
                        c[2] = c[2] or (v, w[2])
            NATO[0] = None
    if LOOSE[0] and self.depth == 0:
        if self.o.base < 0xA0000000: LOOSE.append(self)
        else:
            a = LOOSE.pop()
            a.ev, self.ev = loose(a.ev, self.ev)
    return q
PCpu.run = run2

def main():
    a = sys.argv[1:]
    v = '--v' in a
    if v: a.remove('--v')
    if '--loose' in a: a.remove('--loose'); LOOSE[0] = True
    def opt(n, d):
        if n in a:
            i = a.index(n); x = a[i + 1]; del a[i:i + 2]; return x
        return d
    seeds = int(opt('--seeds', 3)); budget = float(opt('--time', 60)); lst = opt('--list', None); first = float(opt('--first', 15)); steps = int(opt('--steps', 6000))
    emu.SEED0 = int(opt('--seed0', 0))
    INTO = opt('--into', None)
    emu.INTO = re.compile(INTO) if INTO else None
    jobs = [(l.rstrip('\n').split('|')[0], l.rstrip('\n').split('|')[-1]) for l in open(lst)] if lst else [(a[0], a[1])]
    cons = emu.consts
    for u, s in jobs:
        try:
            O, U = emu.pair(u)
            if s not in O.funcs or s not in U.funcs:
                print('-- %s %s: not in both objects' % (u, s)); continue
            one(O, U, u, s, seeds, budget, first, steps, v, cons)
        except Exception as e:
            import traceback
            print('?? %s %s: %r %s' % (u, s, e, traceback.format_exc().splitlines()[-3:-1]))
        sys.stdout.flush()

def one(O, U, u, s, seeds, budget, first, steps, v, cons):
    # jump tables: each object keeps its own
    lk = emu.Obj.link
    U.link = lambda sym: None
    lk(U, s)
    for j in list(U.pairs):
        i, b = U.sym[j][1], O.pairs
        a = U.pairs[j]
        w = [U.initial(U.secb[U.sym[j][1]] + U.sym[j][2] + q) for q in range(4)]
        if None not in w and 0xA0000000 <= int.from_bytes(bytes(w), 'big') < 0xB0000000 and U.secname[i].startswith('.data'):
            txt = [q for q in U.secb if U.secname[q].startswith('.text')]
            t = int.from_bytes(bytes(w), 'big')
            if any(U.secb[q] <= t < U.secb[q] + (0x10000 if len(txt) > 1 else 0x1000000) for q in txt):
                del U.pairs[j]
    U.rc = {}
    c = cons(O, s)
    emu.consts = lambda o, sym: c
    PLAN[0] = None
    SHARED.clear(); EDGE.clear()
    t0 = time.time()
    R = emu.compare(O, U, s, 60, 12000, v, None, first)
    miss = set(R['miss'])
    found = {k: [q[0], str(q[1]), q[2]] for k, q in R['found'].items()}
    c0 = R['cover']
    G = graph(O, s)
    al = align(u, s)
    bo, io = O.funcs[s]; bu, iu = U.funcs[s]
    mo = {x[0] - bo: x[1].rstrip('.+-') for x in io}; mu = {x[0] - bu: x[1].rstrip('.+-') for x in iu}
    pr = {}
    go = {x: y for x, y in al if x is not None and y is not None}
    def near(t):
        for d in range(0, 0x40, 4):
            if t + d in go: return go[t + d] - d
        return 1 << 20
    ops = {}
    def dst(ins, b, o):
        i = o // 4
        try: return int(ins[i][2].split(',')[-1], 16) - b
        except ValueError: return None
    isb = lambda b: b in emu.BR or b in ('bdnz', 'bdz', 'bctr')
    for i, (x, y) in enumerate(al):
        if x is None or not isb(mo.get(x, '')): continue
        cand = [y] + [al[i + d][1] for d in (1, -1, 2, -2, 3, -3) if 0 <= i + d < len(al)]
        for z in cand:
            if z is None or not isb(mu.get(z, '')): continue
            if z in [q[0] for q in pr.values()]: continue
            if 'bctr' in (mu[z], mo[x]):
                if mu[z] == mo[x]: pr[x] = (z, 1); break
                continue
            if mu[z] != mo[x] and INV.get(mo[x]) != mu[z]: continue
            # the sense: does our branch go to the partner of the target, or fall into it?
            t, w = dst(io, bo, x), dst(iu, bu, z)
            same = 1 if mu[z] == mo[x] else 0
            if t is not None and w is not None:
                k = near(t)
                d1, d2 = abs(k - w), abs(k - z - 4)
                if min(d1, d2) <= 0x20 and d1 != d2:
                    same = 1 if d1 < d2 else 0
            pr[x] = (z, same); break
    unp = {}
    PAIR[0] = pr; COND.clear()
    skip = set(); runs = okr = 0; unreach = []; failed = {}
    # first the blocks nobody reached, then the sides of the branches nobody took
    order = [(t, None) for t in sorted(miss)] + [(o, d) for o in sorted(G) if mo[o] != 'bctr' for t, d in G[o] if d is not None]
    for tgt, side in order:
        if side is None and (tgt not in miss or tgt in skip) or side is not None and (tgt, side) in EDGE: continue
        if time.time() - t0 > budget: break
        P = path(G, tgt)
        if P is not None and side is not None: P[tgt] = side
        if P is None:
            unreach.append(tgt); skip.add(tgt); continue
        Q = {}
        un = []
        for o, d in P.items():
            if o in pr:
                z, same = pr[o]
                Q[z] = d if same or mo[o] == 'bctr' else 1 - d
            else:
                un.append(o)
        PLAN[0] = (P, Q)
        for k in range(seeds):
            R = emu.compare(O, U, s, 1, steps, v, emu.SEED0 + 1000 + k, 8)
            runs += 1; okr += R['ok']
            miss &= set(R['miss'])
            if R['bad']:
                for q in R['notes']: failed.setdefault(q, tgt)
            for key, q in R['found'].items():
                e = found.setdefault(key, [0, 'to %X%s' % (tgt, (' unpaired ' + ','.join('%X' % z for z in un[:6])) if un else ''), q[2]])
                e[0] += q[0]
        if tgt in miss: skip.add(tgt)
    PLAN[0] = None
    n = len(io)
    r3 = [q for q in found.values() if q[2][2] == 'r3']
    found = {k: q for k, q in found.items() if q[2][2] != 'r3'}
    if r3: found['r3'] = [sum(q[0] for q in r3)] + r3[0][1:]
    strong = [q for q in found.values() if 'weak' not in q[2][3] and 'nobody' not in q[2][3]]
    print('%s %s %s  %.0f%% -> %.0f%%, %d forced runs (%d equal), edges %d/%d, %.0fs%s' % ('==' if strong else 'ok', u, s, c0, 100.0 * (n - len(miss)) / n, runs, okr, len(EDGE), sum(1 for o in G if mo[o] != 'bctr' for t, d in G[o] if d is not None), time.time() - t0, ' failed %s' % {k: '%X' % x for k, x in list(failed.items())[:5]} if failed else ''))
    for q in sorted(found.values(), key=lambda q: ('nobody' in q[2][3], 'weak' in q[2][3], q[2][0]))[:60 if v else 15]:
        print('   %4s/%-4s x%-3d %s | %s: %s' % ('%X' % q[2][0] if q[2][0] >= 0 else '-', '%X' % q[2][1] if q[2][1] >= 0 else '-', q[0], q[1], q[2][2][:60], q[2][3][:170]))
    for pc, c in sorted(COND.items()):
        if c[1] and not (c[2][0] and c[2][1] and set(c[2][0]) == set(c[2][1])):
            f = lambda v: '?' if v is None else '%s,%s' % tuple('%.5g' % x if isinstance(x, float) else '%x' % (x & 0xFFFFFFFF) for x in v)
            print('   cond %X %s: %d of %d the other way: %s | %s' % (pc, mo[pc], c[1], c[0], f(c[2][0]), f(c[2][1])))
    if LOOSE[0]:
        print('   only in one side: ' + ', '.join('%s %s x%d' % (k[0], k[1][:60], n) for k, n in ONLY.items())); ONLY.clear()
    if miss:
        g, m = [], sorted(miss)
        a = b = m[0]
        for x in m[1:] + [1 << 30]:
            if x == b + 4: b = x
            else: g.append('%X-%X' % (a, b)); a = b = x
        print('   not executed: ' + ' '.join(g[:60]))

if __name__ == '__main__':
    main()
