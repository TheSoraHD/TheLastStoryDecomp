#!/usr/bin/env python3
# logicscan.py: functions 90-100% with conditional branches of another sense (beq/bne...) in the diff; mostly block
# layout, but the list is where logic differences hide (port). (familias3-20261206) MIT licence.
import os,json,sys,os,re
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))); sys.path.insert(0,'tools/decomp')
from scanlib import unit_diff
rep=json.load(open('build/SLSP01/report.json'))['units']
BR=re.compile(r'^(b(eq|ne|lt|le|gt|ge|ns|so)|cmp|subf|add|xor|and|or|neg)')
for u in rep:
    fs={f['name']:f.get('fuzzy_match_percent',0) for f in u.get('functions',[]) if 90<=f.get('fuzzy_match_percent',0)<100}
    if not fs: continue
    d=unit_diff(u['name'][5:])
    if not d: continue
    L={s['name']:s.get('instructions',[]) for s in d['left']['symbols'] if 'instructions' in s}
    R={s['name']:s.get('instructions',[]) for s in d['right']['symbols'] if 'instructions' in s}
    for n in fs:
        if n not in L or n not in R: continue
        hits=[]
        for a,b in zip(L[n],R[n]):
            if (a.get('diff_kind')=='DIFF_OP_MISMATCH') or (b.get('diff_kind')=='DIFF_OP_MISMATCH'):
                fa=(a.get('instruction') or {}).get('formatted','') if isinstance(a.get('instruction'),dict) else ''
                fb=(b.get('instruction') or {}).get('formatted','') if isinstance(b.get('instruction'),dict) else ''
                ma=fa.split(' ')[0]; mb=fb.split(' ')[0]
                if ma[:1]=='b' and mb[:1]=='b' and ma!=mb:
                    hits.append('%s|%s'%(fa,fb))
        if hits: print("%.2f %s %s %d %s"%(fs[n],u['name'][5:],n[:60],len(hits),' ; '.join(hits[:2])))
