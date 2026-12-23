#!/usr/bin/env python3
"""emu.py <unit> <symbol> [--seeds N] [--time S] [--steps N] [--seed K] [--into RE] [--v] | --unit <unit> [--min P] [--max P] | --list file (unit|x|symbol): runs both. MIT licence.

Executes the original function and ours (the two .o, with a small PowerPC + paired-single interpreter) on the
same random memory and arguments, and compares what they do: calls in order with their arguments, writes to
hardware (FIFO), final contents of every word written outside the stack, r3/f1.  It sees what semev.py does not
(loops, swapped registers, slots of the stack).  Not a proof: it covers the paths the seeds reach (prints the
percentage of the instructions of the original that were executed, and with --v the ranges that were not).

How: memory is made up when it is read (the same value for both), small integer or pointer; a small integer
used as an address, or a pointer used in arithmetic, makes the run start again with the other kind.  Calls do
nothing but return made-up values (PSMTX*/PSVEC*, memcpy, memset, trigonometry are done for real); a stack word nobody
wrote gets a value that depends on the call that received the nearest address below it.
--into RE: the calls to functions of the same object whose name matches are executed (one side has it inline).
--ret NAME=SIZE: that call returns a structure of SIZE bytes (forgets what the slot held before).
Known false positives: a pointer into data without a name, stack arguments longer than the callee reads (marked
`weak`), a callee that rewrites a slot of the stack that one of the two reuses.
"""
import sys, os, re, struct, math, random
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.environ.get('EMU_ROOT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

M32 = 0xFFFFFFFF
SP0 = 0x20080000
FBITS = struct.Struct('>f'); DBITS = struct.Struct('>d'); IB = struct.Struct('>I'); QB = struct.Struct('>Q')
ANON = re.compile(r'^(@|\$|\.|$)')

def sg(x):
    x = float(x)
    if x != x or x in (math.inf, -math.inf):
        return x
    try:
        return FBITS.unpack(FBITS.pack(x))[0]
    except OverflowError:
        return math.copysign(math.inf, x)

def f2w(x):
    try:
        return IB.unpack(FBITS.pack(x))[0]
    except OverflowError:
        return 0x7F800000 if x > 0 else 0xFF800000

def w2f(w):
    return FBITS.unpack(IB.pack(w & M32))[0]

def s32(x):
    x &= M32
    return x - (1 << 32) if x >> 31 else x

class Raw(int):
    pass

class Restart(Exception):
    pass

class Stop(Exception):
    pass

EXT = {}      # name of a symbol -> address, shared by both objects

def ext(name):
    if name not in EXT:
        EXT[name] = 0xB0000000 + 0x10000 * len(EXT)
    return EXT[name]

NAMEAT = {}

class Obj:
    def __init__(self, path, base, share=None):
        self.path = path
        self.base = base
        self.funcs = symex.disasm(path)
        self.secb = {}
        self.mem = {}
        self.rc = {}
        self.pairs = {}
        with open(path, 'rb') as f:
            e = ELFFile(f)
            st = e.get_section_by_name('.symtab')
            secs = list(e.iter_sections())
            self.sym = [(s.name, s['st_shndx'], s['st_value'], s['st_size'], s['st_info']['type']) for s in st.iter_symbols()]
            a = base
            self.secname = {}
            for i, s in enumerate(secs):
                self.secb[i] = a
                self.secname[i] = s.name
                if s.name.startswith(('.data', '.rodata', '.sdata', '.sdata2')):
                    self.mem[i] = bytearray(s.data()) if s['sh_type'] != 'SHT_NOBITS' else bytearray(s['sh_size'])
                a += (s['sh_size'] + 0xFFFF) & ~0xFFFF
            self.named = {}
            self.bysec = {}
            for n, idx, v, sz, ty in self.sym:
                if isinstance(idx, int) and idx and not ANON.match(n) and sz:
                    self.named[n] = (idx, v, sz)
                    self.bysec.setdefault(idx, []).append((v, sz, n))
            self.share = share
            self.undef = set(q[0] for q in self.sym if q[1] == 'SHN_UNDEF')
            for r in secs:
                if isinstance(r, RelocationSection) and r['sh_info'] in self.mem:
                    d = self.mem[r['sh_info']]
                    for x in r.iter_relocations():
                        if x['r_info_type'] == 1:
                            n, idx, v, sz, ty = self.sym[x['r_info_sym']]
                            IB.pack_into(d, x['r_offset'], self.resolve(x['r_info_sym'], x['r_addend']) & M32)

    def resolve(self, i, add):
        k = (i, add)
        if k not in self.rc:
            self.rc[k] = self.resolve_(i, add)
        return self.rc[k]

    def statics(self, sym):
        """symbols of the writable data of this object that the function uses, in order of appearance"""
        out = []
        for off, mn, ops, rel in self.funcs[sym][1]:
            if rel is None or rel[0] in ('R_PPC_REL24', 'R_PPC_REL14'):
                continue
            i = int(rel[1].rsplit('@@', 1)[1])
            n, idx, v, sz, ty = self.sym[i]
            if isinstance(idx, int) and idx and self.secname[idx].startswith(('.bss', '.sbss', '.data', '.sdata')) and not self.secname[idx].startswith('.sdata2'):
                if sz and (i, sz) not in out:
                    out.append((i, sz))
        return out

    def link(self, sym):
        """gives the unnamed statics of the function the address of the ones of the other object, pairing them by order"""
        self.rc = {}
        self.pairs = {}
        a, b = self.share.statics(sym), self.statics(sym)
        na, nb = set(self.share.sym[i][0] for i, z in a), set(self.sym[i][0] for i, z in b)
        a = [q for q in a if self.share.sym[q[0]][0] not in nb or ANON.match(self.share.sym[q[0]][0])]
        b = [q for q in b if self.sym[q[0]][0] not in na or ANON.match(self.sym[q[0]][0])]
        if len(a) == len(b):
            for (i, z), (j, y) in zip(a, b):
                if (z + 7 & ~7) == (y + 7 & ~7):
                    self.pairs[j] = self.share.resolve(i, 0)

    def resolve_(self, i, add):
        if i in self.pairs:
            return self.pairs[i] + add
        n, idx, v, sz, ty = self.sym[i]
        if not isinstance(idx, int) or idx == 0:
            return ext(n) + add
        o = v + add
        if self.secname[idx].startswith(('.text', '.init')):
            if n in self.funcs and add == 0:
                return ext(n)
            return self.secb[idx] + o
        if self.share:
            for sv, ss, sn in self.bysec.get(idx, ()):
                if sv <= o < sv + ss and sn in self.share.named and not self.share.secname[self.share.named[sn][0]].startswith('.text'):
                    j, w, _ = self.share.named[sn]
                    return self.share.secb[j] + w + o - sv
                if sv <= o < sv + ss and sn in self.share.undef and self.secname[idx].startswith(('.bss', '.sbss', '.data', '.sdata')):
                    return ext(sn) + o - sv
        return self.secb[idx] + o

    def initial(self, a):
        """byte of the initialised data at the address, or None"""
        for i, d in self.mem.items():
            o = a - self.secb[i]
            if 0 <= o < (len(d) + 7 & ~7):
                return d[o] if o < len(d) else 0
        return None

class Oracle:
    def __init__(self, seed, ints, flts):
        self.r = random.Random(seed)
        self.v = {}
        self.force = {}
        self.ints = ints
        self.flts = flts
        self.n = 0
        self.salt = seed
        self.pz = (0.15, 0.5, 0.05)[seed % 3]
        self.pp = (0.4, 0.3, 0.65, 0.5)[seed % 4]

    def rng(self, key):
        return random.Random('%d %r' % (self.salt, key))

    def ptr(self, key):
        r = self.rng(('p', key))
        return 0x40000000 + (r.randrange(0x3000) << 16)

    def small(self, key):
        r = self.rng(('s', key))
        k = r.random()
        if k < self.pz or key[0] == 'ret' and key[1] in ('strcmp', 'strncmp', 'memcmp', 'wcscmp') and k < 0.5:
            return 0
        k = r.random()
        if k < 0.35:
            return r.choice([1, 1, 2, 3])
        if k < 0.75 and self.ints:
            return r.choice(self.ints) & M32
        return r.randrange(0, 12)

    def word(self, key):
        if key in self.v:
            return self.v[key]
        f = self.force.get(key)
        if f is None:
            r = self.rng(('k', key))
            f = 'p' if r.random() < self.pp else 's'
        x = self.ptr(key) if f == 'p' else self.small(key)
        self.v[key] = x
        return x

    def flt(self, key):
        r = self.rng(('f', key))
        k = r.random()
        if k < 0.25 and self.flts:
            x = r.choice(self.flts)
        elif k < 0.32:
            x = 0.0
        elif k < 0.4:
            x = r.choice([1.0, -1.0, 0.5])
        elif k < 0.8:
            x = r.uniform(-3, 3)
        else:
            x = r.uniform(-400, 400)
        return sg(x)

    def fword(self, key):
        if key not in self.v:
            self.v[key] = f2w(self.flt(key))
        return self.v[key]

    def bword(self, key):
        if key not in self.v:
            r = self.rng(('b', key))
            b = [r.choice([0, 1, 2, r.randrange(256), (r.choice(self.ints) & 255) if self.ints else 0]) for _ in range(4)]
            self.v[key] = IB.unpack(bytes(b))[0]
        return self.v[key]

MATH = {}

def mathf(*names):
    def d(f):
        for n in names:
            MATH[n] = f
        return f
    return d

def vget(c, a, n):
    return [w2f(c.rd(a + 4 * i, 4, 'f')) for i in range(n)]

def vput(c, a, v):
    for i, x in enumerate(v):
        c.wr(a + 4 * i, 4, f2w(sg(x)))

@mathf('PSMTXConcat')
def _(c):
    a, b, d = vget(c, c.r[3], 12), vget(c, c.r[4], 12), c.r[5]
    o = []
    for i in range(3):
        for j in range(4):
            o.append(sum(a[4 * i + k] * b[4 * k + j] for k in range(3)) + (a[4 * i + 3] if j == 3 else 0))
    vput(c, d, o)

@mathf('PSMTXMultVec')
def _(c):
    m, v = vget(c, c.r[3], 12), vget(c, c.r[4], 3)
    vput(c, c.r[5], [sum(m[4 * i + k] * v[k] for k in range(3)) + m[4 * i + 3] for i in range(3)])

@mathf('PSMTXMultVecSR')
def _(c):
    m, v = vget(c, c.r[3], 12), vget(c, c.r[4], 3)
    vput(c, c.r[5], [sum(m[4 * i + k] * v[k] for k in range(3)) for i in range(3)])

@mathf('PSMTX44MultVec')
def _(c):
    m, v = vget(c, c.r[3], 16), vget(c, c.r[4], 3)
    o = [sum(m[4 * i + k] * v[k] for k in range(3)) + m[4 * i + 3] for i in range(4)]
    vput(c, c.r[5], [x / (o[3] or 1.0) for x in o[:3]])

@mathf('PSMTXMultVecArray')
def _(c):
    s, d = c.r[4], c.r[5]
    m = vget(c, c.r[3], 12)
    for n in range(min(c.r[6], 64)):
        v = vget(c, s + 12 * n, 3)
        vput(c, d + 12 * n, [sum(m[4 * i + k] * v[k] for k in range(3)) + m[4 * i + 3] for i in range(3)])

@mathf('PSMTXIdentity')
def _(c):
    vput(c, c.r[3], [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0])

@mathf('PSMTXCopy')
def _(c):
    vput(c, c.r[4], vget(c, c.r[3], 12))

@mathf('PSMTXScale')
def _(c):
    x, y, z = c.f0(1), c.f0(2), c.f0(3)
    vput(c, c.r[3], [x, 0, 0, 0, 0, y, 0, 0, 0, 0, z, 0])

@mathf('PSMTXTrans')
def _(c):
    x, y, z = c.f0(1), c.f0(2), c.f0(3)
    vput(c, c.r[3], [1, 0, 0, x, 0, 1, 0, y, 0, 0, 1, z])

@mathf('PSMTXRotRad')
def _(c):
    k = chr(c.r[4] & 255).lower()
    s, o = math.sin(c.f0(1)), math.cos(c.f0(1))
    vput(c, c.r[3], {'x': [1, 0, 0, 0, 0, o, -s, 0, 0, s, o, 0], 'y': [o, 0, s, 0, 0, 1, 0, 0, -s, 0, o, 0]}.get(k, [o, -s, 0, 0, s, o, 0, 0, 0, 0, 1, 0]))

@mathf('PSVECMag')
def _(c):
    c.setf(1, sg(math.sqrt(sum(x * x for x in vget(c, c.r[3], 3)))))

@mathf('PSVECSquareMag')
def _(c):
    c.setf(1, sg(sum(x * x for x in vget(c, c.r[3], 3))))

@mathf('PSVECDotProduct')
def _(c):
    c.setf(1, sg(sum(x * y for x, y in zip(vget(c, c.r[3], 3), vget(c, c.r[4], 3)))))

@mathf('PSVECNormalize')
def _(c):
    v = vget(c, c.r[3], 3)
    m = math.sqrt(sum(x * x for x in v)) or 1.0
    vput(c, c.r[4], [x / m for x in v])

@mathf('PSVECScale')
def _(c):
    vput(c, c.r[4], [x * c.f0(1) for x in vget(c, c.r[3], 3)])

@mathf('PSVECAdd')
def _(c):
    vput(c, c.r[5], [x + y for x, y in zip(vget(c, c.r[3], 3), vget(c, c.r[4], 3))])

@mathf('PSVECSubtract')
def _(c):
    vput(c, c.r[5], [x - y for x, y in zip(vget(c, c.r[3], 3), vget(c, c.r[4], 3))])

@mathf('PSVECCrossProduct')
def _(c):
    a, b = vget(c, c.r[3], 3), vget(c, c.r[4], 3)
    vput(c, c.r[5], [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]])

