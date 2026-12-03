#!/bin/bash
# mkp.sh X [tope_h] [extra]: prompt del agente de la cola X
X=$1; T=${2:-2}; EX=$3
cat > /home/claude/agentes/p$X.md <<P
Eres el agente de la cola $X del lote bajas-20261202 (funciones de The Last Story por debajo del 90 %).
1. Lee /home/claude/agentes/comun.md (en sus rutas, X = $X) y /home/claude/agentes/q$X.md (tu tabla de funciones y las notas de otras colas que citan tus unidades).
2. Tu copia: /home/claude/work-$X (rama agent-$X, build y referencia ya hechos en /home/claude/ref-$X). Ejecuta \`date\` al empezar y apunta la hora en docs/bajas-20261202-q$X.md. Tope: unas $T h desde ese inicio.
3. Orden: primero las funciones al 0 % y por debajo del 50 % (comprobar si el fuente esta completo y hace lo mismo que el original; completar lo que falte), despues las demas de mayor a menor porcentaje (las mas cercanas al 100 % primero), saltando los bloqueos sin idea nueva.
$EX
Al terminar, responde solo con el resumen corto que pide comun.md.
P
echo /home/claude/agentes/p$X.md
