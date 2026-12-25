import json,subprocess,sys
from elftools.elf.elffile import ELFFile
def P(p):
    try: e=ELFFile(open(p,'rb'))
    except Exception: return None
    i=e.get_section_index('.rodata')
    if not i: return None
    d=e.get_section(i).data()
    st=[y['st_value'] for y in e.get_section_by_name('.symtab').iter_symbols() if y.name=='@stringBase0' and y['st_shndx']==i]
    return d[st[0]:].rstrip(b'\0').split(b'\0') if st else None
R=b'basic_string::reserve length_error'
out=[]
for g in json.load(open('config/SLSP01/game_units.json')):
    u=g['name'].rsplit('.',1)[0]; b=P('build/SLSP01/src/%s.o'%u)
    if not b or not any(s.startswith(b'basic_string') for s in b): continue
    a=P('build/SLSP01/obj/%s.o'%u)
    if a!=b and a:
        A=[s for s in a if s.startswith((b'basic_string',b'vector length'))];B=[s for s in b if s.startswith((b'basic_string',b'vector length'))]
        if A!=B: out.append(u); print(u,g.get('matching'),[s.decode()[:24] for s in A],[s.decode()[:24] for s in B],file=sys.stderr)
print(' '.join(out))
