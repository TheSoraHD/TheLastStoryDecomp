#!/usr/bin/env python3
"""jtcmp.py: switch jump tables of the unlinked units against the original (auditoria-20261212). MIT licence.

objdiff compares the relocation to a jump table, not its entries: a switch whose case labels point to the
wrong bodies (bodies in the same order, labels swapped) is 100 % in objdiff and wrong in the game. For each
table (an object in .rodata/.data whose relocations all point into .text) this resolves each entry to
(function, offset inside the function) and compares the tables of the same function in order. Prints
unit, function, table index and the entries that differ:  unit func #k  i: orig_off/ours_off
"""
import os, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
from elftools.elf.elffile import ELFFile

def tables(path):
    f = open(path, 'rb'); e = ELFFile(f); st = e.get_section_by_name('.symtab')
    syms = list(st.iter_symbols())
    text = {}
    for i, s in enumerate(syms):
        if s['st_info']['type'] == 'STT_FUNC' and isinstance(s['st_shndx'], int):
            text.setdefault(s['st_shndx'], []).append((s['st_value'], s['st_size'], s.name))
    out = collections.defaultdict(list)
    for sec in e.iter_sections():
        if not sec.name.startswith('.rela') or sec.name[5:] not in ('.rodata', '.data'):
            continue
        tgt = e.get_section_by_name(sec.name[5:])
        tsyms = sorted((s['st_value'], s['st_size'], s.name) for s in syms
                       if s['st_shndx'] == e.get_section_index(tgt.name) and s['st_info']['type'] == 'STT_OBJECT')
        rel = {}
        for r in sec.iter_relocations():
            s = syms[r['r_info_sym']]
            if not isinstance(s['st_shndx'], int):
                continue
            ts = e.get_section(s['st_shndx'])
            if not ts.name.startswith('.text'):
                rel[r['r_offset']] = None; continue
            a = s['st_value'] + r['r_addend']
            fn = next(((n, a - v) for v, z, n in text.get(s['st_shndx'], []) if v <= a < v + z), None)
            rel[r['r_offset']] = fn
        for v, z, n in tsyms:
            ent = [rel.get(o) for o in range(v, v + z, 4)]
            if len(ent) < 2 or any(x is None for x in ent):
                continue
            fns = set(x[0] for x in ent)
            if len(fns) != 1:
                continue
            out[fns.pop()].append([x[1] for x in ent])
    return out

for n, ours, orig, pct in symex.units():
    try:
        a, b = tables(orig), tables(ours)
    except Exception as ex:
        sys.stderr.write('%s: %s\n' % (n, ex)); continue
    for fn, ta in a.items():
        tb = b.get(fn)
        if tb is None:
            continue
        for k, (x, y) in enumerate(zip(ta, tb)):
            if len(x) != len(y):
                print('%s\t%s\t#%d\tlen %d/%d\t%.2f' % (n, fn, k, len(x), len(y), pct.get(fn, -1))); continue
            # same shape (relative order of the targets) but different targets
            rx = sorted(set(x)); ry = sorted(set(y))
            mx = [rx.index(t) for t in x]; my = [ry.index(t) for t in y]
            if mx != my:
                d = ['%d:%x/%x' % (i, p, q) for i, (p, q) in enumerate(zip(x, y)) if rx.index(p) != ry.index(q)]
                print('%s\t%s\t#%d\t%.2f\t%s' % (n, fn, k, pct.get(fn, -1), ' '.join(d[:12])))

# --bodies: for the tables of the same shape, the first call made by each case body (until the first
# unconditional branch) must be the same in both objects; a case label moved together with its body keeps
# the order of the targets but changes what each entry runs.
if '--bodies' in sys.argv:
    def firstcall(insns_by_off, start):
        offs = sorted(o for o in insns_by_off if o >= start)
        for o in offs[:60]:
            mn, ops, rel = insns_by_off[o]
            if mn == 'bl' and rel:
                return symex._plain(rel[1])
            if mn in ('b', 'blr', 'bctr'):
                return None
        return None
    for n, ours, orig, pct in symex.units():
        try:
            a, b = tables(orig), tables(ours)
            da, db = symex.disasm(orig), symex.disasm(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for fn, ta in a.items():
            tb = b.get(fn)
            if tb is None or fn not in da or fn not in db:
                continue
            ia = {o - da[fn][0]: (mn, ops, rel) for o, mn, ops, rel in da[fn][1]}
            ib = {o - db[fn][0]: (mn, ops, rel) for o, mn, ops, rel in db[fn][1]}
            for k, (x, y) in enumerate(zip(ta, tb)):
                if len(x) != len(y):
                    continue
                bad = []
                for i, (p, q) in enumerate(zip(x, y)):
                    cp, cq = firstcall(ia, p), firstcall(ib, q)
                    if cp and cq and cp != cq:
                        bad.append('%d:%s/%s' % (i, cp[:30], cq[:30]))
                if bad:
                    print('BODY\t%s\t%s\t#%d\t%.2f\t%s' % (n, fn, k, pct.get(fn, -1), ' '.join(bad[:6])))
