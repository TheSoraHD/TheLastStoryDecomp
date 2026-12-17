#!/usr/bin/env python3
# fast.py <unit> <sym1,sym2> <variants> [--raw N] [--keys k1,k2]: trimmed .cpp, own .o, est/raw per variant
import sys,os,re,subprocess,difflib
sys.path.insert(0,'tools/decomp')
import clasdiff as C
V=C.V
a=sys.argv[1:]
show='--show' in a
if show: a.remove('--show')
keys=None
if '--keys' in a: i=a.index('--keys'); keys=a[i+1].split(','); del a[i:i+2]
full='--full' in a
if full: a.remove('--full')
unit=a[0]; syms=a[1].split(';' if ';' in a[1] else ','); vf=a[2] if len(a)>2 else None
def key(s):
    m=re.match(r'(.*?)__(Q\d|\d|F|C)',s); k=m.group(1) if m and not s.startswith('__') else s
    return k
syms=[x for x in syms if x]
K=keys or [key(s) for s in syms]
SK=re.compile(r'(static|inline|template|struct|class|namespace|enum|union|typedef|#|//|__declspec|\s|\}|\{|$)')
def rs(l): return l.split('//')[0].rstrip()
def trim(t):
    if full: return t
    dz=[0]; L=t.split('\n'); out=[]; i=0
    while i<len(L):
        l=L[i]
        if not SK.match(l) and not (out and out[-1].startswith('template')) and '(' in l and not rs(l).endswith(';') and not re.match(r'extern "C" \{',l) and '=' not in l.split('(')[0] and not re.match(r'extern "C" (static|inline)',l):
            j=i
            while j<len(L) and not rs(L[j]).endswith('{') and not rs(L[j]).endswith('}') and not rs(L[j]).endswith(';'): j+=1
            if j<len(L) and rs(L[j]).endswith('{') and j-i<40:
                e=j
                while L[e]!='}' : e+=1
                sig='\n'.join(L[i:j+1])
                if e-j<14 or any(re.search(r'\b'+re.escape(k)+r'\b',sig) for k in K): out+=L[i:e+1]
                elif '::' in sig.split('(')[0]: pass
                else: out.append(sig.rstrip()[:-1].rstrip()+';')
                i=e+1
                if not dz[0] and e-j>=14: dz[0]=1; out.append('extern "C" void zz_unk(const char*);\nextern "C" void zzz_unk() { zz_unk("vector length error"); zz_unk("a string that pads the pool zzzzzzz"); }')
                continue
        out.append(l); i+=1
    return '\n'.join(out)
base=open('src/%s.cpp'%unit,encoding='latin-1').read()
W=''+os.environ.get('TMPDIR','/tmp')+'/fast%d'%os.getpid(); os.makedirs(W,exist_ok=True)
cmd=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
cmd=cmd.replace(' -MMD ',' ').replace('-c src/%s.cpp'%unit,'-c %s/t.cpp'%W); cmd=re.sub(r'-o \S+$','-o %s/t.o'%W,cmd)
inc='-i '+os.path.dirname('src/'+unit)+' '
cmd=cmd.replace('-i include',inc+'-i include',1)
T=V.Obj('build/SLSP01/obj/%s.o'%unit)
tgt={}
def run(t,n):
    open(W+'/t.cpp','w',encoding='latin-1').write(trim(t))
    if os.path.exists(W+'/t.o'): os.remove(W+'/t.o')
    r=subprocess.run(cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(W+'/t.o'): __import__('shutil').copy(W+'/t.cpp',''+os.environ.get('TMPDIR','/tmp')+'/bad.cpp'); print(n,'FAIL',' | '.join((r.stdout+r.stderr).split('\n')[:12])[:500]); return
    o=V.Obj(W+'/t.o'); T.other,o.other=o,T
    res=[]
    for s in syms:
        if s not in T.syms: s=[x for x in T.syms if x.startswith(s)][0]
        x=V.disasm(T,s); 
        if s not in o.syms: res.append('%s ?'%s[:14]+str([x for x in o.syms if x.startswith('__ct__16PPCharaE')])); continue
        y=V.disasm(o,s)
        res.append('%s est %d raw %d (%d/%d)'%(s[:14],C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y),len(x),len(y)))
        if show:
            for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,x,y,autojunk=False).get_opcodes():
                if g!='equal':
                    print('@@',i1); [print('  -',k) for k in x[i1:i2][:12]]; [print('  +',k) for k in y[j1:j2][:12]]
    print(n,' ; '.join(res),flush=True)
run(base,'base')
if vf:
    for i,b in enumerate([b.strip('\n') for b in open(vf,encoding='latin-1').read().split('%%%') if b.strip()],1):
        t=base; bad=None
        for p in b.split('\n+++\n'):
            old,new=(p.split('\n===\n')+[''])[:2] if '\n===\n' in p else (p.split('\n===')[0],'')
            if t.count(old)!=1: bad='old x%d: %s'%(t.count(old),old[:60]); break
            t=t.replace(old,new)
        if bad: print(i,bad)
        else: run(t,i)
if '--kd' not in sys.argv: import shutil; shutil.rmtree(W)
