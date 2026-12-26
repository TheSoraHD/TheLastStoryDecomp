# shiftlabels.py <symbols.txt de referencia> <unidades...>: rehace las etiquetas @N de una unidad con las de la referencia mas un desplazamiento constante (tras cambiar una cabecera; donde refmap2.py o posmap.py emparejan mal: GameEventScript). (causas10 qC)
import re,subprocess,sys,collections
ref=sys.argv[1]; sp=open('config/SLSP01/splits.txt').read(); p='config/SLSP01/symbols.txt'; L=open(p).read().split('\n')
old={}
for l in open(ref):
    k=re.match(r'(.+?) = (\.\w+):0x(\w+);',l)
    if k: old[(k[2],int(k[3],16))]=l.rstrip('\n')
for u in sys.argv[2:]:
    m=re.search(r'^'+re.escape(u)+r'\.(?:cpp|c):\n((?:\t.*\n)+)',sp,re.M); R=[(a[0],int(a[1],16),int(a[2],16)) for a in re.findall(r'(\.\w+)\s+start:0x(\w+) end:0x(\w+)',m[1])]
    have=set(subprocess.run(['/home/claude/binutils/powerpc-eabi-nm','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout.split())
    idx=[]
    for i,l in enumerate(L):
        k=re.match(r'@(\d+) = (\.\w+):0x(\w+);',l) or re.match(r'(\S+) = (\.\w+):0x(\w+);',l)
        if k and k[2]!='.text' and any(s==k[2] and b<=int(k[3],16)<e for s,b,e in R):
            o=old.get((k[2],int(k[3],16))); q=o and re.match(r'@(\d+) = ',o)
            if q: idx.append((i,int(q[1]),o))
    c=collections.Counter(d for d in range(-40,41) for _,n,_ in idx if '@%d'%(n+d) in have); d=c.most_common(3); print(u,len(idx),d)
    D=d[0][0]; n=0
    for i,x,o in idx:
        if '@%d'%(x+D) in have:
            nl=o.replace('@%d'%x,'@%d'%(x+D),1); n+=nl!=L[i]; L[i]=nl
        else: print('  sin sitio',o[:60],'| ahora',L[i][:50])
    print('  cambiadas',n)
open(p,'w').write('\n'.join(L))
