# tools/decomp

Helper scripts used while decompiling. All of them work on the repo that contains them
(or on `$CMP_ROOT` if set, e.g. a sandbox copy). Run `ninja` first: they read `build/SLSP01/`.

| Script | Use |
|---|---|
| `sobra.py [--kinds A,I,...] [--apply] <unit...>` | Removes, one form at a time, what the source does not need for the same object (empty asserts, noinline, specializations, one-use inlines, unread locals, casts...). The first thing to run on a unit. |
| `raras.py [--lista] [--nivel N] [--md] [path...]` | Counts and lists the `// codegen:` forms (there only because of the compiler) by level. `--md` writes the table of `docs/formas-aprobadas.md`. |
| `calidad.py [--tipos] [--firmas] [--largas]` | Readability figures of the source: repeated types, `extern "C"` with several signatures, long lines. |
| `enumcount.py [--ajusta]` | Number of the anonymous enum of `chr/control_appear` (24281 in the original); it moves with any inline or parameter name of a header. |
| `etiquetas.py` | Gives the `@N` labels of `symbols.txt` the numbers of the current build, read from `main.elf`. Run it after a build with `main.dol: OK` and build again. |
| `targets.py` | List targets from `report.json`: unsourced split units <= 1 KB (`--max-unit`), or `--funcs N` small 0% functions in units with source; `--lib` includes libraries. |
| `fasm.py <unit> <addr\|name>...` | Compact target asm of functions. |
| `cmp.py <unit> [filter] [-v] [--nobuild]` | Compile the unit and compare every function (names/pools normalised). Does not compare branch targets: final check is objdiff/report.json. |
| `fnstat.py <unit> [filter]` | Per-function status of a unit. |
| `poolorder.py [--all] [--funcs [--mixed]] [unit...]` | Order of the `@stringBase0` strings vs the original object (same / order / content, first differing index); `--funcs` lists functions < 100% whose only differences are pool offsets. |
| `ordercheck.py <unit> [-v] [--nobuild]` | Functions of our object out of `.dol` order (with `-ipa file` the source order is the emission order), missing and extra; weak copies ignored. Exit 1 if anything is out of order. |
| `reorder.py <unit> [--dry]` | Rewrite `src/<unit>.cpp` with its functions in `.dol` order; keeps declarations/data before their uses and adds prototypes for moved free functions. Check with `cmp.py` afterwards. |
| `odiff2.py <unit> <symbol>` | Differing instructions of one function (objdiff-cli). |
| `variants.py <unit> <filter> <file>` | Try alternative snippets (blocks separated by `====`), keep the first that matches. |
| `try.sh <file.cpp>` | Standalone compile with the game flags, prints disassembly. |
| `xref.py build` / `xref.py <name> [ctx] [max]` | Cross-reference index of the target asm (`build/xref.pkl`). |
| `callers.py <name> [ctx] [max]` | Call sites of a function in the target asm. |
| `datarefs.py <unit> [section]` | Per function, number of distinct data objects referenced (ours vs target). |
| `pairnames.py <unit> [--data] [--apply]` | Rename target `fn_`/`lbl_` symbols in symbols.txt from our object (check pairings). |
| `symmerge.py config/SLSP01/symbols.txt` | Resolve git conflict blocks in symbols.txt by address, preferring real names. |
| `regress.py <report.json> <ref report.json>...` | Per-function comparison of two builds: functions at 100% in a reference that are not any more (integration check). |
| `symresolve.py config/SLSP01/symbols.txt` | Resolve symbols.txt conflict blocks by address (real name over `fn_`/`lbl_`); fallback when `symmerge.py` finds nothing. |
| `refmerge.py <other libs_ref.json>` | Add missing libs_ref.json entries from another copy. |
| `autoscan.py [--min N] [--md f] [--tsv f]` / `--unit <auto_unit>` / `--data` | Inventory of the auto_ (unsplit) .text ranges with split hints: classes whose vtable methods are in the range, TU boundary candidates from constants duplicated per file, neighbour units; per-function view of one range; data objects left in auto_ data ranges that only one split unit uses. |

