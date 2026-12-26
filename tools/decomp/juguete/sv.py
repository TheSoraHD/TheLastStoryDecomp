"""sv.py: juguete del constructor MP::SaveElemB_unk (0x803BB3C0): go([(nombre, texto con struct E y E::E())]) compila muchas formas por fichero, cada una en su namespace, y da est/raw. (causas11 qG)"""
import sys; sys.path.insert(0,'tools/decomp')
from estw import *
import gs,time,itertools,random
S='__ct__Q22MP13SaveElemB_unkFv'
u=U('game/GameSaveData_unk',S); X=gs.nr(V.disasm(u.T,u.sym))
INI='p->mId = -1; p->m02 = 0; p->m04 = -1.0f; p->m08 = 1.0f; p->m0C = 1.0f; p->m10 = -1.0f;'
BASE='''
struct P@ { %s short mId; short m02; float m04; float m08; float m0C; float m10; };
'''
def run(vs):
    t='typedef unsigned long size_t;\ninline void* operator new(size_t, void* p) { return p; }\nenum MemoryTag_ { MT0 };\n'+''.join('namespace N%d {\n%s\n}\n'%(k,v[1]) for k,v in enumerate(vs))
    open(u.W+'/t.cpp','w').write(t)
    if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
    r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(u.W+'/t.o'):
        if len(vs)==1: return [(9999,9999,vs[0][0],re.findall(r'Error:.*\n.*',r.stdout)[:1] or r.stdout[-300:])]
        h=len(vs)//2; return run(vs[:h])+run(vs[h:])
    o=V.Obj(u.W+'/t.o'); R=[]
    for k,v in enumerate(vs):
        c=[x for x in o.syms if x.startswith('__ct__') and ('Q22N%d1E'%k in x or 'Q23N%d1E'%k in x)]
        if not c: R.append((8888,8888,v[0],list(o.syms)[:5])); continue
        y=gs.nr(V.disasm(o,c[0])); R.append((C.cnt(C.norm(X,1,1),C.norm(y,1,1)),C.cnt(X,y),v[0],y))
    return R
def go(vs,n=40,top=20):
    t0=time.time(); R=[]
    for z in range(0,len(vs),n): R+=run(vs[z:z+n])
    R.sort(key=lambda r:r[0]*2+r[1]); er=[r for r in R if r[0]==9999]; print(len(R),'formas',len(er),'err %.0fs'%(time.time()-t0))
    if er: print(er[0][2:])
    seen=set()
    for r in R[:400]:
        if len(seen)<top: 
            print(r[0],r[1],r[2]); seen.add(r[2])
    return R
