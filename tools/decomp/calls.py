#!/usr/bin/env python3
# (miembros-20261130) use it after unifying a signature: a float passed in another position still compiles (int conversion) but changes the values
# calls.py <name> [from-arg]: every call of name(...) / ->name(...) in src with its arguments from index from-arg
import re,glob,sys
def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([': depth += 1
        elif ch in ')]': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out
def call_end(s, i):
    depth = 1
    while depth:
        if s[i] in '([': depth += 1
        elif s[i] in ')]': depth -= 1
        i += 1
    return i - 1
name=sys.argv[1]; k=int(sys.argv[2]) if len(sys.argv)>2 else 0
for f in sorted(glob.glob('src/**/*.cpp',recursive=True)):
    s=open(f).read()
    for m in re.finditer(r'(?<![\w:])'+name+r'\(',s):
        line=s[s.rfind('\n',0,m.start())+1:s.find('\n',m.start())]
        if line.startswith('extern') or re.match(r'^\S.*::'+name, line): continue
        e=call_end(s,m.end()); a=split_args(s[m.end():e])
        print(f.replace('src/',''), s.count('\n',0,m.start())+1, len(a), ' | '.join(a[k:])[:130])
