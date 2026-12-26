# escalada_80061E2C.py semilla segundos: ordenes de las 16 asignaciones de DrawHelper fn_80061E2C y formas de lo demas. (causas10 qG)
import sys; SDD=sys.argv[1]; TMM=sys.argv[2]; sys.argv=['x',SDD,TMM]
import sys,random,time; SD=int(sys.argv[1]); TM=float(sys.argv[2]); sys.path.insert(0,'tools/decomp'); sys.argv=['x','1','1']
from estw import *
from harlib import cx
random.seed(SD)
u=U('atn/DrawHelper','fn_80061E2C__Q23atn10DrawHelperFfffffUiPvPviffff'); X0=V.disasm(u.T,u.sym)
B=open('src/atn/DrawHelper.cpp',encoding='latin-1').read()
i=B.index('void DrawHelper::fn_80061E2C('); j=B.index('\n}\n',i)+3; F=B[i:j]
g=open('tools/decomp/fastvar.py').read(); G={'re':re,'K':[],'full':False}; exec(g[g.index("SK=re.compile"):g.index("base=open(")],G); P=G['trim'](B[:i])
ARGS='float x, float y, float z, float w, float h, unsigned int color, void* tex0, void* tex1, int arg, float offsetX, float offsetY, float scaleX, float scaleY'
def batch(vs):
    t=P+'\n'
    for q,(n,f,h) in enumerate(vs): t+='struct Z%d : DrawHelper { void zf(%s); };\n'%(q,ARGS)+(h+f).replace('@','%d'%q).replace('DrawHelper::fn_80061E2C(','Z%d::zf('%q)+'\n'
    t+='\n} // namespace atn\n'
    open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
    r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(u.W+'/t.o'):
        if len(vs)==1: return [(9999,9999,vs[0][0],(r.stdout+r.stderr)[-500:])]
        k=len(vs)//2; return batch(vs[:k])+batch(vs[k:])
    o=V.Obj(u.W+'/t.o'); R=[]; u.T.other,o.other=o,u.T
    for q,v in enumerate(vs):
        y=V.disasm(o,[s for s in o.syms if s.startswith('zf__') and 'Z%dF'%q in s][0]); R.append((C.cnt(C.norm(X0,1,1),C.norm(y,1,1)),C.cnt(X0,y),v[0],y))
    return R
