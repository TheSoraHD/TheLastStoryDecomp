# Reglas comunes de los agentes (lote causas5-20261223)

Trabajas solo y en secuencia: no lances subagentes. No hay nadie mirando: no preguntes, decide y apuntalo. Notas en espanol (ASCII en el codigo). **Objetivo: bytes de codigo al 100 %.** Subir el fuzzy sin cerrar no cuenta.

## Entorno
- Tu copia: `/home/claude/work-X` (X = tu cola), rama `agent-X`. No salgas de ella. Nada de `git push`, `reset --hard`, `push --force` ni `rm -rf` fuera de `build/` y de `/home/claude/scratch-X`.
- En CADA comando: `cd /home/claude/work-X; export TMPDIR=/home/claude/scratch-X/tmp REF=/home/claude/ref-X MAINREF=/home/claude/mainref`. Usa `ninja -j1`; al iterar, solo la unidad (`ninja -j1 build/SLSP01/src/<unidad>.o`).
- Configure: `bash /home/claude/scratch-X/conf.sh`. Cada configure anade `data:string_table` al `@stringBase0` 0x8075765C en `symbols.txt`: `python3 /home/claude/agentes/nostr.py` lo quita.
- El `CLAUDE.md` de tu copia manda (reglas 1-12), salvo lo que digan este fichero y tu prompt. Tienes permiso para commits en tu rama.
- Tokens: nunca ficheros enteros grandes; `fasm.py` por tramos, `odiff2.py | head -30`, `precommit.sh | tail -8`. Comandos largos en primer plano, `timeout 590`.

## Metodo
**Elegir.** El orden del `.tsv` (columnas en la cabecera; `mw` es el cambio que pide mwregs): grupo 0 (nuevas, est 0-10), grupo 2 (nuevas, est 11-40) y grupo 1 (ya vistas) solo con idea nueva o con parche PISTA o parcial. Las de `fam` > 1, antes. El grupo 3 no esta en las listas.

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
Si una funcion CIERRA al 100 % solo con una forma que la regla 2 no admite (local muerto, inline que devuelve su argumento, sentencia sin efecto) y la logica es identica: NO la commitees en el fuente. Guarda el parche minimo en `docs/causas5-20261223-parches/<unidad con _>-<funcion>.patch` y apuntala en tus notas en una tabla (unidad, funcion, bytes, forma, por que no es natural, formas naturales probadas). 10 min extra como mucho. Nunca `asm`, `#pragma`, `volatile` ni tipos que cambien el resultado.

## Commits
- **Commit en cuanto cierre algo** (lo que no este en un commit se puede perder): `tools/decomp/precommit.sh --pd <unidades> | tail -8` hasta `PRECOMMIT OK`; luego `lbl_8087D6E8`/`lbl_8087D6EC` y `sInstance` (0x8087EE78) como estaban en `symbols.txt` si cambiaron. Mensaje `Match Clase::metodo (0x<dir>)`.
- `GameEventScript`, `CharaTask`, `GameUI`, `Event/Manager` y `EnemyQuarkStand` se re-emparejan con `refmap2.py` (MAINREF), no con `pd.sh` ni `--pd`.
- Cabeceras compartidas: solo si cierran algo, con re-emparejado en lote (`labeldiff_units.py` y `refmap2.py`) y avisando en las notas. Si una firma cambia de orden, repasa TODAS las llamadas del juego: el compilador no avisa.
- `symbols.txt`: renombrados, `scope:local` y simbolos nuevos. `game_units.json` (`matching: true`): si todas las funciones de la unidad estan al 100 %, con `poolcheck.py`, `poolorder.py`, build limpio y `main.dol: OK`. `splits.txt`: solo con pruebas, apuntado. `configure.py`, `config.yml` y flags: no. Compilador por unidad: solo las excepciones de la regla 9. mwcceppc bajo gdb con `mwregs`: si, solo lectura.
- Ninguna bajada. Si el saldo en bytes es claro, parche aparte y a las notas.
- No toques unidades de otras colas.

## Notas y final
- `docs/causas5-20261223-qX.md`: hora de inicio; por funcion, `est`/`raw` antes -> despues, forma, o motivo del descarte en una linea, con la direccion ENTERA; formas raras; **Para el port**; formas nuevas (una linea cada una, sintoma -> forma); decisiones.
- Tope: el de tu prompt (`date`). Corte a 1 h: si no has cerrado nada, pasa a otro grupo de tu lista. No termines antes si quedan funciones sin mirar de los grupos 0 y 2 (o, en una cola V, de tu lista).
- Al acabar: todo en commits, `git status` limpio, y escribe `/home/claude/agentes/fin-X` (funciones y bytes cerrados en una linea). Responde solo con un resumen de 10 lineas como mucho, con las formas nuevas.

