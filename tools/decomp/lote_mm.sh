#!/bin/bash
# mm.sh <copia_ref|-> [unidades...]: en work-M: configure, ninja, re-empareja las unidades con etiquetas malas (con la copia dada para las indicadas y mainref para el resto), repite
cd /home/claude/work-M; export TMPDIR=/home/claude/scratch-M/tmp REF=/home/claude/ref-M
b() { bash /home/claude/scratch-M/conf.sh > /dev/null 2>&1; python3 /home/claude/agentes/nostr.py; timeout 1500 ninja -j3 > /tmp/mm.log 2>&1; grep -E 'main.dol:|FAILED|rror:|undefined' /tmp/mm.log | head -8; }
lc() { python3 tools/decomp/labelcheck.py $(cat /home/claude/ref/units.txt) > /tmp/lcM.txt 2>&1; diff /home/claude/ref/labelcheck.txt /tmp/lcM.txt | grep '^>' | awk '{print $2}'; }
C=$1; shift; b
[ "$C" != - ] && MAINREF=/home/claude/work-$C python3 tools/decomp/refmap2.py "$@" | tail -1
U=$(lc); if [ -n "$U$*" ]; then echo "mal: $(echo $U | wc -w)"; [ -n "$U" ] && MAINREF=/home/claude/mainref tools/decomp/relabel.sh $U 2>&1 | grep -v symguard | tail -2; MAINREF=/home/claude/mainref python3 tools/decomp/refmap2.py game/GameSaveData_unk | tail -1; MAINREF=/home/claude/mainref python3 /home/claude/agentes/relocfix.py; b; fi
python3 tools/decomp/regress.py build/SLSP01/report.json $REF/report.json | tail -n +2 | cut -c1-200; python3 tools/decomp/fuzzdrop.py build/SLSP01/report.json $REF/report.json | tail -4 | cut -c1-200
echo "avisos ult. pasada $(grep -ci warning /tmp/mm.log)"; lc; python3 tools/decomp/rep100.py | tail -1; python3 /home/claude/agentes/met.py; date +%H:%M
