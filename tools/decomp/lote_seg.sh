#!/bin/bash
# seg.sh nombre letras [max_est]: cola de segunda pasada desde el estado integrado (cd nuevo, libres con causas4-6)
cd /home/claude/thelaststorydecomp
python3 tools/decomp/clasdiff.py --json /tmp/cd2.json >/dev/null
python3 tools/decomp/libres.py /tmp/cd2.json --lotes causas4,causas5,causas6 > /tmp/libres2.txt
python3 - "$@" <<'P'
import sys
n,let=sys.argv[1:3];mx=int(sys.argv[3]) if len(sys.argv)>3 else 40
src=open('/home/claude/agentes/haz6.py').read().replace("/tmp/libres.txt","/tmp/libres2.txt").replace("cdp=sys.argv[1] if len(sys.argv)>1 else '/home/claude/scratch/cd_ini.json'","cdp='/tmp/cd2.json'").replace("if len(sys.argv)<2 else MW","if 0 else MW")
g={'__name__':'h'};exec(src,g)
import os
prev=' '.join(open(p).read() for p in __import__('glob').glob('docs/causas6-20261224-q*.md')).lower()
g['w'](n,[f for f in g['F'] if f['q'][0] in let and f['est']<=mx and f['a'] not in g['AG']])
P
cp $PWD/../agentes/q$1.tsv $PWD/../agentes/ini/; tail -n +2 $PWD/../agentes/q$1.tsv | cut -f1 | sort | uniq -c
