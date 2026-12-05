#!/usr/bin/env python3
# sdata2cmp.py <unit...>: (enlazar4-20261205) compares the .sdata2 of our object with the original split byte by
# byte (poolcheck.py only checks that each value exists): a swapped pair of constants still gives 100 % in objdiff
# (it compares labels, not values) but breaks the link. Prints the units whose pools differ, as words. MIT.
import sys,subprocess
from elftools.elf.elffile import ELFFile
def sec(p,n):
    try:
        with open(p,'rb') as f:
            s=ELFFile(f).get_section_by_name(n)
            return None if s is None else s.data()
    except FileNotFoundError: return None
for u in sys.argv[1:]:
    for n in ('.sdata2',):
        a=sec('build/SLSP01/obj/%s.o'%u,n); b=sec('build/SLSP01/src/%s.o'%u,n)
        if a is None or b is None: continue
        if a[:len(b)]!=b[:len(a)] or abs(len(a)-len(b))>8:
            w=lambda d:' '.join(d[i:i+4].hex() for i in range(0,len(d),4))
            print('%s %s\n  orig %s\n  ours %s'%(u,n,w(a)[:300],w(b)[:300]))
