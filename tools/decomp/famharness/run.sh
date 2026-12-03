#!/bin/bash
# run.sh <find-file> <body-file>: one line with the lookup region (from "li r30,0"/"beq" to "cmpwi r30,0")
cd /home/claude/scratch/f1
python3 - "$1" "$2" $3 <<'P'
import sys
s=open('base.cpp').read().replace('//FIND',open(sys.argv[1]).read()).replace('//PRE',open(sys.argv[3]).read() if len(sys.argv)>3 else '').replace('//BODY',open(sys.argv[2]).read().replace('self->','this->').replace('(self,','(this,'))
open('t.cpp','w').write(s)
P
TRY_OUT=/tmp/f1.o TRY_HEAD=5 /home/claude/thelaststorydecomp/tools/decomp/tryv.sh t.cpp > out.txt
grep -q "Error" out.txt && { grep -A3 Error out.txt | head -5; exit; }
awk '/^[0-9a-f]+ <Get2_unk/{f=1} f' out.txt | grep -v R_PPC | cut -f2- | sed 's/ *<.*//; s/[ \t]\+/ /g' | awk '/^cmpwi r2[0-9],0/{g=1} g' | head -${N:-28} | tr '\n' ';'; echo
