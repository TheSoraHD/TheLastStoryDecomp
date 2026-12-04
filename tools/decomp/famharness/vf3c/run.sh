#!/bin/bash
cd /home/claude/scratch/f4
python3 - "$1" "$2" <<'P'
import sys
s=open(__import__('os').environ.get('BASE','base.cpp')).read().replace('//BODY',open(sys.argv[1]).read()).replace('//PRE',open(sys.argv[2]).read().split('@@MEM')[0]).replace('//MEM',(open(sys.argv[2]).read().split('@@MEM')+[''])[1])
open('t.cpp','w').write(s)
P
TRY_OUT=/tmp/f4.o TRY_HEAD=6 /home/claude/thelaststorydecomp/tools/decomp/tryv.sh t.cpp > out.txt
grep -q "Error" out.txt && { grep -B2 -A3 Error out.txt | head -8; exit; }
awk '/<g__2H2Fi>:/{f=1} f' out.txt | grep -v R_PPC | cut -f2- | sed 's/ *<.*//; s/[ \t]\+/ /g' | sed -n 2,40p | grep -v "^$" | tr '\n' ';'; echo
