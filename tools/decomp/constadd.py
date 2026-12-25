#!/usr/bin/env python3
"""constadd.py cd.json [--units regex] [--skip regex] [--min-est 0] [--out F]: para cada funcion pendiente prueba `const` en la FIRMA
(definicion y declaracion en el .cpp y en la cabecera): el metodo, cada parametro `T*`/`T&` y todo a la vez. MWCC adelanta las cargas de un
puntero a const por encima de los stores y del prologo (causas7, cola R). --int: parametros estrechos por valor (short, char, bool) a `int` (causas8, cola T). Solo mide (est/raw de clasdiff.py) y restaura siempre el arbol:
usarlo en una copia. --quita: al reves, `const T&` por valor (v), `const T&`/`const T*` sin const (q) y metodo sin const (causas7, cola V: el original adelanta stores). Un acierto se aplica a mano, con el simbolo mangled nuevo en symbols.txt. MIT licence."""
import sys, os, re, json, subprocess, glob
sys.path.insert(0, 'tools/decomp')
import clasdiff as C
V = C.V
a = sys.argv[1:]
def opt(n, d): return type(d)(a[a.index(n)+1]) if n in a else d
UN, SK, ME, OUT = opt('--units', '.'), opt('--skip', '^$'), opt('--min-est', 0), opt('--out', '/dev/stdout')
rd = lambda p: open(p, encoding='latin-1').read()
QUITA = '--quita' in a; INT = '--int' in a
NAR = re.compile(r'(\s*)(?:const\s+)?(?:(?:unsigned|signed)\s+)?(?:short|char|bool|u8|u16|s8|s16|GXBool|wchar_t)\s+(\w+)\s*$|(\s*)(?:const\s+)?(?:(?:unsigned|signed)\s+)?(?:short|char|bool|u8|u16|s8|s16)\s*$')
def nint(p):
    m = NAR.match(p)
    return p if not m else (m.group(1) + 'int ' + m.group(2) if m.group(2) else m.group(3) + 'int')
def wr(p, t): open(p, 'w', encoding='latin-1').write(t)
def objsyms(p):
    return [l.split()[-1] for l in subprocess.run(['build/binutils/powerpc-eabi-objdump', '-t', p], capture_output=True, text=True).stdout.split('\n') if ' F .text' in l or ' .text' in l]
def split(p):
    d = 0; r = ['']
    for c in p:
        if c in '<([': d += 1
        if c in '>)]': d -= 1
        if c == ',' and d == 0: r.append('')
        else: r[-1] += c
    return r
def close(t, i):  # indice del ) que cierra el ( de t[i]
    d = 0
    for j in range(i, len(t)):
        d += (t[j] == '(') - (t[j] == ')')
        if d == 0: return j
def sites(t, nm):  # (abre, cierra, es_def, constante) de cada declaracion o definicion de nm
    r = []
    for m in re.finditer(r'(?<![\w.>])((?:\w+(?:<[^<>;{}]*>)?::)*)' + re.escape(nm) + r'\(', t):
        ls = t.rfind('\n', 0, m.start()) + 1; pre = t[ls:m.start()]
        if '//' in pre or re.search(r'[=(!|,?+]|&&|return|^\s*$', pre): continue
        e = close(t, m.end()-1)
        if e is None: continue
        q = re.match(r'\s*(const)?\s*(;|\{|:)', t[e+1:e+60])
        if q: r.append((m.end()-1, e, q.group(2) != ';', bool(q.group(1)), m.group(1)))
    return r
def cst(p):
    m = re.match(r'(\s*)(.*)$', p, re.S)
    return m.group(1) + 'const ' + m.group(2)
def qui(p, k):
    m = re.match(r'(\s*)const\s+([^&*]+?)\s*([&*])(.*)$', p, re.S)
    return p if not m else m.group(1) + m.group(2) + (' ' if k == 'v' else m.group(3)) + ('' if k == 'v' and m.group(4)[:1] == ' ' else ' ' if k == 'q' and m.group(4)[:1] != ' ' else '') + m.group(4)
def isptr(p): return re.search(r'[*&]', p) and not re.match(r'\s*const\b', p) and '(' not in p
def score(u, s, s2):
    t = V.Obj('build/SLSP01/obj/%s.o' % u); o = V.Obj('build/SLSP01/src/%s.o' % u); t.other, o.other = o, t
    x, y = V.disasm(t, s), V.disasm(o, s2)
    if not x or not y: return None
    return C.cnt(C.norm(x, 1, 1), C.norm(y, 1, 1)), C.cnt(x, y)
LOG = ['']
def build(u):
    r = subprocess.run(['ninja', '-j1', 'build/SLSP01/src/%s.o' % u], capture_output=True, text=True, errors='replace')
    LOG[0] = r.stdout
    return r.returncode == 0
