#!/usr/bin/env python3
"""symex.py: small symbolic evaluator of MWCC PowerPC objects, shared by the audit scanners
(auditoria-20261212). MIT licence.

load(objpath) -> {func: Func}; Func.calls = list of Call (target, k, args{reg: (expr, fresh)},
cr6 'clr'/'set'/None, used_r3, used_f1); Func.rets = list of (r3expr, r3fresh, f1expr, f1fresh).

Expressions are register independent: parameters p3..p10 / fp1..fp8, constants #n, addresses &sym,
memory [base+off], stack values by slot content, call results ret(target#k). Values of .sdata2/.rodata
constants are read from the object, so the original and our object compare even when @N labels differ.
Control flow: forward only; a label takes the merge of the states of the branches seen so far that
jump to it and of the fall-through (back edges ignored); after an unconditional jump with no branch
seen to the next label, the state before the jump is carried (jump tables).

DEEP mode (set symex.DEEP = True before load(); used by argorder.py, other results are unchanged):
stack addresses keep their slot and are shown by content (&{x,y,z}), paired loads/stores are split in
two floats, stack vectors written by a callee are tagged out(callee.reg)+offset, a merge shows its
values (phi{a|b}) and Func.subs lists the operands of every fsubs/fdivs.
"""
import os, re, sys, struct, subprocess, pickle, hashlib
from elftools.elf.elffile import ELFFile

OBJDUMP = '/home/claude/binutils/powerpc-eabi-objdump'
CACHE = os.environ.get('SYMEX_CACHE', '/home/claude/scratch/symex-cache')
DEEP = False
WIDE = int(os.environ.get('SYMEX_WIDE', '1'))  # DEEP: times longer a merge or an expression can be before it is cut (use another SYMEX_CACHE)
# callees that only read their pointers, and register pairs (source, destination) of the ones that keep the components
PURE = {'PSVECMag': (), 'PSVECSquareMag': (), 'PSVECDotProduct': (), 'PSVECDistance': (), 'PSVECSquareDistance': (), 'PSVECNormalize': ('r3', 'r4'), 'PSVECScale': ('r3', 'r4')}
# the only pointer these write (the other registers may hold left over stack addresses)
OUTREG = {'PSMTXRotRad': 'r3', 'PSMTXTrans': 'r3', 'PSMTXScale': 'r3', 'PSMTXRotAxisRad': 'r3', 'PSMTXIdentity': 'r3', 'PSMTXMultVec': 'r5', 'PSMTXMultVecSR': 'r5', 'PSMTX44MultVec': 'r5', 'PSMTXConcat': 'r5', 'PSVECCrossProduct': 'r5', 'PSVECAdd': 'r5', 'PSVECSubtract': 'r5', 'PSMTXCopy': 'r4', 'PSMTXInverse': 'r4', 'PSMTXTranspose': 'r4',
          'atan2': '', 'sin': '', 'cos': '', 'sqrt': '', 'fmod': '', 'pow': '', 'asin': '', 'acos': '', 'tan': '', 'rand': ''}
STKA = re.compile(r'&stk@(-?\d+)')
ARGR = ['r%d' % i for i in range(3, 11)]
ARGF = ['f%d' % i for i in range(1, 9)]
VOLR = ['r0'] + ['r%d' % i for i in range(3, 13)]
VOLF = ['f%d' % i for i in range(0, 14)]
NOCLOB = re.compile(r'^(_savegpr|_restgpr|_savefpr|_restfpr|__save|__rest)')

class Call:
    __slots__ = ('off', 'target', 'k', 'args', 'cr6', 'used_r3', 'used_f1', 'idx', 'far')
class Func:
    __slots__ = ('name', 'calls', 'rets', 'n', 'insns', 'params', 'stores', 'cmps', 'loads', 'subs', 'stk')

TEXT = os.environ.get('SYMEX_TEXT', '') == '1'  # state of the previous instruction in the text instead of the merge of the branches (loops too)

def _syms(path):
    """name -> (section name, value, size, bytes of section); duplicated names also as name@@index"""
    out = {}
    with open(path, 'rb') as f:
        e = ELFFile(f)
        secs = [s for s in e.iter_sections()]
        data = {}
        st = e.get_section_by_name('.symtab')
        if st is None:
            return out
        for i, s in enumerate(st.iter_symbols()):
            idx = s['st_shndx']
            if not isinstance(idx, int) or idx == 0 or idx >= len(secs):
                continue
            sec = secs[idx]
            if sec.name not in data:
                data[sec.name] = sec.data() if sec['sh_type'] != 'SHT_NOBITS' else b''
            v = (sec.name, s['st_value'], s['st_size'], data[sec.name])
            out['%s@@%d' % (s.name, i)] = v
            out.setdefault(s.name, v)
    return out

