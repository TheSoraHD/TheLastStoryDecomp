"""juguete_bloque.py: el bloque de las 16 asignaciones de DrawHelper fn_80061E2C (0x80062394) y el segundo bucle, en una funcion
pequena cuyos parametros van en el orden que da los mismos FPR salvados que el original (0,03 s por forma). text(orden, formas)
escribe el bloque, tb([(bloque, ayudantes)]) compila, score(y) compara con el original por el significado de cada instruccion
y raws(y) por el texto. go() de arriba hace lo mismo con la funcion entera. (causas11 qG)"""
import sys,random,time,re; sys.path.insert(0,'tools/decomp'); _a=sys.argv; sys.argv=['x','1','1']
from estw import *
sys.argv=_a
u=U('atn/DrawHelper','fn_80061E2C__Q23atn10DrawHelperFfffffUiPvPviffff'); X0=V.disasm(u.T,u.sym)
_d=TMP+'/dhp'; os.makedirs(_d+'/src/atn',exist_ok=True); open(_d+'/src/atn/DrawHelper.cpp','w',encoding='latin-1').write(open('src/atn/DrawHelper.cpp',encoding='latin-1').read())
subprocess.run('patch -s -p1 -d %s < docs/causas10-20261225-parches/atn_DrawHelper-fn_80061E2C-2.patch'%_d,shell=True,check=True)  # parche de causas10
Bs=open(_d+'/src/atn/DrawHelper.cpp',encoding='latin-1').read()
i=Bs.index('static inline void ADS('); i2=Bs.index('void DrawHelper::fn_80061E2C('); j=Bs.index('\n}\n',i2)+3; F=Bs[i2:j]; HLP=Bs[i:i2]
g=open('tools/decomp/fastvar.py').read(); G={'re':re,'K':[],'full':False}; exec(g[g.index("SK=re.compile"):g.index("base=open(")],G); P=G['trim'](Bs[:i])+HLP
ARGS='float x, float y, float z, float w, float h, unsigned int color, void* tex0, void* tex1, int arg, float offsetX, float offsetY, float scaleX, float scaleY'
def batch(vs):  # (nombre, funcion, ayudantes con @)
    t=P+'\n'
    for q,(n,f,h) in enumerate(vs): t+='struct Z%d : DrawHelper { void zf(%s); };\n'%(q,ARGS)+(h+f).replace('@','%d'%q).replace('DrawHelper::fn_80061E2C(','Z%d::zf('%q)+'\n'
    t+='\n} // namespace atn\n'
    open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
    r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(u.W+'/t.o'):
        if len(vs)==1: return [(9999,9999,vs[0][0],(r.stdout+r.stderr)[-700:])]
        k=len(vs)//2; return batch(vs[:k])+batch(vs[k:])
    o=V.Obj(u.W+'/t.o'); R=[]; u.T.other,o.other=o,u.T
    for q,v in enumerate(vs):
        y=V.disasm(o,[s for s in o.syms if s.startswith('zf__') and 'Z%dF'%q in s][0]); R.append((C.cnt(C.norm(X0,1,1),C.norm(y,1,1)),C.cnt(X0,y),v[0],y))
    return R
def go(vs,n=8,top=12):
    R=[];t0=time.time()
    for k in range(0,len(vs),n): R+=batch(vs[k:k+n])
    R.sort(key=lambda r:r[0]+r[1]); print(len(R),'formas %.0fs'%(time.time()-t0),'err',sum(r[0]==9999 for r in R))
    e=[r for r in R if r[0]==9999]
    if e: print(e[0][2],e[0][3])
    for r in R[:top]: print(r[0],r[1],r[2])
    return R
b0=F.index('    Vector3 centers[4];'); b1=F.index('    for (int j = 0; j < 4; j++) {'); PRE,BLK,TAIL=F[:b0],F[b0:b1],F[b1:]
def show(y,lo=0,hi=1<<30):
    nx,ny=C.norm(X0,1,1),C.norm(y,1,1); side(X0,y,nx,ny,(lo,hi))
import itertools
TB=TAIL[:TAIL.index('    int blend = 1;')]
ORDP=['left','width','innerH','innerW','height','top','z','ch','cw']
TA=', '.join('float '+q for q in ORDP)+', unsigned int color, ComDrawWindow* cmd'
def tb(vs):
    t=P+'\nextern "C" void barrera(int); extern "C" void barreraf(float);\n'
    for q,(b,h) in enumerate(vs): t+='struct Z%d : DrawHelper { void zf(%s); };\n'%(q,TA)+(h+'void Z%d::zf(%s) {\n for (int i = 0; i < 4; i++) barrera(i);\n'%(q,TA)+b+TB+' barreraf(z);}\n').replace('@','%d'%q)
    t+='\n} // namespace atn\n'
    open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
    if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
    r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
    if not os.path.exists(u.W+'/t.o'): print(r.stdout[-800:]); sys.exit()
    o=V.Obj(u.W+'/t.o')
    return [V.disasm(o,[s for s in o.syms if s.startswith('zf__') and 'Z%dF'%q in s][0]) for q in range(len(vs))]
def blk(y):
    k=[i for i,a in enumerate(y) if a.startswith('fsubs')][0]
    return y[k:k+48]
