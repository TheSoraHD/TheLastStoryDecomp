#!/usr/bin/env python3
"""presupuesto.py <unidad> <parte del nombre> [fuente.cpp]: cuenta exacta del presupuesto de inlining (docs/inlining.md, R3) de las
funciones cuyo nombre mangled contiene ese texto. O = tamano propio, S = tamano con todo metido en linea; Wii/1.3 deshace
la insercion entera si (S > 2000 y S > 4*O) o (S > 10000 y S > 1.25*O). D = S - 4*O: tiene que quedar <= 0 (o S <= 2000).
Lee los dos numeros con gdb en 0x55db3f de mwcceppc Wii/1.3 (el .o va a /tmp; no toca el arbol). (causas12, EST) MIT licence."""
import sys, os, subprocess, shlex, tempfile
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
GDB = r'''
import gdb, struct
for c in ('set pagination off', 'set confirm off', 'set follow-fork-mode child', 'set detach-on-fork on',
          'set print inferior-events off', 'set displaced-stepping off'): gdb.execute(c)
gdb.execute('starti', to_string=True); gdb.execute('hbreak *0x55db3f', to_string=True)
rd = lambda a, n: bytes(gdb.selected_inferior().read_memory(a, n)); u = lambda a: struct.unpack('<I', rd(a, 4))[0]
while 1:
    try: gdb.execute('continue', to_string=True); pc = int(gdb.parse_and_eval('$rip'))
    except gdb.error: break
    if pc != 0x55db3f: continue
    try:
        nm = u(u((int(gdb.parse_and_eval('$rsp')) & 0xffffffff) + 4) + 12) + 10; s = b''
        while len(s) < 200:
            c = rd(nm + len(s), 1)
            if c == b'\0': break
            s += c
    except Exception: continue
    print('TAM', int(gdb.parse_and_eval('$ebx')) & 0xffffffff, int(gdb.parse_and_eval('$edx')) & 0xffffffff, s.decode('latin1'))
'''
def medir(unit, src=None):
    "[(O, S, nombre)] de cada funcion con candidatas"
    o = 'build/SLSP01/src/%s.o' % unit
    c = subprocess.run(['ninja', '-t', 'commands', o], cwd=R, capture_output=True, text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    a = [y for y in shlex.split(c) if y != '-MMD' and not y.endswith('sjiswrap.exe')]
    d = tempfile.mkdtemp(prefix='presup_')
    a[a.index('-o') + 1] = d + '/x.o'
    sj = d + '/t'; subprocess.run([sys.executable, R + '/tools/decomp/mwregs/sjis.py', R, sj], capture_output=True)
    if src: open('%s/%s' % (sj, a[a.index('-c') + 1]), 'wb').write(open(src, 'rb').read())
    g = d + '/g.py'; open(g, 'w').write(GDB)
    r = subprocess.run(['timeout', '200', 'gdb', '-q', '-batch', '-x', g, '--args'] + a, cwd=sj, capture_output=True, text=True).stdout
    z = [(int(l.split()[1]), int(l.split()[2]), l.split(None, 3)[3]) for l in r.split('\n') if l.startswith('TAM')]
    if not z: sys.exit('sin medidas (error de compilacion?):\n' + r[-600:])
    subprocess.run(['rm', '-r', d]); return z
if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(__doc__)
    for O, S, n in medir(sys.argv[1], *sys.argv[3:4]):
        if sys.argv[2] in n:
            no = (S > 2000 and S > 4 * O) or (S > 10000 and S > 1.25 * O)
            print('O %d S %d D %d %s %s' % (O, S, S - 4 * O, 'NO MIETE NADA' if no else 'cabe', n))
