# gx.py: muchas copias de UN metodo por compilacion. M(unidad, simbolo, 'Clase::metodo', cabecera, 'class Clase')
import sys,os,re,subprocess,random,time
sys.path.insert(0,'tools/decomp')
import clasdiff as C
V=C.V
class M:
    def __init__(s,unit,sym,meth,hdr,decl,trimrest=False,ndecl=16):
        s.unit,s.sym,s.meth=unit,sym,meth; cls,fn=meth.rsplit('::',1); s.cls,s.fn=cls,fn
        s.W=W='/home/claude/scratch-G/w/gx%d/'%os.getpid(); os.makedirs(W+'inc/'+os.path.dirname(hdr),exist_ok=True)
        src='src/%s.cpp'%unit
        CMD=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
        c=CMD.replace(' -MMD ',' ').replace('-c %s'%src,'-c %sx.cpp'%W).replace('-i include','-i %sinc -i %s -i include'%(W,os.path.dirname(src)),1)
        s.CMD=re.sub(r'-o \S+$','-o %sx.o'%W,c)
        T=open(src,encoding='latin-1').read()
        m=re.search(r'^[^\n;{}/]*\b'+re.escape(meth)+r'\([^;{}]*\)[^;{}]*\{\n',T,re.M)
        i0=m.start(); i1=T.index('\n}\n',i0)+3
        s.PRE,s.BODY,s.REST=T[:i0],T[i0:i1],('' if trimrest else T[i1:])
        H=open('include/'+hdr,encoding='latin-1').read()
        sig=re.sub(r'\s+',' ',s.BODY[:s.BODY.index('{')]).strip().replace(cls+'::','')
        m=re.search(decl+r'\b[^;{]*\{\s*public:\n',H)
        open(W+'inc/'+hdr,'w',encoding='latin-1').write(H[:m.end()]+''.join(re.sub(r'\b'+fn+r'\b','zf%d'%k,sig)+';\n' for k in range(ndecl))+H[m.end():])
        s.O=V.Obj('build/SLSP01/obj/%s.o'%unit)
    def run(s,vs): # (nombre, cuerpo[, ayudantes con @])
        t=s.PRE
        for k,v in enumerate(vs):
            b=re.sub(r'\b'+re.escape(s.meth)+r'\(','%s::zf%d('%(s.cls,k),v[1],1)
            if len(v)>2: t+=v[2].replace('@',str(k))+'\n'
            t+=b.replace('@',str(k))+'\n'
        t+=s.REST; W=s.W
        open(W+'x.cpp','w',encoding='latin-1').write(t)
        if os.path.exists(W+'x.o'): os.remove(W+'x.o')
        r=subprocess.run(s.CMD,shell=True,capture_output=True,text=True)
        if not os.path.exists(W+'x.o'):
            if len(vs)==1: return [(9999,9999,vs[0][0],(r.stdout+r.stderr)[-500:])]
            h=len(vs)//2; return s.run(vs[:h])+s.run(vs[h:])
        o=V.Obj(W+'x.o'); s.O.other,o.other=o,s.O; x=V.disasm(s.O,s.sym); R=[]
        for k,v in enumerate(vs):
            y=V.disasm(o,[n for n in o.syms if n.startswith('zf%d__'%k)][0])
            R.append((C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y),v[0],y,x))
        return R
    def climb(s,mk,start,T,n=8,cost=lambda r:r[0]*8+r[1],top=6,seed=1,restart=0):
        """mk(ch)->cuerpo o (cuerpo,ayudantes); ch(k,*opc) elige una, ch.perm(k,lista) permuta"""
        random.seed(seed); t0=time.time(); opts={}; seen=set(); allr=[]
        def build(d):
            dd={}
            def ch(k,*o):
                opts[k]=('c',len(o)); dd[k]=d.get(k,0)%len(o); return o[dd[k]]
            def perm(k,l):
                opts[k]=('p',len(l)); p=d.get(k) or tuple(range(len(l))); dd[k]=p; return [l[i] for i in p]
            ch.perm=perm; v=mk(ch); v=(v,) if isinstance(v,str) else v
            return dd,(' '.join('%s=%s'%(a,b if not isinstance(b,tuple) else ','.join(map(str,b))) for a,b in dd.items()),)+tuple(v)
        d,v=build(start); r=s.run([v])[0]; best=(cost(r),d,r); print('ini',r[:4] if r[0]==9999 else r[:3],flush=True); allr.append((cost(r),)+r[:3]); N=1; last=t0
        while time.time()-t0<T and best[0]>0:
            L=[];tr=0
            while len(L)<n and tr<300:
                tr+=1; q=dict(best[1])
                for k in random.sample([o for o in opts if o in best[1]],min(len(best[1]),random.choice((1,1,2,3)))):
                    ty,m=opts[k]
                    if ty=='c': q[k]=random.randrange(m)
                    else:
                        p=list(q.get(k) or range(m))
                        for _ in range(random.choice((1,1,2,3))):
                            e=p.pop(random.randrange(m)); p.insert(random.randrange(m),e)
                        q[k]=tuple(p)
                dd,v=build(q)
                if v[1:] in seen: continue
                seen.add(v[1:]); L.append((dd,v))
            if not L: break
            for (dd,v),r in zip(L,s.run([v for _,v in L])):
                N+=1; c=cost(r); allr.append((c,)+r[:3])
                if c<best[0] or (c==best[0] and random.random()<.3):
                    if c<best[0]: print(N,round(time.time()-t0),r[:3],flush=True)
                    best=(c,dd,r)
        allr.sort(); print(N,'formas',round(time.time()-t0),'s'); [print(*a[1:]) for a in allr[:top]]
        return best
def dif(r,n=60):
    import difflib
    for l in list(difflib.unified_diff(r[4],r[3],lineterm='',n=0))[2:n]: print(l)
KEY=dict(z=28,left=54,top=55,w=57,h=58,cw=95,ch=118,iW=121,iH=126,c0=101,c1=102)
import difflib
def fpr(r):
    x,y=r[4],r[3]; n=lambda L:[re.sub(r'\b[fr]\d+\b','R',a.split(' ~')[0]) for a in L]
    al={}
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,n(x),n(y),autojunk=False).get_opcodes():
        if i2-i1==j2-j1:
            for k in range(i2-i1): al[i1+k]=j1+k
    o=[]
    for k,i in KEY.items():
        a=re.findall(r'\bf(\d+)',x[i-1]); b=re.findall(r'\bf(\d+)',y[al[i]-1]) if i in al else ['?']
        a2=re.findall(r'\bf(\d+)',x[i]); b2=re.findall(r'\bf(\d+)',y[al[i]]) if i in al else ['?']
        o.append('%s%s/%s'%(k,(a2 or ['-'])[0],(b2 or ['-'])[0]))
    return ' '.join(o)
