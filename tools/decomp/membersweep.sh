#!/bin/bash
# membersweep.sh: tries each candidate of $TMPDIR/cands.txt ("<def.cpp> <Class> <self> <n> <header>" per line) (def class self n header); keeps the ones that build
cd /home/claude/thelaststorydecomp
while read def cls self n hdr; do
  case "$cls" in D2A_Layout_unk|Camera|GameCamera|EnemyTask|GimmickCommon|CharaStatus|CharaParam_unk|Task|GraphicsDevice_unk|D2A_Task|Model|IRenderLayer|RenderConfig|XsfCurveSet_unk) continue;; esac
  anchor=$(python3 -c "
import re,sys
s=open('$hdr').read()
m=re.search(r'^(?:class|struct) $cls\b[^;{\n]*\{\n(?:public:\n)?',s,re.M)
print(m.group(0) if m and s.count(m.group(0))==1 else '',end='')")
  [ -z "$anchor" ] && { echo "SKIP $cls (anchor)"; continue; }
  anchor="$anchor"$'\n'
  git stash -q 2>/dev/null; git stash pop -q 2>/dev/null
  out=$(tools/decomp/memberconv.sh $def $hdr "$anchor" ${hdr#include/} $self $cls 2>&1 | grep -v "^callers")
  if [ -n "$out" ]; then echo "FAIL $cls: $(echo "$out" | grep -m1 -A3 'Error\|inline copy' | tr '\n' ' ' | cut -c1-160)"; git checkout -q -- src include config; continue; fi
  obj=build/SLSP01/src/${def#src/}; obj=${obj%.cpp}.o
  python3 tools/decomp/tomember.py --syms $obj $(cat ${TMPDIR:-/tmp}/last_fns.txt) | grep "^?" && { echo "FAIL $cls (syms)"; git checkout -q -- src include config; continue; }
  git add -A src include config; git commit -qm "WIP $cls members"; echo "OK $cls $(cat ${TMPDIR:-/tmp}/last_fns.txt | wc -w)"
done < ${TMPDIR:-/tmp}/cands.txt
