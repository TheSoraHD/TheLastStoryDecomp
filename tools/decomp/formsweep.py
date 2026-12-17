#!/usr/bin/env python3
"""formsweep.py F.json salida [--part i/n] [--max-raw 60] [--min 0] [--deadline HH:MM]
Barrido de las formas que cerraron funciones en causas-20261216, en todas las pendientes de una unidad a la vez: en cada vuelta
cada funcion prueba UNA mutacion de su cuerpo, se compila una vez y se puntua cada funcion por separado (raw de clasdiff.py, inmune a
@N); la que baja (sin subir est) se queda. Formas: `X.mData[i]` <-> `X[i]`; `[i]` -> `[(unsigned int)i]`/`[(int)i]`; global leido por
un accesor; `a = b` de Vector3 por VecAssign_unk; `* 0.5f` <-> `/ 2.0f`; `f = 1`/`true` -> `f++`; `const T x = ..` y alias `const T&`
de un local; local de un solo uso metido en la expresion; con --alias (o --solo-alias), `T* const& p = &obj->miembro;`; con --sonda, GetModel_unk(), size(), int<->bool, declarar arriba y un accesor (ValS_unk, que es solo una sonda) en cada lectura de miembro; `for (int i` <-> `unsigned int`. Deja el fuente como estaba y
escribe en <salida>/<unidad>.diff lo que mejora, y en <salida>/log.txt una linea por funcion que baja (CERRADA si raw 0)."""
import sys, re, os, json, subprocess, time, difflib, collections
import clasdiff as C
V = C.V; a = sys.argv[1:]
def opt(n, d): return type(d)(a[a.index(n)+1]) if n in a else d
OUT = a[1]; os.makedirs(OUT, exist_ok=True); pi, pn = map(int, opt('--part', '0/1').split('/')); MR = opt('--max-raw', 60)
DL = opt('--deadline', '23:59')
F = [f for f in json.load(open(a[0])) if 0 < f['raw'] <= MR and f['sz'] >= opt('--min', 0) and f['p'] < 100]
U = collections.defaultdict(list)
for f in F: U[f['u']].append(f)
us = sorted(U, key=lambda u: -sum(f['sz']/(f['raw']+3) for f in U[u]))[pi::pn]
def log(*x): print(*x, file=open(OUT + '/log.txt', 'a'), flush=True)
def body(t, s):                  # (ini, fin) del cuerpo de la definicion del simbolo
    n = s.split('__')[0]; m = re.match(r'__(ct|dt)__(?:Q\d)?.*?', s); cl = re.search(r'__(?:Q\d(?:\d+[A-Za-z_]\w*?)*?)?(\d+)(\w+)', s[2:] if m else s)
    if m:
        q = re.match(r'__(?:ct|dt)__(?:Q(\d))?(.*)', s); k = int(q.group(1) or 1); r = q.group(2)
        for _ in range(k):
            z = re.match(r'(\d+)', r)
            if not z: return None
            L = int(z.group(1)); c = r[z.end():z.end()+L]; r = r[z.end()+L:]
        n = ('~' if m.group(1) == 'dt' else '') + c; pat = re.escape(c) + r'::' + re.escape(n) + r'\s*\('
    else: pat = r'(?<![\w.>])(?:(\w+)::)?' + re.escape(n) + r'\s*\('
    cls = re.search(r'__(?:Q\d)?((?:\d+[A-Za-z_]\w*)+)F', s) if not m else None
    for x in re.finditer(pat, t):
        ls = t.rfind('\n', 0, x.start()) + 1
        if not m and x.group(1) and x.group(1) not in s: continue
        if t[ls:x.start()].lstrip().startswith(('//', 'return')) or (t[ls:ls+1] in ' \t'): continue
        i = t.find('{', x.end()); j = t.find(';', x.end())
        if i < 0 or (0 <= j < i): continue
        d = 0; k = i
        while k < len(t):
            if t[k] == '{': d += 1
            elif t[k] == '}':
                d -= 1
                if d == 0: return i, k + 1
            k += 1
    return None
