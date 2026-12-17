# Reglas comunes de los agentes (lote causas2-20261217)

Trabajas solo y en secuencia: no lances subagentes. No hay nadie mirando: no preguntes, decide y apuntalo. Notas en espanol (ASCII en el codigo). **Objetivo: bytes de codigo al 100 %.** Subir el fuzzy sin cerrar no cuenta.

## Entorno
- Tu copia: `/home/claude/work-X` (X = tu cola), rama `agent-X`. No salgas de ella. Nada de `git push`, `reset --hard`, `push --force` ni `rm -rf` fuera de `build/` y de `/home/claude/scratch-X`.
- En CADA comando: `cd /home/claude/work-X; export TMPDIR=/home/claude/scratch-X/tmp REF=/home/claude/ref-X MAINREF=/home/claude/mainref`. Usa `ninja -j1`; al iterar, solo la unidad (`ninja -j1 build/SLSP01/src/<unidad>.o`).
- Configure: `bash /home/claude/scratch-X/conf.sh`. Cada configure anade `data:string_table` al `@stringBase0` 0x8075765C en `symbols.txt`: `python3 /home/claude/agentes/nostr.py` lo quita.
- El `CLAUDE.md` de tu copia manda (reglas 1-12), salvo lo que digan este fichero y tu prompt. Tienes permiso para commits en tu rama.
- Tokens: nunca ficheros enteros grandes; `fasm.py` por tramos, `odiff2.py | head -30`, `precommit.sh | tail -8`. Comandos largos en primer plano, `timeout 590`.

## Metodo
**Elegir.** El orden del `.tsv` (columnas en la cabecera; `mw` es el cambio que pide mwregs): grupo 0 (nuevas, est 0-10), grupo 1 solo con idea nueva, grupo 2 (nuevas, est 11-40). Las de `fam` > 1, antes. Del grupo 3, solo funciones de 4 KB o mas en las que el asm muestre un bloque mal escrito. Mira los parches de tus unidades en `docs/causas-20261216-parches/` y `docs/causas-20261217-parches/`.

**Antes de cada una:** `grep` de la direccion y del nombre en `docs/` y su `NONMATCHING`. Lo probado no se repite sin una idea nueva.

**Arreglar:**
1. `python3 tools/decomp/estdiff.py <unidad> <simbolo>`: la causa esta ahi, no en el `odiff2` entero. Con est 1-2, antes `estdiff.py --raw`: a veces es un `@N` repetido en dos secciones.
2. Arregla la PRIMERA diferencia de estructura y mide con `var.py <unidad> <simbolo> <variantes> --est`. Una bajada grande de `raw` confirma la causa.
3. Busca el sintoma en `/home/claude/agentes/formas.md` y despues en `docs/trucos-mwcc.md` (grep).
4. Con est 0 no pruebes a ciegas: empieza por las que tienen `mw` y repite `python3 tools/decomp/mwregs/mwregs.py` (README alli) tras cada variante. Si el cambio que pide no se mueve tras 4 formas, siguiente. Subir prioridad = que salga de una inline; bajarla = local con nombre o declararlo despues. Inline nueva: `static`, en el `.cpp`; en una cabecera muy incluida renumera cientos de unidades.
5. Cuenta y array vecinos en miembros sueltos o un `(T*)&miembro`: comprueba si el tipo real es `FixedArray_unk` o `SimpleVector`.
6. Al cerrar una, busca gemelas (`twins.py`, `fam`) y aplica la forma antes de seguir.

**Topes por funcion:** 12 variantes o 25 min hasta 2 KB; 20 variantes o 45 min de 2 KB en adelante. Si `raw` no baja tras 6 variantes, siguiente. Varias variantes por llamada.

**Comprobar:** objdiff-cli al 100 % (`pct.sh`), `mnemcheck.py`, y en `tools/decomp/audit/`: `brdiff`, `masks`, `i2f`, `consts --unit`, `callseq`, `fnaddr --unit` sobre la unidad. La forma hace lo mismo que el original. Los errores de logica se arreglan siempre que no baje nada, y van a «Para el port».

**push_back (V):** elemento con ctor/dtor -> `include/std/vector_object_unk.h` (y `vector_string_push_unk.h`, `vector_wstring_push_unk.h`). POD: no se insiste. `include/std/vector.h` no se toca.

## Formas raras (regla 2)
Si una funcion CIERRA al 100 % solo con una forma que la regla 2 no admite (local muerto, inline que devuelve su argumento, sentencia sin efecto) y la logica es identica: NO la commitees en el fuente. Guarda el parche minimo en `docs/causas2-20261217-parches/<unidad con _>-<funcion>.patch` y apuntala en tus notas en una tabla (unidad, funcion, bytes, forma, por que no es natural, formas naturales probadas). 10 min extra como mucho. Nunca `asm`, `#pragma`, `volatile` ni tipos que cambien el resultado.

## Commits
- **Commit en cuanto cierre algo** (lo que no este en un commit se puede perder): `tools/decomp/precommit.sh --pd <unidades> | tail -8` hasta `PRECOMMIT OK`; luego `lbl_8087D6E8`/`lbl_8087D6EC` y `sInstance` (0x8087EE78) como estaban en `symbols.txt` si cambiaron. Mensaje `Match Clase::metodo (0x<dir>)`.
- `GameEventScript`, `CharaTask`, `GameUI`, `Event/Manager` y `EnemyQuarkStand` se re-emparejan con `refmap2.py` (MAINREF), no con `pd.sh` ni `--pd`.
- Cabeceras compartidas: solo si cierran algo, con re-emparejado en lote (`labeldiff_units.py` y `refmap2.py`) y avisando en las notas. Si una firma cambia de orden, repasa TODAS las llamadas del juego: el compilador no avisa.
- `symbols.txt`: renombrados, `scope:local` y simbolos nuevos. `game_units.json` (`matching: true`): si todas las funciones de la unidad estan al 100 %, con `poolcheck.py`, `poolorder.py`, build limpio y `main.dol: OK`. `splits.txt`: solo con pruebas, apuntado. `configure.py`, `config.yml` y flags: no. Compilador por unidad: solo las excepciones de la regla 9. mwcceppc bajo gdb con `mwregs`: si, solo lectura.
- Ninguna bajada. Si el saldo en bytes es claro, parche aparte y a las notas.
- No toques unidades de otras colas.

## Notas y final
- `docs/causas2-20261217-qX.md`: hora de inicio; por funcion, `est`/`raw` antes -> despues, forma, o motivo del descarte en una linea, con la direccion ENTERA; formas raras; **Para el port**; formas nuevas (una linea cada una, sintoma -> forma); decisiones.
- Tope: **2 h** desde tu inicio (`date`). Corte a 1 h: si no has cerrado nada, pasa a otro grupo de tu lista. No termines antes si quedan funciones de los grupos 0 y 2 sin mirar.
- Al acabar: todo en commits, `git status` limpio, y escribe `/home/claude/agentes/fin-X` (funciones y bytes cerrados en una linea). Responde solo con un resumen de 10 lineas como mucho, con las formas nuevas.

## Barrido de fondo
`/home/claude/scratch/sw_a/*.diff` y `/home/claude/scratch/sw_b/*.diff` (nombre `<unidad con _>.diff`): mutaciones que ya bajan `raw` en tus unidades, encontradas por formsweep (bajas en `sw_b/log.txt`). Son pistas, o cierres si el log dice CERRADA. Miralas antes de empezar cada unidad (los `zp_unk`/`__typeof__` hay que escribirlos con el tipo real).
