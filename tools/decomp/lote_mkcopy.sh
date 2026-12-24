#!/bin/bash
export LOTE=${LOTE:-causas7-20261224}
# mkcopy.sh X: copia de la rama de integracion para la cola X, sin recompilar nada (ninja_deps_mv.py); el arbol de origen tiene que estar al dia
set -e
X=$1; R=/home/claude/thelaststorydecomp; W=/home/claude/work-$X
[ -e $W ] && { echo "existe $W"; exit 1; }
cp -a $R $W
cd $W && git checkout -q -b agent-$X
python3 tools/decomp/ninja_deps_mv.py $W $R $W
mkdir -p /home/claude/scratch-$X/tmp
sed "s#cd [^ ]*#cd $W#" /home/claude/scratch/conf.sh > /home/claude/scratch-$X/conf.sh
cp /home/claude/agentes/q$X.tsv /home/claude/scratch-$X/ 2>/dev/null || true
echo "ninja: $(ninja -n | grep -c MWCC) unidades por compilar"
cp -a /home/claude/ref /home/claude/ref-$X && cp build/SLSP01/report.json /home/claude/ref-$X/report.json
