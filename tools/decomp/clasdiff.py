#!/usr/bin/env python3
"""clasdiff.py [--min 1] [--max-est 9999] [--top 14] [--queues] [--json salida.json]
Clasifica TODAS las funciones por debajo del 100 % por la causa real de la diferencia y las reparte en colas.
  raw = instrucciones distintas (contenido de las relocalizaciones, como valscore.py --objdump)
  est = las que siguen distintas al igualar numeros de registro, huecos de pila y destinos de salto
        (0 = solo registros/pila; 1-10 = un fallo localizado aunque raw sea 300; >40 = estructura)
  V en causa = entre lo distinto hay copias del asignador de std::vector (push_back / realloc en linea)
  doc = veces que la direccion (o el nombre, si lo tiene) sale en docs/*.md (0 = nadie la ha trabajado); B = sale en mwcc-blockers.md
  fam = grupo de funciones pendientes con los mismos mnemonicos: una forma las cierra todas
  falta = funciones por debajo del 100 % en la unidad
Usa objdump -M 750cl (sin el, las paired-single salen como VSX y ensucian la cuenta). ~2 min con 2 nucleos.
Solo lee: necesita el build hecho. El orden es una heuristica: bytes / (est + raw/25 + 2)."""
import sys, os, re, json, difflib, collections, subprocess, glob
from multiprocessing import Pool
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
os.chdir(ROOT); sys.path.insert(0, 'tools/decomp')
import valscore as V
REG = re.compile(r'\b[rf](?:[0-9]|[12][0-9]|3[01])\b|\bcr[0-7]\b')
COLAS = [  # (cola, nombre, patron); gana la primera que case
 ('A', 'Vestuario y ordenaciones de plantilla', r'game/(CosEdit|NewCampPartsItem|Costume)'),
 ('B', 'Eventos: parser y secuencias', r'Event/(EventParser|Sequence|Channel|Cut|Section|Label|Node|Path)'),
 ('C', 'Eventos: gestor y acciones', r'Event/'),
 ('D', 'CharaTask y CharaStatus', r'game/(CharaTask|CharaStatus)'),
 ('E', 'Batalla', r'game/(Battle|TacView|DamageCalc|Bullet)'),
 ('F', 'GameTask, GameUI y GameScene', r'game/(GameTask|GameUI|GameScene|MiniMapTask|PopupTask|GameVoice)'),
 ('G', 'Scripts, IA de equipo y rutas', r'(game/(GameEventScript|TeamAI|RouteWalker|AiTarget|ChaserGuard|ReplayBuffer|Crowd|Npc|Np)|AI/)'),
 ('H', 'Enemigos Em2xx', r'game/(Em2|em2)'),
 ('I', 'Enemigos Em0xx, Em1xx, Em3xx y Em4xx', r'game/([Ee]m\d)'),
 ('J', 'Jefes: Quark, Tasha, Last Cocoon y demas', r'game/(Enemy|LastCocoon|Quadruped|SpecialEnemy|SpiderBase)'),
 ('K', 'Motor: modelo, dibujo y colisiones', r'atn/(Model|Graphics|Draw|Material|Shader|Render|Layer|Colli|atn_colli|LH_|Motion|Geometry|Map|Light|Font)'),
 ('N', 'Red y multijugador', r'(MP/|atn/(PacketPack|Net|PPDATAU))'),
 ('L', 'Motor: efectos, texto y resto', r'atn/'),
 ('O', 'Camara y mapa', r'game/(GameCamera|FinishCamera|Map|Town|PathChara|EnvSe|Song)'),
 ('P', 'Controles de personaje', r'chr/'),
 ('Q', 'Gimmicks', r'(gmk/|RecycleBuffer)'),
 ('R', 'Menus, tiendas y campamento', r'game/(NewCamp|Shop|Item|NewTitle|Menu|Library|Option|Camp|Skill|Drop|Select)'),
 ('S', 'Resto del juego y db', r'(game/|db/|msc/)'),
 ('T', 'Librerias (solo si sobra tiempo)', r'')]
