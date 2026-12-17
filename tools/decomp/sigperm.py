#!/usr/bin/env python3
"""sigperm.py F.json [--min-est 1] [--units N] [--out fichero]: busca el orden real de los parametros float/enteros.
GPR y FPR no delatan el orden de una firma mixta, pero el orden en que se evaluan los argumentos si (causas-20261216, colas
I, F, G y H). Para cada funcion con nombre unico `fn_XXXXXXXX` con parametros float y no float a la que llaman funciones pendientes,
prueba las intercalaciones (orden relativo de floats y de enteros fijo) reescribiendo declaracion, definicion y llamadas, compila las
unidades con mas `est` que la llaman y compara la suma de est y raw de sus funciones. Restaura siempre el arbol.
--apply fn orden: lo deja escrito (despues, pd.sh de las unidades y build entero).
Salida: una linea por mejora (est o raw bajan sin que suba ninguna funcion)."""
import sys, re, os, json, itertools, subprocess, collections, glob
import clasdiff as C
V = C.V
a = sys.argv[1:]
def opt(n, d): return type(d)(a[a.index(n)+1]) if n in a else d
NU, OUT = opt('--units', 2), opt('--out', '/dev/stdout')
F = [f for f in json.load(open(a[0])) if f['raw']]
FL = re.compile(r'\b(float|f32|double)\b(?!\s*[*&])')
ADDR = re.compile(r'\bfn_[0-9A-F]{8}\b')
def rd(p): return open(p, encoding='latin-1').read()
SRC = {p: rd(p) for d in ('src', 'include') for e in ('cpp', 'h') for p in glob.glob(d + '/**/*.' + e, recursive=True)}
IDX = collections.defaultdict(set)
for p, t in SRC.items():
    for n in set(ADDR.findall(t)): IDX[n].add(p)
def args(t, i):                  # t[i] == '(' -> (lista de argumentos, fin) respetando parentesis, plantillas en tipos y cadenas
    d = 0; s = i + 1; r = []; k = i; q = None
    while k < len(t):
        c = t[k]
        if q:
            if c == '\\': k += 1
            elif c == q: q = None
        elif c in '"\'': q = c
        elif c == '/' and t[k:k+2] == '//': k = t.index('\n', k)
        elif c in '([{': d += 1
        elif c in ')]}':
            d -= 1
            if d == 0: r.append(t[s:k]); return r, k
        elif c == ',' and d == 1: r.append(t[s:k]); s = k + 1
        k += 1
    return None, None
def decl(n):                     # parametros de la declaracion de n (la que tenga tipos)
    for p in sorted(IDX[n], key=lambda p: (not p.endswith('.h'), p)):
        for m in re.finditer(n + r'\s*\(', SRC[p]):
            r, e = args(SRC[p], m.end() - 1)
            if not r or len(r) < 2: continue
            pre = SRC[p][:m.start()].rsplit('\n', 1)[-1]
            if re.match(r'\s*(extern "C" |static |virtual |inline |const )*[\w:<>]+[\s*&]+([\w:]+::)?$', pre) and not re.match(r'\s*(return|else)\b', pre) and any(FL.search(x) for x in r): return r
def perm(n, o):                  # textos con las apariciones de n con los argumentos en el orden o
    N = {}
    for p in IDX[n]:
        t = SRC[p]; out = []; k = 0
        for m in re.finditer(n + r'\s*\(', t):
            r, e = args(t, m.end() - 1)
            if r is None or m.start() < k: continue
            if len(r) != len(o):
                if len(r) > 1 and not t[t.rfind('\n', 0, m.start()) + 1:m.start()].lstrip().startswith('//'): return None
                continue
            w = [x.strip() for x in r]; out.append(t[k:m.end()] + ', '.join(w[i] for i in o)); k = e
        N[p] = ''.join(out) + t[k:]
    return N
if '--apply' in a:               # sigperm.py F.json --apply fn_XXXXXXXX 0,3,1,2: deja escrito ese orden
    i = a.index('--apply'); N = perm(a[i+1], [int(x) for x in a[i+2].split(',')])
    for p, t in (N or {}).items():
        if t != SRC[p]: open(p, 'w', encoding='latin-1').write(t); print(p)
    sys.exit(0 if N else 1)
