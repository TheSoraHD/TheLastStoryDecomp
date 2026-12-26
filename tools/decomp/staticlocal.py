#!/usr/bin/env python3
"""staticlocal.py <unidad> <0xdireccion> <global...>: mueve cada global (definicion de una o varias lineas en el .cpp) a `static` local de la
funcion que lo usa, solo y en todas las combinaciones, y da est/raw SIN contar los nombres de simbolo.
Restaura el fuente al acabar. 0/0 = la funcion cierra: falta renombrar el simbolo a @LOCAL@<funcion>@<nombre> en symbols.txt.
Asi salieron GraphicsDevice 0x80074EC8, RenderSystem 0x800BFCB4 y atn/Model 0x8008E818. (causas10) MIT licence."""
import sys, re, json, subprocess, itertools, collections
unit, ad, gl = sys.argv[1], int(sys.argv[2], 16), sys.argv[3:]
p = 'src/%s.cpp' % unit; b = open(p, encoding='latin1').read(); L = b.split('\n')
S = next(f['name'] for u in json.load(open('build/SLSP01/report.json'))['units'] for f in u.get('functions', []) if int(f['metadata']['virtual_address']) == ad)
def deff(g):
    for i, l in enumerate(L):
        if re.match(r'(extern "C" )?(static |const )*[\w:]+[\s*&](.*[\s*])?%s\b\s*(\[|=|;|\()' % re.escape(g), l) and not (l.startswith('extern') and '=' not in l):
            j = i
            while ';' not in L[j]: j += 1
            return i, j
    sys.exit('sin definicion: ' + g)
def body(g, d):
    u = next(i for i, l in enumerate(L) if i > d[1] and re.search(r'\b%s\b' % re.escape(g), l.split('//')[0]))
    while not (re.match(r'[^\s/#}]', L[u]) or re.match(r'\s+:', L[u])) or not L[u].rstrip().endswith('{'): u -= 1
    return u
def res(o):  # parejas -/+ que solo se diferencian en el nombre del simbolo
    N = lambda t: re.sub(r'@LOCAL@.*@(\w+?)(@\d+)?(?=\+|$)', r'\1', t); n = 0; a = collections.Counter()
    for l in o.split('\n')[1:]:
        m = re.match(r'\s+([-+]) (.*)', l)
        if not m: a.clear(); continue
        if m.group(1) == '-': a[N(m.group(2))] += 1
        elif '@LOCAL@' in m.group(2) and a[N(m.group(2))]: n += 1; a[N(m.group(2))] -= 1
    return n
def run():
    e = subprocess.run('ninja build/SLSP01/src/%s.o' % unit, shell=True, capture_output=True, text=True).stdout
    if 'rror:' in e: return 'ERROR ' + ' '.join(e[e.index('rror:'):].split())[:140]
    o = subprocess.run(['python3', 'tools/decomp/estdiff.py', unit, S], capture_output=True, text=True).stdout
    m = re.match(r'est (\d+) raw (\d+)', o); n = res(o)
    return 'est %d raw %d (descontados %d nombres)' % (int(m.group(1)) - n, int(m.group(2)) - n, n) if m else o[:100]
D = {g: deff(g) for g in gl}; B = {g: body(g, D[g]) for g in gl}
try:
    for n in range(len(gl) + 1):
        for c in itertools.combinations(gl, n):
            T = list(L); ins = collections.defaultdict(list)
            for g in c:
                i, j = D[g]; t = '\n'.join(L[i:j + 1]).replace('extern "C" ', '')
                ins[B[g]].append(t if t.startswith('static') else 'static ' + t)
                for k in range(i, j + 1): T[k] = ''
            for k, v in ins.items(): T[k] += '\n' + '\n'.join(v)
            open(p, 'w', encoding='latin1').write('\n'.join(T)); print(' '.join(c) or '(nada)', '->', run(), flush=True)
finally:
    open(p, 'w', encoding='latin1').write(b); subprocess.run('ninja build/SLSP01/src/%s.o' % unit, shell=True, capture_output=True)