h0=F.index('    float left = x + offsetX;'); h1=F.index('    Vector2_unk corners[4]'); HEAD=F[h0:h1]
b0=F.index('    Vector3 centers[4];'); b1=F.index('    for (int j = 0; j < 4; j++) {'); BLK=F[b0:b1]
MID=F[h1:b0]; TAIL=F[b1:]
HH='''
static inline void ADS@(DrawUV2_unk& d, const DrawUV2_unk& s) { d = s; }
static inline float Clamp@_unk(float size, float lim) { float c = Abs_unk(size / 2.0f); c = (c < lim) ? c : lim; return size / Abs_unk(size) * c; }
static inline float ClampB@_unk(float size, float lim) { float c = Abs_unk(size / 2.0f); return size / Abs_unk(size) * ((c < lim) ? c : lim); }
static inline float ClampC@_unk(const float& size, const float& lim) { float c = Abs_unk(size / 2.0f); c = (c < lim) ? c : lim; return size / Abs_unk(size) * c; }
static inline float Sg@(float v) { return v / Abs_unk(v); }
static inline float ClampE@_unk(float size, float lim) { float c = Abs_unk(size / 2.0f); c = (c < lim) ? c : lim; c *= size / Abs_unk(size); return c; }
static inline float ClampF@_unk(float size, float lim) { float c = Abs_unk(size / 2.0f); c = (c < lim) ? c : lim; return Sg@(size) * c; }
static inline float ClampG@_unk(float size, float lim) { float c = Abs_unk(size / 2.0f); c = (c < lim) ? c : lim; float s = size / Abs_unk(size); return s * c; }
static inline float Min@_unk(float a, float b) { return a < b ? a : b; }
static inline float ClampD@_unk(float size, float lim) { return size / Abs_unk(size) * Min@_unk(Abs_unk(size / 2.0f), lim); }
static inline float TexW@_unk(void* t) { return (int)GXGetTexObjWidth(&((Texture_unk*)t)->mObj); }
static inline float TexH@_unk(void* t) { return (int)GXGetTexObjHeight(&((Texture_unk*)t)->mObj); }
static inline void Uvs@_unk(DrawUV2_unk* uvs, float zero, float one) { ADS@(uvs[0], DrawUV2_unk(zero, zero, one, one)); ADS@(uvs[1], DrawUV2_unk(one, zero, zero, one)); ADS@(uvs[2], DrawUV2_unk(one, one, zero, zero)); ADS@(uvs[3], DrawUV2_unk(zero, one, one, zero)); }
'''
CS=[k%i for i in range(4) for k in('c%dx','c%dy','s%dx','s%dy')]
EX={'c0x':['left + cw + 0.5f * innerW','0.5f * innerW + (left + cw)'],'c0y':['top + 0.5f * ch','0.5f * ch + top'],'c1x':['left + (width - cw) + 0.5f * cw','0.5f * cw + (left + (width - cw))'],'c1y':['top + ch + 0.5f * innerH','0.5f * innerH + (top + ch)'],
'c2x':['left + cw + 0.5f * innerW','0.5f * innerW + (left + cw)'],'c2y':['top + (height - ch) + 0.5f * ch','0.5f * ch + (top + (height - ch))'],'c3x':['left + 0.5f * cw','0.5f * cw + left'],'c3y':['top + ch + 0.5f * innerH','0.5f * innerH + (top + ch)'],
's0x':['innerW + 2.0f * (0.001f * cw)','2.0f * (0.001f * cw) + innerW','innerW + (0.001f * cw) * 2.0f'],'s1x':['innerH + 2.0f * (0.001f * ch)'],'s2x':['innerW + 2.0f * (0.001f * cw)'],'s3x':['innerH + 2.0f * (0.001f * ch)'],'s0y':['ch'],'s1y':['cw'],'s2y':['ch'],'s3y':['cw']}
ORD=[CS,[k for k in CS if k[0]=='c']+[k for k in CS if k[0]=='s'],[k for k in CS if k[0]=='s']+[k for k in CS if k[0]=='c'],[x+str(i)+a for i in range(4) for x in 'sc' for a in 'xy'],
 ['c0y','c0x','c1y','c2y','c3y','s1x','c1x','s0x','c3x','s3x','s0y','s2x','c2x','s2y','s1y','s3y'],['c0x','c0y','c1y','c2y','s1x','c1x','s0x','s0y','c3x','c3y','s1y','s2x','s2y','s3x','s3y','c2x'],None]