`maps/map_<unit>.txt`: optional address -> mangled-name map used by `cmp.py` for calls whose target
symbol is still `fn_<ADDR>` but our code uses a real name.
- `variants_try.py <unidad> <símbolo> <fichero> <variantes.txt>`: aplica cada bloque `VIEJO\n-----\nNUEVO` (separados por `=====`) por separado, compila la unidad (~2 s) e imprime el porcentaje de objdiff del símbolo; restaura el fichero al final.
- `pct.sh <unidad> [símbolo...]`: porcentaje de objdiff por función (todas si no se dan símbolos); más fiable que el recuento de líneas de `cmp.py` cuando cambian nombres de datos.
- `rso/` (`vtmatch.py`, `rsomatch.py`, `classify.py`, `apply.py`): real names from the USA `LastWorld_tools.rso` (`orig/SLSEXJ/LastWorld_tools.rso` or `$RSO_USA`, not committed) mapped onto EU addresses by identical code and relocations; outputs in `build/rso/`. See `docs/rso-names.md`.
- `resetlocal.py <unidad>`: devuelve el nombre `lbl_<dir>` a los `@NNNN` de los datos de la unidad en `symbols.txt` (antes de repetir `pairdata.py --apply` tras editar el fuente).

## Library sources (SDK, nw4hbm, smg2)

- `sdkcheck.py <src> [<libs_ref unit for the flags>]`: compiles a `libs/` source and compares each
  function with main.dol (relocations masked). `COMPILERS=/path/to/compilers` if they are not in
  `build/compilers`.
- `sdkauto.py <src> [--like <unit>]`: if everything matches, proposes the split ranges.
- `addsplit.py [--like <unit>] <name> "text A B" "data A B" ...`: inserts the split (sorted by
  `.text`) and the `libs_ref.json` entry. Then configure + `ninja` (main.dol: OK is the check).

- `pd.sh <unidad>`: `pairdata --relabel --apply` con reversión si baja fnstat (auto-20261101b). Desde 2026-11-03 sin `resetlocal`: un solo `dtk split` (~1 min) en vez de dos; vale también para CharaTask, GameScene y Model (antes 40 min o por pasos).
- `pdbatch.sh <unidad...>`: lo mismo que `pd.sh` para varias unidades con un solo `dtk split` y reversión por unidad (solo sus líneas de `symbols.txt`); 10 unidades en ~1,5 min (solo-20261103b). Revisar después `__vt__`/`sInstance` en el diff.
- `pairdata.py <unidad> [--apply] [--local] [--relabel]`: una sola llamada a objdiff por unidad (segundos; antes una por función). `--relabel` re-empareja también las `@NNNN` desfasadas (solo dentro de los rangos de datos de la unidad); `--local` solo propone nombres `@NNNN`/`@stringBase` (usarlo en lotes de muchas unidades).
- `labelcheck.py <unidad...>`: etiquetas `@N` de los datos del split que faltan en nuestro `.o` (tras tocar una cabecera, repetir `pd.sh` en esas unidades; report.json no lo detecta).
- `gap.py <report.json>`: unidades con más 100% en report.json que en objdiff (candidatas a pairdata).
- `blonly.py`: funciones que solo fallan por el destino de llamadas (`bl X | bl Y`) y nombres de etiquetas.
- `tomethod.py FN fichero...`: convierte llamadas `extern "C" FN(obj, ...)` en `obj->FN(...)`.

## Escaneos rápidos (2026-11-03, `solo-20261103`)

Sin argumentos recorren todas las unidades del juego sin enlazar que tienen fuente (~1 min cada uno; una llamada a objdiff por unidad). Repetirlos tras cada lote.

