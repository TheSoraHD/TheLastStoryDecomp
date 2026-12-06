#!/usr/bin/env python3
# rttiorder.py: units not linked whose common __vt__/__RTTI__ objects come in another order in .data (MWCC writes them
# in reverse order of class definition). (familias3-20261206) MIT licence.
# rttiorder.py: units (not matching) whose common __vt__/__RTTI__ objects in .data come in another order
import os,json,subprocess,os,re
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')))
gu=json.load(open('config/SLSP01/game_units.json'))
rep={u['name'][5:]:u for u in json.load(open('build/SLSP01/report.json'))['units']}
def order(o):
    out=subprocess.run(['build/binutils/powerpc-eabi-objdump','-t',o],capture_output=True,text=True).stdout
    l=[]
    for x in out.split('\n'):
        p=x.split()
        if len(p)>=5 and '.data' in x and (p[-1].startswith('__vt__') or p[-1].startswith('__RTTI__')):
            l.append((int(p[0],16),p[-1]))
    return [n for a,n in sorted(l)]
for g in gu:
    if g.get('matching'): continue
    u=g['name'].rsplit('.',1)[0]
    a='build/SLSP01/obj/%s.o'%u; b='build/SLSP01/src/%s.o'%u
    if not (os.path.exists(a) and os.path.exists(b)): continue
    oa=order(a); ob=order(b); com=set(oa)&set(ob)
    ca=[x for x in oa if x in com]; cb=[x for x in ob if x in com]
    if ca!=cb:
        fs=rep.get(u,{}).get('functions',[]); n=sum(1 for f in fs if f.get('fuzzy_match_percent',0)<100)
        print(n,u,' '.join(x.replace('__RTTI__','R:').replace('__vt__','V:') for x in ca)[:150],'|',' '.join(x.replace('__RTTI__','R:').replace('__vt__','V:') for x in cb)[:150])
