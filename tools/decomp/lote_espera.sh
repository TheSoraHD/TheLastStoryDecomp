#!/bin/bash
# espera.sh [n]: sale con un fin-X sin atender, una nueva-X.md cambiada, o a los 580 s
for i in $(seq 1 ${1:-57}); do for f in /home/claude/agentes/fin-*; do [ -e "$f" ] && [[ $f != *.ok ]] && [ ! -e $f.ok ] && { echo "FIN $f"; cat $f; exit; }; done
for f in /home/claude/agentes/nueva-*.md; do [ -e "$f" ] && ! cmp -s $f $f.vista && { echo "NUEVA $f"; diff $f.vista $f 2>/dev/null | grep '^>' || cat $f; cp $f $f.vista; exit; }; done; sleep 10; done
/home/claude/agentes/mon.sh; tail -1 /home/claude/scratch/pc0.log | cut -c1-80
