#!/usr/bin/env python3
# addrsweep.py <unit> <symbol> <Class::fn> [--keep] [--file F]: for each call argument in the function that is a
# member chain (`&a->b.c`, `a->b`, `mX.mY`), try it hoisted into a named local (`__typeof__(E) t = E;`) just
# before its statement, and the object of a member call (`a->b.c.f(`) hoisted the same way. (enlazar4-20261205) MIT. Builds only the unit and prints the best. Restores the source unless --keep.
import sys,re,subprocess,os,shutil
R=os.environ.get('WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
os.chdir(R)
u,sym,fn=sys.argv[1:4]
src=sys.argv[sys.argv.index('--file')+1] if '--file' in sys.argv else 'src/%s.cpp'%u
orig=open(src).read()
L=orig.split('\n')
# locate function
pat=re.compile(r'^[^\s/].*\b%s\s*\('%re.escape(fn))
start=None
for i,l in enumerate(L):
    if pat.match(l) and not l.rstrip().endswith(';'):
        start=i; break
if start is None: print('fn not found'); sys.exit(1)
dep=0; end=None; seen=False
for i in range(start,len(L)):
    for ch in L[i]:
        if ch=='{': dep+=1; seen=True
        elif ch=='}': dep-=1
    if seen and dep==0: end=i; break
def pct():
    r=subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True,text=True)
    if r.returncode: return -1
    o=subprocess.run(['tools/decomp/pct.sh',u,sym],capture_output=True,text=True).stdout.split()
    return float(o[0]) if o else -1
def args_of(line):
    # yield (startidx,endidx,text) of top-level call arguments
    res=[]
    for m in re.finditer(r'[\w>\]\)]\s*\(',line):
        p=m.end(); dep=1; a=p; i=p
        while i<len(line) and dep>0:
            c=line[i]
            if c in '([': dep+=1
            elif c in ')]': dep-=1
            if (c==',' and dep==1) or dep==0:
                res.append((a,i,line[a:i])); a=i+1
            i+=1
    return res
CH=re.compile(r'^\s*&?\s*(\(\*?\w+\)|\w+)((->|\.)\w+(\[\w+\])?)+\s*$|^\s*&?\s*m[A-Z0-9]\w*(\[\w+\])?\s*$')
cands=[]
for i in range(start+1,end):
    line=L[i]
    if re.match(r'\s*(//|for\b|while\b|if\b|else|switch|case|return\s*;)',line): 
        if not re.match(r'\s*(if|while|return)\b',line): continue
    for a,b,t in args_of(line):
        if CH.match(t) and t.strip() not in ('this',):
            cands.append((i,a,b,t.strip()))
# object of a member call: `a->b.c.f(` / `a->b->f(` (at least one access inside the object)
OBJ=re.compile(r'((?:\(\*?\w+\)|\b\w+)(?:(?:->|\.)\w+(?:\[\w+\])?)+)(->|\.)(\w+)\s*\(')
for i in range(start+1,end):
    line=L[i]
    if re.match(r'\s*(//|for\b|switch|case)',line): continue
    for m in OBJ.finditer(line):
        obj=m.group(1)
        if obj.startswith('this'): continue
        cands.append((i,m.start(1),m.end(1),'OBJ'+m.group(2)+obj))
base=pct(); print('base %.3f, %d candidates'%(base,len(cands)),flush=True)
best=(base,None)
for k,(i,a,b,t) in enumerate(cands):
    NL=L[:]; ind=re.match(r'\s*',L[i]).group(0)
    nm='hoist%d_unk'%k
    if t.startswith('OBJ'):
        op=t[3:5] if t[3:5]=='->' else '.'
        e=t[3+len(op):]
        NL[i]=L[i][:a]+nm+L[i][b:]
        if op=='.': NL.insert(i,'%s__typeof__(%s)& %s = %s;'%(ind,e,nm,e))
        else: NL.insert(i,'%s__typeof__(%s) %s = %s;'%(ind,e,nm,e))
    else:
        NL[i]=L[i][:a]+(' ' if L[i][a-1]==',' else '')+nm+L[i][b:]
        NL.insert(i,'%s__typeof__(%s) %s = %s;'%(ind,t,nm,t))
    open(src,'w').write('\n'.join(NL))
    p=pct(); print('%3d %8.3f line %d: %s'%(k,p,i+1,t),flush=True)
    if p>best[0]: best=(p,'\n'.join(NL))
    if p>=100: break
if '--keep' in sys.argv and best[1]: open(src,'w').write(best[1]); print('kept %.3f'%best[0])
else: open(src,'w').write(orig); subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%u],capture_output=True)
print('best %.3f'%best[0])
