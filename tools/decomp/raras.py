#!/usr/bin/env python3
"""raras.py [--lista] [--nivel N] [--md] [--marca] [path...]: counts the odd forms of the source (the ones that are there
only because of the compiler, with a `// codegen:` comment) per level, and lists them.

Levels, from bad to acceptable:
  5  asm, #pragma, goto, volatile, hand-made shifts
  4  local or value nobody reads, value in a struct of one field, enum that stops a propagation, empty assert,
     specialization, dead function kept for a string or a constant
  3  inline of a single function, noinline
  2  local with a name, const, order of declarations, accessor used by several functions
The level comes from the text of the comment and from the code under it (up to 6 lines).
  --lista   one line per form (file:line, level, comment)          --nivel N   only that level
  --md      the table of docs/formas-aprobadas.md on stdout
  --marca   turns `// inferred:` into `// codegen:` where the comment only talks about the code of the compiler
            (review the result: it also marks the dead code and dead functions that rule 3 of CLAUDE.md leaves as inferred)
"""
import collections, os, re, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))

CG = re.compile(r"""
    \bregisters?\b(?!\ (the|a|an|its|every|each|it|them|all|both|with|this|one|and\ \w+s\ the)\b) | \br[0-9]{1,2}\b | \bf(1[4-9]|2\d|3[01])\b
  | \bschedul | \binlin\w*\ (budget|level|depth|threshold) | \blevels?\ of\ inlin | (one|two|extra)\ inlin\w*\ level
  | never\ read | nobody\ reads | removed\ by\ the\ linker | linker\ (removes|drops|removed|dropped|takes) | nothing\ calls
  | \b(constant|string|literal|file|float|the)\ pool\b | @stringBase0 | \.sdata2?\b.*\border | in\ the\ pool
  | one\ field | dead\ (store|value|copy|code|func|assign|local|load|test|call) | autoinline | auto-inline | noinline
  | \bstack\ (slot|order|hole|layout|copy|size|frame) | (on|in|of|from)\ the\ stack | stack\ of\ the\ original
  | not\ propagat | propagat\w*\ (the|its|it|them) | operand\ order | order\ of\ the\ (load|store|operand|cop)
  | \breloads?\b | (reads|loads|read|loaded)\ (it|them|\w+)?\ ?(again|twice) | out\ of\ line | MWCC | \bthe\ compiler | \bcodegen\b
  | with\ (a\ )?bl\b | assertions?\ compiled\ out | release\ asserts? | \bemits?\b | 0x8[0-9A-F]{7}.*\b(li|lwz|stw|mr|addi|cmpwi|lfs|stfs|bl|fmr)\b
""", re.X | re.I)

L5 = re.compile(r'\b(goto|volatile|asm)\b|#pragma|\bshift')
L4 = re.compile(r'never read|nobody reads|not read|one field|enum\b|dead (store|value|copy|code|func|assign|local|load|test|call)|assert|'
                r'speciali[sz]|removed by the linker|linker (removes|drops|removed|dropped|takes)|nothing calls|no calls', re.I)
L4C = re.compile(r'^\s*(template\s*<\s*>|\(\(void\)0\);)')
L3 = re.compile(r'^\s*(static )?inline |__declspec\(noinline\)|^\s*#define ')
L3T = re.compile(r'\binlin|out of line|\blevel\b', re.I)


def files(paths):
    for p in paths:
        p = os.path.join(ROOT, p)
        if os.path.isfile(p):
            yield p
        for r, d, fs in os.walk(p):
            d.sort()
            for f in sorted(fs):
                if f.endswith(('.cpp', '.h', '.c')):
                    yield os.path.join(r, f)


def blocks(L):
    """(first line, last line + 1, own) of each run of // comments"""
    i = 0
    while i < len(L):
        if re.match(r'\s*//', L[i]):
            j = i
            while j < len(L) and re.match(r'\s*//', L[j]):
                j += 1
            yield i, j, True
            i = j
        else:
            if '//' in L[i]:
                yield i, i + 1, False
            i += 1


def level(text, code):
    if any(re.search(r'\b(goto|volatile|asm)\b|^\s*#pragma', c.split('//')[0]) for c in code[:3]) or L5.search(text) and 'shift' in text:
        return 5
    if L4.search(text) or code and L4C.match(code[0]):
        return 4
    if code and L3.search(code[0]) or L3T.search(text):
        return 3
    return 2


def forms(path):
    L = open(path, encoding='latin1', newline='').read().split('\n')
    for a, b, own in blocks(L):
        text = ' '.join(re.sub(r'^.*?//\s?', '', x, count=1).strip() for x in L[a:b])
        if 'codegen:' not in text:
            continue
        code = L[b:b + 6] if own else L[a:a + 1]
        for t in re.split(r'(?=\b(?:codegen|inferred):)', text):
            if t.startswith('codegen:'):
                yield a + 1, level(t, code), t[8:].strip(), next((c.strip() for c in code if c.strip()), '')


def mark(path):
    s = open(path, encoding='latin1', newline='').read()
    L = s.split('\n')
    n = 0
    for a, b, own in blocks(L):
        pos = [(i, m.start()) for i in range(a, b) for m in re.finditer(r'\binferred:', L[i]) if '//' in L[i][:m.start()]]
        for k in range(len(pos) - 1, -1, -1):
            (i, c), (j, d) = pos[k], pos[k + 1] if k + 1 < len(pos) else (b - 1, None)
            t = L[i][c:d] if i == j else ' '.join([L[i][c:]] + L[i + 1:j] + [L[j][:d]])
            t = re.sub(r'\s*//\s*', ' ', t)
            if CG.search(t):
                L[i] = L[i][:c] + 'codegen:' + L[i][c + 9:]
                n += 1
    if n:
        open(path, 'w', encoding='latin1', newline='').write('\n'.join(L))
    return n


def main():
    a = sys.argv[1:]
    opt = {x for x in a if x.startswith('--')}
    lv = int(a.pop(a.index('--nivel') + 1)) if '--nivel' in a else None
    paths = [x for x in a if not x.startswith('--')] or ['src', 'include']
    if '--marca' in opt:
        print('marcadas:', sum(mark(p) for p in files(paths)))
        return
    c, u = collections.Counter(), collections.defaultdict(list)
    for p in files(paths):
        r = os.path.relpath(p, ROOT)
        for ln, l, t, code in forms(p):
            c[l] += 1
            if lv in (None, l):
                u[r].append((ln, l, t, code))
    if '--md' in opt:
        print('| Fichero | 5 | 4 | 3 | 2 |\n|---|---|---|---|---|')
        for r in sorted(u):
            k = collections.Counter(x[1] for x in u[r])
            print('| `%s` | %s |' % (r, ' | '.join(str(k[i] or '') for i in (5, 4, 3, 2))))
        print('\n### Escalones 5 y 4, una a una\n')
        for r in sorted(u):
            for ln, l, t, code in u[r]:
                if l > 3:
                    print('- `%s` (%d): %s' % (r, l, t[:200] + ('...' if len(t) > 200 else '')))
        return
    if '--lista' in opt or lv:
        for r in sorted(u):
            for ln, l, t, code in u[r]:
                print('%s:%d [%d] %s || %s' % (r, ln, l, t[:220], code[:90]))
    print('formas codegen por escalon:', ', '.join('%d: %d' % (k, c[k]) for k in (5, 4, 3, 2)), '| total', sum(c.values()))


if __name__ == '__main__':
    main()
