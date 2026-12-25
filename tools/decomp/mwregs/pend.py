# pend.py: vecinos pendientes de V (var que contiene texto T de primera instr.) en su visita
import sys,re
sys.path.insert(0,'tools/decomp/mwregs'); import mwregs as m
u,s,pat=sys.argv[1:4]; cl=int(sys.argv[4]) if len(sys.argv)>4 else 4
name=re.split('__',s,maxsplit=1)[0]
R=[r for r in m.dump(u,name) if r['final'] and r['name']==name]; ours=m.asm(f'{m.R}/build/SLSP01/src/{u}.o',s)
r=min(R,key=lambda r:abs(len(r['final'])-len(ours))); p=[p for p in r['passes'] if p['cls']==cl][-1]; N=p['nodes']
C=p['code'] if isinstance(p['code'],list) else r['final']
def ops(i): return ' '.join('v%d'%o[3] if o[0]==0 and o[1]==cl else (str(o[2]) if o[0]!=2 else str(o[2:])) for o in i[3][:5])
def uses(w): return [(k,i[1],ops(i)) for k,i in enumerate(C) if any(o[0]==0 and o[1]==cl and o[3]==w for o in i[3])]
rem=set(); blk=set()
VS=[int(x) for x in pat.split(',')] if re.match(r'^[\d,]+$',pat) else [w for w in range(32,len(N)) if any(pat in '%s %s'%(b,c) for a,b,c in uses(w)[:1])]
for v in sorted(p['order']):
    L=[w for w in N[v]['adj'] if w not in rem]
    if v in VS:
        print('v%d %s vivos %d color %s'%(v,N[v]['obj'],len(L),p['colors'][v]));
        for w in sorted(L):
            if w>31: print('   ',w,N[w]['obj'],uses(w)[:3])
    if len(L)<29: rem.add(v)
    else: blk.add(v)
print('bloqueadas',sorted(blk))