@mathf('PSVECDistance', 'PSVECSquareDistance')
def _(c):
    c.setf(1, sg(sum((x - y) ** 2 for x, y in zip(vget(c, c.r[3], 3), vget(c, c.r[4], 3)))))

@mathf('memcpy', 'memmove')
def _(c):
    d, s, n = c.r[3], c.r[4], c.r[5]
    if n > 0x4000:
        raise Stop('memcpy %x' % n)
    if not (d | s | n) & 3:
        for i in range(0, n, 4):
            c.wr(d + i, 4, c.rd(s + i, 4, 'w'))
    else:
        b = [c.rd(s + i, 1, 'b') for i in range(n)]
        for i, x in enumerate(b):
            c.wr(d + i, 1, x)

@mathf('memset')
def _(c):
    if c.r[5] > 0x4000:
        raise Stop('memset %x' % c.r[5])
    for i in range(c.r[5]):
        c.wr(c.r[3] + i, 1, c.r[4] & 255)

@mathf('__cvt_fp2unsigned')
def _(c):
    x = c.f0(1)
    c.r[3] = 0 if not x > 0 else M32 if x >= 4294967296.0 else int(x)

@mathf('strlen')
def _(c):
    n = 0
    while n < 512 and c.rd(c.r[3] + n, 1, 'b'):
        n += 1
    c.r[3] = n

@mathf('wcslen')
def _(c):
    n = 0
    while n < 512 and c.rd(c.r[3] + 2 * n, 2, 'b'):
        n += 1
    c.r[3] = n

@mathf('SinCosFIdx__Q24nw4r4mathFPfPff')
def _(c):
    x = c.f0(1) * math.pi / 128
    vput(c, c.r[3], [math.sin(x)])
    vput(c, c.r[4], [math.cos(x)])

def m1(f):
    def g(c):
        try:
            c.setf(1, f(c.f0(1)))
        except (ValueError, OverflowError):
            c.setf(1, 0.0)
    return g
for _n, _f in (('sin', math.sin), ('cos', math.cos), ('tan', math.tan), ('atan', math.atan), ('acos', math.acos), ('asin', math.asin), ('floor', math.floor), ('ceil', math.ceil)):
    MATH[_n] = m1(lambda x, f=_f: float(f(x)))
    MATH[_n + 'f'] = m1(lambda x, f=_f: sg(float(f(x))))

@mathf('atan2')
def _(c):
    c.setf(1, math.atan2(c.f0(1), c.f0(2)))

CRB = {'lt': 0, 'gt': 1, 'eq': 2, 'so': 3, 'un': 3}

def crbit(t):
    m = re.match(r'^(?:4\*cr(\d)\+)?(\w\w)$', t)
    return (int(m.group(1) or 0), CRB[m.group(2)])

def mask(mb, me):
    a = M32 >> mb
    b = (M32 << (31 - me)) & M32
    return a & b if mb <= me else a | b

GQR = {0: 4, 1: 4, 2: 4, 3: 5, 4: 6, 5: 7, 6: 4, 7: 4}
QT = {4: (1, 0), 5: (2, 0), 6: (1, 1), 7: (2, 1)}

INTO = None
RET = {}
SUBSTR = re.compile(r'^substr__(Q23std.*)CFUlUl$')
NOCALL = re.compile(r'^(_savegpr|_restgpr|_savefpr|_restfpr|__save|__rest)')
CONSTP = re.compile(r'^(PC|RC)')

