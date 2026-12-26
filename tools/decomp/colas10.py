#!/usr/bin/env python3
"""colas10.py cd.json report.json enlace.tsv [--out DIR]: reparte lo pendiente en colas por unidad, ordenadas por lo que se espera enlazar.
cd.json: clasdiff.py --json. report.json: build/SLSP01/report.json. enlace.tsv: linkwhy.py -j (docs/causas9-20261225-enlace-cierre.tsv).
Grupo: E (est 41 o mas), M (11-40), C (0-10), Z (agotada: cientos de formas).
Enlace: codigo = enlaza en cuanto cierren sus funciones; orden = ademas hay datos o copias en otro sitio, y SE PUEDE ARREGLAR YA (el codigo mide
lo mismo); tamano = una funcion pendiente mide distinto: no se sabe si los datos estan bien hasta cerrarla; falla = la prueba no termina.
Orden: KB de la unidad x probabilidad de cerrar todas sus funciones / esfuerzo. Probabilidad: la medida en causas9 (en funciones: C 44, M 47,
E 23, Z 10 %) por 0,75, porque lo que queda es lo que aquel lote no cerro. Es para ordenar, no una prediccion. MIT licence."""
import sys, json, glob, re, os, collections
a = sys.argv[1:]; arg = lambda n, x: a[a.index(n) + 1] if n in a else x
Q = [
 ('EV', 'gestor, secuencias y caminos de los eventos', r'^Event/'),
 ('GS', 'guion de los eventos', r'game/GameEventScript$'),
 ('PP', 'multijugador', r'atn/(PacketPack|PPDATAU)$|^MP/'),
 ('G', 'tarea del juego, dibujo, mapa y vista tactica', r'game/(GameTask|MapTask|NewTitleTask|TacView|MiniMapTask|GameChoiceWindow|GameSaveData_unk|GameSoundControl)$|atn/DrawHelper$'),
 ('RM', 'materiales, sombras, escena, modelos y colisiones', r'atn/(MaterialParser_unk|LayerShadow|LayerOcclusionCPU|LensFlare|Scene|Model|ModelDraw_unk|Colli\w+|Motion_unk|AABBTree)$'),
 ('N', 'enemigos y personajes', r'game/(Em\d\w*|em\d\w*|Enemy\w+|Np\w+|CharaFaceControl)$|^chr/'),
 ('C', 'menus y vestuario', r'game/(NewCamp\w+|CosEdit\w+|StrapTask|TutorialTask)$'),
 ('T', 'efectos, textos, ficheros y memoria', r'^atn/'),
 ('OS', 'gimmicks, mapas, tablas, SDK y red', r'.'),
]
cola = lambda u: next(k for k, _, r in Q if re.search(r, u))
AGO = set('''80073A6C 80546B84 801ADC14 804CCB54 805BB654 801EB188 80520634 803FFF40 802531F4 800748D8 8020CC64 80251344 8000F1EC 8009F788 80059784
80045A68 803CDF84 803BB3C0 805AA94C 804A9EB4 8018D840 802477FC 8020303C 80525A08 80083614 80083760 80078938 8026DB8C
80322C68 8043F694 80428C68 8020A90C 800B8964 8009BB9C'''.split())  # la ultima fila, de causas9
N = ''
for p in glob.glob('docs/causas[89]-*-q*.md'):
    fuera = False
    for l in open(p):
        if l.startswith('#'): fuera = bool(re.search('sin mirar|sin tocar|para otra', l, re.I))
        if re.match(r'\*\*Sin mirar', l): fuera = True
        if not fuera and not re.search('sin tocar en esta cola|no se ha probado|sin tocar', l, re.I): N += l.upper()
PIS = ' '.join(os.path.basename(p) for p in glob.glob('docs/causas[456789]-*-parches/*')).upper() + ''' 80368280 804A0F80 805233F8 8052DAD8 805A6610
80513EC4 8052EEBC 801F1EA0 8046DD60 80322C68 80542684 8057DC38 '''
D = [f for f in json.load(open(a[0])) if f['raw'] > 0]
rep = json.load(open(a[1])); tot = int(rep['measures']['total_code'])
KB = {u['name'].replace('main/', '', 1): int(u['measures'].get('total_code', 0)) / 1024 for u in rep['units']}
en = {}
for l in open(a[2]):
    p = l.rstrip('\n').split('\t')
    if len(p) < 3 or 'LINKFAIL' in p[1]: en[p[0]] = 'falla'; continue
    en[p[0]] = 'codigo' if p[2] == 'solo bytes' else 'tamano' if re.match(r'\.text:tamano', p[2]) else 'orden'
