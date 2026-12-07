#!/usr/bin/env python3
import re,sys,subprocess,os
os.chdir('/home/claude/thelaststorydecomp')
def pct(unit):
    out=subprocess.run(['/home/claude/scratch/pct.sh',unit],capture_output=True,text=True).stdout
    d={}
    for l in out.split('\n'):
        p=l.split()
        if len(p)==2: d[p[1]]=float(p[0])
    return d
for l in open(sys.argv[1]):
    f,line,p=l.split(); line=int(line); unit=f[4:-4]
    src=open(f,encoding='latin-1').read(); L=src.split('\n')
    m=re.match(r'(\s+)(atn::Vector3|atn::Matrix3x4|Color4f_unk|atn::Vector2_unk) (\w+) = (.*);$',L[line-1])
    if not m: print('nomatch',f,line); continue
    ind,t,v,e=m.groups()
    pre=pct(unit)
    L2=L[:line-1]+[ind+t+' '+v+';',ind+v+' = '+e+';']+L[line:]
    open(f,'w',encoding='latin-1').write('\n'.join(L2))
    r=subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True,text=True)
    if 'Error' in r.stdout: print('err',f,line,flush=True)
    else:
        post=pct(unit)
        ch=[(k[:45],pre[k],post.get(k)) for k in pre if post.get(k)!=pre[k]]
        print(f,line,ch[:4],flush=True)
    open(f,'w',encoding='latin-1').write(src)
    subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True)