ORD[6]=[a_[0]+i_+c_ for a_,i_,c_ in re.findall(r'(centers|sizes)\[(\d)\]\.(\w) =',BLK)]
OX=[['s0y','c0x','c2x','s0x','s1y','c0y','s1x','c1y','c1x','c2y','c3x','c3y','s2x','s2y','s3x','s3y'],['c0x','c2x','s0x','s0y','c0y','s1x','s1y','c1y','c1x','c2y','c3x','c3y','s2x','s2y','s3x','s3y'],['c0x','c2x','c0y','s0x','s0y','c1x','c1y','s1x','s1y','c2y','c3x','c3y','s2x','s2y','s3x','s3y'],['c0x','c0y','s0x','s0y','c1x','c1y','s1x','s1y','c2x','c2y','c3x','c3y','s2x','s2y','s3x','s3y']]
V4=['left','top','width','height']; DEF={'left':('x','+','offsetX'),'top':('y','+','offsetY'),'width':('w','-','2.0f * offsetX'),'height':('h','-','2.0f * offsetY')}
def gen(base=None):
    c={}
    def ch(k,*o):
        n=len(o); v=base[k]%n if base and k in base and random.random()>.12 else (random.randrange(n) if random.random()<.6 else 0); c[k]=v; return o[v]
    dl=[];st=[]
    perm=ch('perm','ltwh','twhl','whlt','lwth','tlhw','hwtl'); nm=dict(l='left',t='top',w='width',h='height')
    for q in perm:
        v=nm[q]; a,op,b=DEF[v]; m=ch('m'+q,'init','two','alias','late','param')
        if m=='init': st.append('float %s = %s %s %s;'%(v,a,op,b))
        elif m=='two': st.append('float %s = %s; %s %s= %s;'%(v,a,v,op,b))
        elif m=='alias': st.append('float %s; float& r%s = %s; r%s = %s %s %s;'%(v,v,v,v,a,op,b))
        elif m=='late': dl.append(v); st.append('%s = %s %s %s;'%(v,a,op,b))
        else: st.append('%s %s= %s; float& %s = %s;'%(a,op,b,v,a))
    tm=ch('tex','loc','inl'); 
    if tm=='loc': st.append('float texW = (int)GXGetTexObjWidth(&((Texture_unk*)tex0)->mObj); float texH = (int)GXGetTexObjHeight(&((Texture_unk*)tex0)->mObj);'); tw,th='texW','texH'
    else: st.append('float texW = TexW@_unk(tex0); float texH = TexH@_unk(tex0);'); tw,th='texW','texH'
    cl=ch('cl','Clamp@_unk','ClampB@_unk','ClampC@_unk','ClampD@_unk','raw','ClampE@_unk','ClampF@_unk','ClampG@_unk')
    cd=ch('cd','init','late','two')
    if cl=='raw':
        st.append('float cw = Abs_unk(width / 2.0f); float limW = texW * scaleX; cw = (cw < limW) ? cw : limW; cw = width / Abs_unk(width) * cw; float ch = Abs_unk(height / 2.0f); float limH = texH * scaleY; ch = (ch < limH) ? ch : limH; ch = height / Abs_unk(height) * ch;')
    else:
        p='' if cd=='late' else 'float '
        if cd=='late': dl+=['cw','ch']
        st.append('%scw = %s(width, texW * scaleX); %sch = %s(height, texH * scaleY);'%(p,cl,p,cl))
    im=ch('im','init','late','two')
    iw=[('innerW','width','2.0f * cw'),('innerH','height','2.0f * ch')]
    if ch('io',0,1): iw.reverse()
    for v,a,b in iw:
        if im=='init': st.append('float %s = %s - %s;'%(v,a,b))
        elif im=='late': dl.append(v); st.append('%s = %s - %s;'%(v,a,b))
        else: st.append('float %s = %s; %s -= %s;'%(v,a,v,b))
    zo=ch('zo','lit','loc','cref','late','inl','one'); z,o='0.0f','1.0f'
    if zo=='loc': st.append(ch('zol','float zero = 0.0f; float one = 1.0f;','float one = 1.0f; float zero = 0.0f;')); z,o='zero','one'
    if zo=='cref': st.append(ch('zol','const float& zero = 0.0f; const float& one = 1.0f;','const float& one = 1.0f; const float& zero = 0.0f;')); z,o='zero','one'
    if zo=='late': dl+=ch('zol',['zero','one'],['one','zero']); st.append('zero = 0.0f; one = 1.0f;'); z,o='zero','one'
    if zo=='one': st.append('const float& one = 1.0f;'); o='one'
    st.append('DrawUV2_unk uvs[4];')
    uz=z if ch('uz',1,0) else '0.0f'; uo=o if ch('uo',1,0) else '1.0f'
    if zo=='inl': st.append('Uvs@_unk(uvs, 0.0f, 1.0f);')
    else: st.append('uvs[0] = DrawUV2_unk(Z, Z, O, O); uvs[1] = DrawUV2_unk(O, Z, Z, O); uvs[2] = DrawUV2_unk(O, O, Z, Z); uvs[3] = DrawUV2_unk(Z, O, O, Z);'.replace('Z',uz).replace('O',uo))
    zz=ch('z','no','late','first','two','alias')
    H=[]
    if zz=='late': st.insert(0,'depth = z;'); dl.insert(ch('zp',0,2,4)%(len(dl)+1),'depth')
    if zz=='first': H.append('float depth = z;')
    if zz=='two': st.insert(0,'float depth = 0.0f; depth += z;')
    if zz=='alias': st.insert(0,'float depth; float& rd = depth; rd = z;')
    rnd=ch('dp',0,1,2,3,4,5,6,7); dl2=dl[:]; random.Random(rnd).shuffle(dl2); dl2=dl if rnd==0 else dl2
    mid=MID
    if z!='0.0f' and ch('mz',1,0): mid=mid.replace('0.0f','zero')
    if o!='1.0f' and ch('mo',1,0): mid=mid.replace('1.0f','one')
    od=list((base or {}).get('OD') or random.choice(ORD+OX))
    for _ in range(random.choice((0,1,1,1,2)) if not (base and base.get('FIX')) else 0): od.insert(random.randrange(16),od.pop(random.randrange(16)))
    c['OD']=od[:]
    exs=[ch('x'+k,0,1,2) for k in od]; exd=dict(zip(od,exs)); CP={'c2x':('c0x','centers[0].x'),'c3y':('c1y','centers[1].y'),'s2x':('s0x','sizes[0].x'),'s3x':('s1x','sizes[1].x')}; cpd={k:(ch('cp'+k,0,1) and od.index(v[0])<od.index(k)) for k,v in CP.items()}
    bl='    Vector3 centers[4];\n    Vector3 sizes[4];\n'+''.join('%s[%s].%s = %s;\n'%({'c':'centers','s':'sizes'}[k[0]],k[1],k[2],(CP[k][1] if cpd.get(k) else EX[k][exd[k]%len(EX[k])])) for k in od)
    pre=F[:h0]; tl=TAIL
    if zz!='no': tl=tl.replace('mA0, z);','mA0, depth);')
    k=pre.index('    ComDrawWindow* cmd')
    pre=pre[:k]+''.join('    float %s;\n'%d for d in dl2)+(H[0]+'\n' if H else '')+pre[k:]
    q=mid.index('Vector2_unk corners[4]'); w_=mid.index(';',q)+1; cor=mid[q:w_]
    t='\n'.join(st)
    if ch('ca',1,0): mid=mid[:q]+mid[w_:]; t=t.replace('DrawUV2_unk uvs[4];',cor+'\nDrawUV2_unk uvs[4];')
    if ch('ads',1,0): t=re.sub(r'uvs\[(\d)\] = (DrawUV2_unk\([^;]*\));',r'ADS@(uvs[\1], \2);',t)
    return c,pre+t+'\n'+mid+bl+tl
