#!/bin/bash
# integ.sh [report_agente]: configure + ninja + nostr + regress/fuzzdrop contra /home/claude/ref (y el report del agente) + labelcheck/rep100 + met
cd /home/claude/thelaststorydecomp
bash /home/claude/scratch/conf.sh >/dev/null 2>&1
rm -f build/SLSP01/main.dol
timeout 590 ninja > /tmp/integ_ninja.log 2>&1; grep -E "main.dol|FAILED|error:" /tmp/integ_ninja.log | head -5
echo "avisos $(grep -ci warning /tmp/integ_ninja.log)"
python3 /home/claude/agentes/nostr.py
python3 tools/decomp/regress.py build/SLSP01/report.json /home/claude/ref/report.json | tail -1
python3 tools/decomp/fuzzdrop.py build/SLSP01/report.json /home/claude/ref/report.json | tail -1
[ -f /home/claude/scratch/prev.json ] && { echo "vs prev:"; python3 tools/decomp/regress.py build/SLSP01/report.json /home/claude/scratch/prev.json | tail -1; python3 tools/decomp/fuzzdrop.py build/SLSP01/report.json /home/claude/scratch/prev.json | tail -1; }
[ -n "$1" ] && { echo "vs agente:"; python3 tools/decomp/regress.py build/SLSP01/report.json $1 | tail -1; python3 tools/decomp/fuzzdrop.py build/SLSP01/report.json $1 | tail -1; }
python3 tools/decomp/labelcheck.py $(cat /home/claude/ref/units.txt) > /tmp/lc.txt 2>&1; echo "labelcheck $(wc -l < /tmp/lc.txt) (ref $(wc -l < /home/claude/ref/labelcheck.txt))"
python3 tools/decomp/rep100.py 2>&1 | tail -1
python3 /home/claude/agentes/met.py
