"""harmet.py (biblioteca): M(unidad, simbolo, principio, clase, metodo, decl) = harlib.FH para metodos con cualquier firma (decl: "int zf(int id, const void* src)"); go(H, variantes). En unidades pequenas (PPDATAU, MpRewardTable_unk) prueba 15-40 formas por segundo: sirve para barridos al azar de miles. Medir antes la forma base. (causas10-20261225 qPP)"""
import sys; sys.path.insert(0,'tools/decomp')
from harlib import *
class M(FH):
    """metodo con cualquier firma: start='int PacketPack::fn_X(int id', decl='int zf(int, int, const void*, int)'"""
    def __init__(s,unit,sym,start,cls,meth,decl,KEEP=()):
        FH.__init__(s,unit,sym,start,meth,suf='rest',trim=1,KEEP=(meth,)+KEEP); s.cls=cls; s.meth=meth; s.decl=decl
    def batch(s,vs,n=8):
        R=[]
        for k in range(0,len(vs),n):
            t=s.P+'\n'
            for q,(nm,subs,h) in enumerate(vs[k:k+n]):
                f=s.F
                for a,b in subs:
                    assert f.count(a)==1,(nm,f.count(a),a[:70]); f=f.replace(a,b)
                t+=('struct Z@ : %s { %s; };\n'%(s.cls,s.decl)+h+'\n'+f.replace('%s::%s('%(s.cls,s.meth),'Z@::zf(')).replace('@','%d'%q)+'\n'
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
def go(H,vs,n=15,b=4):
    t=time.time(); R=H.batch([('base',[],'')]+vs); H.show(R,n)
    for r in sorted(R,key=lambda r:r[:2])[:b]: print(r[2],cx(H.x,r[3])[:400] if r[0]<9999 else '')
    print('t',round(time.time()-t)); return R
