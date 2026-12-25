#!/usr/bin/env python3
"""colas8.py cd.json [--enlace enlace.tsv] [--out DIR]: reparte las funciones pendientes en colas por zona (cada unidad en una sola),
con grupo, colas de causas7 que la citan y lo que libera. cd.json: tools/decomp/clasdiff.py --json. enlace.tsv: linkwhy.py -j de las
unidades sin enlazar. Grupo: E (est 41 o mas), M (est 11-40), C (est 0-10), Z (agotadas antes de causas7).
Libera: '*' = es la unica pendiente de su unidad y no hay otro problema de enlace; 'u' = unica pendiente, pero la unidad tiene
ademas un problema de datos o de copias; un numero = cuantas quedan en la unidad. MIT licence."""
import sys, json, glob, re, os, collections
a = sys.argv[1:]; arg = lambda n, x: a[a.index(n) + 1] if n in a else x
Q = [
 ('R1', 'materiales, luces, sombras y escena', r'atn/(MaterialParser_unk|RenderSetting_unk|RenderSystem_unk|LayerShadow|LayerOcclusionCPU|DrawHelper|Shader_unk|GraphicsDevice|LensFlare|Rain|Light_unk|Scene|PostFx\w+)$'),
 ('R2', 'modelos, huesos, fuentes y colisiones', r'atn/(Model|ModelDraw_unk|ModelInstance|Font_unk|Colli\w+|BoneCalc_unk|Motion\w*|AABBTree)$'),
 ('GU', 'camaras, tarea del juego, guardado, GameUI y vista tactica', r'game/(GameUI|TacView|MiniMapTask|GameChoiceWindow|AiTarget|TeamAI_unk|GameCamera_unk|FinishCamera_unk|GameTask|NewTitleTask|GameSaveData_unk|main|MapTask|GameSoundControl|PopupTask)$'),
 ('BP', 'combate, personajes y multijugador', r'game/(BattleTask|CharaTask|BattleCharaTask|CharaFaceControl|CharaStatus|SkillEffect\w*)$|^chr/|atn/(PacketPack|PPDATAU)$|^MP/'),
 ('T', 'efectos, textos, ficheros y memoria', r'^atn/'),
 ('V', 'eventos y guiones', r'^Event/|game/GameEventScript$'),
 ('N', 'enemigos', r'game/(Em\d\w*|em\d\w*|Enemy\w+|LastCocoon\w+|Np\w+|EnvSeBase)$'),
 ('S', 'SDK, red y MSL', r'^(PowerPC|RVL_SDK|smg2|msc|dwc|ss_|nw4r|gamespy)'),
 ('O1', 'gimmicks, mapas y tablas', r'^gmk/|^db/|game/(MapParts\w+|AreaEffConfig|Chase\w+|HColliData_unk|PathData_unk|CrowdManager|ColliAttrManager|ItemManager_unk)$'),
 ('O2', 'menus, vestuario y tiendas', r'.'),
]
cola = lambda u: next(k for k, _, r in Q if re.search(r, u))
NEG = re.compile(r'sin mirar|solo mirad|solo leid|sin tocar|solo diagnos|solo el diff|sin reintentar|sin trabajar|sin variantes|falta de tiempo', re.I)
notas = [(re.search(r'causas7-\d+-q(\w+)\.md', p).group(1), '\n'.join(l.upper() for l in open(p) if not NEG.search(l))) for p in glob.glob('docs/causas7-*-q*.md')]
ago = set('''804E291C 805AF614 805B01C0 805B0D6C 8000F1EC 80073A6C 80546B84 801ADC14 804CCB54 80013558 805BB654 801EB188 80520634 803FFF40 802531F4 800748D8 8020CC64 8010B398 80251344'''.split())
pistas = ' '.join(os.path.basename(p) for p in glob.glob('docs/causas[4567]-*-parches/*')).upper()
A = json.load(open(a[0])); D = [f for f in A if f['raw'] > 0]
P = {f['s'][:70] for f in A}; n = collections.Counter(f['u'] for f in A); mal = {}
if arg('--enlace', ''):
    for l in open(arg('--enlace', '')):
        p = l.rstrip('\n').split('\t')
        if len(p) < 3: mal[p[0]] = 1; continue
        for s in p[2].split(' | '):
            m = re.search(r'^(\S+?):.*?sobran=(.*?) faltan=(.*?) primero=', s)
            if not m: continue
            names = [x.strip(',') for x in re.findall(r'([A-Za-z_][^()]*?)\([0-9A-F]+\)', m.group(2) + ',' + m.group(3))]
            if not (m.group(1) == '.text' and names and all(x in P for x in names)): mal[p[0]] = 1
out = collections.defaultdict(list)
for f in D:
    ad = f['ad'].upper(); f['v'] = ' '.join(sorted({q for q, t in notas if ad in t}) + (['+pista'] if ad in pistas else []))
    f['g'] = 'Z' if ad in ago else 'E' if f['est'] > 40 else 'M' if f['est'] > 10 else 'C'
    f['lib'] = ('u' if mal.get(f['u']) else '*') if n[f['u']] == 1 else str(n[f['u']])
    out[cola(f['u'])].append(f)
O = {'E': 0, 'M': 1, 'C': 2, 'Z': 3}
for k in out: out[k].sort(key=lambda f: (O[f['g']], -f['sz'] * (1.5 if f['lib'] == '*' else 1) / (1 if f['est'] > 40 else f['est'] + f['raw'] / 25 + 2)))
c = lambda L, g: '%d (%.0f)' % (sum(f['g'] == g for f in L), sum(f['sz'] for f in L if f['g'] == g) / 1024)
print('| Cola | Zona | E | M | C | Z | Funciones | KB |\n|---|---|---|---|---|---|---|---|')
for k, nm, _ in Q: print('| **%s** | %s | %s | %d | %.0f |' % (k, nm, ' | '.join(c(out[k], g) for g in O), len(out[k]), sum(f['sz'] for f in out[k]) / 1024))
print('| **Total** | | %s | %d | %.0f |' % (' | '.join(c(D, g) for g in O), len(D), sum(f['sz'] for f in D) / 1024))
d = arg('--out', '')
for k, nm, _ in Q:
    if d:
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, 'cola-%s.tsv' % k), 'w') as w:
            w.write('grupo\tunidad\tsimbolo\tdireccion\tbytes\test\traw\tlibera\tcausas7\n')
            for f in out[k]: w.write('\t'.join(map(str, (f['g'], f['u'], f['s'], '0x' + f['ad'].upper(), f['sz'], f['est'], f['raw'], f['lib'], f['v']))) + '\n')
    else:
        print('\n### %s: %s\n\n| Grupo | Unidad | Direccion | Bytes | est/raw | Libera | causas7 |\n|---|---|---|---|---|---|---|' % (k, nm))
        for f in out[k]: print('| %s | %s | 0x%s | %d | %d/%d | %s | %s |' % (f['g'], f['u'].replace('/src/', '/'), f['ad'].upper(), f['sz'], f['est'], f['raw'], f['lib'], f['v']))
