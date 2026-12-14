#!/usr/bin/env python3
# opsweep2.py <repo> <unit> <symbol> [maxvar]: opsweep.py (mixto3b) widened in mixto4-20261213:
#  - any declared type (int, Vector3...) with template inlines by value (QAdd2t_unk...) besides the float ones;
#  - the declaration of a local moved to the top of the function (`T x;` + `x = ...;`, the order of virtual regs);
#  - pairs of the improving single variants (several statements at once).
# Base: opsweep.py <repo> <unit> <symbol> [maxvar]: float operation forms that fixed register order in mixto3b:
#  - `X = A op B;` -> `X = A; X op= B;` (compound on a copy)
# Patches go to $OPSWEEP_OUT (default /tmp). Example: tools/decomp/opsweep.py . game/GameScene fn_803CB044__... 40
#  - `X = A op B;` / `X op= B;` -> through an inline with the operands as parameters (both orders)
#  - `return A op B;` -> `T r = A; r op= B; return r;` is not typed, so only the inline form
# Prints the percent of the function for each variant; writes the best (100) as a patch.
import re, subprocess, sys, os, json, shutil

repo, unit, sym = sys.argv[1:4]
maxvar = int(sys.argv[4]) if len(sys.argv) > 4 else 140
os.chdir(repo)
src = 'src/%s.cpp' % unit
orig = open(src).read()
lines = orig.split('\n')

def build_pct():
    r = subprocess.run(['ninja', 'build/SLSP01/src/%s.o' % unit], capture_output=True, text=True)
    if r.returncode != 0:
        return None
    out = subprocess.run(['build/tools/objdiff-cli', 'diff', '-p', '.', '-u', 'main/' + unit, sym, '-o', '-', '--format', 'json'],
                         capture_output=True, text=True).stdout
    try:
        d = json.loads(out)
    except Exception:
        return None
    for s in d['right']['symbols']:
        if s.get('name') == sym:
            return s.get('match_percent')
    return None

def realdiff():
    out = subprocess.run(['python3', 'tools/decomp/odiff2.py', unit, sym], capture_output=True, text=True).stdout
    return len([l for l in out.split('\n') if 'DIFF' in l and '@' not in l])

# function range: find the definition line containing the short name
short = sym.split('__')[0]
start = None
for i, l in enumerate(lines):
    if re.match(r'^[A-Za-z].*\b' + re.escape(short) + r'\s*\(', l) and not l.rstrip().endswith(';'):
        start = i
        break
if start is None:
    print('no def'); sys.exit(0)
end = start
while end < len(lines) and lines[end] != '}':
    end += 1

OPS = {'+': 'Add', '-': 'Sub', '*': 'Mul', '/': 'Div'}

def split_top(expr):
    # last top-level operator of lowest precedence (+ - then * /)
    depth = 0
    best = None
    for prec in (('+', '-'), ('*', '/')):
        depth = 0
        for j in range(len(expr) - 1, -1, -1):
            c = expr[j]
            if c in ')]':
                depth += 1
            elif c in '([':
                depth -= 1
            elif depth == 0 and c in prec and j > 0:
                prev = expr[j - 1]
                if c == '-' and (expr[j + 1:j + 2] == '>' ):
                    continue
                if prev in '(*/+-,=e' and c in '+-':
                    continue
                if prev == '-' and c == '>':
                    continue
                best = (expr[:j].strip(), c, expr[j + 1:].strip())
                return best
    return None

helpers = []
for op, name in OPS.items():
    helpers.append('static inline float Q%s2_unk(float a, float b) {\n    float r = a %s b;\n    return r;\n}' % (name, op))
    helpers.append('static inline float Q%s2r_unk(float b, float a) {\n    float r = a %s b;\n    return r;\n}' % (name, op))
for op, name in OPS.items():
    helpers.append('template <class T> static inline T Q%s2t_unk(T a, T b) {\n    T r = a %s b;\n    return r;\n}' % (name, op))
helper_text = '// inferred: operations through inlines with the operands as parameters (register order; names invented)\n' + '\n'.join(helpers) + '\n\n'

