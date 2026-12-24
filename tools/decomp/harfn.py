"""harfn.py: X(unidad, simbolo, principio, fin, clase).batch([(nombre, [(viejo, nuevo)], ayudantes)]): copias de una funcion entera como metodos zf en una compilacion (0,1-0,8 s por forma); top() las ordena por est/raw. KEEP="fn_a fn_b": otras funciones del .cpp que conservan el cuerpo (las que el original mete en linea). '@' en el texto = numero de copia. (causas7-20261224 qG2)"""
import sys; sys.path.insert(0,'tools/decomp')
from estw import *
import itertools,collections,time
class X:
    def __init__(s,unit,sym,start,end,cls,ret='void',args=''):
        s.u=U(unit,sym); b=s.u.base; i=b.index(start); j=b.index(end,i)+len(end); s.F=b[i:j]
        g=open('tools/decomp/fastvar.py').read(); G={'re':re,'K':[start.split('::')[1].split('(')[0]]+os.environ.get('KEEP','').split(),'full':False}; exec(g[g.index("SK=re.compile"):g.index("base=open(")],G)
        t=G['trim'](b[:i]); s.P=t; s.cls=cls; s.B=b; s.start=start; s.x=V.disasm(s.u.T,s.u.sym); s.ret=ret; s.args=args
    def late(s,start):
        """anade el cuerpo de una funcion definida DETRAS (la que el original mete en linea)"""
        i=s.B.index(start); s.P+='\n'+s.B[i:s.B.index('\n}\n',i)+3]
    def batch(s,vs,n=8):
        """vs: (nombre, [(viejo,nuevo)], ayudantes)"""
        R=[]
        for k in range(0,len(vs),n):
            t=s.P+'\n'
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                f=s.F
                for a,b in subs:
                    assert f.count(a)==1,(nm,f.count(a),a[:60]); f=f.replace(a,b)
                meth=s.start.split('::')[1].split('(')[0]
                t+='struct Z%d : %s { %s zf(%s); };\n'%(q,s.cls,s.ret,s.args)+(h+f).replace('@','%d'%q).replace('%s::%s('%(s.cls,meth),'Z%d::zf('%q)+'\n'
            u=s.u; open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
            if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
            r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
            if not os.path.exists(u.W+'/t.o'):
                if n>1: R+=s.batch(vs[k:k+n],1)
                else: R.append((9999,9999,vs[k][0],(r.stdout+r.stderr)[-420:].replace('\n',' ')[60:200]))
                continue
            o=V.Obj(u.W+'/t.o'); u.T.other,o.other=o,u.T
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                y=V.disasm(o,[x for x in o.syms if x.startswith('zf__') and 'Z%dF'%q in x][0])
                R.append((C.cnt(C.norm(s.x,1,1),C.norm(y,1,1)),C.cnt(s.x,y),nm,y))
        return R
    def top(s,R,n=12,show=0):
        R=sorted(R,key=lambda r:r[:2])
        e=[r for r in R if r[0]==9999]; R=[r for r in R if r[0]<9999]+e[:2]
        if e: print('con error: %d'%len(e))
        for r in R[:n]: print(r[0],r[1],r[2],r[3] if r[0]==9999 else len(r[3]))
        if show and R[0][0]<9999:
            y=R[0][3]; b='\n'
            import io,contextlib; f=io.StringIO()
            with contextlib.redirect_stdout(f): side(s.x,y,C.norm(s.x,1,1),C.norm(y,1,1),None)
            print('\n'.join(l for l in f.getvalue().split('\n') if l[6:7]=='!' or (show==2 and l[6:7]=='~')))
        return R
