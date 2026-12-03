#!/usr/bin/env python3
# mkq.py <report.json> [cola...]: escribe /home/claude/agentes/qX.md (tabla <90 % de la cola + docs que citan cada unidad/direccion)
import json,sys,subprocess,os
R='/home/claude/thelaststorydecomp'
rep=json.load(open(sys.argv[1]));want=set(sys.argv[2:])
units={u['name'][5:]:u for u in rep['units']}
for line in open('/home/claude/agentes/colas.txt'):
    p=line.split()
    if not p or (want and p[0] not in want): continue
    q=p[0];rows=[];udocs={}
    for un in p[1:]:
        u=units.get(un)
        if not u: rows.append('| %s | (unidad no en report) | | | | |'%un);continue
        for f in u.get('functions',[]):
            pc=f.get('fuzzy_match_percent',0)
            if pc>=90: continue
            n=f['name']
            if 'auto_03' in n: continue
            addr='%08X'%int(f['metadata']['virtual_address'])
            g=subprocess.run(['grep','-rli',addr,R+'/docs/'],capture_output=True,text=True).stdout.split()
            blk='si' if any(x.endswith('mwcc-blockers.md') for x in g) else ''
            docs=' '.join(sorted(os.path.basename(x) for x in g))[:200]
            rows.append('| %s | `%s` | %s | %.1f | %s | %s | %s |'%(un,n[:70],addr,pc,f['size'],blk,docs))
        g=subprocess.run('grep -l "%s" docs/*-q*.md docs/mwcc-blockers.md docs/cierres-2026120*.md 2>/dev/null'%un.split('/')[-1],shell=True,cwd=R,capture_output=True,text=True).stdout.split()
        udocs[un]=g
    with open('/home/claude/agentes/q%s.md'%q,'w') as o:
        o.write('# Cola %s (lote bajas-20261202)\n\nFunciones por debajo del 90 %% de la cola (report de partida e7ebc2d). Antes de cada funcion: `grep -rn <addr> docs/` y leer solo las secciones que la citan.\n\n| Unidad | Funcion | Dir | %% | Bytes | Bloqueo | Docs que citan la direccion |\n|---|---|---|---|---|---|---|\n'%q)
        o.write('\n'.join(rows)+'\n\n## Notas de otras colas que citan cada unidad (grep, no leer enteras)\n\n')
        for un,g in udocs.items(): o.write('- %s: %s\n'%(un,' '.join(g[-12:]) if g else '(ninguna)'))
    print(q,len(rows))
