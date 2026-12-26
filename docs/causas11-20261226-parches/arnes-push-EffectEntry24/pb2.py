import sys; MAIN=globals().get('MAIN',True); exec(open('/home/claude/scratch-EV/pb.py').read())
if MAIN: random.seed(int(sys.argv[1]))
h=H('Event/Sequence',[Cn,Pn]+[])
def stk(x,y): return [(i,a,b) for i,(a,b) in enumerate(zip(x,y)) if re.sub(r'\br\d+\b','r',a)!=re.sub(r'\br\d+\b','r',b)]
_run=h.run
def run2(t):
    R,Y=_run(t)
    if R: R.append((0,len(stk(h.X[1],Y[1]))))
    return R,Y
h.run=run2
sc=lambda R: 3*(R[0][0]*4+R[0][1])+R[1][1]+20*R[1][0]+sum(3*b+9*a for a,b in R[2:-1])+12*R[-1][1]
VE=[[1, 1, 1, 0, 2, 0, 0, 0, 2, 0, 0, 0], [1, 1, 1, 0, 4, 0, 0, 0, 2, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 0, 3, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 2, 0, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 5, 2, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 5, 0, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 0, 1, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 2, 2, 0, 0, 0], [1, 1, 1, 0, 2, 0, 0, 2, 1, 0, 0, 0], [1, 1, 1, 0, 4, 0, 0, 2, 1, 0, 0, 0], [1, 1, 1, 0, 4, 0, 0, 4, 2, 0, 0, 0]]
EXP=['v.__expand_by_unk(1)','Exp_unk(v, 1)','Exp2_unk(v, 1)','ExpC_unk(v, 1, v.mCap)','__vec_sp_unk<E24>::__expand_by_unk(v, 1, v.mCap)','ExR_unk(v, 1)','ExV_unk(v, 1)','ExM_unk(v, 1)']
GRW=['__vec_grow_sel_unk<E24>::__alloc_split_unk(v, buf, 1);','v.__alloc_split_unk(buf, 1);','AlSp_unk(v, buf, 1);','AlSp2_unk(v, buf, 1);','__vec_sp_unk<E24>::__alloc_split_unk(v, buf, 1);','__vec_event_unk<E24>::__reserve_unk(buf, 0, __vec_event_unk<E24>::__grow_by_unk(v, v.mSize + 1 - v.mCap)); buf.mStart = v.mSize;','AlR_unk(v, buf, 1);','AlV_unk(v, buf, 1);','AlM_unk(v, buf, 1);','SetB_unk(buf, GrC_unk(v, v.mSize + 1 - v.mCap), v.mSize);','SetB_unk(buf, GrD_unk(v, v.mSize + 1 - v.mCap), v.mSize);','SetB_unk(buf, GrE_unk(v, v.mSize + 1 - v.mCap), v.mSize);']
APP=['buf.__append_copies_unk(1, x);','buf.push_back(x);','new (buf.mStart + buf.mData + buf.mSize) E24(x); buf.mSize++;','E24* q = buf.mStart + buf.mData + buf.mSize; new (q) E24(x); buf.mSize++;','CC_unk(buf.mStart + buf.mData + buf.mSize, x); buf.mSize++;','buf.__append_n_unk(1, x);','new (Slot_unk(buf)) E24(x); buf.mSize++;','new (&buf.mData[buf.mStart + buf.mSize]) E24(x); buf.mSize++;','new (&buf.begin()[buf.mSize]) E24(x); buf.mSize++;','CC_unk(Slot_unk(buf), x); buf.mSize++;','CCr_unk(buf.mStart + buf.mData + buf.mSize, x); buf.mSize++;','CCr_unk(Slot_unk(buf), x); buf.mSize++;','for (unsigned int n = 1; n != 0; n--) { new (buf.mStart + buf.mData + buf.mSize) E24(x); buf.mSize++; }','CCa_unk(buf.mStart + buf.mData + buf.mSize, x); buf.mSize++;','v.__alloc_unk().construct(buf.mStart + buf.mData + buf.mSize, x); buf.mSize++;','E24* q; E24*& r = q; r = buf.mStart + buf.mData + buf.mSize; new (q) E24(x); buf.mSize++;']
FRT=['buf.__push_front_unk(v.mData, v.mData + v.mSize); SWAP','__vec_event_unk<E24>::__push_front_unk(buf, v.mData, v.mData + v.mSize); SWAP','__vec_event_unk<E24>::__push_front_loop_unk(buf, v.mData, v.mData + v.mSize); SWAP','PF_unk(buf, v.mData, v.mData + v.mSize); SWAP','PF2_unk(buf, v.mData, v.mData + v.mSize); SWAP']
SW_='__vec_swap_unk(v.mCap, buf.mCap); __vec_swap_unk(v.mData, buf.mData); __vec_swap_unk(v.mSize, buf.mSize);'
_c='template <> inline __vec_split_gbase_unk<E24>::__vec_split_gbase_unk(void* alloc) '
CTR=['',_c+': mData(0), mSize(0), mCap(0), mAlloc(alloc) {}\n',_c+'{ mAlloc = alloc; mData = 0; mSize = 0; mCap = 0; }\n',_c+'{ mData = 0; mSize = 0; mCap = 0; mAlloc = alloc; }\n',_c+'{ void* a = alloc; unsigned int* w = (unsigned int*)this; w[0] = 0; w[1] = 0; w[2] = 0; mAlloc = a; }\n',_c+'{ unsigned int z = 0; mData = (E24*)z; mSize = z; mCap = z; mAlloc = alloc; }\n',_c+'{ mCap = mSize = 0; mData = 0; mAlloc = alloc; }\n',
 'inline void Zr_unk(E24*& d, unsigned int& s, unsigned int& c) { d = 0; s = 0; c = 0; }\n'+_c+'{ Zr_unk(mData, mSize, mCap); mAlloc = alloc; }\n', _c+': mAlloc(alloc) { mData = 0; mSize = 0; mCap = 0; }\n',
 'template <> inline __vec_split_unk<E24>::__vec_split_unk(void* alloc) : __vec_split_gbase_unk<E24>(alloc) { mStart = 0; }\n','template <> inline __vec_split_unk<E24>::__vec_split_unk(void* alloc) : __vec_split_gbase_unk<E24>(alloc), mStart(0) { MSL_VEC_ASSERT_UNK(0); }\n']
