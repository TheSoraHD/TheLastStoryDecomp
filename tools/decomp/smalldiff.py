#!/usr/bin/env python3
# smalldiff.py: functions 97-100% with at most 6 differing instructions and the kinds of the differences.
# (familias3-20261206) MIT licence.
import os,json,sys,os
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))); sys.path.insert(0,'tools/decomp')
from scanlib import unit_diff
rep=json.load(open('build/SLSP01/report.json'))['units']
for u in rep:
    fs={f['name']:f.get('fuzzy_match_percent',0) for f in u.get('functions',[]) if 97<=f.get('fuzzy_match_percent',0)<100}
    if not fs: continue
    d=unit_diff(u['name'][5:])
    if not d: continue
    R={s['name']:s.get('instructions',[]) for s in d['right']['symbols'] if 'instructions' in s}
    L={s['name']:s.get('instructions',[]) for s in d['left']['symbols'] if 'instructions' in s}
    for n in fs:
        if n not in R: continue
        k=sum(1 for i in range(max(len(L.get(n,[])),len(R[n]))) if (i<len(R[n]) and R[n][i].get('diff_kind')) or (i<len(L.get(n,[])) and L[n][i].get('diff_kind')))
        kinds=set((R[n][i].get('diff_kind') if i<len(R[n]) else None) for i in range(len(R[n])))
        if k<=6: print(k,"%.2f"%fs[n],u['name'][5:],n[:80],sorted(x for x in kinds if x))