def _relocs(path):
    """offset in .text -> (type, key, addend), key = name@@index (unique)"""
    from elftools.elf.relocation import RelocationSection
    out = {}
    with open(path, 'rb') as f:
        e = ELFFile(f)
        st = e.get_section_by_name('.symtab')
        for sec in e.iter_sections():
            if not isinstance(sec, RelocationSection):
                continue
            tgt = e.get_section(sec['sh_info'])
            if tgt.name != '.text':
                continue
            for r in sec.iter_relocations():
                sym = st.get_symbol(r['r_info_sym'])
                out[r['r_offset']] = (r['r_info_type'], '%s@@%d' % (sym.name, r['r_info_sym']), r['r_addend'] if r.is_RELA() else 0)
    return out

RTYPE = {6: 'R_PPC_ADDR16_HA', 4: 'R_PPC_ADDR16_LO', 109: 'R_PPC_EMB_SDA21', 10: 'R_PPC_REL24', 5: 'R_PPC_ADDR16_HI', 1: 'R_PPC_ADDR32', 11: 'R_PPC_REL14'}

def _plain(key):
    return key.split('@@')[0]

def _const(syms, sym, add, width):
    """value of a load of `width` bytes from sym+add, or None"""
    if sym not in syms:
        return None
    sec, val, size, data = syms[sym]
    if not sec.startswith(('.sdata2', '.rodata')) or not data:
        return None
    o = val + add
    b = data[o:o + width]
    if len(b) < width:
        return None
    if width == 4:
        return b
    return b

_SYMVA = None
_DOLS = None

def _va(sym):
    global _SYMVA
    if _SYMVA is None:
        _SYMVA = {}
        for l in open('config/SLSP01/symbols.txt'):
            m = re.match(r'^(\S+) = (\.\w+):0x([0-9A-Fa-f]+);', l)
            if m:
                if m.group(1) in _SYMVA:
                    _SYMVA[m.group(1)] = None
                else:
                    _SYMVA[m.group(1)] = (int(m.group(3), 16), m.group(2))
    m = re.match(r'^lbl_([0-9A-F]{8})$', sym)
    if m:
        return int(m.group(1), 16)
    v = _SYMVA.get(sym)
    return v[0] if v else None

def _dolload():
    global _DOLS
    if _DOLS is None:
        d = open('orig/SLSP01/sys/main.dol', 'rb').read()
        _DOLS = []
        for i in range(18):
            off = struct.unpack('>I', d[i * 4:i * 4 + 4])[0]
            addr = struct.unpack('>I', d[0x48 + i * 4:0x4C + i * 4])[0]
            size = struct.unpack('>I', d[0x90 + i * 4:0x94 + i * 4])[0]
            if size:
                _DOLS.append((addr, size, d[off:off + size]))
        bss = struct.unpack('>I', d[0xD8:0xDC])[0]; bsz = struct.unpack('>I', d[0xDC:0xE0])[0]
        _DOLS.append((bss, bsz, None))
    return _DOLS

def _dolsec(va):
    for a, s, b in _dolload():
        if a <= va < a + s and b is not None:
            return 'data'
    return '.bss'

def _dol(va, n):
    for a, s, b in _dolload():
        if a <= va < a + s and b is not None:
            return b[va - a:va - a + n]
    return None

ANON = re.compile(r'^(@|lbl_|\$|\.\.\.|\.)')

def _addr(syms, sym, add):
    """normalized address of sym+add: strings by content, .bss as &bss, anonymous data by content"""
    if sym in syms:
        sec, val, size, data = syms[sym]
        if sec.startswith(('.bss', '.sbss')):
            return '&bss'
        if data and sec.startswith(('.rodata', '.sdata2', '.data', '.sdata')):
            o = val + add
            s = data[o:o + 64]
            z = s.find(b'\0')
            if z > 0 and all(32 <= c < 127 or c in (9, 10) for c in s[:z]):
                return '&"%s"' % s[:z].decode('latin1')
            w = data[o:o + 128]
            ws = []
            for i in range(0, len(w) - 1, 2):
                c = w[i] << 8 | w[i + 1]
                if c == 0:
                    break
                ws.append(c)
            if len(ws) > 0 and all(32 <= c < 127 for c in ws):
                return '&L"%s"' % ''.join(map(chr, ws))
            if ANON.match(_plain(sym)) or _plain(sym) == '':
                return '&%s:%s' % (sec[:7], data[o:o + 4].hex())
    elif sym not in syms:
        va = _va(_plain(sym))
        if va is not None:
            b = _dol(va + add, 128)
            if b:
                z = b.find(b'\0')
                if z > 0 and z < 64 and all(32 <= c < 127 or c in (9, 10) for c in b[:z]):
                    return '&"%s"' % b[:z].decode('latin1')
                ws = []
                for i in range(0, len(b) - 1, 2):
                    c = b[i] << 8 | b[i + 1]
                    if c == 0:
                        break
                    ws.append(c)
                if len(ws) > 0 and all(32 <= c < 127 for c in ws):
                    return '&L"%s"' % ''.join(map(chr, ws))
                if va >= 0x80000000 and _dolsec(va) in ('.bss', '.sbss'):
                    return '&bss'
    if add:
        return '&%s+%d' % (_plain(sym), add)
    return '&' + _plain(sym)