def arregla(T):  # una correccion del arbol segun el primer error: local a const, o metodo llamado a const. False si no se puede
    L = [l[1:].strip() if l.startswith('#') else l for l in LOG[0].split('\n')]; g = ' '.join(L)
    m = re.search(r'File: (\S+)', g); c = re.search(r'\((\d{5})\)', g); n = next((re.match(r'(\d+): ', l) for l in L if re.match(r'\d+: ', l)), None)
    if not (m and c and n): return False
    p = m.group(1).replace('\\', '/'); n = int(n.group(1)) - 1
    if not os.path.exists(p): return False
    T.setdefault(p, rd(p)); t = rd(p).split('\n')
    if c.group(1) == '10209':
        l = re.sub(r'^(\s*)((?:for \()?)(?!const\b)((?:struct )?[\w:]+(?:<[^=]*>)? ?[*&] ?\w+ ?=)', r'\1\2const \3', t[n])
        if l == t[n]: return False
        t[n] = l; wr(p, '\n'.join(t)); return True
    if c.group(1) == '10248':
        q = re.search(r"function call '\[const ([\w: ]+?)(?:<.*?>)?\] ?\. ?(\w+)\(", g)
        if not q: return False
        cl, nm = q.group(1).split('::')[-1].strip(), q.group(2)
        for h in heads + [p]:
            x = rd(h)
            if nm+'(' not in x or not re.search(r'\b(struct|class) (\w+::)*%s\b' % cl, x): continue
            b = re.search(r'\b(struct|class) (\w+::)*%s\b[^;{]*\{' % cl, x)
            if not b: continue
            z = [k for k in sites(x, nm) if k[0] > b.end() and not k[3]]
            if not z: continue
            T.setdefault(h, x); e = z[0][1]; wr(h, x[:e+1] + ' const' + x[e+1:]); return True
    return False
F = [f for f in json.load(open(a[0])) if f['raw'] and f['est'] >= ME and re.search(UN, f['u']) and not re.search(SK, f['u'])]
F.sort(key=lambda f: f['u']); w = open(OUT, 'a')
heads = [p for p in glob.glob('include/**/*.h', recursive=True)] + glob.glob('src/**/*.h', recursive=True)
for f in F:
    u, s = f['u'], f['s']; nm = s.split('__')[0]; cpp = 'src/%s.cpp' % u
    if not nm or '<' in nm or not os.path.exists(cpp): continue
    T = {cpp: rd(cpp)}; S = [x for x in sites(T[cpp], nm)]
    d = [x for x in S if x[2]]
    if len(d) != 1: continue
    ps = split(T[cpp][d[0][0]+1:d[0][1]]); n = len(ps); cl = re.sub(r'<.*', '', d[0][4].rstrip(':').split('::')[-1])
    ks = [i for i, p in enumerate(ps) if isptr(p)]; va = [(i,) for i in ks]
    if cl and not d[0][3]: va.insert(0, ('m',))
    if len(va) > 1: va.append(tuple(x[0] for x in va))
    if INT:
        ks = [i for i, p in enumerate(ps) if NAR.match(p)]; va = [(i, 'n') for i in ks]
    if QUITA:
        va = [('m',)] if cl and d[0][3] else []
        for i, p in enumerate(ps):
            if re.match(r'\s*const\s+[^&*]+&', p): va += [(i, 'v'), (i, 'q')]
            elif re.match(r'\s*const\s+[^&*]+\*', p): va.append((i, 'q'))
    if not va: continue
    if cl:
        for h in heads:
            t = rd(h)
            if nm+'(' in t and re.search(r'\b(struct|class) (\w+::)*%s\b' % re.escape(cl), t): T[h] = t
    base = score(u, s, s) if os.path.exists('build/SLSP01/src/%s.o' % u) else None
    names = set(objsyms('build/SLSP01/src/%s.o' % u)); res = []
    try:
        for v in va:
            for p, t in list(T.items()): wr(p, t)
            for p, t in list(T.items()):
                for o, e, df, k, q in reversed([x for x in sites(t, nm) if len(split(t[x[0]+1:x[1]])) == n]):
                    pp = split(t[o+1:e]); tail = t[e+1:]
                    if INT: pp = [nint(x) if i == v[0] else x for i, x in enumerate(pp)]
                    elif QUITA:
                        pp = [qui(x, v[1]) if i == v[0] else x for i, x in enumerate(pp)]
                        if v == ('m',): tail = re.sub(r'^\s*const\b', '', tail)
                    else:
                        pp = [cst(x) if i in v and isptr(x) else x for i, x in enumerate(pp)]
                        if 'm' in v and not k: tail = ' const' + tail
                    t = t[:o+1] + ','.join(pp) + ')' + tail
                wr(p, t)
            k = 0; bien = build(u)
            while not bien and k < 12 and arregla(T): k += 1; bien = build(u)
            if not bien: res.append((v, None)); [wr(p, t) for p, t in T.items()]; continue
            nw = [x for x in objsyms('build/SLSP01/src/%s.o' % u) if x.split('__')[0] == nm and x not in names] or [s]
            sc = [score(u, s, x) for x in nw]; sc = [x for x in sc if x]
            res.append((v, min(sc) if sc else None))
    finally:
        for p, t in T.items(): wr(p, t)
        build(u)
    ok = [(v, x) for v, x in res if x and base and (x[0] < base[0] or (x[0] == base[0] and x[1] < base[1]))]
    print('%s %s 0x%s %d B base %s %s' % ('MEJORA' if ok else 'nada', u, f['ad'], f['sz'], base, ok or [x[1] for x in res]), file=w, flush=True)
