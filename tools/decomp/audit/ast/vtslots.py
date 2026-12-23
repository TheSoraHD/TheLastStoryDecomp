# MIT licence. slots of every declared class against the original vtable of that name, also when our unit does not emit it
import sys,glob,re,collections,os
W=os.environ.get('ASTWORK','/home/claude/scratch/ast')
from elftools.elf.elffile import ELFFile
# polymorphic classes: slots by class; views = classes whose vtable is not in symbols.txt
import glob,re,collections
R={}
for f in glob.glob(W+'/facts/*.t'):
    for l in open(f):
        if l[0]=='R':
            x=l.rstrip('\n').split('\t'); R.setdefault((x[1],x[2]),x)
vt=set()
def dec(n):
    k=1;r=n;cls=[]
    if r[0]=='Q': k=int(r[1]); r=r[2:]
    for _ in range(k):
        mm=re.match(r'\d+',r); 
        if not mm: return n
        L=int(mm.group(0)); r=r[len(mm.group(0)):]; cls.append(re.sub('<.*','',r[:L])); r=r[L:]
    return '::'.join(cls)
for l in open('config/SLSP01/symbols.txt'):
    m=re.match(r'^"?(?:__vt__|__RTTI__)([^" ]+)',l)
    if m: vt.add(dec(m.group(1)))
# original vtables
V={}
for p in glob.glob('build/SLSP01/obj/**/*.o',recursive=True):
    with open(p,'rb') as f:
        e=ELFFile(f); st=e.get_section_by_name('.symtab')
        if not st: continue
        rl=e.get_section_by_name('.rela.data')
        if not rl: continue
        rel={r['r_offset']:st.get_symbol(r['r_info_sym']).name for r in rl.iter_relocations()}
        di=e.get_section_index('.data')
        for s in st.iter_symbols():
            if s.name.startswith('__vt__') and s['st_shndx']==di:
                V[s.name[6:]]=[rel.get(s['st_value']+o) for o in range(8,s['st_size'],4)]
C=collections.defaultdict(list)
for (q,loc),x in R.items(): C[q].append(x)
def norm(t): return re.sub(r'<.*','',t)
def slots(x,d=0):
    out=[]
    if d>12: return None
    bs=[b for b in x[4].split(';') if b]
    # primary base: first polymorphic
    for b in bs[:1]:
        c=C.get(norm(b))
        if c:
            s=slots(c[0],d+1)
            if s: out=list(s)
    for v in x[5].split(';'):
        if not v: continue
        nm=v.split('@')[0]; ty=v.split('@',1)[1]; ty=re.sub(r'^[^(]*','',ty)
        ov=nm.endswith('^'); nm=nm.rstrip('^')
        if nm.startswith('~'): nm='~';ty=''
        hit=[i for i,s in enumerate(out) if s==(nm,ty) or (nm=='~' and s[0]=='~')]
        if not hit:
            if not ov: out.append((nm,ty))
        else: out[hit[0]]=(nm,ty)
    return out
def oname(s):
    if s is None: return None
    if s.startswith('__dt__'): return '~'
    if s=='__pure_virtual': return '*'
    return re.sub(r'^@\d+@','',s).split('__')[0]
n=0
for vn,sl in sorted(V.items()):
    q=dec(vn)
    for x in C.get(q,[]):
        s=slots(x)
        n+=1
        if not s: print('NOVIRT',vn,x[2]); continue
        bad=[]
        for i,(nm,ty) in enumerate(s):
            if i>=len(sl): bad.append((hex(8+4*i),nm,'beyond')); continue
            o=oname(sl[i])
            if o!=nm and o!='*' : bad.append((hex(8+4*i),nm,sl[i]))
        prim=len(sl)
        for i,e in enumerate(sl):
            if e is None or e.startswith('__RTTI'): prim=i;break
        if '<' not in vn and prim>len(s): bad.append(('short',len(s),'orig',prim))
        if bad: print(vn,x[2],bad[:4])
print(n)
