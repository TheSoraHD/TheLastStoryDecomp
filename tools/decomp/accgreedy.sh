#!/bin/bash
# accgreedy.sh <unit> <symbol> [rounds]: greedy hill climb with accgen.py variants (keeps the best variant of each
# round while it improves); leaves the best source in place (git diff to see it). Run in the repo root.
u=$1; s=$2; R=${3:-4}
V=$(mktemp)
for r in $(seq 1 $R); do
  n=$(python3 tools/decomp/accgen.py . $u "$s" $V)
  [ "$n" = "0" ] && break
  out=$(timeout 1800 python3 tools/decomp/var.py $u "$s" $V 2>&1)
  base=$(echo "$out" | awk '/^base/{print $2}')
  best=$(echo "$out" | awk -v b="$base" '$1 ~ /^[0-9]+$/ && $2+0 > bb+0 {bb=$2; k=$1} END{if (bb+0 > b+0) print k, bb}')
  echo "round $r base $base best $best"
  [ -z "$best" ] && break
  k=$(echo $best | cut -d' ' -f1)
  python3 tools/decomp/var.py $u "$s" $V --keep $k >/dev/null 2>&1
  rm -f src/$u.cpp.bak
  case "$best" in *" 100"*|*" 100.0"*) echo CLOSED; break;; esac
done
rm -f $V