def ident(w):
    # etiqueta cada instruccion por los stores a los que llega
    m=re.compile(r'stfs f\d+,(\d+)\(r1\)'); off=[int(m.match(a).group(1)) for a in w if m.match(a)]
    lo=min(off) if off else 0; res=[]; val={}
    for i,a in enumerate(w):
        t=re.sub(r'~.*','',a).strip(); op=t.split()[0]; ar=t.split()[1].split(',') if len(t.split())>1 else []
        if op=='stfs': res.append(('st',int(m.match(a).group(1))-lo)); 
        elif op in('lfs','lfd') and '(r1)' not in t: k=(op,a.split('~')[1]) if '~' in a else (op,); val[ar[0]]=k[1][-8:]; res.append(k[0:1]+(k[1][-8:],))
        elif op[0]=='f': k=(op,)+tuple(val.get(x,x) for x in ar[1:]); val[ar[0]]=k; res.append(k)
        elif op=='addi': res.append(('addi',))
        else: res.append((op,))
    return res
def ren(res):
    # sustituye los registros de entrada por numero de primera aparicion no: por el store final
    return res
X=X0[346:394]
# nombres de las entradas del original
NM={'f23':'left','f31':'top','f30':'width','f27':'height','f26':'cw','f25':'ch','f28':'innerW','f29':'innerH'}
def canon(w,nm):
    m=re.compile(r'stfs f\d+,(\d+)\(r1\)'); off=[int(m.match(a).group(1)) for a in w if m.match(a)]; lo=min(off); val=dict(nm); res=[]
    for a in w:
        t=re.sub(r'~.*','',a).strip(); op=t.split()[0]; ar=t.split()[1].split(',') if len(t.split())>1 else []
        if op=='stfs' and m.match(a): res.append('st%d'%(int(m.match(a).group(1))-lo)); continue
        if op in('lfs','lfd') and '~' in a: val[ar[0]]=a.split(':')[-1]; res.append(op+val[ar[0]]); continue
        if op[0]=='f':
            s=[val.get(x,x) for x in ar[1:]]
            if op=='fmadds': s=sorted(s[:2])+s[2:]
            if op in('fadds','fmuls'): s=sorted(s)
            val[ar[0]]=op+'('+' '.join(s)+')'; res.append(val[ar[0]]); continue
        res.append(op if op!='addi' else 'addi')
    return res
WX=canon(X,NM)
def nmo(y):  # registros de entrada de nuestro juguete: fmr fN,f1..f8 del prologo
    nm={}
    for a in y[:100]:
        q=re.match(r'fmr (f\d+),f([1-9])\b',a)
        if q and q.group(1) not in nm: nm[q.group(1)]=ORDP[int(q.group(2))-1]
    m=[a for a in y if re.match(r'stfs f\d+,184\(r1\)',a)]
    if 'cw' not in nm.values() and m: nm[m[0].split()[1].split(',')[0]]='cw'
    return nm
def score(y):
    try: w=canon(blk(y),nmo(y))
    except Exception: return 999,[]
    pos={}
    for i,a in enumerate(w): pos.setdefault(a,[]).append(i)
    s=0
    for i,a in enumerate(WX):
        if pos.get(a): s+=min(6,abs(pos[a].pop(0)-i))
        else: s+=6
    return s,w
CS=[k%i for i in range(4) for k in('c%dx','c%dy','s%dx','s%dy')]
A_=lambda s,x: ['%s + 0.5f * %s'%(s,x),'0.5f * %s + (%s)'%(x,s),'%s + %s * 0.5f'%(s,x),'%s * 0.5f + (%s)'%(x,s),'(%s) + %s / 2.0f'%(s,x)]
def B_(l): return [f for s in l for f in A_(*s)]
Z_=lambda l,t:['%s + 2.0f * (0.001f * %s)'%(l,t),'2.0f * (0.001f * %s) + %s'%(t,l),'%s + 0.001f * %s * 2.0f'%(l,t),'%s * 0.001f * 2.0f + %s'%(t,l)]
c0=[('left + cw','innerW'),('cw + left','innerW')]; c1=[('left + (width - cw)','cw'),('width - cw + left','cw')]; y1=[('top + ch','innerH'),('ch + top','innerH')]; y2=[('top + (height - ch)','ch'),('height - ch + top','ch')]
EX={'c0x':B_(c0),'c0y':A_('top','ch'),'c1x':B_(c1),'c1y':B_(y1),'c2x':B_(c0)+['centers[0].x'],'c2y':B_(y2),'c3x':A_('left','cw'),'c3y':B_(y1)+['centers[1].y'],'s0x':Z_('innerW','cw'),'s1x':Z_('innerH','ch'),'s2x':Z_('innerW','cw')+['sizes[0].x'],'s3x':Z_('innerH','ch')+['sizes[1].x'],'s0y':['ch'],'s1y':['cw'],'s2y':['ch','sizes[0].y'],'s3y':['cw','sizes[1].y']}
PR={'c2x':'c0x','c3y':'c1y','s2x':'s0x','s3x':'s1x','s2y':'s0y','s3y':'s1y'}
N_=lambda k:'%s[%s].%s'%({'c':'centers','s':'sizes'}[k[0]],k[1],k[2])
def text(od,ex):
    r=['Vector3 centers[4]; Vector3 sizes[4];']
    for i,k in enumerate(od):
        e=ex[k]%len(EX[k])
        if '].' in EX[k][e]:
            if od.index(PR[k])>i: e=0
        r.append('%s = %s;'%(N_(k),EX[k][e%len(EX[k])]))
    return '\n'.join(r)+'\n'

def raws(y):
    b=[re.sub(r'~.*','',a) for a in blk(y)]; x=[re.sub(r'~.*','',a) for a in X]
    return sum(p!=q for p,q in zip(b,x))
if __name__=='__main__':
    y=tb([(text(CS,{k:0 for k in CS}),'')])[0]
    print(nmo(y)); print('quiero',NM); print(score(y)[0],raws(y))
    for a,b in zip(X,blk(y)): print('%-40s %s'%(a[:40],b[:40]))
