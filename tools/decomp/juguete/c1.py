import subprocess,re,sys,os,random
H='''
struct M { char a[72]; int t; int id; int sub; }; struct G { char a[100]; M* m64; M* Cur() const {return m64;} M* const& CurR() const {return m64;} };
struct F { char a[80]; int st; char b[116-84]; int m74; void e7(); void b0(); }; extern F* g;
struct S { char a[4312]; G* sc; char b[8008-4316]; int fl; M* Cur() const {return sc->m64;} G* const& Sc() const {return sc;} G* Scp() const {return sc;} void f(int w);};
struct PM { M* p; PM(M* q):p(q){} M* operator->() const {return p;} operator M*() const {return p;} };
struct PG { G* p; PG(G* q):p(q){} G* operator->() const {return p;} operator G*() const {return p;} };
struct PF { F* p; PF(F* q):p(q){} F* operator->() const {return p;} operator F*() const {return p;} };
static inline F* F0(){return g;} static inline F*& FR(){return g;} static inline F* const& FC(){return g;} static inline F* F1(){F* p=g; return p;} static inline PF F2(){return PF(g);}
static inline M* M0(const G* s){return s->m64;} static inline M* M1(const G* s){M* p=s->m64; return p;} static inline PM M2(const G* s){return PM(s->m64);} static inline M* M3(const S* s){G* c=s->sc; return c->m64;} static inline M* M4(const S* s){M* p=s->sc->m64; return p;}
static inline M* M5(G* const& s){return s->m64;} static inline M* M6(const S& s){return s.sc->m64;}
static inline bool Is(const M* m,int t,int i,int s){return m!=0&&m->t==t&&m->id==i&&m->sub==s;} static inline bool IsR(M* const& m,int t,int i,int s){return m!=0&&m->t==t&&m->id==i&&m->sub==s;}
static inline int IsI(const M* m,int t,int i,int s){return m!=0&&m->t==t&&m->id==i&&m->sub==s;} static inline bool IsP(PM m,int t,int i,int s){return m!=0&&m->t==t&&m->id==i&&m->sub==s;}
static inline bool IsS(const S* z,int t,int i,int s){M* m=z->sc->m64; return m!=0&&m->t==t&&m->id==i&&m->sub==s;}
static inline bool IsG(const G* z,int t,int i,int s){M* m=z->m64; return m!=0&&m->t==t&&m->id==i&&m->sub==s;}
static inline bool St(const F* f,int s){return f->st==s;} static inline bool StR(F* const& f,int s){return f->st==s;} static inline int StI(const F* f){return f->st;}
static inline void Set(F* f,int v){f->m74=v;} static inline void SetR(F*& f,int v){f->m74=v;}
static inline bool Nn(const void* p){return p!=0;}
'''
def comp(bodies):
    t=H
    for i,b in enumerate(bodies):
        t+='struct S%d : S { void f(int w); };\nvoid S%d::f(int w) { M* map=sc->m64; map->t=1; e0(); %s if (map->t==2) fl=1; }\n'.replace('e0();','g2(this);')%(i,i,b)
    t=t.replace('struct S0 :','extern "C" void g2(void*);\nstruct S0 :',1)
    p='/tmp/juguete/c.cpp'; open(p,'w').write(t); o='/tmp/juguete/c.o'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**os.environ,'TRY_OUT':o,'TRY_HEAD':'9'}).stdout
    if not os.path.exists(o):
        if len(bodies)==1: return ['ERR '+re.sub(r'\s+',' ',r)[:300]]
        h=len(bodies)//2; return comp(bodies[:h])+comp(bodies[h:])
    out=[]
    for i in range(len(bodies)):
        m=re.search(r'<f__%dS%dFi>:\n(.*?)(?=\n[0-9a-f]{8} <|\Z)'%(1+len(str(i)),i),r,re.S)
        L=[re.sub(r'\s+',' ',l.split('\t',1)[1]) for l in m.group(1).split('\n') if '\t' in l and 'R_PPC' not in l]
        L=[re.sub(r'\b(b\w*) [0-9a-f]+ <f.*\+(0x[0-9a-f]+)>',r'\1',l) for l in L]
        k=[j for j,l in enumerate(L) if l=='bl' or l.startswith('bl ')][0]
        out.append(' ; '.join(L[k+1:]))
    return out
TG='lwz r3,0(0) ; cmpwi r3,0 ; beq ; lwz r0,80(r3) ; cmpwi r0,5 ; beq ; lwz r4,4312(r30) ; lwz r4,100(r4) ; cmpwi r4,0 ; beq ; lwz r0,72(r4) ; cmpwi r0,2 ; bne ; lwz r0,76(r4) ; cmpwi r0,41 ; bne ; lwz r0,80(r4) ; cmpwi r0,13 ; bne ; cmpwi r31,100 ; bne ; li r0,3 ; stw r0,116(r3) ; lwz r3,0(0) ; bl ; lwz r3,0(0) ; bl'
nr=lambda s:re.sub(r'\br(29|30|31|28)\b','rX',s)
if __name__=='__main__':
    print(comp(['if (g != 0) { if (g->st != 5) { M* c=sc->m64; if (c!=0&&c->t==2&&c->id==0x29&&c->sub==13&&w==100) g->m74=3; g->e7(); } g->b0(); }']))
