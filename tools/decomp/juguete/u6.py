import sys; sys.path.insert(0,'/tmp/juguete'); from v1u import *
E='''static inline void E@(V& v, int index, u32 count) { for (u32 i = index; i < v.size() - count; i++) { v.mData[i] = v.mData[i + count]; } v.mSize = v.size() - count; }
static inline void ET@(V& v, u32* a, u32* b) { E@(v, a - %s, b - a); }'''

CM="""static inline void E@(V& v, int index, %s count) { for (u32 i = index; i < v.mSize - count; i++) v.mData[i] = v.mData[i + count]; v.mSize = v.mSize - count; }
static inline void ET@(V& v, u32* a, u32* b) { E@(v, a - v.mData, b - a); }"""
IX="""struct Ix@ { int n; Ix@(int q):n(q){} }; static inline int Dv@(u32* a,u32* b){int n=a-b;return n;}
static inline void E@(V& v, int index, %s count) { for (Ix@ i(index); (u32)i.n < v.size() - count; i.n++) { *(v.mData + i.n) = *(v.mData + i.n + count); } v.mSize = v.size() - count; }
static inline void ET@(V& v, u32* a, u32* b) { E@(v, Dv@(a, Bg(v)), b - a); }"""
O=a.B+'K e(Bg(v)+v.mSize); if (Ne(it,e)) ET@(v,it,v.mData+v.mSize);'
N='K it(Uniq(v.begin(), v.end())); K d(Bg(v)); u32* e = v.mData + v.mSize; if (it != e) ET@(v,it,e);'
for v in [(CM%'int',O),(CM%'const int&',O),(IX%'int',N),(IX%'const int&',N)]:
    L=comp2([v])[0]; print(dist(L)); print('  ','; '.join('%s{%s}'%(a,b) for a,b in zip(T,L) if a!=b)[:300])
print('----')
EN='static inline u32* En@(const V& v){return v.mData+v.mSize;} static inline u32* Enn@(V& v){return v.mData+v.mSize;} static inline u32* Bn@(V& v){return v.mData;}\n'
for f in ['K it(Uniq(Bg(v), En@(v))); K d(Bg(v)); ','K it(Uniq(Bn@(v), Enn@(v))); K d(Bg(v)); ','K it(Uniq(v.mData, v.mData+v.mSize)); K d(Bg(v)); ','K it(Uniq(Bn@(v), Enn@(v))); K d(Bn@(v)); ','K it(Uniq(Bg(v), v.end())); K d(Bg(v)); ','K it(Uniq(v.begin(), v.end())); ']:
  for t in ['int','const int&']:
    v=(EN+IX%t,f+'u32* e = v.mData + v.mSize; if (it != e) ET@(v,it,e);')
    L=comp2([v])[0]; print(dist(L),f,t)
