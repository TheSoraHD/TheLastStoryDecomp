#!/bin/bash
export LOTE=${LOTE:-causas6-20261224}
# post.sh X "fila de la tabla" : fila en las notas, formas nuevas a formas.md, commit y push de la integracion
cd /home/claude/thelaststorydecomp; X=$1
python3 - "$X" "$2" <<'P'
import sys,re
x,row=sys.argv[1:3]
p='docs/causas6-20261224.md';s=open(p).read()
i=s.index('\n## Decisiones tomadas');s=s[:i].rstrip('\n')+'\n'+row+'\n'+s[i:]
open(p,'w').write(s)
try:
    n=open('docs/causas6-20261224-q%s.md'%x).read()
    m=re.search(r'^#+ Formas nuevas[^\n]*\n(.*?)(?=^#+ |\Z)',n,re.S|re.M)
    if m and m.group(1).strip():
        open('/home/claude/agentes/formas.md','a').write('\n## Cola %s (causas6)\n%s\n'%(x,m.group(1).strip()))
        print('formas:',m.group(1).count('\n- ')+1)
except FileNotFoundError: print('sin notas')
P
git add -A docs src include config tools libs; git commit -qm "causas6: integrada la cola $X

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>"; git push -q origin causas6-20261224 2>&1 | grep -v "^remote:" | tail -1
[ "$(git ls-remote origin causas6-20261224 | cut -f1)" = "$(git rev-parse HEAD)" ] && echo "push OK $(git rev-parse --short HEAD)" || echo "PUSH MAL"; ninja -n | tail -1; git status --short | head -3
