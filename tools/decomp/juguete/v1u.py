import sys; sys.path.insert(0,'/tmp/juguete'); import rs,re,os,subprocess,random
from rs import *
import difflib
T='''lwz r0,16; lwz r6,24; slwi r0,r0,2; add r5,r6,r0; cmplw r6,r5; beq; addi r4,r6,4; b; lwz r3,0(r6); lwz r0,0(r4); cmplw r3,r0; bne; b; mr r6,r4; addi r4,r4,4; cmplw r4,r5; bne; mr r6,r5; cmplw r6,r5; beq; addi r4,r6,8; b; lwz r3,0(r6); lwz r0,0(r4); cmplw r3,r0; beq; lwz r0,0(r4); stwu r0,4(r6); addi r4,r4,4; cmplw r4,r5; bne; addi r6,r6,4; lwz r3,16; lwz r0,24; slwi r3,r3,2; add r3,r0,r3; cmplw r6,r3; beq; subf r0,r0,r6; subf r4,r6,r3; srawi r0,r0,2; addze r3,r0; srawi r0,r4,2; addze r7,r0; slwi r4,r3,2; slwi r5,r7,2; b; lwz r6,24; add r0,r4,r5; addi r3,r3,1; lwzx r0,r6,r0; stwx r0,r6,r4; addi r4,r4,4; lwz r0,16; subf r0,r7,r0; cmplw r3,r0; blt; stw r0,16'''.split('; ')
TT="""
$H
static inline void U#(V& v) {
$U
}
struct S# { int a[4]; V m; int z; V m2; V m3; int st; void f(); };
void S#::f() { switch (st) { case 1: { MM* mp = gm(); if (mp != 0 && mp->mem != 0) { for (int i=0; mp->mem[i] >= 0; i++) { int c = mp->mem[i]; if (c >= 199900 && mp->mem[i] <= 199999) { c = foo(c % 100); }
 for (Q* q=gq;q!=0;q=q->n) if (c==q->a) q->mm(&m,&m2); }
 int l1; sorty(m.mData, m.mData + m.mSize, l1); U#(m); int l2; sorty(m2.mData, m2.mData + m2.mSize, l2); U#(m2); if (m.mSize != 0) foo2(m.mData, m.mSize); } break; } case 2: foo2(m.mData, z); break; case 3: st = 4; break; case 9: { st = 0; z = 0; {DD} m3.mCap = 0; {WW} m.clear(); m2.clear(); st = 1; break; } } }
"""
HX="""struct MM { char x[184]; int* mem; }; extern "C" MM* gm(); extern "C" int foo(int); extern "C" void foo2(u32*,u32); extern "C" void sorty(u32*, u32*, int&);
struct Q { int a,b,c,d,e; Q* n; void mm(V*,void*); }; extern "C" Q* gq; struct WP { int id; int a[9]; }; struct WA { int mS; WP* mD; u32 size() const {return mS;} };
struct In { ~In(); int x[1200]; }; struct El { ~El(); int x[10]; }; struct Sub { ~Sub(){} int q[1140]; El e[28]; }; struct GG { int z[0x67]; El r[7]; char pad[90000]; Sub s; ~GG(){} }; extern "C" GG* gg; extern "C" WA wa;
static inline WP* FWP(Q* q,int id){ for (u32 i=0;i<((WA*)q)->size();i++) if (id == ((WA*)q)->mD[i].id) return &((WA*)q)->mD[i]; return 0; }
"""
DEL="delete gg; gg = 0;"
WAR="if (z != 0 && gq != 0) { WP* w = FWP(gq, 9020); if (w != 0) { gq->a = w->a[3]; foo(w->a[1]); } }"
def comp2(bodies,H2=''):
    t=HH+HX+H2
    for i,b in enumerate(bodies):
        h,u=b
        t+=TT.replace('{DD}',DEL).replace('{WW}',WAR).replace('$H',h.replace('@',str(i))).replace('$U',u.replace('@',str(i))).replace('#',str(i))
    p='/tmp/juguete/u.cpp'; open(p,'w').write(t); o='/tmp/juguete/u.o'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**os.environ,'TRY_OUT':o,'TRY_HEAD':'9'}).stdout
    if not os.path.exists(o):
        if len(bodies)==1: return [['ERR',re.sub(r'\s+',' ',r)[:300]]]
        h=len(bodies)//2; return comp2(bodies[:h],H2)+comp2(bodies[h:],H2)
    out=[]
    for i in range(len(bodies)):
        m=re.search(r'<f__%dS%dFv>:\n(.*?)(?=\n[0-9a-f]{8} <|\Z)'%(1+len(str(i)),i),r,re.S)
        Z=m.group(1).split('\n'); R0=[(Z[q+1] if q+1<len(Z) and 'R_PPC' in Z[q+1] else '') for q in range(len(Z)) if '\t' in Z[q] and 'R_PPC' not in Z[q]]
        L=[re.sub(r'\s+',' ',l.split('\t',1)[1]).strip() for l in m.group(1).split('\n') if '\t' in l and 'R_PPC' not in l]
        L=[re.sub(r'^(b\w*?)[+-]? [0-9a-f]+ <.*',r'\1',l) for l in L]
        L=[re.sub(r'(16|24)\((?:r31|r30|r29|r28)\)$',r'\1',l) for l in L]
        k=[j for j,l in enumerate(L) if l=='bl' and re.search("sorty",R0[j])][0]
        L=L[k+1:]
        e=[j for j,l in enumerate(L) if re.match('stw r.*,16$',l)]
        out.append(L[:e[0]+1] if e else L[:60])
    return out
def dist(L):
    if L[0]=='ERR': return 999,999
    n=lambda l:re.sub(r'r\d+','r',l)
    a=[n(x) for x in T]; b=[n(x) for x in L]; e=0; r=0
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if g=='equal': r+=sum(T[i1+k]!=L[j1+k] for k in range(i2-i1))
        else: e+=max(i2-i1,j2-j1)
    return e,r
def show(vs,H2='',top=10,n=20):
    R=[]
    for k in range(0,len(vs),n):
        for v,L in zip(vs[k:k+n],comp2(vs[k:k+n],H2)): R.append((dist(L),v,L))
    R.sort(key=lambda r:r[0]); 
    for r in R[:top]: print(r[0],r[1][0][:700],'##',r[1][1]); 
    if R[0][0][0]==999: print(R[0][2])
    return R
BASE='''static inline void E@(V& v, int index, const int& count) { for (u32 i = index; i < v.mSize - count; i++) v.mData[i] = v.mData[i + count]; v.mSize = v.mSize - count; }
static inline void ET@(V& v, u32* a, u32* b) { E@(v, a - v.mData, b - a); }'''
if __name__=='__main__':
    R=show([(BASE,a.B+'K e(Bg(v)+v.mSize); if (Ne(it,e)) ET@(v,it,v.mData+v.mSize);')])
    print('; '.join(R[0][2]))
