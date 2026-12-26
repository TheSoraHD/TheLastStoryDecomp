import sys,os,re,subprocess,time,random,itertools,pickle,collections
os.chdir('/home/claude/work-EV'); sys.path.insert(0,'tools/decomp')
from estw import *
def nr(l): return [re.sub(r'str:\S*','S',re.sub(r'@STRING@\S+','@S',re.sub(r'_@\d+','@N',a))) for a in l]
class H:
    def __init__(s,unit,syms):
        s.u=U(unit,syms[0]); s.S=[]; s.X=[]
        for p in syms:
            n=[x for x in s.u.T.syms if x.startswith(p)][0]; s.S.append(n); s.X.append(nr(V.disasm(s.u.T,n)))
    def run(s,text):
        u=s.u; open(u.W+'/t.cpp','w',encoding='latin-1').write(text)
        if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
        r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
        if not os.path.exists(u.W+'/t.o'): return None,(r.stdout+r.stderr)[-600:]
        o=V.Obj(u.W+'/t.o'); u.T.other,o.other=o,u.T; R=[];Y=[]
        for n,x in zip(s.S,s.X):
            if n not in o.syms: R.append((99,999));Y.append([]);continue
            y=nr(V.disasm(o,n)); R.append((C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y)));Y.append(y)
        return R,Y
def df(x,y,m=40):
    k=0
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,x,y,autojunk=False).get_opcodes():
        if g=='equal': continue
        for q in range(max(i2-i1,j2-j1)):
            print('%4d %-45s | %s'%(i1+q,x[i1+q] if i1+q<i2 else '',y[j1+q] if j1+q<j2 else '')); k+=1
            if k>m: return
def search(h,opts,text,T,sc=lambda R:sum(a*4+b for a,b in R),seeds=(),p=0.7,stop=0,show=8):
    """opts: lista de listas; text(ch) -> fuente"""
    t0=time.time(); best=[]; seen=set(); N=err=0; E0=None; seeds=[list(z) for z in seeds]; tot=1
    for o in opts: tot*=len(o)
    miss=0
    while time.time()-t0<T and len(seen)<tot and miss<3000:
        if seeds: ch=seeds.pop()
        elif best and random.random()<p:
            ch=list(random.choice(best[:10])[1])
            for q in random.sample(range(len(ch)),min(len(ch),random.choice((1,1,2,3)))): ch[q]=random.randrange(len(opts[q]))
        else: ch=[random.randrange(len(o)) for o in opts]
        if tuple(ch) in seen: miss+=1; continue
        miss=0; seen.add(tuple(ch)); N+=1; t=text(ch)
        if t is None: continue
        R,Y=h.run(t)
        if not R:
            err+=1; E0=E0 or (ch,Y); continue
        best.append((sc(R),ch,R)); best.sort(key=lambda r:r[0])
        if best[0][0]<=stop: break
    print(N,'formas',err,'err',E0 if E0 else '')
    for b in best[:show]: print(b[0],b[1],b[2])
    return best
