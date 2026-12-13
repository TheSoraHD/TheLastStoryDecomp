#!/usr/bin/env python3
"""strextra.py: strings of our string pools that the original pools of the unit do not have
(auditoria-20261212). MIT licence.

poolcheck.py reports the strings of the original that ours lacks; a string only ours has is a name the C
uses and the original never does (a node, a pane, a sound or a file of another spelling). For each unit with
both objects this prints the strings of @stringBase0 / @wstringBase0 (and @STRING@ objects) of ours that
are not in any pool of the original object:  unit  string
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from elftools.elf.elffile import ELFFile

def pools(path):
    e = ELFFile(open(path, 'rb')); st = e.get_section_by_name('.symtab'); out = set()
    for s in st.iter_symbols():
        if not isinstance(s['st_shndx'], int) or not s.name:
            continue
        n = s.name
        if not (n.startswith('@stringBase') or n.startswith('@wstringBase') or n.startswith('@STRING@')):
            continue
        sec = e.get_section(s['st_shndx'])
        if sec['sh_type'] == 'SHT_NOBITS':
            continue
        d = sec.data()[s['st_value']:s['st_value'] + s['st_size']]
        if n.startswith('@wstring'):
            try:
                for x in d.decode('utf-16-be', 'replace').split('\0'):
                    if x: out.add('L' + x)
            except Exception:
                pass
        else:
            for x in d.split(b'\0'):
                if x: out.add(x.decode('latin1'))
    return out

for n, ours, orig, pct in symex.units():
    try:
        a, b = pools(orig), pools(ours)
    except Exception as ex:
        sys.stderr.write('%s: %s\n' % (n, ex)); continue
    if not a:
        continue
    for x in sorted(b - a):
        print('%s\t%r' % (n, x[:100]))
