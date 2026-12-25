#!/usr/bin/env python3
"""colas9.py cd.json report.json enlace.tsv [--out DIR]: reparte lo pendiente en colas POR UNIDAD (cada unidad, en una sola cola).
cd.json: tools/decomp/clasdiff.py --json. report.json: build/SLSP01/report.json. enlace.tsv: linkwhy.py -j de las unidades sin enlazar
(la de docs/causas8-20261225-enlace-cierre.tsv vale mientras la main sea 83e76e585).
Grupo: E (est 41 o mas), M (11-40), C (0-10), Z (agotada: cientos de formas ya probadas, cumple el recuento de la regla de las 40).
Enlace: 'codigo' = la unidad enlaza en cuanto cierren sus funciones; 'datos' = ademas hay datos o copias en otro orden;
'falla' = la prueba de enlace no termina. causas8: 'si' = trabajada, 'no' = sin tocar, '+pista' = hay parche a medias. MIT licence."""
import sys, json, glob, re, os, collections
a = sys.argv[1:]; arg = lambda n, x: a[a.index(n) + 1] if n in a else x
Q = [
 ('G', 'tarea del juego, dibujo, mapa y vista tactica', r'game/(GameTask|MapTask|NewTitleTask|TacView|MiniMapTask|GameChoiceWindow|GameSaveData_unk|GameSoundControl)$|atn/(RenderSetting_unk|DrawHelper)$'),
 ('E1', 'guiones y acciones de los eventos', r'game/GameEventScript$|Event/(Puppeteer_CharaTask|Path|ActionEffectPlay|ActionActorPosition)$'),
 ('E2', 'gestor y secuencias de los eventos', r'^Event/'),
 ('A', 'multijugador', r'atn/(PacketPack|PPDATAU)$|^MP/'),
 ('B', 'combate y personajes', r'game/(BattleTask|BattleCharaTask|CharaFaceControl|SkillEffectManager|AiTarget)$|^chr/'),
 ('R', 'materiales, luces, sombras y escena', r'atn/(MaterialParser_unk|RenderSystem_unk|LayerShadow|LayerOcclusionCPU|Shader_unk|GraphicsDevice|LensFlare|Scene)$'),
 ('M', 'modelos, huesos, fuentes y colisiones', r'atn/(Model|ModelDraw_unk|Font_unk|Colli\w+|BoneCalc_unk|Motion_unk|AABBTree)$'),
 ('T', 'efectos, textos, ficheros y memoria', r'^atn/'),
 ('N', 'enemigos', r'game/(Em\d\w*|em\d\w*|Enemy\w+|LastCocoon\w+|Np\w+|EnvSeBase)$'),
 ('S', 'SDK, red y MSL', r'^(PowerPC|RVL_SDK|smg2|msc|dwc)'),
 ('O', 'gimmicks, mapas y tablas', r'^gmk/|^db/|game/(MapParts\w+|AreaEffConfig|Chase\w+|HColliData_unk|CrowdManager|ColliAttrManager)$'),
 ('C', 'menus, objetos, vestuario y tiendas', r'.'),
]
cola = lambda u: next(k for k, _, r in Q if re.search(r, u))
AGO = set('''80073A6C 80546B84 801ADC14 804CCB54 805BB654 801EB188 80520634 803FFF40 802531F4 800748D8 8020CC64 8010B398 80251344 8000F1EC
8009F788 80059784 80045A68 803CDF84 803BB3C0 805AA94C 804A9EB4 8018D840 802477FC 8020303C 80525A08 80083614 80083760 80078938 8026DB8C'''.split())
N = ''
for p in glob.glob('docs/causas[89]-*-q*.md'):
    fuera = False
    for l in open(p):
        if l.startswith('#'): fuera = bool(re.search('sin mirar|sin tocar|para otra', l, re.I))
        if re.match(r'\*\*Sin mirar', l): fuera = True
        if not fuera and not re.search('sin tocar en esta cola', l, re.I): N += l.upper()
