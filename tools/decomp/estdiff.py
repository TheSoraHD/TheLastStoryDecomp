#!/usr/bin/env python3
"""estdiff.py <unidad> <simbolo|prefijo> [--max N] [--raw]
Linea 1: est y raw (las mismas cuentas de clasdiff.py). Despues, los trozos que siguen distintos con registros, huecos de
pila y destinos de salto igualados: ahi esta la causa (los registros suelen venir detras). --raw: los trozos sin igualar.
Columnas: indice en el original, '-' original, '+' nuestra (texto sin igualar). --max: trozos a imprimir (12)."""
import sys, difflib
import clasdiff as C
V = C.V
def objs(u):
    t = V.Obj('build/SLSP01/obj/%s.o' % u); o = V.Obj('build/SLSP01/src/%s.o' % u); t.other, o.other = o, t
    return t, o
def main():
    a = sys.argv[1:]; mx = 12; raw = '--raw' in a
    if '--max' in a: i = a.index('--max'); mx = int(a[i+1]); del a[i:i+2]
    a = [x for x in a if not x.startswith('--')]
    t, o = objs(a[0])
    L = [a[1]] if a[1] in t.syms else [s for s in t.syms if s.startswith(a[1])]
    for s in L:
        x, y = V.disasm(t, s), V.disasm(o, s)
        if not x or not y: print(s, 'sin emitir'); continue
        nx, ny = C.norm(x, 1, 1), C.norm(y, 1, 1)
        print('est %d raw %d  (%d/%d instr)  %s' % (C.cnt(nx, ny), C.cnt(x, y), len(x), len(y), s[:90]))
        p, q = (x, y) if raw else (nx, ny); n = 0
        for g, i1, i2, j1, j2 in difflib.SequenceMatcher(None, p, q, autojunk=False).get_opcodes():
            if g == 'equal': continue
            n += 1
            if n > mx: print('  ...'); break
            print('@@ %d (0x%X)' % (i1, i1*4) + ('' if i1 == 0 else '   tras: ' + x[i1-1]))
            for k in x[i1:i2][:20]: print('  - ' + k)
            for k in y[j1:j2][:20]: print('  + ' + k)
if __name__ == '__main__': main()
