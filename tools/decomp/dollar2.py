#!/usr/bin/env python3
# dollar2.py <units...>: renames in symbols.txt the names with "$N" (@enum$N<Unit>_cpp, __arraydtor$N...) that our
# .o no longer defines to the .o name that only differs in the numbers (uniones-20261130: a header change renumbers
# the anonymous enums; dollarfix.py needs the MAINREF name to still be in symbols.txt).
import re,subprocess,sys
OBJ='build/binutils/powerpc-eabi-objdump'
p='config/SLSP01/symbols.txt'; lines=open(p).read().split('\n')
names={}
for j,l in enumerate(lines):
    m=re.match(r'(\S+) = ',l)
    if m and ('_cpp' in m.group(1) or '__arraydtor$' in m.group(1)): names.setdefault(m.group(1),j)
sp=open('config/SLSP01/splits.txt').read()
def rng(u):
    m=re.search(r'^'+re.escape(u)+r'\.(?:cpp|c):\n((?:\t.*\n)+)',sp,re.M); r=[]
    for l in m.group(1).split('\n'):
        mm=re.match(r'\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)',l)
        if mm: r.append((mm.group(1),int(mm.group(2),16),int(mm.group(3),16)))
    return r
def inside(l,rs):
    m=re.search(r' = (\.\w+):0x([0-9A-F]+);',l)
    return m and any(s==m.group(1) and lo<=int(m.group(2),16)<hi for s,lo,hi in rs)
n=0
for u in sys.argv[1:]:
    rs=rng(u)
    out=subprocess.run([OBJ,'-t','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout
    have=set(l.split()[-1] for l in out.split('\n') if l.split())
    key=lambda s: re.sub(r'\$\d+','$#',s)
    bykey={}
    for h in have:
        if '$' in h: bykey.setdefault(key(h),[]).append(h)
    miss={}
    for nm,j in names.items():
        if nm in have or not (inside(lines[j],rs) or u.split('/')[-1]+'_cpp' in nm): continue
        miss.setdefault(key(nm),[]).append((nm,j))
    used=set(names)
    num=lambda x: [int(v) for v in re.findall(r'\$(\d+)',x)]
    for k,ms in miss.items():
        c=sorted([h for h in bykey.get(k,[]) if h not in used],key=num)
        if len(c)==len(ms):
            for (nm,j),h in zip(sorted(ms,key=lambda t:num(t[0])),c):
                lines[j]=h+lines[j][len(nm):]; n+=1
open(p,'w').write('\n'.join(lines)); print('dollar2 renamed',n)