# direcciones con parche a medias: por el nombre del fichero y las que lo llevan sin direccion en el nombre
PIS = ' '.join(os.path.basename(p) for p in glob.glob('docs/causas[456789]-*-parches/*')).upper() + ''' 80368280 804A0F80 806926D4 800B9618 800FA4FC
805233F8 8052DAD8 8058AC90 805A6610 80513EC4 8052EEBC 8055F68C 800EC204 '''
D = [f for f in json.load(open(a[0])) if f['raw'] > 0]
rep = json.load(open(a[1])); tot = int(rep['measures']['total_code'])
KB = {u['name'].replace('main/', '', 1): int(u['measures'].get('total_code', 0)) for u in rep['units']}
en = {}
for l in open(a[2]):
    p = l.rstrip('\n').split('\t')
    if len(p) < 3: en[p[0]] = 'falla'; continue
    # solo sobran y faltan funciones pendientes en .text, o solo bytes = codigo
    en[p[0]] = 'codigo' if p[2] == 'solo bytes' else 'datos'
U = collections.defaultdict(list)
for f in D:
    ad = f['ad'].upper()
    f['g'] = 'Z' if ad in AGO else 'E' if f['est'] > 40 else 'M' if f['est'] > 10 else 'C'
    f['c8'] = ('si' if ad in N else 'no') + (' +pista' if ad in PIS else ''); U[f['u']].append(f)
for u in ('Event/ActionActorPosition', 'game/AiTarget'): U.setdefault(u, [])
W = {'E': 3, 'M': 2, 'C': 1, 'Z': 3}
def val(u):  # KB que enlaza por unidad de esfuerzo estimado
    c = sum(W[f['g']] * (1 + f['sz'] / 3000) * (0.7 if f['c8'] != 'si' else 1) for f in U[u]) + {'codigo': 0, 'datos': 2, 'falla': 4}[en.get(u, 'datos')] + .5
    return KB.get(u, 0) / 1024 / c
out = collections.defaultdict(list)
for u in U: out[cola(u)].append(u)
for k in out: out[k].sort(key=lambda u: -val(u))
O = 'EMCZ'; c = lambda L, g: '%d (%.0f)' % (sum(f['g'] == g for f in L), sum(f['sz'] for f in L if f['g'] == g) / 1024)
F = lambda k: [f for u in out[k] for f in U[u]]
print('| Cola | Zona | E | M | C | Z | Funciones | KB | sin tocar en causas8, KB | KB por enlazar |\n|---|---|---|---|---|---|---|---|---|---|')
s = lambda L: sum(f['sz'] for f in L) / 1024
for k, nm, _ in Q + [('Total', '', '')]:
    L = D if k == 'Total' else F(k); uu = list(U) if k == 'Total' else out[k]
    print('| **%s** | %s | %s | %d | %.0f | %.0f | %.0f |' % (k, nm, ' | '.join(c(L, g) for g in O), len(L), s(L), s([f for f in L if f['c8'].startswith('no')]), sum(KB.get(u, 0) for u in uu) / 1024))
d = arg('--out', '')
for k, nm, _ in Q:
    R = [(u, f) for u in out[k] for f in sorted(U[u], key=lambda f: ('CMEZ'.index(f['g']), -f['sz']))]
    if d:
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, 'cola-%s.tsv' % k), 'w') as w:
            w.write('unidad\tKB_unidad\tenlace\tgrupo\tsimbolo\tdireccion\tbytes\test\traw\tcausas8\n')
            for u, f in R: w.write('\t'.join(map(str, (u, round(KB.get(u, 0) / 1024, 1), en.get(u, 'datos'), f['g'], f['s'], '0x' + f['ad'].upper(), f['sz'], f['est'], f['raw'], f['c8']))) + '\n')
            for u in out[k]:
                if not U[u]: w.write('%s\t%.1f\tdatos\t-\tentera al 100 %%, solo enlazar\n' % (u, KB[u] / 1024))
    else:
        print('\n### %s: %s\n\n| Unidad (KB, %% del código) | Enlace | Funciones: dirección, bytes, grupo, est/raw, causas8 |\n|---|---|---|' % (k, nm))
        for u in out[k]:
            L = [f for v, f in R if v == u]
            print('| %s (%.0f, %.2f) | %s | %s |' % (u.replace('/src/', '/'), KB.get(u, 0) / 1024, 100 * KB.get(u, 0) / tot, en.get(u, 'datos'), '<br>'.join('0x%s, %d, %s, %d/%d, %s' % (f['ad'].upper(), f['sz'], f['g'], f['est'], f['raw'], f['c8']) for f in L) or 'entera al 100 %; solo enlazar'))
