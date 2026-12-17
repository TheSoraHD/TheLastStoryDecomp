# bodysweep.py (causas2-20261217 qQ): barre combinaciones de trozos de UNA funcion sobre har.py (cientos por compilacion).
#   from bodysweep import *
#   sweep(unidad, simbolo, Clase, funcion, [(trozo, [formas...]), ...], ns='gmk', pre='ayudantes static inline', lim=2, n=40)
# La tupla del resultado es la forma de cada dimension (0 = la del fuente). lim: cambios a la vez. cls='' = funcion libre.
# OJO: las copias son metodos de una clase derivada: pasar `this` a un ayudante WaitObject* mete una copia; confirmar con var.py.
import sys,re,itertools
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import har,io,contextlib
def sweep(U,S,cls,fn,dims,pre='',ns=None,n=200,top=8,show=1,t=None,maxn=6000,ret='void',lim=None):
    t=t or har.base(U,'full')
    if not cls:
        m=re.search(r'\n((?:extern "C" |static |inline )*([\w\*& ]+ )%s(\(.*?\)) \{\n.*?\n\}\n)'%fn,t,re.S); body=m.group(1)
    else: m=re.search(r'\n((?:[\w:\*&<>, ]+ )%s::%s\((.*?)\)( const)? \{\n.*?\n\}\n)'%(cls,fn),t,re.S)
    body=m.group(1)
    sig=body.split('{')[0]
    for o,_ in dims: assert body.count(o)>=1,(body.count(o),o)
    vs=[]
    for c in itertools.product(*[range(len(v)+1) for _,v in dims]):
        if lim and sum(1 for q in c if q)>lim: continue
        b=body
        for (o,v),q in zip(dims,c):
            if q: b=b.replace(o,v[q-1])
        vs.append((str(c),b))
    print(len(vs)); R=[]; vs=vs[:maxn]
    #short=cls.split('::')[-1]
    for q in range(0,len(vs),n):
        s=io.StringIO(); add=[]
        for k,(nm,b) in enumerate(vs[q:q+n]):
            d=sig.replace(cls+'::'+fn,'zf%d'%k).strip()
            if not cls: add.append(b.replace('extern "C" ','',1).replace(fn+'(','zf%d('%k).replace('ZZ','%d'%k)); continue
            add.append('struct Xq%d : %s { %s; };\n'%(k,cls,d)+b.replace(cls+'::'+fn,'Xq%d::zf%d'%(k,k)).replace('ZZ','%d'%k))
        tx=t+(('\nnamespace %s {\n'%ns) if ns else '\n')+pre+'\n'.join(add)+('\n}\n' if ns else '')
        with contextlib.redirect_stdout(s): r=har.run(U,S,tx,[v[0] for v in vs[q:q+n]],top=2)
        if r is None: print(s.getvalue()[:900]); return
        R+=r
    R.sort(key=lambda a:a[0]); seen=set()
    for c,e,nm,y in R:
        if tuple(y) in seen: continue
        seen.add(tuple(y)); print('raw',c,'est',e,nm)
        if len(seen)>=top: break
    if show:
        T=har.V.Obj('build/SLSP01/obj/%s.o'%U); x=har.V.disasm(T,S); y=R[0][3]
        import difflib
        for g,i1,i2,j1,j2 in list(difflib.SequenceMatcher(None,x,y,autojunk=False).get_opcodes())[:40]:
            if g!='equal': print('@@',i1,x[i1:i2][:8],'|',y[j1:j2][:8])
    return R