PTOK = re.compile(r'\b(f?p\d+)\b')
RELOC = re.compile(r'^\s+([0-9a-f]+): (R_PPC_\w+)\s+(\S+)')
INSN = re.compile(r'^\s+([0-9a-f]+):\t(\S+)\s*(.*)$')
FUNC = re.compile(r'^([0-9a-f]{8}) <(.+)>:$')

JT = {}

def _jt(path):
    """function -> set of offsets referenced by data relocations (jump tables)"""
    out = {}
    txt = subprocess.run([OBJDUMP, '-r', '-j', '.data', '-j', '.rodata', path], capture_output=True, text=True).stdout
    for l in txt.split('\n'):
        m = re.match(r'^[0-9a-f]+ R_PPC_ADDR32\s+(\S+?)\+0x([0-9a-f]+)$', l)
        if m:
            out.setdefault(m.group(1), set()).add(int(m.group(2), 16))
    return out

def disasm(path):
    JT.clear(); JT.update(_jt(path))
    txt = subprocess.run([OBJDUMP, '-d', '--no-show-raw-insn', '-M', 'broadway', path], capture_output=True, text=True).stdout
    RL = _relocs(path)
    funcs = {}
    cur = None
    last = None
    for l in txt.split('\n'):
        m = FUNC.match(l)
        if m:
            cur = []
            funcs[m.group(2)] = (int(m.group(1), 16), cur)
            last = None
            continue
        if cur is None:
            continue
        m = RELOC.match(l)
        if m and last is not None:
            sym = m.group(3)
            add = 0
            mm = re.match(r'^(.*?)\+0x([0-9a-f]+)$', sym)
            if mm:
                sym, add = mm.group(1), int(mm.group(2), 16)
            last[3] = (m.group(2), sym, add)
            continue
        m = INSN.match(l)
        if m:
            ops = m.group(3).split('<')[0].strip()
            off = int(m.group(1), 16)
            r = RL.get(off) or RL.get(off + 2)
            rel = (RTYPE.get(r[0], 'R%d' % r[0]), r[1], r[2]) if r else None
            last = [off, m.group(2), ops, rel]
            cur.append(last)
    return funcs

def _num(s):
    s = s.strip()
    try:
        return int(s, 0)
    except ValueError:
        return None

MEM = re.compile(r'^(-?\w+)\((r?\d+)\)$')
SHORT = 160

def _cut(e):
    n = 600 * WIDE if DEEP else SHORT
    return e if len(e) <= n else e[:n - 12] + '~' + hashlib.md5(e.encode()).hexdigest()[:8]

AMAP = {}
FOLD = re.compile(r'\(\((.*)\+(-?\d+)\)\+(-?\d+)\)')

def _fold(e):
    """((E+a)+b) -> (E+(a+b)), repeatedly"""
    while True:
        m = FOLD.fullmatch(e)
        if not m:
            return e
        t = int(m.group(2)) + int(m.group(3))
        e = '(%s+%d)' % (m.group(1), t) if t else m.group(1)

def _addr2(syms, sym, add):
    a = _addr(syms, sym, add)
    AMAP[a] = (sym, add)
    return a

