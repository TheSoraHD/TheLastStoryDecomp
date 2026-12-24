#!/bin/bash
export LOTE=${LOTE:-causas6-20261224}
# lanza.sh X tope: solape, prompt y copia
[ -n "$NOSOL" ] || [[ $1 == V* ]] || python3 /home/claude/agentes/solape.py $1; bash /home/claude/agentes/mkp.sh $1 $2; bash /home/claude/agentes/mkcopy.sh $1
