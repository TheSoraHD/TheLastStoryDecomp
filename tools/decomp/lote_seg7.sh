#!/bin/bash
# seg7.sh NUEVA cola "regex_direcciones_a_excluir": segunda pasada de una zona con el estado integrado
cd /home/claude/thelaststorydecomp; mkdir -p /tmp/sg; python3 tools/decomp/clasdiff.py --json /tmp/cd2.json >/dev/null; python3 tools/decomp/colas7.py /tmp/cd2.json --out /tmp/sg >/dev/null
python3 - "$@" <<'P'
import sys,json,re
n,q=sys.argv[1:3];ex=sys.argv[3] if len(sys.argv)>3 else '^$'
M={(a,b):c for a,b,c in json.load(open('/home/claude/scratch/mw7.json'))}
L=[l.split('\t') for l in open('/tmp/sg/cola-%s.tsv'%q).read().strip().split('\n')]
R=[l for l in L[1:] if not re.search(ex,l[3]+' '+l[1],re.I)]
ini={}
import glob
for p in glob.glob('/home/claude/agentes/ini/q*.tsv'):
    for l in open(p).read().split('\n')[1:]:
        c=l.split('\t')
        if len(c)>4: ini[c[1],c[3]]=c[0]
out=['\t'.join(L[0]+['mw','grupo_ini'])]+['\t'.join(l+[M.get((l[1],l[2]),''),ini.get((l[1],l[3]),'')]) for l in R]
open('/home/claude/agentes/q%s.tsv'%n,'w').write('\n'.join(out)+'\n')
for l in R: print(l[0],l[1],l[3],l[4],l[5]+'/'+l[6])
P
