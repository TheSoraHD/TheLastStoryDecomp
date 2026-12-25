import sys; sys.path.insert(0,'/tmp/juguete'); from c1 import *
Fe=['g','F0()','FR()','FC()','F1()','F2()']
Fd=['','F* f=g;','PF f(g);','F*& f=g;','F* const& f=g;','PF f(F0());','F* f=F1();','PF f=F2();','F* f=F0();','PF f(F1());','PF f(FR());']
Me=['sc->m64','M0(sc)','M1(sc)','M2(sc)','M3(this)','M4(this)','M5(sc)','M6(*this)','Cur()','sc->Cur()','sc->CurR()','Sc()->m64','Scp()->m64','Scp()->Cur()','M0(Sc())','PG(sc)->m64']
Md=['M* c=%;','PM c(%);','const M* c=%;','M* const& c=%;','G* s=sc; M* c=s->m64;','PG s(sc); M* c=s->m64;','PG s(sc); PM c(s->m64);','G& s=*sc; M* c=s.m64;','M* c; c=%;','M* q=%; M*& c=q;']
CC=['c!=0&&c->t==2&&c->id==0x29&&c->sub==13&&w==100','Is(c,2,0x29,13)&&w==100','IsR(c,2,0x29,13)&&w==100','IsI(c,2,0x29,13)&&w==100','IsP(c,2,0x29,13)&&w==100']
CN=['IsS(this,2,0x29,13)&&w==100','IsG(sc,2,0x29,13)&&w==100','Is(%,2,0x29,13)&&w==100','IsP(%,2,0x29,13)&&w==100']
random.seed(int(sys.argv[1])); S=set()
while len(S)<int(sys.argv[2]):
    d=random.choice(Fd); inner=random.random()<.15
    def f(p=.5): return 'f' if d and random.random()<p else random.choice(Fe)
    c0=random.choice(['@!=0','@!=0','Nn(@)','@']).replace('@',f(.8))
    c1=random.choice(['@->st!=5','!St(@,5)','!StR(@,5)','StI(@)!=5']).replace('@',f(.8))
    if random.random()<.8:
        m=random.choice(Md); X=lambda: 'c' if random.random()<.6 else random.choice(Me)
        c='&&'.join([random.choice(['@!=0','Nn(@)']).replace('@',X()),X()+'->t==2',X()+'->id==0x29',X()+'->sub==13','w==100'])
    elif random.random()<.75: m=random.choice(Md); c=random.choice(CC)
    else: m=''; c=random.choice(CN)
    m=m.replace('%',random.choice(Me)); c=c.replace('%',random.choice(Me))
    st=random.choice(['@->m74=3;','@->m74=3;','Set(@,3);','SetR(FR(),3);']).replace('@',f(.7))
    S.add('%s if (%s) { if (%s) { %s if (%s) %s %s->e7(); } %s->b0(); }'%(d,c0,c1,m,c,st,random.choice(['g','F0()','FR()']),random.choice(['g','F0()','FR()'])))
R={}; V=sorted(S)
for k in range(0,len(V),25):
    for b,s in zip(V[k:k+25],comp(V[k:k+25])): R.setdefault(nr(s)[:len(nr(TG))],[]).append(b)
T=nr(TG); import difflib
A=T.split(' ; ')
def dist(k): 
    B=k.split(' ; '); return sum(a!=b for a,b in zip(A,B))+abs(len(A)-len(B))
for k in sorted(R,key=dist)[:8]: print(dist(k),len(R[k]),k if dist(k) else 'IGUAL'); print('      ','\n       '.join(R[k][:12 if dist(k)==0 else 1]))
print('err',sum(len(v) for k,v in R.items() if k.startswith('ERR')))
