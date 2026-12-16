#!/usr/bin/env python3
# var.py <unit> <symbol> <variants-file>: run from the root of your copy.
# variants-file: blocks "old\n===\nnew\n%%%" ; each block is ONE variant (may contain several old/new pairs
# separated by lines "+++"). Every variant starts from src/<unit>.cpp.bak (created from the .cpp if missing),
# builds only the unit (ninja -j1) and prints the match percent of <symbol>. The .cpp is restored from .bak at the end
# unless --keep N (keep variant N, 1-based). --norm also prints normpct.py (the @N labels and branch targets
# normalised: a variant that renumbers the pool keeps its value). --est prints est/raw (clasdiff.py; immune to @N).
import sys,subprocess,os,shutil
u,sym,vf=sys.argv[1:4]; keep=int(sys.argv[sys.argv.index('--keep')+1]) if '--keep' in sys.argv else 0
src=sys.argv[sys.argv.index('--file')+1] if '--file' in sys.argv else 'src/%s.cpp'%u; bak=src+'.bak'
if not os.path.exists(bak): shutil.copy(src,bak)
base=open(bak,encoding='latin-1').read()
blocks=[b.strip('\n') for b in open(vf,encoding='latin-1').read().split('%%%') if b.strip()]
BASE={}
def er():  # est/raw de clasdiff.py (--est): 0/0 = igual
    if '--est' not in sys.argv: return ''
    r=subprocess.run(['python3','tools/decomp/estdiff.py',u,sym,'--max','0'],capture_output=True,text=True).stdout.split()
    return ' est %s raw %s'%(r[1],r[3]) if len(r)>3 else ' est ?'
def pct():
    r=subprocess.run(['build/tools/objdiff-cli','diff','-p','.','-u','main/'+u,'-o','-','--format','json-pretty'],capture_output=True,text=True)
    import json
    try: d=json.loads(r.stdout)
    except Exception: return None
    P={s.get('name'):s.get('match_percent') for s in d.get('left',{}).get('symbols',[]) if s.get('match_percent') is not None and 'instructions' in s}
    if not BASE: BASE.update(P)
    elif '--est' in sys.argv:  # otras funciones de la unidad que suben o bajan con la variante (@N sin re-emparejar incluido)
        o=['%s %.2f->%.2f'%(n[:24],BASE[n],P.get(n,0)) for n in BASE if n!=sym and abs(P.get(n,0)-BASE[n])>0.004]
        if o: print('   otras (%d):'%len(o),'; '.join(o[:3]))
    return P.get(sym)
def build(text):
    open(src,'w',encoding='latin-1').write(text)
    r=subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True,text=True)
    return r.returncode==0, r.stdout[-400:]
def npct():
    if '--norm' not in sys.argv: return ''
    r=subprocess.run(['python3','tools/decomp/normpct.py',u,sym],capture_output=True,text=True).stdout.split()
    return ' norm %s'%(r[0] if r else '?')
ok,_=build(base); print('base', pct() if ok else 'BUILD FAIL', npct() if ok else '', er() if ok else '')
for i,b in enumerate(blocks,1):
    t=base; bad=None
    for pair in b.split('\n+++\n'):
        old,new=pair.split('\n===\n')
        if t.count(old)!=1: bad='old x%d'%t.count(old); break
        t=t.replace(old,new)
    if bad: print(i,bad); continue
    ok,out=build(t); print(i, pct() if ok else 'BUILD FAIL '+out.strip().split('\n')[-1][:150], npct() if ok else '', er() if ok else '')
final=base
if keep:
    t=base
    for pair in blocks[keep-1].split('\n+++\n'):
        old,new=pair.split('\n===\n'); t=t.replace(old,new)
    final=t
build(final); os.remove(bak)
print('kept',keep if keep else 'base')