def params(name):
    """types of the parameters of a mangled name, or None"""
    m = re.search(r'__(?:\d+|Q\d|F|C)', name[1:])
    if not m:
        return None
    s = name[1 + m.start():]
    k = re.search(r'(C?)F(.*)$', re.sub(r'<[^<>]*(?:<[^<>]*(?:<[^<>]*>[^<>]*)*>[^<>]*)*>', lambda q: '_' * len(q.group(0)), s))
    if not k:
        return None
    a = k.group(2)
    out = []
    while a:
        q = re.match(r'^([PRC]*)(U|S)?(Q\d|\d+|[a-z])', a)
        if not q:
            return None
        t = a[:q.end()]
        a = a[q.end():]
        n = q.group(3)
        cnt = int(n[1:]) if n[0] == 'Q' else 1 if n.isdigit() else 0
        if n.isdigit():
            t += a[:int(n)]
            a = a[int(n):]
        elif cnt:
            for _ in range(cnt):
                q = re.match(r'^\d+', a)
                if not q:
                    return None
                j = q.end() + int(q.group(0))
                t += a[:j]
                a = a[j:]
        out.append(t)
    return out, k.group(1) == 'C'

class Cpu:
    def __init__(self, obj, sym, orc, other, steps):
        self.o = obj
        self.sym = sym
        self.base, ins = obj.funcs[sym]
        self.ins = ins
        self.orc = orc
        self.other = other
        self.steps = steps
        self.idx = {x[0]: i for i, x in enumerate(ins)}
        self.m = {}          # word address -> [4 bytes or None]
        self.t = {}          # word address -> key that the value came from
        self.r = [0] * 32
        self.rt = [None] * 32
        self.f = [[0.0, 0.0] for _ in range(32)]
        self.cr = [[0, 0, 0, 0] for _ in range(8)]
        self.ca = 0
        self.ctr = 0
        self.lr = 0
        self.fresh = set()
        self.ev = []
        self.written = {}
        self.cover = set()
        self.ncall = {}
        self.depth = 0
        self.near = False
        self.stkargs = []
        self.uninit = []
        self.gqr = dict(GQR)
        self.r[1] = SP0
        for i in range(3, 11):
            k = ('arg', i)
            self.r[i] = orc.word(k) if k in orc.force else 0 if i > 3 and orc.rng(('a0', i)).random() < 0.12 else orc.ptr(k)
            self.rt[i] = k
        for i in range(1, 9):
            x = orc.flt(('farg', i))
            self.f[i] = [x, x]
        self.r[13] = 0x30000000
        self.r[2] = 0x30010000

    def f0(self, i):
        x = self.f[i][0]
        return DBITS.unpack(QB.pack(x))[0] if isinstance(x, Raw) else x

    def setf(self, i, x):
        self.f[i] = [x, x]

    # memory
    def key(self, w):
        if 0x20000000 <= w < 0x20100000:
            if w >= SP0:
                return ('sp', w - SP0)
            best = None
            for n, (p, nm, k, reg) in enumerate(self.stkargs):
                if p <= w < p + 0x800 and (best is None or p >= best[0]):
                    best = (p, nm, k, reg)
            if best is None:
                self.uninit.append(w)
                return ('uninit', w)
            return ('out', best[1], best[2], best[3], w - best[0])
        return ('m', w)

    def fetch(self, w, kind):
        c = self.m.get(w)
        if c is None:
            c = self.m[w] = [None] * 4
        if None in c:
            v = None
            if 0x90000000 <= w < 0xB0000000:
                ob = self.o if self.o.base <= w < self.o.base + 0x10000000 else self.other
                b = [ob.initial(w + i) for i in range(4)]
                if None not in b:
                    v = b
            if v is None:
                k = self.key(w)
                x = self.orc.fword(k) if kind == 'f' else self.orc.bword(k) if kind == 'b' else self.orc.word(k)
                if kind == 'w':
                    self.t[w] = k
                v = IB.pack(x)
            for i in range(4):
                if c[i] is None:
                    c[i] = v[i]
        return c

    def rd(self, a, n, kind):
        a &= M32
        if n == 4 and not a & 3:
            return IB.unpack(bytes(self.fetch(a, kind)))[0]
        v = 0
        for i in range(n):
            x = (a + i) & M32
            v = v << 8 | self.fetch(x & ~3, kind)[x & 3]
        return v

    def wr(self, a, n, v):
        a &= M32
        v &= (1 << (8 * n)) - 1
        if 0xCC000000 <= a < 0xCE000000:
            self.ev.append(('hw', a, n, v, self.pc))
            return
        st = 0x20000000 <= a < 0x20100000
        for i in range(n):
            x = (a + i) & M32
            c = self.m.get(x & ~3)
            if c is None:
                c = self.m[x & ~3] = [None] * 4
            c[x & 3] = v >> (8 * (n - 1 - i)) & 255
            if not st:
                self.written.setdefault(x & ~3, self.pc)
        self.t.pop(a & ~3, None)

    def need(self, key, kind):
        if key is not None and self.orc.force.get(key) is None:
            self.orc.force[key] = kind
            raise Restart()

    def ea(self, base, i, off):
        a = (base + off) & M32
        if a < 0x10000 or a > 0xFFFF0000:
            self.need(self.rt[i], 'p')
        return a

    def isint(self, i):
        """the register is used as a number"""
        if self.rt[i] is not None and 0x40000000 <= self.r[i] < 0x70000000:
            self.need(self.rt[i], 's')

    def strat(self, a):
        """text at an address of the data of an object"""
        for ob in (self.o, self.other):
            b = ob.initial(a)
            if b is not None:
                out = []
                for i in range(48):
                    b = ob.initial(a + i)
                    if b is None:
                        break
                    out.append(b)
                return bytes(out)
        return None

    def arg(self, v):
        if 0x20000000 <= v < 0x20100000:
            w = []
            if not v & 3:
                for i in range(16):
                    c = self.m.get(v + 4 * i)
                    w.append(None if c is None or None in c else self.norm(IB.unpack(bytes(c))[0]))
            return ('stk', w)
        if 0x90000000 <= v < 0xB0000000:
            s = self.strat(v)
            if s is not None:
                return ('dat', s)
        return v

    def norm(self, v):
        if 0x20000000 <= v < 0x20100000:
            return 'stkptr'
        if 0x90000000 <= v < 0xB0000000:
            s = self.strat(v)
            if s is not None:
                return s
        return v

    def call(self, name, ptr=None):
        if NOCALL.match(name):
            return
        name = SUBSTR.sub(r'__ct__\1FRC\1UlUl', name)
        if INTO and INTO.search(name) and name in self.o.funcs and self.depth < 4:
            self.sub(name)
            return
        k = self.ncall.get(name, 0)
        self.ncall[name] = k + 1
        fa = [self.f0(i) for i in range(1, 9)]
        self.ev.append(('call', name, [self.arg(self.r[i]) for i in range(3, 11)], fa, set(self.fresh), self.pc))
        self.fresh = set()
        fn = MATH.get(name)
        if fn:
            fn(self)
            self.rt[3] = None
            return
        p = params(name)
        use = regs(name)
        ty = {}
        if p:
            i = 3 if re.search(r'__F', name) and not re.search(r'__(\d|Q)', name) else 4
            for t in p[0]:
                if t in ('f', 'd'):
                    continue
                ty[i] = t
                i += 1
        for i in range(3, 11):
            v = self.r[i]
            if 0x20000000 <= v < 0x20100000 and (use is None or 'r%d' % i in use):
                self.stkargs.append((v, name, k, i))
                t = ty.get(i, '')
                n = 0
                if t[:1] in ('P', 'R') and t[1:2] != 'C':
                    n = 12 if t.endswith('Vector3') else 48 if t.endswith('Matrix3x4') else 0
                elif i == 3 and p and not name.startswith(('__ct__', '__dt__')):
                    n = 12 if ty.get(4, '').startswith('P') or p[1] else 0
                if i == 3 and name in RET:
                    n = RET[name]
                for j in range(0, n, 4):
                    self.m.pop(v + j, None)
                    self.t.pop(v + j, None)
        for i in [0] + list(range(4, 13)):
            self.r[i] = 0x0BAD0000 + i * 0x100
            self.rt[i] = None
        for i in range(0, 14):
            self.f[i] = [12345.0 + i, 12345.0 + i]
        key = ('ret', name, k)
        if name.startswith(('__nw', '__ct__')):
            if name.startswith('__nw'):
                self.r[3] = self.orc.ptr(key)
                self.rt[3] = None
        else:
            self.r[3] = self.orc.word(key)
            self.rt[3] = key
        self.r[4] = self.orc.small(('ret4', name, k))
        x = self.orc.flt(('fret', name, k))
        self.f[1] = [x, x]

    def sub(self, name):
        """runs a function of the same object (--into)"""
        old = self.base, self.ins, self.idx, self.pc, self.cover
        self.base, self.ins = self.o.funcs[name]
        self.idx = {x[0]: i for i, x in enumerate(self.ins)}
        self.cover = set()
        self.depth += 1
        q = self.run()
        self.depth -= 1
        self.base, self.ins, self.idx, self.pc, self.cover = old
        if q == 'steps':
            raise Stop('steps in ' + name)

    def cmpset(self, cr, a, b):
        self.cr[cr] = [int(a < b), int(a > b), int(a == b), 0] if a == a and b == b else [0, 0, 0, 1]

    def run(self):
        pc = 0
        ins = self.ins
        n = len(ins)
        for _ in range(self.steps):
            if pc >= n:
                return 'end'
            off, mn, ops, rel = ins[pc]
            self.pc = off - self.base
            self.cover.add(self.pc)
            q = self.step(off, mn, ops, rel)
            if q is None:
                pc += 1
            elif q == 'ret':
                return 'ret'
            else:
                if q not in self.idx:
                    if ops and rel is None:
                        return 'out'
                    return 'out'
                pc = self.idx[q]
        return 'steps'

    def step(self, off, mn, ops, rel):
        R, F, rt = self.r, self.f, self.rt
        p = ops.split(',') if ops else []
        dot = mn.endswith('.')
        b = mn.rstrip('.+-')
        ra = None
        val = None
        if rel is not None and rel[0] not in ('R_PPC_REL24', 'R_PPC_REL14'):
            i = int(rel[1].rsplit('@@', 1)[1])
            val = self.o.resolve(i, rel[2]) & M32
        g = lambda t: int(t[1:])
        if b[0] in 'ls' and (b in LS or b in LSX):
            up = b.endswith(('u', 'ux'))
            d = g(p[0])
            if b in LS:
                kind, w, st = LS[b]
                m = re.match(r'^(-?\w+)\((r?\d+)\)$', p[1])
                base = m.group(2)
                if val is not None and rel[0] == 'R_PPC_EMB_SDA21':
                    a = val
                elif val is not None:
                    a = val
                    if base != '0' and base[0] == 'r':
                        # lis (symbol@ha) + this: the high part holds the whole address already
                        a = (R[g(base)] + 0) & M32 if False else val + self.hioff.get(g(base), 0) if hasattr(self, 'hioff') else val
                    if up:
                        ra0 = g(base)
                    base = '0'
                else:
                    base = base if base[0] == 'r' else '0'
                    a = self.ea(R[g(base)], g(base), int(m.group(1), 0)) if base != '0' else int(m.group(1), 0) & M32
                ra = g(base) if base[0] == 'r' else ra0 if up and val is not None else None
            else:
                kind, w, st = LSX[b]
                x, y = p[1], p[2]
                ra = g(x) if x[0] == 'r' else None
                rb = g(y)
                a = ((R[ra] if ra is not None else 0) + R[rb]) & M32
                if a < 0x10000 or a > 0xFFFF0000:
                    if ra is not None and rt[ra] is not None:
                        self.need(rt[ra], 'p')
                    self.need(rt[rb], 'p')
                elif ra is not None and 0x40000000 <= R[ra] < 0x70000000 and 0x40000000 <= R[rb] < 0x70000000:
                    self.need(rt[rb], 's')
            if b == 'lwbrx':
                R[d] = int.from_bytes(self.rd(a, 4, 'w').to_bytes(4, 'big'), 'little'); rt[d] = None
            elif b == 'lhbrx':
                R[d] = int.from_bytes(self.rd(a, 2, 'b').to_bytes(2, 'big'), 'little'); rt[d] = None
            elif b == 'stwbrx':
                self.wr(a, 4, int.from_bytes(R[d].to_bytes(4, 'big'), 'little'))
            elif b == 'sthbrx':
                self.wr(a, 2, int.from_bytes((R[d] & 0xFFFF).to_bytes(2, 'big'), 'little'))
            elif kind == 'm':
                for i in range(d, 32):
                    if st:
                        self.wr(a + 4 * (i - d), 4, R[i])
                    else:
                        R[i] = self.rd(a + 4 * (i - d), 4, 'w')
            elif not st:
                if kind == 'f':
                    x = w2f(self.rd(a, 4, 'f'))
                    F[d] = [x, x]
                    self.fresh.add('f%d' % d)
                elif kind == 'd':
                    v = self.rd(a, 8, 'f')
                    x = DBITS.unpack(QB.pack(v))[0]
                    F[d] = [Raw(v) if x != x or abs(x) < 1e-300 and v else x, 0.0]
                    self.fresh.add('f%d' % d)
                else:
                    v = self.rd(a, w, 'w' if w == 4 else 'b')
                    if b.startswith('lha') and v & 0x8000:
                        v |= 0xFFFF0000
                    R[d] = v
                    rt[d] = self.t.get(a & ~3) if w == 4 else None
                    self.fresh.add('r%d' % d)
            else:
                if kind == 'f':
                    x = F[d][0]
                    self.wr(a, 4, f2w(self.f0(d)) if not isinstance(x, Raw) else 0)
                elif kind == 'd':
                    x = F[d][0]
                    self.wr(a, 8, int(x) if isinstance(x, Raw) else QB.unpack(DBITS.pack(x))[0])
                elif kind == 'i':
                    x = F[d][0]
                    self.wr(a, 4, int(x) & M32 if isinstance(x, Raw) else QB.unpack(DBITS.pack(x))[0] & M32)
                else:
                    self.wr(a, w, R[d])
                    if w == 4 and rt[d] is not None:
                        self.t[a & ~3] = rt[d]
            if up:
                R[ra] = a
            return None
        if b.startswith('psq_'):
            ld = b.startswith('psq_l')
            d = g(p[0])
            if b.endswith('x'):
                x = p[1]
                ra = g(x) if x[0] == 'r' else None
                a = ((R[ra] if ra is not None else 0) + R[g(p[2])]) & M32
                w1, q = int(p[3]), int(p[4])
            else:
                m = re.match(r'^(-?\w+)\((r?\d+)\)$', p[1])
                if val is not None:
                    a = val
                else:
                    ra = g(m.group(2))
                    a = self.ea(R[ra], ra, int(m.group(1), 0))
                w1, q = int(p[2]), int(p[3])
            ty = self.gqr[q] if q else 0
            cnt = 1 if w1 else 2
            if ty in QT:
                sz, sn = QT[ty]
                sc = 0
                if ld:
                    v = []
                    for i in range(cnt):
                        x = self.rd(a + i * sz, sz, 'b')
                        if sn and x >> (8 * sz - 1):
                            x -= 1 << (8 * sz)
                        v.append(float(x) / (1 << self.gqr.get(('s', q), 0)))
                    F[d] = [v[0], v[1] if cnt == 2 else 1.0]
                else:
                    for i in range(cnt):
                        lo, hi = (-(1 << (8 * sz - 1)), (1 << (8 * sz - 1)) - 1) if sn else (0, (1 << (8 * sz)) - 1)
                        x = F[d][i] * (1 << self.gqr.get(('s', q), 0))
                        self.wr(a + i * sz, sz, max(lo, min(hi, int(x) if x == x and abs(x) < 1e12 else (hi if x > 0 else lo))))
            elif ld:
                v = [w2f(self.rd(a + 4 * i, 4, 'f')) for i in range(cnt)]
                F[d] = [v[0], v[1] if cnt == 2 else 1.0]
            else:
                for i in range(cnt):
                    x = self.f0(d) if i == 0 else F[d][1]
                    self.wr(a + 4 * i, 4, f2w(sg(x)))
            if ld:
                self.fresh.add('f%d' % d)
            if 'u' in b[5:]:
                R[ra] = a
            return None
        # branches
        if b == 'bl':
            self.call(symex._plain(rel[1]) if rel else 'local_%s' % ops)
            return None
        if b in ('bctrl', 'blrl'):
            self.call('ptr:%08x' % (self.ctr if b == 'bctrl' else self.lr))
            return None
        if b == 'b':
            if rel is not None:
                self.call(symex._plain(rel[1]))
                return 'ret'
            return int(ops, 16)
        if b == 'blr':
            return 'ret'
        if b == 'bctr':
            t = self.ctr
            for i, a0 in self.o.secb.items():
                if self.o.secname[i].startswith('.text') and a0 <= t < a0 + 0x1000000 and t - a0 in self.idx:
                    return t - a0
            raise Stop('bctr %x' % t)
        if b in ('bdnz', 'bdz'):
            self.ctr = (self.ctr - 1) & M32
            return int(p[-1], 16) if (self.ctr != 0) == (b == 'bdnz') else None
        if b in BR:
            cr = 0
            if p and p[0].startswith('cr'):
                cr = int(p[0][2:]); p = p[1:]
            bit, want = BR[b]
            if self.cr[cr][bit] == want:
                return 'ret' if b.endswith('lr') else int(p[0], 16)
            return None
        if b in ('cror', 'crand', 'crxor', 'crnor', 'crclr', 'crset', 'mcrf', 'mfcr', 'mtcr', 'mtcrf', 'crnot', 'crmove'):
            if b == 'mcrf':
                self.cr[int(p[0][2:])] = list(self.cr[int(p[1][2:])]); return None
            if b == 'mfcr':
                v = 0
                for c in self.cr:
                    for x in c:
                        v = v << 1 | x
                R[g(p[0])] = v; rt[g(p[0])] = None; return None
            if b in ('mtcr', 'mtcrf'):
                v = R[g(p[-1])]
                self.cr = [[v >> (31 - 4 * i - j) & 1 for j in range(4)] for i in range(8)]; return None
            if b in ('crclr', 'crset'):
                c, i = crbit(p[0]); self.cr[c][i] = int(b == 'crset'); return None
            c, i = crbit(p[0])
            x = [self.cr[u][v] for u, v in map(crbit, p[1:])]
            self.cr[c][i] = {'cror': lambda: x[0] | x[1], 'crand': lambda: x[0] & x[1], 'crxor': lambda: x[0] ^ x[1], 'crnor': lambda: 1 - (x[0] | x[1]), 'crnot': lambda: 1 - x[0], 'crmove': lambda: x[0]}[b]()
            return None
        if b in ('cmpw', 'cmplw', 'cmpwi', 'cmplwi'):
            cr = 0
            if p[0].startswith('cr'):
                cr = int(p[0][2:]); p = p[1:]
            x = R[g(p[0])]
            y = R[g(p[1])] if not b.endswith('i') else int(p[1], 0) & M32
            P = lambda v: 0x40000000 <= v < 0x70000000
            if y and P(x) and (y < 0x10000 or y > 0xFFFF0000):
                self.isint(g(p[0]))
            if x and P(y) and not b.endswith('i') and (x < 0x10000 or x > 0xFFFF0000):
                self.isint(g(p[1]))
            if P(x) and P(y) and x != y and not b.endswith('i') and rt[g(p[0])] is None:
                pass
            if b.startswith('cmpl'):
                self.cmpset(cr, x, y)
            else:
                self.cmpset(cr, s32(x), s32(y))
            return None
        if b in ('mtlr', 'mtctr'):
            if b == 'mtlr':
                self.lr = R[g(p[0])]
            else:
                self.isint(g(p[0])) if False else None
                self.ctr = R[g(p[0])]
            return None
        if b in ('mflr', 'mfctr'):
            R[g(p[0])] = self.lr if b == 'mflr' else self.ctr; rt[g(p[0])] = None
            return None
        if b == 'mtgqr':
            v = R[g(p[1])]
            self.gqr[int(p[0])] = v & 7
            self.gqr[('s', int(p[0]))] = v >> 8 & 63
            return None
        if b in ('nop', 'sync', 'isync', 'dcbz', 'dcbst', 'dcbf', 'dcbt', 'dcbi'):
            return None
        # floating point
        if b[0] == 'f' or b.startswith('ps_'):
            self.fp(b, p)
            return None
        # integer
        d = g(p[0])
        nt = None
        if b == 'li':
            v = val if val is not None else int(p[1], 0)
        elif b == 'lis':
            v = val if val is not None else (int(p[1], 0) << 16)
        elif b == 'mr':
            v = R[g(p[1])]; nt = rt[g(p[1])]
        elif b in ('addi', 'addis', 'addic', 'subi'):
            if val is not None:
                v = val
            else:
                k = int(p[2], 0)
                s = g(p[1]) if p[1][0] == 'r' else None
                if b == 'addis':
                    k <<= 16
                if b == 'addic':
                    x = R[s] + (k & M32); self.ca = x >> 32
                v = (R[s] if s is not None else 0) + k
                nt = rt[s] if s is not None else None
        elif b in ('add', 'addc'):
            x, y = g(p[1]), g(p[2])
            v = R[x] + R[y]
            P = lambda v: 0x40000000 <= v < 0x70000000
            if P(R[x]) and P(R[y]):
                self.isint(y)
            if b == 'addc':
                self.ca = v >> 32
            nt = rt[x] or rt[y] if (R[x] < 0x10000 and R[y] < 0x10000) else None
        elif b in ('subf', 'subfc', 'sub'):
            x, y = R[g(p[1])], R[g(p[2])]
            P = lambda v: 0x40000000 <= v < 0x70000000
            if P(x) != P(y):
                if P(x):
                    self.isint(g(p[1]))
                elif y > 0xFFFF:
                    pass
            v = y - x
            if b == 'subfc':
                self.ca = int(y >= x)
        elif b == 'subfic':
            y = int(p[2], 0) & M32; x = R[g(p[1])]
            v = y - x; self.ca = int(y >= x)
        elif b == 'subfe':
            v = (~R[g(p[1])] & M32) + R[g(p[2])] + self.ca; self.ca = v >> 32
        elif b == 'adde':
            v = R[g(p[1])] + R[g(p[2])] + self.ca; self.ca = v >> 32
        elif b == 'addze':
            v = R[g(p[1])] + self.ca; self.ca = v >> 32
        elif b == 'subfze':
            v = (~R[g(p[1])] & M32) + self.ca; self.ca = v >> 32
        elif b == 'addme':
            v = R[g(p[1])] + self.ca + M32; self.ca = v >> 32
        elif b == 'neg':
            v = -R[g(p[1])]
        elif b in ('mulli', 'mullw', 'mulhw', 'mulhwu'):
            self.isint(g(p[1]))
            x = R[g(p[1])]
            if b == 'mulli':
                v = x * int(p[2], 0)
            else:
                self.isint(g(p[2]))
                y = R[g(p[2])]
                v = x * y if b == 'mullw' else (s32(x) * s32(y)) >> 32 if b == 'mulhw' else (x * y) >> 32
        elif b in ('divw', 'divwu'):
            self.isint(g(p[1])); self.isint(g(p[2]))
            x, y = R[g(p[1])], R[g(p[2])]
            if b == 'divw':
                x, y = s32(x), s32(y)
            if y == 0:
                v = 0
            else:
                v = abs(x) // abs(y)
                if (x < 0) != (y < 0):
                    v = -v
        elif b in ('and', 'or', 'xor', 'nor', 'nand', 'andc', 'orc', 'eqv'):
            x, y = R[g(p[1])], R[g(p[2])]
            v = {'and': x & y, 'or': x | y, 'xor': x ^ y, 'nor': ~(x | y), 'nand': ~(x & y), 'andc': x & ~y, 'orc': x | ~y, 'eqv': ~(x ^ y)}[b]
        elif b == 'not':
            v = ~R[g(p[1])]
        elif b in ('ori', 'oris', 'andi', 'andis', 'xori', 'xoris'):
            k = int(p[2], 0)
            if b.endswith('is'):
                k <<= 16
            x = R[g(p[1])]
            if b == 'xoris':
                self.isint(g(p[1]))
            v = x & k if b[0] == 'a' else x | k if b[0] == 'o' else x ^ k
        elif b in ('slw', 'srw', 'sraw', 'srawi'):
            x = R[g(p[1])]
            s = (R[g(p[2])] & 63) if b != 'srawi' else int(p[2], 0)
            if b == 'slw':
                self.isint(g(p[1]))
                v = x << s if s < 32 else 0
            elif b == 'srw':
                v = x >> s if s < 32 else 0
            else:
                v = s32(x) >> min(s, 31)
                self.ca = int(s32(x) < 0 and (x & ((1 << min(s, 32)) - 1)) != 0)
        elif b in ('slwi', 'srwi', 'clrlwi', 'clrrwi', 'rotlwi', 'rotrwi', 'rlwinm', 'rlwimi', 'rlwnm', 'extrwi', 'extlwi', 'clrlslwi', 'rotlw', 'insrwi', 'inslwi'):
            x = R[g(p[1])]
            if b in ('rlwnm', 'rotlw'):
                s = R[g(p[2])] & 31
            else:
                s = int(p[2], 0)
            rot = lambda x, s: (x << s | x >> (32 - s)) & M32 if s else x
            if b == 'slwi':
                self.isint(g(p[1])); v = x << s
                nt = None
            elif b == 'srwi':
                v = x >> s
            elif b == 'clrlwi':
                v = x & (M32 >> s)
            elif b == 'clrrwi':
                v = x & (M32 << s)
            elif b in ('rotlwi', 'rotlw'):
                v = rot(x, s)
            elif b == 'rotrwi':
                v = rot(x, 32 - s)
            elif b == 'extrwi':
                n, bb = s, int(p[3], 0); v = rot(x, (bb + n) & 31) & mask(32 - n, 31)
            elif b == 'extlwi':
                n, bb = s, int(p[3], 0); v = rot(x, bb) & mask(0, n - 1)
            elif b == 'clrlslwi':
                n = int(p[3], 0); v = rot(x, n) & mask(s - n, 31 - n)
            elif b == 'rlwimi':
                mk = mask(int(p[3], 0), int(p[4], 0)); v = rot(x, s) & mk | R[d] & ~mk
            elif b == 'insrwi':
                n, bb = s, int(p[3], 0); mk = mask(bb, bb + n - 1); v = rot(x, (32 - bb - n) & 31) & mk | R[d] & ~mk
            else:
                v = rot(x, s) & mask(int(p[3], 0), int(p[4], 0))
        elif b == 'extsb':
            v = R[g(p[1])] & 255; v -= 256 if v & 128 else 0
        elif b == 'extsh':
            v = R[g(p[1])] & 0xFFFF; v -= 0x10000 if v & 0x8000 else 0
        elif b == 'cntlzw':
            v = 32 - R[g(p[1])].bit_length()
        elif b in ('mfspr', 'mftb', 'mfmsr', 'mtspr', 'mtmsr'):
            v = R[d] if b.startswith('mt') else 0
        else:
            raise Stop('mnemonic ' + mn)
        v &= M32
        R[d] = v
        rt[d] = nt
        self.fresh.add('r%d' % d)
        if dot:
            self.cmpset(0, s32(v), 0)
        return None

    def fp(self, b, p):
        F = self.f
        if b in ('fcmpo', 'fcmpu', 'ps_cmpo0', 'ps_cmpu0', 'ps_cmpo1', 'ps_cmpu1'):
            k = 1 if b.endswith('1') else 0
            x, y = F[int(p[1][1:])][k], F[int(p[2][1:])][k]
            if abs(x - y) < 2e-5 * max(abs(x), abs(y), 1.0) and x != y and x == x and y == y:
                self.near = True
            self.cmpset(int(p[0][2:]), x, y)
            return
        d = int(p[0][1:])
        x = [F[int(t[1:])] if t[0] == 'f' else None for t in p[1:]]
        self.fresh.add('f%d' % d)
        if b == 'fctiwz' or b == 'fctiw':
            v = self.f0(int(p[1][1:]))
            v = 0x80000000 if v != v else 0x7FFFFFFF if v >= 2147483647.0 else 0x80000000 if v <= -2147483648.0 else int(v) & M32
            F[d] = [Raw(0xFFF8000000000000 | v), 0.0]
            return
        if b == 'fmr':
            F[d] = [x[0][0], F[d][1]]; return
        if b in ('fneg', 'fabs', 'fnabs'):
            v = self.f0(int(p[1][1:]))
            F[d] = [{'fneg': -v, 'fabs': abs(v), 'fnabs': -abs(v)}[b], F[d][1]]; return
        if b == 'fsel':
            F[d] = [x[1][0] if x[0][0] >= 0 else x[2][0], F[d][1]]; return
        mul = lambda a, c: a * c
        if b == 'frsp':
            v = sg(self.f0(int(p[1][1:]))); F[d] = [v, v]; return
        if b in FA:
            v = FA[b](*[q[0] for q in x])
            if b.endswith('s') and b not in ('fabs',) or b in ('fres',):
                v = sg(v); F[d] = [v, v]
            else:
                F[d] = [v, F[d][1]]
            return
        A = x
        nan = float('nan')
        if b in ('ps_add', 'ps_sub', 'ps_mul', 'ps_div', 'ps_madd', 'ps_msub', 'ps_nmadd', 'ps_nmsub', 'ps_neg', 'ps_mr', 'ps_abs', 'ps_res', 'ps_rsqrte', 'ps_sel'):
            fn = {'ps_add': lambda a, c: a + c, 'ps_sub': lambda a, c: a - c, 'ps_mul': mul, 'ps_div': lambda a, c: a / c if c else nan, 'ps_madd': lambda a, c, e: a * c + e, 'ps_msub': lambda a, c, e: a * c - e, 'ps_nmadd': lambda a, c, e: -(a * c + e), 'ps_nmsub': lambda a, c, e: -(a * c - e), 'ps_neg': lambda a: -a, 'ps_mr': lambda a: a, 'ps_abs': abs, 'ps_res': lambda a: 1 / a if a else nan, 'ps_rsqrte': lambda a: a ** -.5 if a > 0 else nan, 'ps_sel': lambda a, c, e: c if a >= 0 else e}[b]
            F[d] = [sg(fn(*[q[k] for q in x])) for k in (0, 1)]
        elif b in ('ps_madds0', 'ps_madds1'):
            k = int(b[-1]); F[d] = [sg(A[0][i] * A[1][k] + A[2][i]) for i in (0, 1)]
        elif b in ('ps_muls0', 'ps_muls1'):
            k = int(b[-1]); F[d] = [sg(A[0][i] * A[1][k]) for i in (0, 1)]
        elif b == 'ps_sum0':
            F[d] = [sg(A[0][0] + A[2][1]), A[1][1]]
        elif b == 'ps_sum1':
            F[d] = [A[1][0], sg(A[0][0] + A[2][1])]
        elif b.startswith('ps_merge'):
            i, j = int(b[-2]), int(b[-1]); F[d] = [A[0][i], A[1][j]]
        else:
            raise Stop('mnemonic ' + b)