- Cada 30 min: `git diff > /home/claude/scratch-X/wip.patch` (hay un limite de uso que puede cortarte sin aviso).
- Si te reanudan tras un corte, sigue con la MISMA cola hasta la hora tope nueva que te den.

## Anadidos de causas4
- `docs/causas2-20261217-q*.md` y `docs/causas3-20261218-q*.md`: todo lo que diga «descartada» o «igual o peor» no se repite sin una idea nueva.
- `std/string.h`, `std/string_members.h` y `std/vector.h` no se tocan (solo X2 y K1 pueden proponerlo, midiendo el arbol entero).
- GameEventScript: la tabla de saltos 0x8078A788 se corrige a mano en `symbols.txt` tras `refmap2.py`. Si `refmap2.py` empareja mal las etiquetas, `tools/decomp/posmap.py <unidad>`.
- Excepcion aprobada (D4, 2026-12-22): una funcion muerta (sin llamadas, que quita el enlazador) con las cadenas que el pool del ORIGINAL demuestra que estaban ahi SI se commitea, si la funcion cierra al 100 % con ella; con `// inferred:` y apuntada en tus notas (cadena, desplazamiento en el pool).
- Formas raras: sin commitear, en parche. No fuerces formas para llegar a una cifra.
- Las cabeceras compartidas las toca un agente a la vez: si necesitas una, apunta cual y por que en tus notas.

## Metodo de logica (colas V, y cualquier error que encuentres)
Objetivo: que la funcion HAGA lo mismo que el original, aunque no suba el porcentaje. Cuenta cada error real arreglado y cada funcion revisada entera.
1. Pasa primero los escaneres de `tools/decomp/audit/` a la unidad: `brdiff masks i2f consts callseq fnaddr storecmp jtcmp vcalls signscan onlystores args` y `argorder` (cuando exista en tu copia). Falsos positivos ya vistos: `docs/auditoria-20261212.md`.
2. Lee el asm original ENTERO, por tramos con `fasm.py`, frente al fuente. Comprueba por este orden: llamadas y orden de sus argumentos; constantes y signos; condiciones y sentido de los saltos; tablas de `switch` y `break`; mascaras y bits; que se escribe, donde y en que rama.
3. Orden: primero lo que mueve cosas (camara, posicion, angulos, colision, dano), por bytes; despues el resto.
4. **Un error solo es real si el asm lo demuestra.** En las notas: direccion y las dos o tres instrucciones que lo prueban. «Parece raro» va a una lista aparte, sin tocar el fuente.
5. Arreglalo si nada baja. Si baja algun porcentaje, pasa antes `precommit.sh --pd` (a veces es solo la numeracion `@N`); si sigue bajando, parche en `docs/causas5-20261223-parches/` y a «Decisiones pendientes» de tus notas.
6. Busca el mismo error en las gemelas y hermanas (tambien en las que estan al 100 % por otra via).
7. Si al arreglarla queda cerca de cerrar, 20 min con el metodo de cierre.
8. Actualiza el porcentaje de su `NONMATCHING` si esta desfasado y anade `logica revisada 2026-12-23`. Solo si la has leido ENTERA.
Tope por funcion: 20 min hasta 1 KB, 45 min hasta 4 KB, 75 min de ahi en adelante. Notas en tabla: funcion, direccion, bytes, %, revisada entera o hasta donde, errores. Lo que no de tiempo, listado al final. Se honesto: una funcion no leida entera se apunta como no revisada.
Un commit por error de logica (o por funcion), con mensaje `Logica Clase::metodo (0x<dir>): <que hacia mal>`.

## Colas V: que significa «revisada» (manda sobre lo anterior)
- `tools/decomp/audit/semev.py` (nuevo, de V1; tambien `argorder.py`) compara stores, llamadas, comparaciones y destinos de salto por valor. Usalo PRIMERO en cada funcion (y con `SYMEX_WIDE=10`): es lo que mas errores encuentra. Pero no ve lo que cambia dentro de bucles ni lo que queda en `phi`/`clob`.
- Dos marcas distintas, no las mezcles: `logica comparada con audit/semev.py <fecha>` (solo la herramienta y las diferencias leidas) y `logica revisada <fecha>` (asm leido ENTERO frente al fuente). En las notas, una columna para cada cosa.
- Lee enteras, como minimo, las que mueven cosas (posicion, angulos, colision, dano) empezando por las mas grandes, con especial atencion a los bucles. Usa todo tu tiempo: no termines mientras queden sin leer y no haya llegado la hora tope.
- `tools/decomp/audit/rd.py <unidad> <simbolo> [desde hasta]`: asm original compacto con lo nuestro al lado solo donde difiere. Es la forma barata de leer una funcion entera (V1b leyo asi 62 KB).

