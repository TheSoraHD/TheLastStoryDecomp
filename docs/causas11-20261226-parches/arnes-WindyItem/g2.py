exec(open('docs/causas11-20261226-parches/arnes-WindyItem/w1.py').read().split("INL='''")[0])
import collections,pickle
H='''
#include "math/VecAssign_unk.h"
inline void CpA@(atn::Vector3& d, const atn::Vector3& s) { d = s; }
inline void CpB@(atn::Vector3* d, const atn::Vector3* s) { *d = *s; }
inline void CpC@(atn::Vector3& d, const atn::Vector3& s) { d.Assign_unk(s); }
inline void CpD@(atn::Vector3& d, atn::Vector3 s) { d = s; }
inline void CpE@(atn::Vector3& d, const atn::Vector3& s) { CpA@(d, s); }
inline const atn::Vector3& Rf@(const atn::Vector3& s) { return s; }
inline atn::Vector3 Vl@(const atn::Vector3& s) { return s; }
inline atn::Vector3 Tr@(const atn::Matrix3x4& m) { return m.GetTrans_unk(); }
inline atn::Vector3 Tq@(const atn::Matrix3x4& m) { atn::Vector3 v; v.x = m.m[0][3]; v.y = m.m[1][3]; v.z = m.m[2][3]; return v; }
inline atn::Vector3 Tw@(const atn::Matrix3x4& m) { atn::Vector3 v(m.m[0][3], m.m[1][3], m.m[2][3]); return v; }
inline float RadOf@(const gmk::WindyItem* w) { return w->mEF4; }
inline atn::Vector3 Sub@(const atn::Vector3& a, const atn::Vector3& b) { return a - b; }
struct Ray@ { atn::Vector3 a; atn::Vector3 b; Ray@() {} Ray@(const atn::Vector3& p, const atn::Vector3& q) : a(p), b(q) {} };
struct Rax@ { atn::Vector3 a; atn::Vector3 b; Rax@() {} Rax@(const atn::Vector3& p, const atn::Vector3& q) { a = p; b = q; } };
struct Ray2@ { atn::Vector3 l[2]; Ray2@() {} Ray2@(const atn::Vector3& p, const atn::Vector3& q) { l[0] = p; l[1] = q; } };
struct Ray3@ { atn::Vector3 l[2]; void Set(const atn::Vector3& p, const atn::Vector3& q) { l[0] = p; l[1] = q; } };
'''
POS=['atn::Vector3 pos(slot.mMtx.m[0][3], slot.mMtx.m[1][3], slot.mMtx.m[2][3]);','atn::Vector3 pos = slot.mMtx.GetTrans_unk();','atn::Vector3 pos; pos = slot.mMtx.GetTrans_unk();',
 'atn::Vector3 pos; pos.x = slot.mMtx.m[0][3]; pos.y = slot.mMtx.m[1][3]; pos.z = slot.mMtx.m[2][3];','atn::Vector3 pos; pos.z = slot.mMtx.m[2][3]; pos.y = slot.mMtx.m[1][3]; pos.x = slot.mMtx.m[0][3];',
 'atn::Vector3 pos; pos.Set_unk(slot.mMtx.m[0][3], slot.mMtx.m[1][3], slot.mMtx.m[2][3]);','atn::Vector3 pos = Tq@(slot.mMtx);','atn::Vector3 pos = Tw@(slot.mMtx);','const atn::Vector3& pos = slot.mMtx.GetTrans_unk();','const atn::Vector3& pos = Tr@(slot.mMtx);',
 'float z = slot.mMtx.m[2][3]; float y = slot.mMtx.m[1][3]; float x = slot.mMtx.m[0][3]; atn::Vector3 pos(x, y, z);','float x = slot.mMtx.m[0][3]; float y = slot.mMtx.m[1][3]; float z = slot.mMtx.m[2][3]; atn::Vector3 pos(x, y, z);',
 '#slot.mMtx.GetTrans_unk()','#Tr@(slot.mMtx)','#Tq@(slot.mMtx)','#atn::Vector3(slot.mMtx.m[0][3], slot.mMtx.m[1][3], slot.mMtx.m[2][3])','#Vl@(slot.mMtx.GetTrans_unk())',
 'atn::Matrix3x4& mm = slot.mMtx; atn::Vector3 pos(mm.m[0][3], mm.m[1][3], mm.m[2][3]);','const atn::Vector3 pos(slot.mMtx.m[0][3], slot.mMtx.m[1][3], slot.mMtx.m[2][3]);']
