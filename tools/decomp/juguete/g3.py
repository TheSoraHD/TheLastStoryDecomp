import sys,random,time,collections; sys.path.insert(0,'/tmp/juguete'); import g3u as u2
from u1 import *
import g1
class Rec:
    def __init__(s,g,base): s.g=g; s.n=collections.Counter(); s.base=base; s.used={}
    def key(s):
        f=sys._getframe(2); k=[]
        while f and f.f_code.co_name in('<lambda>','one'): k.append(f.f_lineno); f=f.f_back
        k=tuple(k); s.n[k]+=1; return k+(s.n[k],)
    def val(s,k):
        if k not in s.g: s.g[k]=s.base.random()
        s.used[k]=s.g[k]; return s.g[k]
    def choice(s,l): return l[int(s.val(s.key())*len(l))]
    def random(s): return s.val(s.key())
    def randrange(s,n): return int(s.val(s.key())*n)
B=random.Random(int(sys.argv[1])); tl=float(sys.argv[2])
def make(g):
    R=Rec(dict(g),B); u2.r=R; v=u2.one(); return R.used,v
sc=lambda d:d[0]*8+d[1]
if __name__=='__main__':
    t=time.time(); pool=[]; seen=set(); n=0
    while time.time()-t<tl:
        gs=[]
        for _ in range(40):
            if len(pool)<8 or B.random()<.1: g={}
            else:
                g=dict(B.choice(pool[:12])[1]); 
                for k in B.sample(sorted(g),min(len(g),B.choice([1,1,2,3]))): del g[k]
                if B.random()<.3:
                    h=B.choice(pool[:12])[1]
                    for k in h:
                        if B.random()<.3: g[k]=h[k]
            u,v=make(g)
            if v in seen: continue
            seen.add(v); gs.append((u,v))
        if not gs: continue
        for (u,v),(D0,L) in zip(gs,g1.ev([v for u,v in gs])):
            n+=1
            pool.append((sc(D0),u,v,D0))
        pool.sort(key=lambda p:p[0]); 
        q=[]; ct=collections.Counter()
        for p in pool:
            ct[p[0]]+=1
            if ct[p[0]]<=4: q.append(p)
        pool=q[:40]
        if pool and pool[0][0]==0: break
    print(n,[p[0] for p in pool[:12]],round(time.time()-t))
    for p in pool[:4]: print(p[3],p[2][0].replace('\n','\n    '),p[2][1].replace('\n',' '))
