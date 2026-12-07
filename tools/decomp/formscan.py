#!/usr/bin/env python3
# formscan.py <lista.tsv>: escaneos de fuente sobre una lista de funciones (unidad<TAB>simbolo<TAB>%):
# busca el cuerpo de cada funcion en src/<unidad>.cpp (clase::metodo, por el nombre mangled) y marca
#   ENVOLT : plantillas o structs de envoltorio propios (*_unk<...> con Wrap/Assign/Override/Copy/Set/Pair,
#            XAssign_unk, Val_unk) usados en el cuerpo
#   VISTA  : vistas locales: `*(T*)((char*)p + N)`, `((char*)x + N)`, structs locales con relleno usados en
#            el cuerpo, `reinterpret_cast`
#   SELF   : el cuerpo es un extern "C" con self (primer parametro puntero a clase)
#   NOENC  : no se encuentra el cuerpo (plantilla, copia debil, nombre distinto)
# (estructura-20261206)
import re, sys, os
lista = sys.argv[1]
want = {}
for l in open(lista):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 3: want.setdefault(p[0], []).append((p[1], float(p[2])))

def demangle_simple(m):
    # nombre__<len>Clase... o nombre__Q2<len>A<len>B...
    if '__' not in m[1:]: return None, m
    i = m.index('__', 1)
    name, rest = m[:i], m[i + 2:]
    cls = []
    if rest.startswith('Q'):
        n = int(rest[1]); rest = rest[2:]
        for _ in range(n):
            k = re.match(r'(\d+)', rest)
            if not k: break
            L = int(k.group(1)); cls.append(rest[len(k.group(1)):len(k.group(1)) + L]); rest = rest[len(k.group(1)) + L:]
    else:
        k = re.match(r'(\d+)', rest)
        if k:
            L = int(k.group(1)); cls.append(rest[len(k.group(1)):len(k.group(1)) + L])
    c = cls[-1] if cls else None
    if c and '<' in c: c = c[:c.index('<')]
    if name == '__ct': name = c
    elif name == '__dt': name = '~' + (c or '')
    return c, name

WRAP = re.compile(r'\b\w*(Wrap|Assign|Override|Copy_unk|Val_unk|Pair_unk|Flag\w*_unk)\w*\s*<|\bXAssign_unk\b|\b\w*Assign_unk\b|\bWrap\w*_unk\b')
VIEW = re.compile(r'\(\s*(unsigned\s+)?char\s*\*\s*\)\s*\w[\w\.\->]*\s*\+\s*(0x)?[0-9A-Fa-f]+|reinterpret_cast')
for u, fs in sorted(want.items()):
    src = None
    for ext in ('.cpp', '.c', '.cp'):
        if os.path.exists('src/%s%s' % (u, ext)): src = 'src/%s%s' % (u, ext); break
    if not src: continue
    txt = open(src, encoding='latin-1').read()
    padded = set(m.group(1) for m in re.finditer(r'struct\s+(\w+_unk)\s*\{[^}]*?unsigned char\s+\w+\[0x', txt))
    for sym, p in fs:
        c, n = demangle_simple(sym)
        pats = []
        if c: pats.append(r'\b%s::%s\s*\(' % (re.escape(c), re.escape(n)))
        pats.append(r'^[^\n;]*\b%s\s*\([^;]*?\)\s*(const\s*)?\{' % re.escape(n))
        m = None
        for pt in pats:
            m = re.search(pt, txt, re.M)
            if m: break
        if not m: print('%s\t%s\t%.2f\tNOENC' % (u, sym, p)); continue
        b = txt.find('{', m.end() - 1)
        d = 0; e = b
        while e < len(txt):
            if txt[e] == '{': d += 1
            elif txt[e] == '}':
                d -= 1
                if d == 0: break
            e += 1
        body = txt[b:e]
        head = txt[txt.rfind('\n', 0, m.start()) + 1:b]
        tags = []
        w = set(x.group(0) for x in WRAP.finditer(body))
        if w: tags.append('ENVOLT ' + ','.join(sorted(w))[:80])
        v = len(VIEW.findall(body))
        if v: tags.append('VISTA cast x%d' % v)
        pv = [x for x in padded if re.search(r'\b%s\b' % x, body)]
        if pv: tags.append('VISTA struct ' + ','.join(pv)[:80])
        if 'extern "C"' in txt[max(0, m.start() - 200):m.start()] and 'self' in head: tags.append('SELF')
        if tags: print('%s\t%s\t%.2f\t%s' % (u, sym, p, ' ; '.join(tags)))
