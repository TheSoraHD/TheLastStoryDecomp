#!/bin/bash
# memberone.sh <def.cpp> <Class> <self> <header>: memberconv.sh with the anchor found in the header (EXCL as memberconv)
cd /home/claude/thelaststorydecomp
def=$1; cls=$2; self=$3; hdr=$4
anchor=$(python3 -c "
import re
s=open('$hdr').read()
m=re.search(r'^(?:class|struct) $cls\b[^;{\n]*\{\n(?:public:\n)?',s,re.M)
print(m.group(0) if m and s.count(m.group(0))==1 else '',end='')")
[ -z "$anchor" ] && { echo "no anchor"; exit 1; }
anchor="$anchor"$'\n'
EXCL="$EXCL" tools/decomp/memberconv.sh $def $hdr "$anchor" ${hdr#include/} $self $cls 2>&1 | grep -v "^callers"
