import subprocess,re,sys,os,random,time
sys.path.insert(0,'/tmp/juguete')
H='''
struct B { char a[0x38CCC]; int c; int p; int C() const {return c;} int P() const {return p;} const int& CR() const {return c;} const int& PR() const {return p;} };
struct G { int a; void d4(int,float,int,int,int); }; extern "C" B* bt; extern "C" G* bgm; extern "C" int q1(); 
enum E { e0,e1,e2,e3 };
static inline B* B0(){return bt;} static inline B*& BR(){return bt;} static inline B* B1(){B* b=bt; return b;} struct PB { B* p; PB(B* q):p(q){} B* operator->() const {return p;} }; struct PI { int n; PI(int q):n(q){} operator int() const {return n;} };
static inline int Cu(const B* b){return b->c;} static inline int Pr(const B* b){return b->p;} static inline int Cu2(const B* b){int n=b->c; return n;} static inline int Pr2(const B* b){int n=b->p; return n;} static inline const int& CuR(const B* b){return b->c;} static inline const int& PrR(const B* b){return b->p;}
static inline bool Ne(int a,int b){return a!=b;} static inline bool NeR(const int& a,const int& b){return a!=b;} static inline bool Ch(const B* b){return b->c!=b->p;} static inline bool Ch2(const B* b){int c=b->c; int p=b->p; return c!=p;} static inline bool Ch3(const B* b){return b->p!=b->c;}
static inline void Pl(int c){ switch(c){case 1: bgm->d4(0x6C,1.0f,0,1,0); break; case 3: bgm->d4(0x6B,1.0f,0,1,0); break;} }
struct TT { int c,p; TT(int a,int b):c(a),p(b){} bool Ch() const {return c!=p;} }; struct T2 { int c,p; };
'''
T='lwz r3,0(0); cmpwi r3,0; beq; addis r3,r3,4; lwz r0,-29492(r3); lwz r3,-29488(r3); cmpw r0,r3; beq; cmpwi r0,1; beq; cmpwi r0,3; beq; b'.split('; ')
def comp(bs):
    t=H
    for i,b in enumerate(bs): t+='struct S%d { void f(); }; void S%d::f() { if (q1() && %s) { %s } }\n'%(i,i,b[0],b[1])
    p='/tmp/juguete/s.cpp'; o=p[:-3]+'o'; open(p,'w').write(t)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**os.environ,'TRY_OUT':o,'TRY_HEAD':'9'}).stdout
    if not os.path.exists(o):
        if len(bs)==1: return [['ERR',r[-200:]]]
        h=len(bs)//2; return comp(bs[:h])+comp(bs[h:])
    out=[]
    for i in range(len(bs)):
        m=re.search(r'<f__%dS%dFv>:\n(.*?)(?=\n[0-9a-f]{8} <|\Z)'%(1+len(str(i)),i),r,re.S)
        L=[re.sub(r'\s+',' ',l.split('\t',1)[1]).strip() for l in m.group(1).split('\n') if '\t' in l and 'R_PPC' not in l]
        L=[re.sub(r'^(b\w*) [0-9a-f]+ <.*',r'\1',l) for l in L]; k=L.index('beq'); out.append(L[k+1:k+1+len(T)])
    return out
r=random.Random(int(sys.argv[1])); c=r.choice; seen=set(); best={}; t0=time.time(); n=0
def one():
    nn=c(['bt != 0','B0() != 0','BR() != 0','bt','B1() != 0'])
    s=c(['','B* s = bt;','PB s(bt);','B* s = B1();','B* const& s = bt;','B*& s = bt;','B& q = *bt; B* s = &q;','const B* s = B0();'])
    S=lambda:'s' if s and r.random()<.75 else c(['bt','B0()','BR()','B1()'])
    CC=lambda:c(['%s->c','%s->c','%s->C()','%s->CR()','Cu(&*%s)','Cu2(&*%s)','CuR(&*%s)'])%S()
    PP=lambda:c(['%s->p','%s->p','%s->P()','%s->PR()','Pr(&*%s)','Pr2(&*%s)','PrR(&*%s)'])%S()
    d=[]; ch=''; cur=None; prv=None
    if r.random()<.7: d.append(c(['int cur = %s;','PI cur(%s);','const int& cur = %s;','E cur = (E)%s;','unsigned cur = %s;'])%CC()); cur='cur'
    if r.random()<.6: d.append(c(['int prv = %s;','PI prv(%s);','const int& prv = %s;'])%PP()); prv='prv'
    if r.random()<.35: r.shuffle(d)
    X=lambda:'cur' if cur and r.random()<.75 else CC()
    Y=lambda:'prv' if prv and r.random()<.8 else PP()
    cond=c(['%s != %s'%(X(),Y()),'%s != %s'%(Y(),X()),'Ne(%s,%s)'%(X(),Y()),'NeR(%s,%s)'%(X(),Y()),'Ne(%s,%s)'%(Y(),X()),'Ch(&*%s)'%S(),'Ch2(&*%s)'%S(),'Ch3(&*%s)'%S()])
    x=X(); y=c(['switch (@) { case 1: bgm->d4(0x6C,1.0f,0,1,0); break; case 3: bgm->d4(0x6B,1.0f,0,1,0); break; }','Pl(@);']).replace('@',x)
    return nn,s+' '.join(d)+' if (%s) { %s }'%(cond,y)
while time.time()-t0<float(sys.argv[2]):
    b=[one() for _ in range(40)]; b=[x for x in b if x not in seen]; seen.update(b); n+=len(b)
    for x,L in zip(b,comp(b)):
        if L[0]=='ERR': best.setdefault((99,L[1][-80:]),[]).append(x); continue
        best.setdefault((sum(p!=q for p,q in zip(T,L))+abs(len(T)-len(L)),'; '.join(L[2:9])),[]).append(x)
print(n)
for k in sorted(best)[:5]: print(k,len(best[k])); [print('    ',x) for x in best[k][:3]]