en.update({'atn/Model': 'tamano', 'atn/TextureComposite': 'tamano'})  # tamanos distintos que se compensan
U = collections.defaultdict(list)
for f in D:
    ad = f['ad'].upper()
    f['g'] = 'Z' if ad in AGO else 'E' if f['est'] > 40 else 'M' if f['est'] > 10 else 'C'
    f['t'] = ('si' if ad in N else 'no') + (' +pista' if ad in PIS else ''); U[f['u']].append(f)
W = {'E': 3, 'M': 1.5, 'C': 1, 'Z': 1}; P = {'C': .44, 'M': .47, 'E': .23, 'Z': .10}
PE = {'codigo': 1, 'orden': .6, 'tamano': .4, 'falla': .3}
def prob(u):
    x = PE[en.get(u, 'tamano')]
    for f in U[u]: x *= .75 * P[f['g']]
    return x
val = lambda u: KB.get(u, 0) * prob(u) / (sum(W[f['g']] * (1 + f['sz'] / 3000) for f in U[u]) + {'codigo': 0, 'orden': 1.5, 'tamano': 1, 'falla': 3}[en.get(u, 'tamano')])
out = collections.defaultdict(list)
for u in U: out[cola(u)].append(u)
for k in out: out[k].sort(key=lambda u: -val(u))
s = lambda L: sum(f['sz'] for f in L) / 1024
c = lambda L, g: '%d (%.0f)' % (sum(f['g'] == g for f in L), s([f for f in L if f['g'] == g]))
print('| Cola | Zona | E | M | C | Z | Funciones | KB | sin tocar, KB | KB por enlazar |\n|---|---|---|---|---|---|---|---|---|---|')
for k, nm, _ in Q + [('Total', '', '')]:
    uu = list(U) if k == 'Total' else out[k]; L = [f for u in uu for f in U[u]]
    print('| **%s** | %s | %s | %d | %.0f | %.0f | %.0f |' % (k, nm, ' | '.join(c(L, g) for g in 'EMCZ'), len(L), s(L), s([f for f in L if f['t'].startswith('no')]), sum(KB.get(u, 0) for u in uu)))
if '--resumen' in a:
    e = sum(.75 * P[f['g']] * f['sz'] / 1024 for f in D); l = sum(KB.get(u, 0) * prob(u) for u in U)
    print('esperado: %.0f KB cerrados (%.2f puntos), %.0f KB enlazados (%.1f puntos)' % (e, e * 102400 / tot, l, l * 102400 / tot))
d = arg('--out', '')
for k, nm, _ in Q:
    if d:
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, 'q%s.tsv' % k), 'w') as w:
            w.write('unidad\tKB_unidad\tenlace\tgrupo\tsimbolo\tdireccion\tbytes\test\traw\ttrabajada\n')
            for u in out[k]:
                for f in sorted(U[u], key=lambda f: ('CMEZ'.index(f['g']), -f['sz'])):
                    w.write('\t'.join(map(str, (u, round(KB.get(u, 0), 1), en.get(u, 'tamano'), f['g'], f['s'], '0x' + f['ad'].upper(), f['sz'], f['est'], f['raw'], f['t']))) + '\n')
    else:
        print('\n### %s: %s\n\n| Unidad (KB) | Enlace | Funciones: direccion, bytes, grupo, est/raw, trabajada en causas8 o 9 |\n|---|---|---|' % (k, nm))
        for u in out[k]:
            print('| %s (%.1f) | %s | %s |' % (u.replace('/src/', '/'), KB.get(u, 0), en.get(u, 'tamano'), '<br>'.join('0x%s, %d, %s, %d/%d, %s' % (f['ad'].upper(), f['sz'], f['g'], f['est'], f['raw'], f['t']) for f in sorted(U[u], key=lambda f: ('CMEZ'.index(f['g']), -f['sz'])))))
