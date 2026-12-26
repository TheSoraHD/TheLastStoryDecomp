# ga.py: busqueda genetica de formas: ga(h, dims, build, semilla, segundos), simp() simplifica la que cierra. Usar TMPDIR propio. (causas10-20261225 qOS)
from mh import *
import random,time
def ga(h,dims,build,seed,T,n=20,pop=30,w=3,show=3,cut=700,start=None,pm=None):
    """dims: {nombre:[opciones]}; build(genoma dict de textos)->(subs,ayudantes). Mutacion de los mejores por est*w+raw."""
    R=random.Random(seed); t0=time.time(); seen=set(); P=[]; N=0; E=[]; K=list(dims); st=0
    def rnd(): return tuple(R.randrange(len(dims[k])) for k in K)
    while time.time()-t0<T:
        gs=[]; tr=0
        while len(gs)<n and tr<4000:
            tr+=1
            if len(P)<pop or R.random()<.15: g=rnd()
            else:
                a=R.choice(P[:pop])[1]; b=R.choice(P[:pop])[1]; g=list(a)
                if R.random()<.4: g=[R.choice(z) for z in zip(a,b)]
                for _ in range(R.choice([1,1,2,3])): i=R.randrange(len(K)); g[i]=R.randrange(len(dims[K[i]]))
                g=tuple(g)
            if g in seen: continue
            seen.add(g); gs.append(g)
        if not gs: break
        vs=[]
        for g in gs:
            s,hh=build({k:dims[k][i] for k,i in zip(K,g)}); vs.append((g,s,hh))
        for r in h.batch(vs,n):
            N+=1
            if r[0]==9999: E.append(r); continue
            P.append((r[0]*w+r[1],r[2],r))
        P.sort(key=lambda p:p[0])
        # diversidad: como mucho 4 iguales por asm
        c={}; Q=[]
        for p in P:
            k=tuple(p[2][3]); c[k]=c.get(k,0)+1
            if c[k]<=3: Q.append(p)
        P=Q[:200]
        if P and P[0][2][1]==0: break
    print(N,'formas err',len(E),flush=True)
    if E: print('ERR',E[0][3][-250:])
    for p in P[:show]: print(p[2][0],p[2][1],{k:dims[k][i][:cut] for k,i in zip(K,p[1])})
    return P
def dd(h,r,mx=40):
    k=0
    X,Y=h.x,r[3]
    for l1 in range(1):
        nx,ny=C.norm(X,1,1),C.norm(Y,1,1)
        for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,nx,ny,autojunk=False).get_opcodes():
            for q in range(max(i2-i1,j2-j1)):
                a=X[i1+q] if i1+q<i2 else ''; b=Y[j1+q] if j1+q<j2 else ''
                if a!=b and k<mx: k+=1; print('%4X %s %-34s %s'%((i1+min(q,i2-i1))*4,'!' if g!='equal' else '~',a[:34],b[:34]))
def simp(h,D,build,g,pref=None):
    """g: genoma 0/0 (dict de textos). Quita lo que sobra: pone la opcion mas simple (la primera de la lista o pref) si sigue en 0/0."""
    ch=True
    while ch:
        ch=False
        for k in D:
            for o in (pref or {}).get(k,D[k]):
                if o==g[k]: break
                q=dict(g); q[k]=o; s,hh=build(q); r=h.batch([(0,s,hh)],1)[0]
                if r[1]==0: g=q; ch=True; break
    return g
