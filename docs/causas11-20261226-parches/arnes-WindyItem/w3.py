s=open('docs/causas11-20261226-parches/arnes-WindyItem/w1.py').read()
exec(s.split("INL='''")[0])
i=s.index("FN='''"); j=s.index("'''\n",i+6)+4; exec(s[i:j])
H='''
inline void L1@(register const float* s) { asm { psq_l fp1, 0(s), 0, 0 } }
inline void L2@(register const float* s) { asm { lfs fp2, 8(s) } }
inline void S1@(register float* s) { asm { psq_st fp1, 0(s), 0, 0 } }
inline void S2@(register float* s) { asm { stfs fp2, 8(s) } }
'''
# acciones: P (pos ctor), R (radio), eye: a=L1 b=L2 c=S1 d=S2 ; copia 2 normal
import itertools
vs=[]
M={'R':'float rr = self->mEF4;','P':'atn::Vector3 pos(slot.mMtx.m[0][3], slot.mMtx.m[1][3], slot.mMtx.m[2][3]);','a':'L1@(&eye.x);','b':'L2@(&eye.x);','c':'S1@(&line[0].x);','d':'S2@(&line[0].x);',
 'z':'float z = slot.mMtx.m[2][3];','y':'float y = slot.mMtx.m[1][3];','x':'float x = slot.mMtx.m[0][3];','Q':'pos.x = x; pos.y = y; pos.z = z;'}
for mode in ('P','zyxQ'):
  L=list(mode)+list('Rabcd')
  for p in itertools.permutations(L):
    q=''.join(p)
    if q.index('a')>q.index('c') or q.index('b')>q.index('d'): continue
    if mode!='P':
        if not (q.index('z')<q.index('y')<q.index('x')<q.index('Q')): continue
        if q.index('c')<q.index('x') or q.index('Q')<q.index('b'):continue
    body='atn::Vector3 line[2]; '+('atn::Vector3 pos; ' if mode!='P' else '')
    body+=' '.join(M[k] for k in q)+''' line[1] = pos;
    atn::Vector3 d = line[1] - line[0];
    float len = PSVECMag(&d);
    if (!((float)__fabs(len) < 1.1920929e-7f)) {
        line[1] -= line[0];
        PSVECNormalize(&line[1], &line[1]);
        line[1] *= len - rr;
        line[1] += line[0];
    }
    if (lbl_8087EE98->fn_8004ECC0(0, &line[0], &line[1], 0x80000010, 0, 0) == 0) count++;'''
    vs.append((q,H+FN%body))
print(len(vs))
best=[]
random.seed(2); random.shuffle(vs)
t0=time.time()
for k in range(0,len(vs),24):
    best+=gg.run(vs[k:k+24])
    if time.time()-t0>250: break
best.sort(key=lambda r:r[:2])
for x in best[:30]: print(x[0],x[1],x[2])
c={}
for e,r,n,y,t in best:
    if e==9999: continue
    k=[i for i,l in enumerate(y) if '696(' in l]
    if k: c.setdefault(' ; '.join(re.sub(r'\s+',' ',l) for l in y[k[0]:k[0]+14]),[]).append((e,r,n))
for k,v in sorted(c.items(),key=lambda t:t[1][0])[:14]: print(len(v),v[:6],'\n  ',k)
