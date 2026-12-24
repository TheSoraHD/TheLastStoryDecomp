# Reglas comunes de los agentes (lote causas7-20261224)

Trabajas solo y en secuencia: no lances subagentes. No hay nadie mirando: no preguntes, decide y apuntalo. Notas en espanol (ASCII en el codigo). **Objetivo: bytes de codigo al 100 %.** Subir el fuzzy sin cerrar no cuenta. El port no se toca.

## Entorno
- Tu copia: `/home/claude/work-X` (X = tu cola), rama `agent-X`. No salgas de ella. Nada de `git push`, `reset --hard`, `push --force` ni `rm -rf` fuera de `build/` y de `/home/claude/scratch-X`.
- En CADA comando: `cd /home/claude/work-X; export TMPDIR=/home/claude/scratch-X/tmp REF=/home/claude/ref-X MAINREF=/home/claude/mainref`. Usa `ninja -j1`; al iterar, solo la unidad (`ninja -j1 build/SLSP01/src/<unidad>.o`).
- Configure: `bash /home/claude/scratch-X/conf.sh`. Cada configure anade `data:string_table` al `@stringBase0` 0x8075765C en `symbols.txt`: `python3 /home/claude/agentes/nostr.py` lo quita.
- El `CLAUDE.md` de tu copia manda (reglas 1-12), salvo lo que digan este fichero y tu prompt. Tienes permiso para commits en tu rama.
- Tokens: nunca ficheros enteros grandes; `fasm.py` por tramos, `odiff2.py | head -30`, `precommit.sh | tail -8`. Comandos largos en primer plano, `timeout 590`. Nada en segundo plano.

## Elegir
- El orden de tu `.tsv` (columnas en la cabecera; `mw` es el cambio que pide mwregs). `grupo`: **E0** estructura (est 41 o mas) que ninguna cola de causas4 a causas6 ha trabajado; **E1** estructura ya vista; **M** est 11-40; **C** est 0-10; **Z** agotadas (cientos de formas probadas: solo con una idea nueva de verdad, nunca primero). Orden: E0, E1, M, C, salvo lo que diga tu prompt.
- **Antes de cada funcion:** `grep -rn <direccion> docs/` y del nombre, su `NONMATCHING`, y `cat /home/claude/agentes/nueva-*.md` (es corto: lo que acaban de encontrar las demas colas). Lo que diga «descartada» o «igual o peor» no se repite sin una idea nueva. Una forma aparecida DESPUES de esa nota si es una idea nueva.
- `+pista` en la columna causas6: hay un parche a medias en `docs/causas*-parches/`; empieza por el.
- `NONMATCHING` o notas de Event/Manager anteriores al 2026-12-23 son de Wii/1.3: esa unidad va ahora con Wii/1.5; releelas con desconfianza.
- No repitas el barrido de Wii/1.5, ni regperm ni formsweep: ya no dan nada. Wii/1.5 solo en una funcion concreta cuya forma ya es la buena.

## La estructura (E0, E1)
1. Antes de tocar nada, `estdiff.py` y contar **en cuantos trozos** estan las diferencias. Primero las que las tienen en pocos trozos, aunque sean mas pequenas.
2. Leer el asm del trozo con `audit/rd.py` y reescribirlo. No se prueban variantes sueltas mientras `est` pase de 40.
3. Apunta `est`/`raw` antes -> despues de cada trozo. Una que baje de 10 y no cierre se deja con su nota.
4. **Tope por funcion:** 45 min hasta 4 KB, 1 h 15 de ahi en adelante. Se corta antes si tras 30 min `est` no ha bajado un tercio.
5. De las de mas de 8 KB, **una por cola como mucho**: la que tenga las diferencias en menos trozos.
6. PacketPack 0x804D6688, MapTask 0x804A0F80 y LayerShadow 0x800B79E4 no se comparan bien (un lado llama a funciones que el otro lleva en linea): lo primero es ver que funcion tiene que entrar o salir de linea. En MapTask es presupuesto de inline: tope de 20 min.
7. **Corte a 1 h de cola:** si no has cerrado nada ni has dejado dos funciones por debajo de `est` 10, deja la estructura y pasa a M y C.
8. Aqui el fuente aun no tiene la forma del original: es donde mas facil aparecen errores de logica. Arreglalos con la prueba del asm y a «Para el port».

