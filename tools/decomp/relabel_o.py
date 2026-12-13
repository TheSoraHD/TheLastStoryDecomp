#!/usr/bin/env python3
# relabel_o.py <unit> <old.o> <new.o>: renames @N labels of symbols.txt (inside the unit ranges of splits.txt) from
# the names of old.o to the names of new.o at the same (section, offset).
import re,subprocess,sys
u,old,new=sys.argv[1:4]
def syms(o):
    out=subprocess.run(['build/binutils/powerpc-eabi-objdump','-t',o],capture_output=True,text=True).stdout
    d={}
    for l in out.split('\n'):
        p=l.split()
        if len(p)>=6 and p[-1].startswith('@') and re.match(r'@\d+$',p[-1]):
            sec=p[-3] if p[-2].startswith('0') else p[-2]
            # format: value flags... section size name
            m=re.match(r'([0-9a-f]+)\s.*\s(\.\S+)\s+([0-9a-f]+)\s+(@\d+)$',l)
            if m: d[m.group(4)]=(m.group(2),int(m.group(1),16))
    return d
a=syms(old); b=syms(new)
inv={v:k for k,v in b.items()}
ren={}
for n,key in a.items():
    if key in inv and inv[key]!=n: ren[n]=inv[key]
splits=open('config/SLSP01/splits.txt').read()
m=re.search(r'^'+re.escape(u)+r'\.(?:cpp|c):\n((?:\t.*\n)+)',splits,re.M)
rs=[]
for l in m.group(1).split('\n'):
    mm=re.match(r'\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)',l)
    if mm: rs.append((int(mm.group(2),16),int(mm.group(3),16)))
lines=open('config/SLSP01/symbols.txt').read().split('\n')
cnt=0
for i,l in enumerate(lines):
    mm=re.match(r'(@\d+)( = \.\w+:0x([0-9A-F]+);.*)$',l)
    if mm and mm.group(1) in ren:
        addr=int(mm.group(3),16)
        if any(s<=addr<e for s,e in rs):
            lines[i]=ren[mm.group(1)]+mm.group(2); cnt+=1
open('config/SLSP01/symbols.txt','w').write('\n'.join(lines))
print('renamed',cnt,'of',len(ren))
