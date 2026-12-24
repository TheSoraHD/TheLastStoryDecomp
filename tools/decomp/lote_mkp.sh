#!/bin/bash
export LOTE=${LOTE:-causas6-20261224}
# mkp.sh X hora_tope : prompt del agente de la cola X (extra en extra-X.md)
X=$1; EX=$(cat /home/claude/agentes/extra-$X.md 2>/dev/null)
cat > /home/claude/agentes/p$X.md <<P
Eres el agente de la cola $X del lote ${LOTE:-causas6-20261224} (decompilacion de The Last Story: cerrar funciones al 100 %).
1. Lee /home/claude/agentes/comun.md (en sus rutas, X = $X) y /home/claude/agentes/formas.md hasta la linea «SEGUNDA PARTE» (el resto, con grep).
2. Tu cola: /home/claude/agentes/q$X.tsv, ya en el orden de trabajo.
3. Tu copia: /home/claude/work-$X (rama agent-$X, ya compilada); referencia en /home/claude/ref-$X.
4. Hora tope: $2 UTC. Usa todo tu tiempo: las colas anteriores pararon 10 minutos antes con funciones sin mirar. Escribe el resumen en los ultimos 5 minutos.
$EX
Al terminar: fin-$X y el resumen corto que pide comun.md.
P
