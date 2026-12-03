#!/usr/bin/env python3
# gu_union.py: resuelve un conflicto de config/SLSP01/game_units.json: union por name (theirs gana en entradas tocadas por ellos)
import json,subprocess
f='config/SLSP01/game_units.json'
g=lambda s:json.loads(subprocess.run(['git','show',':%d:%s'%(s,f)],capture_output=True,text=True).stdout)
b,o,t=g(1),g(2),g(3)
key=lambda L:{e['name']:e for e in L}
B,O,T=key(b),key(o),key(t)
res=[];seen=set()
for e in o:
    n=e['name'];seen.add(n)
    if n in T and T[n]!=B.get(n): res.append(T[n])
    else: res.append(e)
for e in t:
    if e['name'] not in seen and e['name'] not in B: res.append(e)
open(f,'w').write(json.dumps(res,indent=1,ensure_ascii=False)+('\n' if subprocess.run(['git','show',':2:'+f],capture_output=True,text=True).stdout.endswith('\n') else ''))
print('game_units:',len(res))
