#!/bin/bash
# fullcheck.sh: ninja -k0, dollar2 + relabel of the units labelcheck lists, configure, ninja, regress/fuzzdrop/labelcheck against $REF (/home/claude/ref)
cd /home/claude/thelaststorydecomp
timeout 590 ninja -k 0 > ${TMPDIR:-/tmp}/nF.log 2>&1; grep FAILED ${TMPDIR:-/tmp}/nF.log | grep -v "build/SLSP01/ok\|main.dol\|main.elf" && exit 1
python3 tools/decomp/mangfix.py --apply $(cat /home/claude/ref/units.txt) | tail -1
python3 tools/decomp/dollar2.py $(cat /home/claude/ref/units.txt)
python3 tools/decomp/labelcheck.py $(cat /home/claude/ref/units.txt) 2>&1 | awk '{print $1}' > ${TMPDIR:-/tmp}/lcu.txt
echo "lc units: $(wc -l < ${TMPDIR:-/tmp}/lcu.txt)"
tools/decomp/relabel.sh $(cat ${TMPDIR:-/tmp}/lcu.txt) 2>&1 | grep -v "^+" | tail -3
tools/decomp/conf_cloud.sh >/dev/null 2>&1; rm -f build/SLSP01/main.dol
timeout 590 ninja > ${TMPDIR:-/tmp}/nF.log 2>&1; grep -E "FAILED|main.dol" ${TMPDIR:-/tmp}/nF.log
python3 tools/decomp/regress.py build/SLSP01/report.json /home/claude/ref/report.json | tail -1
python3 tools/decomp/fuzzdrop.py build/SLSP01/report.json /home/claude/ref/report.json | tail -12 | cut -c1-150
python3 tools/decomp/labelcheck.py $(cat /home/claude/ref/units.txt) 2>&1 | diff - /home/claude/ref/labelcheck.txt | head -5
