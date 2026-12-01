#!/usr/bin/env python3
# tomember.py: turns extern "C" (or plain C++) functions with a `self` pointer into members of their class.
#   tomember.py --def src/x.cpp --header include/x.h --anchor 'text after which the declarations go'
#               --include 'atn/x.h' [--self self] fn_A fn_B ...
# Rewrites the definitions (extern "C" R fn(C* self, args) -> R C::fn(args)), the calls in every
# src/include file (fn(&x, ...) -> x.fn(...), fn(p, ...) -> (p)->fn(...)), drops the extern "C"
# declarations and adds the member declarations (without parameter names) after --anchor.
# The mangled names for symbols.txt: tomember.py --syms build/SLSP01/src/x.o fn_A ... (after the build).
import re, sys, glob, subprocess

def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([':
            depth += 1
        elif ch in ')]':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out

def strip_name(a):
    m = re.match(r'^(.*?[\s\*&])([A-Za-z_]\w*)(\s*\[[^\]]*\])?$', a)
    if m and m.group(1).strip() and m.group(2) not in ('int', 'float', 'char', 'long', 'short', 'unsigned', 'double', 'bool'):
        return (m.group(1) + (m.group(3) or '')).strip()
    return a

def sub_code(pat, rep, s):
    # re.sub outside string and character literals (a `self` named texture must not touch ".texture")
    parts = re.split(r'("(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\')', s)
    return ''.join(p if i % 2 else re.sub(pat, rep, p) for i, p in enumerate(parts))

def call_end(s, i):
    # i: index just after '(' ; returns index of matching ')'
    depth = 1
    while depth:
        if s[i] in '([':
            depth += 1
        elif s[i] in ')]':
            depth -= 1
        i += 1
    return i - 1

def rewrite_calls(s, name, selfname=None):
    out, pos = '', 0
    for m in re.finditer(r'(?<![\w.>:])' + name + r'\(', s):
        if m.start() < pos:
            continue
        start = m.end()
        end = call_end(s, start)
        args = split_args(s[start:end])
        if not args:
            continue
        first, rest = args[0], args[1:]
        if first == 'this':
            new = name + '(' + ', '.join(rest) + ')'
        elif first.startswith('&') and re.match(r'^&[\w.\->\[\]() ]+$', first) and '(' not in first[1:2]:
            new = first[1:].strip() + '.' + name + '(' + ', '.join(rest) + ')'
        else:
            new = '(' + first + ')->' + name + '(' + ', '.join(rest) + ')'
            if re.match(r'^[\w]+(->\w+|\.\w+)*$', first):
                new = first + '->' + name + '(' + ', '.join(rest) + ')'
        out += s[pos:m.start()] + new
        pos = end + 1
    return out + s[pos:]

def main():
    a = sys.argv[1:]
    if a[0] == '--syms':
        obj = a[1]
        nm = subprocess.run(['nm', obj], capture_output=True, text=True).stdout
        p = 'config/SLSP01/symbols.txt'; t = open(p).read()
        for n in a[2:]:
            ms = re.findall(r' [TtWw] (' + n + r'__\S+)', nm)
            if len(ms) != 1:
                print('?', n, ms); continue
            if (n + ' = ') in t:
                t = t.replace(n + ' = ', ms[0] + ' = ', 1); print(n, '->', ms[0])
        open(p, 'w').write(t)
        return
    opts = {'--self': 'self'}
    funcs = []
    i = 0
    while i < len(a):
        if a[i].startswith('--'):
            opts[a[i]] = a[i + 1]; i += 2
        else:
            funcs.append(a[i]); i += 1
    selfn = opts['--self']
    d = open(opts['--def']).read()
    decls = []
    for n in funcs:
        m = re.search(r'^(?:extern "C" )?((?:__declspec\(noinline\) )?(?!return\b)[A-Za-z_][^\n(;=]*?)\b' + n + r'\(\s*(const )?([\w:]+)\* ' + selfn + r'\b\s*,?', d, re.M)
        if not m:
            sys.exit('no definition for ' + n)
        ret, const, cls = m.group(1).strip(), m.group(2), m.group(3)
        # `__declspec(noinline) inline` weak copies: the definition keeps it, the declaration in the class does not
        dret = re.sub(r'^__declspec\(noinline\) (inline )?', '', ret)
        # the definition is the occurrence followed by '{'
        defs = [x for x in re.finditer(r'^(?:extern "C" )?' + re.escape(ret) + r' ' + n + r'\(', d, re.M)]
        dm = None
        for x in defs:
            e = call_end(d, x.end())
            if d[e + 1:e + 4].strip().startswith('{'):
                dm = (x, e)
        if dm is None:
            sys.exit('no body for ' + n)
        x, e = dm
        args = split_args(d[x.end():e])[1:]
        newsig = ret + ' ' + cls + '::' + n + '(' + ', '.join(args) + ')' + (' const' if const else '')
        bstart = d.index('{', e)
        bend = call_end(d.replace('{', '(').replace('}', ')'), bstart + 1)
        body = d[bstart:bend + 1]
        body = sub_code(r'\b' + selfn + r'->', 'this->', body)
        body = sub_code(r'\b' + selfn + r'\b', 'this', body)
        d = d[:x.start()] + newsig + ' ' + body + d[bend + 1:]
        decls.append('    ' + dret + ' ' + n + '(' + ', '.join(strip_name(y) for y in args) + ')' + (' const' if const else '') + ';')
        # drop forward declarations in the file
        d = re.sub(r'^(?:extern "C" )?(?!return\b)[A-Za-z_][^\n;{=]*\b' + n + r'\([^;{]*\);[^\n]*\n', '', d, flags=re.M)
    for n in funcs:
        d = rewrite_calls(d, n, selfn)
    open(opts['--def'], 'w').write(d)
    h = open(opts['--header']).read()
    for n in funcs:
        h = re.sub(r'^(?:extern "C" )?(?!return\b)[A-Za-z_][^\n;{=]*\b' + n + r'\([^;{]*\);[^\n]*\n', '', h, flags=re.M)
        h = rewrite_calls(h, n)
    assert opts['--anchor'] in h, 'anchor'
    h = h.replace(opts['--anchor'], opts['--anchor'] + '\n'.join(decls) + '\n', 1)
    open(opts['--header'], 'w').write(h)
    for f in glob.glob('src/**/*.cpp', recursive=True) + glob.glob('include/**/*.h', recursive=True):
        if f in (opts['--def'], opts['--header']):
            continue
        s = open(f, errors='ignore').read()
        if not any(re.search(r'\b' + n + r'\(', s) for n in funcs):
            continue
        o = s
        for n in funcs:
            s = re.sub(r'^(?:extern "C" )?(?!return\b)[A-Za-z_][^\n;{=]*\b' + n + r'\([^;{]*\);[^\n]*\n', '', s, flags=re.M)
            s = rewrite_calls(s, n)
        if s != o:
            if '--include' in opts and ('"' + opts['--include'] + '"') not in s:
                s = re.sub(r'^(#include [^\n]*\n)', r'\1#include "' + opts['--include'] + '"\n', s, count=1, flags=re.M)
            open(f, 'w').write(s); print('callers:', f)
    print('\n'.join(decls))

if __name__ == '__main__':
    main()
