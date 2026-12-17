#!/usr/bin/env python3
# posmap.py <unidad>: re-empareja los @N de symbols.txt del split por posicion con nuestro .o (sin MAINREF; vale cuando solo se renumeran)
import re,subprocess,sys
u=sys.argv[1];sp=open('config/SLSP01/splits.txt').read()
m=re.search(r'^'+re.escape(u)+r'\.(?:cpp|c):\n((?:\t.*\n)+)',sp,re.M)
rs={s:(int(a,16),int(b,16)) for s,a,b in re.findall(r'\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)',m.group(1))}
o=subprocess.run(['build/binutils/powerpc-eabi-objdump','-t','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout
pos={}
for l in o.split('\n'):
    p=l.split()
    if len(p)>=5 and p[-1].startswith('@') and not p[-1].startswith('@STRING'):
        sec=p[-3];pos.setdefault((sec,int(p[0],16)),p[-1])
L=open('config/SLSP01/symbols.txt').read().split('\n');n=0
for i,l in enumerate(L):
    mm=re.match(r'(@\d+) = (\.\w+):0x([0-9A-F]+);',l)
    if not mm or mm.group(2) not in rs: continue
    a,b=rs[mm.group(2)];x=int(mm.group(3),16)
    if not a<=x<b: continue
    nm=pos.get((mm.group(2),x-a))
    if nm and nm!=mm.group(1): L[i]=nm+l[len(mm.group(1)):];n+=1
open('config/SLSP01/symbols.txt','w').write('\n'.join(L));print('renamed',n)
