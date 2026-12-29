#!/usr/bin/env python3
"""planif.py: el planificador de MWCC (Wii/1.3, maquina 750) en Python, sacado de 0x5bc500 (lista), 0x5bc6e0 (eleccion), 0x5bcfb0 (aristas)
y 0x66a400/0x66a360/0x669f00 (unidades). sched(lista de textos de pases.py) devuelve el orden de salida; why() ensena cada eleccion.
Uso: planif.py <entrada.txt> <salida.txt> [Bn]: compara el modelo con los volcados de antes y despues. Solo biblioteca estandar.

Eleccion en cada hueco (dos por ciclo), entre las listas que caben en su unidad: (1) la que ya no puede esperar (max - camino <= ciclo);
(2) la que deja listas mas sucesoras (las que solo la esperan a ella); (3) el camino mas largo; (4) el octeto 9 de la tabla de instrucciones, el menor; (5) la primera del texto. El (4) solo cuenta
antes del reparto (0x775b38): con registros fisicos no hay desempate por instruccion."""
import re,json,sys,os
TAB=os.path.join(os.path.dirname(os.path.abspath(__file__)),'planif_tab.json')  # unidad, latencia, tres ocupaciones, serializa (0x75c7d0)
_t=None
def tab():
    global _t
    if _t is None:_t={k:(0,)+tuple(v) for k,v in json.load(open(TAB)).items()}
    return _t
class N:pass
def parse(l):
    m=re.match(r'\s*(\S+)\s*(.*?)\s*\{(\w+) (\w+) a(\w+)\}',l);n=N();n.txt=l;n.op=m.group(1);n.fl=int(m.group(3),16);n.f2=int(m.group(4),16)
    n.args=[a.strip() for a in m.group(2).split(',')];n.d=[a[:-1] for a in n.args if re.match(r'(r|f|c\d+_)\d+=$',a)]
    n.u=[a for a in n.args if re.match(r'(r|f|c\d+_)\d+$',a)]
    if n.op in('stwu','lwzu') or (n.fl&0 and 0):pass
    return n
def build(ls,mem=None):
    T=tab();ns=[parse(l) if isinstance(l,str) else l for l in ls]
    for i,n in enumerate(ns):n.i=i;_,n.unit,n.lat,n.res,_,_,n.ser,n.ord=T[n.op];n.path=n.lat;n.early=0;n.np=0;n.s={}
    last=ns[-1] if ns[-1].fl&1 else None
    def edge(a,b,lat):
        w=a.lat if lat else 0
        if lat and b.fl&0x40004 and a.d and b.args[0]==a.d[0]:w=max(0,w-1)
        if b in a.s:
            if a.s[b]>=w:return
        else:b.np+=1
        a.s[b]=w;a.path=max(a.path,w+b.path)
    U={};D={}
    for a in reversed(ns):
        for r in a.d:
            for b in U.get(r,[]):
                if b is not a:edge(a,b,1)
            for b in D.get(r,[]):
                if b is not a:edge(a,b,r.startswith('c0_'))
        for r in a.u:
            for b in D.get(r,[]):
                if b is not a:edge(a,b,0)
        for r in a.d:D.setdefault(r,[]).append(a)
        for r in a.u:U.setdefault(r,[]).append(a)
        if mem:
            for b in ns[a.i+1:]:
                if mem(a,b):edge(a,b,1)
        if not a.s and last is not None and last is not a:edge(a,last,0)
    m=max(n.path for n in ns)
    for n in ns:n.dl=m-n.path
    return ns,m