def _div(a, c):
    return a / c if c else (math.copysign(math.inf, a) if a else 0.0)

FA = {}
for s in ('', 's'):
    FA['fadd' + s] = lambda a, c: a + c
    FA['fsub' + s] = lambda a, c: a - c
    FA['fmul' + s] = lambda a, c: a * c
    FA['fdiv' + s] = _div
    FA['fmadd' + s] = lambda a, c, e: a * c + e
    FA['fmsub' + s] = lambda a, c, e: a * c - e
    FA['fnmadd' + s] = lambda a, c, e: -(a * c + e)
    FA['fnmsub' + s] = lambda a, c, e: -(a * c - e)
FA['fres'] = lambda a: 1 / a if a else math.inf
FA['frsqrte'] = lambda a: a ** -.5 if a > 0 else math.inf
FA['fsqrts'] = lambda a: math.sqrt(a) if a > 0 else 0.0

BR = {}
for n, bit, want in (('beq', 2, 1), ('bne', 2, 0), ('blt', 0, 1), ('bge', 0, 0), ('bgt', 1, 1), ('ble', 1, 0), ('bso', 3, 1), ('bns', 3, 0), ('bun', 3, 1), ('bnu', 3, 0)):
    BR[n] = (bit, want)
    BR[n + 'lr'] = (bit, want)

