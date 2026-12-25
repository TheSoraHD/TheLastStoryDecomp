# symidx.py <simbolo>: unidades (orden de enlace) que lo definen (src y obj)
import sys,re,os,pickle
sys.path.insert(0,'/usr/lib/python3')
from elftools.elf.elffile import ELFFile
P='/home/claude/scratch/symidx.pkl'
if not os.path.exists(P) or '-r' in sys.argv:
    bn=open('build.ninja').read();m=re.search(r'^build build/SLSP01/main\.elf: link \$\n(.*?)\| \$',bn,re.S|re.M)
    objs=m.group(1).replace('$\n',' ').split();I={}
    for k,o in enumerate(objs):
        u=re.sub(r'^build/SLSP01/(src|obj)/','',o)
        for d in ('src','obj'):
            p='build/SLSP01/%s/%s'%(d,u)
            if not os.path.exists(p): continue
            st=ELFFile(open(p,'rb')).get_section_by_name('.symtab')
            for s in st.iter_symbols():
                if s['st_shndx']=='SHN_UNDEF' or not s.name: continue
                I.setdefault(s.name,[]).append((k,u,d,s['st_info']['bind'][4:],s['st_value'],s['st_size'],'enlazada' if '/src/' in o else ''))
    pickle.dump(I,open(P,'wb'))
I=pickle.load(open(P,'rb'))
for a in sys.argv[1:]:
    if a!='-r':
        print('==',a)
        for r in I.get(a,[]): print(*r)
