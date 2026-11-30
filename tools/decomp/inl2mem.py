#!/usr/bin/env python3
# inl2mem.py: turns a `[extern "C"] inline R fn(C* x) { body }` helper (one-argument getter copied in several
# .cpp files, often a weak copy with its own address) into an inline member of C in its header.
#   inl2mem.py --header include/x.h --anchor 'text after which the member goes' fn_A [fn_B ...]
# Removes every definition and declaration of fn in src/include, adds `R fn() { body }` (x-> -> this->,
# x. -> this->) after --anchor and rewrites the calls (fn(p) -> p->fn(), fn(&x) -> x.fn()).
# --ret T: the copies differ only in the return type (views); the member returns T.
# Only for functions whose only parameter is the object; checks that every copy has the same body.
import re, sys, glob, os
sys.path.insert(0, os.path.dirname(__file__))
from tomember import rewrite_calls

def find_defs(s, name):
    pat = re.compile(r'^(?:extern "C" )?(?:static )?inline ([^\n(]*?)\b' + name +
                     r'\(([^()]*)\)\s*\{\n(.*?)\n\}\n', re.M | re.S)
    return list(pat.finditer(s))

def main():
    a = sys.argv[1:]
    hdr = a[a.index('--header') + 1]
    anchor = a[a.index('--anchor') + 1].encode().decode('unicode_escape')
    force_ret = a[a.index('--ret') + 1] if '--ret' in a else None  # copies that differ only in the return type
    names = [x for i, x in enumerate(a) if not x.startswith('--') and a[i - 1] not in ('--header', '--anchor', '--ret')]
    files = glob.glob('src/**/*.cpp', recursive=True) + glob.glob('src/**/*.c', recursive=True) + \
        glob.glob('include/**/*.h', recursive=True)
    texts = {f: open(f, encoding='utf-8', errors='surrogateescape').read() for f in files}
    members = []
    for name in names:
        bodies = set()
        ret = None
        for f, s in texts.items():
            for m in find_defs(s, name):
                ret = force_ret or m.group(1).strip()
                params = m.group(2).strip()
                pm = re.match(r'^(?:const )?[\w:]+\s*\*\s*(\w+)$', params)
                if not pm:
                    print('params?', f, name, params); return 1
                x = pm.group(1)
                body = re.sub(r'\b' + x + r'\b', 'this', m.group(3))
                bodies.add((ret, body.strip(), params.startswith('const ')))
        if len(bodies) != 1:
            print('bodies differ or none', name, bodies); return 1
        ret, body, const = bodies.pop()
        if '\n' in body:
            members.append('    %s %s()%s {\n    %s\n    }\n' % (ret, name, ' const' if const else '',
                                                             body.replace('\n', '\n    ')))
        else:
            members.append('    %s %s()%s { %s }\n' % (ret, name, ' const' if const else '', body))
        for f in texts:
            s = texts[f]
            for m in reversed(find_defs(s, name)):
                s = s[:m.start()] + s[m.end():]
            s = re.sub(r'^(?:extern "C" )?(?!\s)(?!return)[^\n;{}()=]*\b' + name + r'\([^()]*\);[^\n]*\n', '', s, flags=re.M)
            s = rewrite_calls(s, name)
            texts[f] = s
    h = texts[hdr]
    if h.count(anchor) != 1:
        print('anchor?', h.count(anchor)); return 1
    texts[hdr] = h.replace(anchor, anchor + ''.join(members), 1)
    for f, s in texts.items():
        old = open(f, encoding='utf-8', errors='surrogateescape').read()
        if s != old:
            open(f, 'w', encoding='utf-8', errors='surrogateescape').write(s)
            print('changed', f)

if __name__ == '__main__':
    sys.exit(main())