GL = re.compile(r'(?<![\w&])(lbl_80[0-9A-F]{6})->')
def muts(b, t):                  # lista de (descripcion, cuerpo nuevo, ayudante)
    R = []
    def sub(d, m, r, h=''): R.append((d, b[:m.start()] + r + b[m.end():], h))
    for m in re.finditer(r'\.mData\[', b): sub('mData[]->[]', m, '[')
    for m in re.finditer(r'(?<=\w)\[([a-z]\w{0,9})\]', b):
        sub('[(unsigned int)]', m, '[(unsigned int)%s]' % m.group(1)); sub('[(int)]', m, '[(int)%s]' % m.group(1)); sub('[(unsigned long)]', m, '[(unsigned long)%s]' % m.group(1))
    for m in re.finditer(r'(?<=[a-z0-9])\[([a-z]\w{0,9})\](?=\.)', b): sub('[]->mData[]', m, '.mData[%s]' % m.group(1))
    for g in dict.fromkeys(GL.findall(b)):
        ty = re.search(r'extern[^;\n]*?([\w:]+)\s*\*\s*' + g + r'\s*;', ALLH)
        if not ty: continue
        h = 'static inline %s* %s_get_unk() { return %s; }\n' % (ty.group(1), g, g); M = list(re.finditer(r'(?<![\w&])' + g + r'->', b))
        R.append(('global %s por accesor (todas)' % g, re.sub(r'(?<![\w&])' + g + r'->', g + '_get_unk()->', b), h))
        if len(M) > 1:
            for m in M[:6]: sub('global %s por accesor (una)' % g, m, g + '_get_unk()->', h)
    for m in re.finditer(r'(?m)^(\s*)([\w>.\-]+(?:mPos|mRot|m\w{2,4}|pos|dir|rot)) = ([\w>.\-]+(?:mPos|mRot|pos|dir|rot));$', b):
        sub('VecAssign', m, '%sVecAssignS_unk(%s, %s);' % m.groups(), 'static inline void VecAssignS_unk(atn::Vector3& d, const atn::Vector3& s) { d = s; }\n')
    for m in re.finditer(r' \* 0\.5f', b): sub('/ 2.0f', m, ' / 2.0f')
    for m in re.finditer(r' / 2\.0f', b): sub('* 0.5f', m, ' * 0.5f')
    for m in re.finditer(r'(?m)^(\s*)(\w+) = (?:1|true);$', b): sub('f++', m, '%s%s++;' % (m.group(1), m.group(2)))
    for m in re.finditer(r'for \(int (\w+) = ', b): sub('for unsigned', m, 'for (unsigned int %s = ' % m.group(1))
    for m in re.finditer(r'for \(unsigned int (\w+) = ', b): sub('for int', m, 'for (int %s = ' % m.group(1))
    for m in re.finditer(r'(?m)^(\s*)((?:unsigned )?(?:int|float|bool|\w+(?:::\w+)*\*)) (\w+) = ([^;\n]+);\n', b):
        i, T, v, e = m.groups(); rest = b[m.end():]; n = len(re.findall(r'\b%s\b' % v, rest))
        sub('alias const&', m, '%s%s const& %s = %s;\n' % (i, T, v, e))
        if n == 1 and not re.search(r'\b%s\b\s*(=[^=]|\+\+|--|[+\-*/|&]=)' % v, rest):
            R.append(('en linea', b[:m.start()] + re.sub(r'\b%s\b' % v, lambda _: e if re.fullmatch(r'[\w.>\-\[\]]+(\([^()]*\))?', e) else '(' + e + ')', rest, count=1).join(['', '']) , '')) if False else R.append(('en linea', b[:m.start()] + re.sub(r'\b%s\b' % v, lambda _: e if re.fullmatch(r'[\w.>\-\[\]]+(\([^()]*\))?', e) else '(' + e + ')', rest, count=1), ''))
    for m in re.finditer(r'(?m)^(\s*)(\w[^;\n{}]*);\n\1(\w[^;\n{}]*);$', b):  # intercambio de dos sentencias de asignacion seguidas
        x, y = m.group(2), m.group(3)
        if re.match(r'(return|break|else|if|for|while|case|goto)\b', x) or re.match(r'(return|break|else|if|for|while|case|goto)\b', y): continue
        if ' = ' not in x or ' = ' not in y or '(' in x or '(' in y: continue
        v = re.sub(r'^.*?(\w+)$', r'\1', x.split(' = ')[0]); w = re.sub(r'^.*?(\w+)$', r'\1', y.split(' = ')[0])
        if re.search(r'\b%s\b' % re.escape(v), y) or re.search(r'\b%s\b' % re.escape(w), x): continue
        sub('intercambio', m, '%s%s;\n%s%s;' % (m.group(1), y, m.group(1), x))
    R = [] if SOLO or OBJ else R
    if OBJ: R += objetos(b)
    if ALIAS: R += aliases(b)
    if SONDA: R += sondas(b)
    return R
