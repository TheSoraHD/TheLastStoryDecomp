#!/bin/bash
# accsweep.sh <copy> <list> <log>: accgen.py (accumulate into the local / declaration split) and var.py on each
# "unit symbol" line of <list> inside the repo copy <copy>; one result line per function in <log>
# (mixto3-20261213). MIT licence.
G=$(cd "$(dirname "$0")" && pwd)/accgen.py
cd "$1" || exit 1
V=$(mktemp)
while read u s; do
  [ -f /home/claude/bg/stop ] && break
  grep -qF "$u $s " "$3" 2>/dev/null && continue
  n=$(python3 "$G" . $u "$s" $V 2>/dev/null)
  if [ -z "$n" ] || [ "$n" = "0" ]; then echo "$u $s NONE" >> "$3"; continue; fi
  r=$(timeout 2400 nice -n 5 python3 tools/decomp/var.py $u "$s" $V 2>&1 | grep -v "^$" | tr '\n' ' ')
  echo "$u $s $r" >> "$3"
  git checkout -q -- src
done < "$2"
rm -f $V