def evaluate(name, base, insns, syms):
    F = Func(); F.name = name; F.calls = []; F.rets = []; F.n = len(insns); F.insns = insns; F.params = set(); F.stores = []; F.cmps = []; F.loads = []; F.subs = []; F.stk = []
    targets = set()
    for off, mn, ops, rel in insns:
        if mn.startswith('b') and mn.rstrip('+-') not in ('bl', 'blr', 'blrl', 'bctr', 'bctrl') and not (mn == 'b' and rel):  # blt and ble included
            t = ops.split(',')[-1].strip()
            v = _num('0x' + t) if re.match(r'^[0-9a-f]+$', t) else None
            if v is not None:
                targets.add(v)
    st = {}
    for i, r in enumerate(ARGR):
        st[r] = ('p%d' % (i + 3), False)
    for i, r in enumerate(ARGF):
        st[r] = ('fp%d' % (i + 1), False)
    st['r1'] = ('sp', False); st['r2'] = ('sda2', False); st['r13'] = ('sda', False)
    stack = {}
    state = [st, stack]
    pending = {}
    carry = None
    jt = None
    jtoff = set(base + x for x in JT.get(name, ()))
    targets |= jtoff
    ncall = {}
    cr6 = None
    def raw(r):
        return state[0].get(r, ('?' + r if r.startswith('r') and int(r[1:]) >= 14 or r.startswith('f') and int(r[1:]) >= 14 else '?', False))
    def get(r):
        v = raw(r)
        if 'p' in v[0]:
            for t in PTOK.findall(v[0]):
                F.params.add(t)
        return v
    def setr(r, e):
        state[0][r] = (_cut(_fold(e)), True)
    pairs = {}
    def slot(o):
        return state[1].get(o, 'stk?')
    def show(e):
        # a stack address by the content of its first three words
        return STKA.sub(lambda m: '&{%s}' % ','.join(slot(int(m.group(1)) + d) for d in (0, 4, 8)), e) if DEEP and '&stk@' in e else e
    def phi(ex):
        if not DEEP or any('&stk@' in x for x in ex):
            return 'phi'
        t = 'phi{%s}' % '|'.join(sorted(ex))
        return t if len(t) <= 200 * WIDE and t.count('phi') < 4 * WIDE else 'phi'
    def outs(c):
        # after a call: the stack vectors whose address it took
        if c.target in PURE:
            p = PURE[c.target]
            a, b = (STKA.fullmatch(raw(r)[0]) for r in p) if p else (None, None)
            if b:
                for d in (0, 4, 8):
                    if a:
                        v = slot(int(a.group(1)) + d)
                    else:
                        mb = re.match(r'^\((.*)\+(-?\d+)\)$', raw(p[0])[0])
                        v = 'lfs[%s+%d]' % ((mb.group(1), int(mb.group(2)) + d) if mb else (raw(p[0])[0], d))
                    state[1][int(b.group(1)) + d] = v
            return
        only = OUTREG.get(c.target)
        for r in ARGR:
            if only is not None and r != only:
                continue
            v = raw(r)
            m = STKA.fullmatch(v[0]) if v[1] else None
            if m:
                for d in (0, 4, 8):
                    state[1][int(m.group(1)) + d] = 'out(%s.%s)+%d' % (c.target, r, d)
    def stkmem(m0, o):
        # DEEP: loads and stores through r1 or a stack address; True if handled
        if len(o) < 2 or m0.endswith(('x', 'mw')) or not m0.startswith(('st', 'l', 'psq')):
            return False
        mm = MEM.match(o[1])
        if not mm or _num(mm.group(1)) is None:
            return False
        be = raw(mm.group(2))[0]
        a = 0 if mm.group(2) == 'r1' else None
        if a is None:
            m = STKA.fullmatch(be)
            if m:
                a = int(m.group(1))
        dv = _num(mm.group(1))
        ps = m0.startswith('psq')
        one = ps and len(o) > 2 and o[2] == '1'
        if m0 == 'stwu' and mm.group(2) == 'r1':
            return False
        if a is None:
            if ps and m0.startswith('psq_l') and not m0.endswith('u'):
                be = get(mm.group(2))[0]
                mb = re.match(r'^\((.*)\+(-?\d+)\)$', be)
                if mb:
                    be, dv = mb.group(1), dv + int(mb.group(2))
                x = 'lfs[%s+%d]' % (be, dv)
                if one:
                    setr(o[0], x)
                else:
                    y = 'lfs[%s+%d]' % (be, dv + 4)
                    setr(o[0], 'ps(%s,%s)' % (x, y)); pairs[raw(o[0])[0]] = (x, y)
                return True
            return False
        a += dv
        if m0.startswith(('st', 'psq_st')):
            v = get(o[0])[0]
            if ps and not one:
                x, y = pairs.get(v, (v + '.0', v + '.1'))
                state[1][a] = x; state[1][a + 4] = y
                F.stk += [(off, a, x), (off, a + 4, y)]
            else:
                state[1][a] = v
                F.stk.append((off, a, v))
                if m0.startswith('stfd'):
                    state[1][a + 4] = 'lo(%s)' % v
        elif ps and not one:
            x, y = slot(a), slot(a + 4)
            setr(o[0], 'ps(%s,%s)' % (x, y)); pairs[raw(o[0])[0]] = (x, y)
        else:
            setr(o[0], slot(a))
        if m0.rstrip('x').endswith('u') and mm.group(2) != 'r1':
            setr(mm.group(2), '&stk@%d' % a)
        return True
    def merge(states):
        if len(states) == 1:
            return [dict(states[0][0]), dict(states[0][1])]
        regs = set()
        for s in states:
            regs |= set(s[0])
        nst = {}
        for r in regs:
            vals = [s[0].get(r, ('?', False)) for s in states]
            ex = set(v[0] for v in vals)
            nst[r] = (vals[0][0] if len(ex) == 1 else phi(ex), any(v[1] for v in vals))
        nsk = {}
        keys = set(states[0][1])
        for s in states[1:]:
            keys &= set(s[1])
        for k in keys:
            ex = set(s[1][k] for s in states)
            nsk[k] = states[0][1][k] if len(ex) == 1 else phi(ex)
        return [nst, nsk]
    for idx, (off, mn, ops, rel) in enumerate(insns):
        if off in targets or (state is None):
            srcs = pending.pop(off, [])
            if state is not None:
                srcs = srcs + [state]
            if off in jtoff and jt is not None:
                srcs = srcs + [jt]
            if TEXT:
                srcs = []
                if state is not None:
                    carry = state
            if srcs:
                state = merge(srcs)
            elif carry is not None:
                state = [dict(carry[0]), dict(carry[1])]
            else:
                state = [dict(st), {}]
        o = [x.strip() for x in ops.split(',')] if ops else []
        m0 = mn.rstrip('+-.')
        relsym = None
        if rel:
            relsym = rel
        # ---- calls
        if m0 in ('bl', 'bctrl', 'blrl'):
            if m0 == 'bl':
                tgt = _plain(rel[1]) if rel else 'local:' + (o[0] if o else '?')
            else:
                tgt = 'ptr:' + _cut(get('ctr')[0] if m0 == 'bctrl' else get('lr')[0])
            if NOCLOB.match(tgt):
                continue
            k = ncall.get(tgt, 0); ncall[tgt] = k + 1
            c = Call(); c.off = off; c.target = tgt; c.k = k; c.idx = idx
            c.args = {r: (show(raw(r)[0]), raw(r)[1]) for r in ARGR + ARGF}
            c.cr6 = cr6
            if TEXT:  # words 3 to 15 behind every stack address in the arguments
                c.far = {}
                for r in ARGR:
                    q = STKA.fullmatch(raw(r)[0])
                    if q and raw(r)[1]:
                        c.far[r] = [state[1].get(int(q.group(1)) + d) for d in range(0, 64, 4)]
            c.used_r3 = c.used_f1 = None
            F.calls.append(c)
            if DEEP:
                outs(c)
            for r in VOLR:
                state[0][r] = ('clob', False)
            for r in VOLF:
                state[0][r] = ('clob', False)
            state[0]['r3'] = ('ret(%s#%d)' % (tgt, k), False) if not tgt.startswith('__ct__') else (c.args['r3'][0], False)
            state[0]['r4'] = ('ret2(%s#%d)' % (tgt, k), False)
            state[0]['f1'] = ('fret(%s#%d)' % (tgt, k), False)
            # fresh flags reset
            for r in list(state[0]):
                v = state[0][r]
                if v[1]:
                    state[0][r] = (v[0], False)
            cr6 = None
            continue
        if mn.startswith('crclr') and 'cr1' in ops:
            cr6 = 'clr'; continue
        if mn.startswith('creqv') and 'cr1' in ops or mn.startswith('crset') and 'cr1' in ops:
            cr6 = 'set'; continue
        # ---- branches
        if m0 == 'blr':
            F.rets.append((raw('r3')[0], raw('r3')[1], raw('f1')[0], raw('f1')[1], idx))
            carry = state; state = None; continue
        if m0 == 'bctr':
            jt = [dict(state[0]), dict(state[1])]
            carry = state; state = None; continue
        if m0 == 'b':
            if rel and rel[0] == 'R_PPC_REL24':
                # tail call
                tgt = _plain(rel[1])
                k = ncall.get(tgt, 0); ncall[tgt] = k + 1
                c = Call(); c.off = off; c.target = tgt; c.k = k; c.idx = idx
                c.args = {r: (show(raw(r)[0]), raw(r)[1]) for r in ARGR + ARGF}; c.cr6 = cr6; c.used_r3 = 'tail'; c.used_f1 = 'tail'
                F.calls.append(c)
                carry = state; state = None; continue
            t = _num('0x' + o[-1]) if o else None
            if t is not None:
                pending.setdefault(t, []).append([dict(state[0]), dict(state[1])])
            carry = state; state = None; continue
        if mn.startswith('b') and m0 not in ('bl',):
            # conditional branch (beq, bne, bdnz, blt, bge-, beqlr...)
            if m0.endswith('lr'):
                F.rets.append((raw('r3')[0], raw('r3')[1], raw('f1')[0], raw('f1')[1], idx))
                continue
            t = o[-1] if o else ''
            t = _num('0x' + t) if re.match(r'^[0-9a-f]+$', t) else None
            if t is not None:
                pending.setdefault(t, []).append([dict(state[0]), dict(state[1])])
            continue
        if m0.startswith(('cmp', 'fcmp')):
            vals = []
            for x in o:
                if re.match(r'^[rf]\d+$', x):
                    vals.append(get(x)[0])
                elif re.match(r'^-?(0x)?[0-9a-f]+$', x) and not x.startswith('cr'):
                    vals.append('#%d' % (_num(x) or 0))
            F.cmps.append((m0, tuple(vals), off))
            continue
        if m0.startswith(('cmp', 'fcmp', 'mtcrf', 'cr', 'mcrf', 'sync', 'isync', 'nop', 'tw', 'dcb', 'icb', 'mtfsf', 'mtfsb', 'sc', 'rfi', 'eieio')):
            continue
        if m0 == 'mtctr':
            state[0]['ctr'] = get(o[0]); continue
        if m0 == 'mtlr':
            state[0]['lr'] = get(o[0]); continue
        if m0 in ('mflr',):
            setr(o[0], 'lr'); continue
        if m0 in ('mfctr',):
            setr(o[0], get('ctr')[0]); continue
        if m0.startswith('mt') or m0.startswith('mf'):
            if m0.startswith('mf') and o:
                setr(o[0], m0)
            continue
        if DEEP and stkmem(m0, o):
            continue
        if m0 in ('fsubs', 'fsub', 'fdivs', 'fdiv') and len(o) == 3:
            F.subs.append((m0, get(o[1])[0], get(o[2])[0], off))
        # ---- stores
        if m0.startswith('st') and not m0.startswith('stmw') or m0.startswith('psq_st'):
            mm = MEM.match(o[1]) if len(o) > 1 else None
            for x in o:
                if re.match(r'^[rf]\d+$', x):
                    get(x)
            if TEXT and m0.endswith('x') and len(o) == 3:
                F.stores.append((m0[:-1], 'add(%s)' % ','.join(sorted((get(o[1])[0], get(o[2])[0]))), get(o[0])[0], off))
            if mm and mm.group(2).startswith('r'):
                get(mm.group(2))
            if mm and mm.group(2) != 'r1' and m0.startswith('psq'):
                # paired store: two floats (recorded as two words; value of the pair register)
                be = get(mm.group(2))[0]
                dd = _num(mm.group(1)) or 0
                mb = re.match(r'^\((.*)\+(-?\d+)\)$', be)
                while mb:
                    be, dd = mb.group(1), dd + int(mb.group(2))
                    mb = re.match(r'^\((.*)\+(-?\d+)\)$', be)
                F.stores.append(('psq_st', '%s+%d' % (be, dd), get(o[0])[0], off))
                F.stores.append(('psq_st', '%s+%d' % (be, dd + 4), get(o[0])[0] + '.1', off))
            if mm and mm.group(2) != 'r1' and m0 != 'stwu' and not m0.startswith('psq'):
                be = get(mm.group(2))[0] if mm.group(2).startswith('r') else '#0'
                dd = _num(mm.group(1)) or 0
                if rel and rel[0] in ('R_PPC_EMB_SDA21', 'R_PPC_ADDR16_LO'):
                    be, dd = _addr(syms, rel[1], rel[2]), 0
                mb = re.match(r'^\((.*)\+(-?\d+)\)$', be)
                while mb:
                    be, dd = mb.group(1), dd + int(mb.group(2))
                    mb = re.match(r'^\((.*)\+(-?\d+)\)$', be)
                F.stores.append((m0, '%s+%d' % (be, dd), get(o[0])[0], off))
            if mm and mm.group(2) == 'r1' and m0 != 'stwu':
                so = _num(mm.group(1))
                v = get(o[0])[0]
                state[1][so] = v
                if m0.startswith('stfd'):
                    state[1][so + 4] = 'lo(%s)' % v
            if m0.endswith('u') or m0.endswith('ux'):
                if mm and mm.group(2) != 'r1':
                    setr(mm.group(2), '(%s+%s)' % (get(mm.group(2))[0], mm.group(1)))
            continue
        if m0 == 'stmw':
            continue
        if m0 == 'lmw':
            r0 = int(o[0][1:])
            for r in range(r0, 32):
                setr('r%d' % r, 'lmw')
            continue
        # ---- loads
        if m0.startswith(('lwz', 'lhz', 'lha', 'lbz', 'lfs', 'lfd', 'lwbrx', 'lhbrx', 'psq_l', 'lq')) and len(o) >= 2:
            w = {'lw': 4, 'lh': 2, 'lb': 1, 'lf': 4 if m0.startswith('lfs') else 8, 'ps': 8, 'lq': 8}[m0[:2]]
            pre = m0.rstrip('ux')
            if m0.endswith('x') and len(o) >= 3:
                setr(o[0], '%s[%s+%s]' % (pre, get(o[1])[0], get(o[2])[0]))
                continue
            mm = MEM.match(o[1])
            if not mm:
                setr(o[0], '%s?' % pre); continue
            disp, b = mm.group(1), mm.group(2)
            if rel and rel[0] in ('R_PPC_EMB_SDA21', 'R_PPC_ADDR16_LO', 'R_PPC_EMB_SDA2REL'):
                sym, add = rel[1], rel[2]
                v = _const(syms, sym, add, w if w < 8 else 8)
                if v is not None and m0.startswith('lf'):
                    if m0.startswith('lfs'):
                        val = struct.unpack('>f', v[:4])[0]
                    else:
                        val = struct.unpack('>d', v[:8])[0]
                    setr(o[0], '#f%r' % val)
                elif v is not None and len(v) >= w:
                    val = int.from_bytes(v[:w], 'big')
                    setr(o[0], '#%s:%d' % (pre, val))
                else:
                    a = _addr(syms, sym, add)
                    setr(o[0], '%s[%s]' % (pre, a))
                continue
            dv = _num(disp)
            if b == 'r1':
                v = state[1].get(dv)
                setr(o[0], v if v is not None else 'stk?%s' % pre)
                continue
            if b in ('0', 'r0') and dv is not None:
                setr(o[0], '%s[#%d]' % (pre, dv)); continue
            be = get(b)[0]; dd = dv if dv is not None else 0
            mb = re.match(r'^\((.*)\+(-?\d+)\)$', be)
            if mb:
                be, dd = mb.group(1), dd + int(mb.group(2))
            mb2 = re.match(r'^\((.*)\+(-?\d+)\)$', be)
            while mb2:
                be, dd = mb2.group(1), dd + int(mb2.group(2))
                mb2 = re.match(r'^\((.*)\+(-?\d+)\)$', be)
            F.loads.append((pre, '%s+%d' % (be, dd), off))
            setr(o[0], '%s[%s+%d]' % (pre, be, dd))
            if m0.endswith('u'):
                setr(b, '(%s+%d)' % (get(b)[0], dv or 0))
            continue
        # ---- constants and addresses
        if m0 == 'li':
            if rel:
                setr(o[0], _addr2(syms, rel[1], rel[2]))
            else:
                setr(o[0], '#%d' % (_num(o[1]) or 0))
            continue
        if m0 == 'lis':
            if rel:
                setr(o[0], 'hi(%s)' % _addr(syms, rel[1], rel[2]))
            else:
                v = _num(o[1]) or 0
                setr(o[0], '#%d' % ((v << 16) & 0xffffffff))
            continue
        if m0 in ('addi', 'subi', 'addic', 'ori', 'addis') and len(o) == 3:
            src = get(o[1])[0]
            if rel and rel[0] in ('R_PPC_ADDR16_LO', 'R_PPC_EMB_SDA21'):
                setr(o[0], _addr2(syms, rel[1], rel[2])); continue
            iv = _num(o[2])
            if iv is not None and src in AMAP and m0 in ('addi', 'subi'):
                sy, ad = AMAP[src]
                setr(o[0], _addr2(syms, sy, ad + (iv if m0 == 'addi' else -iv))); continue
            if o[1] == 'r1':
                setr(o[0], '&stk@%d' % iv if DEEP and iv is not None and m0 == 'addi' else '&stk'); continue
            if DEEP and iv is not None and m0 in ('addi', 'subi') and STKA.fullmatch(src):
                setr(o[0], '&stk@%d' % (int(src[5:]) + (iv if m0 == 'addi' else -iv))); continue
            if iv is not None:
                if m0 == 'subi':
                    iv = -iv
                if m0 == 'addis':
                    iv = iv << 16
                mc = re.match(r'^#(-?\d+)$', src)
                if mc and m0 != 'ori':
                    setr(o[0], '#%d' % (int(mc.group(1)) + iv)); continue
                if mc and m0 == 'ori':
                    setr(o[0], '#%d' % (int(mc.group(1)) | iv)); continue
                if iv == 0:
                    setr(o[0], src); continue
                mb = re.match(r'^\((.*)\+(-?\d+)\)$', src)
                if mb and m0 != 'ori':
                    s2 = int(mb.group(2)) + iv
                    setr(o[0], '(%s+%d)' % (mb.group(1), s2) if s2 else mb.group(1)); continue
                setr(o[0], '(%s%s%d)' % (src, '|' if m0 == 'ori' else '+', iv)); continue
        if m0 in ('mr', 'fmr', 'mr.'):
            state[0][o[0]] = (get(o[1])[0], True); continue
        if m0 in ('slwi',) and len(o) == 3:
            src = get(o[1])[0]; k = _num(o[2]) or 0
            mb = re.match(r'^\((.*)\+(-?\d+)\)$', src)
            if mb:
                setr(o[0], '(slwi(%s,%d)+%d)' % (mb.group(1), k, int(mb.group(2)) << k)); continue
            setr(o[0], 'slwi(%s,%d)' % (src, k)); continue
        if m0 in ('extsh', 'extsb', 'clrlwi', 'frsp', 'fctiwz', 'fneg', 'fabs', 'neg', 'not', 'cntlzw', 'srwi', 'slwi', 'rlwinm', 'srawi', 'extlwi', 'clrrwi', 'rotlwi', 'clrlslwi', 'insrwi', 'rlwimi', 'srw', 'slw', 'sraw') and o:
            srcs = ','.join(get(x)[0] if re.match(r'^[rf]\d+$', x) else x for x in o[1:])
            setr(o[0], '%s(%s)' % (m0, srcs)); continue
        # generic: first operand is the destination
        if m0 in ('add', 'fadds', 'fadd', 'fmuls', 'fmul', 'mullw', 'and', 'or', 'xor') and len(o) == 3:
            x, y = get(o[1])[0], get(o[2])[0]
            if m0 in ('add', 'or', 'xor') and y == '#0':
                setr(o[0], x); continue
            if m0 in ('add', 'or', 'xor') and x == '#0':
                setr(o[0], y); continue
            if m0 == 'add':
                c = 0
                mx = re.match(r'^\((.*)\+(-?\d+)\)$', x)
                if mx:
                    x, c = mx.group(1), c + int(mx.group(2))
                my = re.match(r'^\((.*)\+(-?\d+)\)$', y)
                if my:
                    y, c = my.group(1), c + int(my.group(2))
                x, y = sorted((x, y))
                setr(o[0], '(add(%s,%s)+%d)' % (x, y, c) if c else 'add(%s,%s)' % (x, y)); continue
            x, y = sorted((x, y))
            setr(o[0], '%s(%s,%s)' % (m0, x, y)); continue
        if o and re.match(r'^[rf]\d+$', o[0]):
            srcs = ','.join(get(x)[0] if re.match(r'^[rf]\d+$', x) else x for x in o[1:])
            setr(o[0], '%s(%s)' % (m0, srcs))
            continue
    # usage of r3 / f1 after each call
    for c in F.calls:
        if c.used_r3 == 'tail':
            continue
        c.used_r3 = _used(insns, c.idx + 1, 'r3')
        c.used_f1 = _used(insns, c.idx + 1, 'f1')
    return F

