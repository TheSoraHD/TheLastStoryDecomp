#!/usr/bin/env python3
# normpct.py <unit> <symbol>: share of identical instructions (position by position, objdiff alignment) after
# replacing the @N labels by @N: a variant that only renumbers the pool keeps its value. Run from the repo root.
import json,subprocess,sys,re
u,s=sys.argv[1],sys.argv[2]
d=json.loads(subprocess.run(['build/tools/objdiff-cli','diff','-p','.','-u','main/'+u,s,'-o','-','--format','json-pretty'],capture_output=True,text=True).stdout)
def ins(side):
    for x in d[side]['symbols']:
        if x['name']==s: return [i.get('instruction',{}).get('formatted','') if i.get('instruction') else None for i in x.get('instructions',[])]
O=ins('left'); M=ins('right')
n=max(len(O),len(M)); same=0
def norm(t):
    t=re.sub(r'@\d+','@N',t or '')
    return re.sub(r'^(b|beq|bne|blt|bgt|ble|bge|bdnz|bdz|bns|bso)(\+|-)? 0x[0-9a-f]+$',r'\1 X',t)
bad=[]
for a,b in zip(O,M):
    if a is not None and b is not None and norm(a)==norm(b): same+=1
    else: bad.append((a,b))
print('%.3f %d/%d'%(100.0*same/n,same,n))
if '-v' in sys.argv:
    for a,b in bad[:30]: print('  %-40s | %s'%(a,b))