SEED=[dict(mt=3,mh=3,im=1,uz=1,ord=4),dict(mt=3,mh=3,im=1,uo=1,ord=4,sw=2,sj0=1)]
class DD(dict):
    def __contains__(s,k): return True
    def __missing__(s,k): return 0
    def get(s,k,d=None): return dict.get(s,k,d)

BASE=dict(ml=1,mt=3,mh=3,cl=7,cd=1,im=1,z=0)
nr=lambda l:re.sub(r'\bf\d+\b','F',re.sub(r'~.*','',l))
W0=[nr(a) for a in X0[346:394]]
import difflib
def score(y):
    w=[nr(a) for a in y[346:394]]; z=sum(a!=b for a,b in zip(W0,w))
    st=[a for a in w if a.startswith('stfs')]; s0=[a for a in W0 if a.startswith('stfs')]
    return z+sum(a!=b for a,b in zip(s0,st))+C.cnt(C.norm(X0[340:400],1,1),C.norm(y[340:400],1,1))

import itertools
random.random=lambda:0.99
OFF={452:'s0y',496:'c0x',520:'c2x',448:'s0x',464:'s1y',500:'c0y',460:'s1x',512:'c1y',508:'c1x',524:'c2y',532:'c3x',536:'c3y',472:'s2x',476:'s2y',484:'s3x',488:'s3y'}
def seq(y): return [OFF[int(m.group(1))] for a in y[340:400] for m in [re.search(r'stfs f\d+,(\d+)\(r1\)',a)] if m and int(m.group(1)) in OFF]
nr=lambda l:re.sub(r'\bf\d+\b','F',re.sub(r'~.*','',l))

