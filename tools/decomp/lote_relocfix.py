# relocfix.py: pone en add_relocations de config.yml el nombre actual de cada '@N!.sec:0xADDR' o '@N' (por direccion, frente a $MAINREF)
import re,os
M=os.environ.get('MAINREF','/home/claude/mainref')
def syms(p):
    d={}
    for l in open(p):
        m=re.match(r'(\S+) = (\.\w+):0x([0-9A-F]+);',l)
        if m: d[int(m.group(3),16)]=m.group(1)
    return d
new=syms('config/SLSP01/symbols.txt'); p='config/SLSP01/config.yml'; s=open(p).read(); old=syms(M+'/config/SLSP01/symbols.txt'); inv={}
for a,n in old.items():
    if n.startswith('@'): inv.setdefault(n,[]).append(a)
i=s.index('add_relocations'); head,t=s[:i],s[i:]
def f(m):
    if m.group(3): return new[int(m.group(3),16)]+m.group(2)
    a=inv.get(m.group(1),[]); return new[a[0]] if len(a)==1 else m.group(0)
t2=re.sub(r'(@\d+)(!\.\w+:0x([0-9A-F]+))?',f,t)
if t2!=t: open(p,'w').write(head+t2)
print('cambios', sum(a!=b for a,b in zip(t.split('\n'),t2.split('\n'))))
