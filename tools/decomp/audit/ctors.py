#!/usr/bin/env python3
"""ctors.py: static initializers (.ctors entries, __sinit) of the unlinked units against the original
(auditoria-20261212). MIT licence.

A global object that the original constructs in its __sinit and ours leaves to zero (or the other way) is
not a function difference that objdiff reports when the __sinit has another name or is missing. Prints the
units whose .ctors entries (resolved to function names) differ:  unit orig [names] | ours [names]
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from elftools.elf.elffile import ELFFile

def ctors(path):
    e = ELFFile(open(path, 'rb')); st = e.get_section_by_name('.symtab'); syms = list(st.iter_symbols())
    out = []
    for sec in e.iter_sections():
        if sec.name in ('.rela.ctors', '.rela.dtors'):
            for r in sorted(sec.iter_relocations(), key=lambda r: r['r_offset']):
                s = syms[r['r_info_sym']]
                n = s.name
                if s['st_info']['type'] == 'STT_SECTION':
                    n = '%s+%x' % (e.get_section(s['st_shndx']).name, r['r_addend'])
                out.append((sec.name[5:], n))
    return out

for n, ours, orig, pct in symex.units():
    try:
        a, b = ctors(orig), ctors(ours)
    except Exception as ex:
        sys.stderr.write('%s: %s\n' % (n, ex)); continue
    if [x[0] for x in a] != [x[0] for x in b] or len(a) != len(b):
        print('%s\torig %s\t|\tours %s' % (n, a, b))
