import sys; sys.path.insert(0,'tools/decomp')
from gs import *
import itertools
u='gmk/WindyItem'; sym='fn_8043A530__Q23gmk9WindyItemFv'
b=open('src/gmk/WindyItem.cpp',encoding='latin-1').read()
i=b.index('// inferred: a ray from `eye`'); pre=b[:i]
# recorta cuerpos de metodos anteriores
import re as _re
g=open('tools/decomp/fastvar.py').read(); G_={'re':re,'K':[],'full':False}; exec(g[g.index("SK=re.compile"):g.index("base=open(")],G_); pre=G_['trim'](pre)
gg=G(u,sym,pre)
INL='''
inline atn::Vector3 Tr@(const atn::Matrix3x4& m) { return m.GetTrans_unk(); }
struct Ray@ { atn::Vector3 l[2]; Ray@() {} Ray@(const atn::Vector3& a, const atn::Vector3& b) { l[0] = a; l[1] = b; } };
inline int See@(%s) {
%s
    atn::Vector3 d = line[1] - line[0];
    float len = PSVECMag(&d);
    if (!((float)__fabs(len) < 1.1920929e-7f)) {
        line[1] -= line[0];
        PSVECNormalize(&line[1], &line[1]);
        line[1] *= len - %s;
        line[1] += line[0];
    }
    return lbl_8087EE98->fn_8004ECC0(0, &line[0], &line[1], 0x80000010, 0, 0) == 0;
}
'''
FN='''int zf@(gmk::WindyItem* self) {
    if (self->mActive <= 0 || self->mGust <= 0) return 0;
    CharaTask* player = lbl_8087F8A0 != 0 ? (CharaTask*)lbl_8087F8A0->mHead : 0;
    if (player == 0) return 0;
    atn::Vector3 eye = player->fn_801781B0();
    int count = 0;
    for (int i = 0; i < 8; i++) {
        gmk::WindySlot_unk& slot = self->mSlots[i];
        if ((slot.mState == 1 && slot.mPath.m58 < 90) || slot.mState == 2) {
            %s
        }
    }
    return count;
}
'''
A=[ # (params extra, how pos arrives (inline), call args, pre in fn)
 ('const atn::Vector3& c','c','pos','atn::Vector3 pos(slot.mMtx.m[0][3], slot.mMtx.m[1][3], slot.mMtx.m[2][3]);'),
 ('const atn::Vector3& c','c','slot.mMtx.GetTrans_unk()',''),
 ('const atn::Vector3& c','c','Tr@(slot.mMtx)',''),
 ('atn::Vector3 c','c','slot.mMtx.GetTrans_unk()',''),
 ('const atn::Matrix3x4& mm','mm.GetTrans_unk()','slot.mMtx',''),
 ('const atn::Matrix3x4& mm','Tr@(mm)','slot.mMtx',''),
 ('const atn::Matrix3x4& mm','atn::Vector3(mm.m[0][3], mm.m[1][3], mm.m[2][3])','slot.mMtx',''),
 ('gmk::WindySlot_unk& ss','ss.mMtx.GetTrans_unk()','slot',''),
 ('const gmk::WindySlot_unk* ss','ss->mMtx.GetTrans_unk()','&slot',''),
 ('const gmk::WindySlot_unk* ss','atn::Vector3(ss->mMtx.m[0][3], ss->mMtx.m[1][3], ss->mMtx.m[2][3])','&slot',''),
]
R=[('float radius','radius','self->mEF4',''),('const float& radius','radius','self->mEF4',''),('const float& radius','rr','self->mEF4','float rr = radius;'),
   ('gmk::WindyItem* w','w->mEF4','self',''),('gmk::WindyItem* w','rr','self','float rr = w->mEF4;'),('float radius','rr','self->mEF4','float rr = radius;')]
L=['atn::Vector3 line[2]; line[0] = EE; line[1] = CC;','atn::Vector3 line[2]; line[1] = CC; line[0] = EE;','atn::Vector3 line[2] = {EE, CC};',
 'atn::Vector3 line[2]; line[0].Assign_unk(EE); line[1] = CC;','atn::Vector3 line[2]; line[0] = EE; line[1].Assign_unk(CC);','atn::Vector3 line[2]; line[0].Assign_unk(EE); line[1].Assign_unk(CC);',
 'Ray@ ray(EE, CC); atn::Vector3* line = ray.l;','Ray@ ray; ray.l[0] = EE; ray.l[1] = CC; atn::Vector3* line = ray.l;', 'Ray@ ray(EE, CC); atn::Vector3 (&line)[2] = ray.l;',
 'atn::Vector3 line[2]; atn::Vector3 cc = CC; line[0] = EE; line[1] = cc;','atn::Vector3 line[2]; line[0] = EE; atn::Vector3 cc = CC; line[1] = cc;']
EE=[('const atn::Vector3& eye','eye'),('atn::Vector3 eye','eye'),('const atn::Vector3* eye','*eye')]
vs=[]
for (ai,a),(ri,r),(li,l),(ei,e) in itertools.product(enumerate(A),enumerate(R),enumerate(L),enumerate(EE)):
  for order in (0,1):
    for rp in (0,1):
        if rp and not r[3]: continue
        P=[e[0],a[0]] if not order else [a[0],e[0]]
        C_=['&eye' if ei==2 else 'eye',a[2]] if not order else [a[2],'&eye' if ei==2 else 'eye']
        body=l.replace('EE',e[1]).replace('CC',a[1])
        body=(r[3]+' '+body) if rp else body+' '+r[3]
        t=INL%(', '.join(P+[r[0]]),body,r[1])+FN%(a[3]+' if (See@(%s)) count++;'%', '.join(C_+[r[2]]))
        vs.append(('a%d r%d l%d e%d o%d p%d'%(ai,ri,li,ei,order,rp),t))
print(len(vs))
random.seed(1); random.shuffle(vs)
import collections
t0=time.time(); best=[]
for k in range(0,len(vs),24):
    best+=[(x[0],x[1],x[2],x[3] if x[0]<9999 else x[3][-300:]) for x in gg.run(vs[k:k+24])]
    if time.time()-t0>float(sys.argv[1]): print('hasta',k); break
best.sort(key=lambda r:r[:2])
for x in best[:25]: print(x[0],x[1],x[2])
e=[x for x in best if x[0]==9999]; print(len(e), e[0] if e else '')
import pickle; pickle.dump(best,open(os.environ['TMPDIR']+'/w1.pk','wb'))