SW=SW_
ARG=['&v.mCap','&v.__alloc_unk()','(void*)&v.mCap','(char*)&v + 8','AlAd_unk(v)']
SWP=[SW,'Sw3_unk(v, buf);','__vec_swap_unk(buf.mCap, v.mCap); __vec_swap_unk(buf.mData, v.mData); __vec_swap_unk(buf.mSize, v.mSize);','unsigned int c = v.mCap; v.mCap = buf.mCap; buf.mCap = c; E24* d = v.mData; v.mData = buf.mData; buf.mData = d; unsigned int s = v.mSize; v.mSize = buf.mSize; buf.mSize = s;','Sw4_unk(buf, v);','Swz_unk(v.mCap, buf.mCap); Swz_unk(v.mData, buf.mData); Swz_unk(v.mSize, buf.mSize);','v.__swap_unk2(buf);','Sw5_unk(v, buf);']
SWP.pop(6)
_d='template <> inline void __vec_split_unk<E24>::__destroy_front_unk() '
DFR=['',_d+'{ Fv_unk(*this); }\n',_d+'{ __vec_split_unk<E24>* self = this; E24* first = self->mStart + self->mData; E24* last = first + self->mSize; while (last > first) { (--last)->~E24(); } self->mSize = 0; }\n',_d+'{ E24* first; E24*& r = first; r = begin(); E24* last = first + this->mSize; while (last > first) { (--last)->~E24(); } this->mSize = 0; }\n',_d+'{ E24* first = begin(); E24* last = begin() + this->mSize; while (last > first) { (--last)->~E24(); } this->mSize = 0; }\n',_d+'{ E24* const& first = begin(); E24* last = first + this->mSize; while (last > first) { (--last)->~E24(); } this->mSize = 0; }\n',_d+'{ E24* first = begin(); E24* last = begin(); last += this->mSize; while (last > first) { (--last)->~E24(); } this->mSize = 0; }\n',_d+'{ E24* first = mStart + this->mData; E24* last = first + this->mSize; while (last > first) { (--last)->~E24(); } this->mSize = 0; }\n',_d+'{ DR_unk(begin(), begin() + this->mSize); this->mSize = 0; }\n',_d+'{ E24* last = begin() + this->mSize; E24* first = begin(); while (last > first) { (--last)->~E24(); } this->mSize = 0; }\n',_d+'{ E24* first = begin(); DR_unk(first, first + this->mSize); this->mSize = 0; }\n',_d+'{ E24* first = begin(); E24* last = first + this->mSize; while (last > first) { --last; last->~E24(); } this->mSize = 0; }\n',_d+'{ E24* first = begin(); for (E24* last = first + this->mSize; last > first;) { --last; last->~E24(); } this->mSize = 0; }\n',_d+'{ DR2_unk(begin(), begin() + this->mSize); this->mSize = 0; }\n']
DTR=['','template <> inline __vec_split_gbase_unk<E24>::~__vec_split_gbase_unk() { if (mData != 0) { unsigned int n = mSize; E24* p = mData + mSize; mSize = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(mData); } }\n','template <> inline __vec_split_gbase_unk<E24>::~__vec_split_gbase_unk() { if (mData != 0) { E24* p = mData + mSize; unsigned int n = mSize; mSize = 0; while (n != 0) { --p; p->~E24(); n--; } ::operator delete(mData); } }\n']
_e='template <> inline __vec_split_gbase_unk<E24>::~__vec_split_gbase_unk() '
_f='inline void Fr_unk(__vec_split_gbase_unk<E24>& b) { if (b.mData != 0) { %s ::operator delete(b.mData); } }\n'
_l1='unsigned int n = b.mSize; E24* p = b.mData + b.mSize; b.mSize = 0; for (; n != 0; n--) { --p; p->~E24(); }'
_l2='E24* p = b.mData + b.mSize; unsigned int n = b.mSize; b.mSize = 0; for (; n != 0; n--) { --p; p->~E24(); }'
DTR+=[_f%_l1+_e+'{ Fr_unk(*this); }\n',_f%_l2+_e+'{ Fr_unk(*this); }\n',
 'inline void Fs_unk(E24* p, unsigned int n) { for (; n != 0; n--) { --p; p->~E24(); } }\n'+_e+'{ if (mData != 0) { unsigned int n = mSize; mSize = 0; Fs_unk(mData + n, n); ::operator delete(mData); } }\n',
 'inline void Ft_unk(E24* d, unsigned int& s) { unsigned int n = s; E24* p = d + n; s = 0; for (; n != 0; n--) { --p; p->~E24(); } }\n'+_e+'{ if (mData != 0) { Ft_unk(mData, mSize); ::operator delete(mData); } }\n',
 'inline void Fu_unk(E24*& d, unsigned int& s) { if (d != 0) { E24* p = d + s; unsigned int n = s; s = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(d); } }\n'+_e+'{ Fu_unk(mData, mSize); }\n',
 _e+'{ if (mData != 0) { __vec_split_gbase_unk<E24>* self = this; unsigned int n = self->mSize; E24* p = self->mData + n; self->mSize = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(mData); } }\n',
 _e+'{ E24* d = mData; if (d != 0) { unsigned int n = mSize; E24* p = d + n; mSize = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(mData); } }\n']
