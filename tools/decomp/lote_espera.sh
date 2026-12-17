#!/bin/bash
# espera.sh [s]: sale en cuanto aparece un fin-X sin atender (los atendidos, en fin-X.ok) o pasan 580 s
for i in $(seq 1 ${1:-58}); do for f in /home/claude/agentes/fin-*; do [ -e "$f" ] && [[ $f != *.ok ]] && [ ! -e $f.ok ] && { echo "FIN $f"; cat $f; exit; }; done; sleep 10; done
/home/claude/agentes/mon.sh; pgrep -f formsweep.py >/dev/null && echo "barrido vivo: $(tail -1 /home/claude/scratch/sw_*/log.txt 2>/dev/null | tail -1)" || echo "BARRIDO PARADO"
