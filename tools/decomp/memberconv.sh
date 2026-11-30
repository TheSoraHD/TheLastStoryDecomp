#!/bin/bash
# memberconv.sh <def.cpp> <header> <anchor> <include> <self> <Class>: tomember.py over the extern "C" self functions of Class in def.cpp, then builds the changed units (EXCL: functions to leave)
cd /home/claude/thelaststorydecomp
def=$1; hdr=$2; anchor=$3; inc=$4; self=$5; cls=$6
fns=$(grep -oE "^extern \"C\" [^(]*\bfn_8[0-9A-F]{7}\((const )?(\w+::)*$cls\* $self[,)]" $def | grep -oE "fn_8[0-9A-F]{7}" | sort -u | tr '\n' ' ')
for x in $EXCL; do fns=$(echo $fns | tr " " "\n" | grep -v "^$x$" | tr "\n" " "); done
echo "$fns" > ${TMPDIR:-/tmp}/last_fns.txt
for f in $fns; do d=$(grep -rln "^extern \"C\" [^;]*\b$f([^;]*[{]" src --include=*.cpp | grep -v "^$def$"); [ -n "$d" ] && { echo "inline copy of $f in: $d"; bad=1; }; done
[ -n "$bad" ] && exit 1
python3 tools/decomp/tomember.py --def $def --header $hdr --anchor "$anchor" --include $inc --self $self $fns | grep -v "^    "
for f in $(git diff --name-only | grep "^src/"); do u=${f#src/}; u=${u%.cpp}; u=${u%.c}; r=$(timeout 900 ninja build/SLSP01/src/$u.o 2>&1 | grep -B2 -A4 "^#   Error" | grep -v "10556" | head -7); [ -n "$r" ] && echo "== $u: $r"; done
