#!/usr/bin/env python3
"""sigarity.py: declared signatures shorter than what the original function reads (auditoria-20261212). MIT licence.

A call can be at 100 % while our declaration of the callee has fewer parameters than the real function: the
argument register then holds whatever the caller left there (on the Wii the same value by luck, on the PC
garbage). For every mangled function name of our objects (CodeWarrior mangling: parameter types after `F`),
counts the integer and float parameters (+ `this` for methods: a name with a class), and compares them with the
argument registers that the original function reads before writing (symex.py, with the registers it passes on
untouched to callees that read them). Prints:  name  declared rN/fN  read rN/fN  unit
"""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')))
import symex
import args as A

def parse_type(s, i):
    """returns (kind 'i'/'f'/'v'/'?', next index)"""
    while i < len(s) and s[i] in 'CVUS':
        i += 1
    if i >= len(s):
        return '?', i
    c = s[i]
    if c in 'PR':
        k, j = parse_type(s, i + 1)
        return 'i', j
    if c in 'fd':
        return 'f', i + 1
    if c == 'v':
        return 'v', i + 1
    if c in 'icslxbwe':
        return 'i' if c != 'e' else 'e', i + 1
    if c == 'Q':
        n = int(s[i + 1]); j = i + 2
        for _ in range(n):
            m = re.match(r'\d+', s[j:]); L = int(m.group(0)); j += len(m.group(0)) + L
        return 's', j
    if c.isdigit():
        m = re.match(r'\d+', s[i:]); L = int(m.group(0))
        return 's', i + len(m.group(0)) + L
    if c == 'F':  # function type: params then _ret
        j = i + 1
        while j < len(s) and s[j] != '_':
            k, j = parse_type(s, j)
        k, j = parse_type(s, j + 1)
        return 'i', j
    if c == 'A':
        m = re.match(r'A(\d+)_', s[i:]); j = i + len(m.group(0))
        return parse_type(s, j)
    if c == 'M':
        k, j = parse_type(s, i + 1)
        return parse_type(s, j)
    return '?', len(s)

def sig(name):
    m = re.match(r'^(.+?)__(.*)$', name)
    if not m or '<' in m.group(1) and False:
        return None
    rest = m.group(2)
    member = False
    # class part
    if rest[:1].isdigit():
        mm = re.match(r'\d+', rest); L = int(mm.group(0)); rest = rest[len(mm.group(0)) + L:]; member = True
    elif rest[:1] == 'Q':
        n = int(rest[1]); j = 2
        for _ in range(n):
            mm = re.match(r'\d+', rest[j:]); L = int(mm.group(0)); j += len(mm.group(0)) + L
        rest = rest[j:]; member = True
    if rest[:1] == 'C':
        rest = rest[1:]
    if rest[:1] != 'F':
        return None
    s = rest[1:]
    i = 0; ni = 1 if member else 0; nf = 0; struct_ret = False
    while i < len(s):
        if s[i] == '_':
            break
        k, i = parse_type(s, i)
        if k == '?':
            return None
        if k == 'e':
            return None  # variadic
        if k == 'v':
            continue
        if k == 'f':
            nf += 1
        else:
            ni += 1
    return ni, nf

def main():
    A.build_global()
    seen = set()
    for n, ours, orig, pct in symex.units():
        try:
            U = symex.load(ours)
        except Exception:
            continue
        names = set(U)
        for F in U.values():
            for c in F.calls:
                names.add(c.target)
        for name in names:
            if name in seen or '__' not in name or name.startswith(('__ct', '__dt', '__nw', '__dl', '__as')) and False:
                continue
            seen.add(name)
            s = sig(name)
            if s is None:
                continue
            ar = A.arity(name)
            if ar is None:
                continue
            regs = set(A.reg_of(t) for t in ar)
            ri = max([int(r[1:]) for r in regs if r[0] == 'r'] or [2])
            rf = max([int(r[1:]) for r in regs if r[0] == 'f'] or [0])
            ni, nf = s
            # a struct returned by value takes r3 (hidden pointer); allow one more integer register
            if ri > 2 + ni + 1 or rf > nf:
                print('%s\tdeclared r%d/f%d\tread r%d/f%d\t%s' % (name, 2 + ni, nf, ri, rf, n))

if __name__ == '__main__':
    main()