- `symdiff.py [unidad...]`: funciones < 100% cuyas diferencias son solo nombres de símbolos (llamadores `extern "C"` de métodos con nombre mangled en `symbols.txt`, `@N` desfasadas → `pd.sh`, copias débiles aún `fn_`).
- `missbl.py [unidad...]`: el original llama con `bl` a una función del mismo tramo que nosotros inlineamos → `noinl.sh`, receta del presupuesto de inlining o corte de fichero si las funciones siguientes del original sí la inlinean.
- `sizepair.py [unidad...]`: propone nombres para `fn_XXXXXXXX` sin pareja emparejando por tamaño con nuestros símbolos sin pareja (solo propuestas: aplicar, compilar y quedarse con las que dan 100%).
- `rep100.py [unidad...]`: funciones que `report.json` da al 100% y objdiff no (no cuentan, regla 1).
- `tomember.py <func> <ficheros...>`: convierte llamadas `func(obj, ...)` de una `extern "C"` con `self` en llamadas a método y quita la declaración (revisar el diff).
- `noinl.sh <unidad> <Clase::metodo>`: prueba `__declspec(noinline)` en esa definición y muestra el cambio de `fnstat`.
- `scanlib.py`: funciones comunes.

## mkref.sh / precommit.sh (2026-11-06)

- `mkref.sh`: tras un build limpio de `main`, guarda en `$REF` (por defecto `/home/claude/ref`) `report.json`, la lista de unidades con `.o` y split, su `labelcheck` y `rep100`.
- `precommit.sh [--pd] <unidades...>`: `pd.sh`/`pdbatch.sh` opcional, `ninja` (`main.dol: OK`), regress, fuzzdrop, ordercheck, mnemcheck y poolcheck de las unidades, y labelcheck (solo cuenta si una unidad tiene mas etiquetas sin emparejar que en la referencia) + rep100 frente a `$REF`. Ultima linea `PRECOMMIT OK` o `PRECOMMIT FAIL: <motivos>`.
- `try.sh` busca los compiladores en `$COMPILERS`, `build/compilers`, `../compilers` o `/home/claude/tls-build/build/compilers`.
- `weakpair.py [unidades...]`: funciones `fn_XXXXXXXX` del original cuyos bytes (sin relocaciones) coinciden con una sola funcion de nuestro `.o` sin nombre en el original: copias debiles ya emitidas que solo hay que renombrar en `symbols.txt` (revisar antes; `s12h-20261109`).

- `lblfix.py <unidad>`: tras cambiar una cabecera compartida, renombra en `symbols.txt` las etiquetas `@N` de los
  datos de la unidad con los nombres de nuestro `.o` en el mismo offset (solo vale si el pool coincide).
- `lblpair.py <unidad> <funciones...>`: lo mismo a partir del diff de objdiff de esas funciones (para pools
  distintos del original: lo que avisa `precommit.sh` como `REP+` con un solo `@N` cambiado).
- `ruta_arranque.py`: tablas de la ruta de arranque (unidades y librerias) para `docs/ruta-arranque.md`.
- Re-emparejado por valor tras un merge (`ceros-20261115`): `lblval.py <unidades>` compara los bytes de cada `@N`
  del `.o` original con el nuestro (BAD/UNP; nombres repetidos con `#`); `lblseq.py <unidad> --apply` alinea las
  `.sdata2` por secuencia de valores; `valfix.py` renombra las `@N` de `.sdata2` que faltan a la nuestra del mismo
  valor; `fixbad.py <unidad> [--apply]` corrige las BAD de `lblval.py`; `datafix.py` renombra las `@N` de
  `.data/.rodata` que faltan por offset; `datasplit.py <unidad> [--apply]` parte objetos `@N` que dtk funde y nuestro
  `.o` emite por separado (constantes ptmf de 12 bytes: report.json da 100 % y objdiff-cli no).
