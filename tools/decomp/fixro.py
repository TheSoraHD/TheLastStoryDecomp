# fixro.py <unidad> (causas2-20261217 qQ; tras pd.sh, desde la raiz): las @N de symbols.txt que faltan en nuestro .o toman el nombre del nuestro en el mismo desplazamiento y tamano
import re,subprocess,sys
u=sys.argv[1]; P='config/SLSP01/symbols.txt'
sp=open('config/SLSP01/splits.txt').read(); m=re.search(r'^'+re.escape(u)+r'\.(?:cpp|c):\n((?:\t.*\n)+)',sp,re.M)
R=[(a,int(b,16),int(c,16)) for a,b,c in re.findall(r'\t(\.\w+)\s+start:0x(\w+) end:0x(\w+)',m.group(1)) if a!='.text']
o=subprocess.run(['build/binutils/powerpc-eabi-objdump','-t','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout
names=set(); pos={}
for l in o.split('\n'):
    t=l.split()
    if len(t)>4: names.add(t[-1]); 
    if len(t)>4 and t[-1][0]=='@': pos[t[-3],int(t[0],16)]=(t[-1],int(t[-2],16))
L=open(P,encoding='latin-1').read().split('\n'); n=0
for i,l in enumerate(L):
    m=re.match(r'(@\d+) = (\.\w+):0x(\w+); // type:object size:0x(\w+)',l)
    if m and m.group(1) not in names:
        a=int(m.group(3),16)
        for s,b,e in R:
            if s==m.group(2) and b<=a<e and (s,a-b) in pos and pos[s,a-b][1]==int(m.group(4),16):
                L[i]=pos[s,a-b][0]+l[len(m.group(1)):]; n+=1
open(P,'w',encoding='latin-1').write('\n'.join(L)); print(n,'arregladas')
