#!/usr/bin/env python3
"""consts.py [--unit U] [--min P]: constants and strings that objdiff does not compare (auditoria-20261212). MIT.

objdiff compares the relocation targets of the instructions by label, not by the value behind the label, so
a function can be at 100 % with a wrong float constant (0.0f for 1.0f) or another string of the same pool.
For each function in our object and in the original one this lists the constant loads (lfs/lfd/lwz... of
.sdata2/.rodata/.sdata through a relocation) and the addresses of strings (lis/addi, li ...@sda21), with their
values read from each object (by symbol index), aligns the two lists and prints the pairs whose value differs:
  unit func pct insn_orig value_orig | insn_ours value_ours
"""
import os, sys, re, struct, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

LOADS = ('lfs', 'lfd', 'lwz', 'lhz', 'lha', 'lbz', 'psq_l')

def items(path):
    syms = symex._syms(path)
    out = {}
    for name, (base, insns) in symex.disasm(path).items():
        seq = []
        for off, mn, ops, rel in insns:
            if not rel or rel[0] not in ('R_PPC_EMB_SDA21', 'R_PPC_ADDR16_LO'):
                continue
            key, add = rel[1], rel[2]
            plain = symex._plain(key)
            m0 = mn.rstrip('.+-')
            if m0.startswith(LOADS):
                w = 4 if m0 in ('lfs', 'lwz', 'psq_l') else 8 if m0 == 'lfd' else 2 if m0 in ('lhz', 'lha') else 1
                v = symex._const(syms, key, add, w)
                if v is None:
                    continue  # not a constant (a global variable)
                if m0 == 'lfs':
                    val = 'f%r' % struct.unpack('>f', v[:4])[0]
                elif m0 == 'lfd':
                    val = 'd%r' % struct.unpack('>d', v[:8])[0]
                else:
                    val = '%s:%s' % (m0, v.hex())
                seq.append((m0, val, off))
            elif m0 in ('addi', 'li'):
                a = symex._addr(syms, key, add)
                if a.startswith('&"') or a.startswith('&L"'):
                    seq.append(('str', a, off))
        out[name] = seq
    return out

def main():
    a = sys.argv[1:]
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    mn = float(a[a.index('--min') + 1]) if '--min' in a else 0.0
    for n, ours, orig, pct in symex.units():
        if unit and n != unit:
            continue
        try:
            O = items(orig); U = items(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f, p in pct.items():
            if p < mn or f not in O or f not in U:
                continue
            so, su = O[f], U[f]
            if p < 100.0:
                import collections
                co = collections.Counter(x[1] for x in so); cu = collections.Counter(x[1] for x in su)
                mo = co - cu; mu = cu - co
                if mo or mu:
                    print('%s\t%s\t%.2f\tSET\torig+ %s\t|\tours+ %s' % (n, f, p, ' '.join('%sx%d' % (k[:40], v) for k, v in mo.items()), ' '.join('%sx%d' % (k[:40], v) for k, v in mu.items())))
                continue
            sm = difflib.SequenceMatcher(None, [x[0] for x in so], [x[0] for x in su], autojunk=False)
            for op, a0, a1, b0, b1 in sm.get_opcodes():
                if op != 'equal':
                    continue
                for x, y in zip(so[a0:a1], su[b0:b1]):
                    if x[1] != y[1]:
                        print('%s\t%s\t%.2f\t%s %s\t|\t%s\t@%x/%x' % (n, f, p, x[0], x[1][:60], y[1][:60], x[2], y[2]))

if __name__ == '__main__':
    main()
