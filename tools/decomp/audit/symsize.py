#!/usr/bin/env python3
"""symsize.py: data symbols whose size differs from the original (auditoria-20261212). MIT licence.

objdiff and the code compare do not look at the size of the objects a unit defines; for an unlinked unit a
.bss/.sbss array or a table shorter than the original is not caught by main.dol either, and on PC a write past
the end lands on the next object. Prints, per unit, the named data symbols (not @N, not functions) defined
in both objects whose sizes differ:  unit section symbol orig_size ours_size
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from elftools.elf.elffile import ELFFile

def syms(path):
    out = {}
    with open(path, 'rb') as f:
        e = ELFFile(f)
        st = e.get_section_by_name('.symtab')
        for s in st.iter_symbols():
            if s['st_info']['type'] != 'STT_OBJECT' or s['st_shndx'] in ('SHN_UNDEF', 'SHN_ABS'):
                continue
            if s.name.startswith('@') or not s.name:
                continue
            sec = s['st_shndx']
            if sec == 'SHN_COMMON':
                sn = 'common'
            else:
                sn = e.get_section(sec).name
            out[s.name] = (sn, s['st_size'])
    return out

for n, ours, orig, pct in symex.units():
    try:
        a, b = syms(orig), syms(ours)
    except Exception as ex:
        sys.stderr.write('%s: %s\n' % (n, ex)); continue
    for k, (sn, sz) in sorted(a.items()):
        if k in b and b[k][1] != sz and sz and b[k][1]:
            print('%s\t%s\t%s\t%d\t%d' % (n, sn, k, sz, b[k][1]))
