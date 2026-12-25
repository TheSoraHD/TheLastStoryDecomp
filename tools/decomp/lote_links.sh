#!/bin/bash
# links.sh X: en work-INT, linktest de las unidades de la cola X al 100 % y sin marcar
cd /home/claude/work-INT; python3 - > /tmp/cand.txt <<'P'
import json
r=json.load(open('build/SLSP01/report.json'))
for u in r['units']:
    m=u['measures']
    if u.get('metadata',{}).get('complete'): continue
    if int(m.get('total_code',0))and m.get('matched_functions')==m.get('total_functions'): print(u['name'][5:],m.get('total_code'))
P
cat /tmp/cand.txt | while read u n; do echo "$u $n $(timeout 200 python3 tools/decomp/linktest.py $u 2>&1 | tail -1 | cut -c1-100)"; done
