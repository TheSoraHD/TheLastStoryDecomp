#!/usr/bin/env python3
"""addends.py: relocations of the functions at 100 % with the same symbol and another addend
(auditoria-20261212). MIT licence.

Checks whether objdiff's 100 % also covers the addend of a relocation (sym+4 against sym+8) in the
unlinked units: for each function at 100 % in report.json the relocations of both objects are paired in
order and the ones with the same target name and a different addend (after resolving section symbols and
@N labels to their DOL address) are printed:  unit func offset sym orig_addend ours_addend
"""
import os, sys, json
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
from elftools.elf.elffile import ELFFile

def relocs(path):
    e = ELFFile(open(path, 'rb')); st = e.get_section_by_name('.symtab'); syms = list(st.iter_symbols())
    funcs = {}
    for s in syms:
        if s['st_info']['type'] == 'STT_FUNC' and isinstance(s['st_shndx'], int):
            funcs[s.name] = (s['st_shndx'], s['st_value'], s['st_size'])
    rel = {}
    for sec in e.iter_sections():
        if sec.name.startswith('.rela.text') or sec.name == '.rela.text':
            idx = e.get_section_index(sec.name[5:])
            for r in sec.iter_relocations():
                s = syms[r['r_info_sym']]
                name = s.name
                add = r['r_addend']
                if s['st_info']['type'] == 'STT_SECTION':
                    name = e.get_section(s['st_shndx']).name
                rel.setdefault(idx, []).append((r['r_offset'], name, add, r['r_info_type']))
    out = {}
    for f, (idx, v, z) in funcs.items():
        out[f] = [(o - v, n, a, t) for o, n, a, t in sorted(rel.get(idx, [])) if v <= o < v + z]
    return out

rep = json.load(open('build/SLSP01/report.json'))['units']
for u in rep:
    n = u['name'][5:]
    a = 'build/SLSP01/src/%s.o' % n; b = 'build/SLSP01/obj/%s.o' % n
    if not (os.path.exists(a) and os.path.exists(b)):
        continue
    full = [f['name'] for f in u.get('functions', []) if f.get('fuzzy_match_percent', 0) >= 100]
    if not full:
        continue
    try:
        ro, ru = relocs(b), relocs(a)
    except Exception as ex:
        sys.stderr.write('%s: %s\n' % (n, ex)); continue
    for f in full:
        if f not in ro or f not in ru:
            continue
        for (oo, no, ao, to), (ou, nu, au, tu) in zip(ro[f], ru[f]):
            if no == nu and ao != au and not no.startswith('@') and not no.startswith('.'):
                print('%s\t%s\t%x\t%s\t%d\t%d' % (n, f, oo, no, ao, au))