LS = {}
LSX = {}
for n, k, w, st in (('lwz', 'w', 4, 0), ('lbz', 'w', 1, 0), ('lhz', 'w', 2, 0), ('lha', 'w', 2, 0), ('lfs', 'f', 4, 0), ('lfd', 'd', 8, 0),
                    ('stw', 'w', 4, 1), ('stb', 'w', 1, 1), ('sth', 'w', 2, 1), ('stfs', 'f', 4, 1), ('stfd', 'd', 8, 1), ('lmw', 'm', 4, 0), ('stmw', 'm', 4, 1)):
    LS[n] = LS[n + 'u'] = (k, w, st)
    LSX[n + 'x'] = LSX[n + 'ux'] = (k, w, st)
LSX['stfiwx'] = ('i', 4, 1)
LSX['lwbrx'] = ('w', 4, 0); LSX['lhbrx'] = ('w', 2, 0); LSX['stwbrx'] = ('w', 4, 1); LSX['sthbrx'] = ('w', 2, 1)
UPD = None

def close(a, b):
    if a == b or (a != a and b != b):
        return True
    if a != a or b != b or math.isinf(a) or math.isinf(b):
        return False
    return abs(a - b) <= 1e-3 * max(abs(a), abs(b)) + 2e-4

def same(a, b):
    """two words"""
    if a == b:
        return True
    if not isinstance(a, int) or not isinstance(b, int):
        return False
    ea, eb = a >> 23 & 255, b >> 23 & 255
    if (ea or not a & 0x7FFFFFFF) and (eb or not b & 0x7FFFFFFF) and 0 <= ea < 200 and 0 <= eb < 200:
        fa, fb = w2f(a), w2f(b)
        if ea > 90 or eb > 90 or not a or not b:
            return close(fa, fb)
    return False

