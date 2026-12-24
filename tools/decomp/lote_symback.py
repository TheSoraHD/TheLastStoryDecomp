# symback.py <commit> <unidad...>: repone en symbols.txt las lineas de los tramos de esas unidades como estaban en <commit>
import sys,re,subprocess
c=sys.argv[1];us=set(sys.argv[2:]);rg=[];cur=None
for l in open('config/SLSP01/splits.txt'):
    m=re.match(r'^(\S+)\.(?:cpp|c):',l)
    if m: cur=m.group(1);continue
    m=re.match(r'\s+\.\w+\s+start:0x(\w+) end:0x(\w+)',l)
    if m and cur in us: rg.append((int(m.group(1),16),int(m.group(2),16)))
A=lambda l:(lambda m:int(m.group(1),16) if m else None)(re.search(r' = \.\w+:0x([0-9A-Fa-f]{8});',l))
In=lambda a:a is not None and any(s<=a<e for s,e in rg)
old=subprocess.run(['git','show',c+':config/SLSP01/symbols.txt'],capture_output=True,text=True).stdout.split('\n')
O={}
for l in old:
    if In(A(l)): O.setdefault(A(l),[]).append(l)
new=open('config/SLSP01/symbols.txt').read().split('\n');out=[];done=set();n=0
for l in new:
    a=A(l)
    if In(a):
        if a in O:
            if a not in done: out+=O[a];done.add(a);n+=l not in O[a]
            continue
    out.append(l)
print('cambiadas',n,'sin sitio',len(set(O)-done));open('config/SLSP01/symbols.txt','w').write('\n'.join(out))
