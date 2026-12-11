#!/bin/bash
# probesweep.sh <copy> <kind> <list> <log>: runs probegen.py <kind> and var.py on each "unit symbol" line of
# <list> inside the repo copy <copy> (not the working repo: var.py edits src/), appending one result line per
# function to <log> (base and every variant); stops when /home/claude/bg/stop exists (casi100-20261211).
# MIT licence.
G=$(cd "$(dirname "$0")" && pwd)/probegen.py
cd "$1" || exit 1
V=$(mktemp)
while read u s; do
  [ -f /home/claude/bg/stop ] && break
  grep -q "^$u $s " "$4" 2>/dev/null && continue
  n=$(python3 "$G" . $u $s $V $2 2>/dev/null)
  if [ -z "$n" ] || [ "$n" = "0" ]; then echo "$u $s NONE" >> "$4"; continue; fi
  r=$(timeout 1500 nice -n 10 python3 tools/decomp/var.py $u $s $V 2>&1 | grep -v "^$" | tr '\n' ' ')
  echo "$u $s $r" >> "$4"
  git checkout -q -- src
done < "$3"
rm -f $V