## Arreglar
1. `python3 tools/decomp/estdiff.py <unidad> <simbolo>`: la causa esta ahi, no en el `odiff2` entero. Con est 1-2, antes `estdiff.py --raw`: a veces es un `@N` repetido en dos secciones.
2. Arregla la PRIMERA diferencia de estructura y mide con `var.py <unidad> <simbolo> <variantes> --est`. Una bajada grande de `raw` confirma la causa. Varias variantes por llamada.
3. Busca el sintoma en `/home/claude/agentes/formas.md` y despues en `docs/trucos-mwcc.md` y `docs/mwcc-blockers.md` (grep).
4. Con est 0 no pruebes a ciegas: empieza por las que tienen `mw` y repite `python3 tools/decomp/mwregs/mwregs.py` (README alli) tras cada variante. Si el cambio que pide no se mueve tras 4 formas, siguiente. Subir prioridad = que salga de una inline; bajarla = local con nombre o declararlo despues. Inline nueva: `static`, en el `.cpp`; en una cabecera muy incluida renumera cientos de unidades.
5. Cuenta y array vecinos en miembros sueltos o un `(T*)&miembro`: comprueba si el tipo real es `FixedArray_unk` o `SimpleVector`.
6. Al cerrar una, busca gemelas (`twins.py`, `fam`) y aplica la forma antes de seguir.
7. Para leer una funcion entera barato: `python3 tools/decomp/audit/rd.py <unidad> <simbolo> [desde hasta]` (asm original compacto con lo nuestro al lado solo donde difiere).

**Topes por funcion (M y C; la estructura tiene los suyos arriba):** 12 variantes o 25 min hasta 2 KB; 20 variantes o 45 min de 2 KB en adelante. Si `raw` no baja tras 6 variantes, siguiente. No fuerces formas para llegar a una cifra.

## Comprobar cada cierre
- objdiff-cli al 100 % (`pct.sh`), `mnemcheck.py`, y en `tools/decomp/audit/`: `brdiff`, `masks`, `i2f`, `consts --unit`, `callseq`, `fnaddr --unit` sobre la unidad.
- **`tools/decomp/audit/emu.py <unidad> <simbolo>` a cada funcion que cierres** (ejecuta el original y lo nuestro), y `emupath.py` si `emu.py` ejecuta menos del 90 %. Las lineas `(weak)` con `rN+off` dentro de un struct son errores de verdad. Si `emu.py` falla, apuntalo: no cuenta como comprobada.
- Un error de logica solo es real si el asm lo demuestra: se arregla si nada baja, y se apunta en «Para el port» con la direccion y las dos o tres instrucciones que lo prueban, y con que deberia notarse en el juego.

## Formas raras (sustituye a lo que digan lotes anteriores)
Una forma rara va **al fuente** solo si cumple TODO:
1. la funcion llega al 100 % en objdiff-cli con ella, y `emu.py` da lo mismo que el original;
2. es de uno de estos tipos: local u objeto que nadie lee; asignacion, valor inicial o llamada muerta; miembro de `std::vector` especializado en su `.cpp` que haga lo mismo que el generico; **nuevo:** miembro de `atn::SimpleArray`, `SimpleVector` o `FixedArray_unk` especializado en su `.cpp`, con la misma condicion; valor devuelto en un struct de un campo; funcion muerta que quita el enlazador;
3. **el binario original muestra ese rastro** (stores muertos, comparacion sin salto, cadena o constante en su sitio del pool, orden de las copias debiles...). **Nuevo:** en las asignaciones y los valores muertos tambien vale que solo se note en los registros o en los huecos de la pila, si el reparto del original solo sale asi: di que registro o que hueco. En la especializacion y en el struct de un campo, igual;
4. has probado antes al menos 8 formas naturales;
5. lleva `// inferred:` con ese rastro.
Cada una, en una tabla «Formas raras» de tus notas: unidad, funcion, direccion, bytes, tipo, rastro del original (instrucciones concretas) y formas naturales probadas (una a una, en breve). **La sesion principal la revisa antes de integrarla**; pon cada una en su propio commit, para poder quitarla.
Una forma que no cierra una funcion y solo sirve para **enlazar** necesita lo mismo, con el rastro en el sitio exacto del pool o del orden de enlace; antes prueba una instanciacion explicita (en causas6 sirvio tres veces). P2, P3, P5, P6 y P10 de causas6 (`docs/causas6-20261224.md`) no se repiten sin una forma nueva.
**A parche, nunca al fuente:** `asm`, `#pragma` nuevos, `goto`, `volatile`, `#ifdef` para una sola unidad, vistas del formato interno de una clase, clases enteras reescritas, copias libres de `push_back`, referencias a una constante (`const T& x = 1;`), `((void)0)` nuevos, inlines que solo devuelven su argumento, y cualquier tipo que no este en la lista del punto 2. `explicit_zero_data` sigue como dice la regla 2. Parche minimo en `docs/causas7-20261224-parches/<unidad con _>-<funcion>.patch` y a una tabla de tus notas. 10 min extra como mucho.
Un alias de un local (`T*& e = element;`) es natural y vale.

