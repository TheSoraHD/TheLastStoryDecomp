#!/bin/bash
# remp.sh X unidades...: re-empareja con refmap2 usando la copia de X como referencia y vuelve a medir
export MAINREF=/home/claude/work-$1; X=$1; shift; cd /home/claude/thelaststorydecomp
python3 tools/decomp/refmap2.py "$@" | tail -1; python3 tools/decomp/labelcheck.py "$@"
cp build/SLSP01/report.json /home/claude/scratch/prev2.json; bash /home/claude/agentes/integ.sh /home/claude/work-$X/build/SLSP01/report.json
diff <(sort /home/claude/ref/labelcheck.txt) <(sort /tmp/lc.txt)
