#!/usr/bin/env python3
# glocal.py <cand-file>: for each "file line pct lbl fn" candidate, puts the global object in a local before the
# member call and reports the percent change of the unit's functions (one candidate at a time).
import re,sys,subprocess,os,glob
os.chdir('/home/claude/thelaststorydecomp')
def pct(unit):
    out=subprocess.run(['/home/claude/scratch/pct.sh',unit],capture_output=True,text=True).stdout
    d={}
    for l in out.split('\n'):
        p=l.split()
        if len(p)==2: d[p[1]]=float(p[0])
    return d
def gtype(lbl,src):
    for f in [src]+glob.glob('include/**/*.h',recursive=True):
        s=open(f,encoding='latin-1').read()
        m=re.search(r'extern "C" ([\w:]+)\s*\*\s*'+lbl+r'\b',s)
        if m: return m.group(1)
    if '::' in lbl:
        cls=lbl.rsplit('::',1)[0]
        return cls
    return None
for l in open(sys.argv[1]):
    f,line,p,lbl,fn=l.split()
    line=int(line); unit=f[4:-4]
    t=gtype(lbl,f)
    if not t: print('notype',f,line,lbl); continue
    src=open(f,encoding='latin-1').read(); L=src.split('\n')
    s=L[line-1]
    m=re.match(r'(\s*)(.*?)('+re.escape(lbl)+r')->',s)
    if not m: print('nomatch',f,line); continue
    ind=m.group(1)
    new=[ind+t+'* obj_unk = '+lbl+';', s.replace(lbl+'->','obj_unk->',1)]
    pre=pct(unit)
    L2=L[:line-1]+new+L[line:]
    open(f,'w',encoding='latin-1').write('\n'.join(L2))
    r=subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True,text=True)
    if 'Error' in r.stdout:
        print('err',f,line)
    else:
        post=pct(unit)
        ch=[(k,pre[k],post.get(k)) for k in pre if post.get(k)!=pre[k]]
        print(f,line,lbl,t,ch[:6],flush=True)
    open(f,'w',encoding='latin-1').write(src)
    subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True)
