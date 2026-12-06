#!/usr/bin/env python3
# sdatascan.py [unidades...]: compara el tamano de .sdata/.sbss/.data/.bss de nuestro .o con el del
# original partido (build/SLSP01/obj) por unidad; marca las unidades donde lo que el original tiene en
# .sdata/.data lo tenemos en .sbss/.bss (o al reves): candidatas a estaticos locales o globales a cero
# que el original inicializa (explicit_zero_data) o al reves. (estructura-20261206)
import os, sys, subprocess, json
from elftools.elf.elffile import ELFFile
def sizes(path):
    out = {}
    try:
        with open(path, 'rb') as f:
            e = ELFFile(f)
            for s in e.iter_sections():
                if s.name in ('.sdata', '.sbss', '.data', '.bss', '.sdata2', '.sbss2'):
                    out[s.name] = out.get(s.name, 0) + s['sh_size']
    except Exception:
        return None
    return out
units = sys.argv[1:]
if not units:
    cfg = json.load(open('build/SLSP01/config.json'))
    units = [os.path.splitext(u['name'])[0] for u in cfg.get('units', [])]
    if not units:
        for root, _, files in os.walk('build/SLSP01/src'):
            for fn in files:
                if fn.endswith('.o'):
                    units.append(os.path.relpath(os.path.join(root, fn), 'build/SLSP01/src')[:-2])
for u in sorted(units):
    a = sizes('build/SLSP01/obj/%s.o' % u); b = sizes('build/SLSP01/src/%s.o' % u)
    if a is None or b is None: continue
    d = {k: b.get(k, 0) - a.get(k, 0) for k in ('.sdata', '.sbss', '.data', '.bss')}
    if (d['.sdata'] < 0 and d['.sbss'] > 0) or (d['.sdata'] > 0 and d['.sbss'] < 0) or (d['.data'] < 0 and d['.bss'] > 0) or (d['.data'] > 0 and d['.bss'] < 0):
        print('%-40s sdata %+d sbss %+d data %+d bss %+d' % (u, d['.sdata'], d['.sbss'], d['.data'], d['.bss']))
