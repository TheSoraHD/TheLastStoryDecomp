#!/bin/bash
# cm.sh "mensaje": commit en work-M sin el string_table
cd /home/claude/work-M; python3 /home/claude/agentes/nostr.py; git add -A; git commit -qm "$1

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>"; git log --oneline -1 | cat
