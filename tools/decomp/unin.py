#!/usr/bin/env python3
# unin.py: expands by hand the small local inline helpers (one return expression) at their call sites inside
# the functions under 95 % of the same file, one helper and function at a time, and reports the percent change.
import re,sys,subprocess,os,glob
os.chdir('/home/claude/thelaststorydecomp')
def pct(unit):
    out=subprocess.run(['/home/claude/scratch/pct.sh',unit],capture_output=True,text=True).stdout
    d={}
    for l in out.split('\n'):
        p=l.split()
        if len(p)==2: d[p[1]]=float(p[0])
    return d
helper_re=re.compile(r'\n(?:static )?inline [\w:<>*& ]+?\b(\w+_unk)\(([^)]*)\)(?: const)? \{\s*\n?\s*return ([^;]+);\s*\n?\}')
def split_args(a):
    out=[];depth=0;cur=''
    for ch in a:
        if ch in '([': depth+=1
        if ch in ')]': depth-=1
        if ch==',' and depth==0: out.append(cur.strip()); cur=''
        else: cur+=ch
    if cur.strip(): out.append(cur.strip())
    return out
files=sys.argv[1:] or glob.glob('src/**/*.cpp',recursive=True)
for f in files:
    src=open(f,encoding='latin-1').read()
    helpers=[(m.group(1),m.group(2),m.group(3)) for m in helper_re.finditer(src)]
    if not helpers: continue
    # functions under 95
    funcs=[]
    for m in re.finditer(r'// NONMATCHING: ([0-9.]+)%[^\n]*\n(?://[^\n]*\n)*([^\n]*\(.*\)[^\n]*\{)\n',src):
        p=float(m.group(1))
        if p>=95: continue
        st=m.end(); en=src.find('\n}\n',st)
        funcs.append((p,st,en,m.group(2)))
    unit=f[4:-4]
    for name,params,expr in helpers:
        pnames=[re.findall(r'(\w+)\s*$',x.strip())[0] for x in params.split(',') if x.strip()]
        for p,st,en,head in funcs:
            body=src[st:en]
            if name+'(' not in body: continue
            # substitute calls
            def sub(mm):
                args=split_args(mm.group(1))
                if len(args)!=len(pnames): return mm.group(0)
                e=expr
                for pn,a in zip(pnames,args):
                    e=re.sub(r'\b'+pn+r'\b','('+a+')',e)
                return '('+e+')'
            # find calls with balanced parens (simple: no nested parens deeper than 2)
            nb=re.sub(r'\b'+name+r'\(((?:[^()]|\([^()]*\))*)\)',sub,body)
            if nb==body: continue
            pre=pct(unit)
            open(f,'w',encoding='latin-1').write(src[:st]+nb+src[en:])
            r=subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True,text=True)
            if 'Error' in r.stdout: print('err',f,name,head[:60],flush=True)
            else:
                post=pct(unit)
                ch=[(k[:50],pre[k],post.get(k)) for k in pre if post.get(k)!=pre[k]]
                print(f,name,head[:60],ch[:5],flush=True)
            open(f,'w',encoding='latin-1').write(src)
            subprocess.run(['ninja','build/SLSP01/src/'+unit+'.o'],capture_output=True)
