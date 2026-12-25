import sys,os,re,subprocess,random,time,shutil
sys.path.insert(0,'tools/decomp')
import clasdiff as C
V=C.V
W='/home/claude/scratch-G/w/gt%d/'%os.getpid(); os.makedirs(W+'inc/game',exist_ok=True)
unit='game/GameTask'; src='src/game/GameTask.cpp'; sym='vf10__8GameTaskFv'
CMD=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
c=CMD.replace(' -MMD ',' ').replace('-c %s'%src,'-c %sx.cpp'%W).replace('-i include','-i %sinc -i src/game -i include'%W,1)
CMD=re.sub(r'-o \S+$','-o %sx.o'%W,c)
L=open(src,encoding='latin-1').read().split('\n')
T='\n'.join(L)
i0=T.index('void GameTask::vf10() {'); i1=T.index('\n}\n',i0)+3
BODY=T[i0:i1]
u0=T.index('static inline void EraseRange_unk'); u1=T.index('static inline bool IsFadeEnd_unk')
f0=T.index('static inline gs::WarpPoint* FindWarpPoint_unk'); f1=T.index('// inferred: milliseconds since')
PRE=T[:i0]; REST=T[i1:]
if os.path.exists('/home/claude/scratch-G/w/pre.txt'): PRE=open('/home/claude/scratch-G/w/pre.txt',encoding='latin-1').read(); REST=open('/home/claude/scratch-G/w/rest.txt',encoding='latin-1').read()
H=open('include/game/GameTask.h',encoding='latin-1').read()
m=re.search(r'^class GameTask\b[^;{]*\{\s*public:\n',H,re.M)
open(W+'inc/game/GameTask.h','w',encoding='latin-1').write(H[:m.end()]+''.join('void zf%d();\n'%k for k in range(8))+H[m.end():])
O=V.Obj('build/SLSP01/obj/%s.o'%unit)
def run(vs):  # vs: (name, helpers(@), body subs)
    t=PRE
    for k,(n,h,subs) in enumerate(vs):
        b=BODY
        for a,x in subs: 
            assert b.count(a)>=1,a; b=b.replace(a,x)
        b=b.replace('GameTask::vf10()','GameTask::zf%d()'%k)
        for s in set(re.findall(r'(\w+)_@',h)): b=re.sub(r'\b'+s+r'_unk\(',s+'_%d('%k,b)
        t+=h.replace('@',str(k))+'\n'+b+'\n'
    t+=REST
    open(W+'x.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(W+'x.o'): os.remove(W+'x.o')
    r=subprocess.run(CMD,shell=True,capture_output=True,text=True)
    if not os.path.exists(W+'x.o'):
        if len(vs)==1: return [(9999,9999,vs[0][0],(r.stdout+r.stderr)[-500:])]
        h=len(vs)//2; return run(vs[:h])+run(vs[h:])
    o=V.Obj(W+'x.o'); O.other,o.other=o,O; x=V.disasm(O,sym); R=[]
    for k,v in enumerate(vs):
        y=V.disasm(o,[s for s in o.syms if s.startswith('zf%d__'%k)][0])
        R.append((C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y),v[0],y,x))
    return R
def rand(gen,T,n=4,top=10):
    t0=time.time(); seen=set(); best=[]; N=0; err=[]
    while time.time()-t0<T:
        vs=[];tr=0
        while len(vs)<n and tr<400:
            tr+=1; v=gen()
            if v[0] in seen: continue
            seen.add(v[0]); vs.append(v)
        if not vs: break
        for r in run(vs):
            N+=1
            (err if r[0]==9999 else best).append(r)
        best.sort(key=lambda r:(r[0]*3+r[1])); best=best[:60]
        if best and best[0][0]==0 and best[0][1]==0: break
    print(N,'formas',len(err),'err',round(time.time()-t0),'s')
    for r in best[:top]: print(r[0],r[1],r[2])
    if err: print(err[0][2],err[0][3][-300:])
    return best
class Rnd:  # generador con elecciones fijadas: FIX dict
    pass
def climb(mk,start,T,n=6,cost=lambda r:r[0]*8+r[1],top=8):
    """mk(ch) -> (nombre,h,subs); ch(k,*o) elige; start dict"""
    t0=time.time(); cur=dict(start); best=None; seen={}; opts={}
    def build(d):
        dd={}
        def ch(k,*o):
            opts[k]=len(o); dd[k]=d.get(k,0)%len(o); return o[dd[k]]
        v=mk(ch); return dd,(' '.join('%s%d'%x for x in dd.items()),)+tuple(v)
    d,v=build(cur); r=run([v])[0]; best=(cost(r),d,r); print('ini',r[:3],flush=True); N=1; allr=[(cost(r),r[0],r[1],v[0])]
    while time.time()-t0<T and best[2][1]>0:
        L=[];tr=0
        while len(L)<n and tr<300:
            tr+=1; q=dict(best[1])
            for k in random.sample(list(opts),random.choice((1,1,2,3))): q[k]=random.randrange(opts[k])
            dd,v=build(q)
            if v[0] in seen: continue
            seen[v[0]]=1; L.append((dd,v))
        if not L: break
        for (dd,v),r in zip(L,run([v for _,v in L])):
            N+=1; allr.append((cost(r),r[0],r[1],v[0]))
            if cost(r)<best[0]: best=(cost(r),dd,r); print(N,round(time.time()-t0),r[:3],flush=True)
    allr.sort(); print(N,'formas'); [print(*a[1:]) for a in allr[:top]]
    return best
def dif(r,n=60):
    import difflib
    for l in list(difflib.unified_diff(r[4],r[3],lineterm='',n=0))[2:n]: print(l)
