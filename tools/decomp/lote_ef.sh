#!/bin/bash
# ef.sh: espera hasta 590 s o a un fin-X sin atender
for i in $(seq 1 58); do for f in /home/claude/agentes/fin-*; do [ -e "$f" ] && [[ $f != *.ok ]] && [ ! -e $f.ok ] && { echo "FIN $f"; cat $f; date +%H:%M; exit; }; done; sleep 10; done
/home/claude/agentes/mon.sh
