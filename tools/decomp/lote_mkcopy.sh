#!/bin/bash
# mkcopy.sh X: copia de la rama de integracion para la cola X
set -e
X=$1; R=/home/claude/thelaststorydecomp; W=/home/claude/work-$X
[ -e $W ] && { echo "existe $W"; exit 1; }
cp -a $R $W && rm -f $W/.ninja_deps
cd $W && git checkout -q -b agent-$X
mkdir -p /home/claude/scratch-$X/tmp
sed "s#cd [^ ]*#cd $W#" /home/claude/scratch/conf.sh > /home/claude/scratch-$X/conf.sh
cp /home/claude/scratch/pct.sh /home/claude/scratch-$X/ 2>/dev/null || true
bash /home/claude/scratch-$X/conf.sh >/dev/null 2>&1
python3 /home/claude/agentes/nostr.py
timeout 590 ninja -j2 2>&1 | grep -E "main.dol|FAILED" | head -3
REF=/home/claude/ref-$X TMPDIR=/home/claude/scratch-$X/tmp tools/decomp/mkref.sh | tail -1
