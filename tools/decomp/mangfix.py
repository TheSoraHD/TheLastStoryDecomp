#!/usr/bin/env python3
# mangfix.py [--apply] <units...>: symbols.txt names "fn_<addr>..." (plain or mangled) whose unit .o now defines
# another mangled name with the same fn_<addr> prefix (a parameter type changed, or an extern "C" became a member):
# prints "old -> new" and, with --apply, renames them. Also fixes the references in other symbols.txt lines? no:
# symbols.txt names are unique, only the definition line changes. (miembros-20261130)
import os, re, subprocess, sys
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
apply = '--apply' in sys.argv
units = [u for u in sys.argv[1:] if not u.startswith('--')]
ours = {}
for u in units:
    o = 'build/SLSP01/src/%s.o' % u
    if not os.path.exists(o):
        print('? no .o', u); continue
    out = subprocess.run(['build/binutils/powerpc-eabi-nm', o], capture_output=True, text=True).stdout
    for l in out.splitlines():
        p = l.split()
        if len(p) < 3 or p[1] not in 'TtWw':
            continue
        m = re.match(r'(fn_[0-9A-F]{8})(__\S+)?$', p[2])
        if m:
            ours.setdefault(m.group(1), set()).add(p[2])
path = 'config/SLSP01/symbols.txt'
L = open(path).read().split('\n')
names = set(l.split(' = ')[0] for l in L if ' = ' in l)
n = 0
for i, l in enumerate(L):
    m = re.match(r'(fn_[0-9A-F]{8})(__\S+)? = ', l)
    if not m or m.group(1) not in ours:
        continue
    cur = l.split(' = ')[0]
    cand = ours[m.group(1)]
    if cur in cand or len(cand) != 1:
        continue
    new = next(iter(cand))
    if new in names:
        continue
    print('  %s -> %s' % (cur, new)); n += 1
    if apply:
        L[i] = new + l[len(cur):]
if apply:
    open(path, 'w').write('\n'.join(L))
print('mangfix: %d' % n)