OBJ = '--objetos' in a
def objetos(b):                  # un valor guardado en un objeto de un campo va detras de los @N (sin constructor) o delante (con el)
    R = []
    for m in re.finditer(r'(?m)^(\s*)((?:const )?(?:unsigned )?(?:int|float|bool|\w+(?:::\w+)*\*)) (\w+) = ([^;\n]+);\n', b):
        i, T, v, e = m.groups(); rest = b[m.end():]; T = T.replace('const ', '') if not T.endswith('*') else T
        if re.search(r'(?<![.>\w])%s\s*(=[^=]|\+\+|--|[+\-*/|&]=)|(\+\+|--|&)%s\b' % (v, v), rest): continue
        ind = i.split('\n')[-1]
        R.append(('objeto ' + v, b[:m.start()] + '%sObjS_unk<%s> o_%s;\n%so_%s.m = %s;\n%s%s const& %s = o_%s.m;\n' % (i, T, v, ind, v, e, ind, T, v, v) + rest, 'template<class T> struct ObjS_unk { T m; };\n'))
        R.append(('objeto con ctor ' + v, b[:m.start()] + '%sObjC_unk<%s> o_%s(%s);\n%s%s const& %s = o_%s.m;\n' % (i, T, v, e, ind, T, v, v) + rest, 'template<class T> struct ObjC_unk { T m; ObjC_unk(T x) : m(x) {} };\n'))
    return R
