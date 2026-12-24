#!/bin/bash
export LOTE=${LOTE:-causas7-20261224}
# merge.sh X: merge de agent-X; si symbols.txt choca, merge-file --ours por trozos y lista de unidades con trozos en conflicto (para pdbatch)
cd /home/claude/thelaststorydecomp
cp build/SLSP01/report.json /home/claude/scratch/prev.json
git fetch -q /home/claude/work-$1 agent-$1:agent-$1
git merge --no-ff -q agent-$1 -m "Merge agent-$1 (${LOTE:-causas7-20261224})" > /tmp/merge.log 2>&1; tail -3 /tmp/merge.log
S=config/SLSP01/symbols.txt
if git status --short $S | grep -q "^UU"; then
  git show :2:$S > /tmp/o.txt; git show :1:$S > /tmp/b.txt; git show :3:$S > /tmp/t.txt
  cp /tmp/o.txt /tmp/o_c.txt; git merge-file /tmp/o_c.txt /tmp/b.txt /tmp/t.txt
  python3 - <<'P' > /home/claude/scratch/conflict_units.txt
import re
L=open('/tmp/o_c.txt').read().split('\n');addrs=[];inc=False
for l in L:
    if l.startswith('<<<<<<<'): inc=True;continue
    if l.startswith('>>>>>>>'): inc=False;continue
    if inc:
        m=re.search(r':0x([0-9A-Fa-f]{8})',l)
        if m: addrs.append(int(m.group(1),16))
rg=[];cur=None
for l in open('config/SLSP01/splits.txt'):
    m=re.match(r'^(\S+)\.(?:cpp|c):',l)
    if m: cur=m.group(1);continue
    m=re.match(r'\s+\.\w+\s+start:0x(\w+) end:0x(\w+)',l)
    if m: rg.append((int(m.group(1),16),int(m.group(2),16),cur))
print(' '.join(sorted({u for a in addrs for s,e,u in rg if s<=a<e})))
P
  git merge-file --ours /tmp/o.txt /tmp/b.txt /tmp/t.txt; cp /tmp/o.txt $S; git add $S
  echo "symbols en conflicto: $(cat /home/claude/scratch/conflict_units.txt)"
fi
git status --short | grep -v "^[AM] " | head
git diff --cached --quiet || git commit -q --no-edit
git log --oneline -1
