#!/usr/bin/env python3
"""etiquetas.py [--dry]: gives the compiler labels of symbols.txt (@N, name$N) the numbers of the current build.

The numbers change with any edit of a source or a header; the .dol does not, but report.json pairs the data by name and
would show functions below 100 %. Reads the addresses from build/SLSP01/main.elf, so it needs a build with main.dol: OK.
Then build again (one dtk split)."""
import re, struct, sys

b = open('build/SLSP01/main.elf', 'rb').read()
off = struct.unpack('>I', b[32:36])[0]
n = struct.unpack('>H', b[48:50])[0]
S = [struct.unpack('>10I', b[off + i * 40:off + i * 40 + 40]) for i in range(n)]
at = {}
for s in S:
    if s[1] != 2:
        continue
    st = S[s[6]][4]
    for k in range(s[5] // 16):
        a, v, z, inf, _, sh = struct.unpack('>IIIBBH', b[s[4] + k * 16:s[4] + k * 16 + 16])
        t = b[st + a:b.index(b'\0', st + a)].decode('latin1')
        if sh and re.fullmatch(r'@\d+|[\w@]+\$\d+\w*|@\w+\$\d+\w*', t):
            at.setdefault(v, set()).add(t)
f = 'config/SLSP01/symbols.txt'
L = open(f).read().split('\n')
c = 0
base = lambda t: re.sub(r'\d+', '#', t)
for i, l in enumerate(L):
    m = re.match(r'(@\d+|\S+\$\d+\S*) = \.\w+:0x([0-9A-F]+);', l)
    if not m:
        continue
    v = [t for t in at.get(int(m[2], 16), ()) if base(t) == base(m[1])]
    if len(v) == 1 and v[0] != m[1]:
        L[i] = v[0] + l[len(m[1]):]
        c += 1
if '--dry' not in sys.argv:
    open(f, 'w').write('\n'.join(L))
print('etiquetas cambiadas:', c)