SONDA = '--sonda' in a; SMAX = opt('--max-sonda', 70)
VAL = 'template<class T> static inline const T& ValS_unk(const T& x) { return x; }\n'
def sondas(b):                   # solo dicen DONDE hace falta un accesor (ValS_unk no se commitea: se sustituye por el accesor con nombre)
    R = []
    def sub(d, m, r, h=''): R.append((d, b[:m.start()] + r + b[m.end():], h))
    for m in re.finditer(r'&(\w+)->mMotion\b(?!\.)', b): sub('GetModel_unk()', m, m.group(1) + '->GetModel_unk()')
    for m in re.finditer(r'(?<=[\w\])])\.mSize\b(?!\s*(?:=[^=]|\+\+|--|[+\-]=))', b): sub('size()', m, '.size()'); sub('(int)size()', m, '.size()') if False else None
    for m in re.finditer(r'\(float\)__fabs\(', b): sub('Abs_unk', m, 'atn::Abs_unk(')
    for m in re.finditer(r'(?m)^(\s+)(int|bool) (\w+) = ([^;\n?]*(?:==|!=|<|>|&&|\|\|)[^;\n?]*);$', b): sub('int<->bool', m, '%s%s %s = %s;' % (m.group(1), 'bool' if m.group(2) == 'int' else 'int', m.group(3), m.group(4)))
    for m in re.finditer(r'(?m)^(\s+)((?:const )?\w+(?:::\w+)*\*?) (\w+) = ([^;\n]+);\n', b):   # declarar al principio del bloque
        if m.group(2) in ('return', 'const') or m.group(2).startswith('const'): continue
        d = 0; i = m.start()
        while i > 0:
            i -= 1
            if b[i] == '}': d += 1
            elif b[i] == '{':
                if d == 0: break
                d -= 1
        if b[i+1:i+2] == '\n' and i + 2 < m.start() - 1 and re.match(r'(int|float|bool|unsigned|short|.*\*)$', m.group(2)):
            R.append(('declarar arriba', b[:i+2] + '%s%s %s;\n' % (m.group(1).split('\n')[-1], m.group(2), m.group(3)) + b[i+2:m.start()] + '%s%s = %s;\n' % (m.group(1), m.group(3), m.group(4)) + b[m.end():], ''))
    for m in re.finditer(r'(?<![\w.>&])((?:\w+->)(?:\w+(?:->|\.))*m\w+)(?=\s*(?:[,;)+\-*/<>]|==|!=|&&|\|\|))(?!\s*(?:\+\+|--|[+\-*/]=))', b):
        if b[max(0, m.start()-1)] == '&': continue
        sub('accesor en ' + m.group(1), m, 'ValS_unk(%s)' % m.group(1), VAL)
    for m in re.finditer(r'(?<![\w.>&:])(m[0-9A-Z]\w*(?:\.\w+)*)(?=\s*(?:[,;)+\-*/<>]|==|!=|&&|\|\|))(?!\s*(?:\+\+|--|[+\-*/]=))', b):
        if b[max(0, m.start()-1)] == '&': continue
        sub('accesor en ' + m.group(1), m, 'ValS_unk(%s)' % m.group(1), VAL)
    return R[:SMAX]
SOLO = '--solo-alias' in a; ALIAS = SOLO or '--alias' in a; AMAX = opt('--max-alias', 40)
def aliases(b):                  # `T* const& p = &obj->miembro;` donde el original guarda un addi que nosotros plegamos (causas-20261217)
    R = []; P = collections.OrderedDict()
    for m in re.finditer(r'(?<![\w.>&])((?:\w+->|lbl_80[0-9A-F]{6}->|m\w+\.)?(?:\w+\.)*\w+)\.(?=[a-zA-Z_]\w*)', b):
        e = m.group(1)
        if re.match(r'\d', e) or ('->' not in e and not re.match(r'm[0-9A-Z]', e)): continue
        c = e.split('.')         # tambien los prefijos: a->mB.mC.x -> a->mB.mC y a->mB
        for k in range(len(c), 0, -1):
            q = '.'.join(c[:k])
            if ('->' in q or re.match(r'm[0-9A-Z]', q)): P.setdefault(q, []).append(m.start())
    for e, S in P.items():
        for s0 in dict.fromkeys((S[0], S[-1])):
            d = 0; i = s0             # inicio del bloque que lo contiene
            while i > 0:
                i -= 1
                if b[i] == '}': d += 1
                elif b[i] == '{':
                    if d == 0: break
                    d -= 1
            j = i; d = 0              # fin del bloque
            while j < len(b):
                if b[j] == '{': d += 1
                elif b[j] == '}':
                    d -= 1
                    if d == 0: break
                j += 1
            st = max(b.rfind(';\n', i, s0), b.rfind('{\n', i, s0), b.rfind('}\n', i, s0)) + 2
            for pos in dict.fromkeys((st, i + 2)):
                if pos < i + 1 or b[pos-1:pos] != '\n': continue
                z = re.sub(r'(?<![\w.>&])' + re.escape(e) + r'\.(?=[a-zA-Z_])', 'zp_unk->', b[pos:j])
                if 'zp_unk->' not in z: continue
                R.append(('alias T* const& %s %s' % (e, 'bloque' if pos == i + 2 else 'sentencia'), b[:pos] + '__typeof__(&%s) const& zp_unk = &%s;\n' % (e, e) + z + b[j:], ''))
    return R[:AMAX]
