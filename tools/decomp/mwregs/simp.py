# simp.py unit sym [class]: simulates the simplification; prints vars blocked on first pass and live count when visited
import sys; import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import mwregs as m, re
u,s=sys.argv[1:3]; cl=int(sys.argv[3]) if len(sys.argv)>3 else 4
name=re.split('__',s,maxsplit=1)[0]
R=[r for r in m.dump(u,name) if r['final'] and r['name']==name]
ours=m.asm(f'{m.R}/build/SLSP01/src/{u}.o',s)
r=min(R,key=lambda r:abs(len(r['final'])-len(ours)))
p=[p for p in r['passes'] if p['cls']==cl][-1]; N=p['nodes']; K=29 if cl==4 else 48
code=p['code']
def ins(w):
    L=[i for i,q in enumerate(code) if any(a[0]==0 and a[1]==cl and a[3]==w for a in q[3])]
    return '%d %s..%d (%d)'%(L[0],code[L[0]][1],L[-1],len(L)) if L else ''
alive=set(p['order']); rem=set()
for rnd in range(6):
    st=[]
    for v in sorted(alive):
        c=sum(1 for w in N[v]['adj'] if w not in rem)
        if c<K: rem.add(v); alive.discard(v)
        else: st.append((v,c))
    print('round',rnd,'blocked:')
    for v,c in st: print('  v%d %s live %d deg %d col%d  %s'%(v,N[v]['obj'],c,len(N[v]['adj']),p['colors'][v],ins(v)))
    if not st: break
if len(sys.argv)>4:
    v=int(sys.argv[4])
    for w in sorted(N[v]['adj']): print('   adj',w, '' if w<32 else N[w]['obj']+' col%d '%p['colors'][w]+ins(w))
