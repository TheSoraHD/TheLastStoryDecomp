#!/usr/bin/env python3
"""accgen.py <repo> <unit> <symbol> <out>: variants file for var.py with the "accumulate into the local" form
(mixto3-20261213): a local `v` that is read exactly once after its declaration, inside an arithmetic expression
`E op v` / `v op E` (op + - *), gets the operation as a compound assignment on its own line just before that
statement, and the expression reads `v` alone:
    float yaw = mRot.y;  ...  fmod(0.5f * x + yaw, k)   ->   yaw += 0.5f * x;  fmod(yaw, k)
(Em204BigMulue fn_802B0D90: the register of the fmadds). Also the declaration split of a local that is
initialized and then read: `T v = E;` -> `T v;` at the top of the body and `v = E;` in place (console_inputbuf
sync, the pointer of the loop declared before the count). Prints the number of variants. MIT licence.
"""
import re, sys

repo, unit, sym, out = sys.argv[1:5]
src = open('%s/src/%s.cpp' % (repo, unit), errors='ignore').read().split('\n')
meth = sym.split('__')[0]
cls = None
m = re.match(r'\w+?__(\d+)(\w+)', sym)
if m:
    n = int(m.group(1)); cls = m.group(2)[:n]
mq = re.match(r'\w+?__Q(\d)(.*)', sym)
if mq:
    k = int(mq.group(1)); s = mq.group(2); parts = []
    for _ in range(k):
        d = re.match(r'(\d+)', s); n = int(d.group(1)); parts.append(s[len(d.group(1)):len(d.group(1)) + n]); s = s[len(d.group(1)) + n:]
    cls = "::".join(parts)
if sym.startswith('__ct__') or sym.startswith('__dt__'):
    m2 = re.match(r'__[cd]t__(?:(\d+)(\w+)|Q(\d)(.*))', sym)
    if m2 and m2.group(1):
        cls = m2.group(2)[:int(m2.group(1))]
    elif m2:
        k = int(m2.group(3)); s2 = m2.group(4); parts = []
        for _ in range(k):
            d = re.match(r'(\d+)', s2); n = int(d.group(1)); parts.append(s2[len(d.group(1)):len(d.group(1)) + n]); s2 = s2[len(d.group(1)) + n:]
        cls = '::'.join(parts)
    meth = ('~' if sym.startswith('__dt__') else '') + cls.split('::')[-1]
start = None
hk = 0
def _hdr_end(i):
    # the signature may span several lines: index of the line that opens the body
    for k in range(i, min(i + 6, len(src))):
        if src[k].rstrip().endswith('{'):
            return k
        if src[k].rstrip().endswith(';'):
            return None
    return None
for i, l in enumerate(src):
    l = re.sub(r'__declspec\([^)]*\)\s*', '', l)
    if cls:
        short = cls.split('::')[-1]
        ok = re.match(r'^[\w:<>\*& ]*\b%s::%s\(' % (re.escape(short), re.escape(meth)), l) or re.match(r'^%s::%s\(' % (re.escape(short), re.escape(meth)), l)
    else:
        ok = re.match(r'^[\w:<>\*&" ]*\b%s\(' % re.escape(meth), l)
    if ok:
        k = _hdr_end(i)
        if k is not None:
            start = i; hk = k - i; break
if start is None:
    # namespace function (Event::ParseMOID_unk inside `namespace Event {`) or a definition without the class
    for i, l in enumerate(src):
        if re.match(r'^[\w:<>\*&" ]*\b%s\(' % re.escape(meth), l):
            k = _hdr_end(i)
            if k is not None:
                start = i; hk = k - i; break
if start is None:
    print(0); sys.exit()
end = start
for j in range(start + 1, len(src)):
    if src[j].startswith('}'):
        end = j; break
body = src[start:end + 1]
text = '\n'.join(body)
variants = []

decl_re = re.compile(r'^(\s+)((?:const\s+)?(?:float|int|unsigned int|double|short|unsigned short|s16|u16|u32|s32|f32|[\w:]+\s*\*))\s*(\w+)\s*=\s*(.+);\s*$')


