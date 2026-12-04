#!/bin/bash
cd /home/claude/scratch/f6
TRY_OUT=/tmp/f6.o TRY_HEAD=6 /home/claude/thelaststorydecomp/tools/decomp/tryv.sh $1 > out.txt
grep -q "Error" out.txt && { grep -B2 -A3 Error out.txt | head -8; exit; }
python3 - <<'P'
import re
cur=None;res={}
for l in open('/home/claude/scratch/f6/out.txt'):
    m=re.match(r'[0-9a-f]+ <(\S+)>:',l)
    if m: cur=m.group(1);res[cur]=[];continue
    m=re.search(r'\t(addi|stwu)\s+(r\d+),r1,(-?\d+)',l)
    if m and cur: res[cur].append('%s=%s'%(m.group(2),m.group(3)))
    m=re.search(r'R_PPC_REL24\t(\S+)',l)
    if m and cur: res[cur].append('bl:'+m.group(1))
for k,v in res.items(): print(k.split('__')[0],' '.join(v))
P
