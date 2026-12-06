#!/usr/bin/env python3
# mirrorscan2.py: functions 98-100% whose differing stack slots map mostly in reverse order (candidate: one inline
# level off, e.g. a weak copy that is another method calling the template). (familias3-20261206) MIT licence.
# mirrorscan: functions 98-100% whose differing stack slots map in reverse order (candidate: one inline level off)
import os,json,re,sys,os
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))); sys.path.insert(0,'tools/decomp')
from scanlib import unit_diff
rep=json.load(open('build/SLSP01/report.json'))['units']
for u in rep:
    fs={f['name']:f.get('fuzzy_match_percent',0) for f in u.get('functions',[]) if 98<=f.get('fuzzy_match_percent',0)<100}
    if not fs: continue
    d=unit_diff(u['name'][5:])
    if not d: continue
    L={s['name']:s.get('instructions',[]) for s in d['left']['symbols'] if 'instructions' in s}
    R={s['name']:s.get('instructions',[]) for s in d['right']['symbols'] if 'instructions' in s}
    for n in fs:
        if n not in L or n not in R: continue
        pairs={}
        for a,b in zip(L[n],R[n]):
            fa=(a.get('instruction') or {}).get('formatted','') if isinstance(a.get('instruction'),dict) else ''
            fb=(b.get('instruction') or {}).get('formatted','') if isinstance(b.get('instruction'),dict) else ''
            ma=re.findall(r'(-?0x[0-9a-f]+)\(r1\)',fa); mb=re.findall(r'(-?0x[0-9a-f]+)\(r1\)',fb)
            for x,y in zip(ma,mb):
                if x!=y: pairs.setdefault(int(x,16),set()).add(int(y,16))
        if len(pairs)>=3:
            ks=sorted(pairs); vs=[min(pairs[k]) for k in ks]
            inv=sum(1 for i in range(len(vs)) for j in range(i+1,len(vs)) if vs[i]>vs[j]); tot=len(vs)*(len(vs)-1)//2
            if inv/tot>=0.7:
                print("%.2f %s %s %d %.2f"%(fs[n],u['name'][5:],n[:70],len(ks),inv/tot))
