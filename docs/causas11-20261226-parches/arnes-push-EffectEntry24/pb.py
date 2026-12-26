exec(open('/home/claude/scratch-EV/uh.py').read())
Cn='construct__Q23std48__vec_allocator_unk<Q25Event17EffectEntry24_unk>'; Pn='__push_back_slow_unk__Q23std35vector<Q25Event17EffectEntry24_unk>'
GU=['__ct__Q25Event14PathSpline_unkFRC','__ct__Q25Event13ActorAnim_unkFRC','__ct__13IntVector_unkFRC']
b0=open('/home/claude/scratch-EV/seq1.cpp',encoding='latin-1').read()
M1='#include "atn/D2A_Data.h"\n'; assert b0.count(M1)==1
M2='namespace std {\n// inferred: push_back of the cuts (see Event/EventSpVector_unk.h)'; assert b0.count(M2)==1
AUX1='''#include "math/Vec.h"
namespace std {
typedef atn::Vector3 V3;
template <class T> inline int Cd4(const T* f, const T* l) { return l - f; }
template <class T> inline unsigned int Cn2(const T* f, const T* l) { unsigned int n = l - f; return n; }
template <class T> inline int Cd1(const T* f, const T* l) { int n = (const char*)l - (const char*)f; n /= (int)sizeof(T); return n; }
template <class T> inline long Cdl(const T* f, const T* l) { return l - f; }
template <> inline V3* vector<V3>::__allocate(size_type n) { if (n == 0) { __msl_error("Memory allocation failure"); } return (V3*)n; }
template <> inline V3* __vec_alloc_sel_unk<V3>::alloc(unsigned int n) { void* p = ::operator new(n * sizeof(V3)); return vector<V3>::__allocate((unsigned int)p); }
inline unsigned int By(unsigned int n) { return n * sizeof(V3); }
struct CN3 { unsigned int n; };
inline V3* Rn(unsigned int n) { return (V3*)::operator new(n * sizeof(V3)); }
inline V3* AlH(unsigned int n) { return vector<V3>::__allocate((unsigned int)::operator new(By(n))); }
inline V3* AlE(unsigned int n) { n = n * sizeof(V3); n = (unsigned int)::operator new(n); return vector<V3>::__allocate(n); }
inline V3* AlC(unsigned int n) { return vector<V3>::__allocate((unsigned int)::operator new(n * sizeof(V3))); }
inline V3* AlB(unsigned int n) { V3* p = Rn(n); return vector<V3>::__allocate((unsigned int)p); }
inline V3* AlN(unsigned int n) { CN3 s; s.n = (unsigned int)::operator new(n * sizeof(V3)); return vector<V3>::__allocate(s.n); }
inline V3* AlS(unsigned int n) { return __vec_alloc_sel_unk<V3>::alloc(n); }
'''
Es=['x.mData + x.mSize','__copy_end_unk(x)']; Bs=['x.mData','__copy_begin_unk(x)']
AL=['AlH','AlE','AlC','AlB','AlN','AlS']
ST=['this->mData = A(n); this->mCap = n;','vector<V3>& w = *this; w.mData = A(n); w.mCap = n;','V3*& d = this->mData; d = A(n); this->mCap = n;','V3* q = A(n); this->mData = q; this->mCap = n;']
W=['(%s) - (%s)','Cn2<V3>(%s, %s)','Cd4<V3>(%s, %s)','Cd1<V3>(%s, %s)','Cdl<V3>(%s, %s)']
LO=['__construct_at_end_unk(first, last);','V3* p = this->mData + this->mSize; for (; first != last; ++first, ++p) { new (p) V3(*first); ++this->mSize; }','V3* p = this->mData + this->mSize; for (; first != EE; ++first, ++p) { new (p) V3(*first); ++this->mSize; }','const V3* f = BB; const V3* l = EE; __construct_at_end_unk(f, l);']
VO=[Es,Bs,range(2),range(2),range(5),range(2),range(2),AL,ST,LO,range(3),range(4)]
def vec(ch):
    e,b,nf,nl,nk,bb,ck,a,s,lo,gd,lv=ch
    E=Es[e]; B=Bs[b]; f=['first',B][nf]; l=['last',E][nl]
    n=W[nk]%((l,f) if nk==0 else (f,l))
    dcl='const V3* first = %s; const V3* last = %s; '%(B,E) if not bb else 'const V3* last = %s; const V3* first = %s; '%(E,B)
    chk=['__check_length_unk(n);','__check_length_unk(%s);'%n][ck]
    con=LO[lo].replace('EE',E).replace('BB',B); st=ST[s].replace('A(',AL[a]+'(')
    body=dcl+['size_type n = N; if (n != 0) {','if (N != 0) { size_type n = N;','size_type n = N; if (N != 0) {'][gd].replace('N;',n+';').replace('(N ','(%s '%n)+' %s %s %s }'%(chk,st,con)
    H='MSL_VEC_ASSERT10_UNK; MSL_VEC_ASSERT10_UNK; '
    if lv==0: return 'template <> inline vector<V3>::vector(const vector<V3>& x) { %s%s }\n'%(H,body)
    if lv==1:
        bd=re.sub(r'(?<![\w.>])__c(onstruct_at_end|heck_length)_unk',r't.__c\1_unk',body.replace('*this','t').replace('this->','t.')).replace('size_type','unsigned int')
        return 'inline void Cf_unk(vector<V3>& t, const vector<V3>& x) { %s }\ntemplate <> inline vector<V3>::vector(const vector<V3>& x) { %sCf_unk(*this, x); }\n'%(bd,H)
    if lv==2:
        if nf or nl or lo>1: return None
        bd=body.replace(dcl,'')
        return 'template <> inline void vector<V3>::__init_unk(const V3* first, const V3* last) { %s }\ntemplate <> inline vector<V3>::vector(const vector<V3>& x) { %s__init_unk(%s, %s); }\n'%(bd,H,B,E)
    if lv==3: # como la pista
        return None
def mk(v,slow=''):
    return b0.replace(M1,AUX1+v+'}\n'+M1).replace(M2,slow+M2)
def trimseq(t): return t