CP=['%s = %s;','CpA@(%s, %s);','CpB@(&%s, &%s);','CpC@(%s, %s);','CpD@(%s, %s);','CpE@(%s, %s);','%s = Rf@(%s);','%s.Assign_unk(%s);','atn::VecAssign_unk(%s, %s);']
RD=[('float r','r','self->mEF4'),('const float& r','r','self->mEF4'),('const float r','r','self->mEF4'),('float r','r','RadOf@(self)'),('const gmk::WindyItem* r','r->mEF4','self'),('const gmk::WindyItem* r','RadOf@(r)','self'),('const float& r','r','RadOf@(self)'),('double r','r','self->mEF4')]
LN=['atn::Vector3 line[2];','Ray@ ray;','Ray@ ray(eye, c);','Rax@ ray(eye, c);','Ray2@ ray(eye, c);','Ray3@ ray; ray.Set(eye, c);','atn::Vector3 line[2] = {eye, c};']
D=['atn::Vector3 d = B - A;','atn::Vector3 d; d = B - A;','atn::Vector3 d(B.x - A.x, B.y - A.y, B.z - A.z);','const atn::Vector3& d = B - A;','atn::Vector3 d = Sub@(B, A);']
W=['return CALL == 0;','return !CALL;','bool k = CALL == 0; return k;']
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
import random
FORCE=[]
NL=[]
def gen():
    k=[]; NL.clear()
    def c(l):
        i=FORCE[len(k)] if len(k)<len(FORCE) and FORCE[len(k)] is not None else random.randrange(len(l)); i%=len(l); k.append(i); NL.append(len(l)); return l[i]
    pos=c(POS); rd=c(RD); ln=c(LN); d=c(D); lev=c([0,0,1,2]); ep=c(['const atn::Vector3& eye','const atn::Vector3& eye','atn::Vector3 eye']); pp=c(['const atn::Vector3& c','const atn::Vector3& c','atn::Vector3 c'])
    A,B={0:('line[0]','line[1]'),1:('ray.a','ray.b'),2:('ray.a','ray.b'),3:('ray.a','ray.b'),4:('ray.l[0]','ray.l[1]'),5:('ray.l[0]','ray.l[1]'),6:('line[0]','line[1]')}[LN.index(ln)]
    body=ln+'\n'
    if LN.index(ln)<2:
        rr=c([0,0,0,1,2]); hold=['','float rr = R;'][rr>0]
        p=[c(CP)%(A,'eye'),c(CP)%(B,'c')]
        if rr==1: p.insert(0,hold)
        if rr==2: p.insert(1,hold)
        if c([0,0,0,1]): p.reverse()
        body+=' '.join(p)+'\n'
    else: rr=0
    R='rr' if rr else rd[1]
    body=body.replace('= R;','= %s;'%rd[1])
    body+=d.replace('A',A).replace('B',B) if 'Sub' not in d else d.replace('(B, A)','(%s, %s)'%(B,A))
    body+='''
    float len = PSVECMag(&d);
    if (!((float)__fabs(len) < 1.1920929e-7f)) {
        %s -= %s;
        PSVECNormalize(&%s, &%s);
        %s *= len - %s;
        %s += %s;
    }
'''%(B,A,B,B,B,R,B,A)
    body+='    '+c(W).replace('CALL','lbl_8087EE98->fn_8004ECC0(0, &%s, &%s, 0x80000010, 0, 0)'%(A,B))
    ord_=c([(0,1,2),(0,1,2),(1,0,2),(2,0,1),(0,2,1)])
    P=[ep,pp,rd[0]]; t=H+'inline int See@(%s) {\n    %s\n}\n'%(', '.join(P[i] for i in ord_),body)
    names=['eye','c','r']; nm='See@'
    for q in range(lev):
        t+='inline int Sf%d@(%s) { return %s(%s); }\n'%(q,', '.join(P[i] for i in ord_),nm,', '.join(names[i] for i in ord_)); nm='Sf%d@'%q
    if pos[0]=='#': pa=pos[1:]; pre=''
    else: pa='pos'; pre=pos
    ar=['eye',pa,rd[2]]
    ey=c(['atn::Vector3 eye = player->fn_801781B0();','atn::Vector3 eye; eye = player->fn_801781B0();'][:1])
    call='%s(%s)'%(nm,', '.join(ar[i] for i in ord_))
    use=c(['if (%s) count++;'%call,'if (%s != 0) count++;'%call])
    t+=FN%(pre+' '+use)
    return str(k),t