variants = []
for i in range(start + 1, end):
    l = lines[i]
    if '?' in l or '<' in l.split('=')[0] or '==' in l or 'for (' in l or 'if (' in l or 'while' in l:
        continue
    m = re.match(r'^(\s*)((?:const\s+)?(?:[\w:]+)&?\s+(?=[\w]+\s*[+\-*/]?=))?([\w\.\->\[\]\(\)]+)\s*([+\-*/])?=\s*(.+);\s*$', l)
    if m:
        ind, decl, lhs, cop, rhs = m.groups()
        decl = decl or ''
        if cop:
            for nm in ('%s2_unk(%s, %s)', '%s2r_unk(%s, %s)'):
                name = OPS[cop]
                if nm.startswith('%s2r'):
                    v = '%s%s%s = Q%s2r_unk(%s, %s);' % (ind, decl, lhs, name, rhs, lhs)
                else:
                    v = '%s%s%s = Q%s2_unk(%s, %s);' % (ind, decl, lhs, name, lhs, rhs)
                variants.append((i, [v], True))
            continue
        sp = split_top(rhs)
        if not sp:
            continue
        a, op, b = sp
        if not a or not b:
            continue
        name = OPS[op]
        variants.append((i, ['%s%s%s = Q%s2_unk(%s, %s);' % (ind, decl, lhs, name, a, b)], True))
        variants.append((i, ['%s%s%s = Q%s2r_unk(%s, %s);' % (ind, decl, lhs, name, b, a)], True))
        variants.append((i, ['%s%s%s = Q%s2t_unk(%s, %s);' % (ind, decl, lhs, name, a, b)], True))
        if decl and not decl.strip().startswith('const') and '&' not in decl:
            variants.append((i, ['%s%s%s = %s;' % (ind, decl, lhs, a), '%s%s %s= %s;' % (ind, lhs, op, b)], False))
        continue
    m = re.match(r'^(\s*)return\s+(.+);\s*$', l)
    if m:
        ind, rhs = m.groups()
        sp = split_top(rhs)
        if sp and sp[0] and sp[2]:
            a, op, b = sp
            name = OPS[op]
            variants.append((i, ['%sreturn Q%s2_unk(%s, %s);' % (ind, name, a, b)], True))
            variants.append((i, ['%sreturn Q%s2r_unk(%s, %s);' % (ind, name, b, a)], True))


# parenthesized sub-expressions (A op B) anywhere in a statement
for i in range(start + 1, end):
    l = lines[i]
    for mm in re.finditer(r'\(([^()]+)\)', l):
        inner = mm.group(1)
        if ',' in inner or '<' in inner or '>' in inner.replace('->', '') or '=' in inner:
            continue
        sp = split_top(inner)
        if not sp or not sp[0] or not sp[2]:
            continue
        a, op, b = sp
        name = OPS[op]
        pre = l[:mm.start()]
        if re.search(r'[\w\]]\s*$', pre):
            continue  # call arguments, not a grouping
        for form in ('Q%s2_unk(%s, %s)' % (name, a, b), 'Q%s2r_unk(%s, %s)' % (name, b, a)):
            variants.append((i, [l[:mm.start()] + form + l[mm.end():]], True))

# declaration moved to the top of the function
for i in range(start + 1, end):
    l = lines[i]
    m = re.match(r'^(\s+)((?:[\w:]+))\s+(\w+)\s*=\s*(.+);\s*$', l)
    if m and m.group(2) not in ('return', 'const', 'else', 'delete', 'goto') and i > start + 2:
        ind, ty, nm, rhs = m.groups()
        variants.append((i, [ind + nm + ' = ' + rhs + ';'], ('TOP', '    %s %s;' % (ty, nm))))

variants = variants[:maxvar]
def apply_set(vs):
    nl = list(lines)
    tops = []
    anyh = False
    for i, new, needh in sorted(vs, key=lambda v: -v[0]):
        nl = nl[:i] + new + nl[i + 1:]
        if isinstance(needh, tuple):
            tops.append(needh[1])
        elif needh:
            anyh = True
    # body starts after the line with '{' at or after start
    b = start
    while '{' not in nl[b]:
        b += 1
    nl = nl[:b + 1] + tops + nl[b + 1:]
    if anyh:
        nl = nl[:start] + helper_text.split('\n') + nl[start:]
    return nl

base = build_pct()
basediff = realdiff()
print('base', base, 'realdiff', basediff, 'variants', len(variants), flush=True)
best = (basediff, None)
improving = []
def run_one(k, vs, label):
    global best
    nl = apply_set(vs)
    open(src, 'w').write('\n'.join(nl))
    p = build_pct()
    rd = realdiff() if p is not None else None
    print(k, label, p, rd, flush=True)
    return p, rd
tries = [(k, [v], '%d %s' % (v[0] + 1, v[1][0].strip()[:90])) for k, v in enumerate(variants)]
ti = 0
while ti < len(tries):
    k, vs, label = tries[ti]
    ti += 1
    p, rd = run_one(k, vs, label)
    if isinstance(k, int) and rd is not None and rd < basediff:
        improving.append((rd, k))
    if ti == len(variants) and improving:
        improving.sort()
        top = [kk for _, kk in improving[:6]]
        for a in range(len(top)):
            for b in range(a + 1, len(top)):
                va, vb = variants[top[a]], variants[top[b]]
                if va[0] != vb[0]:
                    tries.append(('p%d+%d' % (top[a], top[b]), [va, vb], 'pair %d+%d' % (top[a], top[b])))
    if rd is not None and rd < best[0]:
        best = (rd, k)
        open(os.environ.get('OPSWEEP_OUT', '/tmp') + '/opsweep_%s.patch' % sym[:40].replace('/', '_'), 'w').write(
            subprocess.run(['git', 'diff', src], capture_output=True, text=True).stdout)
    if p == 100.0 or rd == 0:
        open(os.environ.get('OPSWEEP_OUT', '/tmp') + '/opsweep_CLOSED_%s.patch' % sym[:40].replace('/', '_'), 'w').write(
            subprocess.run(['git', 'diff', src], capture_output=True, text=True).stdout)
open(src, 'w').write(orig)
subprocess.run(['git', 'checkout', '-q', 'config/SLSP01/symbols.txt'])
print('best', best, flush=True)
