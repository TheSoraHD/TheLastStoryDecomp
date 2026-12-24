# solve.py unit sym [cls] [depth]: beam de varios movimientos en la prioridad hasta reproducir el original
import sys,os
D=os.path.dirname(os.path.abspath(__file__));R=os.path.abspath(D+'/../../..');sys.path.insert(0,D);sys.path.insert(0,R+'/tools/decomp')
src=open(D+'/mwregs.py').read().replace("D=os.path.dirname(os.path.abspath(__file__))","D='%s'"%D)
src=src.replace("        base=miss(order);best=(base,None)\n","        G[cl]=dict(p=p,want=want,order=order,N=N,col=col,where=where,ours=ours);base=miss(order);best=(base,None);bad=[]\n")
src=src.split("if __name__=='__main__'")[0]
G={};g={'G':G,'__name__':'x','__file__':D+'/mwregs.py'};exec(src,g);sim=g['sim']
u,s=sys.argv[1:3];cl=int(sys.argv[3]) if len(sys.argv)>3 else 4;dep=int(sys.argv[4]) if len(sys.argv)>4 else 4
g['analyse'](u,s);x=G[cl];p,want,order,N,col,where,ours=[x[k] for k in('p','want','order','N','col','where','ours')]
def miss(o):
    c=sim(dict(p,order=o));return [v for v in want if want[v]!=c[v]]
def dsc(v):return 'v%d%s'%(v,'='+N[v]['obj'] if N[v]['obj'] else '')
def ln(v):return (where[v][0],ours[where[v][0]]) if where[v] else ''
b0=miss(order);print('base',len(b0),[dsc(v) for v in b0])
beam=[(len(b0),order,[],b0)];seen=set()
sav=[v for v in order if col[v]>=(13 if cl==4 else 14)]
for d in range(dep):
    nxt=[]
    for m,o,mv,bad in beam:
        cand=set(bad)|{w for v in bad for w in N[v]['adj'] if w>=32 and w in want and(want[v]==col[w])}
        if len(b0)<40 and d<2:cand|=set(sav)&{w for v in bad for w in N[v]['adj']}
        ks=[order.index(w) for w in sav]
        for v in cand:
            if v not in o:continue
            i=o.index(v);rest=o[:i]+o[i+1:]
            for k in sorted({rest.index(w)+e for w in sav if w!=v and w in rest for e in(0,1)}):
                if k==i:continue
                o2=rest[:k]+[v]+rest[k:];b=miss(o2);t=tuple(b),v,len(mv)
                if len(b)<m or (d==0 and len(b)<=m):nxt.append((len(b),o2,mv+[(v,i,k,rest[k-1] if k else None,rest[k] if k<len(rest) else None)],b))
    if not nxt:print('sin mejora a',d);break
    nxt.sort(key=lambda z:z[0]);
    z=nxt[0];print('nivel',d+1,'mejor',z[0])
    if z[0]==0:
        for z in [n for n in nxt if n[0]==0][:12]:print('  SOL',[ '%s %s: %d->%d entre %s y %s'%(dsc(v),ln(v),i,k,a and dsc(a),b and dsc(b)) for v,i,k,a,b in z[2]])
        break
    beam=[];q=set()
    for z in nxt:
        t=tuple(z[3])
        if t in q and sum(1 for y in beam if tuple(y[3])==t)>=3:continue
        q.add(t);beam.append(z)
        if len(beam)>=25:break
else:
    for z in beam[:3]:print('  parcial',z[0],[ '%s: %d->%d'%(dsc(v),i,k) for v,i,k,a,b in z[2]],[dsc(v) for v in z[3]])
