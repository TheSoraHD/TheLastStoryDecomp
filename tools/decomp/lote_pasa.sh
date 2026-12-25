#!/bin/bash
# pasa.sh: pasa work-M a la rama de integracion (ff), copia su build, comprueba y sube
cd /home/claude/thelaststorydecomp; [ -z "$(git status --short | grep -v '^??')" ] || { git status --short | head -3; exit 1; }
cp build/SLSP01/report.json /home/claude/scratch/prev.json
git fetch -q /home/claude/work-M agent-M && git merge -q --ff-only FETCH_HEAD || exit 1
bash /home/claude/agentes/igual.sh M; ninja > /tmp/pasa.log 2>&1; tail -1 /tmp/pasa.log; build/tools/dtk shasum -c config/SLSP01/build.sha1; python3 /home/claude/agentes/nostr.py; git status --short | head -3
python3 tools/decomp/regress.py build/SLSP01/report.json /home/claude/scratch/prev.json | tail -1
git push -q origin causas8-20261225 2>&1 | grep -v ^remote
[ "$(git rev-parse HEAD)" = "$(git ls-remote origin causas8-20261225 | cut -f1)" ] && echo "push OK $(git rev-parse --short HEAD)" || echo PUSH MAL
python3 -c "
import json;m=json.load(open('build/SLSP01/report.json'))['measures'];print('codigo %.2f enlazado %.2f'%(m['matched_code_percent'],m['complete_code_percent']))"; python3 /home/claude/agentes/met.py