random.random=__import__('_random').Random(int(SDD)).random
O=seq(X0); pos={k:i for i,k in enumerate(O)}
def inv(q): p=[pos[k] for k in q]; return sum(1 for a in range(len(p)) for b in range(a) if p[a]<p[b])+20*(16-len(q))
pool=[];seen=set();t0=time.time();N=0
start=[['s0x', 's1x', 's0y', 'c1y', 'c0x', 'c2x', 'c1x', 'c2y', 'c0y', 'c3x', 'c3y', 's1y', 's2x', 's2y', 's3x', 's3y'], ['s0x', 's1x', 's0y', 'c2y', 'c0x', 'c2x', 'c1x', 'c1y', 'c0y', 'c3x', 'c3y', 's1y', 's2x', 's2y', 's3x', 's3y'], ['c0y', 'c0x', 's0y', 'c2x', 'c1x', 's0x', 'c1y', 'c2y', 's1x', 'c3x', 'c3y', 's1y', 's2x', 's2y', 's3x', 's3y'], ['c1x', 'c0y', 's0y', 'c2y', 'c0x', 'c2x', 'c1y', 's1x', 's0x', 'c3x', 'c3y', 's1y', 's2x', 's2y', 's3x', 's3y'], ['c0x', 'c2x', 's0x', 's0y', 's1y', 'c0y', 's1x', 'c1y', 'c1x', 'c2y', 'c3x', 'c3y', 's2x', 's2y', 's3x', 's3y'], ['s0x', 'c0x', 'c2x', 's0y', 'c0y', 's1x', 's1y', 'c1y', 'c1x', 'c2y', 'c3x', 'c3y', 's2x', 's2y', 's3x', 's3y'], ['c0x', 'c0y', 's0x', 's0y', 'c1x', 'c1y', 's1x', 's1y', 'c2x', 'c2y', 's2x', 's2y', 'c3x', 'c3y', 's3x', 's3y'], ['c0x', 'c0y', 'c1x', 'c1y', 'c2x', 'c2y', 'c3x', 'c3y', 's0x', 's0y', 's1x', 's1y', 's2x', 's2y', 's3x', 's3y']]
def fx(b):
    r0=random.random; random.random=lambda:0.99
    try: return gen(DD(b))
    finally: random.random=r0
while time.time()-t0<TM:
    vs=[];cs=[]
    while len(vs)<8:
        if start: b=dict(BASE,z=2,OD=start.pop(),FIX=1)
        elif not pool: break
        else:
            b=dict(random.choice(pool[:18])[2]); o=list(b['OD'])
            for _ in range(random.choice((1,1,2,2,3,4))): i=random.randrange(16); v=o.pop(i); o.insert(max(0,min(15,i+random.choice((-8,-5,-4,-3,-2,-1,1,2,3,4,5,8)))),v)
            b['OD']=o; b['FIX']=1
            for k in random.sample(sorted(q_ for q_ in b if (q_[0]=='x' or q_[:2]=='cp')),random.choice((0,0,0,1))): b[k]=random.randrange(3)
            pass
        c,t=fx(b)
        if t in seen: continue
        seen.add(t); vs.append(('v',t,HH)); cs.append(dict(c))
    if not vs: break
    for r,c in zip(batch(vs),cs):
        N+=1
        if r[0]==9999: continue
        pool.append((1.5*r[0]+.5*sum(nr(a)!=nr(b) for a,b in zip(X0[346:394],r[3][346:394]))+r[1],(inv(seq(r[3])),)+r[:2],c,r[3]))
    pool.sort(key=lambda p:p[0]); pool=pool[:200]
    if pool[0][1][2]==0: break
print(N)
for k in range(1,3):
    print('--',pool[k][1],' '.join(pool[k][2]['OD'])); [print('   ',a[:32],'|',b_[:32]) for a,b_ in zip(X0[346:394],pool[k][3][346:394]) if nr(a)!=nr(b_)]
for p in pool[:4]: print(round(p[0],1),p[1],' '.join('%s%s'%z for z in p[2].items() if z[1]))
print(cx(X0,pool[0][3])[:900])
for a,b in zip(X0[346:394],pool[0][3][346:394]):
    if nr(a)!=nr(b): print('%-32s %s'%(a[:32],b[:32]))
c,t=fx(dict(pool[0][2],FIX=1)); open('/tmp/dhfin%s.cpp'%SDD,'w').write(t)
