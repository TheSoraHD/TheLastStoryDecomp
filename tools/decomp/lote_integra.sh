#!/bin/bash
# integra.sh X: merge + integ contra ref, prev y el agente
cd /home/claude/thelaststorydecomp; [ -z "$(git status --short | grep -v '^??')" ] || { echo "ARBOL SUCIO"; git status --short | head; exit 1; }
rm -f /home/claude/scratch/conflict_units.txt
/home/claude/agentes/merge.sh $1; /home/claude/agentes/integ.sh /home/claude/work-$1/build/SLSP01/report.json
diff <(sort /home/claude/ref/labelcheck.txt) <(sort /tmp/lc.txt) | grep ">" | head
git status --short | head -5; date +%H:%M
