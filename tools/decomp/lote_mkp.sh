#!/bin/bash
export LOTE=${LOTE:-causas7-20261224}
# mkp.sh X hora_tope : prompt del agente de la cola X (extra en extra-X.md)
X=$1; EX=$(cat /home/claude/agentes/extra-$X.md 2>/dev/null)
cat > /home/claude/agentes/p$X.md <<P
Eres el agente de la cola $X del lote ${LOTE:-causas7-20261224} (decompilacion de The Last Story: cerrar funciones al 100 %).
1. Lee /home/claude/agentes/comun.md (en sus rutas, X = $X) y /home/claude/agentes/formas.md hasta la linea «SEGUNDA PARTE» (el resto, con grep).
2. Tu cola: /home/claude/agentes/q$X.tsv, ya en el orden de trabajo.
3. Tu copia: /home/claude/work-$X (rama agent-$X, ya compilada); referencia en /home/claude/ref-$X.
4. Hora tope: $2 UTC. Usa todo tu tiempo: las colas anteriores pararon 10 minutos antes con funciones sin mirar. Es la ultima tanda del lote: a la hora tope todo en commits. Escribe el resumen en los ultimos 5 minutos.
Lo de «La estructura» de comun.md manda sobre lo demas: cuenta trozos con estdiff.py y empieza por las de pocos trozos.
$EX
Barrido de \`const\` en la firma (cabecera de \`tools/decomp/constadd.py\`): sus aciertos en tus unidades van primero, \`grep MEJORA /home/claude/scratch/const1.txt /home/claude/scratch/const2.txt\` (m = metodo const; numeros = indice del parametro; (est, raw)).
La primera tanda cerro bastante estructura: merece la pena. Las formas nuevas de \`nueva-*.md\` son lo que mas ha rendido; leelas enteras.
Al terminar: fin-$X y el resumen corto que pide comun.md.
P
