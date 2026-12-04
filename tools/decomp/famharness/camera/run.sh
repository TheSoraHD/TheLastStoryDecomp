#!/bin/bash
# run.sh body pre : prints the instructions of f with r1/r5/r6/r7 bases, one line
cd /home/claude/scratch/f2
python3 - "$1" "$2" <<'P'
import sys
s=open(__import__('os').environ.get('BASE','base.cpp')).read().replace('//BODY',open(sys.argv[1]).read()).replace('//PRE',open(sys.argv[2]).read().split('@@POST')[0] if len(sys.argv)>2 else '').replace('//POST',(open(sys.argv[2]).read().split('@@POST')+[''])[1] if len(sys.argv)>2 else '')
open('t.cpp','w').write(s)
P
TRY_OUT=/tmp/f2.o TRY_HEAD=6 /home/claude/thelaststorydecomp/tools/decomp/tryv.sh t.cpp > out.txt
grep -q "Error" out.txt && { grep -B2 -A3 Error out.txt | head -8; exit; }
awk '/^[0-9a-f]+ <f__2T2Fv>/{f=1} f' out.txt | grep -v R_PPC | cut -f2- | sed 's/ *<.*//; s/[ \t]\+/ /g' | grep -E "0x4d8|1240|r5|stw r[0-9]+,0\(|addi" | head -40 | tr '\n' ';'; echo
