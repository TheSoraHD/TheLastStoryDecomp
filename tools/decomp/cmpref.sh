#!/bin/bash
# cmpref.sh <units...>: per-function comparison of the current build against the reference report ($REF/report.json):
# fnstat.py of each unit (compiles the .o) and every function whose percent differs from the reference
# (uniones-20261130; rewritten from pendientes-20261129). Last line per unit: "<unit>: N worse, M better".
cd "$(dirname "$0")/../.."
REF=${REF:-/home/claude/ref}
for u in "$@"; do
python3 tools/decomp/fnstat.py "$u" 2>&1 | python3 -c '
import sys,json,re
u=sys.argv[1]; r=json.load(open(sys.argv[2])); ref={}
for x in r["units"]:
    if x["name"]=="main/"+u:
        for f in x.get("functions",[]): ref[int(f.get("metadata",{}).get("virtual_address",0))]=(f.get("fuzzy_match_percent",0),f["name"])
w=b=0
for l in sys.stdin:
    m=re.match(r"\s*(?:0x)?([0-9A-Fa-f]{8})\s+([\d.]+)",l)
    if not m: continue
    a=int(m.group(1),16); p=float(m.group(2))
    if a in ref and abs(ref[a][0]-p)>0.005:
        print("  %08X %.2f -> %.2f %s"%(a,ref[a][0],p,ref[a][1][:70])); w+=p<ref[a][0]; b+=p>ref[a][0]
print("%s: %d worse, %d better"%(u,w,b))' "$u" "$REF/report.json"
done
