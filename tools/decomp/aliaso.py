#!/usr/bin/env python3
# aliaso.py <unit> <out.o>: copy of our .o with global aliases for the original's global names
# (same section and offset) that our .o does not define. Test only (linktest.py). MIT.
import sys,subprocess
from elftools.elf.elffile import ELFFile
from elftools.elf.sections import SymbolTableSection
def syms(p):
    d={};g={}
    with open(p,'rb') as f:
        e=ELFFile(f)
        for s in e.iter_sections():
            if isinstance(s,SymbolTableSection):
                for y in s.iter_symbols():
                    sh=y['st_shndx']
                    if not isinstance(sh,int) or sh==0: continue
                    sec=e.get_section(sh).name
                    d.setdefault((sec,y['st_value']),[]).append(y.name)
                    if y['st_info']['bind'] in('STB_GLOBAL','STB_WEAK'): g[y.name]=(sec,y['st_value'],y['st_info']['type'])
    return d,g
u,out=sys.argv[1],sys.argv[2]
only=set(sys.argv[3].split(',')) if len(sys.argv)>3 else None
od,og=syms('build/SLSP01/obj/%s.o'%u); md,mg=syms('build/SLSP01/src/%s.o'%u)
args=[]
for n,(sec,v,t) in og.items():
    if n in mg or n.startswith('@'): continue
    if only is not None and n not in only: continue
    if (sec,v) in md:
        fl='global,'+('function' if t=='STT_FUNC' else 'object')
        args+=['--add-symbol','%s=%s:0x%x,%s'%(n,sec,v,fl)]
        print('alias',n,'=',md[(sec,v)][0],file=sys.stderr)
    else: print('noalias',n,sec,hex(v),file=sys.stderr)
subprocess.run(['powerpc-linux-gnu-objcopy']+args+['build/SLSP01/src/%s.o'%u,out],check=True)
