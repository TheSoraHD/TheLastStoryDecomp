import sys; sys.path.insert(0,'/tmp/juguete'); from u1 import *
import time
r=random.Random(int(sys.argv[1])); tl=float(sys.argv[2])
def one():
    c=r.choice
    # erase por indice
    it=c(['int','int','u32']); ct=c(['int','const int&','const int&','u32','const u32&','N'])
    m=c(['v.mSize - count','v.mSize - count','v.size() - count','(v.mSize - count)'])
    lp=c(['for (u32 i = index; i < %s; i++)','for (u32 i = index; i < %s; ++i)','for (int i = index; (u32)i < %s; i++)','for (; (u32)index < %s; index++)','for (Ix i(index); (u32)i.n < %s; i.n++)','for (Ix i(index); (u32)i.n < %s; i.n++)'])%m
    ix='index' if 'index++' in lp else 'i.n' if 'i.n' in lp else 'i'
    if ix=='index' : it=c(['int','u32'])
    bd=c(['v.mData[$] = v.mData[$ + count];','*v.at($) = *v.at($ + count);','u32 x = v.mData[$ + count]; v.mData[$] = x;','v.mData[$] = v.mData[count + $];','*(v.mData + $) = *(v.mData + $ + count);']).replace('$',ix)
    en=c(['v.mSize = v.mSize - count;','v.mSize -= count;','v.mSize = v.size() - count;'])
    h='static inline void E@(V& v, %s index, %s count) { %s { %s } %s }\n'%(it,ct,lp,bd,en)
    D=lambda:c(['v.mData','v.mData','Bg(v)','v.begin()','BgL(v)'])
    EE=lambda:c(['%s + v.mSize'%D(),'v.mData + v.mSize','v.end()','%s + v.size()'%D(),'EnR(v.mData,v.mSize)','EnL2(v)'])
    # erase por punteros
    et=r.randrange(7); pt=c(['u32*','u32*','K','K2','u32* const&'])
    if et==0: h+='static inline void ET@(V& v, %s a, %s b) { E@(v, a - %s, b - a); }\n'%(pt,pt,D())
    elif et==1: h+='static inline void ET@(V& v, %s a, %s b) { int n = b - a; E@(v, a - %s, n); }\n'%(pt,pt,D())
    elif et==2: h+='static inline void ET@(V& v, %s a, %s b) { int k = a - %s; E@(v, k, b - a); }\n'%(pt,pt,D())
    elif et==3: h+='static inline void ET@(V& v, %s a, %s b) { int k = a - %s; int n = b - a; E@(v, k, n); }\n'%(pt,pt,D())
    elif et==4: h+='static inline void ET@(V& v, %s a, %s b) { E@(v, %s(a, %s), %s); }\n'%(pt,pt,c(['Df','Dv']),D(),c(['Df(b, a)','Dv(b, a)','b - a']))
    elif et==5: h+='static inline void ET@(V& v, %s a, %s b) { if (a != b) E@(v, a - %s, b - a); }\n'%(pt,pt,D())
    else: h+='static inline void ET@(V& v, %s a, %s b) { int n = b - a; int k = a - %s; E@(v, k, n); }\n'%(pt,pt,D())
    u=r.randrange(6)
    if u<=2: pre=a.B if r.random()<.6 else a.B.replace('v.mData + v.mSize',EE()).replace('Adj(v.mData',"Adj("+D())
    elif u==3: pre='u32* it = Uniq(%s, %s);\n'%(D(),EE())
    elif u==4: pre='u32* it; Pre(v, it);\n'
    else: pre='K it(Uniq(%s, %s));\n'%(D(),EE())
    d=c(['','','u32* d = %s; '%D(),'K d(%s); '%D()])
    ek=c(['K','K','u32*','K2'])
    e=EE()
    if d and r.random()<.6: e='d + v.mSize'
    ed='u32* e = %s; '%e if ek=='u32*' else '%s e(%s); '%(ek,e)
    s=c(['it','it','it','K2(it)']); s2=c(['e',EE(),EE()])
    cd=c(['Ne(it,e)','NeR(it,e)','it != e','K2(it) != e','Ne(it,%s)'%EE()])
    if r.random()<.12: body='ET@(v,%s,%s);'%(s,s2)
    elif r.random()<.2 : body='if (%s) E@(v, it - %s, %s - it);'%(cd,'d' if d else D(),s2 if s2=='e' else '('+s2+')')
    else: body='if (%s) ET@(v,%s,%s);'%(cd,s,s2)
    return h,pre+d+ed+body
if __name__=='__main__':
    t=time.time(); best={}; n=0
    while time.time()-t<tl:
        vs=[one() for _ in range(25)]; n+=25
        for v,L in zip(vs,comp2(vs)):
            if L: best.setdefault(dist(L),[]).append(v)
    print(n)
    for k in sorted(best,key=lambda k:(k[0]*8+k[1]))[:7]: 
        print(k,len(best[k]))
        for v in best[k][:3]: print('   ',v[0].replace('\n','\n    '),v[1].replace('\n',' '))
