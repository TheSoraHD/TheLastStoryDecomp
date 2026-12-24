# beamsweep.py: varsweep.H con cache y busqueda en haz: h=S(unidad,[simbolos]); h.beam({forma:[(viejo,nuevo)..]},passes=3,width=5).
# Combina solo las formas que bajan. (causas6-20261224 qL2) MIT licence.
import sys; sys.path.insert(0,'tools/decomp')
import os
from varsweep import *
import signal; signal.signal(signal.SIGPIPE,signal.SIG_DFL)
class S(H):
    def __init__(s,u,syms,**k): H.__init__(s,u,syms,**k); s.R={}
    def one(s,t):
        k=hash(t)
        if k not in s.R: s.R[k]=s.t(t)
        return s.R[k]
    def beam(s,dims,base=None,show=12,w=None,passes=1,width=4):
        """dims: {name:[(old,new)..]}; coordinate/beam: each accepted greedily"""
        w=w or (lambda z:sum(e*3+r for e,r in z)); base=base or s.base
        cur=[(w(s.one(base)),(),base)]; print('base',s.one(base)); seen={}
        for d in range(passes):
            nx=list(cur)
            for sc,nm,t in cur:
                for k,p in dims.items():
                    if k in nm: continue
                    try: x=s.rep(t,p)
                    except ValueError as e:
                        if d==0: print('  noaplica',k,str(e)[:60].replace('\n',' '))
                        continue
                    if x in seen: continue
                    r=s.one(x)
                    if r is None:
                        if d==0: print('  FAIL',k,s.err[-160:].replace('\n',' | '))
                        continue
                    seen[x]=1; nx.append((w(r),nm+(k,),x))
            nx.sort(key=lambda z:z[0]); 
            for z in nx[:show]: print(z[0],s.one(z[2]),'+'.join(z[1]))
            print('--',flush=True); cur=nx[:width]
        s.t(cur[0][2]); return cur[0][2]
