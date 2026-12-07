#!/usr/bin/env python3
# cref.py <cands>: "file helper": rewrites the scalar by-value parameters of a local inline helper as const&
# and reports the percent changes of the unit.
import re,sys,subprocess,os
os.chdir('/home/claude/thelaststorydecomp')
def pct(unit):
    out=subprocess.run(['/home/claude/scratch/pct.sh',unit],capture_output=True,text=True).stdout
    d={}
    for l in out.split('\n'):
        p=l.split()
        if len(p)==2: d[p[1]]=float(p[0])
    return d
seen=set()
for l in open(sys.argv[1]):
    f,h=l.split()[:2]
    if (f,h) in seen: continue
    seen.add((f,h)); unit=f[4:-4]
    src=open(f,encoding='latin-1').read()
    m=re.search(r'\n((?:static )?inline [\w:<>*& ]+?\b'+h+r')\(([^)]*)\)',src)
    if not m: print('nohelper',f,h); continue
    params=m.group(2)
    newp=[]; ch=False
    for p in [x.strip() for x in params.split(',') if x.strip()]:
        mm=re.match(r'^(const )?((?:unsigned )?(?:int|float|short|char|bool|long|double|[\w:]+\*))\s+(\w+)$',p)
        if mm and '&' not in p:
            newp.append('const '+mm.group(2)+'& '+mm.group(3)) if not mm.group(1) else newp.append(p.replace(mm.group(3),'& '+mm.group(3),1) if False else 'const '+mm.group(2)+'& '+mm.group(3))
            ch=True
        else: newp.append(p)
    if not ch: print('noscalar',f,h); continue
    s2=src[:m.start(2)]+', '.join(newp)+src[m.end(2):]
    pre=pct(unit)
    open(f,'w',encoding='latin-1').write(s2)
    r=subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True,text=True)
    if 'Error' in r.stdout: print('err',f,h,flush=True)
    else:
        post=pct(unit)
        chg=[(k[:45],pre[k],post.get(k)) for k in pre if post.get(k)!=pre[k]]
        print(f,h,chg[:5],flush=True)
    open(f,'w',encoding='latin-1').write(src)
    subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True)
