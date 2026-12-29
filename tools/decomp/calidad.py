#!/usr/bin/env python3
"""calidad.py [--tipos] [--firmas] [--largas] [--log NINJA_LOG]: figures of the readability of the source (src and include).

  --tipos    types defined in more than one file, with their files      --firmas  extern "C" symbols with more than one signature
  --largas   files with lines of more than 140 characters               --log     counts the warnings of a build log
"""
import collections, os, re, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools/decomp'))
import raras


def blank(t):
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', lambda m: '""' if m[0][0] == '"' else re.sub(r'[^\n]', '', m[0]), t, flags=re.S)


DEF = r'^#define (\w*ASSERT\w*)(?:\([\w, ]*\))?[ \t]+((?:[^\n]*\\\n)*[^\n]*)'
SHARED = ''.join(open(p).read() for p in [os.path.join(ROOT, 'include/atn/ReleaseAssert_unk.h')] if os.path.exists(p))


def empty(t):
    """empty asserts of a file once its macros are expanded"""
    M = dict(re.findall(DEF, SHARED + t, re.M))
    size = {}

    def val(m):
        if m not in size:
            size[m] = 0
            size[m] = uses(M[m])
        return size[m]

    def uses(x):
        return len(re.findall(r'\(\(void\)\s*0\)', x)) + sum(val(w) for w in re.findall(r'\w*ASSERT\w*', x) if w in M)
    return uses(re.sub(r'^#define (?:[^\n]*\\\n)*[^\n]*', '', re.sub(r'//[^\n]*', '', t), flags=re.M))


def norm(params):
    """parameter types without the names"""
    r, d, a = [], 0, 0
    for i, ch in enumerate(params + ','):
        d += (ch in '(<') - (ch in ')>')
        if ch == ',' and not d:
            p = re.sub(r'\s+', ' ', params[a:i]).strip()
            a = i + 1
            p = re.sub(r'\b(struct|class|enum|register) ', '', p)
            p = re.sub(r'\bunsigned (?!int|char|short|long)', 'unsigned int ', p)
            m = re.match(r'^(.*[\s*&])(\w+)((?:\[\w*\])*)$', p)
            if m and m[2] not in ('int', 'char', 'short', 'long', 'float', 'double', 'const', 'void') and m[1].strip() not in ('const', 'unsigned'):
                p = m[1] + '*' * bool(m[3])
            p = re.sub(r'\s*([*&])\s*', r'\1', p).strip()
            p = re.sub(r'\b(atn|game|std|chr|MP|gs|gmk|Event)::', '', p)
            r.append({'u32': 'unsigned int', 's32': 'int', 'BOOL': 'int', 'void': ''}.get(p, p))
    return ', '.join(x for x in r if x)


def main():
    opt = sys.argv[1:]
    T = {f: open(f, encoding='latin1').read() for f in raras.files(['src', 'include'])}
    cnt = lambda rx, S=T: sum(len(re.findall(rx, t)) for t in S.values())
    C = collections.Counter(l for f in T for _, l, _, _ in raras.forms(f))
    print('| Cifra | Valor |\n|---|---|')
    row = lambda a, *b: print('| %s | %s |' % (a, ' / '.join(map(str, b))))
    row('Formas `// codegen:` por escalon (5 / 4 / 3 / 2)', *[C[i] for i in (5, 4, 3, 2)])
    row('`((void)0)` en `src` e `include`', cnt(r'\(\(void\)\s*0\)'))
    row('Asertos vacios, con los que esconden las macros', sum(map(empty, T.values())))
    row('`__declspec(noinline)`', cnt(r'__declspec\(noinline\)'))
    row('`template <>`', cnt(r'template\s*<\s*>'))
    row('`#pragma` / `goto` / `asm` / `volatile` (menciones)', *[cnt(r) for r in (r'#pragma', r'\bgoto\b', r'\basm\b', r'\bvolatile\b')])
    B = {f: blank(t) for f, t in T.items()}
    words = collections.Counter(w for t in B.values() for w in re.findall(r'\w+', t))
    I = [m for t in B.values() for m in re.findall(r'^(?:static )?inline [^\n;={]*?[\s*&](\w+_unk)\(', t, re.M)]
    ones = sum(1 for f, t in B.items() for m in set(re.findall(r'^(?:static )?inline [^\n;={]*?[\s*&](\w+_unk)\(', t, re.M))
               if len(re.findall(r'\b%s\b' % m, t)) == 2 and (f.endswith('.cpp') or words[m] == 2))
    row('Inlines `_unk` / de un solo uso', len(I), ones)
    row('Lineas con `extern "C"`', cnt(r'extern "C"'))
    D = collections.defaultdict(set)
    for f, t in B.items():
        ns = []
        for m in re.finditer(r'^(\s*)(?:struct|class|union) (\w+)(?: : [^{;]*)?\s*\{', t, re.M):
            if not m[1].strip('\n'):
                q = re.findall(r'^namespace (\w+) \{|^\} ?(?:$)', t[:m.start()], re.M)
                D[m[2]].add(f)
    dup = {k: v for k, v in D.items() if len(v) > 1}
    S = collections.defaultdict(lambda: collections.defaultdict(set))
    for f, t in B.items():
        for m in re.finditer(r'extern "" ([\w:<>,\s*&]+?[\s*&])(\w+)\(([^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*[;{]', t.replace('extern "C"', 'extern ""')):
            S[m[2]][re.sub(r'\s+', ' ', m[1]).strip().replace(' *', '*') + '(' + norm(m[3]) + ')'].add(f)
    ret = {k: v for k, v in S.items() if len(v) > 1}
    row('Tipos en mas de un fichero / simbolos `extern "C"` con varias firmas', len(dup), len(ret))
    rep = [k for k, v in S.items() if len(set().union(*v.values())) > 1]
    row('Simbolos `extern "C"` declarados en mas de un fichero', len(rep))
    row('Lineas de mas de 140 caracteres', sum(len(l) > 140 for t in T.values() for l in t.split('\n')))
    docs = [os.path.join(r, f) for r, _, fs in os.walk(os.path.join(ROOT, 'docs')) for f in fs]
    row('Ficheros en `docs/`', '%d (%.1f MB)' % (len(docs), sum(map(os.path.getsize, docs)) / 1e6))
    row('`CLAUDE.md`', '%.1f KB' % (os.path.getsize(os.path.join(ROOT, 'CLAUDE.md')) / 1000))
    if '--log' in opt:
        row('Avisos del compilador', len(re.findall('warning', open(opt[opt.index('--log') + 1], errors='replace').read(), re.I)))
    rel = lambda v: ', '.join(sorted(os.path.relpath(f, ROOT) for f in v))
    if '--tipos' in opt:
        for k in sorted(dup, key=lambda k: -len(dup[k])):
            print('%s (%d): %s' % (k, len(dup[k]), rel(dup[k])))
    if '--firmas' in opt:
        for k in sorted(ret):
            print(k)
            for s, v in sorted(ret[k].items(), key=lambda x: -len(x[1])):
                print('   %3d  %s   %s' % (len(v), s, rel(v)[:200]))
    if '--largas' in opt:
        for f, t in sorted(T.items()):
            n = sum(len(l) > 140 for l in t.split('\n'))
            if n:
                print(n, os.path.relpath(f, ROOT))


if __name__ == '__main__':
    main()
