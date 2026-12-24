# grupos7.py: bytes cerrados por grupo y cola de partida (agentes/ini/q?.tsv frente al report)
import json,glob,collections
R={}
for u in json.load(open('/home/claude/thelaststorydecomp/build/SLSP01/report.json'))['units']:
    for f in u.get('functions',[]): R[u['name'][5:],int((f.get('metadata') or {}).get('virtual_address',0) or 0)]=f.get('fuzzy_match_percent',0)
G=collections.defaultdict(lambda:[0,0,0,0]);Q=collections.defaultdict(lambda:[0,0,0,0])
for p in sorted(glob.glob('/home/claude/agentes/ini/q?.tsv')):
    for l in open(p).read().strip().split('\n')[1:]:
        c=l.split('\t');z=int(c[4]);ok=R.get((c[1],int(c[3],16)),0)>=100
        for d in (G[c[0]],Q[p[-5]],Q[p[-5]+' '+c[0]]): d[0]+=1;d[1]+=z;d[2]+=ok;d[3]+=z*ok
for D in (G,Q):
    for k in sorted(D):
        a=D[k]
        if len(k)<3 or a[2]: print('%-5s %3d f %7d B | cerradas %3d f %7d B %3.0f%%'%(k,*a,100*a[3]/a[1]))
