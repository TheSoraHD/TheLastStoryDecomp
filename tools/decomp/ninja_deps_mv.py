#!/usr/bin/env python3
"""ninja_deps_mv.py <copia> <ruta vieja> <ruta nueva>: cambia las rutas absolutas de <copia>/.ninja_deps (formato 3 y 4 de ninja), para
que una copia del arbol compilado no recompile. Sin argumentos de mas: la ruta vieja se cambia solo como prefijo."""
import sys, struct
w, o, n = sys.argv[1], sys.argv[2].encode(), sys.argv[3].encode()
p = w + '/.ninja_deps'; d = open(p, 'rb').read()
i = d.index(b'\n') + 1; r = [d[:i + 4]]; assert struct.unpack('<i', d[i:i+4])[0] in (3, 4); i += 4; k = 0
while i + 4 <= len(d):
    z, = struct.unpack('<I', d[i:i+4]); b = d[i+4:i+4+(z & 0x7fffffff)]; i += 4 + len(b)
    if not z >> 31:
        s, c = b[:-4].rstrip(b'\0'), b[-4:]
        if s.startswith(o): s = n + s[len(o):]; k += 1
        b = s + b'\0' * (-len(s) % 4) + c
        z = len(b)
    r.append(struct.pack('<I', z) + b)
open(p, 'wb').write(b''.join(r)); print('rutas cambiadas', k)