def cola(u):
    return next(c for c, _, p in COLAS if re.match(p, u))
def cnt(x, y):
    return sum(max(i2-i1, j2-j1) for g, i1, i2, j1, j2 in difflib.SequenceMatcher(None, x, y, autojunk=False).get_opcodes() if g != 'equal')
def norm(x, reg=False, pila=False):
    r = []
    for i in x:
        if i.startswith('b'): i = re.sub(r'\+[0-9a-f]+$', '+L', re.sub(r'\+[0-9a-f]+(?= ~)', '', i))  # sin el destino provisional de los bl con reloc
        if pila:
            i = re.sub(r'-?\d+\(r1\)', 'S(r1)', i)
            i = re.sub(r'(addi\s+r\d+,r1,)-?\d+', r'\1S', i); i = re.sub(r'(stwu?x?\s+r1,)-?\d+', r'\1S', i)
        r.append(REG.sub('R', i) if reg else i)
    return r
def work(f):
    u, s = f['u'], f['s']
    try:
        t = V.Obj('build/SLSP01/obj/%s.o' % u); o = V.Obj('build/SLSP01/src/%s.o' % u)
        t.other, o.other = o, t
        a, b = V.disasm(t, s), V.disasm(o, s)
        if not a or not b: f.update(k='sin emitir', raw=0, est=0, h=''); return f
        raw = cnt(a, b); est = cnt(norm(a, 1, 1), norm(b, 1, 1)) if raw else 0
        ca, cb = [collections.Counter(i.split()[0] for i in x) for x in (a, b)]
        k = ('pool/etiquetas' if raw == 0 else
             'pila' if cnt(norm(a, 0, 1), norm(b, 0, 1)) == 0 else
             'registros' if cnt(norm(a, 1), norm(b, 1)) == 0 else
             'registros+pila' if est == 0 else
             'orden' if ca == cb else 'estructura leve' if abs(len(a)-len(b)) <= 2 else 'estructura')
        if raw:                 # copias del asignador de std::vector (lbz/stb de un byte en la pila) entre lo distinto
            pat = re.compile(r'^(?:lbz|stb) r\d+,\d+\(r1\)'); n = [0, 0]
            for g, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
                if g != 'equal':
                    n[0] += sum(bool(pat.match(x)) for x in a[i1:i2]); n[1] += sum(bool(pat.match(x)) for x in b[j1:j2])
            f['V'] = min(n) >= 2
        f.update(k=k, raw=raw, est=est, h=str(hash(tuple(i.split()[0] for i in a))) if len(a) > 25 else '')
    except FileNotFoundError:
        f.update(k='sin fuente', raw=0, est=0, h='')
    return f
