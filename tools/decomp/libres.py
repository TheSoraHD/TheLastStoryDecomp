#!/usr/bin/env python3
"""libres.py cd.json [--lotes causas4,causas5] [--max-est 40]
Funciones pendientes que ninguna cola de cierre de esos lotes ha trabajado: su direccion no sale en las notas
docs/<lote>-*-q*.md (sin las colas V), o solo sale en lineas del tipo "sin mirar" / "solo leida".
Se ejecuta en la raiz de la decomp. cd.json: el de tools/decomp/clasdiff.py --json. Orden: bytes / (est + raw/25 + 2)."""
import sys, json, glob, re, collections
a = sys.argv[1:]
arg = lambda n, x: a[a.index(n) + 1] if n in a else x
NEG = re.compile(r'sin mirar|solo mirad|solo leid|sin tocar|solo diagnos|solo el diff|sin reintentar|sin trabajar|sin variantes|falta de tiempo', re.I)
txt = []
for lote in arg('--lotes', 'causas4,causas5').split(','):
    for p in glob.glob('docs/%s-*-q*.md' % lote):
        if not re.search(r'-qV\d', p):
            txt += [l.upper() for l in open(p) if not NEG.search(l)]
txt = '\n'.join(txt)
F = [f for f in json.load(open(a[0])) if f['raw'] > 0 and f['est'] <= int(arg('--max-est', 40)) and f['ad'].upper() not in txt]
F.sort(key=lambda f: -f['sz'] / (f['est'] + f['raw'] / 25 + 2))
q = collections.defaultdict(lambda: [0, 0, 0, 0])
for f in F:
    i = f['est'] > 10
    q[f['q'][0]][i] += 1; q[f['q'][0]][2 + i] += f['sz']
print('| cola | est 0-10 | bytes | est 11-40 | bytes |\n|---|---|---|---|---|')
for k in sorted(q): print('| %s | %d | %d | %d | %d |' % (k, q[k][0], q[k][2], q[k][1], q[k][3]))
print('| **Total** | %d | %d | %d | %d |' % tuple(sum(v[i] for v in q.values()) for i in (0, 2, 1, 3)))
print('\n| cola | unidad | direccion | bytes | est/raw |\n|---|---|---|---|---|')
for f in F: print('| %s | %s | 0x%s | %d | %d/%d |' % (f['q'][0], f['u'].split('/src/')[-1], f['ad'], f['sz'], f['est'], f['raw']))