LEV=range(8) # 0 todo en slow, 1 realloc aparte inline, 2 slow -> Slow_unk(v), 3 los dos
FN=['v.__construct','x']
S0='''namespace std {
typedef Event::EffectEntry24_unk E24;
inline void DR_unk(E24* first, E24* last) { while (last > first) { (--last)->~E24(); } }
inline void DR2_unk(E24* first, E24* last) { DR_unk(first, last); }
inline void Fv_unk(__vec_split_unk<E24>& b) { E24* first = b.begin(); E24* last = first + b.mSize; while (last > first) { (--last)->~E24(); } b.mSize = 0; }
struct PtE_unk { E24* p; };
inline unsigned int Zs_unk(unsigned int& s) { unsigned int n = s; s = 0; return n; }
inline void DRa_unk(E24* a, E24* b) { E24* first; E24*& q = first; q = a; E24* last; E24*& r = last; r = b; while (last > first) { (--last)->~E24(); } }
inline void DRb_unk(E24* first, unsigned int n) { E24* last = first + n; while (last > first) { (--last)->~E24(); } }
inline void DRc_unk(__vec_split_unk<E24>& b) { DR_unk(b.begin(), b.begin() + b.mSize); }
CTRDTR
inline void Sw3_unk(vector<E24>& v, __vec_split_unk<E24>& buf) { __vec_swap_unk(v.mCap, buf.mCap); __vec_swap_unk(v.mData, buf.mData); __vec_swap_unk(v.mSize, buf.mSize); }
inline void Sw5_unk(vector<E24>& v, __vec_split_unk<E24>& buf) { Sw3_unk(v, buf); }
inline void Sw4_unk(__vec_split_unk<E24>& buf, vector<E24>& v) { __vec_swap_unk(v.mCap, buf.mCap); __vec_swap_unk(v.mData, buf.mData); __vec_swap_unk(v.mSize, buf.mSize); }
inline void* AlAd_unk(vector<E24>& v) { return &v.mCap; }
inline void CC_unk(E24* p, const E24& x) { new (p) E24(x); }
inline void CCr_unk(E24* const& p, const E24& x) { new (p) E24(x); }
inline void CCa_unk(E24* p, const E24& x) { E24* q = p; new (q) E24(x); }
inline E24* Slot_unk(__vec_split_unk<E24>& buf) { return buf.mStart + buf.mData + buf.mSize; }
inline void PF4_unk(__vec_split_unk<E24>& buf, E24* first, E24* last);
inline bool ExpC_unk(vector<E24>& v, unsigned int n, unsigned int c) { v.__expand_by_cap_unk(n, c); return false; }
inline bool Exp_unk(vector<E24>& v, unsigned int n) { return v.__expand_by_unk(n); }
inline bool Exp2_unk(vector<E24>& v, unsigned int n) { return Exp_unk(v, n); }
template <class T> inline void Swz_unk(T& a, T& b) { T t = b; b = a; a = t; }
template <class T> inline unsigned int GrA_unk(vector<T>& v, unsigned int cap, const unsigned int& n) { if (cap < v.max_size() / 3) { cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n); } else if (cap < v.max_size() / 3 * 2) { cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n); } else { cap = v.max_size(); } return cap; }
template <class T> inline unsigned int GrB_unk(vector<T>& v, unsigned int cap, unsigned int n) { return GrA_unk(v, cap, n); }
template <class T> inline unsigned int GrC_unk(vector<T>& v, unsigned int n) { if (n > v.max_size() - v.mCap) { __msl_error("vector length error"); } return GrA_unk(v, v.mCap, n); }
template <class T> inline unsigned int GrD_unk(vector<T>& v, unsigned int n) { if (n > v.max_size() - v.mCap) { __msl_error("vector length error"); } return GrB_unk(v, v.mCap, n); }
template <class T> inline unsigned int GrE_unk(vector<T>& v, unsigned int n) { return __vec_event_unk<T>::__grow_by_unk(v, n); }
inline bool ExR_unk(vector<E24>& v, unsigned int n) { GrC_unk(v, n); return false; }
inline bool ExV_unk(vector<E24>& v, unsigned int n) { GrD_unk(v, n); return false; }
inline bool ExM_unk(vector<E24>& v, unsigned int n) { GrE_unk(v, n); return false; }
template <class F> struct Dm {};
inline void SetB_unk(__vec_split_unk<E24>& buf, unsigned int cap, unsigned int st) { if (cap > (unsigned int)-1 / sizeof(E24)) { __msl_error("vector length error"); } buf.mData = __vec_alloc_sel_unk<E24>::alloc(cap); buf.mCap = cap; buf.mStart = st; }
inline void AlR_unk(vector<E24>& v, __vec_split_unk<E24>& buf, unsigned int n) { SetB_unk(buf, GrC_unk(v, v.mSize + n - v.mCap), v.mSize); }
inline void AlV_unk(vector<E24>& v, __vec_split_unk<E24>& buf, unsigned int n) { SetB_unk(buf, GrD_unk(v, v.mSize + n - v.mCap), v.mSize); }
inline void AlM_unk(vector<E24>& v, __vec_split_unk<E24>& buf, unsigned int n) { SetB_unk(buf, GrE_unk(v, v.mSize + n - v.mCap), v.mSize); }
inline void AlSp_unk(vector<E24>& v, __vec_split_unk<E24>& buf, unsigned int n) { v.__alloc_split_unk(buf, n); }
inline void AlSp2_unk(vector<E24>& v, __vec_split_unk<E24>& buf, unsigned int n) { AlSp_unk(v, buf, n); }
inline void PF_unk(__vec_split_unk<E24>& buf, E24* first, E24* last) { E24* p = buf.mStart + buf.mData; while (first < last) { --p; --last; new (p) E24(*last); buf.mStart--; buf.mSize++; } }
inline void PF3_unk(__vec_split_unk<E24>& buf, E24* first, E24* last) { PF_unk(buf, first, last); }
inline void PF5_unk(__vec_split_unk<E24>& buf, E24* first, E24* last) { PF3_unk(buf, first, last); }
inline void PF6_unk(__vec_split_unk<E24>& buf, vector<E24>& v) { PF_unk(buf, v.mData, v.mData + v.mSize); }
inline void PF7_unk(__vec_split_unk<E24>& buf, vector<E24>& v) { PF3_unk(buf, v.mData, v.mData + v.mSize); }
inline void PF2_unk(__vec_split_unk<E24>& buf, E24* first, E24* last) { E24* p = buf.mStart + buf.mData; while (first < last) { --p; --last; CC_unk(p, *last); buf.mStart--; buf.mSize++; } }
inline void PF4_unk(__vec_split_unk<E24>& buf, E24* first, E24* last) { PF2_unk(buf, first, last); }
'''
FRT+=['PF3_unk(buf, v.mData, v.mData + v.mSize); SWAP','PF4_unk(buf, v.mData, v.mData + v.mSize); SWAP','PF5_unk(buf, v.mData, v.mData + v.mSize); SWAP','PF6_unk(buf, v); SWAP','PF7_unk(buf, v); SWAP']
_w='while (last > first) { (--last)->~E24(); } this->mSize = 0; }\n'
DFR+=[_d+'{ E24* first = begin(); E24* last; E24*& r = last; r = first + this->mSize; '+_w,
 _d+'{ E24* first; E24*& q = first; q = begin(); E24* last; E24*& r = last; r = first + this->mSize; '+_w,
 _d+'{ E24* last; E24* first; E24*& q = first; q = begin(); last = first + this->mSize; '+_w,
 _d+'{ PtE_unk f; f.p = begin(); E24* first = f.p; E24* last = first + this->mSize; '+_w,
 _d+'{ PtE_unk f; f.p = begin(); E24* last = f.p + this->mSize; '+_w.replace('first','f.p'),
 _d+'{ E24* first = begin(); E24* last = first + this->mSize; while (last > first) { --last; E24* q = last; q->~E24(); } this->mSize = 0; }\n',
 _d+'{ E24* first; E24*& r = first; r = begin(); E24* last = first + this->mSize; while (last > first) { --last; E24* q = last; q->~E24(); } this->mSize = 0; }\n',
 _d+'{ DRa_unk(begin(), begin() + this->mSize); this->mSize = 0; }\n', _d+'{ DRb_unk(begin(), this->mSize); this->mSize = 0; }\n', _d+'{ DRc_unk(*this); this->mSize = 0; }\n',
 _d+'{ E24* first = begin(); unsigned int n = this->mSize; E24* last = first + n; '+_w, _d+'{ E24* first = this->mData; first += mStart; E24* last = first + this->mSize; '+_w,
 _d+'{ E24* first = begin(); E24* last = first; last += this->mSize; '+_w,
 _d+'{ E24* first; E24*& r = first; r = begin(); E24* last = first; last += this->mSize; '+_w]