## Bajadas
Se admiten en la rama solo si se cumple TODO: la que baja no estaba al 100 % (lost 0 siempre); baja 1 punto como mucho y solo por registros o pila (su `est` no sube y `emu.py` da lo mismo); los bytes que se cierran superan a los de las que bajan; y queda en una tabla de tus notas (funcion, antes -> despues, que se cerro a cambio). Si no, parche y «Decisiones pendientes».

## Permisos
- Compilador por unidad (solo Wii/1.5, en `game_units.json`) y `add_relocations` (solo un `lis`/`addi` que dtk no haya unido): con pruebas, build limpio, `main.dol: OK`, lost 0, y apuntado para la regla 9.
- `symbols.txt`: renombrados, `scope:local` y simbolos nuevos. `game_units.json` (`matching: true`): si todas las funciones de la unidad estan al 100 %, con `poolcheck.py`, `poolorder.py`, `linktest.py`, build limpio y `main.dol: OK`. `splits.txt`: solo con pruebas, apuntado. `configure.py`, el resto de `config.yml` y los flags: no. mwcceppc bajo gdb con `mwregs`: si, solo lectura.
- `std/string.h`, `std/string_members.h`, `std/vector.h` y `std/list.h` no se tocan: si hacen falta, parche y aviso en tus notas; lo mide la sesion principal.
- Cabeceras compartidas: solo si cierran algo, con re-emparejado en lote (`labeldiff_units.py` y `refmap2.py`) y avisando en las notas de que unidades has re-emparejado. En una cabecera muy incluida cada nombre de parametro gasta un `@N` (un accesor inline 4, `virtual ~X() {}` 7): compruebalo en cuatro unidades de familias distintas antes de compilar todo. Si una firma cambia de orden, repasa TODAS las llamadas del juego: el compilador no avisa.
- push_back: elemento con ctor/dtor -> `include/std/vector_object_unk.h` (y `vector_string_push_unk.h`, `vector_wstring_push_unk.h`).
- `DrawHelper fn_8006F17C` se queda como esta.
- **Una unidad, una sola cola:** no toques unidades que no esten en tu lista.

## Commits
- **Commit en cuanto cierre algo** (lo que no este en un commit se puede perder): `tools/decomp/precommit.sh --pd <unidades> | tail -8` hasta `PRECOMMIT OK`; luego `lbl_8087D6E8`/`lbl_8087D6EC` y `sInstance` (0x8087EE78) como estaban en `symbols.txt` si cambiaron. Mensaje `Match Clase::metodo (0x<dir>)`, y al final la linea `Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>`.
- `GameEventScript`, `CharaTask`, `GameUI`, `Event/Manager` y `EnemyQuarkStand` se re-emparejan con `refmap2.py` (MAINREF), no con `pd.sh` ni `--pd`. Si `refmap2.py` empareja mal las etiquetas, `tools/decomp/posmap.py <unidad>`. La tabla de saltos 0x8078A788 de GameEventScript se corrige a mano en `symbols.txt` tras `refmap2.py`.
- Cada 30 min: `git diff > /home/claude/scratch-X/wip.patch` (un limite de uso puede cortarte sin aviso). Si te reanudan, sigue con la MISMA cola hasta la hora tope nueva que te den.

## Notas y final
- **Forma nueva que cierra algo:** al momento, una linea en `/home/claude/agentes/nueva-X.md` (sintoma -> forma (donde cerro)).
- `docs/causas7-20261224-qX.md`: hora de inicio; por funcion, `est`/`raw` antes -> despues, forma, resultado de `emu.py`, o motivo del descarte en una linea, con la direccion ENTERA (0x........); su grupo; Formas raras; Bajadas; Parches; **Para el port**; **Formas nuevas** (una linea cada una, sintoma -> forma); decisiones; y la lista de lo que quedo «sin mirar».
- Tope: el de tu prompt (mira `date`). **No termines antes de la hora si quedan funciones de tu lista sin mirar**; si se acaban, vuelve a las que quedaron mas cerca con las formas de `nueva-*.md`.
- Al acabar: todo en commits, `git status` limpio, y escribe `/home/claude/agentes/fin-X` (funciones y bytes cerrados en una linea, con E0, E1, M y C por separado). Responde solo con un resumen de 10 lineas como mucho, con las formas nuevas.