- `semdiff.py <unidad> <simbolo>`: diff con registros y pila normalizados; destinos de salto, llamadas y offsets de miembros distintos (escribir-20261116).
- `side.py <unidad> <simbolo> <desde> <hasta>`: las dos columnas de objdiff de un tramo de instrucciones.
- `slots.py <unidad> <simbolo>`: pares de huecos de pila original -> nuestro.
- `strend.py`: `@stringBase0` cuyo tamano en symbols.txt deja fuera el `""` final (corregir el tamano).
- `ppfixlbl.py`: tras `pd.sh atn/PacketPack`, re-etiqueta por direccion los objetos que pd deja sin emparejar.
- `refmap.py <unidades...>`: re-empareja las etiquetas `@N` de symbols.txt por (seccion, desplazamiento) a traves de un build limpio de `main` en `$MAINREF` (por defecto `../mainref`). Exacto cuando solo cambian tipos. (secuencial-20261119)
- `sigcheck.py [--all] [--func fn_X]`: funciones `extern "C"` declaradas con distinta secuencia de clases de argumento o de retorno entre unidades (para el port de 64 bits); `*` marca el fichero que la define. (secuencial-20261119)
- `cmpo.py <unidad> <simbolo_original> [nuestro_simbolo]`: compara una funcion del `.o` original con una nuestra de otro nombre (sin `dtk split`; para probar un metodo nuevo antes de renombrarlo en symbols.txt). (familias3-20261206)
- `rttiorder.py`: unidades sin enlazar con las vtables/RTTI de `.data` en otro orden (MWCC las escribe en orden inverso al de definicion de las clases). (familias3-20261206)
- `mirrorscan2.py`: funciones del 98 al 100 % con los huecos de pila en espejo (un nivel de inline de diferencia). (familias3-20261206)
- `smalldiff.py`: funciones del 97 al 100 % con 6 instrucciones distintas o menos. (familias3-20261206)
- `epi2.py <dir de .o>`: restauraciones del epilogo subidas por encima de un store que no va a la pila. (familias3-20261206)
- `logicscan.py`: funciones del 90 al 100 % con saltos condicionales de otro sentido (para buscar diferencias de logica; casi todas son de colocacion de bloques). (familias3-20261206)
- `labeldiff_units.py [MAINREF]`: unidades cuyas etiquetas locales (`@N`, `$N`) cambian frente a los `.o` de un build de referencia; la lista para `relabel.sh` tras tocar una cabecera compartida (copiar `build/SLSP01/src` y `symbols.txt` a `$MAINREF` antes del cambio). (familias3-20261206)
- `estructscan.py <lista> bl|esp|forma|tipos`: diferencias de estructura de las funciones de la lista frente al original (destinos `bl` alineados por LCS, miembros especiales, recuento de saltos, mnemonicos que delatan tipos). (estructura-20261206)
- `formscan.py <lista>`: envoltorios y vistas (struct local con relleno, `(char*)p + N`) en el cuerpo de cada funcion de la lista. (estructura-20261206)
- `sdatascan.py`: datos `.sdata/.sdata2` del split que el fuente no define. (estructura-20261206)
- `opscan.py <report> [--min] [--max] [--unit]`: multiconjunto de mnemonicos del original frente al nuestro por funcion; iguales = solo registros u orden. (estructura-20261206)
- `glocal.py <cands>` / `mlocal.py <cands>`: prueban el objeto global (o el miembro) en un local antes de cada llamada miembro con argumentos que llaman. (estructura-20261206)
- `unin.py [ficheros]`: sustituye a mano las inlines locales de una expresion en las funciones de menos del 95 % y mide. (estructura-20261206)
- `vsplit.py <cands>`: `T v = f();` como `T v; v = f();` sitio a sitio. (estructura-20261206)
- `cref.py <cands>`: parametros escalares de una inline local por `const&`. (estructura-20261206)
- `regperm.py <unidad> <simbolo> [--fname F] [--time N] [--seed S] [--keep K] [--depth D] [--maxcomp C] [--stall C] [--out DIR] [--apply] [--perturb N]`: permutador para C++: combina 1-4 mutaciones (todos los kinds de `mutsweep.py`, cargados de su fuente, mas `comm`, `cmpflip`, `chainasg`, `constloc`, `itype`, `forwhile`/`whilefor`, `notx`, `ifswap`) sobre el cuerpo de la funcion y de sus inline locales; puntua por instrucciones distintas de objdiff (normalizando `@N`) con desempate fuzzy, acepta empates al azar y reinicia desde los K mejores; guarda cada mejora como diff en `/home/claude/scratch/regperm/<simbolo>/`; el fuente solo cambia mientras compila. (permuta-20261207)
- `valscore.py <unidad> <simbolo> [--show]`: instrucciones distintas entre el objetivo y nuestro .o comparando cada relocalizacion por su **contenido** (bytes de la constante, texto de `@stringBase0`) y los saltos por su desplazamiento en la funcion: 0 = 100 % tras `pd.sh` (confirmar con objdiff). objdiff penaliza el pool renumerado; la normalizacion antigua de mutsweep `--norm`/regperm aceptaba una constante distinta. Puntuacion de `regperm.py` y `rpmin.py`. (revision-parches-20261208)
- `probegen.py <repo> <unidad> <simbolo> <out> <kind>` y `probesweep.sh <copia> <kind> <lista> <log>`: variantes para `var.py` con las formas de casi100-20261211 sobre las sentencias de una funcion: `mref` (miembro escrito por `MemberRef_unk(obj, &Clase::m)`, igual que un accesor con nombre que devuelve `T&`), `mof` (leido por `MemberOf_unk`), `vassign` (`VecAssign_unk` con el origen en local, `const&`, destino por referencia), `castloc` (`((T*)e)->` por un puntero local), `argof`/`cref` (miembro pasado como argumento por `const&`), `vlocal` (`Vector3` asignado desde un local). La sonda ganadora se reescribe con nombre (accesor, alias `const&`, local) y se vuelve a comprobar. `probesweep.sh` corre en una copia del repo. (casi100-20261211)
- `rpmin.py <unidad> <simbolo> <diff>`: reduce un diff ganador linea a linea y por parejas con `valscore`. (permuta-20261207, revision-parches-20261208)

