"""harlib.py (biblioteca): FH(unidad, simbolo, principio, nombre, suf="rest", trim=1, KEEP=()) para funciones extern "C" y Q(unidad, simbolo, clase, metodo, KEEP) para metodos `void f()`: como harfn.py, pero conserva el resto del .cpp (inlines definidas detras), 1-3 s por forma en unidades grandes. batch([(nombre, [(viejo, nuevo)], ayudantes)]), show(R); cx(asm original, nuestro) resume los registros cruzados. "@" = numero de copia. KEEP: funciones que no se recortan. Medir antes la forma base: tiene que dar el est/raw de estdiff.py. (causas8-20261225 qBP)"""
import sys,os; sys.path.insert(0,'tools/decomp')
from estw import *
import time,collections,json
class FH:
    """funcion libre extern "C": copias zf0..zfN tras el prefijo (con recorte opcional)"""
    def __init__(s,unit,sym,start,name,suf='',trim=None,KEEP=()):
        s.u=U(unit,sym); b=s.u.base; i=b.index(start); j=b.index('\n}\n',i)+3; s.F=b[i:j]; s.P=b[:i]; s.name=name; s.suf=suf
        if trim:
            import re as _re
            g=open('tools/decomp/fastvar.py').read(); G={'re':re,'K':[name]+list(KEEP),'full':False}; exec(g[g.index("SK=re.compile"):g.index("base=open(")],G); s.P=G['trim'](s.P); s.suf=G['trim'](b[j:]).replace('zzz_unk','zzy_unk') if suf=='rest' else suf
        s.x=V.disasm(s.u.T,s.u.sym)
    def batch(s,vs,n=8):
        R=[]
        for k in range(0,len(vs),n):
            t=s.P+'\n'
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                f=s.F
                for a,b in subs:
                    assert f.count(a)==1,(nm,f.count(a),a[:70]); f=f.replace(a,b)
                t+=(h+'\n'+f).replace('@','%d'%q).replace(s.name+'(','zf%d('%q)+'\n'
            t+=s.suf; u=s.u; open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
            if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
            r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
            if not os.path.exists(u.W+'/t.o'):
                if n>1: R+=s.batch(vs[k:k+n],1)
                else: R.append((9999,9999,vs[k][0],(r.stdout+r.stderr)[-500:].replace('\n',' ')[60:400]))
                continue
            o=V.Obj(u.W+'/t.o'); u.T.other,o.other=o,u.T
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                y=V.disasm(o,[x for x in o.syms if x=='zf%d'%q or x.startswith('zf%d__'%q)][0])
                R.append((C.cnt(C.norm(s.x,1,1),C.norm(y,1,1)),C.cnt(s.x,y),nm,y))
        return R
    def show(s,R,n=20):
        R=sorted(R,key=lambda r:r[:2])
        for r in R[:n]: print(r[0],r[1],r[2],r[3] if r[0]==9999 else len(r[3]),flush=True)
        e=[r for r in R if r[0]==9999]
        if e and n<len(R): print('errores',len(e),e[0][2:])
        return R
    def diff(s,r,mode=2):
        import io,contextlib; f=io.StringIO(); y=r[3]
        with contextlib.redirect_stdout(f): side(s.x,y,C.norm(s.x,1,1),C.norm(y,1,1),None)
        print('\n'.join(l for l in f.getvalue().split('\n') if l[6:7]=='!' or (mode==2 and l[6:7]=='~')))
def cx(x,y):
    """cambios de registro compactos: (original>nuestro) x n @primera"""
    r=[];
    for i,(a,b) in enumerate(zip(x,y)):
        if a!=b:
            A,B=re.findall(r'\b[rf]\d+\b',a),re.findall(r'\b[rf]\d+\b',b)
            for p,q in zip(A,B):
                if p!=q:
                    k=p+'>'+q
                    if r and r[-1][0]==k and i-r[-1][2]<120: r[-1][1]+=1; r[-1][2]=i
                    else: r.append([k,1,i,i])
    return ' '.join('%s x%d@%d-%d'%(k,n,f,l) for k,n,l,f in r)
class Q(FH):
    def __init__(s,unit,sym,cls,meth,KEEP=()):
        FH.__init__(s,unit,sym,'void %s::%s('%(cls,meth),meth,suf='rest',trim=1,KEEP=(meth,)+KEEP); s.cls=cls; s.meth=meth
    def batch(s,vs,n=8):
        R=[]
        for k in range(0,len(vs),n):
            t=s.P+'\n'
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                f=s.F
                for a,b in subs:
                    assert f.count(a)==1,(nm,f.count(a),a[:70]); f=f.replace(a,b)
                t+=('struct Z@ : %s { void zf(); };\n'%s.cls+h+'\n'+f.replace('%s::%s('%(s.cls,s.meth),'Z@::zf(')).replace('@','%d'%q)+'\n'
            t+=s.suf; u=s.u; open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
            if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
            r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
            if not os.path.exists(u.W+'/t.o'):
                if n>1: R+=s.batch(vs[k:k+n],1)
                else: R.append((9999,9999,vs[k][0],(r.stdout+r.stderr)[-500:].replace('\n',' ')[60:400]))
                continue
            o=V.Obj(u.W+'/t.o'); u.T.other,o.other=o,u.T
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                y=V.disasm(o,[x for x in o.syms if x.startswith('zf__') and 'Z%dF'%q in x][0])
                R.append((C.cnt(C.norm(s.x,1,1),C.norm(y,1,1)),C.cnt(s.x,y),nm,y))
        return R
