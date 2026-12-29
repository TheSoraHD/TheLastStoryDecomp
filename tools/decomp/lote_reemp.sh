#!/bin/bash
# reemp.sh: re-empareja en la rama lo que labelcheck da peor que la referencia, reconstruye y repite las comprobaciones
cd /home/claude/thelaststorydecomp; export REF=/home/claude/ref MAINREF=/home/claude/mainref
lc() { python3 tools/decomp/labelcheck.py $(cat $REF/units.txt) > /tmp/lc.txt 2>&1; diff <(sort $REF/labelcheck.txt) <(sort /tmp/lc.txt) | grep '^>' | awk '{print $2}'; }
U=$(lc); [ -n "$U" ] && tools/decomp/relabel.sh $U 2>&1 | tail -2
python3 tools/decomp/refmap2.py game/GameSaveData_unk | tail -1; python3 /home/claude/agentes/relocfix.py
rm -f build/SLSP01/main.dol; timeout 400 ninja > /tmp/n.log 2>&1; grep -E "main.dol|FAILED|rror:" /tmp/n.log | head -4; python3 /home/claude/agentes/nostr.py
echo "peor: $(lc)"; python3 tools/decomp/rep100.py | tail -1
python3 tools/decomp/regress.py build/SLSP01/report.json $REF/report.json | tail -1; python3 tools/decomp/fuzzdrop.py build/SLSP01/report.json $REF/report.json | tail -1
python3 -c "
import json;m=json.load(open('build/SLSP01/report.json'))['measures'];print(m['matched_code_percent'],m['complete_code_percent'],m['complete_data_percent'],m['matched_functions'],m['complete_units'])"; date
