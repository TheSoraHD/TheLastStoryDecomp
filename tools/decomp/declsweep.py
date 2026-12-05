#!/usr/bin/env python3
# declsweep.py <unit> <symbol> <Class::fn> [--keep] [--file F] [--max N]: (enlazar4-20261205) the locals of scalar
# or pointer type initialised in their declaration (`T x = e;`) are declared C-style at the top of the function
# (`T x;` ... `x = e;`) in every order of the declarations (all permutations up to 5 names, else --max random
# ones), also each one alone. The register numbering of MWCC follows these declarations (db/ItemParam_unk
# fn_80211770). Builds only the unit; prints the best; restores the source unless --keep. MIT licence.
import sys,re,os,subprocess,itertools,random
R=os.environ.get('WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))
os.chdir(R)
u,sym,fn=sys.argv[1:4]
src=sys.argv[sys.argv.index('--file')+1] if '--file' in sys.argv else 'src/%s.cpp'%u
mx=int(sys.argv[sys.argv.index('--max')+1]) if '--max' in sys.argv else 40
norm='--norm' in sys.argv
orig=open(src,encoding='latin-1').read(); L=orig.split('\n')
pat=re.compile(r'^[^\s/#].*\b%s\s*\('%re.escape(fn))
start=next((i for i,l in enumerate(L) if pat.match(l) and not l.rstrip().endswith(';')),None)
if start is None: print('fn not found'); sys.exit(1)
dep=0;seen=False;end=None;ob=None
for i in range(start,len(L)):
    for ch in L[i]:
        if ch=='{':
            dep+=1
            if not seen: ob=i
            seen=True
        elif ch=='}': dep-=1
    if seen and dep==0: end=i;break
SCAL=r'(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:int|short|long|char|bool|float|double|u8|u16|u32|s8|s16|s32|f32|f64|BOOL)'
D=re.compile(r'^(\s+)((?:const\s+)?[\w:<>]+(?:\s*\*+\s*|\s+\*+)|'+SCAL+r'\s+)(\w+) = (.+);\s*$')
cands=[];names=set()
for i in range(ob+1,end):
    m=D.match(L[i])
    if not m or m.group(3) in names: continue
    t=m.group(2).strip()
    if t.split()[0] in ('return','delete','else','case','goto'): continue
    if L[i].count(',')>0 and '(' not in L[i]: continue
    names.add(m.group(3)); cands.append((i,m.group(1),t,m.group(3),m.group(4)))
# loop variables: `for (T i = e;` -> `T i;` at the top and `for (i = e;`
F=re.compile(r'^(\s*.*\bfor \()((?:const\s+)?[\w:<>]+(?:\s*\*+\s*|\s+\*+)|'+SCAL+r'\s+)(\w+)( = .*)$')
for i in range(ob+1,end):
    m=F.match(L[i])
    if not m or m.group(3) in names: continue
    names.add(m.group(3)); cands.append((i,None,m.group(2).strip(),m.group(3),(m.group(1),m.group(4))))
def pct():
    r=subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True,text=True)
    if r.returncode: return -1
    if norm:
        o=subprocess.run(['python3','tools/decomp/normpct.py',u,sym],capture_output=True,text=True).stdout.split()
    else:
        o=subprocess.run(['tools/decomp/pct.sh',u,sym],capture_output=True,text=True).stdout.split()
    return float(o[0]) if o else -1
def make(sel,order):
    NL=L[:]
    for (i,ind,t,n,e) in sel:
        NL[i]='%s%s%s'%(e[0],n,e[1]) if ind is None else '%s%s = %s;'%(ind,n,e)
    ins=['    %s %s;'%(c[2],c[3]) if not c[2].endswith('*') else '    %s%s;'%(c[2],c[3]) for c in order]
    return '\n'.join(NL[:ob+1]+ins+NL[ob+1:])
base=pct(); print('base %.3f, %d candidates: %s'%(base,len(cands),' '.join(c[3] for c in cands)),flush=True)
best=(base,None); tried=0
variants=[]
for c in cands: variants.append(([c],[c]))
for a,b in (itertools.combinations(cands,2) if len(cands)<=8 else []):
    variants.append(([a,b],[a,b])); variants.append(([a,b],[b,a]))
if cands:
    perms=list(itertools.permutations(cands)) if len(cands)<=5 else [random.sample(cands,len(cands)) for _ in range(mx)]
    for p in perms[:max(mx,120)]: variants.append((cands,list(p)))
for sel,order in variants:
    open(src,'w',encoding='latin-1').write(make(sel,order)); p=pct(); tried+=1
    tag=','.join(c[3] for c in order)
    if p>best[0]: best=(p,make(sel,order)); print('%8.3f %s'%(p,tag),flush=True)
    if p>=100: break
# phase 2: permutations of the existing declarations without initialiser of the function body (any block),
# one block of consecutive `T a;` / `T a, b;` lines at a time (the names of a multi-name line split one per line)
U=re.compile(r'^(\s+)((?:const\s+)?(?:unsigned\s+|signed\s+)?[\w:<>]+(?:\s*\*+)?)\s+([\w\s,\*\[\]]+);\s*$')
i=ob+1
blocks=[]
while i<end:
    j=i; items=[]
    while j<end:
        m=U.match(L[j])
        if not m or m.group(2).split()[0] in ('return','delete','break','continue','goto','else'): break
        for nm in [x.strip() for x in m.group(3).split(',')]:
            if not nm: continue
            items.append('%s%s %s;'%(m.group(1),m.group(2),nm))
        j+=1
    if len(items)>=2: blocks.append((i,j,items))
    i=j+1 if j==i else j
for (a,b,items) in blocks:
    perms=list(itertools.permutations(items)) if len(items)<=5 else [random.sample(items,len(items)) for _ in range(mx)]
    for p in perms[:max(mx,120)]:
        NL=L[:a]+list(p)+L[b:]
        txt='\n'.join(NL); open(src,'w',encoding='latin-1').write(txt); q=pct(); tried+=1
        if q>best[0]: best=(q,txt); print('%8.3f block@%d %s'%(q,a+1,' '.join(x.split()[-1] for x in p)),flush=True)
        if q>=100: break
    if best[0]>=100: break
if '--keep' in sys.argv and best[1]: open(src,'w',encoding='latin-1').write(best[1]); print('kept')
else: open(src,'w',encoding='latin-1').write(orig); subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True)
print('best %.3f (tried %d)'%(best[0],tried))
