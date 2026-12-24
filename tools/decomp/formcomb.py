# formcomb.py <gen.py> <unidad> <simbolo> <maxk> [otros simbolos]: barrido de combinaciones de hasta maxk formas. gen.py deja
# en `s` el .cpp (puede anadir ayudantes) y en `O` un dict nombre -> (texto viejo unico, texto nuevo). Restaura el .cpp.
import sys,itertools,subprocess,os
g,u,sym,maxk=sys.argv[1:5]
exec(open(g).read())
p='src/%s.cpp'%u; base=s; orig=open(p,encoding='latin-1').read(); best=[]
extra=sys.argv[5:]
try:
  for r in range(0,int(maxk)+1):
    for c in itertools.combinations(O,r):
        t=base; ok=1
        for k in c:
            if t.count(O[k][0])!=1: ok=0;break
            t=t.replace(*O[k])
        if not ok: continue
        open(p,'w',encoding='latin-1').write(t)
        if subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True).returncode: print(c,'FAIL');continue
        out=[]
        for y in [sym]+extra:
            x=subprocess.run(['python3','tools/decomp/estdiff.py',u,y,'--max','0'],capture_output=True,text=True).stdout.split(); out.append((int(x[1]),int(x[3])) if len(x)>3 else None)
        best.append((out,c))
finally:
  open(p,'w',encoding='latin-1').write(orig)
  subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True)
  best.sort(key=lambda z:[(9999,9999) if w is None else (w[0]*3+w[1],) for w in z[0]])
  for b in best[:14]: print(*b)
  print('base',[b for b in best if not b[1]])