## Novedades de causas4 (01:15)
- `std::string::compare(const T*)` es ahora la forma natural de MSL. Donde haya comparaciones de cadenas con ayudantes raros (`strlen` en un local, `CompareName_unk`...), prueba primero `s == nombre`: asi cerro atn/Model fn_80093158.
- La excepcion provisional `PassInt_unk`/`PassTask_unk` ya no existe.
- Los operandos de un merge: tras tocar una cabecera, avisa en tus notas de que unidades has re-emparejado.
- V2 encontro 7 errores, los mas serios en structs montados en la pila y pasados por puntero (una capsula donde la funcion espera una esfera: el radio era la x del jugador). `semev.py` NO los ve: comprueba campo a campo los argumentos por puntero y que la declaracion `extern "C"` tenga el tipo de la definicion. Segmento de dos vectores = `Segment_unk` en un solo local.
- Formas: un alias de un local (`T*& e = element;`) tiene precedente en main y vale. Una referencia a una constante (`const unsigned int& step = 1;`), no: a parche.
- `tools/decomp/audit/emu.py <unidad> <simbolo>` ejecuta el original y lo nuestro y compara. Pasalo a cada funcion que toques antes del commit: la forma que cierra tiene que hacer lo mismo, y ha encontrado errores que la lectura no vio.
- Cola Z cerro 40 KB partiendo de los parches PISTA/parciales de `docs/causas3-20261218-parches/` y de las formas de las demas colas: lo «ya visto» con parche, primero.
- `audit/semtext.py` (V4a): efectos en el orden del texto, con bucles y structs de la pila. En `emu.py`, las lineas `(weak)` con `rN+off` dentro del struct son errores de verdad.

## Anadidos de causas5 (mandan sobre todo lo anterior)
- Notas de `docs/causas4-20261222-q*.md` y `docs/causas4-20261222-parches/`: tampoco se repite lo que digan «descartada» o «igual o peor» sin una idea nueva. Una forma aparecida DESPUES de esa nota (formas.md) si es una idea nueva. Antes de cada funcion, `grep` de su direccion en `docs/`.
- **Tope: 1 h 45 min por cola de cierre** (o la hora de tu prompt). Corte a 1 h: si no has cerrado nada, otro grupo de tu lista.
- Orden de la lista: parche PISTA o parcial; forma candidata; est 0-10 por bytes; est 11-40 por bytes. No queda nada nuevo: todo son segundas pasadas, lo que cambia el resultado son las formas nuevas. No fuerces formas para llegar a una cifra.
- **`audit/emu.py` a cada funcion que cierres**, y `audit/emupath.py` si `emu.py` ejecuta menos del 90 %.
- **Formas raras** (regla 2: local muerto, `((void)0)`, copia que nadie lee, referencia a una constante): parche aparte en `docs/causas5-20261223-parches/`, nunca en el fuente. Las excepciones del 2026-12-23 en `CLAUDE.md` valen solo donde dice, no como precedente. Funciones muertas con cadenas (D4): admitidas con sus condiciones.
- **Bajadas** (sustituye a «Ninguna bajada»): se admite en la rama solo si se cumple TODO: la que baja no estaba al 100 %; baja 1 punto como mucho y solo por registros o pila (su `est` no sube y `emu.py` da lo mismo); los bytes que se cierran superan a los de las que bajan; y queda en una tabla de tus notas (funcion, antes -> despues, que se cerro a cambio). Si no, parche y «Decisiones pendientes».
- `DrawHelper fn_8006F17C` se queda como esta.
- `std/string.h`, `std/string_members.h`, `std/vector.h` no se tocan: si hacen falta, parche y aviso en tus notas; lo mide la sesion principal.
- Una unidad, una sola cola: no toques unidades que no esten en tu lista.
- Notas en `docs/causas5-20261223-qX.md`, con la direccion entera de cada funcion, y las secciones «Formas nuevas» (una linea cada una) y «Para el port».
- Si encuentras una forma nueva que haya cerrado algo, escribela en cuanto la tengas en `/home/claude/agentes/nueva-X.md` (una linea por forma); la sesion principal la reparte. Si te llega un mensaje con formas nuevas, pruebalas en lo que te quede.
- **Antes de cada funcion nueva**, `cat /home/claude/agentes/nueva-*.md` (es corto): son las formas que las demas colas acaban de encontrar.
- Especializaciones de `std::vector` en un `.cpp`: la de `__push_front_unk` solo esta aprobada en Np131LivingArmor -> PARCHE. Las demas (`__push_unk`, `push_back`, `__append_copies_unk`, `__append_n_unk`, `__insert_one_unk`, `__vec_grow_sel_unk`) tienen precedente en main: valen si hacen lo mismo que la generica, con `// inferred:`, y van a una tabla «Especializaciones» de tus notas (unidad, funcion, bytes) para que el usuario las revise.
