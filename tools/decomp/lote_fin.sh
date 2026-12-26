#!/bin/bash
# fin.sh [n*10s]: espera solo a un fin-X sin atender
for i in $(seq 1 ${1:-57}); do for f in /home/claude/agentes/fin-*; do [ -e "$f" ] && [[ $f != *.ok ]] && { [ ! -e $f.ok ] || [ $f -nt $f.ok ]; } && { echo "FIN $f"; cat $f; exit; }; done; sleep 10; done
/home/claude/agentes/mon.sh
