#!/bin/bash
# lanza.sh X tope: solape, prompt y copia
[ -n "$NOSOL" ] || python3 /home/claude/agentes/solape.py $1; bash /home/claude/agentes/mkp.sh $1 $2; bash /home/claude/agentes/mkcopy.sh $1
