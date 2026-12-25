#!/usr/bin/env python3
"""linkwhy.py [-j] <unidad...>: por que no enlaza una unidad. Enlaza con linktest.py -a (en /tmp, sin tocar el arbol) y compara el
main.elf de prueba con symbols.txt: por seccion, el primer simbolo que cambia de sitio y los que sobran, faltan o cambian de
tamano dentro del tramo de la unidad (splits.txt). -j: una linea por unidad, separada por tabuladores. MIT licence."""
import sys, os, re, subprocess, struct, collections
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); os.chdir(R)
units = [a for a in sys.argv[1:] if a[0] != '-']; J = '-j' in sys.argv; tag = os.environ.get('LT', 'lw')
orig = {}; byad = collections.defaultdict(list)
for l in open('config/SLSP01/symbols.txt'):
    m = re.match(r'(\S+) = (\S+):0x([0-9A-F]+);.*?type:(\w+)(?:.*?size:0x([0-9A-F]+))?', l)
    if m and m.group(4) != 'label': byad[m.group(2)].append((int(m.group(3), 16), int(m.group(5) or '0', 16), m.group(1)))
for s in byad: byad[s].sort()
sp = {}; cur = None
for l in open('config/SLSP01/splits.txt'):
    if re.match(r'^\S.*:\s*$', l): cur = re.sub(r'\.(cpp|c|cp|s|cc)$', '', l.strip()[:-1]); sp[cur] = []
    else:
        m = re.match(r'\s+(\S+)\s+start:0x(\w+)\s+end:0x(\w+)', l)
        if m and cur: sp[cur].append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
def elf(p):
    d = open(p, 'rb').read(); so = struct.unpack('>I', d[32:36])[0]; n = struct.unpack('>H', d[48:50])[0]; si = struct.unpack('>H', d[50:52])[0]
    S = [struct.unpack('>10I', d[so + 40 * i:so + 40 * i + 40]) for i in range(n)]
    st = lambda o, a: d[o + a:d.index(b'\0', o + a)].decode('latin1')
    nm = [st(S[si][4], s[0]) for s in S]; out = collections.defaultdict(list)
    for s in S:
        if s[1] == 2:
            for k in range(s[5] // 16):
                a, v, z, inf, _, sh = struct.unpack('>IIIBBH', d[s[4] + 16 * k:s[4] + 16 * k + 16])
                if inf & 15 in (1, 2) and 0 < sh < n: out[nm[sh]].append((v, z, st(S[s[6]][4], a)))
    for s in out: out[s].sort()
    return out
anon = lambda s: '@' if re.match(r'@\d|lbl_|@LOCAL|\.\.\.|@stringBase|jumptable', s) else re.sub(r'\$\d+', '$', s)
for u in units:
    r = subprocess.run([sys.executable, 'tools/decomp/linktest.py', '-a', u], capture_output=True, text=True, env=dict(os.environ, LT=tag)); t = r.stdout
    if 'DIFFBYTES' not in t:
        print(u + '\t' + ' '.join(t.split())[:300]); continue
    E = elf('/tmp/%s.elf' % tag); res = []
    for sec, a, b in sp.get(u, []):
        o = [x for x in byad[sec] if a <= x[0] < b and x[1]]
        nx = [x for x in byad[sec] if x[0] >= b and x[1] and not x[2].startswith('@')][:1]; pv = [x for x in byad[sec] if x[0] < a]
        e = E.get(sec, []); end = b
        if nx:
            c = [x for x in e if x[2] == nx[0][2]]
            if len(c) == 1: end = c[0][0] - (nx[0][0] - b)
        # la seccion puede empezar en otro sitio si crece una anterior: el tramo se busca por el simbolo previo
        d0 = 0
        for x in reversed(pv[-40:]):
            c = [y for y in e if y[2] == x[2]]
            if len(c) == 1: d0 = c[0][0] - x[0]; break
        n = [x for x in e if a + d0 <= x[0] < max(end, a + d0) and x[1]]
        sz = (lambda k: k) if sec == '.text' else (lambda k: 0)  # symbols.txt cuenta el relleno en los datos
        dz = (end - a - d0) - (b - a)
        co = collections.Counter((anon(x[2]), sz(x[1])) for x in o); cn = collections.Counter((anon(x[2]), sz(x[1])) for x in n)
        so = [k for k in (cn - co).elements() if k[0] != '@']; fa = [k for k in (co - cn).elements() if k[0] != '@']
        first = next((('%s@%X' % (y[2], y[0])) for x, y in zip(n, o) if (anon(x[2]), x[0] - d0) != (anon(y[2]), y[0])), None)
        ao = [x[1] for x in o if anon(x[2]) == '@']; an = [x[1] for x in n if anon(x[2]) == '@']
        if dz or so or fa or first or len(ao) != len(an):
            kind = 'tamano%+d' % dz if dz else ('orden' if not so and not fa else 'simbolos')
            res.append('%s:%s sobran=%s faltan=%s primero=%s' % (sec, kind, ','.join('%s(%X)' % (k[0][:70], k[1]) for k in so[:4]) or '-', ','.join('%s(%X)' % (k[0][:70], k[1]) for k in fa[:4]) or '-', (first or '-')[:90]))
    n = re.search(r'DIFFBYTES (\d+)', t).group(1)
    if J: print('%s\t%s\t%s' % (u, n, ' | '.join(res) or 'solo bytes'), flush=True)
    else: print('## %s (%s bytes)' % (u, n)); [print('  ', x) for x in res or ['solo bytes']]
