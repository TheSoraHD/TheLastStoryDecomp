#!/usr/bin/env python3
# (familias2-20261204) usage: revcombo.py <unit> <symbol> <helper> <nargs> "<start of the function definition>" [rev|wrap] [return type for wrap]
# revcombo.py unit symbol helper nargs: try every subset of the calls to `helper(` in the function body with
# the arguments evaluated right to left (two inline levels, as D2A_Manager fn_801F10E0); prints the best.
import sys, subprocess, re, itertools, shutil
unit, sym, helper, nargs = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
fname = sys.argv[5]  # e.g. "void Em001Necromancer::vf14()"
mode = sys.argv[6] if len(sys.argv) > 6 else 'rev'
ret = sys.argv[7] if len(sys.argv) > 7 else 'void'
src = 'src/%s.cpp' % unit
orig = open(src).read()
i = orig.index(fname); j = orig.index('\n}\n', i)
body = orig[i:j]
# find calls helper(...) with balanced parens
calls = []
k = 0
while True:
    k = body.find(helper + '(', k)
    if k < 0: break
    if k > 0 and (body[k-1].isalnum() or body[k-1] == '_'): k += 1; continue
    d = 0; m = k + len(helper)
    for m in range(k + len(helper), len(body)):
        if body[m] == '(': d += 1
        elif body[m] == ')':
            d -= 1
            if d == 0: break
    inner = body[k + len(helper) + 1:m]
    # split args at depth 0
    args = []; d = 0; cur = ''
    for ch in inner:
        if ch in '([': d += 1
        if ch in ')]': d -= 1
        if ch == ',' and d == 0: args.append(cur.strip()); cur = ''
        else: cur += ch
    args.append(cur.strip())
    if len(args) == nargs: calls.append((k, m + 1, args))
    k = m + 1
T = ', '.join('class T%d' % t for t in range(nargs))
if mode == 'wrap':
    wrap = 'template <%s> inline %s %s_Rev_unk(%s) { return %s(%s); }\n' % (T, ret, helper, ', '.join('T%d a%d' % (t, t) for t in range(nargs)), helper, ', '.join('a%d' % t for t in range(nargs)))
else:
  wrap = ('template <%s> inline void %s_Ref_unk(%s) { %s(%s); }\n' % (T, helper, ', '.join('const T%d& p%d' % (t, t) for t in range(nargs)), helper, ', '.join('p%d' % t for t in range(nargs))) +
        'template <%s> inline void %s_Rev_unk(%s) { %s_Ref_unk(%s); }\n' % (T, helper, ', '.join('T%d a%d' % (t, t) for t in reversed(range(nargs))), helper, ', '.join('a%d' % t for t in range(nargs))))
def pct():
    subprocess.run(['ninja', 'build/SLSP01/src/%s.o' % unit], capture_output=True)
    out = subprocess.run(['python3', 'tools/decomp/fnstat.py', unit], capture_output=True, text=True).stdout
    for l in out.splitlines():
        if sym in l: return float(l.split()[1]) if l.split()[1] != '-' else 0
    return 0
best = (pct(), ())
print('base', best[0], 'calls', len(calls))
for n in range(1, len(calls) + 1):
    for sub in itertools.combinations(range(len(calls)), n):
        b = body
        for idx in sorted(sub, reverse=True):
            a, e, args = calls[idx]
            b = b[:a] + '%s_Rev_unk(%s)' % (helper, ', '.join(args if mode == 'wrap' else reversed(args))) + b[e:]
        open(src, 'w').write(orig[:i] + wrap + b + orig[j:])
        p = pct()
        if p > best[0]: best = (p, sub); print('better', p, sub)
        if p >= 100: break
    if best[0] >= 100: break
open(src, 'w').write(orig)
subprocess.run(['ninja', 'build/SLSP01/src/%s.o' % unit], capture_output=True)
print('best', best)
