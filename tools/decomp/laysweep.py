#!/usr/bin/env python3
# lay.py unit sym fnregex [--write]: greedy over the layout form of every pane call of one function
import sys,os,re,subprocess,time
sys.path.insert(0,'tools/decomp')
import clasdiff as C
V=C.V
unit,sym,fn=sys.argv[1:4]; wr='--write' in sys.argv
base=open('src/%s.cpp'%unit,encoding='latin-1').read()
W=''+os.environ.get('TMPDIR','/tmp')+'/lay%d'%os.getpid(); os.makedirs(W,exist_ok=True)
cmd=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
cmd=cmd.replace(' -MMD ',' ').replace('-c src/%s.cpp'%unit,'-c %s/t.cpp'%W); cmd=re.sub(r'-o \S+$','-o %s/t.o'%W,cmd).replace('-i include','-i '+os.path.dirname('src/'+unit)+' -i include',1)
T=V.Obj('build/SLSP01/obj/%s.o'%unit); X=V.disasm(T,sym); n=0
def score(t):
    global n; n+=1
    open(W+'/t.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(W+'/t.o'): os.remove(W+'/t.o')
    r=subprocess.run(cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(W+'/t.o'): print((r.stdout+r.stderr)[:400]); return (999,9999)
    o=V.Obj(W+'/t.o'); T.other,o.other=o,T
    y=V.disasm(o,sym); return (C.cnt(X,y),C.cnt(C.norm(X,1,1),C.norm(y,1,1)))
i=base.index(fn); j=base.index('\n}\n',i)+3
# helpers go before the comment block of the function
k=base.rfind('\n\n',0,i)+2
H='''// inferred: layout of a menu task through two accessors, as the original takes it in some calls (names invented)
static inline atn::D2A_Layout_unk* LayoutOfData_unk(atn::D2A_Data* data) {
    return &data->m10;
}
static inline atn::D2A_Layout_unk* LayoutOf_unk(MpD2A_unk* task) {
    return LayoutOfData_unk(&task->mData);
}

'''
if 'LayoutOf_unk(MpD2A_unk*' in base: H=''
F='''static inline void PT1_unk(atn::D2A_Layout_unk* const& layout, const char* name, const wchar_t* text) { layout->fn_801FEE08(fn_800DC6B4(name), text); }
'''
pre=base[:k]+H+F+base[k:i]; body=base[i:j]; post=base[j:]
pat=re.compile(r'SetPaneText_unk\(&((?:\w|->|\[[^\]]*\]|\.)+)->mData\.m10, |SetTaskText_unk\(((?:\w|->|\[[^\]]*\]|\.)+), |&((?:\w|->|\[[^\]]*\]|\.)+)->mData\.m10(?=, )')
S=[];p=0;parts=[]
for m in pat.finditer(body):
    parts.append(body[p:m.start()]); p=m.end()
    e=m.group(1) or m.group(2) or m.group(3)
    if m.group(3): f=[m.group(0),'LayoutOf_unk(%s)'%e]
    else: f=[m.group(0),'SetPaneText_unk(LayoutOf_unk(%s), '%e,'PT1_unk(LayoutOf_unk(%s), '%e,'SetTaskText_unk(%s, '%e,'SetPaneText_unk(&%s->mData.m10, '%e,'PT1_unk(&%s->mData.m10, '%e]; f=list(dict.fromkeys(f))
    S.append(f)
parts.append(body[p:])
def mk(c):
    r=parts[0]
    for f,a,q in zip(S,c,parts[1:]): r+=f[a]+q
    return pre+r+post
cur=[0]*len(S); best=score(mk(cur)); print('sites',len(S),'base',best,flush=True)
b0=best
for a in range(1,6):
    c=[a if a<len(f) else 0 for f in S]; s=score(mk(c)); print('all',a,s,flush=True)
    if s<best: best,cur=s,c
t0=time.time(); ch=True
while ch and best[0]>0 and time.time()-t0<200:
    ch=False
    for q in range(len(S)):
        for a in range(len(S[q])):
            if a==cur[q]: continue
            c=cur[:]; c[q]=a; s=score(mk(c))
            if s<best: best,cur,ch=s,c,True; print(q,a,s,flush=True)
        if best[0]==0: break
print(sym[:20],'FINAL',b0,'->',best,cur,n)
if wr and best<b0:
    t=mk(cur)
    if 'PT1_unk(' not in t.replace(F,''): t=t.replace(F,'')
    open(''+os.environ.get('TMPDIR','/tmp')+'/lay_%s.cpp'%sym[:12].strip('_'),'w',encoding='latin-1').write(t)
import shutil; shutil.rmtree(W)