def scan(u):
    t, o = V.Obj('build/SLSP01/obj/%s.o' % u), V.Obj('build/SLSP01/src/%s.o' % u); t.other, o.other = o, t; R = {}
    for s in {f['s'] for f in F if f['u'] == u}:
        x, y = [[re.sub(r'(fn_[0-9A-F]{8})__\w+', r'\1', i) for i in V.disasm(q, s)] for q in (t, o)]
        if x and y: R[s] = (C.cnt(C.norm(x, 1, 1), C.norm(y, 1, 1)), C.cnt(x, y), x)
    return R
def build(u): return subprocess.run(['ninja', '-j1', 'build/SLSP01/src/%s.o' % u], capture_output=True).returncode == 0
if '--climb' in a:               # --climb fn unidad[,unidad]: mueve un parametro cada vez (firmas largas) mientras bajen est/raw
    i = a.index('--climb'); n, us = a[i+1], a[i+2].split(','); r = decl(n); k = [bool(FL.search(x)) for x in r]; seen = {}
    def ev(o):
        o = tuple(o)
        if o not in seen:
            N = perm(n, o)
            for p, t in N.items(): open(p, 'w', encoding='latin-1').write(t)
            try: seen[o] = tuple(map(sum, zip(*[v[:2] for u in us if build(u) for v in scan(u).values()])))
            finally:
                for p in N: open(p, 'w', encoding='latin-1').write(SRC[p])
        return seen[o]
    best = tuple(range(len(r))); bv = ev(best); print('base', bv, [' '.join(x.split()) for x in r], flush=True); go = True
    while go:
        go = False
        for x in range(len(r)):
            for j in range(len(r)):
                o = [y for y in best if y != x]; o.insert(j, x)
                if [y for y in o if k[y]] != sorted(y for y in o if k[y]) or [y for y in o if not k[y]] != sorted(y for y in o if not k[y]): continue
                v = ev(o)
                if v < bv: best, bv, go = tuple(o), v, True; print(v, list(best), flush=True)
    for u in us: build(u)
    sys.exit(0)
P = collections.defaultdict(lambda: collections.Counter()); B = {}
for u in sorted({f['u'] for f in F if f['est'] >= 1}):
    if not os.path.exists('build/SLSP01/src/%s.o' % u): continue
    B[u] = scan(u)
    for s, (e, r, x) in B[u].items():
        if e:
            for n in set(ADDR.findall(' '.join(i for i in x if i.startswith('bl ')))): P[n][u] += e
W = []
for n, c in P.items():
    r = decl(n)
    if not r: continue
    k = [bool(FL.search(x)) for x in r]
    if any('...' in x for x in r) or all(k) or not any(k): continue
    W.append((sum(c.values()), n, k, r, c))
W.sort(key=lambda w: -w[0]); log = open(OUT, 'a'); print(len(W), 'firmas mixtas', file=log, flush=True)
for q, (w, n, k, r, c) in enumerate(W):
    fl, it = [i for i, x in enumerate(k) if x], [i for i, x in enumerate(k) if not x]
    O = []
    for pos in itertools.combinations(range(len(k)), len(fl)):
        o = []; f1, i1 = iter(fl), iter(it)
        for j in range(len(k)): o.append(next(f1) if j in pos else next(i1))
        if o != list(range(len(k))): O.append(o)
    O = sorted(O, key=lambda o: sum(x != y for x, y in zip([k[i] for i in o], sorted(k))))[:9]  # primero, floats al final
    us = [u for u, _ in c.most_common(NU)]; best = None
    for o in O:
        N = perm(n, o)
        if not N: continue
        for p, t in N.items(): open(p, 'w', encoding='latin-1').write(t)
        try:
            for u in us:
                if not build(u): continue
                R = scan(u); d = [(s, B[u][s][:2], R[s][:2]) for s in R if R[s][:2] != B[u][s][:2]]
                if d and any(y < x for _, x, y in d):
                    print('%s %s(%s) orden %s  %s: %s' % ('MEJORA' if all(y <= x for _, x, y in d) else 'mixta', n, ','.join(' '.join(x.split()) for x in r), o, u, '; '.join('%s %s->%s' % (s[:30], x, y) for s, x, y in d)), file=log, flush=True)
        finally:
            for p in N: open(p, 'w', encoding='latin-1').write(SRC[p])
    for u in us: build(u)
    if q % 10 == 9: print('..', q + 1, file=log, flush=True)
print('FIN', file=log, flush=True)
