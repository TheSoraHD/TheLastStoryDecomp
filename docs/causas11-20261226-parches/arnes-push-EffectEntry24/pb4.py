import sys; MAIN=False; exec(open('/home/claude/scratch-EV/pb2.py').read())
j_=b0.index('namespace Event {',b0.index('// inferred: push_back of the cuts'))
PRE='extern "C" void snk_(const char*);\nvoid pre_() { snk_("'+'x'*138+'"); }\n'+b0[:j_]
S1=S0.replace('namespace std {\n','',1)
TPL=''.join(l+'\n' for l in S1.split('\n') if l.startswith('template <class'))
ONE=''.join(l+'\n' for l in S1.split('\n') if not l.startswith('template <class') and not l.startswith('typedef'))
def one(ch,k):
    global S0
    sv=S0; S0='namespace std {\n'+ONE
    s=slow(ch); S0=sv
    s=s.split('\n',1)[1].rstrip(); assert s.endswith('}'); s=s[:-1]
    return re.sub(r'\bE24\b','E24_%d'%k,s)
def batch(chs,ve):
    v=vec(VE[ve]); t=PRE.replace(M1,AUX1+v+'}\n'+M1)
    t+='namespace Event {\n'+''.join('struct E24_%d { int m00; EffectLists_unk m04; };\n'%k for k in range(len(chs)))+'}\n'
    t+='namespace std {\n'+''.join('typedef Event::E24_%d E24_%d;\n'%(k,k) for k in range(len(chs)))+TPL
    # clear como en EventVector
    for k in range(len(chs)):
        t+='template <> inline void __vec_storage_unk<E24_%d>::clear() { E24_%d* p = mData + mSize; unsigned int n = mSize; unsigned int& size = mSize; size -= n; for (; n != 0; n--) { --p; p->~E24_%d(); } }\n'%(k,k,k)
        t+=one(chs[k],k)
    t+='}\n'+''.join('void (std::vector<Event::E24_%d>::*gp%d)(const Event::E24_%d&) = &std::vector<Event::E24_%d>::__push_back_slow_unk;\n'%(k,k,k,k) for k in range(len(chs)))
    u=h.u; open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
    r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(u.W+'/t.o'):
        if len(chs)==1: return [(9999,9999,9999,chs[0],(r.stdout+r.stderr)[-500:])]
        m=len(chs)//2; return batch(chs[:m],ve)+batch(chs[m:],ve)
    o=V.Obj(u.W+'/t.o'); u.T.other,o.other=o,u.T; R=[]; x=h.X[1]
    for k,ch in enumerate(chs):
        n=[q for q in o.syms if q.startswith('__push_back_slow_unk') and '4E24_%d>'%k in q or q.startswith('__push_back_slow_unk') and '5E24_%d>'%k in q or q.startswith('__push_back_slow_unk') and '6E24_%d>'%k in q]
        y=[re.sub(r'E24_%d\b'%k,'E',q) for q in nr(V.disasm(o,n[0]))]
        R.append((C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y),len(stk(x,y)) if len(x)==len(y) else 99,ch,y))
    return R
if globals().get('GO',True):
    print([r[:4] for r in batch([[0,0,0,5,4,1,1,2,1,1],[2,2,0,5,4,1,0,0,1,0]],0)])
    t0=time.time()
    random.seed(4); A=[[0]+[random.randrange(len(o)) for o in SO[1:]] for _ in range(24)]
    R=batch(A,0); print(time.time()-t0,sum(r[0]==9999 for r in R)); 
    for r in sorted(R,key=lambda r:r[0]*20+r[1]+r[2]*10)[:5]: print(r[:4])
    for r in [r for r in R if r[0]==9999][:4]: print(r[3],r[4][-400:])

def search4(T,seeds=(),sc=lambda r:r[0]*20+r[1]+r[2]*14,B=(),n=24,p=0.8):
    t0=time.time(); best=list(B); seen=set(tuple(b[3]) for b in best); N=0; seeds=list(seeds); er=[]
    while time.time()-t0<T:
        vs=[]; tr=0
        while len(vs)<n and tr<4000:
            tr+=1
            if seeds: ch=list(seeds.pop())
            else:
                ch=[0]+[random.randrange(len(o)) for o in SO[1:]]
                if best and random.random()<p:
                    g=ch; ch=list(random.choice(best[:12])[3])
                    for q in random.sample(range(1,len(ch)),random.choice((1,1,2,2,3))): ch[q]=g[q]
            if tuple(ch) in seen: continue
            seen.add(tuple(ch)); vs.append(ch)
        if not vs: break
        vv=random.choice(best[:12])[3][0] if best and random.random()<0.6 else random.randrange(len(VE))
        vs=[[vv]+c[1:] for c in vs]; R=batch(vs,vv); N+=len(R)
        for r in R: (er if r[0]==9999 else best).append(r)
        best.sort(key=sc); best=best[:150]
        if best[0][1]==0: break
    print(N,'formas',len(er),'err',er[0][3:] if er else '')
    for r in best[:12]: print(r[:4])
    return best
if globals().get('GO',True):
    B=search4(float(sys.argv[2]),seeds=[b[3]+[0]*(12-len(b[3])) for b in pickle.load(open('/home/claude/scratch-EV/pb4.pk','rb'))[:20]])
    pickle.dump(B,open('/home/claude/scratch-EV/pb5.pk','wb'))
