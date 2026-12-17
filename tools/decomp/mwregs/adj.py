# adj.py <unidad> <simbolo> <variable> [4|3]: vecinos de una variable en el reparto de registros (mwregs)
import sys; import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import mwregs as m, re
u,s,v=sys.argv[1:4]; v=int(v); cl=int(sys.argv[4]) if len(sys.argv)>4 else 4
name=re.split('__',s,maxsplit=1)[0]
R=[r for r in m.dump(u,name) if r['final'] and r['name']==name]
ours=m.asm(f'{m.R}/build/SLSP01/src/{u}.o',s)
r=min(R,key=lambda r:abs(len(r['final'])-len(ours)))
p=[p for p in r['passes'] if p['cls']==cl][-1]; N=p['nodes']
code=p['code']
def d(w):
    L=[i for i,q in enumerate(code) if any(a[0]==0 and a[1]==cl and a[3]==w for a in q[3])]
    return 'v%d %s col%d deg%d'%(w,N[w]['obj'],p['colors'][w],len(N[w]['adj']))+(' '+str([(i,code[i][1]) for i in L[:2]]) if L else '')
print(d(v)); print('fisicos',sorted(w for w in N[v]['adj'] if w<32))
for w in sorted(w for w in N[v]['adj'] if w>=32): print('  ',d(w))