U_={2:'IU2'}
def sched(ls,mem=None,why=None,fis=None):
    ns,m=build(ls,mem)
    if fis is None:fis=not any(re.match(r'[rf](\d+)',x) and int(re.sub(r'\D','',x))>31 for n in ns for x in n.d+n.u)
    if fis:
        for n in ns:n.ord=0
    todo=list(ns);out=[];cyc=0
    # unidades: estado u[k]=[instr,resto]; 0 rama, 1 IU1, 2 IU2 (o 1), 3-4 LSU, 5-7 FPU, 8 SRU
    u=[[None,0] for _ in range(9)];q=[];free=6;rec=[]
    def issue(n):
        nonlocal free
        k=n.unit
        if k==2 and u[1][0] is None:k=1
        free-=1;q.append([n,0]);u[k][0]=n;u[k][1]=n.res
    def can(n):
        if free==0:return 0
        if n.unit==2:
            if u[1][0] is not None and u[2][0] is not None:return 0
            if u[1][0] is not None or u[2][0] is not None:
                for o in[u[1][0],u[2][0]]+rec:   # la segunda entera del ciclo no depende de la primera ni de las que acaban de salir
                    if o is not None and any(r in o.d for r in n.u+n.d if r[0]=='r'):return 0
        elif u[n.unit][0] is not None:return 0
        if n.fl&4 and u[4][0] is not None and u[4][0].fl&4:return 0
        return 1
    def cycle():
        nonlocal free
        for x in u:
            if x[0] is not None and x[1]:x[1]-=1
        for _ in range(2):
            if q and q[0][1]:q.pop(0);free+=1
            else:break
        rec[:]=[u[k][0] for k in(1,2) if u[k][0] is not None and u[k][1]==0]
        def done(k):
            x=u[k]
            if x[0] is not None and x[1]==0:
                for e in q:
                    if e[0] is x[0]:e[1]=1
                x[0]=None
        for k in(1,4,7,8,0,2):done(k)
        if u[5][0] is not None and u[5][0].op in('fdiv','fdivs'):done(5)
        T=tab()
        def mv(a,b,ix):
            if u[a][0] is not None and u[a][1]==0 and u[b][0] is None:u[b][0]=u[a][0];u[b][1]=T[u[a][0].op][ix];u[a][0]=None
        mv(6,7,5);mv(5,6,4);mv(3,4,4)
    if why is not None:why.append(('max',m,ns))
    while todo:
        for _ in range(2):
            best=None
            for n in todo:
                if n.np or n.early>cyc or not can(n):continue
                fr=sum(1 for s in n.s if s.np==1)
                if best is None:best=n;bf=fr;continue
                a,b=best.dl<=cyc,n.dl<=cyc
                if a and not b:continue
                if b and not a or fr>bf or fr==bf and (n.path>best.path or n.path==best.path and n.ord<best.ord):best=n;bf=fr
            if best is None:break
            if why is not None:why.append((cyc,best,bf,best.dl<=cyc))
            for s,w in best.s.items():
                s.np-=1;s.early=max(s.early,cyc+w)
            issue(best);todo.remove(best);out.append(best)
        cycle();cyc+=1
    return out
def blocks(f):
    B={};k=None
    for l in open(f).read().split('\n')[1:]:
        if re.match(r'B\d+$',l):k=l;B[k]=[]
        elif l.strip():B[k].append(l)
    return B
if __name__=='__main__':
    A,B=blocks(sys.argv[1]),blocks(sys.argv[2]);ok=bad=0
    for k in A:
        if len(sys.argv)>3 and k!=sys.argv[3]:continue
        if len(A[k])<2 or k not in B or sorted(re.sub(r'\{.*','',x) for x in A[k])!=sorted(re.sub(r'\{.*','',x) for x in B[k]):continue
        w=[];o=[n.txt for n in sched(A[k],None,w)]
        if [re.sub(r'\{.*','',x) for x in o]==[re.sub(r'\{.*','',x) for x in B[k]]:ok+=1
        else:
            bad+=1
            if len(sys.argv)>3:
                for x,y in zip(o,B[k]):print('%-46s %s'%(x[:44],y[:44]),'' if x==y else '<<')
        if len(sys.argv)>3:
            for e in w[1:]:print('c%-3d %-44s libera %d %s camino %d'%(e[0],e[1].txt[:44],e[2],'YA' if e[3] else '  ',e[1].path))
    print('bloques iguales',ok,'distintos',bad)
