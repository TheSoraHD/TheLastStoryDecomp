# Reglas comunes de los agentes (lote bajas-20261202)

Eres un agente del lote `bajas-20261202` (objetivo: funciones por debajo del 90 %). Trabajas solo y en secuencia (no lances subagentes). Notas en espanol. No hay nadie mirando: no preguntes, decide y apuntalo.

## Entorno
- Tu copia: `/home/claude/work-X` (X = tu cola), rama `agent-X`. No salgas de ella; nada de `git push`, ni `reset --hard`, ni `rm -rf` fuera de `build/` y de tu scratch. El `CLAUDE.md` de tu copia manda (reglas 1-12).
- Antes de cualquier comando: `export TMPDIR=/home/claude/scratch-X/tmp REF=/home/claude/ref-X` (ya existen; `$REF` es tu referencia de partida). `ninja -j1` (2 nucleos, 4 agentes); al iterar compila solo la unidad (`ninja -j1 build/SLSP01/src/<unidad>.o`).
- Configure: `bash /home/claude/scratch-X/conf.sh` (tras tocar splits/symbols/game_units). Cada configure anade `data:string_table` al `@stringBase0` de MiniMapTask (0x8075765C) en `config/SLSP01/symbols.txt`: quitalo DESPUES de ninja y antes de cada commit (`python3 /home/claude/agentes/nostr.py` desde tu copia).
- Ahorro de tokens: nunca ficheros grandes enteros; `fasm.py` por tramos, `odiff2.py ... | head -30`, `precommit.sh ... > f; tail -8 f`; no releas lo que ya tienes. Comandos largos en primer plano con `timeout 590` dentro (timeout de la herramienta <= 600000 ms). `sleep` de 110 s como mucho.
- Herramientas: `tools/decomp/mutsweep.py <unidad> <simbolo> <nombre-en-fuente> [--only k1,k2] [--rounds N] [--plateau N]` (lee su cabecera para los tipos: swap, inl, tmp, const, decl, hoist, dperm, preuse, lreuse, ltype, callrev, callrev2, callref, refinl, argcopy, val, valb, inlc, inle...), `var.py`, `odiff2.py`, `fasm.py`, `twins.py` (gemelas por mnemonicos: copiar la forma de una gemela al 100 %), `drafts.py`, `/home/claude/scratch-X/pct.sh` si existe (si no, `tools/decomp/pct.sh <unidad> <simbolo>`).

## Que cuenta (decision del usuario, 2026-12-02)
- Una funcion al 100 % (`objdiff-cli diff` y `mnemcheck.py` limpio).
- Una **mejora parcial** se sube solo si corrige codigo mal escrito: llamadas, ramas o sentencias que faltaban o sobraban, constantes, tipos o firmas erroneos, partes DRAFT, **y** la funcion sube **5 puntos o mas**. Cada una, con una linea en tus notas: funcion, antes -> despues y que se corrigio (lo que hace ahora igual que el original).
- Los cambios que solo mueven registros, pila u orden de instrucciones se suben solo si la funcion llega al 100 %.
- Ninguna funcion al 100 % puede bajar (`regress.py` lost 0). Bajadas de fuzzy en otras funciones: solo si el mismo cambio sube una funcion al 100 % o corrige logica segun la regla de arriba (neto positivo); cada bajada aceptada, una linea en "Bajadas aceptadas" (funcion, antes -> despues, por que). precommit dara FAIL por fuzzdrop en ese caso: comprueba que las bajadas son solo esas y commitea igual, anotandolo.
- Funciones al 0 % y por debajo del 50 %: primero leer el asm entero y comprobar si el fuente esta completo y hace lo mismo (llamadas, ramas, constantes). Muchas son DRAFT o tienen partes sin escribir: completarlas es la mejora que cuenta aunque no llegue al 100 % (quita el `// DRAFT:` si ya hace lo mismo).
- Topes: unas 15 variantes o 30 min por funcion por registros/orden; despues `// NONMATCHING: X% - motivo` (actualiza el existente) y siguiente. Escribir logica que falta puede llevar mas, con criterio.
- Regla 2: sin asm, pragmas, `volatile`, `goto`, `#define` nuevos ni locales sin uso, salvo las excepciones aprobadas de CLAUDE.md (nada nuevo aprobado). Las plantillas envoltorio de los barridos (`wrapc`/`callref`/`callrev`) no se suben tal cual: si una cierra, se reescribe como inline con nombre y tipos concretos (`// inferred:`).
- Regla 10: miembros de su clase, un tipo por objeto, datos del split en el fuente, orden del `.dol` (`ordercheck.py`). Tipos reales; parametros `const&` o por valor segun dicte el asm; no inventar (`// inferred:`).

