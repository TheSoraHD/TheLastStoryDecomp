#!/usr/bin/env python3
"""igual.py <unit...> | TODO=1 igual.py: builds the units (or everything) and compares each object with the one of a reference
copy of the repo already built ($MAINREF, by default ../mainref): bytes of every section and relocations, whatever the numbers of the
compiler labels (@N, name$N). IGUAL = main.dol does not change. ENUM = only the number of the enum of chr/control_appear moved
(enumcount.py). J=N sets the jobs of ninja."""
import os,re,subprocess,sys
from concurrent.futures import ProcessPoolExecutor as P
from sobra import elf
M=os.path.abspath(os.environ.get('MAINREF','../mainref'))+'/'
def norm(e):
    s,x=e
    f=lambda t: re.sub(r'\$\d+','$#',t) if isinstance(t,str) else t
    r=[]
    for n,v in s:
        r.append((n,tuple((o,k,f(t),a) for o,k,t,a in v)) if n.startswith('.rela') else (n,v))
    return r,{(re.sub(r'\$\d+','$#',a),)+tuple(z) for a,*z in x}
def one(o):
    if not os.path.exists(M+o): return o,'NUEVO'
    a,b=open(o,'rb').read(),open(M+o,'rb').read()
    if a==b: return o,0
    try: ea,eb=norm(elf(o)),norm(elf(M+o))
    except Exception as e: return o,repr(e)
    if ea==eb: return o,0
    if 'control_appear' in o:
        z=lambda t: re.sub(rb'enum\$\d+',b'enum$#',t)
        if [(n,z(v) if isinstance(v,bytes) else v) for n,v in ea[0]]==[(n,z(v) if isinstance(v,bytes) else v) for n,v in eb[0]]: return o,'ENUM (lo ajusta el coordinador)'
    if ea[0]==eb[0]: return o,'SIMBOLOS (bytes iguales) '+str(sorted(ea[1]^eb[1])[:4])
    return o,'DISTINTO '+','.join(sorted({n for (n,v),(m,w) in zip(ea[0],eb[0]) if (n,v)!=(m,w)}) or ['secciones'])
if __name__=='__main__':
    todo=os.environ.get('TODO')
    U=[re.sub(r'^src/|\.cpp$','',u) for u in sys.argv[1:]]
    t=['all_source'] if todo else ['build/SLSP01/src/%s.o'%u for u in U]
    r=subprocess.run(['ninja','-j'+os.environ.get('J','1'),'-k','0']+t,capture_output=True,text=True)
    err=[l for l in r.stdout.split('\n') if re.search(r'FAILED|Error|error:|#\s+\S',l)]
    if r.returncode: print('NO COMPILA'); print('\n'.join(l[:200] for l in r.stdout.split('\n') if l.strip() and not l.startswith(('[','/home')))[:2500])
    O=t if not todo else [os.path.join(d,f) for d,_,fs in os.walk('build/SLSP01/src') for f in fs if f.endswith('.o')]
    O=[o for o in O if os.path.exists(o)]
    w=re.findall(r'warning',r.stdout,re.I)
    if w: print('avisos en esta compilacion:',len(w))
    with P(2) as p: R=[(o,x) for o,x in p.map(one,O,chunksize=16) if x]
    for o,x in R: print(o[17:-2],x)
    print('IGUAL' if not R and not r.returncode else 'HAY DIFERENCIAS',len(O),'objetos')
    sys.exit(bool(R or r.returncode))
