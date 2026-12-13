#!/usr/bin/env python3
"""weakodr.py: weak functions defined with different bodies in several of our objects (auditoria-20261212).
MIT licence.

On the Wii each unit is checked against its own copy of an inline or template function, but a linker keeps
one weak copy per name: when two units define the same name with different bodies (two headers, an inline
written again in a .cpp), the PC build runs one of them everywhere. Prints the names whose code differs
(instructions with a relocation are masked, the relocation targets are compared by name):
  name  number of bodies  units per body
"""
import os, sys, glob, hashlib, collections
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
from elftools.elf.elffile import ELFFile

def bodies(path):
    out = {}
    try:
        e = ELFFile(open(path, 'rb'))
    except Exception:
        return out
    st = e.get_section_by_name('.symtab')
    if st is None:
        return out
    syms = list(st.iter_symbols())
    rels = collections.defaultdict(dict)
    for sec in e.iter_sections():
        if sec.name.startswith('.rela.text'):
            idx = e.get_section_index(sec.name[5:])
            for r in sec.iter_relocations():
                s = syms[r['r_info_sym']]
                n = s.name if s['st_info']['type'] != 'STT_SECTION' else e.get_section(s['st_shndx']).name
                if n.startswith('@') or n.startswith('.'):
                    n = '@'
                rels[idx][r['r_offset'] & ~3] = (n, r['r_info_type'])
    for s in syms:
        if s['st_info']['type'] != 'STT_FUNC' or s['st_info']['bind'] != 'STB_WEAK' or not isinstance(s['st_shndx'], int):
            continue
        sec = e.get_section(s['st_shndx']); v, z = s['st_value'], s['st_size']
        d = bytearray(sec.data()[v:v + z]); rs = []
        for o in range(v, v + z, 4):
            if o in rels[s['st_shndx']]:
                d[o - v:o - v + 4] = b'\0\0\0\0'; rs.append(rels[s['st_shndx']][o])
        out[s.name] = hashlib.sha1(bytes(d) + repr(rs).encode()).hexdigest()[:10]
    return out

groups = collections.defaultdict(lambda: collections.defaultdict(list))
for p in glob.glob('build/SLSP01/src/**/*.o', recursive=True):
    u = p[len('build/SLSP01/src/'):-2]
    for n, h in bodies(p).items():
        groups[n][h].append(u)
for n, hs in sorted(groups.items()):
    if len(hs) > 1:
        print('%s\t%d\t%s' % (n, len(hs), ' | '.join('%s(%d): %s' % (h, len(us), ','.join(us[:3])) for h, us in hs.items())))
