import subprocess,re,sys,os,random,itertools
sys.path.insert(0,'/tmp/juguete'); import a
HH=a.H%{'mem':'u32* begin(){return mData;} u32* end(){return mData+mSize;} u32 size() const {return mSize;} u32* at(u32 i){return &mData[i];}'}+'''
static inline u32* Ad(u32* p,u32 n){return (u32*)((char*)p+n);}
struct K { u32* p; K(u32* q):p(q){} operator u32*() const {return p;} K plus(u32 n) const {K r(p); r.p+=n; return r;} };
struct K2 { u32* p; K2(u32* q):p(q){} K2(const K2& o):p(o.p){} operator u32*() const {return p;} K2& operator+=(int n){p+=n; return *this;} K2 operator+(int n) const {K2 r(*this); r+=n; return r;} int operator-(const K2& o) const {return p-o.p;} };
struct N { u32 n; N(u32 q):n(q){} operator u32() const {return n;} };
static inline u32* EnR(u32* const& p,const u32& n){return p+n;}
static inline u32* EnL(V& v){u32* e=v.mData; e+=v.mSize; return e;}
static inline u32* EnL2(V& v){u32* p=v.mData; u32 n=v.mSize; return p+n;}
static inline u32* EnL3(V& v){u32 n=v.mSize; return &v.mData[n];}
static inline u32* EnM(V& v){u32 n=v.mSize; n*=4; n+=(u32)v.mData; return (u32*)n;}
static inline u32* Bg(const V& v){return v.mData;} static inline u32* BgL(V& v){u32* p=v.mData; return p;}
static inline int Df(u32* a,u32* b){return a-b;} static inline int DfL(u32* a,u32* b){int n=a-b; return n;}
static inline int DfK(const K2& a,const K2& b){return a-b;}
static inline bool Ne(u32* a,u32* b){return a!=b;} static inline bool NeR(u32* const& a,u32* const& b){return a!=b;}
static inline void Er1(V& v,u32* a,u32* b){ if (a!=b) Er(v,a-v.mData,b-a);} static inline void Er2(V& v,u32* a,u32* b){ Er(v,a-v.mData,b-a);}
static inline void Er3(V& v,u32* a,int n){ Er(v,a-v.mData,n);} static inline void Er4(V& v,int i,u32* a,u32* b){ Er(v,i,b-a);}
static inline u32* Er5(V& v,u32* a,u32* b){ int i=a-v.mData; Er(v,i,b-a); return v.mData+i;}
static inline void Er6(V& v,K2 a,K2 b){ if (a!=b) Er(v,a-K2(v.mData),b-a);}
'''
def comp(bodies):
    t=HH
    for i,b in enumerate(bodies):
        t+='\nstatic inline void U%d(V& v) {\n%s\n}\nstruct S%d { int a[4]; V m; void f(); };\nvoid S%d::f() { sortx(m.mData, m.mData + m.mSize); U%d(m); }\n'%(i,b.replace('$B',a.B),i,i,i)
    p='/tmp/juguete/r.cpp'; open(p,'w').write(t); 
    o='/tmp/juguete/r.o'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**os.environ,'TRY_OUT':o,'TRY_HEAD':'9'}).stdout
    if not os.path.exists(o) or 'Error' in r:
        if len(bodies)==1: return ['ERR '+re.sub(r'\s+',' ',r)[:300]]
        h=len(bodies)//2; return comp(bodies[:h])+comp(bodies[h:])
    out=[]
    for i in range(len(bodies)):
        m=re.search(r'<f__%dS%dFv>:\n(.*?)(?=\n[0-9a-f]{8} <|\Z)'%(1+len(str(i)),i),r,re.S)
        L=[re.sub(r'\s+',' ',l.split('\t',1)[1]) for l in m.group(1).split('\n') if '\t' in l and 'R_PPC' not in l]
        k=[j for j,l in enumerate(L) if re.match(r'lwz r\d+,16\(r31',l)]
        s=' ; '.join(L[k[2]:k[2]+13]) if len(k)>2 else '? '+' ; '.join(L[-30:])[:200]
        out.append(s)
    return out
def sig(s):
    m=re.match(r'lwz (r\d+),16\(r31\) ; lwz (r\d+),24\(r31\) ; slwi (r\d+),r\d+,2 ; add (r\d+,r\d+,r\d+)',s)
    return 'S%s D%s %s [%s]'%m.groups() if m else '?'+s[:90]
def runall(vs,n=20):
    R={}
    for k in range(0,len(vs),n):
        for b,s in zip(vs[k:k+n],comp(vs[k:k+n])): R.setdefault(sig(s),[]).append((b,s))
    return R
