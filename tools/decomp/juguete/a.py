import subprocess,re,sys
H='''
typedef unsigned int u32;
struct V { u32 mSize; u32 mCap; u32* mData; void clear(){ mSize=0; mCap=0; if (mData!=0) { delete[] mData; mData=0; } } %(mem)s };
extern "C" void sortx(u32*, u32*);
static inline bool Eq(const u32& a, const u32& b) { return a == b; }
static inline u32* Adj(u32* first, u32* last) {
    if (first != last) { u32* next = first;
        for (++next; next != last; first = next, ++next) { if (Eq(*first, *next)) return first; } }
    return last;
}
static inline void Er(V& v, int index, int count) {
    for (u32 i = index; i < v.mSize - count; i++) v.mData[i] = v.mData[i + count];
    v.mSize = v.mSize - count;
}
static inline u32* Uniq(u32* f, u32* last) {
    u32* it = Adj(f, last);
    if (it != last) { for (u32* p = it + 2; p != last; p++) { if (!Eq(*it, *p)) *++it = *p; } it++; }
    return it;
}
static inline void Pre(V& v, u32*& it) {
    u32* last = v.mData + v.mSize; it = Adj(v.mData, last);
    if (it != last) { for (u32* p = it + 2; p != last; p++) { if (!Eq(*it, *p)) *++it = *p; } it++; }
}
'''
B='''    u32* last = v.mData + v.mSize;
    u32* it = Adj(v.mData, last);
    if (it != last) { for (u32* p = it + 2; p != last; p++) { if (!Eq(*it, *p)) *++it = *p; } it++; }
'''
# (nombre, mem, helpers, cuerpo tras el unique ; usa B)
def run(vs):
    for nm,mem,h,body in vs:
        t=(H%{'mem':mem})+h+'\nstruct S { int a[4]; V m; void f(); };\nstatic inline void U(V& v) {\n'+body.replace('$B',B)+'\n}\nvoid S::f() { sortx(m.mData, m.mData + m.mSize); U(m); }\n'
        p='/tmp/juguete/x.cpp'; open(p,'w').write(t)
        o=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**__import__('os').environ,'TRY_OUT':'/tmp/juguete/x.o'}).stdout
        L=[re.sub(r'\s+',' ',l.split('\t',1)[1]) if '\t' in l else l for l in o.split('\n')]
        # localizar segunda carga de tamano tras el bucle unique
        k=[i for i,l in enumerate(L) if re.match(r'lwz r\d+,16\(',l)]
        s=' ; '.join(L[k[2]:k[2]+13]) if len(k)>2 else 'ERR '+o[:300]
        ok='====' if re.search(r'lwz r3,16\(r31\) ; lwz r0,24\(r31\) ; slwi r3,r3,2 ; add r3,r0,r3',s) else '<<<<' if re.search(r'lwz r3,16\(r31\) ; lwz r0,24\(r31\) ; (rlwinm|slwi) r3,r3',s) else ''
        print('%-60s %s %s'%(nm[:60],ok,(re.sub(r'lwz (r\d+),16\(r31\) ; lwz (r\d+),24\(r31\)',r'S\1 D\2',s)[:int(__import__('os').environ.get('W','75'))])))
if __name__=='__main__':
    G={}; exec(open(sys.argv[1]).read(),G); run(G["VS"])
