# MIT licence. bytes that every original function touches through each pointer argument (transitive); writes $ASTWORK/ext.pkl
# extents (min,max offsets, accesses) that every original function reads/writes through each integer argument register
import sys,os,re,pickle,glob
W=os.environ.get('ASTWORK','/home/claude/scratch/ast'); sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..'))
import symex
WID={'lwz':4,'lwzu':4,'stw':4,'stwu':4,'lfs':4,'stfs':4,'lfsu':4,'stfsu':4,'lfd':8,'stfd':8,'lbz':1,'lbzu':1,'stb':1,'stbu':1,'lhz':2,'lha':2,'lhzu':2,'sth':2,'sthu':2,'lhau':2}
M=re.compile(r'(?:,|^)(-?\w+)\((r?\d+)\)')
def an(insns,key):
    st={'r%d'%i:(i,0) for i in range(3,11)}
    acc=[];calls=[]
    base=None
    for off,op,ops,rel in insns:
        p=[x.strip() for x in ops.split(',')]
        op=op.rstrip('+-')
        m=re.search(r'(-?\d+|-?0x[0-9a-f]+)\((r\d+|1)\)',ops)
        if m and (op in WID or op.startswith('psq_')):
            b=m.group(2); d=int(m.group(1),0)
            if b in st:
                a,o=st[b]
                if op.startswith('psq_'):
                    w=4 if len(p)>2 and p[-2]=='1' else 8
                    if p[-1] not in ('0','qr0'): w=0
                else: w=WID[op]
                acc.append((a,o+d,w,op,off))
            if op.endswith('u') and op not in('stwu',) and b in st: st[b]=(st[b][0],st[b][1]+d)
            if op[0]=='l' and op[1]!='f': st.pop(p[0],None)
            continue
        if op=='mr' : 
            if p[1] in st: st[p[0]]=st[p[1]]
            else: st.pop(p[0],None)
            continue
        if op=='addi' and rel is None:
            v=symex._num(p[2])
            if p[1] in st and v is not None:
                if p[0]==p[1] and st[p[1]][1]!=0: st.pop(p[0]) # loop increment
                else: st[p[0]]=(st[p[1]][0],st[p[1]][1]+v)
            else: st.pop(p[0],None)
            continue
        if op=='bl' or (op=='b' and rel):
            if rel:
                t=symex._plain(rel[1])
                calls.append((t,{r:st[r] for r in st if 3<=int(r[1:])<=10},off))
            if op=='bl':
                for r in list(st):
                    if int(r[1:])<=12: st.pop(r)
            continue
        if op in('bctrl','blrl'):
            for r in list(st):
                if int(r[1:])<=12: st.pop(r)
            continue
        if op.startswith(('st','cmp','b','ps','mt','f','psq')) or not p[0].startswith('r'): continue
        if op=='lmw':
            for i in range(int(p[0][1:]),32): st.pop('r%d'%i,None)
            continue
        st.pop(p[0],None)
    return acc,calls
F={}
for path in glob.glob('build/SLSP01/obj/**/*.o',recursive=True):
    try: d=symex.disasm(path)
    except Exception as e: print(path,e); continue
    for n,(b,i) in d.items():
        F.setdefault(n,an(i,n))
# transitive: ext[n][arg] = list of (off,width,op,where)
E={n:{} for n in F}
for n,(acc,_) in F.items():
    for a,o,w,op,off in acc: E[n].setdefault(a,{})[(o,w)]=(op,n,off)
for it in range(6):
    ch=0
    for n,(_,calls) in F.items():
        for t,rs,off in calls:
            if t not in E: continue
            for r,(a,o) in rs.items():
                for (o2,w),v in list(E[t].get(int(r[1:]),{}).items()):
                    k=(o+o2,w); D=E[n].setdefault(a,{})
                    if k not in D and len(D)<400: D[k]=v; ch+=1
    print(it,ch)
    if not ch: break
pickle.dump(E,open(W+'/ext.pkl','wb')); print(len(E))
