"""gtaska.py: GameTask vf10 CORTADA tras el segundo borrado (0,2 s por forma): solo compara los dos erase(unique) con el disparo puesto. Mejor: 0/34 (indice enum). Rutas de /home/claude/scratch-G dentro. (causas10-20261225 qG)"""
import sys; exec(open('tools/decomp/juguete/gtask.py').read().replace('range(8)','range(16)')); C0='                        if (chara >= 199900 && chara <= 199999) {'; TRG=[(C0,C0.replace('&& chara','&& map->mMembers[i]'))]
b0=BODY; k=b0.index('UniqueErase_unk(m550C.m44);')+len('UniqueErase_unk(m550C.m44);')
s=b0[:k]; dep=0
import re as _r
t=_r.sub(r'"[^"\n]*"|//[^\n]*','',s); dep=t.count('{')-t.count('}')
BODY=s+'\n'+'}'*dep+'\n'
# recorte del fichero
g=open('tools/decomp/fastvar.py').read(); G={'re':re,'K':['EraseRange_unk'],'full':False}; exec(g[g.index("SK=re.compile"):g.index("base=open(")],G)
PRE=G['trim'](PRE)
REST=''
def nz(l):
    l=re.sub(r'\br(1[4-9]|2\d|3[01])\b','S',l); l=re.sub(r'-?\d+\(r1\)','K(r1)',l); l=re.sub(r'(addi r\d+,r1),\d+',r'\1,K',l); l=re.sub(r'\b(b|beq|bne|blt|bge|ble|bgt|bl) \S*',r'\1',l); return re.sub(r' ~.*','',l)
O0=V.disasm(O,sym); ON=[nz(x) for x in O0]
def win(L):
    i=next(i for i,x in enumerate(L) if '21828(S)' in x); return i
w0=win(ON); 
j=next(i for i in range(w0+60,len(ON)) if ON[i].startswith('stw') and '21840(S)' in ON[i]); W0=ON[w0:j+1]
import difflib
def run(vs):
    t=PRE
    for k,(n,h,subs) in enumerate(vs):
        b=BODY
        for a,x in subs:
            assert b.count(a)>=1,a; b=b.replace(a,x)
        b=b.replace('GameTask::vf10()','GameTask::zf%d()'%k)
        for q in set(re.findall(r'(\w+)_@',h)): b=re.sub(r'\b'+q+r'_unk\(',q+'_%d('%k,b)
        t+=h.replace('@',str(k))+'\n'+b+'\n'
    t+=REST
    open(W+'x.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(W+'x.o'): os.remove(W+'x.o')
    r=subprocess.run(CMD,shell=True,capture_output=True,text=True)
    if not os.path.exists(W+'x.o'):
        if len(vs)==1: return [(9999,9999,vs[0][0],(r.stdout+r.stderr)[-500:])]
        h=len(vs)//2; return run(vs[:h])+run(vs[h:])
    o=V.Obj(W+'x.o'); R=[]
    for k,v in enumerate(vs):
        y=[nz(x) for x in V.disasm(o,[s for s in o.syms if s.startswith('zf%d__'%k)][0])]
        try:
            i=win(y); e=next((q for q in range(i+40,len(y)) if y[q].startswith('stw') and '21840(S)' in y[q]),i+len(W0)); Y=y[i:e+1]
        except StopIteration: R.append((999,999,v[0],y,W0)); continue
        d=sum(max(i2-i1,j2-j1) for g_,i1,i2,j1,j2 in difflib.SequenceMatcher(None,W0,Y,autojunk=False).get_opcodes() if g_!='equal')
        R.append((abs(len(Y)-len(W0)),d,v[0],Y,W0))
    return R
import itertools
def form(ix,ct,lp,pd,tg,un):
    T={'i':'int','e':'Ix@','u':'unsigned int'}
    h='enum Ix@ { X0@, X1@ };\n'
    h+='static inline unsigned int* Uniq@(unsigned int* first, unsigned int* last) { first = AdjacentFind_unk(first, last); if (first != last) { unsigned int* i = first; ++i; for (++i; i != last; ++i) { if (!EqualTo_unk(*first, *i)) { *++first = *i; } } ++first; } return first; }\n'
    body={0:'for (unsigned int i = index; i < v.mSize - count; i++) { %s }',1:'unsigned int i; for (i = index; i < v.mSize - count; i++) { %s }',2:'for (int i = index; (unsigned int)i < v.mSize - count; i++) { %s }'}[lp]%('unsigned int* p = v.mData; p[i] = p[i + count];' if pd else 'v.mData[i] = v.mData[i + count];')
    h+='static inline void UniqueErase_@(atn::SimpleVector<unsigned int>& v) {\n'
    h+={0:' unsigned int* it = Uniq@(v.mData, v.mData + v.mSize);\n',1:' unsigned int* last = v.mData + v.mSize; unsigned int* it = AdjacentFind_unk(v.mData, last); if (it != last) { for (unsigned int* p = it + 2; p != last; p++) { if (!EqualTo_unk(*it, *p)) { *++it = *p; } } it++; }\n'}[un]
    h+=' unsigned int* end = v.mData + v.mSize;\n if (it != end) { %s index = (%s)(it - v.mData); %s count = (%s)(end - it);\n %s\n v.mSize = v.mSize - count; }\n}\n'%(T[ix],T[ix],T[ct],T[ct],body)
    return (str((ix,ct,lp,pd,tg,un)),h,TRG if tg else [])
fs=[form(*z) for z in itertools.product('e','i',(0,),(0,1),(1,),(0,1))]
R=[]; t0=time.time()
for k in range(0,len(fs),12):
    if time.time()-t0>95: break
    R+=run(fs[k:k+12])
R.sort(key=lambda r:r[0]*3+r[1]); print(len(R)); [print(r[:3] if r[0]<9999 else r) for r in R[:8]]; print([r[:3] for r in R if ', 1, ' in r[2][-10:]][:5])
print('D'); dif(R[0],40)
