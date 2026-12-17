#!/bin/bash
# mon.sh: una linea por copia: minutos desde el ultimo cambio de .ninja_log / de un fichero de src, y commits en la rama
now=$(date +%s); o="$(date +%H:%M)"
for w in /home/claude/work-*; do X=${w##*-}; [ -f $w/.ninja_log ] || continue
 m=$(( (now - $(stat -c %Y $w/.ninja_log)) / 60 )); c=$(git -C $w rev-list --count ${LOTE:-causas2-20261217}..agent-$X 2>/dev/null)
 o="$o $X:${m}m/${c}c"; done; echo "$o"
