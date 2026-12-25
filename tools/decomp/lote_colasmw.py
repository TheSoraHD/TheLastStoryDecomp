# colasmw.py: cola-X.tsv -> qX.tsv con la columna mw (de /tmp/mwb?.json o scratch/mw7.json)
import json,glob
A='/home/claude/agentes/';M={}
for p in sorted(glob.glob('/tmp/mwb?.json')):
    for r in json.load(open(p)):
        k=r['f']['u'],r['f']['s']
        if 'r' not in r: M[k]='error';continue
        o=[]
        for c,v in r['r'].get('cls',{}).items():
            if not v.get('cruzados'): continue
            t='%s: %d cruz, %s'%({'4':'GPR','3':'FPR'}.get(c,c),v['cruzados'],v['resuelve'])
            if v['resuelve']=='orden': t+=' '+v.get('mover','')
            elif v['resuelve']=='interferencia': t+=' '+(v['todas'] or [''])[0]
            o.append(t)
        M[k]=' | '.join(o) or '-'
json.dump([[*k,v] for k,v in M.items()],open('/home/claude/scratch/mw7.json','w'))
for p in glob.glob(A+'cola-*.tsv'):
    q=p.split('cola-')[1][:-4];L=[l.split('\t') for l in open(p).read().strip().split('\n')]
    out=[L[0]+['mw']]+[l+[M.get((l[0],l[4] if len(l)>4 else ""),'')] for l in L[1:]]
    open(A+'q%s.tsv'%q,'w').write('\n'.join('\t'.join(l) for l in out)+'\n')
print(len(M),'con mw')
