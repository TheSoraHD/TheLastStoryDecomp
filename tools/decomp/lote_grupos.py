#!/usr/bin/env python3
# grupos.py <cd_inicial.json> : bytes cerrados por grupo (0 nuevas est<=10, 1 vistas, 2 nuevas 11-40, 3 resto) y por cola, segun las colas de partida (agentes/viejas/q*.tsv) y el report actual
import json,glob,collections,sys
R={}
for u in json.load(open('build/SLSP01/report.json'))['units']:
    for f in u.get('functions',[]): R[u['name'].replace('main/',''),f['name']]=f.get('fuzzy_match_percent',0)
G=collections.defaultdict(lambda:[0,0,0,0]);Q=collections.defaultdict(lambda:[0,0,0,0]);base=set()
for p in glob.glob('/home/claude/agentes/viejas/q*.tsv'):
    q=p.split('/q')[-1][:-4]
    for l in open(p).read().split('\n')[1:]:
        if not l: continue
        c=l.split('\t');k=(c[9],c[10]);z=int(c[1]);ok=R.get(k,0)>=100
        for d in (G[c[0]],Q[q]): d[0]+=1;d[1]+=z;d[2]+=ok;d[3]+=z*ok
for n,D in (('grupo',G),('cola',Q)):
    print('| %s | pendientes | bytes | cerradas | bytes cerrados | %% |\n|---|---|---|---|---|---|'%n)
    for k in sorted(D): a=D[k];print('| %s | %d | %d | %d | %d | %.0f |'%(k,*a,100*a[3]/a[1]))