READ_FIRST = re.compile(r'^(st|psq_st|cmp|fcmp|mtctr|mtlr|tw)')

def _used(insns, i, reg, steps=60):
    """'use' if reg is read before written, 'dead' if overwritten or a call clobbers it first, 'ret' if a blr comes first"""
    seen = 0
    pos = {off: j for j, (off, mn, ops, rel) in enumerate(insns)}
    while i < len(insns) and seen < steps:
        off, mn, ops, rel = insns[i]
        seen += 1
        m0 = mn.rstrip('+-.')
        o = [x.strip() for x in ops.split(',')] if ops else []
        if m0 in ('bl', 'bctrl'):
            if rel and NOCLOB.match(_plain(rel[1])):
                i += 1; continue
            return 'call'  # value passed implicitly (as an argument) or clobbered
        if m0 == 'blr' or m0.endswith('lr') and m0.startswith('b'):
            return 'ret'
        if m0 == 'b':
            if rel:
                return 'call'
            t = _num('0x' + o[-1]) if o else None
            if t in pos:
                i = pos[t]; continue
            return '?'
        if m0 == 'bctr':
            return '?'
        regs = re.findall(r'\b([rf]\d+)\b', ops)
        if mn.startswith('b'):
            i += 1; continue
        if not regs:
            i += 1; continue
        if READ_FIRST.match(m0):
            if reg in regs:
                return 'use'
            i += 1; continue
        dst = regs[0]
        if reg in regs[1:]:
            return 'use'
        # update loads read the base
        if dst == reg:
            return 'dead'
        i += 1
    return '?'