DTR+=[_e+'{ if (mData != 0) { E24* p; E24*& r = p; r = mData + mSize; unsigned int n = mSize; mSize = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(mData); } }\n',
 _e+'{ if (mData != 0) { unsigned int n = mSize; E24* p; E24*& r = p; r = mData + n; mSize = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(mData); } }\n',
 _e+'{ if (mData != 0) { unsigned int n; unsigned int& q = n; q = mSize; E24* p; E24*& r = p; r = mData + n; mSize = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(mData); } }\n',
 _e+'{ if (mData != 0) { unsigned int n; unsigned int& q = n; q = mSize; E24* p = mData + n; mSize = 0; for (; n != 0; n--) { --p; p->~E24(); } ::operator delete(mData); } }\n',
 _e+'{ if (mData != 0) { E24* p = mData + mSize; unsigned int n = mSize; mSize = 0; for (; n != 0; n--) { --p; E24* e = p; e->~E24(); } ::operator delete(mData); } }\n',
 _e+'{ if (mData != 0) { E24* p = mData + mSize; for (unsigned int n = Zs_unk(mSize); n != 0; n--) { (--p)->~E24(); } ::operator delete(mData); } }\n']
SO=[range(len(VE)),EXP,GRW,APP,FRT,CTR,ARG,DTR,LEV,range(2),SWP,DFR]
def slow(ch):
    ch=list(ch)+[0]*(12-len(ch)); ve,e,g,a,f,c,ar,d,lv,cn,sw,dfr=ch
    re_='__vec_split_unk<E24> buf(%s); %s %s %s'%(ARG[ar],GRW[g],APP[a],FRT[f].replace('SWAP',SWP[sw]))
    s=S0.replace('CTRDTR',CTR[c]+DFR[dfr]+DTR[d])
    if lv>=4: re_=re_.replace('__vec_split_unk<E24> buf(','__vec_split_unk<E24> bb(').replace(' ',' __vec_split_unk<E24>& buf = bb; ',2).replace(' __vec_split_unk<E24>& buf = bb; ',' ',1) if 0 else re.sub(r'__vec_split_unk<E24> buf\((.*?)\);',lambda m:'__vec_split_unk<E24> bb(%s); __vec_split_unk<E24>& buf = bb;'%m.group(1),re_,count=1)
    lv&=3
    if lv in(1,3): s+='inline void Rl_unk(vector<E24>& v, const E24& x) { %s }\n'%re_; re_='Rl_unk(v, x);'
    ct=['v.__alloc_unk().construct(v.mData + v.mSize, x); ++v.mSize;','v.__alloc_unk().construct(v.mData + v.mSize++, x);'][cn]
    body='if (%s) { %s } else { %s }'%(EXP[e],ct,re_)
    if lv in(2,3): s+='inline void Sl_unk(vector<E24>& v, const E24& x) { %s }\n'%body; body='Sl_unk(*this, x);'
    else: body='vector<E24>& v = *this; '+body
    return s+'template <> inline void vector<E24>::__push_back_slow_unk(const E24& x) { %s }\n}\n'%body
g_=open('tools/decomp/fastvar.py').read(); G_={'re':re,'K':['fn_8054204C','AddPoint_unk'],'full':False}; exec(g_[g_.index("SK=re.compile"):g_.index("base=open(")],G_)
i_=b0.index('namespace Event {',b0.index(M2)); 
def text(ch): return mk(vec(VE[ch[0]]),slow(ch))
if MAIN:
    B=search(h,SO,text,float(sys.argv[2]),sc=sc,seeds=[[2, 2, 0, 5, 4, 1, 0, 0, 1, 0],[0, 0, 0, 1, 4, 1, 0, 2, 1, 0],[0, 0, 0, 5, 4, 1, 1, 2, 1, 1]],show=12)
    pickle.dump(B,open('/home/claude/scratch-EV/pb2_%s.pk'%sys.argv[1],'wb'))
