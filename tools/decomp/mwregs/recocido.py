"""recocido.py: que variables hay que mover en el orden de reparto para que salgan los registros del original (recocido con sim.py). Editar unidad, simbolo y `want` = {variable: registro del original}, de `LAX=1 ORD=1 mwregs.py`. (causas10-20261225 qG)"""
import sys,json,re,itertools
sys.path.insert(0,'tools/decomp/mwregs'); import mwregs as m, sim
u='game/NewTitleTask'; s='vf14__12NewTitleTaskFv'
R=[r for r in m.dump(u,'vf14') if r['final'] and r['name']=='vf14']; ours=m.asm(f'{m.R}/build/SLSP01/src/{u}.o',s)
r=min(R,key=lambda r:abs(len(r['final'])-len(ours))); p=[p for p in r['passes'] if p['cls']==4][-1]
want={139:28,119:27,106:27,67:28,65:27,52:29,39:29,34:29}
base=p['order']; hi=[v for v in base if p['colors'][v]>=14]; W={v:want.get(v,p['colors'][v]) for v in hi}
def cost(o):
    c=sim.sim(dict(p,order=o)); return [v for v in hi if c[v]!=W[v]]
print('hi',hi)
H=[v for v in hi if v not in(47,36,32)]
# solo cuentan los altos: buscar permutaciones por recocido
import random,math
rest=[v for v in base if v not in H]; k=3
best=None
for seed in range(60):
    random.seed(seed); o=H[:]; random.shuffle(o) if seed%2 else None
    f=lambda o:len(cost(rest[:3]+o+rest[3:]))
    c=f(o); T=1.5
    for it in range(1500):
        q=o[:]; i,j=random.sample(range(len(q)),2); x=q.pop(i); q.insert(j,x); d=f(q)
        if d<=c or random.random()<math.exp((c-d)/T): o,c=q,d
        T*=.997
        if c==0: break
    # distancia (inversiones) a H
    if c==0:
        # reducir inversiones manteniendo 0
        inv=lambda o:sum(1 for a in range(len(o)) for b in range(a) if H.index(o[a])<H.index(o[b]))
        I=inv(o); imp=True
        while imp:
            imp=False
            for a in range(len(o)-1):
                if H.index(o[a])>H.index(o[a+1]):
                    q=o[:]; q[a],q[a+1]=q[a+1],q[a]
                    if f(q)==0: o=q; imp=True
        I=inv(o)
        if best is None or I<best[0]: best=(I,o); print(seed,I,o)
print('orig',H)
# restricciones necesarias
o=best[1]
need=set()
for a,b in itertools.permutations(H,2):
    pass
