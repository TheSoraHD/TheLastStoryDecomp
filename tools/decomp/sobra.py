#!/usr/bin/env python3
"""sobra.py: tries to remove the odd forms of a unit and keeps the removals that leave the same object.

  python3 tools/decomp/sobra.py [--kinds A,D,...] [--apply] [--time SECONDS] [--all | <unit...>]   (after a build)

Kinds: A  statement ((void)0);                          -> nothing
       B  the empty asserts of a function (macros too)  -> nothing, or noinline, or as few as possible
       D  local `const T& x = ...`                      -> `T x = ...`
       E  explicit specialization                       -> nothing (whole definition)
       N  __declspec(noinline)                          -> nothing
       I  static inline *_unk used once in the .cpp     -> its body, written at the call
       V  parameter `const T&` of a scalar or a pointer -> `T`
       R  local `T x[N]` used only as x[0]              -> `T x`
       L  local or assignment that nobody reads         -> nothing
       P  #pragma line (a push/pop pair, together)      -> nothing
       Q  volatile                                      -> nothing
       C  (int), (unsigned int) of an integer value     -> nothing
Same object = same bytes in every section and the same relocations (a local @N counts by its section and offset).
The candidates of a kind are tried together and split in halves when the object changes, so what is kept works together.
Without --apply it only lists; with it, it writes the .cpp. Never touches headers. It does not touch the comments above what
it removes, except the ones of a function that goes away whole (I): read the diff.
"""
import os, re, struct, subprocess, sys, tempfile, time

ALL = 'B,A,D,E,N,I,V,R,L,P,Q,C'


