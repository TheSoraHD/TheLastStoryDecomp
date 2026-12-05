#!/usr/bin/env python3
# constcmp.py <unit...>: (enlazar4-20261205) values of the .sdata2/.rodata constants loaded by each function, ours
# against the original, in instruction order (objdiff matches the labels by position, so a constant written with
# the wrong value, or two constants swapped, still gives 100 %). Prints the functions whose value sequences
# differ. Needs dtk (build/tools/dtk) and pyelftools. MIT licence.
import sys,subprocess,re,struct,tempfile,os
from elftools.elf.elffile import ELFFile
def symvals(p):
    vals={}
    with open(p,'rb') as f:
        e=ELFFile(f); st=e.get_section_by_name('.symtab')
        for s in st.iter_symbols():
            if s['st_shndx'] in ('SHN_UNDEF','SHN_ABS') or not s.name: continue
            sec=e.get_section(s['st_shndx'])
            if sec.name not in ('.sdata2','.rodata') or sec.header['sh_type']=='SHT_NOBITS': continue
            d=sec.data(); o=s['st_value']; n=s['st_size'] or 4
            if n==4: vals[s.name]='%g'%struct.unpack('>f',d[o:o+4])[0]
            elif n==8 and sec.name=='.sdata2' or (n==8 and s.name.startswith('@')): vals[s.name]='d%g'%struct.unpack('>d',d[o:o+8])[0]
    return vals
def funcs(p):
    t=tempfile.mktemp(suffix='.s'); subprocess.run(['build/tools/dtk','elf','disasm',p,t],capture_output=True)
    out={}; cur=None
    for l in open(t,encoding='latin-1'):
        m=re.match(r'\.fn (\S+)',l)
        if m: cur=m.group(1).strip('"'); out[cur]=[]; continue
        if cur and '@sda21' in l or (cur and '@l' in l):
            m=re.search(r'"?([@\w$<>,:\.]+)"?@(sda21|l)\b',l)
            if m: out[cur].append(m.group(1))
    os.unlink(t); return out
for u in sys.argv[1:]:
    po='build/SLSP01/obj/%s.o'%u; pn='build/SLSP01/src/%s.o'%u
    if not (os.path.exists(po) and os.path.exists(pn)): continue
    vo,vn=symvals(po),symvals(pn); fo,fn=funcs(po),funcs(pn)
    for f in fo:
        if f not in fn: continue
        a=[vo[x] for x in fo[f] if x in vo]; b=[vn[x] for x in fn[f] if x in vn]
        if a!=b: print('%s %s\n  orig %s\n  ours %s'%(u,f[:60],' '.join(a)[:200],' '.join(b)[:200]))
