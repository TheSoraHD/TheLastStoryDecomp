#!/usr/bin/env python3
"""colas7.py cd.json [--out DIR]: reparte TODAS las funciones pendientes en colas por zona del codigo
(cada unidad en una sola cola), con grupo y colas de causas6 que la citan. cd.json: tools/decomp/clasdiff.py --json.
Grupo: E0 estructura (est 41 o mas) que ninguna cola de causas4-6 ha trabajado; E1 estructura ya vista; M est 11-40;
C est 0-10; las agotadas al final (Z). '+pista': hay un parche a medias en docs/causas*-parches. Con --out escribe un .tsv por cola; sin el, tablas en markdown. MIT licence."""
import sys, json, glob, re, os, collections
a = sys.argv[1:]
arg = lambda n, x: a[a.index(n) + 1] if n in a else x
Q = [
 ('U', 'GameUI y vista tactica', r'game/(GameUI|TacView|MiniMapTask|GameChoiceWindow|AiTarget|TeamAI_unk)$'),
 ('P', 'PacketPack y multijugador', r'atn/(PacketPack|PPDATAU)$|^MP/'),
 ('G', 'camaras, tarea del juego, titulo y guardado', r'game/(GameCamera_unk|FinishCamera_unk|GameTask|NewTitleTask|GameSaveData_unk|main|MapTask|GameSoundControl|PopupTask)$'),
 ('B', 'combate y personajes', r'game/(BattleTask|CharaTask|BattleCharaTask|CharaFaceControl|CharaStatus|SkillEffect\w*)$|^chr/'),
 ('R', 'dibujo, modelos y colisiones', r'atn/(MaterialParser_unk|RenderSetting_unk|RenderSystem_unk|LayerShadow|LayerOcclusionCPU|Model|ModelDraw_unk|ModelInstance|DrawHelper|Font_unk|Shader_unk|GraphicsDevice|Colli\w+|BoneCalc_unk|Motion\w*|LensFlare|Rain|AABBTree|Light_unk|Scene|PostFx\w+)$'),
 ('T', 'efectos, textos, ficheros y memoria', r'^atn/'),
 ('V', 'eventos y guiones', r'^Event/|game/GameEventScript$'),
 ('N', 'enemigos', r'game/(Em\d\w*|em\d\w*|Enemy\w+|LastCocoon\w+|Np\w+|EnvSeBase)$'),
 ('S', 'SDK, red y MSL', r'^(PowerPC|RVL_SDK|smg2|msc|dwc|ss_|nw4r|gamespy)'),
 ('O', 'gimmicks, menus, vestuario y tablas', r'.'),
]
cola = lambda u: next(k for k, _, r in Q if re.search(r, u))
NEG = re.compile(r'sin mirar|solo mirad|solo leid|sin tocar|solo diagnos|solo el diff|sin reintentar|sin trabajar|sin variantes|falta de tiempo', re.I)
notas = []
for p in glob.glob('docs/causas[4567]-*-q*.md'):
    m = re.search(r'(causas\d)-\d+-q(\w+)\.md', p)
    if m.group(2)[0] == 'V' and m.group(2) != 'V': continue
    notas.append((m.group(1), m.group(2), '\n'.join(l.upper() for l in open(p) if not NEG.search(l))))
ago = set('''804E291C 805AF614 805B01C0 805B0D6C 8000F1EC 80073A6C 80546B84 801ADC14 804CCB54 80013558 805BB654 801EB188 80520634 803FFF40 802531F4 800748D8 8020CC64 8010B398 80251344'''.split())  # cientos de formas probadas en lotes anteriores
pistas = ' '.join(os.path.basename(p) for p in glob.glob('docs/causas[4567]-*-parches/*')).upper()
D = [f for f in json.load(open(a[0])) if f['raw'] > 0]
out = collections.defaultdict(list)
for f in D:
    ad = f['ad'].upper(); v = [(l, q) for l, q, t in notas if ad in t]
    f['v6'] = ' '.join(sorted(q for l, q in v if l == 'causas6') + (['+pista'] if ad in pistas else [])); f['libre'] = not v
    f['g'] = 'Z' if ad in ago else ('E0' if f['libre'] else 'E1') if f['est'] > 40 else 'M' if f['est'] > 10 else 'C'
    out[cola(f['u'])].append(f)
O = {'E0': 0, 'E1': 1, 'M': 2, 'C': 3, 'Z': 4}
for k in out: out[k].sort(key=lambda f: (O[f['g']], -f['sz'] / (1 if f['est'] > 40 else f['est'] + f['raw'] / 25 + 2)))
print('| Cola | Zona | E0 | E1 | M | C | Z | KB |\n|---|---|---|---|---|---|---|---|')
for k, n, _ in Q:
    c = lambda g: '%d (%.0f)' % (sum(f['g'] == g for f in out[k]), sum(f['sz'] for f in out[k] if f['g'] == g) / 1024)
    print('| **%s** | %s | %s | %.0f |' % (k, n, ' | '.join(map(c, O)), sum(f['sz'] for f in out[k]) / 1024))
print('| **Total** | | %s | %.0f |' % (' | '.join('%d (%.0f)' % (sum(f['g'] == g for f in D), sum(f['sz'] for f in D if f['g'] == g) / 1024) for g in O), sum(f['sz'] for f in D) / 1024))
d = arg('--out', '')
for k, n, _ in Q:
    if d:
        with open(os.path.join(d, 'cola-%s.tsv' % k), 'w') as w:
            w.write('grupo\tunidad\tsimbolo\tdireccion\tbytes\test\traw\tcausas6\n')
            for f in out[k]: w.write('\t'.join(map(str, (f['g'], f['u'], f['s'], '0x' + f['ad'], f['sz'], f['est'], f['raw'], f['v6']))) + '\n')
    else:
        print('\n### %s: %s\n\n| Grupo | Unidad | Direccion | Bytes | est/raw | causas6 |\n|---|---|---|---|---|---|' % (k, n))
        for f in out[k]: print('| %s | %s | 0x%s | %d | %d/%d | %s |' % (f['g'], f['u'].replace('/src/', '/'), f['ad'].upper(), f['sz'], f['est'], f['raw'], f['v6']))
