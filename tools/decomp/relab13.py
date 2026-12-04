# relab.py unit old.o new.o : renames @N of the unit in symbols.txt from HEAD names via same-offset map old.o->new.o
import re,subprocess,sys
u,o1,o2=sys.argv[1:4]
def tab(o):
    out=subprocess.run(['/home/claude/binutils/powerpc-eabi-objdump','-t',o],capture_output=True,text=True).stdout
    d={}
    for l in out.split('\n'):
        p=l.split()
        if len(p)>=5 and p[-1].startswith('@') and p[-1][1:].isdigit():
            sec=[x for x in p if x.startswith('.')][0]
            d[(sec,p[0])]=p[-1]
    return d
a=tab(o1);b=tab(o2);m={a[k]:b[k] for k in a if k in b}
splits=open('config/SLSP01/splits.txt').read()
mm=re.search(r'^'+re.escape(u)+r'\.(?:cpp|c):\n((?:\t.*\n)+)',splits,re.M)
rs=[(int(x.group(2),16),int(x.group(3),16)) for x in re.finditer(r'\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)',mm.group(1)) if x.group(1)!='.text']
head=subprocess.run(['git','show','HEAD:config/SLSP01/symbols.txt'],capture_output=True,text=True).stdout.split('\n')
cur=open('config/SLSP01/symbols.txt').read().split('\n')
assert len(head)==len(cur)
n=0
for i,h in enumerate(head):
    x=re.match(r'(@\d+) = \.\w+:0x([0-9A-F]+)',h)
    if x and any(s<=int(x.group(2),16)<e for s,e in rs):
        nn=m.get(x.group(1))
        if nn: cur[i]=nn+h[len(x.group(1)):]; n+=1
        else: print('nomap',h[:60]); cur[i]=h
open('config/SLSP01/symbols.txt','w').write('\n'.join(cur))
print('renamed',n)