def operand_span(line, pos, direction):
    """from pos (exclusive) walk over one operand: balanced parentheses, stop at , ; or an unbalanced ( )"""
    depth = 0
    i = pos
    if direction < 0:
        i = pos - 1
        while i >= 0:
            c = line[i]
            if c == ')':
                depth += 1
            elif c == '(':
                if depth == 0:
                    return i + 1
                depth -= 1
            elif c in ',;=' and depth == 0:
                return i + 1
            elif c in '+-' and depth == 0 and i > 0 and line[i - 1] not in 'eE([,':
                return i + 1
            i -= 1
        return 0
    else:
        while i < len(line):
            c = line[i]
            if c == '(':
                depth += 1
            elif c == ')':
                if depth == 0:
                    return i
                depth -= 1
            elif c in ',;' and depth == 0:
                return i
            elif c in '+-' and depth == 0 and i > pos and line[i - 1] not in 'eE([,':
                return i
            i += 1
        return len(line)


for di, dl in enumerate(body):
    md = decl_re.match(dl)
    if not md:
        continue
    ind, typ, var, init = md.groups()
    uses = []
    for li in range(di + 1, len(body)):
        for mm in re.finditer(r'(?<![\w.>])%s(?!\w)' % re.escape(var), body[li]):
            uses.append((li, mm.start(), mm.end()))
    # declaration split (once per local, only if read later)
    if uses:
        top = 1
        nb = list(body)
        nb[di] = '%s%s = %s;' % (ind, var, init)
        nb.insert(top, '    %s %s;' % (typ.strip(), var))
        variants.append(('\n'.join(body), '\n'.join(nb)))
    if len(uses) != 1:
        continue
    li, a, b = uses[0]
    line = body[li]
    if re.search(r'\b%s\s*(\+\+|--|[-+*/]?=[^=])' % re.escape(var), line):
        continue
    # operator after v
    after = line[b:].lstrip()
    before = line[:a].rstrip()
    cands = []
    if after[:1] in '+-*' and after[:2] not in ('++', '--', '+=', '-=', '*=', '->'):
        op = after[0]
        opstart = b + (len(line[b:]) - len(after)) + 1
        e = operand_span(line, opstart, 1)
        E = line[opstart:e].strip()
        if E and op in '+*-':
            cands.append((a, e, op, E, False))
    if before and before[-1] in '+*' and not before.endswith('++'):
        op = before[-1]
        opend = len(before) - 1
        if opend <= 0:
            continue
        s0 = operand_span(line, opend, -1)
        E = line[s0:opend].strip()
        if E:
            cands.append((s0, b, op, E, True))
    for s0, e, op, E, left in cands:
        if E.count('(') != E.count(')'):
            continue
        newline = line[:s0] + (' ' if left and line[s0 - 1:s0] not in ('(', ' ') else '') + var + line[e:]
        lind = re.match(r'^(\s*)', line).group(1)
        acc = '%s%s %s= %s;' % (lind, var, op, E)
        nb = list(body)
        nb[li] = newline
        nb.insert(li, acc)
        variants.append(('\n'.join(body), '\n'.join(nb)))

# named temporary (BookTask fn_8046B798): `lhs = T(args);` -> `T tmp(args); lhs = tmp;` (the temporary then lives
# to the end of the block: its destructor comes after the next statements)
tmp_re = re.compile(r'^(\s*)([\w.\->\[\]]+) = ((?:std::)?[A-Za-z_][\w:]*(?:<[^;]*>)?)\((.*)\);\s*$')
for li, l in enumerate(body):
    mt = tmp_re.match(l)
    if not mt:
        continue
    ind, lhs, typ, args = mt.groups()
    if typ in ('sizeof', 'fn', 'static_cast', 'reinterpret_cast') or typ[0].islower() and '::' not in typ:
        continue
    nb = list(body)
    nb[li] = '%s%s tmp_unk(%s);\n%s%s = tmp_unk;' % (ind, typ, args, ind, lhs)
    variants.append(('\n'.join(body), '\n'.join(nb)))

# member read into a local of its own before an arithmetic initializer (ControlCliffhang vf0C:
# `float step = m->m0C * dt / len;` -> `float speed2 = m->m0C; float step = speed2 * dt / len;`)
chain_re = re.compile(r'(?<![\w.>])((?:\w+(?:\[\w+\])?(?:->|\.))*m[0-9A-Z]\w*(?:\[\d+\])?)(?![\w(\[])')
for di, dl in enumerate(body):
    md = decl_re.match(dl)
    if not md:
        continue
    ind, typ, var, init = md.groups()
    if typ.strip() not in ('float',) or not re.search(r'[-+*/]', init) or '(int)' in init:
        continue
    for mc in chain_re.finditer(init):
        ch = mc.group(1)
        if init.strip() == ch:
            continue
        nb = list(body)
        nb[di] = '%s%s %s_m = %s;\n%s%s %s = %s;' % (ind, typ.strip(), var, ch, ind, typ, var,
                                                     init[:mc.start()] + var + '_m' + init[mc.end():])
        variants.append(('\n'.join(body), '\n'.join(nb)))