_glob = [False]

CACHE = '/tmp/emu-arity3-%d.pickle' % os.getuid()
EXTENT = {}
SRC = re.compile(r'\b([rf]\d+)\b')

def scan(ins):
    """argument registers read before being written, and the callee they may be handed to untouched"""
    live = set(['r%d' % i for i in range(3, 11)] + ['f%d' % i for i in range(1, 9)])
    use = set()
    for off, mn, ops, rel in ins:
        b = mn.rstrip('.+-')
        if b == 'bl' and rel and NOCALL.match(symex._plain(rel[1])):
            continue
        if b == 'bl' or b == 'bctrl' or (b == 'b' and rel):
            return use, live, symex._plain(rel[1]) if rel and b != 'bctrl' else None
        if b in ('blr',):
            break
        if b[0] == 'b':
            continue
        p = SRC.findall(ops)
        if not p:
            continue
        st = b.startswith(('st', 'psq_st', 'cmp', 'fcmp', 'mt', 'ps_cmp')) or b == 'rlwimi'
        rd = p if st else p[1:]
        if b in ('xor', 'subf') and len(p) == 3 and p[1] == p[2]:
            rd = []
        for x in rd:
            if x in live:
                use.add(x)
        if not st:
            live.discard(p[0])
        if b == 'lmw':
            break
    return use, live, None

