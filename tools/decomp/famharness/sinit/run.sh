#!/bin/bash
cd /home/claude/scratch/f3
python3 - "$1" "$2" <<'P'
import sys
s=open('base.cpp').read().replace('//BODY',open(sys.argv[1]).read()).replace('//PRE',open(sys.argv[2]).read())
open('t.cpp','w').write(s)
P
TRY_OUT=/tmp/f3.o TRY_HEAD=6 /home/claude/thelaststorydecomp/tools/decomp/tryv.sh t.cpp > out.txt
grep -q "Error" out.txt && { grep -B2 -A3 Error out.txt | head -8; exit; }
awk '/<__sinit/{f=1} f' out.txt | grep -v R_PPC | cut -f2- | sed 's/ *<.*//; s/[ \t]\+/ /g' | tail -12 | tr '\n' ';'; echo
