#!/usr/bin/env python3
"""secmove.py: named objects that are initialized on one side and zero (bss) on the other
(auditoria-20261212). MIT licence.

A global defined `static int s = 5;` in the original and `static int s;` here (or the other way) moves from
.data/.sdata to .bss/.sbss; datacmp.py compares bytes and has none for bss. Prints, for the unlinked units,
the named objects whose section kind differs, with the original bytes when they are not all zero:
  unit symbol orig_section ours_section [orig bytes]
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from elftools.elf.elffile import ELFFile

BSS = ('.bss', '.sbss', 'common')

def objs(path):
    e = ELFFile(open(path, 'rb')); st = e.get_section_by_name('.symtab'); out = {}
    for s in st.iter_symbols():
        if s['st_info']['type'] != 'STT_OBJECT' or not s.name or s.name.startswith('@') or s['st_shndx'] in ('SHN_UNDEF', 'SHN_ABS'):
            continue
        if s['st_shndx'] == 'SHN_COMMON':
            out[s.name] = ('common', b'')
            continue
        sec = e.get_section(s['st_shndx'])
        d = b'' if sec.name in BSS or sec['sh_type'] == 'SHT_NOBITS' else sec.data()[s['st_value']:s['st_value'] + s['st_size']]
        out[s.name] = (sec.name, d)
    return out

for n, ours, orig, pct in symex.units():
    try:
        a, b = objs(orig), objs(ours)
    except Exception as ex:
        sys.stderr.write('%s: %s\n' % (n, ex)); continue
    for k, (sa, da) in a.items():
        if k not in b:
            continue
        sb, db = b[k]
        if (sa in BSS) != (sb in BSS):
            nz = da.strip(b'\0') or db.strip(b'\0')
            print('%s\t%s\t%s\t%s\t%s' % (n, k, sa, sb, (da or db)[:16].hex() if nz else 'zeros'))