WID = {'lwz': 4, 'lbz': 1, 'lhz': 2, 'lha': 2, 'lfs': 4, 'lfd': 8, 'stw': 4, 'stb': 1, 'sth': 2, 'stfs': 4, 'stfd': 8, 'psq_l': 8, 'psq_st': 8}

def extent(ins):
    """argument register -> bytes that the callee reads or writes through it (what it hands to others: not seen)"""
    al = {'r%d' % i: 'r%d' % i for i in range(3, 11)}
    out, pas, calls = {}, set(), []
    for off, mn, ops, rel in ins:
        b = mn.rstrip('.+-')
        p = ops.split(',')
        m = re.match(r'^(-?\d+)\((r\d+)\)$', p[1]) if len(p) > 1 else None
        if m and m.group(2) in al and b in WID and rel is None:
            w = 4 if b.startswith('psq') and p[2] == '1' else WID[b]
            a = al[m.group(2)]
            out[a] = max(out.get(a, 0), int(m.group(1)) + w)
        if b == 'mr' and p[1] in al:
            al[p[0]] = al[p[1]]
            continue
        if b in ('addi', 'add') and any(x in al for x in p[1:]) or b.endswith('x') and any(x in al for x in p[1:]):
            pas |= set(al[x] for x in p[1:] if x in al)
        if b in ('bl', 'bctrl') and not (rel and NOCALL.match(symex._plain(rel[1]))):
            for i in range(3, 13):
                x = 'r%d' % i
                if x in al:
                    calls.append((symex._plain(rel[1]) if rel and b == 'bl' else None, x, al[x]))
                    del al[x]
            continue
        if p and p[0] in al and not b.startswith(('st', 'psq_st', 'cmp', 'mt', 'b')):
            del al[p[0]]
    return out, pas, calls

def arities():
    import pickle, glob
    if os.path.exists(CACHE):
        out, e = pickle.load(open(CACHE, 'rb'))
        EXTENT.update(e)
        return out
    raw = {}
    for f in glob.glob('build/SLSP01/obj/**/*.o', recursive=True):
        for n, (b, ins) in symex.disasm(f).items():
            if n not in raw:
                raw[n] = scan(ins)
                EXTENT[n] = extent(ins)
    out = {n: set(v[0]) for n, v in raw.items()}
    for _ in range(3):
        for n, (u, live, c) in raw.items():
            if c in out:
                out[n] |= out[c] & live
    for n, (e, pas, calls) in list(EXTENT.items()):
        for c, x, a in calls:
            if c is None or c not in out or x in out[c]:
                pas.add(a)
        EXTENT[n] = (e, pas)
    pickle.dump((out, EXTENT), open(CACHE, 'wb'))
    return out

def regs(name):
    if name in MARG:
        a = MARG[name]
        return set(['r%d' % (3 + i) for i in range(a[0])] + ['f%d' % (1 + i) for i in range(a[1])])
    if not _glob[0]:
        _glob[0] = arities()
    return _glob[0].get(name)

def arity(name):
    p = params(name)
    if p is None:
        return None
    st = bool(re.search(r'__F', name)) and not re.search(r'__(\d|Q\d)', name)
    ni = sum(1 for t in p[0] if t not in ('f', 'd', 'v')) + 1
    nf = sum(1 for t in p[0] if t in ('f', 'd'))
    return ni, nf

MARG = {'PSVECMag': (1, 0), 'PSVECSquareMag': (1, 0), 'PSVECNormalize': (2, 0), 'PSVECScale': (2, 1), 'PSVECDotProduct': (2, 0), 'PSMTXRotRad': (2, 1), 'PSMTXScale': (1, 3), 'PSMTXTrans': (1, 3),
        'PSMTXConcat': (3, 0), 'PSMTXMultVec': (3, 0), 'PSMTXMultVecSR': (3, 0), 'PSMTXCopy': (2, 0), 'PSMTXIdentity': (1, 0), 'PSVECAdd': (3, 0), 'PSVECSubtract': (3, 0), 'PSVECCrossProduct': (3, 0),
        'PSMTXRotAxisRad': (2, 1), 'PSMTXMultVecArray': (4, 0), 'memcpy': (3, 0), 'memset': (3, 0), 'strlen': (1, 0), 'strcmp': (2, 0), 'strncmp': (3, 0), 'PSMTXInverse': (2, 0), 'PSMTXTranspose': (2, 0), 'PSMTX44MultVec': (3, 0),
        'SinCosFIdx__Q24nw4r4mathFPfPff': (2, 1), '__cvt_fp2unsigned': (0, 1), 'atan2': (0, 2), 'sin': (0, 1), 'cos': (0, 1), 'tan': (0, 1), 'OSGetTick': (0, 0), 'rand': (0, 0), '__dl__FPv': (1, 0)}
OUTONLY = {'PSMTXConcat': 5, 'PSMTXMultVec': 5, 'PSMTXMultVecSR': 5, 'PSVECCrossProduct': 5, 'PSVECNormalize': 4, 'PSVECAdd': 5, 'PSVECSubtract': 5, 'PSVECScale': 4, 'PSMTXRotRad': 3, 'PSMTXScale': 3, 'PSMTXTrans': 3, 'PSMTXIdentity': 3, 'PSMTXCopy': 4, 'PSMTXInverse': 4, 'PSMTXMultVecArray': 5, 'PSMTXRotAxisRad': 3, 'PSMTX44MultVec': 5}

def show(v):
    if isinstance(v, int):
        f = w2f(v)
        return '%x%s' % (v, '(%.4g)' % f if 1e-4 < abs(f) < 1e6 else '')
    if isinstance(v, tuple):
        return v[0] + ':' + (','.join(show(x) for x in v[1][:6]) if v[0] == 'stk' else repr(v[1].split(b'\0')[0])[:40])
    return repr(v)[:40]

def cmpev(a, b):
    if a[0] != b[0]:
        return ['another event: %s / %s' % (a[1], b[1])]
    if a[0] == 'hw':
        if a[1:3] != b[1:3] or not same(a[3], b[3]):
            return ['hw %x <- %s | %s' % (a[1], show(a[3]), show(b[3]))]
        return []
    if a[1] != b[1]:
        return ['another call: %s | %s' % (a[1], b[1])]
    out = []
    use = regs(a[1])
    ar = arity(a[1]) if use is None else None
    for i in range(8):
        x, y = a[2][i], b[2][i]
        r = 'r%d' % (i + 3)
        if use is not None and r not in use or ar and i >= ar[0]:
            continue
        if use is None and not ar and (r not in a[4] or r not in b[4]):
            continue
        if OUTONLY.get(a[1]) == i + 3 or a[1].startswith('SinCosFIdx'):
            if isinstance(x, tuple) and isinstance(y, tuple):
                continue
        if isinstance(x, tuple) and isinstance(y, tuple) and x[0] == y[0]:
            if x[0] == 'dat':
                p, q = x[1], y[1]
                if p == q or not p[:1].strip(b'\0') and not q[:1].strip(b'\0') or (b'\0' in p and p.split(b'\0')[0] == q.split(b'\0')[0] and len(p.split(b'\0')[0]) > 1) or p[:4] == q[:4]:
                    continue
                out.append('%s %s | %s' % (r, show(x), show(y)))
                continue
            e, pas = EXTENT.get(a[1], ({}, ()))
            known = e.get(r, 0)
            n = 12 if a[1].startswith('PSVEC') or i == 1 and a[1] in ('PSMTXMultVec', 'PSMTXMultVecSR', 'PSMTX44MultVec', 'PSMTXRotAxisRad') else 48 if a[1].startswith('PSMTX') else 64
            for j, (p, q) in enumerate(zip(x[1], y[1])):
                if 4 * j >= n or known and 4 * j >= known and r not in pas:
                    break
                if p is None and q is None:
                    break
                if p is None or q is None or not same(p, q):
                    out.append('%s+%x %s | %s%s' % (r, 4 * j, show(p), show(q), ' (weak)' if j and n == 64 and 4 * j >= known else ' (unset)' if p is None or q is None else ''))
                    break
        elif isinstance(x, tuple) or isinstance(y, tuple) or not same(x, y):
            out.append('%s %s | %s%s' % (r, show(x), show(y), '' if ar or use is not None else ' (weak)'))
    for i in range(8):
        r = 'f%d' % (i + 1)
        if use is not None and r not in use or ar and i >= ar[1] or use is None and not ar and (r not in a[4] or r not in b[4]):
            continue
        if not close(a[3][i], b[3][i]):
            out.append('%s %.6g | %.6g%s' % (r, a[3][i], b[3][i], '' if ar or use is not None else ' (weak)'))
    return out

