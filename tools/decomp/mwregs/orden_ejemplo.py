# orden_ejemplo.py: escribe spec.txt y tgt.txt de KPADMplsMath 0x8065AFB0 para orden.cpp (causas12 qEST)
import sys;sys.path.insert(0,'/tmp');sys.path.insert(0,'/home/claude/work-EST/tools/decomp/mwregs')
import re,subprocess
# espec: "S nombre" y lineas "key tipo s0 s1 addr"
S=[]
def P(u,i,v,j):return 'p.%s%s%s%s'%(u,i,v,j)
val=lambda u,i:('Z.'+i) if u=='Z' else 'L.'+u+i
AD={(u,i):1+3*'XYZ'.index(u)+'xyz'.index(i) for u in 'XYZ' for i in 'xyz'}
def ld(u,i):return ('L.'+u+i,'l','-','-',AD[u,i])
S.append(('0',[('len','r','-','-',0),('inv','d','-','len',0)]))
for i in 'xyz':S.append(('Z'+i,[ld('Z',i),('Z.'+i,'m','L.Z'+i,'inv',0),('st.Z'+i,'s','Z.'+i,'-',AD['Z',i])]))
for r,(u,v) in enumerate((('Y','Z'),('Z','X'),('X','Y'))):
    for k in range(3):
        i,j='xyz'[(k+1)%3],'xyz'[(k+2)%3];o=[]
        for a,b in((i,j),(j,i)):
            for w,q in((u,a),(v,b)):
                if w!='Z':o.append(ld(w,q))
            o.append((P(u,a,v,b),'m',val(u,a),val(v,b),0))
        c='c%d%s'%(r,'xyz'[k]);o+=[(c,'-',P(u,i,v,j),P(u,j,v,i),0),('st.'+c,'s',c,'-',20+3*r+k)];S.append((c,o))
S.append(('sq',[('q.z','m','c0z','c0z',0),('q.x','m','c0x','c0x',0),('q.y','m','c0y','c0y',0),('s1','+','q.x','q.y',0),('s2','+','q.z','s1',0),('bl','b','-','-',0)]))
open('/tmp/g/spec.txt','w').write(''.join('S %s\n'%n+''.join('%s %s %s %s %d\n'%t for t in o) for n,o in S))
# destino
L=subprocess.run(['python3','tools/decomp/fasm.py','msc/src/RVL_SDK/kpad/KPADMplsMath_unk','fn_8065AFB0'],cwd='/home/claude/work-EST',capture_output=True,text=True).stdout.split('\n')
bl=[k for k,l in enumerate(L) if 'bl sqrt' in l];B=L[bl[2]+1:bl[3]+1]
defs={(o[1],o[2],o[3]):o[0] for n,q in S for o in q if o[1] in 'm+-d'}
v={'f1':'raw','f30':'-'};out=[]
for l in B:
    a=l.split(None,2)[1:];op=a[0];r=[x.strip() for x in a[1].split(',')] if len(a)>1 else []
    if op=='bl':out.append(('bl',-1));continue
    if op=='frsp':k='len'
    elif op in('lfs','stfs'):
        off,b=re.match(r'(0x[0-9a-f]+)\((r\d+)\)',r[1]).groups();o=int(off,16)
        if op=='lfs':k='L.'+'XYZ'[o//12]+'xyz'[o%12//4]
        else:out.append((('st.Z'+'xyz'[(o-24)//4]) if b=='r31' else 'st.c%d%s'%((o-8)//12,'xyz'[(o-8)%12//4]),-1));continue
    else:
        t={'fdivs':'d','fmuls':'m','fadds':'+','fsubs':'-'}[op];x,y=v[r[1]],v[r[2]];k=defs.get((t,x,y)) or defs.get((t,y,x));assert k,(l,x,y)
        if (t,x,y) not in defs:print('operandos al reves',k)
    v[r[0]]=k;out.append((k,int(r[0][1:])))
open('/tmp/g/tgt.txt','w').write(''.join('%s %d\n'%x for x in out));print(len(out),len(B),' '.join('%s:%d'%x for x in out))
