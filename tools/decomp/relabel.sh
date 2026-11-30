#!/bin/bash
# relabel.sh <units...>: re-pairs the @N of symbols.txt with refmap2.py against $MAINREF in batches of 25 units
# (timeout 590 each), then dollarfix.py and symguard.sh (uniones-20261130; rewritten from pendientes-20261129).
cd "$(dirname "$0")/../.."
export MAINREF=${MAINREF:-/home/claude/mainref}
cp config/SLSP01/symbols.txt ${TMPDIR:-/tmp}/relabel_sym.bak
U=("$@"); N=${#U[@]}; i=0
while [ $i -lt $N ]; do
    timeout 590 python3 tools/decomp/refmap2.py "${U[@]:$i:25}" | tail -1
    i=$((i+25))
done
printf "%s\n" "$@" > ${TMPDIR:-/tmp}/relabel_units.txt
python3 tools/decomp/dollarfix.py ${TMPDIR:-/tmp}/relabel_units.txt | tail -1
tools/decomp/symguard.sh ${TMPDIR:-/tmp}/relabel_sym.bak