def main():
    a = sys.argv[1:]
    def opt(n, d):
        return type(d)(a[a.index(n)+1]) if n in a else d
    mn, mx, top, js = opt('--min', 1), opt('--max-est', 9999), opt('--top', 14), opt('--json', '')
    rep = json.load(open('build/SLSP01/report.json')); T = int(rep['measures']['total_code']); F = []
    for u in rep['units']:
        fs = u.get('functions', []); m = sum(f.get('fuzzy_match_percent', 0) < 100 for f in fs)
        for f in fs:
            p = f.get('fuzzy_match_percent', 0)
            if p < 100: F.append(dict(u=u['name'].split('/', 1)[1], s=f['name'], sz=int(f['size']), p=round(p, 2), falta=m,
                ad='%08X' % int((f.get('metadata') or {}).get('virtual_address', 0) or 0)))
    os.environ.setdefault('PYTHONHASHSEED', '0')
    with Pool() as P: F = P.map(work, F, chunksize=8)
    rd = lambda n: open(n, errors='ignore').read().upper()
    docs = collections.Counter(); words = collections.Counter(); blk = rd('docs/mwcc-blockers.md')
    for d in glob.glob('docs/*.md'): t = rd(d); docs.update(re.findall(r'80[0-9A-F]{6}', t)); words.update(re.findall(r'\w{8,}', t))
    H = collections.defaultdict(list)
    for f in F:
        m = re.search(r'fn_([0-9A-F]{8})', f['s']); ad = m.group(1) if m else f['ad']
        nm = f['s'].split('__')[0].split('<')[0].upper()
        f['doc'] = docs[ad] + (words[nm] if len(nm) > 7 and not nm.startswith(('FN_', 'PUSH_BACK')) else 0); f['B'] = ad in blk; f['q'] = cola(f['u'])
        f['pr'] = f['sz'] / (f['est'] + f['raw']/25 + 2) if f['raw'] else 0
        if f['h']: H[f['h']].append(f)
    for f in F: f['fam'] = len(H[f['h']]) if f['h'] else 1
    if js: json.dump(F, open(js, 'w'))
    pc = lambda L: 100*sum(f['sz'] for f in L)/T
    print('| causa | funciones | % del codigo |\n|---|---|---|')
    for k, n in collections.Counter(f['k'] for f in F).most_common():
        print('| %s | %d | %.2f |' % (k, n, pc([f for f in F if f['k'] == k])))
    print('\n| est | funciones | % del codigo | de 1 KB o mas | % |\n|---|---|---|---|---|')
    for lo, hi in ((0, 0), (1, 2), (3, 10), (11, 40), (41, 100), (101, 9**9)):
        L = [f for f in F if f['raw'] and lo <= f['est'] <= hi]; G = [f for f in L if f['sz'] >= 1024]
        print('| %s | %d | %.2f | %d | %.2f |' % (lo if lo == hi else '%d-%s' % (lo, hi if hi < 10**6 else 'mas'), len(L), pc(L), len(G), pc(G)))
    if '--queues' not in a: return
    print('\n| cola | nombre | funciones | % | est <= 10 | % |\n|---|---|---|---|---|---|')
    for c, n, _ in COLAS:
        L = [f for f in F if f['q'] == c]; E = [f for f in L if f['raw'] and f['est'] <= 10]
        print('| %s | %s | %d | %.2f | %d | %.2f |' % (c, n, len(L), pc(L), len(E), pc(E)))
    L = sorted((f for f in F if f.get('V')), key=lambda f: -f['pr'])
    print('\n### V. push_back y realloc de std::vector (%d funciones, %.2f %%)\n' % (len(L), pc(L)))
    print('| bytes | % | est | raw | unidad | funcion |\n|---|---|---|---|---|---|')
    for f in L[:30]: print('| %d | %.2f | %d | %d | %s | `%s` |' % (f['sz'], f['p'], f['est'], f['raw'], f['u'], f['s'][:60]))
    for c, n, _ in COLAS:
        L = sorted((f for f in F if f['q'] == c and f['raw'] and f['sz'] >= mn and f['est'] <= mx), key=lambda f: -f['pr'])[:top]
        print('\n### %s. %s\n\n| bytes | %% | est | raw | causa | fam | falta | doc | unidad | funcion |\n|---|---|---|---|---|---|---|---|---|---|' % (c, n))
        for f in L:
            print('| %d | %.2f | %d | %d | %s | %d | %d | %d%s | %s | `%s` |' % (f['sz'], f['p'], f['est'], f['raw'], f['k'] + (' V' if f.get('V') else ''), f['fam'], f['falta'], f['doc'], ' B' if f['B'] else '', f['u'], f['s'][:60]))
if __name__ == '__main__':
    if os.environ.get('PYTHONHASHSEED') != '0':
        os.environ['PYTHONHASHSEED'] = '0'; os.execv(sys.executable, [sys.executable] + sys.argv)
    main()
