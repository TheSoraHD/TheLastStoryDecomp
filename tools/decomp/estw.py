"""estw.py <unidad> <prefijo> [desde hasta]: est/raw y posicion de cada trozo; con rango hex, el asm original al lado del nuestro (! estructura, ~ registros). (causas7-20261224 qG2)"""
import sys,os,re,subprocess,difflib
sys.path.insert(0,'tools/decomp')
import clasdiff as C
V=C.V
TMP=os.environ['TMPDIR']
class U:
    def __init__(s,unit,sym,our=None):
        s.unit=unit; s.path='src/%s.cpp'%unit; s.base=open(s.path,encoding='latin-1').read()
        s.T=V.Obj('build/SLSP01/obj/%s.o'%unit); s.sym=[x for x in s.T.syms if x.startswith(sym)][0]; s.our=our or sym
        s.W=TMP+'/w%d'%os.getpid(); os.makedirs(s.W,exist_ok=True)
        cmd=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
        cmd=cmd.replace(' -MMD ',' ').replace('-c src/%s.cpp'%unit,'-c %s/t.cpp'%s.W); cmd=re.sub(r'-o \S+$','-o %s/t.o'%s.W,cmd)
        s.cmd=cmd.replace('-i include','-i %s -i include'%os.path.dirname(s.path),1)
    def comp(s,t):
        open(s.W+'/t.cpp','w',encoding='latin-1').write(t)
        if os.path.exists(s.W+'/t.o'): os.remove(s.W+'/t.o')
        r=subprocess.run(s.cmd,shell=True,capture_output=True,text=True)
        if not os.path.exists(s.W+'/t.o'): return None,(r.stdout+r.stderr)[:900]
        o=V.Obj(s.W+'/t.o'); s.T.other,o.other=o,s.T
        c=[x for x in o.syms if x.startswith(s.our)]
        if not c: return None,'no sym'
        return (V.disasm(s.T,s.sym),V.disasm(o,c[0])),''
    def run(s,subs,name='',show=0,rng=None,chunks=0):
        t=s.base
        for a,b in subs:
            if t.count(a)!=1: print(name,'OLD x%d'%t.count(a),a[:70]); return
            t=t.replace(a,b)
        r,e=s.comp(t)
        if not r: print(name,'FAIL',e); return
        x,y=r; nx,ny=C.norm(x,1,1),C.norm(y,1,1)
        ch=[(i1,max(i2-i1,j2-j1)) for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,nx,ny,autojunk=False).get_opcodes() if g!='equal']
        print(name,'est %d raw %d (%d/%d) trozos %d'%(C.cnt(nx,ny),C.cnt(x,y),len(x),len(y),len(ch)),' '.join('%X:%d'%(a*4,b) for a,b in ch[:40]) if chunks else '',flush=True)
        if show: side(x,y,nx,ny,rng)
def side(x,y,nx,ny,rng):
    lo,hi=rng or (0,1<<30)
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,nx,ny,autojunk=False).get_opcodes():
        for k in range(max(i2-i1,j2-j1)):
            a=x[i1+k] if i1+k<i2 else ''; b=y[j1+k] if j1+k<j2 else ''
            p=(i1+min(k,max(0,i2-i1-1)))*4
            if lo<=p<=hi: print('%5X %s %-52s %s'%(p,'!' if g!='equal' else ('~' if a!=b else ' '),short(a),short(b) if a!=b else ''))
def short(a): return a.replace('R_PPC_','').replace('EMB_SDA21:','')[:62]
def main():
    a=sys.argv[1:]; u=U(a[0],a[1])
    if len(a)>3: u.run([],'base',1,(int(a[2],16),int(a[3],16)))
    else: u.run([],'base',chunks=1)
if __name__=='__main__': main()
