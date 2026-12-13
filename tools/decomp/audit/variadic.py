#!/usr/bin/env python3
"""variadic.py: audit type 1 (auditoria-20261212). MIT licence.

Calls to variadic functions in src/ (declarations with `...` in include/ and src/, plus the printf family):
counts the arguments of each call in our source, the conversions of the format when it is a literal, and
the argument registers that the original object has written at the matching `bl` (k-th call to the same
target inside the same function; symex.py). One line per call:
  unit func pct target#k nargs fmt_convs orig_fresh_regs cr6 flags
flags: FMT (literal format and argument count disagree), REG (the original writes argument registers past
the last one our source passes), CR6 (the original says float arguments, cr6 set, and our source passes none
that looks float, or the reverse).
"""
import os, re, sys, glob, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex

BASE = {'sprintf': 1, 'swprintf': 2, 'snprintf': 2, 'printf': 0, 'fprintf': 1, 'OSReport': 0, 'OSPanic': 2,
        'fn_800DD3FC': 1, 'fn_801170C8': None}
DECL = re.compile(r'\b(\w+)\s*\(([^()]*)\.\.\.\s*\)\s*;')

def variadics():
    v = dict(BASE)
    for f in glob.glob('include/**/*.h', recursive=True) + glob.glob('src/**/*.cpp', recursive=True) + glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.h', recursive=True):
        try:
            t = open(f, encoding='latin1').read()
        except Exception:
            continue
        for m in DECL.finditer(t):
            name, params = m.group(1), m.group(2)
            if name in ('if', 'while', 'for', 'switch', 'return'):
                continue
            n = len([p for p in params.split(',') if p.strip()])
            if name not in v or v[name] is None:
                v[name] = n - 1 if n else 0  # index of the format: last fixed parameter
    return v

def strip_comments(t):
    out = []
    i = 0; n = len(t)
    while i < n:
        c = t[i]
        if t.startswith('//', i):
            j = t.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i)); i = j; continue
        if t.startswith('/*', i):
            j = t.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', t[i:j])); i = j; continue
        if c in '"\'':
            j = i + 1
            while j < n and t[j] != c:
                j += 2 if t[j] == '\\' else 1
            out.append(t[i:j + 1]); i = j + 1; continue
        out.append(c); i += 1
    return ''.join(out)

def split_args(t, i):
    """t[i] == '(' ; returns (list of args, end index)"""
    depth = 0; args = []; cur = []; j = i
    while j < len(t):
        c = t[j]
        if c in '"\'':
            k = j + 1
            while k < len(t) and t[k] != c:
                k += 2 if t[k] == '\\' else 1
            cur.append(t[j:k + 1]); j = k + 1; continue
        if c in '([{':
            depth += 1
            if depth > 1:
                cur.append(c)
        elif c in ')]}':
            depth -= 1
            if depth == 0:
                a = ''.join(cur).strip()
                if a or args:
                    args.append(a)
                return args, j
            cur.append(c)
        elif c == ',' and depth == 1:
            args.append(''.join(cur).strip()); cur = []
        else:
            cur.append(c)
        j += 1
    return args, j

CONV = re.compile(r'%%|%[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?(hh|h|ll|l|L)?([diouxXcCsSpfFeEgGn])')

def fmt_count(a):
    lits = re.findall(r'L?"((?:[^"\\]|\\.)*)"', a)
    if not lits or re.sub(r'L?"((?:[^"\\]|\\.)*)"', '', a).strip():
        return None
    s = ''.join(lits)
    n = 0; nf = 0
    for m in CONV.finditer(s):
        if m.group(0) == '%%':
            continue
        n += 1 + (m.group(1) == '*') + (m.group(2) == '*')
        if m.group(4) in 'fFeEgG':
            nf += 1
    return n, nf

KW = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'catch'}

def functions(t):
    """yield (name, class_or_None, body_start, body_end) for top-level function definitions"""
    depth = 0; last = 0; i = 0; n = len(t)
    stack = []
    while i < n:
        c = t[i]
        if c in '"\'':
            k = i + 1
            while k < n and t[k] != c:
                k += 2 if t[k] == '\\' else 1
            i = k + 1; continue
        if c == '{':
            hdr = t[last:i]
            m = None
            for mm in re.finditer(r'([\w:~<>, ]+?)\s*\(', hdr):
                nm = mm.group(1).strip().split()[-1] if mm.group(1).strip() else ''
                if nm and nm.split('::')[-1] not in KW:
                    m = nm; break
            is_fn = m is not None and ')' in hdr and not re.search(r'\b(struct|class|namespace|union|enum)\b[^(]*$', hdr.split('(')[0]) and not hdr.rstrip().endswith('=')
            stack.append((depth, m if is_fn else None, i))
            depth += 1; last = i + 1
        elif c == '}':
            depth -= 1
            if stack:
                d, m, st = stack.pop()
                if m and not any(s[1] for s in stack):
                    parts = m.split('::')
                    yield parts[-1], (parts[-2] if len(parts) > 1 else None), st, i
            last = i + 1
        elif c == ';' and True:
            last = i + 1
        i += 1