def load(path):
    os.makedirs(CACHE, exist_ok=True)
    st = os.stat(path)
    key = hashlib.md5(('%s|%d|%d' % (os.path.abspath(path), st.st_mtime_ns, st.st_size)).encode()).hexdigest()
    cp = os.path.join(CACHE, key + ('.deep' if DEEP else '') + ('.text' if TEXT else '') + '.pkl')
    if os.path.exists(cp):
        try:
            return pickle.load(open(cp, 'rb'))
        except Exception:
            pass
    syms = _syms(path)
    out = {}
    for name, (base, insns) in disasm(path).items():
        try:
            out[name] = evaluate(name, base, insns, syms)
        except Exception as ex:
            sys.stderr.write('symex: %s %s: %s\n' % (path, name, ex))
    pickle.dump(out, open(cp, 'wb'))
    return out

def units():
    """(unit, ours.o, orig.o, {func: pct}) for the units with both objects"""
    import json
    rep = json.load(open('build/SLSP01/report.json'))['units']
    for u in rep:
        n = u['name'][5:]
        a = 'build/SLSP01/src/%s.o' % n
        b = 'build/SLSP01/obj/%s.o' % n
        if os.path.exists(a) and os.path.exists(b):
            yield n, a, b, {f['name']: f.get('fuzzy_match_percent', 0) for f in u.get('functions', [])}

if __name__ == '__main__':
    fs = load(sys.argv[1])
    f = fs[sys.argv[2]]
    for c in f.calls:
        a = ' '.join('%s=%s%s' % (r, v[0], '*' if v[1] else '') for r, v in c.args.items() if v[1] or not v[0].startswith(('p', 'fp', 'clob', 'ret', 'fret', '?')))
        print('%x %s#%d cr6=%s r3:%s f1:%s | %s' % (c.off, c.target, c.k, c.cr6, c.used_r3, c.used_f1, a))
    for r in f.rets:
        print('ret r3=%s%s f1=%s%s' % (r[0], '*' if r[1] else '', r[2], '*' if r[3] else ''))
