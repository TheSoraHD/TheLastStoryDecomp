#!/bin/bash
# pon.sh X: pone la copia X (ya integrada y limpia) al dia con la rama de integracion, con su build
set -e
M=/home/claude/thelaststorydecomp; W=/home/claude/work-$1; cd $W
[ -z "$(git status --short | grep -v '^??')" ] || { echo "SUCIO $1"; git status --short | head -5; exit 1; }
git fetch -q $M ${LOTE:?}; git merge -q --ff-only FETCH_HEAD
rsync -a --delete $M/build/ build/; for d in src include config libs tools; do rsync -a $M/$d/ $d/; done
for f in build.ninja objdiff.json; do cp -p $M/$f .; done; sed -i "s#$M#$W#g" build.ninja objdiff.json; cp -p $M/.ninja_log $M/.ninja_deps .; touch -r $M/build.ninja build.ninja
python3 tools/decomp/ninja_deps_mv.py $W $M $W; ninja -n | tail -1; cp build/SLSP01/report.json /home/claude/ref-$1/report.json; cp /home/claude/ref/labelcheck.txt /home/claude/ref/rep100.txt /home/claude/ref-$1/; git log --oneline -1
