#!/usr/bin/env python3
# estructscan.py <lista.tsv> <escaneo> [--refresh]
# Escaneos de estructura sobre una lista de funciones (unidad<TAB>simbolo<TAB>%...), p. ej. las de
# menos del 95 % (sesion estructura-20261206). Cachea el diff de objdiff por unidad en $OD (scratch/od).
#   bl     : destinos `bl` del original frente a los nuestros (alineados por LCS): nombres distintos
#            (tipo mal modelado: otra clase, anidada, const, __vc__, __as__, ctor copia), llamadas que
#            sobran o faltan (nivel de inline). Motivo en la ultima columna.
#   esp    : miembros especiales (__ct__ copia, __as__, __dt__) que el original llama y nosotros no
#            (inlineados o implicitos) o al reves.
#   forma  : numero de b / bc / bctr / blr y de instrucciones frente al original (bloque de mas o de menos,
#            switch frente a if, desenrollado).
#   tipos  : diferencias en mnemonicos que delatan el tipo de un dato (lbz/lha/lhz/lwz, stb/sth/stw, extsb/extsh,
#            clrlwi, lfd/stfd, frsp, xoris de la conversion con signo, cntlzw, fsel, stwbrx, mulhwu, divw/divwu).
# Izquierda de objdiff = original (target), derecha = nuestro .o.
import json, os, re, subprocess, sys
from difflib import SequenceMatcher
OD = os.environ.get('OD', '/home/claude/scratch/od')
os.makedirs(OD, exist_ok=True)
lista, scan = sys.argv[1], sys.argv[2]
refresh = '--refresh' in sys.argv
want = {}
for l in open(lista):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 3: want.setdefault(p[0], []).append((p[1], float(p[2])))

def load(u):
    fn = os.path.join(OD, u.replace('/', '__') + '.json')
    if refresh or not os.path.exists(fn):
        o = subprocess.run(['build/tools/objdiff-cli', 'diff', '-p', '.', '-u', 'main/' + u, '-o', '-', '--format', 'json-pretty'], capture_output=True, text=True).stdout
        open(fn, 'w').write(o)
    try: return json.load(open(fn))
    except Exception: return None

TYPEOPS = ('lbz', 'lha', 'lhz', 'lwz', 'stb', 'sth', 'stw', 'extsb', 'extsh', 'clrlwi', 'lfd', 'stfd', 'frsp',
           'xoris', 'cntlzw', 'fsel', 'stwbrx', 'sthbrx', 'mulhwu', 'mulhw', 'divw', 'divwu', 'srawi', 'srwi', 'fctiwz',
           'fmadds', 'fmsubs', 'fnmadds', 'fnmsubs', 'fmuls', 'fadds', 'fsubs', 'fneg', 'slw', 'andi', 'mfcr', 'neg', 'subfe', 'addze', 'adde', 'cror')
def ops(side, name):
    import collections
    for s in side['symbols']:
        if s['name'] == name and 'instructions' in s: break
    else: return None
    c = collections.Counter()
    for i in s['instructions']:
        ins = i.get('instruction')
        if ins and ins.get('parts'):
            m = ins['parts'][0].get('opcode', {}).get('mnemonic', '')
            c[m.rstrip('.').replace('lbzx', 'lbz').replace('lhzx', 'lhz').replace('lhax', 'lha').replace('lbzu', 'lbz').replace('lhzu', 'lhz')] += 1
    return c

def calls(side, name):
    S = side['symbols']
    for s in S:
        if s['name'] == name and 'instructions' in s: break
    else: return None, None
    bl = []; br = {'b': 0, 'bc': 0, 'bctr': 0, 'blr': 0, 'n': 0}
    for i in s['instructions']:
        ins = i.get('instruction')
        if not ins: continue
        br['n'] += 1
        m = ins['parts'][0].get('opcode', {}).get('mnemonic', '') if ins.get('parts') else ''
        if m == 'bl':
            t = ins['formatted'][3:].strip()
            bl.append(t)
        elif m in ('b',): br['b'] += 1
        elif m.startswith('b') and m not in ('bl', 'blr', 'bctr', 'bctrl', 'blrl'): br['bc'] += 1
        if m == 'bctr': br['bctr'] += 1
        if m == 'blr': br['blr'] += 1
    return bl, br

SPEC = re.compile(r'^__(ct|as|dt|vc|cl)__')
def kind(t):
    if t.startswith('fn_') or t.startswith('lbl_'): return 'anon'
    if SPEC.match(t): return 'spec'
    return 'named'

for u, fs in sorted(want.items()):
    d = load(u)
    if not d or 'right' not in d or 'left' not in d: print('%s\t-\t-\tsin diff' % u); continue
    for name, p in fs:
        if scan == 'tipos':
            oa = ops(d['left'], name); ob = ops(d['right'], name)
            if oa is None or ob is None: continue
            dif = ['%s%+d' % (k, ob[k] - oa[k]) for k in TYPEOPS if ob[k] != oa[k]]
            if dif: print('%s\t%s\t%.2f\t%s' % (u, name, p, ' '.join(dif)))
            continue
        a, ba = calls(d['left'], name); b, bb = calls(d['right'], name)
        if a is None or b is None: continue
        if scan == 'forma':
            dif = {k: bb[k] - ba[k] for k in ba}
            if any(dif[k] for k in ('b', 'bc', 'bctr', 'blr')):
                print('%s\t%s\t%.2f\tn %d/%d b %+d bc %+d bctr %+d blr %+d' % (u, name, p, ba['n'], bb['n'], dif['b'], dif['bc'], dif['bctr'], dif['blr']))
            continue
        sm = SequenceMatcher(None, a, b, autojunk=False)
        out = []
        for op, i1, i2, j1, j2 in sm.get_opcodes():
            if op == 'equal': continue
            A = a[i1:i2]; B = b[j1:j2]
            if scan == 'bl':
                if op == 'replace' and len(A) == len(B):
                    for x, y in zip(A, B):
                        if kind(x) == 'anon' and kind(y) != 'anon': out.append('NOMBRE %s=%s' % (x, y))
                        elif kind(x) != 'anon' and kind(y) == 'anon': out.append('NOMBRE %s=%s' % (x, y))
                        else: out.append('TIPO %s|%s' % (x, y))
                else:
                    for x in A: out.append('FALTA %s' % x)
                    for y in B: out.append('SOBRA %s' % y)
            elif scan == 'esp':
                for x in A:
                    if kind(x) == 'spec' and x not in b: out.append('orig-llama %s' % x)
                for y in B:
                    if kind(y) == 'spec' and y not in a: out.append('nuestro-llama %s' % y)
        if out:
            print('%s\t%s\t%.2f\tbl %d/%d\t%s' % (u, name, p, len(a), len(b), ' ; '.join(out[:6])))
