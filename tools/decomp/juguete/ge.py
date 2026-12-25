import os,sys; sys.path.insert(0,'tools/decomp')
from harfn import *
import random,collections
SIG='atn::Vector3* target, atn::Vector3* target2) {'
x=X('game/GameCamera_unk','fn_8038E9B0','void GameCamera::fn_8038E9B0(const CharaTask* chara, GameCameraParam_unk* param, atn::Vector3* pos,','\n}\n','GameCamera',args='const CharaTask*, GameCameraParam_unk*, atn::Vector3*, atn::Vector3*, const atn::Vector3*')
x.F=x.F.replace(SIG,SIG.replace(', atn::V',', const atn::V'))
i=x.F.index('    if (!ceiling) {'); j1=x.F.index('            atn::Vector3 hit = result.m10 - dir'); k=x.F.index('        float radius',j1); l=x.F.index('        for (int i = 0; i < 2'); 
A0=x.F[i:j1]; B0=x.F[k:l]
V='const atn::Vector3&'
H='''typedef atn::Vector3 V3@;
static inline V3@ Up@(const V3@& p, float h) { V3@ r = p; r.y += h; return r; }
static inline V3@ Up2@(const V3@* p, float h) { V3@ r(*p); r.y += h; return r; }
static inline V3@ UpC@(const V3@& p, float h) { return V3@(p.x, p.y + h, p.z); }
static inline V3@ AtY@(const V3@& p, float y) { V3@ r = p; r.y = y; return r; }
static inline void AddY@(V3@& p, float h) { p.y += h; }
static inline void AddYp@(V3@* p, float h) { p->y += h; }
static inline void SetY@(V3@& p, float y) { p.y = y; }
static inline void CpUp@(V3@& d, const V3@& s, float h) { d = s; d.y += h; }
static inline void CpY@(V3@& d, const V3@& s, float y) { d = s; d.y = y; }
static inline void CpY2@(V3@& d, const V3@& s, const V3@& y) { d = s; d.y = y.y; }
static inline float YOf@(const V3@& p) { return p.y; }
static inline float YOfP@(const V3@* p) { return p->y; }
static inline float Rad@(const GameConfig_unk* c) { return c->m08C; }
static inline const float& RadR@(const GameConfig_unk* c) { return c->m08C; }
static inline V3@ Dir@(const V3@& a, const V3@& b) { V3@ d = a - b; PSVECNormalize(&d, &d); return d; }
static inline V3@ Sub@(const V3@& a, const V3@& b) { return a - b; }
static inline void Along@(V3@& p, const V3@& d, float r) { p += d * r; }
static inline V3@ Of@(const V3@& p) { return p; }
static inline V3@ OfP@(const V3@* p) { return *p; }
'''
class Rec:
    def __init__(s,g,R): s.g=g; s.R=R; s.u={}
    def __call__(s,n,l):
        if n not in s.g: s.g[n]=s.R.random()
        s.u[n]=s.g[n]; return l[int(s.g[n]*len(l))]
