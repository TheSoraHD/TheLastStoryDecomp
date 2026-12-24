# lv.py unit sym [3|4]: live neighbours of each variable when the simplification visits it (>20). A variable with 29 or
# more (GPR; FPR: 30 seen blocked, 29 not) goes to the second round and is allocated first: naming a late temporary (a
# local declared after it) takes one neighbour away. (causas6-20261224 qI)
import sys,os,re
D=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,D)
import mwregs as m
u,s=sys.argv[1:3]; cl=int(([a for a in sys.argv[3:] if a.isdigit()] or ['4'])[0])
name=re.split('__',s,maxsplit=1)[0] if not s.startswith('__') else (re.match(r'__[a-z]+_[a-z_0-9]+?(?=<|__)',s) or re.match(r'.{4}',s)).group(0)
ours=m.asm(f'{m.R}/build/SLSP01/src/{u}.o',s)
R=[r for r in m.dump(u,name) if r['final'] and r['name']==name]
r=min(R,key=lambda r:abs(len(r['final'])-len(ours)))
p=[p for p in r['passes'] if p['cls']==cl][-1]; N=p['nodes']; code=p['code']; rem=set()
def ins(w):
    L=[i for i,q in enumerate(code) if any(a[0]==0 and a[1]==cl and a[3]==w for a in q[3])]
    return '%d %s..%d (%d)'%(L[0],code[L[0]][1],L[-1],len(L)) if L else ''
for v in sorted(p['order']):
    A=[w for w in N[v]['adj'] if w not in rem]; rem.add(v)
    if len(A)>int(os.environ.get('LV','20')):
        print(v,N[v].get('obj'),'live',len(A),'order',p['order'].index(v),ins(v))
        if '-v' in sys.argv: print('   ',' | '.join('%d %s %s'%(w,N[w].get('obj','') if w>=32 else 'fis',ins(w) if w>=32 else '') for w in sorted(A)))
