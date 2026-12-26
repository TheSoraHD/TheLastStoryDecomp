# desp.py <unidad>: etiquetas @N que ya no existen en nuestro .o -> @N+k, con el k (el mismo para todas, o por grupos) que encaja en seccion y tamano
import re,subprocess,sys
u=sys.argv[1]
o=subprocess.run(['/home/claude/binutils/powerpc-eabi-objdump','-t','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout
S={}
for l in o.split('\n'):
    m=re.search(r'(\.\w+)\t([0-9a-f]{8}) (@\d+)$',l)
    if m: S[int(m.group(3)[1:])]=(m.group(1),int(m.group(2),16))
sp=open('config/SLSP01/splits.txt').read(); m=re.search(r'^'+re.escape(u)+r'\.(?:cpp|c):\n((?:\t.*\n)+)',sp,re.M)
rs=[(int(a,16),int(b,16)) for a,b in re.findall(r'start:0x([0-9A-F]+) end:0x([0-9A-F]+)',m.group(1))]
p='config/SLSP01/symbols.txt'; L=open(p).read().split('\n'); F=[]
for i,l in enumerate(L):
    mm=re.match(r'@(\d+) = (\.\w+):0x([0-9A-F]+); // type:\w+ size:0x(\w+)',l)
    if mm and any(a<=int(mm.group(3),16)<b for a,b in rs) and int(mm.group(1)) not in S: F.append((i,int(mm.group(1)),mm.group(2),int(mm.group(4),16)))
while F:
    best=max(((sum(S.get(n+k)==(s,z) for _,n,s,z in F),-abs(k),k) for k in range(-3000,3000) if k),default=(0,0,0))
    if not best[0]: break
    k=best[2]; R=[]
    for f in F:
        if S.get(f[1]+k)==(f[2],f[3]): L[f[0]]=L[f[0]].replace('@%d'%f[1],'@%d'%(f[1]+k),1)
        else: R.append(f)
    print('k',k,'arregla',len(F)-len(R),'quedan',len(R)); F=R
open(p,'w').write('\n'.join(L))
