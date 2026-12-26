import sys; GO=False; exec(open('/home/claude/scratch-EV/pb4.py').read())
exec(open('/home/claude/scratch-EV/cx.py').read())
AX=AUX1.split('namespace std {\n',1)[1].replace('typedef atn::Vector3 V3;\n','')
AXT=''.join(l+'\n' for l in AX.split('\n') if l.startswith('template <class')); AXO=''.join(l+'\n' for l in AX.split('\n') if not l.startswith('template <class')).replace('struct CN3 { unsigned int n; };\n','')
VO6=VO; SO6=SO[1:]
O6=[list(o) for o in VO]+[list(o) for o in SO6]; NV=len(VO)
def batch6(chs):
    t=PRE.replace(M1,'#include "math/Vec.h"\nnamespace std { struct CN3 { unsigned int n; };\n'+AXT+'}\n'+M1)
    K=range(len(chs))
    t+='namespace Event {\n'+''.join('''class V3_%d { public: V3_%d() {} V3_%d(const V3_%d& v) { __VecCopy(&x, &v.x); } float x, y, z; };
struct EL_%d { EL_%d(); std::vector<V3_%d> mPoints; float m0C; FloatVector_unk mLengths; int m1C; };
struct E24_%d { int m00; EL_%d m04; };
'''%((k,)*9) for k in K)+'}\n'
    t+='namespace std {\n'+''.join('typedef Event::E24_%d E24_%d; typedef Event::V3_%d V3_%d;\n'%(k,k,k,k) for k in K)+TPL
    for k in K:
        v=vec(chs[k][:NV]); s=AXO+v
        s=re.sub(r'\bV3\b','V3_%d'%k,s); s=re.sub(r'\b(Al[A-Z]|Rn|By)\(',r'\g<1>_%d('%k,s)
        t+=s
        t+='template <> inline void __vec_storage_unk<E24_%d>::clear() { E24_%d* p = mData + mSize; unsigned int n = mSize; unsigned int& size = mSize; size -= n; for (; n != 0; n--) { --p; p->~E24_%d(); } }\n'%(k,k,k)
        t+=one([0]+list(chs[k][NV:]),k)
    t+='}\n'+''.join('void (std::vector<Event::E24_%d>::*gp%d)(const Event::E24_%d&) = &std::vector<Event::E24_%d>::__push_back_slow_unk;\nvoid (std::__vec_allocator_unk<Event::E24_%d>::*gq%d)(Event::E24_%d*, const Event::E24_%d&) = &std::__vec_allocator_unk<Event::E24_%d>::construct;\n'%((k,)*9) for k in K)
    u=h.u; open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
    r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(u.W+'/t.o'):
        if len(chs)==1: return [(9999,9999,9999,chs[0],(r.stdout+r.stderr)[-500:],9999)]
        m=len(chs)//2; return batch6(chs[:m])+batch6(chs[m:])
    o=V.Obj(u.W+'/t.o'); u.T.other,o.other=o,u.T; R=[]; x=h.X[1]
    for k,ch in enumerate(chs):
        out=[]
        for pf,i in (('__push_back_slow_unk',1),('construct',0)):
            n=[q for q in o.syms if q.startswith(pf) and re.search(r'\dE24_%d>'%k,q)]
            y=nr(V.disasm(o,n[0])); out.append((C.cnt(C.norm(h.X[i],1,1),C.norm(y,1,1)),C.cnt(h.X[i],y),y))
        y=out[0][2]
        R.append((out[0][0]+out[1][0],out[0][1],len(stk(x,y)) if len(x)==len(y) else 99,ch,y,out[1][1]))
    return R
def search6(T,seeds=(),sc=lambda r:r[0]*20+r[1]+r[2]*14+r[5]*3,B=(),n=24,p=0.85,fix={}):
    t0=time.time(); best=sorted(B,key=sc); seen=set(tuple(b[3]) for b in best); N=0; seeds=list(seeds); er=[]
    while time.time()-t0<T:
        vs=[]; tr=0
        while len(vs)<n and tr<4000:
            tr+=1
            if seeds: ch=list(seeds.pop())
            else:
                ch=[random.choice(o) if not i<0 else 0 for i,o in enumerate(RNG)]
                if best and random.random()<p:
                    g=ch; ch=list(random.choice(best[:15])[3])
                    for q in random.sample(range(len(ch)),random.choice((1,1,2,2,3,4))): ch[q]=g[q]
            if tuple(ch) in seen or vec(ch[:NV]) is None: continue
            seen.add(tuple(ch)); vs.append(ch)
        if not vs: break
        R=batch6(vs); N+=len(R)
        for r in R: (er if r[0]==9999 else best).append(r)
        best.sort(key=sc); best=best[:200]
        if best[0][1]==0 and best[0][5]==0: break
    print(N,'formas',len(er),'err',er[0][3:5] if er else '')
    for r in best[:8]: print(r[0],r[1],r[2],r[5],r[3])
    return best
RNG=[range(len(o)) for o in O6]
def rep(z):
    print(cx(h.X[1],z[0][4]))
    for lo,hi in ((0,145),(145,256),(256,392),(392,442),(442,494)):
        seen={}
        for b in z:
            if len(b[4])!=len(h.X[1]) or b[0]: continue
            n=sum(1 for p,q in zip(h.X[1][lo:hi],b[4][lo:hi]) if p!=q); c=cx(h.X[1][lo:hi],b[4][lo:hi])
            if n not in seen: seen[n]=(b[1],b[5],b[3],c)
        for n in sorted(seen)[:3]: print(lo,n,seen[n])
if __name__=='__main__' and 'RUN' in os.environ:
    random.seed(int(os.environ['RUN'])); T=float(sys.argv[1]); out='/home/claude/scratch-EV/pb6_%s.pk'%os.environ['RUN']
    B0=pickle.load(open('/home/claude/scratch-EV/pb5.pk','rb'))
    sd=[list(VE[b[3][0]])+list(b[3][1:]) for b in B0[:16]]
    if os.path.exists(out): sd=[b[3] for b in pickle.load(open(out,'rb'))[:40]]
    B=search6(T,seeds=sd); pickle.dump(B,open(out,'wb')); rep(B)
