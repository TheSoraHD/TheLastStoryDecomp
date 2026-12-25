# e.py: ed(unidad): compila la unidad entera con cambios en .cpp y cabeceras; est/raw de los simbolos
import sys,os,re,subprocess,shutil
sys.path.insert(0,'tools/decomp')
import clasdiff as C
V=C.V
class E:
    def __init__(s,unit,W='w'):
        s.unit=unit; s.W='/home/claude/scratch-E1/t/%s%d/'%(W,os.getpid()); shutil.rmtree(s.W,1); os.makedirs(s.W+'inc')
        src='src/%s.cpp'%unit; s.src=open(src,encoding='latin-1').read()
        c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
        c=c.replace(' -MMD ',' ').replace('-c %s'%src,'-c %sx.cpp'%s.W).replace('-i include','-i %sinc -i %s -i include'%(s.W,os.path.dirname(src)),1)
        s.cmd=re.sub(r'-o \S+$','-o %sx.o'%s.W,c); s.T=V.Obj('build/SLSP01/obj/%s.o'%unit)
    def comp(s,subs,hdr={},src=None):
        t=src or s.src
        for a,b in subs:
            assert t.count(a)>=1,a[:80]
            t=t.replace(a,b)
        shutil.rmtree(s.W+'inc'); os.makedirs(s.W+'inc')
        for h,l in hdr.items():
            x=open('include/'+h,encoding='latin-1').read()
            for a,b in l:
                assert x.count(a)>=1,a[:80]
                x=x.replace(a,b)
            os.makedirs(os.path.dirname(s.W+'inc/'+h),exist_ok=True); open(s.W+'inc/'+h,'w',encoding='latin-1').write(x)
        open(s.W+'x.cpp','w',encoding='latin-1').write(t)
        if os.path.exists(s.W+'x.o'): os.remove(s.W+'x.o')
        r=subprocess.run(s.cmd,shell=True,capture_output=True,text=True)
        if not os.path.exists(s.W+'x.o'): z=re.sub(r'\s+#?\s*',' ',r.stdout+r.stderr); print('ERR',[z[max(0,m.start()-150):m.start()+200] for m in re.finditer('Error:',z)][:2]); return None
        o=V.Obj(s.W+'x.o'); s.T.other,o.other=o,s.T; return o
    def m(s,o,syms):
        R=[]
        for q in syms:
            x=V.disasm(s.T,q)
            if q not in o.syms: R.append((9999,9999)); continue
            y=V.disasm(o,q); R.append((C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y)))
        return R
    def all(s,o):
        r={}
        for q in s.T.syms:
            if q in o.syms and not q.startswith(('@','lbl_','.','__vt','__RTTI')):
                try: a=s.m(o,[q])[0]
                except Exception: continue
                if a!=(0,0): r[q]=a
        return r
def show(o,q,pats):
    y=V.disasm(o,q); return [l for l in y if any(p in l for p in pats)]