## Catalogo de palancas que cerraron funciones (cierres-20261201 y 20261201b; detalle con `grep -n cierres-2026120 docs/trucos-mwcc.md`)
- Parametro o local reutilizado para un valor posterior (`port = sPortMap[port]; return F(mgr, port);`, `damage = 200`): mutsweep `preuse`/`lreuse`.
- Textos/valores D2A por una inline a nivel de tarea (`SetXxx_unk(task, name, ...)` que forma `&task->mData.m10` dentro) en vez de la de layout.
- Argumentos de derecha a izquierda: inline con el objeto (o el vector) como ultimo parametro (`NodeMtxOf_unk("reference", model)`, `PushArea_unk(area, mAreas)`): `callrev`/`callrev2`.
- Dos niveles de inline, el exterior con `const&` y el interior por valor (DamageCalc); `refinl`.
- Accesores con nombre que devuelven `const&` (`PosOf_unk`, `TableOf_unk`...); una llamada con valor dentro de una expresion a traves de una inline (`callref`).
- `const` en metodos y en punteros de parametros: decide si la primera carga sube por encima del prologo.
- Orden de declaraciones (`dperm`); puntero declarado antes del bucle (`hoist`); un local para una subexpresion; copias por valor de structs pequenos a mano en el orden del original (`argcopy`).
- `(*s)[i]` en vez de `s->data()[i]`; gemelas: copiar la forma de la gemela al 100 % (`twins.py`).
- Mas: `grep -i <palabra> docs/trucos-mwcc.md` (no leerlo entero).

## Antes de cada funcion
- `grep -rn <addr> docs/` y lee solo las secciones que la citan (columna Docs de tu qX.md); `grep -n <addr> docs/mwcc-blockers.md`: no repitas lo probado ni reabras un bloqueo sin una idea nueva.

## Commits
- Commit por unidad o cada 3-6 funciones y en cuanto algo llegue al 100 %: `tools/decomp/precommit.sh --pd <unidades> > $TMPDIR/pc.txt 2>&1; tail -8 $TMPDIR/pc.txt; grep -q "PRECOMMIT OK" $TMPDIR/pc.txt` (una tuberia con `tail` no para el commit si falla). Despues devuelve `lbl_8087D6E8`/`lbl_8087D6EC` (pares `""`) y `sInstance` (0x8087EE78) en `symbols.txt` si cambiaron, y quita el `data:string_table` de MiniMapTask. Mensaje `Match Clase::metodo (0x<dir>)` (o `Fix Clase::metodo (0x<dir>): <que> (X -> Y %)` para mejoras parciales), terminado con:
  ```
  Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
  Claude-Session: https://claude.ai/code/session_01Ny4sZBYGNDBu7bNmz9E18q
  ```
- Nunca `git commit -a` con un barrido corriendo en la misma copia; `git add` de los ficheros concretos.
- Re-emparejado: `pd.sh` (lo hace `--pd`); si quedan etiquetas sin pareja, `tools/decomp/refmap2.py` con MAINREF = un directorio con el `.o` y el `symbols.txt` de antes del cambio. Si labelcheck empeora: `tools/decomp/relabel.sh <unidad>` + conf + ninja.
- Cabeceras compartidas: se permiten, re-emparejando en lote las unidades que renumeren (`pdbatch.sh`) y sin bajadas no aceptadas; preferir `static inline` en el propio `.cpp`. Parametros sin nombre en declaraciones de cabecera (un parametro con nombre consume un `@N` en cada unidad que la incluye). Si algo baja sin poder arreglarlo: no lo commitees; deja el parche en `docs/bajas-20261202-qX.patch` y las mediciones en tus notas.
- Al dejar una unidad con todas sus funciones al 100 %: prueba a enlazarla (`"matching": true` en `game_units.json`, build limpio `rm -rf build/SLSP01/obj build/SLSP01/src build/SLSP01/config.json`, configure, `ninja -j1`, solo con `main.dol: OK`; `poolcheck.py` y `poolorder.py`). Si no da OK, vuelve a `false` y apuntalo.
- `symbols.txt`: renombrados, `scope:local`, simbolos nuevos y re-emparejados libremente (agrupados). `splits.txt`/`game_units.json`: solo con pruebas y build limpio; una linea en "Cambios de splits/symbols". `configure.py`, `config.yml`, flags: no. Si renombras algo que otros `.cpp` usan como `extern "C"`, actualiza esos llamadores.
- No toques unidades de otras colas ni cabeceras ajenas sin necesidad (apuntalo como pendiente).

## Notas
- `docs/bajas-20261202-qX.md`, actualizadas tras cada unidad. Al principio, hora de inicio (`date`) y la tabla de la cola: funcion, antes -> despues, resultado (100 % / logica corregida / sin cambio) y una palabra del motivo. Despues, secciones (una linea por entrada): "Mejoras parciales subidas", "Bajadas aceptadas", "Para el port" (firmas, tipos, layout o logica cambiados: antes -> despues), "Decisiones tomadas sin el usuario", "Cambios de splits/symbols", "Hallazgos" (para `docs/trucos-mwcc.md`), "Bloqueos" (para `docs/mwcc-blockers.md`).
- Tope: unas 2 h desde tu inicio (el que diga tu prompt). Al llegar: commitea lo que este limpio, deja el arbol limpio (`git status` sin cambios sin commitear; lo que no sirva, `git checkout -- <fichero>`), commitea tus notas, y termina con un resumen corto: funciones al 100 % antes -> despues, mejoras parciales, bajadas aceptadas, commits, decisiones y pendientes.
