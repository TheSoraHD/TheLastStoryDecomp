import subprocess,re,sys,os,random,itertools
W='/tmp/juguete'
H='''
typedef unsigned int u32; typedef unsigned short u16;
struct O { u32 c; u16 n; u16 a; u32 b; u32 C() const {return c;} }; struct N8 { u32 c; u16 n; u16 a; }; struct It { u32 c; u32 n; u16 a; u16 p; u32 b; };
struct Inv { It* f(u32); }; struct FA { O m[0x400]; O& operator[](int i){return m[i];} const O& operator[](int i) const {return m[i];} const O& At(u32 i) const {return m[i];} };
struct S { O m0[2048]; O pad; char q[24820-2049*12]; union { N8 it[0x600]; O od[0x400]; FA fa; }; void f(); void g(); };
static inline const O* AtP(const O* p,int i){return p+i;} static inline const O* AtI(const O* p,int i){return &p[i];} static inline const O& AtR(const O* p,int i){return p[i];}
static inline const O* It0(const S* s){return (const O*)s->it;} static inline const O* It1(const S* s){const O* p=(const O*)s->it; return p;} static inline const O* Ati(int i,const O* p){return &p[i];} static inline const O* Ats(const S* s,int i){return (const O*)s->it+i;}
static inline u32 Cd(const O* p,int i){return p[i].c;} static inline u32 Cd2(int i,const O* p){return p[i].c;} static inline u32 Cd3(const S* s,int i){return ((const O*)s->it)[i].c;} static inline u32 Cdr(const O& o){return o.c;} static inline u32 Cdu(const O* p,u32 i){return p[i].c;} static inline u32 CdV(const O* p,u32 o){return *(const u32*)((const char*)p+o);}
'''
def comp(bs):
    t=H
    for i,(d,o,c,r) in enumerate(bs):
        t+='struct S%d : S { void f(Inv*); };\nvoid S%d::f(Inv* inv) { for (int i = 0; i < 0x500; i++) { if (i < 0x400) { %s It* item = inv->f(%s); if (item != 0) { item->n = %s->n; item->a = %s->a; item->b = %s->b; } } else { const O* old = &m0[i - 0x400]; It* item = inv->f(old->c); if (item != 0) { item->n = old->n; item->a = old->a; item->b = old->b; } } } }\n'%(i,i,o+' '+d,c,r,r,r)
    p=W+'/k.cpp'; o=W+'/k.o'; open(p,'w').write(t)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**os.environ,'TRY_OUT':o,'TRY_HEAD':'9'}).stdout
    if not os.path.exists(o):
        if len(bs)==1: return ['ERR '+r[-300:]]
        h=len(bs)//2; return comp(bs[:h])+comp(bs[h:])
    out=[]
    for i in range(len(bs)):
        m=re.search(r'<f__%dS%dFP3Inv>:\n(.*?)(?=\n[0-9a-f]{8} <|\Z)'%(1+len(str(i)),i),r,re.S)
        L=[re.sub(r'\s+',' ',l.split('\t',1)[1]).strip() for l in m.group(1).split('\n') if '\t' in l and 'R_PPC' not in l]
        k=[j for j,l in enumerate(L) if l.startswith('cmpwi r')][0]
        out.append('; '.join(L[k+2:k+8]))
    return out
if __name__=='__main__':
    D=['','const O* it = (const O*)this->it;','const O* it = It0(this);','const O* it = It1(this);','const O* it = od;','const O* const& it = (const O*)this->it;','const FA& it = fa;','int o = i * 12;','u32 o = i * 12; const O* it = (const O*)this->it;']
    B=['it','od','((const O*)this->it)','It0(this)','It1(this)','fa.m','fa']
    X=['&@[i]','@ + i','AtP(@,i)','AtI(@,i)','&AtR(@,i)','Ati(i,@)','&@[(u32)i]','&i[@]','(const O*)((const char*)@ + i * 12)','(const O*)(i * 12 + (const char*)@)','(const O*)(i * 12 + (u32)@)']
    C=['old->c','@[i].c','(@ + i)->c','Cd(@,i)','Cd2(i,@)','Cd3(this,i)','Cdr(@[i])','Cdu(@,i)','CdV(@,i * 12)','@[(u32)i].c','i[@].c','*(const u32*)(i * 12 + (u32)@)','*(const u32*)((const char*)@ + i * 12)','AtP(@,i)->c','old->C()','@[i].C()']
    r=random.Random(int(sys.argv[1])); V=set()
    while len(V)<int(sys.argv[2]):
        d=r.choice(D); bb=lambda: 'it' if ' it =' in d and r.random()<.6 else r.choice(B[1:])
        x=r.choice(X).replace('@',bb()); 
        cc=r.choice(C).replace('@',bb())
        ty=r.choice(['const O* old = %s;']*3+['const O& old_ = *(%s); const O* old = &old_;'])
        rd='old' if r.random()<.8 else '(&%s[i])'%bb()
        V.add(('' if 0 else (ty%x),d,cc,rd))
    V=sorted(V); T={}
    for k in range(0,len(V),40):
        for v,s in zip(V[k:k+40],comp(V[k:k+40])): T.setdefault(s,[]).append(v)
    for s in sorted(T,key=lambda s:(not re.search(r'addi r0,r\d+,24820.*lwzx r4,r\d+,r0; add r\d+,r0,r\d+',s),not 'addi r0' in s,-len(T[s])))[:12]: print(len(T[s]),s,'\n      ',T[s][0])
