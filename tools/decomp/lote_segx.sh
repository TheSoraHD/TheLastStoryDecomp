#!/bin/bash
# segx.sh nombre min max: cola de estructura desde el estado integrado
cd /home/claude/thelaststorydecomp; python3 tools/decomp/clasdiff.py --json /tmp/cd3.json >/dev/null; : > /tmp/libres3.txt
python3 - "$@" <<'P'
import sys
n,a,b=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
src=open('/home/claude/agentes/haz6.py').read().replace("/tmp/libres.txt","/tmp/libres3.txt").replace("cdp=sys.argv[1] if len(sys.argv)>1 else '/home/claude/scratch/cd_ini.json'","cdp='/tmp/cd3.json'").replace("if len(sys.argv)<2 else MW","if 0 else MW")
g={'__name__':'h'};exec(src,g)
g['w'](n,[f for f in g['F'] if a<=f['est']<=b and f['sz']>=1024],key=lambda f:-f['sz']/f['est'])
P
cp /home/claude/agentes/q$1.tsv /home/claude/agentes/ini/
