#!/usr/bin/env python3
"""fnaddr.py [--unit U] [--min P]: functions whose address is taken (callbacks, boost::function, tables built in
code) that only one side references, per function below 100 % (auditoria-20261212d). MIT licence.

A callback set to the wrong function is one `lis/addi` relocation among many argument mismatches in objdiff.
This compares, per NONMATCHING function, the multisets of relocation targets of the instructions that are not
calls (bl/b) and whose target is code: a symbol of .text in the object, or an undefined symbol that is not data
(`lbl_`, `@N`, `$`, `@stringBase`, `__vt__`, `__RTTI__`, `sInstance`-like data names are skipped).
Prints:  unit func pct  orig-only {targets} | ours-only {targets}
"""
import os, sys, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

DATA = re.compile(r'^(lbl_|@|\$|\.|__vt__|__RTTI__|__TRK|_SDA|_ctors|_dtors|gTRK|instance_|sInstance)')

def refs(path):
    syms = symex._syms(path)
    out = {}
    for name, (base, insns) in symex.disasm(path).items():
        c = collections.Counter()
        for off, mn, ops, rel in insns:
            if not rel or mn.rstrip('+-.') in ('bl', 'b'):
                continue
            t = symex._plain(rel[1]) if hasattr(symex, '_plain') else rel[1]
            t = re.sub(r'\+0x[0-9a-f]+$', '', t)
            if DATA.match(t) or '@' in t and not t.startswith(('fn_', 'vf')) and '__' not in t:
                continue
            s = syms.get(t)
            if s is not None and s[0] != '.text':
                continue
            if s is None and not (t.startswith(('fn_', 'vf', '__ct', '__dt')) or re.search(r'__F|__[0-9]+[A-Za-z_]+F', t)):
                continue
            c[t] += 1
        # lis/addi pairs count twice: keep presence, not multiplicity
        out[name] = collections.Counter({k: 1 for k in c})
    return out

def main():
    a = sys.argv[1:]
    unit = a[a.index('--unit') + 1] if '--unit' in a else None
    mn = float(a[a.index('--min') + 1]) if '--min' in a else 0.0
    for n, ours, orig, pct in symex.units():
        if unit and n != unit:
            continue
        want = [f for f, p in pct.items() if mn <= p < 100.0]
        if not want:
            continue
        try:
            O = refs(orig); U = refs(ours)
        except Exception as ex:
            sys.stderr.write('%s: %s\n' % (n, ex)); continue
        for f in want:
            if f not in O or f not in U:
                continue
            o, u = O[f], U[f]
            if o == u:
                continue
            print('%s\t%s\t%.2f\torig-only %s\t|\tours-only %s' % (n, f, pct[f], sorted((o - u).keys()), sorted((u - o).keys())))

if __name__ == '__main__':
    main()
