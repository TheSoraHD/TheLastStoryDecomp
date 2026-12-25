# valmap.py unidad sec...: renombra los @N de symbols.txt emparejando por orden y valor obj/src
import sys,re,difflib
from elftools.elf.elffile import ELFFile
u=sys.argv[1]; sp=open('config/SLSP01/splits.txt').read(); m=re.search(r'^'+re.escape(u)+r'\.cpp:\n((?:\t.*\n)+)',sp,re.M)[1]
def L(p,sn):
    e=ELFFile(open(p,'rb'));i=e.get_section_index(sn);d=e.get_section(i).data()
    return sorted((y['st_value'],y.name,d[y['st_value']:y['st_value']+max(4,y['st_size'])].hex()) for y in e.get_section_by_name('.symtab').iter_symbols() if y['st_shndx']==i and y['st_size'])
t=open('config/SLSP01/symbols.txt').read().split('\n'); n=0
for sn in sys.argv[2:]:
    base=int(re.search(re.escape(sn)+r'\s+start:0x(\w+)',m)[1],16)
    a=L('build/SLSP01/obj/%s.o'%u,sn);b=L('build/SLSP01/src/%s.o'%u,sn); mp={}
    for tg,i,j,k,l in difflib.SequenceMatcher(None,[x[2] for x in a],[x[2] for x in b],False).get_opcodes():
        if tg=='equal':
            for x,y in zip(a[i:j],b[k:l]): mp[base+x[0]]=y[1]
    for q,l in enumerate(t):
        r=re.match(r'(@\d+) = %s:0x(\w+);'%re.escape(sn),l)
        if r and int(r[2],16) in mp:
            w=mp[int(r[2],16)]
            if w[0]=='@' and w!=r[1]: t[q]=w+l[len(r[1]):]; n+=1
open('config/SLSP01/symbols.txt','w').write('\n'.join(t)); print('renombrados',n)