def elf(p):
    b = open(p, 'rb').read()
    shoff = struct.unpack('>I', b[32:36])[0]
    n, ss = struct.unpack('>HH', b[48:52])
    S = [struct.unpack('>10I', b[shoff + i * 40:shoff + i * 40 + 40]) for i in range(n)]
    nm = lambda t, o: b[S[t][4] + o:b.index(b'\0', S[t][4] + o)].decode('latin1')
    names = [nm(ss, s[0]) for s in S]
    out, syms, ex = [], [], set()
    for i, s in enumerate(S):
        if s[1] == 2:
            for k in range(s[5] // 16):
                a, v, z, inf, _, sh = struct.unpack('>IIIBBH', b[s[4] + k * 16:s[4] + k * 16 + 16])
                t = nm(s[6], a)
                syms.append((sh, v) if (t.startswith('@') or inf >> 4 == 0) and sh else t)
                if inf >> 4 and sh:
                    ex.add((t, sh, v, z, inf >> 4))
    for i, s in enumerate(S):
        if s[1] == 1 and not names[i].startswith(('.comment', '.mwcats', '.line', '.debug')):
            out.append((names[i], b[s[4]:s[4] + s[5]]))
        elif s[1] == 8:
            out.append((names[i], s[5]))
        elif s[1] == 4:
            r = [struct.unpack('>IIi', b[s[4] + k * 12:s[4] + k * 12 + 12]) for k in range(s[5] // 12)]
            out.append((names[i], tuple((o, inf & 255, syms[inf >> 8], a) for o, inf, a in r)))
    return out, ex


# ---- text helpers -------------------------------------------------------------------------------------------------
def blank(t):
    """the text with comments and strings blanked, same length"""
    def f(m):
        s = m[0]
        return s[0] + re.sub(r'[^\n]', ' ', s[1:-1]) + s[-1] if s[0] in '"\'' else re.sub(r'[^\n]', ' ', s)
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', f, t, flags=re.S)


def close(b, i):
    """index after the bracket that closes b[i]"""
    o = b[i]
    c = {'(': ')', '{': '}', '[': ']'}[o]
    d = 0
    while i < len(b):
        d += (b[i] == o) - (b[i] == c)
        i += 1
        if not d:
            return i
    return len(b)


def commas(s):
    b, d, a, r = blank(s), 0, 0, []
    ang = 0
    for i, ch in enumerate(b):
        d += (ch in '([{') - (ch in ')]}')
        if ch == '<' and re.search(r'(vector|list|map|SimpleArray|Vector|Array\w*|cast)\s*$', b[:i]):
            ang += 1
        elif ch == '>' and ang and b[i - 1] != '-':
            ang -= 1
        if ch == ',' and not d and not ang:
            r.append(s[a:i].strip())
            a = i + 1
    r.append(s[a:].strip())
    return [] if r == [''] else r


def postfix(b, i):
    """end of the unary expression that starts at b[i]"""
    while i < len(b) and (b[i] in '*&-!~+ '):
        i += 1
    if b[i:i + 1] == '(':
        j = close(b, i)
        if re.fullmatch(r'\(\s*(const )?[\w:]+( int)?[\s*&]*\)', b[i:j]) and re.match(r'\s*[\w(*&]', b[j:]):
            return postfix(b, j)
        i = j
    else:
        m = re.compile(r'(::)?\w+(\.\d+f?|\.f?)?(::\w+)*').match(b, i)
        if not m:
            return i
        i = m.end()
    while i < len(b):
        if b[i] in '([':
            i = close(b, i)
            continue
        m = re.compile(r'(\.|->)~?[\w:]+|\+\+|--').match(b, i)
        if not m:
            break
        i = m.end()
    return i


def primary(e):
    b = blank(e).strip()
    return bool(b) and b[0] not in '*&-!~+' and postfix(b, 0) >= len(b) and not re.match(r'\((const )?[\w:]+[ *&]*\)\s*[\w(*&]', b)


def unary(e):
    b = blank(e).strip()
    return postfix(b, 0) >= len(b)


FN = re.compile(r'^((?:static )?inline ((?:const |unsigned |struct )*[\w:<>]+(?: int)?[ *&]*(?:const ?[&*]? ?)?))(\w+_unk)\(', re.M)


def func_of(b, i):
    """(start, end) of the outermost function body that contains i"""
    s = b.rfind('\n}', 0, i) + 2
    m = None
    for m2 in re.finditer(r'^[^\s#/}{][^\n]*\{[ ]*$', b[s:i], re.M):
        m = m2
    if not m:
        return None
    if re.match(r'(static |typedef )?(struct|class|union|enum|namespace|extern)\b', m[0]) and '(' not in m[0] or m[0].startswith('template'):
        return None
    a = s + m.end() - 1
    a = s + b[s:a].rfind('{') if b[a:a + 1] != '{' else a
    return a, close(b, a)


# ---- candidates: (kind, [(start, end, text)...], label) ---------------------------------------------------------------
def inline_cands(t, b):
    C = []
    for m in FN.finditer(b):
        name = m[3]
        if len(re.findall(r'\b%s\b' % name, b)) != 2:
            continue
        pe = close(b, m.end() - 1)
        if not re.match(r'\s*\{', b[pe:]):
            continue
        o = b.index('{', pe)
        e = close(b, o)
        params = commas(t[m.end():pe - 1])
        pn = []
        for p in params:
            q = re.search(r'(\w+)$', p)
            pn.append(q[1] if q else None)
        if None in pn or '=' in t[m.end():pe - 1]:
            continue
        body = t[o + 1:e - 1]
        bb = b[o + 1:e - 1]
        u = [x.start() for x in re.finditer(r'\b%s\b' % name, b) if x.start() != m.start(3)][0]
        if u < e or b[u + len(name)] != '(' or b[max(0, u - 2):u] in ('->', '::') or b[u - 1] in '.&':
            continue
        ue = close(b, u + len(name))
        args = commas(t[u + len(name) + 1:ue - 1])
        if len(args) != len(pn):
            continue
        ls = t.rfind('\n', 0, m.start()) + 1        # with its comments
        while True:
            p = t.rfind('\n', 0, max(0, ls - 1)) + 1
            if ls and p < ls and t[p:ls].startswith('//'):
                ls = p
            else:
                break
        le = t.find('\n', e) + 1
        if b[e:le].strip():
            continue
        if t[le:le + 1] == '\n' and (ls == 0 or t[ls - 2:ls] == '\n\n'):
            le += 1
        # a comment that covers the next function too stays
        if ls != m.start() and t[le:le + 1] not in ('\n', '') and FN.match(b, le):
            ls = m.start()
        stmts = [s for s in re.sub(r'\s+', ' ', bb).strip().split(';') if s.strip()]
        ret = re.fullmatch(r'\s*return\b(.*);\s*', bb, re.S)
        if '\n' in args and len(args) > 1:
            continue

        def subst(x, wrap):
            y = blank(x)
            r, last = '', 0
            for q in re.finditer(r'\b\w+\b', y):
                if q[0] in pn and not re.search(r'(\.|->|::)\s*$', y[:q.start()]):
                    a = args[pn.index(q[0])]
                    nxt = y[q.end():].lstrip()[:2]
                    prv = y[:q.start()].rstrip()[-1:]
                    full = prv in ('', '(', ',', '=') and nxt[:1] in ('', ')', ',', ';')
                    bind = nxt[:1] in ('.', '[', '(') or nxt == '->'
                    if a.startswith('&') and unary(a) and nxt == '->' and primary(a[1:]):
                        r += x[last:q.start()] + a[1:] + '.'
                        last = y.index('->', q.end()) + 2
                        continue
                    if a.startswith('*') and unary(a) and nxt[:1] == '.' and primary(a[1:]):
                        r += x[last:q.start()] + a[1:] + '->'
                        last = y.index('.', q.end()) + 1
                        continue
                    if not (full or primary(a) or (not bind and unary(a))):
                        a = '(' + a + ')'
                    r += x[last:q.start()] + a
                    last = q.end()
            return r + x[last:]

        many = any(len(re.findall(r'\b%s\b' % n, bb)) > 1 and (not re.fullmatch(r'[\w.\->*&]+', a) or '++' in a or '--' in a)
                   for n, a in zip(pn, args))
        if many or any(len(re.findall(r'\b%s\b' % n, bb)) == 0 and '(' in a for n, a in zip(pn, args)):
            continue
        if ret and '\n' not in ret[1].strip() and len(stmts) == 1:
            ex = subst(t[o + 1 + ret.start(1):o + 1 + ret.end(1)].strip(), 1)
            pre, post = b[:u].rstrip()[-1:], b[ue:].lstrip()[:2]
            full = (pre in '(,=' and b[:u].rstrip()[-2:] not in ('==', '!=', '<=', '>=') or b[:u].rstrip().endswith('return')) \
                and post[:1] in ');,'
            bind = post[:1] in ('.', '[', '(') or post == '->'
            if not (full or primary(ex) or (not bind and unary(ex))):
                ex = '(' + ex + ')'
            C.append(('I', [(ls, le, ''), (u, ue, ex)], name))
        elif 'return' not in bb and m[2].strip() == 'void' and 0 < len(stmts) <= 6 and b[ue:ue + 1] == ';' and not b[b.rfind('\n', 0, u) + 1:u].strip():
            f = func_of(b, u)
            decl = re.findall(r'(?:^|[;{]|\n)\s*(?:const )?[A-Za-z_][\w:<>]*(?: int)?[ *&]+(\w+)\s*(?:=|;|\(|\[)', bb)
            if not f or any(re.search(r'\b%s\b' % d, b[f[0]:f[1]]) or d in ' '.join(args) for d in decl):
                continue
            ind = t[t.rfind('\n', 0, u) + 1:u]
            L = [x for x in body.strip('\n').split('\n')]
            if len(L) == 1:
                L = ['    ' + x.strip() + ';' for x in split_stmts(L[0])] if '{' not in bb else ['    ' + L[0].strip()]
            L = [(ind + x[4:] if x.startswith('    ') else ind + x.strip()) if x.strip() else '' for x in L]
            C.append(('I', [(ls, le, ''), (u - len(ind), ue + 1, subst('\n'.join(L), 0))], name))
    return C


def split_stmts(s):
    b, d, a, r = blank(s), 0, 0, []
    for i, ch in enumerate(b):
        d += (ch in '([{') - (ch in ')]}')
        if ch == ';' and not d:
            r.append(s[a:i].strip())
            a = i + 1
    return [x for x in r if x]


SC = r'(?:unsigned int|unsigned char|unsigned short|int|float|char|short|bool|double|u8|u16|u32|s16|s32|wchar_t)'


def cands(t, kind):
    b = blank(t)
    C = []
    line = lambda i: (t.rfind('\n', 0, i) + 1, t.find('\n', i) + 1)
    if kind == 'A':
        C = [('A', [(m.start(), m.end(), '')], '') for m in re.finditer(r'^[ \t]*\(\(void\)0\);[^\n]*\n', t, re.M)]
    elif kind == 'D':
        C = [('D', [(m.start(1), m.end(1), m[2] + ' ')], '') for m in re.finditer(r'^[ \t]+(const ([\w:]+(?: int)?)& )\w+ = [^;]*;', t, re.M)]
    elif kind == 'N':
        C = [('N', [(m.start(), m.end(), '')], '') for m in re.finditer(r'__declspec\(noinline\) ', b)]
    elif kind == 'Q':
        C = [('Q', [(m.start(), m.end(), '')], '') for m in re.finditer(r'\bvolatile ', b)]
    elif kind == 'E':
        for m in re.finditer(r'^[ \t]*template\s*<\s*>\s*', b, re.M):
            i, j = b.find('{', m.end()), b.find(';', m.end())
            if i < 0 or 0 <= j < i:
                continue
            k = close(b, i)
            k += t[k:k + 1] == ';'
            k += t[k:k + 1] == '\n'
            C.append(('E', [(m.start(), k, '')], ''))
    elif kind == 'P':
        st = []
        for m in re.finditer(r'^#pragma [^\n]*\n', t, re.M):
            if re.search(r'\bpush\b', m[0]):
                st.append(m)
            elif re.search(r'\bpop\b', m[0]) and st:
                p = st.pop()        # with the pragmas right after the push, which last until the pop
                q = re.compile(r'(?:#pragma [^\n]*\n)+').match(t, p.start())
                if m.start() >= q.end():
                    C.append(('P', [(p.start(), q.end(), ''), (m.start(), m.end(), '')], ''))
            elif not st and 'explicit_zero_data on' not in m[0]:
                C.append(('P', [(m.start(), m.end(), '')], ''))
    elif kind == 'I':
        C = inline_cands(t, b)
    elif kind == 'V':
        for m in FN.finditer(b):
            pe = close(b, m.end() - 1)
            for q in re.finditer(r'(const (%s)&) (?=\w+)|([\w:]+\*) const& (?=\w+)' % SC, b[m.end():pe]):
                a = m.end() + q.start()
                C.append(('V', [(a, m.end() + q.end(), (q[2] + ' ') if q[2] else q[3] + ' ')], ''))
    elif kind == 'R':
        for m in re.finditer(r'^([ \t]+(?:const |unsigned )*[\w:]+[ *]+)(\w+)\[\d\];', b, re.M):
            f = func_of(b, m.start())
            if not f:
                continue
            U = [x for x in re.finditer(r'\b%s\b' % m[2], b[f[0]:f[1]]) if f[0] + x.start() != m.start(2)]
            if U and all(b[f[0] + x.end():f[0] + x.end() + 3] == '[0]' for x in U):
                C.append(('R', [(m.end(2), m.end() - 1, '')] + [(f[0] + x.end(), f[0] + x.end() + 3, '') for x in U], m[2]))
    elif kind == 'L':
        for m in re.finditer(r'^[ \t]+(?:(?:const |unsigned |volatile )*[A-Za-z_][\w:<>]*[ *&]+(?:const[&]? )?)(\w+)(?: = [^;{}]*|\([^;{}]*\))?;[^\n]*\n', b, re.M):
            f = func_of(b, m.start())
            if not f or re.match(r'\s*(return|delete|goto|else|case|typedef|using|throw|extern)\b', m[0]):
                continue
            if len(re.findall(r'\b%s\b' % m[1], b[f[0]:f[1]])) == 1:
                C.append(('L', [(m.start(), m.end(), '')], m[1]))
        for m in re.finditer(r'^([ \t]+)(\w+) = [^;{}=]*;[^\n]*\n', b, re.M):   # overwritten before it is read, or not read later
            f = func_of(b, m.start())
            if not f or not re.search(r'^[ \t]+[A-Za-z_][\w:<> ]*[ *]%s( = [^;]*)?;' % m[2], b[f[0]:m.start()], re.M):
                continue
            q = re.compile(r'^([ \t]*)(.*?)\b%s\b(.*)' % m[2], re.M).search(b, m.end(), f[1])
            if not q and not re.search(r'\b(for|while|do)\b', b[f[0]:m.start()]) or q and len(q[1]) <= len(m[1]) and not q[2] and re.match(r' = (?!.*\b%s\b)' % m[2], q[3]) \
                    and not re.search(r'\}|\b(break|case|else|default)\b', b[m.end():q.start()]):
                C.append(('L', [(m.start(), m.end(), '')], m[2]))
    elif kind == 'C':
        for m in re.finditer(r'(?<![\w>])\((int|unsigned int)\)(?=[\w(*&!~\-])', b):
            if re.search(r'(operator|sizeof)\s*$', b[:m.start()]):
                continue
            e = postfix(b, m.end())
            C.append(('C', [(m.start(), m.end(), '')], (m.end(), e)))
    return C


def assert_groups(t):
    """{(start, end) of a function: [(start, end) of its empty asserts]}"""
    b = blank(t)
    macs = re.findall(r'^#define (\w+)(?:\([\w, ]*\))? \(\(void\)0\)[ \t]*\r?$', t, re.M)
    rx = '|'.join([r'\(\(void\)0\)'] + [r'\b%s\b(?:\([^;\n]*?\))?' % m for m in macs])
    G = {}
    for m in re.finditer(r'[ \t]*(?:%s);' % rx, b):
        f = func_of(b, m.start())
        if f:
            G.setdefault(f, []).append((m.start(), m.end()))
    return G


def head_of(b, body):
    """start of the definition whose body starts at `body`, or None when it is not a plain function"""
    i = b.rfind('\n', 0, body) + 1
    while i and not re.match(r'[A-Za-z_]', b[i:]):
        i = b.rfind('\n', 0, i - 1) + 1
    return i if re.match(r'(extern "." )?[\w:<>*& ~]+\(', b[i:]) and '__declspec' not in b[i:body] else None


def drop_asserts(t, keep, f, spots):
    """the text without the asserts of f, except the first `keep`; the lines left blank go away"""
    out = t[f[0]:f[1]]
    for a, e in reversed(spots[keep:]):
        a, e = a - f[0], e - f[0]
        ls, le = out.rfind('\n', 0, a) + 1, out.find('\n', e)
        rest = out[ls:a] + out[e:le]
        if not re.sub(r'//.*', '', rest).strip():
            a, e = ls, le + 1
        out = out[:a] + out[e:]
    return t[:f[0]] + out + t[f[1]:]


def asserts(u, t, same, emitted):
    """kind B. same(text) tells whether the object is the reference; emitted, names of the functions of the object"""
    done = n = 0
    seen = set()
    while True:
        G = [(f, s) for f, s in sorted(assert_groups(t).items()) if t[t.rfind('\n', 0, f[0]) + 1:f[0]] not in seen]
        if not G:
            return t, done, n
        f, s = G[0]
        h = t[t.rfind('\n', 0, f[0]) + 1:f[0]]
        seen.add(h)
        n += len(s)
        x = drop_asserts(t, 0, f, s)
        b = blank(x)
        how = None
        if same(x):
            t, how = x, 'nada'
        i = head_of(b, f[0])
        if not how and i is not None:
            y = x[:i] + '__declspec(noinline) ' + x[i:]
            if same(y):
                t, how = y, 'noinline'
        if not how:             # noinline in the inline functions of the .cpp that the object calls
            I = [m.start() for m in re.finditer(r'^(?:static )?inline [^\n;={]*?[\s*&:](\w+)\(', b, re.M) if m[1] in emitted]
            y = x
            for i in reversed(I):
                y = y[:i] + '__declspec(noinline) ' + y[i:]
            if I and same(y):
                for i in I:     # only the ones that are needed
                    k = [m.start() for m in re.finditer(r'__declspec\(noinline\) (?=(?:static )?inline )', y)]
                    for q in k:
                        z = y[:q] + y[q + 21:]
                        if same(z):
                            y = z
                            break
                    else:
                        break
                t, how = y, 'noinline en las que llama'
        if not how and len(s) > 1:
            lo, hi = 0, len(s)
            while hi - lo > 1:
                m = (lo + hi) // 2
                lo, hi = (lo, m) if same(drop_asserts(t, m, f, s)) else (m, hi)
            if hi < len(s):
                t, how = drop_asserts(t, hi, f, s), 'quedan %d' % hi
        done += len(s) if how and how[0] == 'n' else len(s) - int(how.split()[1]) if how else 0
        print(u, 'B', len(s), ' '.join(h.split())[:90], '->', how or 'hacen falta', flush=True)


def put(t, C):
    for a, e, x in sorted((x for c in C for x in c[1]), key=lambda x: -x[0]):
        t = t[:a] + x + t[e:]
    return t


def overlap(C):
    """keeps the candidates whose pieces do not touch each other"""
    used, r, rest = [], [], []
    for c in C:
        if any(a < y and x < e for a, e, _ in c[1] for x, y in used):
            rest.append(c)
        else:
            used += [(a, e) for a, e, _ in c[1]]
            r.append(c)
    return r, rest


def unit(u, kinds, apply, limit):
    o = 'build/SLSP01/src/%s.o' % u
    f = 'src/%s.cpp' % u
    if not os.path.exists(f) or not os.path.exists(o):
        return {}
    t0 = t = open(f, encoding='latin1', newline='').read()
    if not any(assert_groups(t) if k == 'B' else cands(t, k) for k in kinds):
        return {}
    cmd = subprocess.run(['ninja', '-t', 'commands', '-s', o], capture_output=True, text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    ref = elf(o)
    tot = {}
    with tempfile.TemporaryDirectory() as d:
        base = os.path.basename(f)
        c0 = re.sub(r' -MMD', '', re.sub(r' -o \S+', ' -o ' + d, cmd)).replace(' -c ' + f, ' -c %s/%s -i %s' % (d, base, os.path.dirname(f)))
        n = [0]

        def obj(x):
            n[0] += 1
            open(d + '/' + base, 'w', encoding='latin1', newline='').write(x)
            g = d + '/' + base[:-4] + '.o'
            if os.path.exists(g):
                os.remove(g)
            subprocess.run(c0, shell=True, capture_output=True)
            return elf(g) if os.path.exists(g) else None

        if obj(t) != ref:
            print(u, 'NO REPRODUCE', flush=True)
            return {}

        def keep(good, C):
            """the candidates of C that can join the good ones"""
            if not C or time.time() > limit:
                return []
            if obj(put(t, good + C)) == ref:
                return C
            if len(C) == 1:
                return []
            h = len(C) // 2
            a = keep(good, C[:h])
            return a + keep(good + a, C[h:])

        for k in kinds:
            if k == 'B':
                names = {re.sub(r'__.*', '', x[0]) for x in ref[1] if x[4] == 2} | {x[0] for x in ref[1]}
                if assert_groups(t):
                    t, g, m = asserts(u, t, lambda x: obj(x) == ref, names)
                    tot['B'] = [g, m]
                continue
            dead = set()
            for rnd in range(6):
                C, rest = overlap([c for c in cands(t, k) if k not in 'IL' or (c[2], c[1][-1][2]) not in dead])
                if k == 'C':        # only of integers: an | with them has to compile
                    chk = lambda S: obj(put(t, [('C', [(c[2][0], c[2][0], '(('), (c[2][1], c[2][1], ')|0)')], '') for c in S])) is not None
                    def ints(S):
                        if not S or chk(S):
                            return S
                        return [] if len(S) == 1 else ints(S[:len(S) // 2]) + ints(S[len(S) // 2:])
                    C = ints(C)
                if not C:
                    break
                g = keep([], C)
                dead |= {(c[2], c[1][-1][2]) for c in C if c not in g}
                p = tot.setdefault(k, [0, 0])
                p[1] += len(C) if not rnd else 0
                p[0] += len(g)
                for c in g:
                    a, e, x = c[1][-1]
                    print(u, k, t.count('\n', 0, a) + 1, c[2] if isinstance(c[2], str) else '', ' '.join(t[a:e].split())[:80], '->', ' '.join(x.split())[:80], flush=True)
                t = put(t, g)
                if not g or not (rest or k in 'IL'):
                    break
        if apply and t != t0 and obj(t) == ref:
            open(f, 'w', encoding='latin1', newline='').write(t)
    return tot


def main():
    a = sys.argv[1:]
    kinds, apply, limit, U = ALL.split(','), False, 1e18, []
    while a:
        x = a.pop(0)
        if x == '--kinds':
            kinds = a.pop(0).split(',')
        elif x == '--apply':
            apply = True
        elif x == '--time':
            limit = time.time() + float(a.pop(0))
        elif x == '--all':
            U = sorted(os.path.join(r, f)[4:-4] for r, _, fs in os.walk('src') for f in fs if f.endswith('.cpp'))
        else:
            U.append(re.sub(r'^src/|\.cpp$', '', x))
    t0, tot = time.time(), {}
    for u in U:
        if time.time() > limit:
            print('tiempo')
            break
        for k, (g, n) in unit(u, kinds, apply, limit).items():
            p = tot.setdefault(k, [0, 0])
            p[0] += g
            p[1] += n
    print('TOTAL (sobran / probadas):', tot, '%.0f s' % (time.time() - t0))


if __name__ == '__main__':
    main()