# product or sum on a copy (atn::Light fn_80079280: `float k = a * c;` -> `float k = a; k *= c;`, and the
# other operand first): changes the operand order of the fmuls/fadds
bin_re = re.compile(r'^(.+?)\s*([-+*/])\s*([^-+*/]+)$')
for di, dl in enumerate(body):
    md = decl_re.match(dl)
    if not md:
        continue
    ind, typ, var, init = md.groups()
    if typ.strip() not in ('float', 'int', 'unsigned int', 'double'):
        continue
    mb = bin_re.match(init.strip())
    if not mb or '(' in mb.group(3) and mb.group(3).count('(') != mb.group(3).count(')'):
        continue
    a, op, b = mb.group(1).strip(), mb.group(2), mb.group(3).strip()
    if a.count('(') != a.count(')'):
        continue
    nb = list(body)
    nb[di] = '%s%s %s = %s;\n%s%s %s= %s;' % (ind, typ.strip(), var, a, ind, var, op, b)
    variants.append(('\n'.join(body), '\n'.join(nb)))
    if op in '*+':
        nb = list(body)
        nb[di] = '%s%s %s = %s;\n%s%s %s= %s;' % (ind, typ.strip(), var, b, ind, var, op, a)
        variants.append(('\n'.join(body), '\n'.join(nb)))

# binary operation through an inline with parameters (BattleTask fn_800F8574: the clamp of m12CC in
# `AddRate_unk(rate, add)` gives the operand order and the destination register of the original fadds)
asg_re = re.compile(r'^(\s*)((?:(?:const\s+)?(?:float|int|unsigned int|double)\s+)?[\w.\->\[\]]+) = (.+);\s*$')
for di, dl in enumerate(body[1:], 1):
    ma = asg_re.match(dl)
    if not ma:
        continue
    ind, lhs, init = ma.groups()
    mb = bin_re.match(init.strip())
    if not mb:
        continue
    a, op, b = mb.group(1).strip(), mb.group(2), mb.group(3).strip()
    if a.count('(') != a.count(')') or b.count('(') != b.count(')') or ',' in a + b:
        continue
    typ = 'float' if re.search(r'\d\.\d*f|float', dl + a + b) else 'int'
    helper = 'static inline %s BinOp_unk(%s a, %s b) {\n    return a %s b;\n}\n\n' % (typ, typ, typ, op)
    nb = list(body)
    nb[0] = helper + body[0]
    nb[di] = '%s%s = BinOp_unk(%s, %s);' % (ind, lhs, a, b)
    variants.append(('\n'.join(body), '\n'.join(nb)))

# parameter copied to a local at the top (the copy is a newer virtual register than the parameter)
hdr = '\n'.join(body[:hk + 1])
mh = re.search(r'\(([^{]*)\)\s*(const)?\s*\{\s*$', hdr.replace('\n', ' '))
if mh and mh.group(1).strip() and mh.group(1).strip() != 'void':
    for prm in mh.group(1).split(','):
        prm = prm.strip()
        mp = re.match(r'^(.*?[\s\*&])(\w+)$', prm)
        if not mp or '&' in mp.group(1):
            continue
        ptype, pname = mp.group(1).strip(), mp.group(2)
        rest = '\n'.join(body[hk + 1:])
        if not re.search(r'(?<![\w.>])%s(?!\w)' % pname, rest):
            continue
        new_rest = re.sub(r'(?<![\w.>])%s(?!\w)' % pname, pname + '_l', rest)
        variants.append(('\n'.join(body), hdr + '\n    %s %s_l = %s;\n' % (ptype, pname, pname) + new_rest))

seen = set(); outv = []
for old, new in variants:
    if new in seen or new == old:
        continue
    seen.add(new); outv.append((old, new))
with open(out, 'w') as f:
    for old, new in outv:
        f.write(old + '\n===\n' + new + '\n%%%\n')
print(len(outv))
