# idxsweep.py <unidad> <simbolo> <Clase> <funcion> [ns]: casts de indice ([(unsigned long)i], (unsigned int), (int)), tipo del
# contador y size()/mSize/mData, sitio a sitio (causas2-20261217 qQ)
import sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from bodysweep import *
import difflib
def run(U,S,cls,fn,ns='gmk',n=40,quiet=0):
    t=har.base(U,'full')
    q=r'(?:gmk::)?'
    m=re.search(r'\n((?:[\w:\*&<>]+ )*%s%s::%s\((.*?)\)(?: const)?(?:\s*:[^{]*?)? \{\n.*?\n\}\n)'%(q,cls,fn),t,re.S)
    if not m: print('no hallada',cls,fn); return
    body=m.group(1).replace('gmk::'+cls+'::','%s::'%cls); sig=body.split('{')[0].strip()
    V=[body]; N=['base']
    subs=[x for x in re.finditer(r'\[(\w+)\]',body) if not x.group(1).isdigit() and x.start()>len(sig)]
    casts=['(unsigned long)','(unsigned int)','(int)','(long)']
    for c in casts:
        for x in subs:
            V.append(body[:x.start()]+'[%s%s]'%(c,x.group(1))+body[x.end():]); N.append(c+body[max(0,x.start()-30):x.end()].replace('\n',' ')+' @%d'%x.start())
        for v in set(x.group(1) for x in subs): V.append(sig+' '+body[len(sig):].replace('[%s]'%v,'[%s%s]'%(c,v))); N.append(c+'todos '+v)
    # contadores
    for x in re.finditer(r'for \((int|unsigned int) (\w+) = 0; ([^;]*);',body):
        for ty in ('unsigned int','int','unsigned long','long'):
            if ty!=x.group(1): V.append(body[:x.start(1)]+ty+body[x.end(1):]); N.append('for '+ty+' '+x.group(0)[:50]+' @%d'%x.start())
    # size()/mSize y mData
    for a,b in ((r'(\w+)\.size\(\)',r'\1.mSize'),(r'(\w+)\.mSize',r'\1.size()'),(r'\.mData\[','['),(r'\.begin\(\)\[','.mData[')):
        for x in re.finditer(a,body): V.append(body[:x.start()]+re.sub(a,b,x.group(0))+body[x.end():]); N.append('%s->%s @%d %s'%(a,b,x.start(),body[max(0,x.start()-25):x.end()].replace('\n',' ')))
    # VecAssign / copias
    R=[]
    def comp(V,N):
        b=io.StringIO(); add=[]
        for k,v in enumerate(V):
            add.append('struct Xq%d : %s { %s; };\n'%(k,cls,sig.replace(cls+'::'+fn,'zf%d'%k))+v.replace(cls+'::'+fn,'Xq%d::zf%d'%(k,k)))
        with contextlib.redirect_stdout(b): r=har.run(U,S,t+('\nnamespace %s {\n'%ns if ns else '\n')+'\n'.join(add)+('\n}\n' if ns else ''),N)
        return r,b.getvalue()
    for i in range(0,len(V),n):
        r,o=comp(V[i:i+n],N[i:i+n])
        if r is None:
            if n>1 and len(V[i:i+n])>1:
                for j in range(i,min(i+n,len(V)),5):
                    r2,o2=comp(V[j:j+5],N[j:j+5])
                    if r2: R+=r2
            elif not quiet: print(o[:400])
        else: R+=r
    R.sort(key=lambda a:a[0]); B=[r for r in R if r[2]=='base']; b0=B[0][0] if B else None
    print('##',U,fn,'base',(B[0][0],B[0][1]) if B else None,len(V))
    seen=set()
    for c,e,nm,y in R:
        if b0 is not None and c>=b0 and not(B and e<B[0][1]): continue
        if tuple(y) in seen: continue
        seen.add(tuple(y)); print('  ',c,e,nm)
        if len(seen)>5: break
if __name__=='__main__': run(*sys.argv[1:])