def demangle_base(sym):
    m = re.match(r'^(.+?)__(?:(\d+)(\w+?)F|Q\d((?:\d+\w+?)+)F|F)', sym)
    if not m:
        return sym, None
    base = m.group(1)
    cls = None
    if m.group(2):
        L = int(m.group(2)); cls = (m.group(2) + m.group(3))[len(m.group(2)):][:L]
        rest = sym[len(base) + 2 + len(m.group(2)):]
        cls = rest[:L]
    elif m.group(4):
        q = sym[len(base) + 4:]
        parts = []
        while q and q[0].isdigit():
            mm = re.match(r'^(\d+)', q); L = int(mm.group(1)); q = q[len(mm.group(1)):]
            parts.append(q[:L]); q = q[L:]
        cls = parts[-1] if parts else None
    return base, cls

def main():
    var = variadics()
    names = sorted(var, key=len, reverse=True)
    callre = re.compile(r'\b(' + '|'.join(map(re.escape, names)) + r')\s*\(')
    rep = json.load(open('build/SLSP01/report.json'))['units']
    pcts = {u['name'][5:]: {f['name']: f.get('fuzzy_match_percent', 0) for f in u.get('functions', [])} for u in rep}
    for src in sorted(glob.glob('src/**/*.cpp', recursive=True) + glob.glob('src/**/*.c', recursive=True)):
        unit = re.sub(r'^src/|\.(cpp|c)$', '', src)
        raw = open(src, encoding='latin1').read()
        if not callre.search(raw):
            continue
        t = strip_comments(raw)
        orig = 'build/SLSP01/obj/%s.o' % unit
        O = symex.load(orig) if os.path.exists(orig) else {}
        index = {}
        for sym in O:
            b, c = demangle_base(sym)
            index.setdefault((b, c), []).append(sym)
            index.setdefault((b, None), []).append(sym)
        for fname, cls, a, b in functions(t):
            body = t[a:b]
            if cls and fname == cls:
                fname = '__ct'
            elif fname.startswith('~'):
                fname = '__dt'
            cnt = {}
            for m in callre.finditer(body):
                tgt = m.group(1)
                pre = body[max(0, m.start() - 2):m.start()]
                if pre.endswith('.') or pre.endswith('->') or re.search(r'\w$', body[max(0, m.start() - 1):m.start()]):
                    continue
                args, e = split_args(body, m.end() - 1)
                k = cnt.get(tgt, 0); cnt[tgt] = k + 1
                fi = var.get(tgt)
                line = t[:a + m.start()].count('\n') + 1
                fc = fmt_count(args[fi]) if fi is not None and fi < len(args) else None
                nvar = len(args) - (fi + 1) if fi is not None else None
                syms = index.get((fname, cls)) or (index.get((fname, None)) if cls is None or fname.startswith(('fn_', 'vf')) is False else None) or []
                if len(syms) != 1:
                    syms = [s for s in syms if cls is None or demangle_base(s)[1] == cls] or syms
                fresh = '-'; cr6 = '-'; flags = []
                pct = None
                if len(syms) >= 1:
                    F = O[syms[0]]
                    pct = pcts.get(unit, {}).get(syms[0])
                    calls = [c for c in F.calls if c.target.split('__')[0] == tgt or c.target == tgt]
                    if k < len(calls):
                        c = calls[k]
                        fr = [r for r in symex.ARGR if c.args[r][1]]
                        ff = [r for r in symex.ARGF if c.args[r][1]]
                        fresh = ','.join(fr + ff) or 'none'
                        cr6 = c.cr6 or '-'
                        hi = max([int(r[1:]) for r in fr] or [2])
                        if hi > 2 + len(args):
                            flags.append('REG')
                            flags.append('[' + ' '.join('%s=%s' % (r, c.args[r][0][:60]) for r in fr if int(r[1:]) > 2 + len(args)) + ']')
                        nflt = len(ff)
                        if cr6 == 'set' and fc is not None and fc[1] == 0:
                            flags.append('CR6')
                        if cr6 == 'clr' and fc is not None and fc[1] > 0:
                            flags.append('CR6')
                    else:
                        fresh = 'nocall'
                if fc is not None and nvar is not None and fc[0] != nvar:
                    flags.append('FMT')
                print('%s\t%s%s\t%s\t%s#%d\tline %d\tnargs %d\tfmt %s\torig %s\tcr6 %s\t%s\t%s' % (
                    unit, (cls + '::') if cls else '', fname, '%.2f' % pct if pct is not None else '?', tgt, k, line, len(args),
                    '%d/%df' % fc if fc else 'table', fresh, cr6, ' '.join(flags) or '-',
                    (args[fi][:50] if fi is not None and fi < len(args) else '')))

if __name__ == '__main__':
    main()
