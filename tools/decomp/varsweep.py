# varsweep.py: barrido rapido de variantes sin tocar build/ (1-3 s por variante). h=H(unidad,[simbolos]); h.t(texto) -> [(est,raw)];
# h.sweep({nombre:[(viejo,nuevo)..]}); h.combos([dim,..]); h.diff(); pairs(h) = pares de registros altos cruzados (baja aunque raw no se mueva).
# Compila en $TMPDIR. (causas6-20261224 qC2) MIT licence.
import subprocess,os,re,sys,itertools,collections
sys.path.insert(0,'tools/decomp')
import clasdiff as C, difflib
V=C.V
class H:
    def __init__(s,u,syms,tag='h'):
        s.u=u; s.b=os.path.basename(u); s.od='%s/%s_%d'%(os.environ.get('TMPDIR','/tmp'),tag,os.getpid()); os.makedirs(s.od,exist_ok=True)
        c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0].replace('-MMD','').replace('-c src/%s.cpp'%u,'-i src/%s -c %s/%s.cpp'%(os.path.dirname(u),s.od,s.b))
        s.cmd=re.sub(r'-o \S+$','-o '+s.od,c).replace('-maxerrors 1 ','-maxerrors 3 -w off ')
        s.T=V.Obj('build/SLSP01/obj/%s.o'%u); s.syms=[x if x in s.T.syms else [y for y in s.T.syms if y.startswith(x)][0] for x in syms]
        s.base=open('src/%s.cpp'%u,encoding='latin-1').read(); s.o=None
    def t(s,text):
        open(s.od+'/'+s.b+'.cpp','w',encoding='latin-1').write(text); o=s.od+'/'+s.b+'.o'
        if os.path.exists(o): os.remove(o)
        r=subprocess.run(s.cmd,shell=True,capture_output=True,text=True)
        if not os.path.exists(o): s.err=(r.stdout+r.stderr)[-900:]; return None
        O=V.Obj(o); s.T.other,O.other=O,s.T; s.o=O; res=[]
        for y in s.syms:
            a,b=V.disasm(s.T,y),V.disasm(O,y)
            if not a or not b: res.append((999,999)); continue
            res.append((C.cnt(C.norm(a,1,1),C.norm(b,1,1)),C.cnt(a,b)))
        return res
    def diff(s,sym=0,mx=12,raw=0):
        a,b=V.disasm(s.T,s.syms[sym]),V.disasm(s.o,s.syms[sym]); p,q=(a,b) if raw else (C.norm(a,1,1),C.norm(b,1,1)); n=0
        for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,p,q,autojunk=False).get_opcodes():
            if g=='equal': continue
            n+=1
            if n>mx: print('  ...'); break
            print('@@ %d %s'%(i1,a[i1-1] if i1 else ''))
            for k in a[i1:i2][:16]: print('  - '+k)
            for k in b[j1:j2][:16]: print('  + '+k)
    def rep(s,t,prs):
        for a,b in prs:
            if t.count(a)!=1: raise ValueError('x%d: %s'%(t.count(a),a[:70]))
            t=t.replace(a,b)
        return t
    def sweep(s,D,base=None,show=20,q=0):
        """D: dict name->[(old,new)..]"""
        base=base or s.base; R=[('base',s.t(base))]; 
        for k,p in D.items():
            try: x=s.rep(base,p)
            except ValueError as e: print(k,e); continue
            r=s.t(x)
            if r is None: print(k,'FAIL',s.err[-300:].replace('\n',' | ')); continue
            R.append((k,r))
        for k,r in sorted(R,key=lambda z:sum(e*3+w for e,w in z[1]))[:show]: print(r,k)
        sys.stdout.flush(); return R
    def combos(s,dims,base=None,show=15):
        """dims: list of lists of [(name,[(old,new)..])]"""
        D={}
        for c in itertools.product(*dims): D['+'.join(n for n,_ in c)]=[p for _,ps in c for p in ps]
        return s.sweep(D,base,show)
RR=re.compile(r'\b([rf])(\d+)\b')
def pairs(h,sym=0,lo=13):
    a,b=V.disasm(h.T,h.syms[sym]),V.disasm(h.o,h.syms[sym]); p,q=C.norm(a,1,1),C.norm(b,1,1); X=collections.Counter()
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,p,q,autojunk=False).get_opcodes():
        if g=='equal':
            for x,y in zip(a[i1:i2],b[j1:j2]):
                for (c,m),(d,n) in zip(RR.findall(x),RR.findall(y)):
                    if m!=n and int(m)>=lo: X[c+m+'<-'+d+n]+=1
    return X
