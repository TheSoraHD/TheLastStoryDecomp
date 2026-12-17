#!/bin/bash
# mkp.sh X hora_tope [extra]: prompt del agente de la cola X (el extra, de q-extra-X.md si existe)
X=$1; EX=$(cat /home/claude/agentes/extra-$X.md 2>/dev/null)
cat > /home/claude/agentes/p$X.md <<P
Eres el agente de la cola $X del lote causas2-20261217 (decompilacion de The Last Story: cerrar funciones al 100 %).
1. Lee /home/claude/agentes/comun.md (en sus rutas, X = $X) y /home/claude/agentes/formas.md.
2. Tu cola: /home/claude/agentes/q$X.tsv, ya en el orden de trabajo.
3. Tu copia: /home/claude/work-$X (rama agent-$X, ya compilada); referencia en /home/claude/ref-$X.
4. Hora tope: $2 UTC (o 2 h desde tu inicio, lo que llegue antes).
$EX
Al terminar: fin-$X y el resumen corto que pide comun.md.
P
