#!/usr/bin/env python3
"""rd.py unit symbol [from to]: asm original compacto; tras '|' lo nuestro cuando no es la misma instruccion salvo renombrado de registros/pila ya visto"""
import os,sys,re,json,subprocess,struct
W=os.getcwd(); sys.path.insert(0,W+'/tools/decomp/audit')
import symex
u,sym=sys.argv[1:3]; lo=int(sys.argv[3],16) if len(sys.argv)>3 else 0; hi=int(sys.argv[4],16) if len(sys.argv)>4 else 1<<30
d=json.loads(subprocess.run(["build/tools/objdiff-cli","diff","-p",".","-u","main/"+u,sym,"-o","-","--format","json"],capture_output=True,text=True).stdout)
R={}
for s in('left','right'):
    for x in d[s]['symbols']:
        if x['name']==sym:R[s]=(x.get('instructions',[]),int(x.get('address',0)))
if not R.get('left'): sys.exit('no sym')
P={'left':'build/SLSP01/obj/%s.o'%u,'right':'build/SLSP01/src/%s.o'%u}
def table(p):
    syms=symex._syms(p); dis=symex.disasm(p); base,ins=dis[sym]; T={}
    f0=ins[0][0]
    for off,mn,ops,rel in ins:
        o=ops if isinstance(ops,str) else ','.join(map(str,ops))
        if rel:
            k,a=rel[1],rel[2]; v=None; w=4
            m=mn.rstrip('.+-')
            if m.startswith('lf') or m.startswith('psq_l'):
                w=8 if m.startswith('lfd') else 4
                try:v=symex._const(syms,k,a,w)
                except Exception:v=None
            if v is not None: t='#%.7g'%struct.unpack('>f' if w==4 else '>d',v[:w])[0]
            else:
                try:t=symex._addr(syms,k,a)[:60]
                except Exception:t=str(k)
                if m in('bl','b'): t=str(symex._plain(k))
            T[off-f0]=(mn,o,t)
        else:T[off-f0]=(mn,o,None)
    return T
TL=table(P['left']);TR=table(P['right'])
L,la=R['left'];Q,ra=R['right']
def lab(o,base): return o
tok=re.compile(r'-?0x[0-9a-f]+\(r1\)|-?\d+\(r1\)|\b[rf]\d+\b|\bcr\d\b')
A={};prev=None
pos={}
for i,x in enumerate(L):
    if x.get('instruction'):pos[int(x['instruction'].get('address',0))-la]=i
posr={}
for i,x in enumerate(Q):
    if x.get('instruction'):posr[int(x['instruction'].get('address',0))-ra]=i
targets=set()
def get(T,x,a):
    if not x or not x.get('instruction'):return None
    ins=x['instruction'];o=int(ins.get('address',0))-a
    mn,ops,t=T[o]
    b=ins.get('branch_dest')
    if b is not None:ops=re.sub(r'(0x)?[0-9a-f]+(\s*<[^>]*>)?$','',ops);return o,mn,ops,('B',int(b)-a)
    return o,mn,ops,t
for x in L:
    g=get(TL,x,la)
    if g and isinstance(g[3],tuple):targets.add(g[3][1])
line=[]
def flush():
    global line
    if line:print('; '.join(line));line=[]
m={}
for i in range(max(len(L),len(Q))):
    a=get(TL,L[i],la) if i<len(L) else None; b=get(TR,Q[i],ra) if i<len(Q) else None
    s=''
    if a and b and re.match(r'(stfd|psq_st|lfd|psq_l) f(1[4-9]|2\d|3[01]),-?\d+\(r1\)$',a[1]+' '+a[2].replace(',0,0','')):continue
    def fmt(g,side):
        o,mn,ops,t=g
        if isinstance(t,tuple):t='->%X'%t[1] if side==0 else '->%X'%(int(L[posr[t[1]]]['instruction'].get('address',0))-la if posr.get(t[1]) is not None and posr[t[1]]<len(L) and L[posr[t[1]]].get('instruction') else -t[1])
        if mn=='bl':ops=''
        if re.search(r'sda21|\(0\)|,0$',ops) and t is not None and not t.startswith('->'):ops=re.sub(r',-?\d+\(0\)$','',ops)
        ops=ops.replace(',0,0','') if mn.startswith('psq') else ops
        if t is not None and not t.startswith('->'):ops=re.sub(r'(,|^)-?\d+\(r\d+\)$|(,|^)(-?\d+|0x[0-9a-f]+|[0-9a-f]+ <.*>)$',r'\1\2',ops)
        return (mn+' '+ops).strip()+(' '+t if t else '')
    fa=fmt(a,0) if a else None; fb=fmt(b,1) if b else None
    if a and b:
        ta=tok.findall(fa);tb=tok.findall(fb)
        if tok.sub('@',fa)==tok.sub('@',fb) and len(ta)==len(tb):
            ch=[]
            for p,q in zip(ta,tb):
                if m.get(p,p)!=q:ch.append('%s=%s'%(p,q));
                m[p]=q
            s=fa+(' {%s}'%' '.join(ch) if ch else '')
        else:
            s=fa+'  |~ '+fb
            for p,q in zip(ta[:1],tb[:1]):m[p]=q
    elif a:s=fa+'  |-'
    elif b:s='|+ '+fb
    o=a[0] if a else prev
    prev=o
    if o is None or not(lo<=o<hi):continue
    if a and (o in targets):flush();line.append('%X:'%o)
    if not line:line.append('%X'%o)
    line.append(s)
    if len(line)>=9 or (a and a[1].startswith('b')):flush()
flush()