import glob
ALLH = ''.join(open(p, encoding='latin-1').read() for p in glob.glob('include/**/*.h', recursive=True))
def compile_(u):
    r = subprocess.run(['ninja', '-j1', 'build/SLSP01/src/%s.o' % u], capture_output=True, text=True); return r.returncode == 0
def score(u, S):
    t, o = V.Obj('build/SLSP01/obj/%s.o' % u), V.Obj('build/SLSP01/src/%s.o' % u); t.other, o.other = o, t; R = {}
    for s in S:
        x, y = TG.setdefault((u, s), V.disasm(t, s)), V.disasm(o, s)
        R[s] = (C.cnt(x, y), C.cnt(C.norm(x, 1, 1), C.norm(y, 1, 1))) if y else (9999, 9999)
    return R
TG = {}
for u in us:
    if time.strftime('%H:%M') >= DL and DL != '23:59': break
    p = 'src/%s.cpp' % u
    if not os.path.exists(p): continue
    orig = open(p, encoding='latin-1').read(); ALL0 = ALLH; ALLH += orig; t = orig; S = {}; ok = []
    for f in U[u]:
        b = body(t, f['s'])
        if b: S[f['s']] = None
    if not S: continue
    compile_(u); base = score(u, list(S)); cur = dict(base); seen = {s: set() for s in S}; nc = 0; t0 = time.time()
    def apply(t, ch):            # ch: {simbolo: (cuerpo, ayudante)}; de abajo arriba
        for s, (nb, h) in sorted(ch.items(), key=lambda kv: -body(t, kv[0])[0]):
            i, j = body(t, s); t = t[:i] + nb + t[j:]
            if h and h not in t:
                k = t.rfind('\n\n', 0, i); ns = t.rfind('\n}', 0, i); k = max(k, ns + 2 if ns >= 0 else 0); t = t[:k+1] + h + t[k+1:]
        return t
    def rnd(t, ch):
        global nc
        tt = apply(t, ch); open(p, 'w', encoding='latin-1').write(tt); nc += 1
        if compile_(u): return tt, score(u, list(S))
        return None, None
    try:
        while time.time() - t0 < 1500:
            ch = {}; de = {}
            for s in S:
                if cur[s][0] == 0: continue
                i, j = body(t, s)
                for d, nb, h in muts(t[i:j], t):
                    if hash(nb) not in seen[s]: seen[s].add(hash(nb)); ch[s] = (nb, h); de[s] = d; break
            if not ch: break
            Q = [list(ch)]
            while Q:
                L = Q.pop(); c = {s: ch[s] for s in L}; tt, R = rnd(t, c)
                if R is None:
                    if len(L) > 1: Q += [L[:len(L)//2], L[len(L)//2:]]
                    continue
                G = [s for s in L if R[s][0] < cur[s][0] and R[s][1] <= cur[s][1]]
                if G:
                    for s in G: log(time.strftime('%H:%M'), u, s[:70], de[s], cur[s], '->', R[s], 'CERRADA' if R[s][0] == 0 else ''); cur[s] = R[s]
                    t = apply(t, {s: ch[s] for s in G}); ok += G
    except Exception as e: log('ERROR', u, repr(e)[:200])
    open(p, 'w', encoding='latin-1').write(orig); compile_(u); ALLH = ALL0
    if ok: open(OUT + '/' + u.replace('/', '_') + '.diff', 'w', encoding='latin-1').write(''.join(difflib.unified_diff(orig.splitlines(1), t.splitlines(1), 'a/' + p, 'b/' + p)))
    log(time.strftime('%H:%M'), u, 'funciones', len(S), 'compilaciones', nc, 'bajan', len(set(ok)))
log('FIN')
