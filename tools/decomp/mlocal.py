#!/usr/bin/env python3
# mlocal.py <cand>: "file line pct Class member fn": puts this->member in a local of its declared type before the
# member call and reports the percent change (one site at a time).
import re,sys,subprocess,os,glob
os.chdir('/home/claude/thelaststorydecomp')
sys.path.insert(0,'/home/claude/scratch/tools')
def pct(unit):
    out=subprocess.run(['/home/claude/scratch/pct.sh',unit],capture_output=True,text=True).stdout
    d={}
    for l in out.split('\n'):
        p=l.split()
        if len(p)==2: d[p[1]]=float(p[0])
    return d
hdrs={}
for h in glob.glob('include/**/*.h',recursive=True)+glob.glob('src/**/*.cpp',recursive=True):
    try: hdrs[h]=open(h,encoding='latin-1').read()
    except: pass
def mtype(cls,mem):
    for h,s in hdrs.items():
        for m in re.finditer(r'(?:class|struct) '+cls+r'\b[^;{]*\{',s):
            st=m.end(); depth=1; i=st
            while i<len(s) and depth>0:
                if s[i]=='{': depth+=1
                elif s[i]=='}': depth-=1
                i+=1
            body=s[st:i]
            mm=re.search(r'\n\s*([\w:<>]+(?:\s*<[^;]*?>)?)\s*\*\s*'+mem+r'\s*;',body)
            if mm: return mm.group(1)
    return None
for l in open(sys.argv[1]):
    f,line,p,cls,mem,fn=l.split()
    line=int(line); unit=f[4:-4]
    t=mtype(cls,mem)
    if not t: print('notype',f,line,cls,mem,flush=True); continue
    src=open(f,encoding='latin-1').read(); L=src.split('\n')
    s=L[line-1]
    m=re.match(r'(\s*)',s); ind=m.group(1)
    if (mem+'->') not in s: print('nomatch',f,line); continue
    new=[ind+t+'* obj_unk = '+mem+';', s.replace(mem+'->','obj_unk->',1)]
    pre=pct(unit)
    open(f,'w',encoding='latin-1').write('\n'.join(L[:line-1]+new+L[line:]))
    r=subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True,text=True)
    if 'Error' in r.stdout: print('err',f,line,t,flush=True)
    else:
        post=pct(unit)
        ch=[(k[:45],pre[k],post.get(k)) for k in pre if post.get(k)!=pre[k]]
        print(f,line,mem,t,ch[:4],flush=True)
    open(f,'w',encoding='latin-1').write(src)
    subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True)