def consts(o, sym):
    ints, fl = set(), set()
    sh = {}
    for off, mn, ops, rel in o.funcs[sym][1]:
        q = ops.split(',')
        if mn in ('srawi', 'srwi', 'extrwi') and len(q) >= 3:
            sh[q[0]] = int(q[2], 0)
        elif mn in ('cmpwi', 'cmplwi') and q[-2] in sh and mn:
            for y in (0, 0xFFFFFFFF, 0x5A5A5A5A):
                n = sh[q[-2]]
                ints.add(((int(q[-1], 0) << n) | (y & ((1 << n) - 1))) & M32)
        if mn in ('cmpwi', 'cmplwi'):
            k = int(ops.split(',')[-1], 0)
            if -0x8000 <= k < 0x10000:
                ints |= {k, k + 1, max(k - 1, 0)}
        m = re.match(r'(?:andi|rlwinm|clrlwi)\.', mn)
        if mn in ('rlwinm.', 'rlwinm', 'clrlwi.', 'clrlwi', 'rlwimi'):
            p = ops.split(',')
            if mn.startswith('rlwinm'):
                s, mb, me = int(p[2]), int(p[3]), int(p[4])
                mk = mask(mb, me)
                mk = (mk >> s | mk << (32 - s)) & M32 if s else mk
                if bin(mk).count('1') <= 3:
                    ints.add(mk)
            elif mn.startswith('clrlwi') and int(p[2]) > 24:
                ints.add(1)
        if mn == 'lfs' and rel:
            i = int(rel[1].rsplit('@@', 1)[1])
            a = o.resolve(i, rel[2])
            b = [o.initial(a + k) for k in range(4)]
            if None not in b:
                x = FBITS.unpack(bytes(b))[0]
                if x == x and abs(x) < 1e7:
                    fl.add(x)
    return sorted(ints), sorted(fl)

def combos(ints, seed):
    r = random.Random(seed)
    big = [k for k in ints if k >= 0x20 and bin(k & M32).count('1') <= 3]
    out = list(ints)
    for _ in range(6):
        if big:
            v = 0
            for k in big:
                if r.random() < 0.4:
                    v |= k
            out.append(v)
    return out

SEED0 = 0
def compare(O, U, sym, seeds=40, steps=12000, verbose=False, only=None, budget=60):
    import time
    regs('')
    t0 = time.time()
    U.link(sym)
    ints, fl = consts(O, sym)
    cover = set()
    found = {}
    ok = bad = lim = 0
    tried = {}
    n = 0
    for seed in ([only] if only is not None else range(SEED0, SEED0 + seeds)):
        if time.time() - t0 > budget:
            break
        n += 1
        orc = Oracle(seed, combos(ints, seed), fl)
        res = None
        for _ in range(400):
            if time.time() - t0 > budget * 1.5:
                break
            try:
                orc.v = {}
                a = Cpu(O, sym, orc, U, steps); a.near = False
                ra = a.run()
                b = Cpu(U, sym, orc, O, steps); b.near = False
                rb = b.run()
                res = True
                break
            except Restart:
                continue
            except Stop as e:
                tried[str(e)] = tried.get(str(e), 0) + 1
                break
            except RecursionError:
                break
        if not res:
            bad += 1
            continue
        cover |= a.cover
        if 'steps' in (ra, rb):
            lim += 1
        if a.near or b.near:
            tried['near comparison'] = tried.get('near comparison', 0) + 1
        ds = []
        for i, (x, y) in enumerate(zip(a.ev, b.ev)):
            d = cmpev(x, y)
            for t in d:
                ds.append((x[-1], y[-1], (x[1] if x[0] == 'call' else 'hw') if isinstance(x[1], str) else 'hw', t))
            if d and d[0].startswith('another'):
                break
        else:
            if 'steps' not in (ra, rb):
                if len(a.ev) != len(b.ev):
                    e = (a.ev if len(a.ev) > len(b.ev) else b.ev)[min(len(a.ev), len(b.ev))]
                    ds.append((e[-1], e[-1], 'calls', '%d | %d events, first extra %s' % (len(a.ev), len(b.ev), e[1])))
                for w in sorted(set(a.written) | set(b.written)):
                    p = a.norm(IB.unpack(bytes(a.fetch(w, 'w')))[0]); q = b.norm(IB.unpack(bytes(b.fetch(w, 'w')))[0])
                    if not same(p, q):
                        ds.append((a.written.get(w, -1), b.written.get(w, -1), 'mem', '[%x] %s | %s' % (w, show(p), show(q))))
                if ra == rb == 'ret' and a.r[3] != b.r[3]:
                    x, y = a.arg(a.r[3]), b.arg(b.r[3])
                    if x != y and not (isinstance(x, tuple) and isinstance(y, tuple)):
                        ds.append((-1, -1, 'r3', '%s | %s (weak)' % (show(x), show(y))))
        if not ds:
            ok += 1
        for q in ds[:8]:
            if a.uninit and b.uninit:
                q = q[:3] + (q[3] + ' (both read stack nobody wrote)',)
            key = (q[0], q[2], q[3].split(' ')[0] if q[2] != 'mem' else '')
            e = found.setdefault(key, [0, seed, q])
            e[0] += 1
    runs = n
    n = len(O.funcs[sym][1])
    miss = [x[0] - O.funcs[sym][0] for x in O.funcs[sym][1] if x[0] - O.funcs[sym][0] not in cover]
    return dict(runs=runs, ok=ok, bad=bad, lim=lim, cover=100.0 * (n - len(miss)) / n, found=found, miss=miss, notes=tried)

def report(u, s, R, pct, seeds, verbose):
    strong = [q for q in R['found'].values() if 'weak' not in q[2][3]]
    print('%s %s %s  %s: %d/%d runs equal, %.0f%% of the original executed%s%s' % ('==' if R['found'] else 'ok', u, pct, s, R['ok'], R['runs'], R['cover'], ', %d cut' % R['lim'] if R['lim'] else '', ', %d failed %s' % (R['bad'], R['notes']) if R['bad'] else (' %s' % R['notes'] if R['notes'] else '')))
    for q in sorted(R['found'].values(), key=lambda q: ('weak' in q[2][3], q[2][0]))[:40 if verbose else 12]:
        print('   %4s/%-4s x%-3d seed %-3d %s: %s' % ('%X' % q[2][0] if q[2][0] >= 0 else '-', '%X' % q[2][1] if q[2][1] >= 0 else '-', q[0], q[1], q[2][2][:60], q[2][3][:200]))
    if verbose and R['miss']:
        g, m = [], R['miss']
        a = b = m[0]
        for x in m[1:] + [1 << 30]:
            if x == b + 4:
                b = x
            else:
                g.append('%X-%X' % (a, b)); a = b = x
        print('   not executed: ' + ' '.join(g[:60]))
    sys.stdout.flush()

def pair(u):
    O = Obj('build/SLSP01/obj/%s.o' % u, 0x90000000)
    U = Obj('build/SLSP01/src/%s.o' % u, 0xA0000000, O)
    return O, U

def main():
    a = sys.argv[1:]
    v = '--v' in a
    if v:
        a.remove('--v')
    def opt(n, d):
        if n in a:
            i = a.index(n); x = a[i + 1]; del a[i:i + 2]; return x
        return d
    seeds = int(opt('--seeds', 100)); budget = float(opt('--time', 20)); steps = int(opt('--steps', 12000)); only = opt('--seed', None); lst = opt('--list', None); unit = opt('--unit', None)
    lo = float(opt('--min', 0)); hi = float(opt('--max', 99.999))
    while '--ret' in a:
        n, z = opt('--ret', None).split('=')
        RET[n] = int(z, 0)
    global INTO
    INTO = opt('--into', None)
    INTO = re.compile(INTO) if INTO else None
    jobs = {}
    if lst:
        for l in open(lst):
            p = l.rstrip('\n').split('|')
            jobs.setdefault(p[0], []).append((p[-1], ''))
    elif unit:
        for n, ours, orig, pct in symex.units():
            if n == unit or unit.endswith('/') and n.startswith(unit):
                jobs[n] = [(s, '%.2f%%' % q) for s, q in pct.items() if lo <= q <= hi]
    else:
        jobs[a[0]] = [(a[1], '')]
    for u, fs in jobs.items():
        if not fs:
            continue
        try:
            O, U = pair(u)
        except Exception as e:
            print('?? %s: %r' % (u, e)); continue
        for s, q in fs:
            if s not in O.funcs or s not in U.funcs:
                print('-- %s %s: not in both objects' % (u, s)); continue
            try:
                R = compare(O, U, s, seeds, steps, v, int(only) if only else None, budget)
            except Exception as e:
                import traceback
                print('?? %s %s: %r %s' % (u, s, e, traceback.format_exc().splitlines()[-3:-1])); continue
            report(u, s, R, q, 1 if only else seeds, v)

if __name__ == '__main__':
    main()