def block(c,p,h):
    """p: prefijo de clave; h: altura '30.0f' o 'radius'"""
    P={'c':'atn::ColliResult_unk result;\n'}
    r=c(p+'rad',['float radius = lbl_8087F0A8->m08C;','float radius = lbl_8087F0A8->m08C;','float radius = Rad@(lbl_8087F0A8);','const float& radius = lbl_8087F0A8->m08C;','const float radius = lbl_8087F0A8->m08C;'])
    top=''
    if h!='radius': top=c(p+'top',['float top = 50.0f + pos->y;','float top = pos->y + 50.0f;','float top = 50.0f + YOfP@(pos);','float top = YOf@(*pos) + 50.0f;'])
    s1=c(p+'t2',['*target2','*target2','Of@(*target2)','OfP@(target2)']); s2=c(p+'ps',['*pos','*pos','Of@(*pos)','OfP@(pos)'])
    dec=c(p+'dec',[0,0,1,2])   # 0 con valor, 1 sin valor arriba from,to ; 2 sin valor to,from
    fm=c(p+'fm',list(range(9))); tm=c(p+'tm',list(range(7)))
    F=lambda d:('atn::Vector3 from' if d==0 else 'from'); T=lambda d:('atn::Vector3 to' if d==0 else 'to')
    f0=F(dec); t0=T(dec)
    fr={0:['%s = %s;'%(f0,s1),'from.y += %s;'%h],1:['%s = Up@(%s, %s);'%(f0,s1,h)],2:['%s = Up2@(target2, %s);'%(f0,h)],3:['%s = %s;'%(f0,s1),'AddY@(from, %s);'%h],4:['%s = %s;'%(f0,s1),'from.y = from.y + %s;'%h],5:['%s = %s;'%(f0,s1),'float y = from.y + %s; from.y = y;'%h],6:['%s = %s;'%(f0,s1),'from.y = target2->y + %s;'%h],7:(['atn::Vector3 from;'] if dec==0 else [])+['CpUp@(from, %s, %s);'%(s1,h)],8:['%s = %s;'%(f0,s1),'AddYp@(&from, %s);'%h]}[fm]
    fy=c(p+'fy',['from.y','from.y','YOf@(from)','YOfP@(&from)']); fy='y' if fm==5 and c(p+'fy5',[0,1]) else fy
    to={0:['%s = %s;'%(t0,s2),'to.y = %s;'%fy],1:['%s = AtY@(%s, %s);'%(t0,s2,fy)],2:['%s = %s;'%(t0,s2),'SetY@(to, %s);'%fy],3:(['atn::Vector3 to;'] if dec==0 else [])+['CpY@(to, %s, %s);'%(s2,fy)],4:(['atn::Vector3 to;'] if dec==0 else [])+['CpY2@(to, %s, from);'%s2],5:['%s = %s;'%(t0,s2),'to.y = %s;'%fy],6:['%s = %s;'%(t0,s2),'to.y = %s;'%fy]}[tm]
    dcl={0:'',1:'atn::Vector3 from;\natn::Vector3 to;\n',2:'atn::Vector3 to;\natn::Vector3 from;\n'}[dec]
    o=c(p+'ord',[0,0,1,2])
    if o==0: body=fr+to
    elif o==1 and len(fr)>1 and len(to)>1: body=fr[:1]+to[:1]+fr[1:]+to[1:]
    elif o==2 and len(to)>1 and len(fr)>1: body=to[:1]+fr+to[1:]
    else: body=fr+to
    d=c(p+'dir',['atn::Vector3 dir = to - from;\nPSVECNormalize(&dir, &dir);','atn::Vector3 dir = to - from;\nPSVECNormalize(&dir, &dir);','atn::Vector3 dir = Dir@(to, from);','atn::Vector3 dir = Sub@(to, from);\nPSVECNormalize(&dir, &dir);','atn::Vector3 dir;\ndir = to - from;\nPSVECNormalize(&dir, &dir);'])
    al=c(p+'al',['to += dir * radius;','to += dir * radius;','to = to + dir * radius;','Along@(to, dir, radius);'])
    res='atn::ColliResult_unk result;'
    L=[r]
    if h!='radius':
        w=c(p+'tw',[0,1,2,3,4])
        if w==0: L+=[top,res]
        elif w==1: L+=[res,top]
        elif w==2: L=[top]+L+[res]
        elif w==3: L=[res]+L+[top]
        else: L+=[res]; body=body[:1]+[top]+body[1:]
        if c(p+'rw',[0,0,0,1]): body.append(L.pop(L.index(r))) 
    else:
        sn=c('sn',['atn::Vector3 seen = *target;','atn::Vector3 seen(*target);','atn::Vector3 seen = Of@(*target);']); w=c(p+'tw',[0,1,2,3])
        if w==0: L+=[res,sn]
        elif w==1: L+=[sn,res]
        elif w==2: L=[res]+L+[sn]
        else: L+=[res]; dcl=dcl+sn+'\n'; 
    return '\n'.join(L)+'\n'+dcl+'\n'.join(body)+'\n'+d+'\n'+al+'\n'
def make(g,R):
    c=Rec(dict(g),R)
    a='    if (!ceiling) {\n'+block(c,'a','30.0f')+A0[A0.index('        if (lbl_8087EE98'):]
    b=block(c,'b','radius')
    return c.u,a,b
if __name__=='__main__':
    R=random.Random(int(sys.argv[1])); t=time.time(); r=x.batch([('b',[],'')]); print('base',r[0][:2],r[0][3] if r[0][0]==9999 else len(r[0][3]),flush=True)
    pool=[]; seen=set(); n=0
    while time.time()-t<float(sys.argv[2]):
        gs=[]
        for _ in range(16):
            if len(pool)<16 or R.random()<.12: g={}
            else:
                g=dict(R.choice(pool[:14])[1])
                for q in R.sample(sorted(g),R.choice([1,1,2,3,4])): del g[q]
                if R.random()<.35:
                    h=R.choice(pool[:14])[1]; s=R.choice('ab')
                    for q in h:
                        if q[0]==s: g[q]=h[q]
            u,a,b=make(g,R)
            if (a,b) in seen: continue
            seen.add((a,b)); gs.append((u,a,b))
        if not gs: continue
        n+=len(gs)
        for z in x.batch([(str(q),[(A0,a),(B0,b)],H) for q,(u,a,b) in enumerate(gs)],16):
            u,a,b=gs[int(z[2])]; pool.append((z[0]*8+z[1] if z[0]<9999 else 99999,u,a,b,z[:2],z[3] if z[0]==9999 else ''))
        pool.sort(key=lambda p:p[0]); q=[]; ct=collections.Counter()
        for p in pool:
            ct[p[0]]+=1
            if ct[p[0]]<=3: q.append(p)
        pool=q[:60]
        if pool[0][0]==0: break
    print(n,round(time.time()-t),[p[4] for p in pool[:12]]); e=[p for p in pool if p[0]==99999]; print('ERR',e[0][5] if e else '')
    for p in pool[:2]: print(p[4]); print(p[2]); print('--'); print(p[3])
    import pickle; pickle.dump(pool,open('/tmp/juguete/ge%s.pkl'%sys.argv[1],'wb'))
