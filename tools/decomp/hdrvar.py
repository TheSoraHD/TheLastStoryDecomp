# hdr.py header unit sym variants.py : cada variante = lista de (fichero, old, new)
import sys,subprocess
u,sym,vf=sys.argv[1:4]
exec(open(vf).read())   # V = {nombre: [(fich,old,new),...]}
files={f for v in V.values() for f,_,_ in v}; orig={f:open(f,encoding='latin-1').read() for f in files}
def run(y):
    x=subprocess.run(['python3','tools/decomp/estdiff.py',u,y,'--max','0'],capture_output=True,text=True).stdout.split(); return x[1]+'/'+x[3] if len(x)>3 else '?'
try:
    for n,v in V.items():
        t=dict(orig); bad=''
        for f,o,w in v:
            if t[f].count(o)!=1: bad='x%d %s'%(t[f].count(o),o[:40])
            t[f]=t[f].replace(o,w)
        if bad: print(n,bad); continue
        for f in files: open(f,'w',encoding='latin-1').write(t[f])
        r=subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True,text=True)
        print(n,'FAIL '+r.stdout[-200:].replace('\n',' ') if r.returncode else ' '.join(run(y) for y in [sym]+sys.argv[4:]),flush=True)
finally:
    for f in files: open(f,'w',encoding='latin-1').write(orig[f])
    subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True)
