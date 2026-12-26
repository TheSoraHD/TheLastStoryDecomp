# mh.py: arnes para metodos (M) sobre harlib.py; ver ga.py. (causas10-20261225 qOS)
import sys; sys.path.insert(0,'tools/decomp')
from harlib import *
class M(FH):
    """metodo: decl='int zf();' start='int gmk::X::f(' qual='gmk::X::f' ; copia en struct Z@ : cls"""
    def __init__(s,unit,sym,start,qual,cls,decl,KEEP=(),trim=1):
        FH.__init__(s,unit,sym,start,qual.split('::')[-1],suf='rest',trim=trim,KEEP=(qual.split('::')[-1],)+KEEP); s.q=qual; s.cls=cls; s.decl=decl
    def batch(s,vs,n=8):
        R=[]
        for k in range(0,len(vs),n):
            t=s.P+'\n'
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                f=s.F
                for a,b in subs:
                    assert f.count(a)==1,(nm,f.count(a),a[:70]); f=f.replace(a,b)
                t+=(h+'\nstruct Z@ : %s { %s };\n'%(s.cls,s.decl)+f.replace(s.q+'(','Z@::zf(')).replace('@','%d'%q)+'\n'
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
def ctx(x,y,c=3):
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,x,y,autojunk=False).get_opcodes():
        if g=='equal':
            print('   ...',i1,i2); [print('     ',l) for l in x[i1:i2][-c:]]
        else:
            [print('  -',l) for l in x[i1:i2]]; [print('  +',l) for l in y[j1:j2]]
