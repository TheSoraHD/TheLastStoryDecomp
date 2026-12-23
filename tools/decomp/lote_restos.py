# restos.py nueva cola1 cola2...: rehace una cola con lo que sigue por debajo de 100 en ini/q*.tsv de esas colas, est<=40, menos lo de otras listas en marcha
import json,sys,re
A='/home/claude/agentes/'
r={(u['name'][5:],f['name']):f.get('fuzzy_match_percent',0) for u in json.load(open('/home/claude/thelaststorydecomp/build/SLSP01/report.json'))['units'] for f in u.get('functions',[])}
ps=set();out=[];H=None
for q in sys.argv[2:]:
    L=open(A+'ini/q%s.tsv'%q).read().strip().split('\n');H=L[0]
    for l in L[1:]:
        c=l.split('\t');k=(c[9],c[10])
        if k in ps or r.get(k,0)>=100: continue
        ps.add(k);c[2]='%.2f'%r.get(k,0);out.append(c)
out.sort(key=lambda c:(int(c[3])>10,int(c[3])>40,-int(c[1])))
open(A+'q%s.tsv'%sys.argv[1],'w').write('\n'.join([H]+['\t'.join(c) for c in out])+'\n');print(sys.argv[1],len(out),sum(int(c[1]) for c in out))
