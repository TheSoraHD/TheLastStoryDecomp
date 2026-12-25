#!/bin/bash
# igual.sh X: tras el merge, si el arbol es identico al de la copia X, copia su build en vez de recompilar
R=/home/claude/thelaststorydecomp; W=/home/claude/work-$1; cd $R
[ "$(git rev-parse HEAD^{tree})" = "$(git -C $W rev-parse HEAD^{tree})" ] || { echo "arboles distintos"; exit 1; }
rsync -a --delete $W/build/ $R/build/ && for d in src include config libs; do rsync -a $W/$d/ $R/$d/; done
for f in build.ninja objdiff.json; do cp -p $W/$f $R/$f; done; sed -i "s#$W#$R#g" build.ninja objdiff.json; cp -p $W/.ninja_log $W/.ninja_deps $R/; touch -r $W/build.ninja build.ninja
python3 tools/decomp/ninja_deps_mv.py $R $W $R; ninja -n | grep -c MWCC
