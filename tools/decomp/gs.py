import sys; sys.path.insert(0,'tools/decomp')
from estw import *
import random,time
def nr(l): return [re.sub(r'\s*[~]?R_PPC_.*','',a) for a in l]
class G:
    def __init__(s,unit,sym,prefix,suffix='',our='zf%d__'):
        s.u=U(unit,sym); s.p=prefix; s.s=suffix; s.our=our; s.x=nr(V.disasm(s.u.T,s.u.sym))
    def run(s,vs):  # [(name,text con @)]
        t=s.p+''.join(v[1].replace('@','%d'%k) for k,v in enumerate(vs))+s.s; u=s.u
        open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
        if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
        r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
        if not os.path.exists(u.W+'/t.o'):
            if len(vs)==1: return [(9999,9999,vs[0][0],(r.stdout+r.stderr)[-500:],vs[0][1])]
            h=len(vs)//2; return s.run(vs[:h])+s.run(vs[h:])
        o=V.Obj(u.W+'/t.o'); R=[]
        for k,v in enumerate(vs):
            c=[x for x in o.syms if x.startswith(s.our%k)]
            y=nr(V.disasm(o,c[0])); R.append((C.cnt(C.norm(s.x,1,1),C.norm(y,1,1)),C.cnt(s.x,y),v[0],y,v[1]))
        return R
    def rand(s,gen,T,n=12,top=8,log=None):
        t0=time.time(); seen=set(); best=[]; N=0; err=[]
        while time.time()-t0<T:
            vs=[]; tr=0
            while len(vs)<n and tr<500:
                tr+=1; k,t=gen()
                if k in seen: continue
                seen.add(k); vs.append((k,t))
            if not vs: break
            for r in s.run(vs):
                N+=1
                if r[0]==9999: err.append(r)
                else: best.append(r)
            best.sort(key=lambda r:(r[0]+r[1],r[1])); best=best[:300]
            if best and best[0][1]==0: break
        print(N,'formas',len(err),'err'); 
        for r in best[:top]: print(r[0],r[1],r[2])
        if err: print(err[0][2],err[0][3][-300:])
        return best
