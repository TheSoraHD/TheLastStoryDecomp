#!/usr/bin/env python3
"""vtglobal.py: vtables of the original compared with ours wherever ours emits them (auditoria-20261212).
MIT licence.

datacmp.py pairs the vtables of a unit with the same unit; a vtable that ours emits in another unit (a class
of a header whose first virtual is defined elsewhere) is not compared. This collects every __vt__ of the
original objects of the unlinked units and of all our objects and compares the slots (relocation target
names) by name of the vtable:  vtable  slot  orig | ours  (units)
"""
import os, sys, glob, json
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
from elftools.elf.elffile import ELFFile

def vts(path):
    out = {}
    try:
        e = ELFFile(open(path, 'rb'))
    except Exception:
        return out
    st = e.get_section_by_name('.symtab')
    if st is None:
        return out
    syms = list(st.iter_symbols())
    rel = {}
    for sec in e.iter_sections():
        if sec.name.startswith('.rela') and sec.name[5:] in ('.data', '.rodata'):
            idx = e.get_section_index(sec.name[5:])
            for r in sec.iter_relocations():
                s = syms[r['r_info_sym']]
                n = s.name if s['st_info']['type'] != 'STT_SECTION' else e.get_section(s['st_shndx']).name
                rel[(idx, r['r_offset'])] = (n, r['r_addend'])
    for s in syms:
        if s.name.startswith('__vt__') and isinstance(s['st_shndx'], int):
            v, z, i = s['st_value'], s['st_size'], s['st_shndx']
            out[s.name] = [rel.get((i, o), (None, 0))[0] for o in range(v, v + z, 4)]
    return out

rep = json.load(open('build/SLSP01/report.json'))['units']
orig = {}
for u in rep:
    n = u['name'][5:]
    p = 'build/SLSP01/obj/%s.o' % n
    if os.path.exists(p) and os.path.exists('build/SLSP01/src/%s.o' % n):
        for k, v in vts(p).items():
            orig.setdefault(k, (n, v))
ours = {}
for p in glob.glob('build/SLSP01/src/**/*.o', recursive=True):
    n = p[len('build/SLSP01/src/'):-2]
    for k, v in vts(p).items():
        ours.setdefault(k, (n, v))
for k, (un, v) in sorted(orig.items()):
    if k not in ours:
        continue
    uo, w = ours[k]
    if uo == un:
        continue  # same unit: datacmp.py
    for i, (a, b) in enumerate(zip(v, w)):
        if a and b and a != b:
            print('%s\t+%x\t%s | %s\t(%s / %s)' % (k[:60], i * 4, a[:60], b[:60], un, uo))