## Auditoria de logica (`tools/decomp/audit/`, auditoria-20261212)

Errores que objdiff no ve: compara etiquetas y no valores, no mira las entradas de las tablas de salto ni los
datos de las unidades sin enlazar. Base comun: `symex.py` (evaluador simbolico de los `.o`: de donde sale cada
argumento de cada `bl`, stores, compares y cargas con la direccion como expresion; reubicaciones por indice de
simbolo, cadenas y datos por contenido, cache en `/home/claude/scratch/symex-cache`, borrarla tras cambiarlo).
Todos recorren las unidades con `.o` original y nuestro (`report.json`) y escriben una linea por candidato.

- `variadic.py`: llamadas a funciones variadicas: argumentos frente a los `%` del formato y registros que el original escribe de mas.
- `args.py`: llamadas emparejadas: argumentos que faltan, sobran, cambiados de sitio o con otro valor (`val`; `valn` si un lado es ruidoso: revisar las que tienen una cadena en un lado); aridad del destino por los registros que lee el original; uso de r3/f1.
- `argorder.py [--all] [--strong] [--file nuestro.o original.o] [unidad...]`: argumentos cambiados de orden (`atan2(x, z)` por `atan2(z, x)`, origen y destino de un rayo, componentes de un vector) y restas o divisiones al reves; `symex.py` en modo `DEEP` sigue los vectores de la pila por su contenido. Con destino `ptr:` (virtual) suelen ser registros sobrantes: mirar el asm. Encontro GameCamera_unk fn_803903E0 (causas4-20261222).
- `rd.py <unidad> <simbolo> [desde hasta]`: asm original compacto con lo nuestro al lado solo donde difiere (renombrados de registros y pila aparte); para leer una funcion entera (causas4 V1b).
- `emu.py <unidad> <simbolo> [--time S] [--v] | --unit U | --list f`: EJECUTA la funcion original y la nuestra (un interprete de PowerPC con paired singles) con la misma memoria y argumentos inventados y compara llamadas con sus argumentos, escrituras a la FIFO y memoria final; 100 semillas en segundos. Ve lo que `semev.py` no ve (bucles, registros cruzados, huecos de pila). Da el % del original ejecutado (`--v`: los tramos que no, que hay que leer con `rd.py`). `--into RE` ejecuta tambien las funciones del mismo `.o` que casan (un lado las tiene inline). `weak` = argumento que quiza no existe o parte de una struct que no se ve leer: mirarlo tambien. Encontro Font_unk fn_8006CABC (causas4-20261222 V3a).
- `semev.py <unidad> <simbolo> [--wide] | --list cola.tsv`: que HACE una funcion en los dos lados (stores fuera de la pila, llamadas con sus argumentos, comparaciones con su salto, destino de cada salto), con los valores como expresiones sin registros ni pila; solo imprime lo distinto (`FLOW`: un salto que lleva a otro efecto). Sirve para revisar entera una NONMATCHING grande. `out(..)` de un registro sobrante y `phi` son ruido. Encontro GameEventScript fn_803A7124 (causas4-20261222).
- `consts.py`: constantes de `.sdata2/.rodata` y cadenas por instruccion (en orden al 100 %, multiconjunto por debajo).
- `storecmp.py [--values]`: constantes (o valores) guardados en la misma direccion o comparados con la misma expresion.
- `imms.py`, `callset.py`, `callorder.py`: inmediatos de un solo lado, llamadas de un solo lado, mismas llamadas en otro orden.
- `fieldset.py`, `widths.py`: campos de un solo lado junto a otro del otro lado (miembro equivocado); el mismo campo con otro ancho o tipo.
- `signscan.py`, `preds.py`: comparaciones ordenadas con y sin signo; predicados (operandos + relacion del salto, canonicos) con otra relacion (`>` por `>=`).
- `sigarity.py`: firmas declaradas mas cortas que lo que lee la funcion original.
- `jtcmp.py [--bodies]`: tablas de salto de los switch frente al original (destino de cada entrada; `--bodies`, primera llamada de cada caso). Encontro dos casos cambiados al 100 % (Em204BigMulue vf108, Em203GreaterDaemonRed vf10).
- `datacmp.py [--all] [--anon]`: datos y vtables de las unidades sin enlazar simbolo a simbolo (`--anon`: tambien `@N`: tablas locales `const` y pools de cadenas anchas).
- `reldata.py`: bytes que hay detras de cada referencia a datos, emparejadas por uso (la n-esima de la funcion) y no por nombre: ve `@N` frente a `lbl_` y las tablas locales con otro nombre (3 min). Un tamano distinto con los mismos bytes es solo el corte de dtk.
- `emupath.py`: `--seed0 K` cambia las semillas (una pasada nueva ve otros valores) y, despues de los bloques que nadie alcanza, fuerza los lados de cada salto que nadie ha tomado (`edges hechos/total`).
- `symsize.py`, `secmove.py`: tamano de los objetos con nombre; objetos iniciados en un lado y en bss en el otro.
- `addends.py`, `ctors.py`, `weakodr.py`: desplazamientos de las reubicaciones al 100 %; entradas de `.ctors`/`.dtors`; funciones debiles con el mismo nombre y cuerpos distintos en varias unidades (en PC se queda una).
- `brdiff.py [unidad...]`: `b`/`blr` incondicionales que solo tiene un lado en las funciones por debajo del 100 % (un `break` o `return` que falta o sobra); casi todo son formas, mirar el contexto con objdiff. Con clang (`compile_commands.json` del port, `-Wimplicit-fallthrough -Wsometimes-uninitialized -Warray-bounds...`) salen los mismos sitios desde el fuente.
- `vcalls.py [unidad...]`: slots de vtable de las llamadas virtuales (`lwz r12, OFF; mtctr r12; bctrl`) de un solo lado por funcion (una llamada al `vfXX` equivocado). Sin hallazgos en el juego (auditoria-20261212b); solo MSL por inlining.
- `masks.py [unidad...]`: mascaras y desplazamientos (rlwinm, rlwimi, extrwi, clrlwi, slwi, srawi...) de un solo lado por funcion por debajo del 100 %, cuando los dos lados tienen alguno que el otro no; un bit de bandera equivocado sale como `extrwi 1,25` frente a `extrwi 1,6` (bitfield contado desde el otro extremo).
- `globals.py [unidad...]`: globales con nombre (sda21, @l) que solo lee o escribe un lado por funcion por debajo del 100 % (el singleton o la tabla equivocados). Casi todo son nombres: `lbl_` del original frente a nuestro nombre de un dato que symbols.txt no nombra.
- `i2f.py [unidad...]`: conversiones de entero a float con y sin signo (`xoris 0x8000`) por funcion; una de menos puede ser una resta que falta (encontro ActionActorNode vf08).
- `opcount.py [--min P] [unidad...]`: cuentas de operaciones aritmeticas (add/sub/mul/div, float, neg, conversiones) por funcion entre P y 100 %; la mayoria son CSE, desenrollados o bools materializados (`subfic/subi/or/srwi`).
- `inlinecopies.py`: ayudantes inline con el mismo nombre y firma copiados en varios `.cpp` con cuerpos distintos (52 grupos en auditoria-20261212b: formas o ayudantes distintos con el mismo nombre; las funciones que los usan estan al 100 %).
- `randorder.py [--diff] [unidad...]`: orden de las llamadas a `rand()` por la firma de lo que se hace con cada resultado (divisor, escala); `--diff`, firmas distintas. Sin hallazgos en auditoria-20261212b.
- `callseq.py [--max P] [unidad...]`: secuencia completa de llamadas de cada funcion por debajo de P % alineada con difflib (una llamada movida a otra rama sale como borrado + insercion). Casi todo son inline frente a llamadas.
- `fnaddr.py [--unit U] [--min P]`: funciones cuya direccion se toma (callbacks, `boost::function`, tablas montadas en el codigo) y que solo referencia un lado, por funcion por debajo del 100 % (relocaciones que no son `bl`/`b` hacia codigo). En la main de la auditoria: 6 lineas, todas de profundidad de inline (invocadores de `boost::function`) o del tipo repetido `PPTableItem_unk`/`MpTextEntry_unk`.
- Fuera de esta carpeta: `mnemcheck.py` (100 % con otro mnemonico) en todas las unidades, `sigcheck.py` (firmas entre unidades).
- `har.py`: cientos de formas de una funcion en una sola compilacion, ordenadas por `raw`/`est` (uso en su cabecera; causas2-20261217 qD).
- `bodysweep.py`: combinaciones de formas por trozos de una funcion sobre `har.py` (`sweep`); `idxsweep.py`: lo mismo con los casts de indice y los tipos de contador (causas2-20261217 qQ).
- `fixro.py <unidad>`: tras `pd.sh`, empareja por desplazamiento y tamano las `@N` de la unidad que siguen sin existir en nuestro `.o` (cadenas de `.rodata`).
- `audit/ast/` (causas5-20261223 V3; clang 18 y el arbol del port en `$PORT`, resultados en `$ASTWORK`): `run.sh facts|order|intdiv` pasa libclang por todas las fuentes. `order`: expresiones con llamadas en dos operandos (el orden lo elige cada compilador: `Vector3(csv(), csv(), csv())`). `intdiv`: divisiones enteras por una variable. Con `facts`: `ext.py` (bytes que el original toca por cada argumento), `ptrext.py` (objetos pasados por puntero mas cortos que lo que se lee), `typeconf.py` (clases, retornos y globales con tipos distintos entre ficheros) y `vtslots.py` (ranuras declaradas frente a las vtables originales).
- Enlazar por orden (causas6-20261224 qW): `wo.py <unidad> <fuente>` (funciones distintas, secciones y orden de las debiles frente al original, en 1-3 s y sin tocar `build/`), `hdrtest.py <cabecera> <nueva> <unidades>` (cambia una cabecera y dice si los `@N` se mueven) y `fastrun.py` (modulo para barridos aleatorios de formas).
- Registros (causas6-20261224): `mwregs/solve.py <unidad> <simbolo> [clase] [profundidad]` (varios movimientos de prioridad a la vez; `mwregs.py` solo prueba uno), `mwregs/lv.py`, `lv2.py` y `lv3.py` (vecinos vivos de cada variable; 29 en GPR y 30 en FPR la bloquean). Barridos sin tocar `build/`: `formcomb.py`, `varsweep.py` y `beamsweep.py` (combinaciones de formas), `hdrvar.py` (variantes de una cabecera).
- Lotes (causas6-20261224): `libres.py` (pendientes que ninguna cola ha trabajado), `lote_haz6.py` (reparto en colas con libres, parches y resto), `lote_seg.sh`/`lote_segx.sh` (colas de segunda pasada y de estructura desde el estado integrado), `lote_rev.sh` (que revisar antes de integrar), `lote_symback.py` (repone las lineas de `symbols.txt` de una unidad como en un commit), `lote_rara.py` (filas en las tablas de las notas).
- Lotes (causas7-20261224): `colas7.py` (colas por zona y grupo E0/E1/M/C/Z), `lote_colasmw.py` (columna mw), `lote_seg7.sh` (segunda pasada de una zona), `lote_grupos7.py` (bytes cerrados por grupo), `constadd.py` (`const` en las firmas; `--quita`, al reves; en una copia), `harfn.py` y `estw.py` (muchas formas de una funcion por compilacion, y est por ventana).
- Lotes (causas8-20261225): `colas8.py` (colas por zona con lo que libera cada funcion), `symidx.py` (que unidades definen un simbolo y en que orden enlazan), `valmap.py` (re-empareja los `@N` por valor), `resv.py` (unidades que piden la instanciacion de `reserve`), `harlib.py` y `gs.py` (muchas formas por segundo), `juguete/` (funciones sueltas con gramatica aleatoria de formas), `constadd.py --int` (parametros estrechos a `int`), `lote_mm.sh` (build, re-emparejado y comprobacion en una copia), `lote_igual.sh` (pasa el build de una copia de arbol identico), `lote_relocfix.py` (nombres de `add_relocations` tras renumerar).
- `linkwhy.py [-j] <unidad...>`: por que no enlaza una unidad: por seccion, simbolos que sobran o faltan y el primero fuera de sitio (usa `linktest.py`; unos 3 s por unidad). (decisiones-20261225)
- `gs.py`: clase `G(unidad, simbolo, prefijo).rand(gen, segundos)`: formas de una funcion sacadas de una gramatica aleatoria, varias por compilacion; ejemplo en `gs_font.py` (causas8-20261225 qR2)
- Lotes (causas9-20261225): `colas9.py` (colas por unidades enteras: lo que falta para enlazar cada una), `pragscan.py <unidad> <simbolos>` (que pase del compilador se comporta distinto; compila con cada pragma, solo diagnostico), `mwregs/passscan.py` (lo mismo mirando el compilador), `gx.py` (muchas copias de una funcion por compilacion y permutaciones de sentencias), `hv.py` (variantes de una cabecera), `juguete/e.py` y `juguete/gtask.py`, `lote_nota.py` (filas en las tablas de las notas), `lote_links.sh` (`linktest.py` de las unidades al 100 % sin enlazar). `mwregs.py` acepta unidades de Wii/1.0 y Wii/1.1.
- (decisiones-20261225b) `staticlocal.py <unidad> <0xdireccion> <global...>`: prueba cada global del fichero como `static` local de la funcion que lo usa. `colas10.py`: colas por unidad ordenadas por lo que se espera enlazar; separa `orden` (datos que se pueden arreglar ya) de `tamano` (hay que cerrar antes una funcion).
- `emunames.sh <unidad> <simbolo> [opciones de emu.py]`: `emu.py` con los estaticos `@...` renombrados igual en los dos `.o`; para funciones con los mismos bytes que `emu.py` da distintas.
- Lotes (causas12-20261228): `mwregs/planif.py` y `mwregs/orden.cpp` (planificador de MWCC en modelo; uso en `mwregs/README.md`), `mwregs/presupuesto.py` (presupuesto de inlining exacto), `lote_pon.sh` (pone una copia ya integrada al dia con la rama y su build), `lote_reemp.sh` (re-empareja lo que `labelcheck` da peor y repite las comprobaciones).
- `enumcount.py [--ajusta]`: numero del enum anonimo de `chr/control_appear` (24281 en el original). Lo mueve cualquier inline o nombre de parametro nuevo en una cabecera que lea esa unidad; `--ajusta` corrige el final de `include/chr/control_appear_headers_unk.h`. `precommit.sh` lo comprueba.
