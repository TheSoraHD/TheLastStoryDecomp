#!/usr/bin/env python3
"""datacmp.py [--unit U] [--all]: data of our objects against the original split, symbol by symbol (auditoria-20261212).
MIT licence.

A unit that is not linked (`matching: false`) is not checked by `main.dol: OK`, and objdiff compares the data
only by its percentage; the PC port uses our tables. For every data symbol (.data/.rodata/.sdata/.sdata2) defined
with the same name in both objects (and of the same size), prints the ones whose bytes differ, with the first
differing words. Relocated words are compared through their targets' names (pointers are zero in the object).
By default only units with `matching: false`.
  unit symbol size first-differences
"""
import os, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

SECS = ('.data', '.rodata', '.sdata', '.sdata2')

def load(path):
    out = {}
    with open(path, 'rb') as f:
        e = ELFFile(f)
        secs = list(e.iter_sections())
        st = e.get_section_by_name('.symtab')
        if st is None:
            return out
        rel = {}
        for s in secs:
            if isinstance(s, RelocationSection):
                tgt = secs[s['sh_info']]
                if tgt.name in SECS:
                    for r in s.iter_relocations():
                        sym = st.get_symbol(r['r_info_sym'])
                        rel[(tgt.name, r['r_offset'])] = (sym.name, r['r_addend'])
        data = {}
        for s in st.iter_symbols():
            idx = s['st_shndx']
            if not isinstance(idx, int) or idx == 0 or idx >= len(secs):
                continue
            sec = secs[idx]
            if sec.name not in SECS or s['st_size'] == 0 or not s.name or (s.name.startswith('@') and '--anon' not in sys.argv):
                continue
            if sec.name not in data:
                data[sec.name] = sec.data()
            v, n = s['st_value'], s['st_size']
            relocs = {o - v: rel[(sec.name, o)] for o in range(v, v + n, 1) if (sec.name, o) in rel}
            out[s.name] = (sec.name, data[sec.name][v:v + n], relocs)
    return out

def main():
    a = sys.argv[1:]
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    allu = '--all' in a
    gu = {u['name'].rsplit('.', 1)[0]: u.get('matching', False) for u in json.load(open('config/SLSP01/game_units.json'))}
    rep = json.load(open('build/SLSP01/report.json'))['units']
    for u in rep:
        n = u['name'][5:]
        if unit and n != unit:
            continue
        if not unit and not allu and gu.get(n, True):
            continue
        o, s = 'build/SLSP01/obj/%s.o' % n, 'build/SLSP01/src/%s.o' % n
        if not (os.path.exists(o) and os.path.exists(s)):
            continue
        try:
            A, B = load(o), load(s)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for name, (sec, da, ra) in A.items():
            if name not in B:
                continue
            sb, db, rb = B[name]
            note = '' if len(da) == len(db) else ' (size %d/%d)' % (len(da), len(db))
            diffs = []
            for i in range(0, min(len(da), len(db)), 4):
                wa, wb = da[i:i + 4], db[i:i + 4]
                xa, xb = ra.get(i), rb.get(i)
                if xa or xb:
                    # pointers: compare the targets by name (local labels differ: skip those)
                    if xa and xb and (xa[0] == xb[0] or xa[0].startswith(('@', 'lbl_', '...')) or xb[0].startswith(('@', 'lbl_', '...'))):
                        continue
                    if xa != xb:
                        diffs.append('+%x %s/%s' % (i, xa, xb))
                    continue
                if wa != wb:
                    diffs.append('+%x %s/%s' % (i, wa.hex(), wb.hex()))
            if diffs:
                print('%s\t%s\t%s\t%d%s\t%d diffs: %s' % (n, name, sec, len(da), note, len(diffs), ' '.join(diffs[:4])))

if __name__ == '__main__':
    main()
