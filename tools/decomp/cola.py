#!/usr/bin/env python3
"""cola.py F.json [--mw /tmp/mwb0.json,/tmp/mwb1.json] [--out dir] [--md]   (desde la raiz de la decomp)
Reparte lo pendiente de clasdiff.py (--json F.json) en las colas de agentes y dice que esta sin intentar.
  nueva = la funcion no sale en docs/causas*-2026*.md (ni su direccion, ni su nombre junto al de la unidad)
  mw    = cambio unico que reproduce el original segun mwregs/batch.py (solo est 0)
L y K, las mas grandes, se parten en L1/L2 y K1/K2 por unidades enteras. Escribe <out>/q<cola>.tsv. --md: resumen en Markdown.
Orden: primero lo nuevo con est <= 10, luego est 0-10 ya visto, luego est 11-40 nuevo de 1 KB o mas, luego el resto."""
import sys, re, os, json, glob, collections
a = sys.argv[1:]
def opt(n, d=None): return a[a.index(n)+1] if n in a else d
F = [f for f in json.load(open(a[0])) if f['raw'] > 0]
TOT = json.load(open('build/SLSP01/report.json'))['measures']; TOT = int(TOT['total_code'])
N = ''.join(open(f, errors='ignore').read() for f in glob.glob('docs/causas*-2026*.md')).lower()
MW = {}
for p in (opt('--mw') or '').split(','):
    if not p: continue
    for x in json.load(open(p)):
        o = []
        for c, r in x.get('r', {}).get('cls', {}).items():
            if r.get('resuelve') == 'orden': o.append(('GPR ' if c == '4' else 'FPR ') + r['mover'])
            elif r.get('resuelve') == 'interferencia': o.append(('GPR ' if c == '4' else 'FPR ') + (r.get('todas') or ['interferencia'])[0])
            elif r.get('resuelve') == 'no': o = []; break
        if o: MW[x['f']['u'], x['f']['s']] = '; '.join(o)
def vista(f):
    if f['ad'].lower() in N: return True
    n = f['s'].split('__')[0].lower()
    if re.match(r'fn_[0-9a-f]{8}$', n): return False
    b = re.escape(f['u'].split('/')[-1].lower())
    if not n: return bool(re.search(b + r'[^\n]{0,160}\b(' + {'__ct': 'ctor|constructor', '__dt': 'dtor|destructor'}.get(f['s'][:4], re.escape(f['s'].split('__')[1].lower())) + ')', N))
    return bool(re.search(b + r'[^\n]{0,160}\b' + re.escape(n) + r'\b', N))
part = {}
for q in 'LK':
    t = collections.Counter()
    for f in F:
        if f['q'] == q: t[f['u']] += f['sz']
    s = [0, 0]
    for u, z in t.most_common():
        i = s[1] < s[0]; s[i] += z; part[u] = q + '12'[i]
C = collections.defaultdict(list)
for f in F:
    f['nueva'] = not vista(f); f['mw'] = MW.get((f['u'], f['s']), '')
    f['g'] = 0 if f['nueva'] and f['est'] <= 10 else 1 if f['est'] <= 10 else 2 if f['nueva'] and f['est'] <= 40 and f['sz'] >= 1024 else 3
    C[part.get(f['u'], f['q'])].append(f)
out = opt('--out')
if out: os.makedirs(out, exist_ok=True)
P = lambda l: '%d / %.2f' % (len(l), sum(x['sz'] for x in l) / TOT * 100)
if '--md' in a: print('| cola | todas (n / % codigo) | nuevas est <= 10 | vistas est <= 10 | nuevas est 11-40, >= 1 KB | un cambio (mwregs) |\n|---|---|---|---|---|---|')
for q in sorted(C):
    L = sorted(C[q], key=lambda f: (f['g'], -f['sz'] / (f['est'] + f['raw'] / 25 + 2)))
    if out:
        with open('%s/q%s.tsv' % (out, q), 'w') as h:
            print('grupo\tbytes\tpct\test\traw\tcausa\tV\tfam\tfalta\tunidad\tsimbolo\tmw', file=h)
            for f in L: print(f['g'], f['sz'], '%.2f' % f['p'], f['est'], f['raw'], f['k'], 'V' if f['V'] else '', f['fam'], f['falta'], f['u'], f['s'], f['mw'], sep='\t', file=h)
    if '--md' in a: print('|', q, '|', P(L), '|', ' | '.join(P([f for f in L if f['g'] == g]) for g in (0, 1, 2)), '|', P([f for f in L if f['mw']]), '|')
