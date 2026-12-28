# Reglas comunes de los agentes (lote causas12-20261228)

Trabajas solo y en secuencia: no lances subagentes. No hay nadie mirando: no preguntes, decide y apuntalo. Notas en espanol (ASCII en el codigo). El port no se toca.
**Objetivo: unidades ENLAZADAS y bytes de codigo al 100 %.** Cada unidad de tu lista es solo tuya, hasta el final: cierras sus funciones, ordenas sus datos y sus copias debiles, pasas `linktest.py` y la dejas lista para `matching: true`. Subir el fuzzy sin cerrar no cuenta. No fuerces formas para llegar a una cifra.

## Entorno
- Tu copia: `/home/claude/work-X` (X = tu cola), rama `agent-X`. No salgas de ella. Nada de `git push`, `reset --hard`, `push --force`, ni `rm -rf` fuera de `build/` y de `/home/claude/scratch-X`.
- En CADA comando: `cd /home/claude/work-X; export TMPDIR=/home/claude/scratch-X/tmp REF=/home/claude/ref-X MAINREF=/home/claude/mainref`. Usa `ninja -j1`; al iterar, solo la unidad (`ninja -j1 build/SLSP01/src/<unidad>.o`).
- Configure: `bash /home/claude/scratch-X/conf.sh`. Cada configure anade `data:string_table` al `@stringBase0` 0x8075765C en `symbols.txt`: `python3 /home/claude/agentes/nostr.py` lo quita (antes de cada commit).
- El `CLAUDE.md` de tu copia manda (reglas 1-12), salvo lo que digan este fichero y tu prompt. Tienes permiso para commits en tu rama.
- Tokens: nunca ficheros enteros grandes; `fasm.py` por tramos, `odiff2.py | head -30`, `precommit.sh | tail -8`. Comandos largos en primer plano, `timeout 590`. Nada en segundo plano.

## Orden dentro de tu cola
El de la tabla de tu prompt, de arriba abajo, con lo que se sabe de cada unidad. No hay `.tsv`. Todo lo que queda ha resistido entre uno y siete lotes: un barrido mas de lo mismo no rinde.
- Una unidad al 100 % y sin enlazar tiene prioridad sobre cualquier funcion.
- Si hay parche en `docs/causas*-parches/`, **empieza por el parche, no por el fuente**.
- **En todo lo que falle en registros, `tools/decomp/mwregs/mwx.py` primero** (README en esa carpeta): escribe en tus notas el orden de reparto que pide el original y el nuestro, y corrige **una variable cada vez**, comparando el orden y no el numero de diferencias. Es lo que cerro lo dificil de causas11.

**Diagnostico antes que barrido.** Para cada funcion, escribe antes en tus notas: que registro, hueco o instruccion falta y que lo decide (`mwregs`, `mwregs/pases.py`, `pragscan.py`). Sin una hipotesis escrita no se lanza un barrido.
**Lo primero en una que solo falla en registros:** un local de tipo `enum`, un alias en tres pasos y el fin del rango en dos (`formas.md`, seccion causas10).

**Antes de cada funcion:** `grep -rn <direccion> docs/` y del nombre, su `NONMATCHING`, y `cat /home/claude/agentes/nueva-*.md` (lo que acaban de encontrar las demas colas). Lo descartado no se repite sin una idea nueva; una forma aparecida despues de esa nota si lo es. Las notas de Event/Manager anteriores al 2026-12-23 son de Wii/1.3 y esa unidad va con Wii/1.5. No se repiten los barridos generales de Wii/1.5, regperm ni formsweep.

## Decisiones ya tomadas
- Las formas raras de causas8, 9, 10 y 11, aprobadas, solo ahi.
- **No valen:** sentencias o asertos de relleno para MapTask 0x804A0F80 y LayerShadow 0x800B79E4, ni cabeceras elegidas por el numero para ControlAppear (se queda sin enlazar; no se trabaja).
- Un `#pragma` solo vale donde la regla 2 de `CLAUDE.md` lo nombra (`explicit_zero_data` en `.sdata2`, no). `pragscan.py` es solo diagnostico.
- Una diferencia de `emu.py` en una funcion con los bytes del original no bloquea: se apunta.
- **Un global que solo usa una funcion puede ser un `static` local de ella** (`tools/decomp/staticlocal.py`). Ya buscado en todas: lista en `docs/decisiones-20261225b.md`.
- **Descartado, medido con el arbol entero (no repetir):** `char_traits::length` con `unsigned int` en `std/string.h`; la copia de `std::string` por el campo de bits; el constructor de `ColliResult_unk` con el cero en un local para todos; `align` en `splits.txt` para `bte/bd` y Gecko_ExceptionPPC.

## Topes
**Tramo: 1 h 45 min. Funcion: 40 min**, 1 h 15 min las de mas de 2 KB; **10 min por barrido**. Al tope: nota con las formas contadas (naturales y de barrido por separado), parche si mejora, y siguiente. Lo descartado solo se repite con una idea nueva escrita antes.
**Corte:** si a la hora no has cerrado nada ni has dejado una funcion claramente mas cerca, termina el tramo.

## CI de GitHub
**Todo lo que `ninja` ejecute usa solo la biblioteca estandar de Python** (el contenedor del CI no tiene mas: en causas11 la main estuvo sin compilar por esto). Si anades o cambias un script que llama el build, pruebalo con `python3 -I -S`. La sesion principal mira el CI tras cada push.

## Metodo
- **Casi iguales (C):** `mwregs` primero (`tools/decomp/mwregs/README.md`: que par esta cruzado y que orden lo arregla); agrupa por sintoma antes que por funcion; despues las formas de `/home/claude/agentes/formas.md` que casen, a mano y con juguete (`tools/decomp/juguete/`, `gs.py`). Si el cambio que pide mwregs no se mueve tras 4 formas, siguiente.
- **Estructura (E y M):** `estdiff.py`, contar trozos, leer el asm del trozo con `audit/rd.py` y reescribirlo; `est`/`raw` por trozo. Si un lado lleva en linea lo que el otro llama, primero que tiene que entrar o salir.
- `var.py <unidad> <simbolo> <variantes> --est`: varias variantes por llamada. Una bajada grande de `raw` confirma la causa. Con est 1-2, antes `estdiff.py --raw`: a veces es un `@N` repetido.
- Sintoma en `formas.md`, despues `docs/trucos-mwcc.md` y `docs/mwcc-blockers.md` (grep).
- Al cerrar una, busca gemelas (`twins.py`) y aplica la forma antes de seguir.
- **Tras `. conf.sh` el directorio cambia:** usa `bash conf.sh` o vuelve a tu copia antes de seguir.
- **Forma nueva que cierra algo:** al momento, una linea en `/home/claude/agentes/nueva-X.md` (sintoma -> forma (donde cerro)).

## Enlazar
`linkwhy.py <unidad>` da el primer simbolo fuera de sitio; se arregla ese y se repite. Con `linkwhy.py` y `linktest.py` (0 bytes): `weakorder.py`, `poolorder.py`, `sdata2cmp.py`, `rttiorder.py`, `blorder.py`, `symidx.py`. Causas vistas:
- un corte de `splits.txt` mal puesto, o un nombre;
- una copia debil que en el original emite otra unidad, o al reves (una funcion normal en un `.cpp`, no en la cabecera);
- el orden de las copias, que sigue al primer uso; el de los miembros de una plantilla, el de declaracion en la clase;
- un constructor vacio declarado que en el original es el implicito;
- una ayudante `static inline` que en realidad era una funcion normal que quito el enlazador;
- el orden de los `static` en `.rodata`, y una constante escrita de otra manera;
- la constante int -> float o una cadena de una funcion que quito el enlazador.
Una unidad con funciones pendientes tambien se mira: con `linkwhy.py`, todo lo que no sea el desplazamiento de esas funciones se puede arreglar ya.

## Comprobar cada cierre
- objdiff-cli al 100 % (`pct.sh`), `mnemcheck.py`, y en `tools/decomp/audit/`: `brdiff`, `masks`, `i2f`, `consts --unit`, `callseq`, `fnaddr --unit` sobre la unidad.
- **`tools/decomp/audit/emu.py <unidad> <simbolo>` a cada funcion que cierres**, y `emupath.py` si ejecuta menos del 90 %. Si da distinto con los bytes iguales, `tools/decomp/emunames.sh`. Si `emu.py` falla, apuntalo: no cuenta como comprobada.
- Un error de logica solo es real si el asm lo demuestra: se arregla con esa prueba y se apunta en «Para el port» con la direccion, las instrucciones y con que deberia notarse en el juego.

## Formas raras
**Tipos ya aprobados** (local u objeto que nadie lee; asignacion, valor inicial o llamada muerta; miembro de `std::vector`, `SimpleArray`, `SimpleVector` o `FixedArray_unk` especializado en su `.cpp`; valor en un struct de un campo; funcion muerta que quita el enlazador): al fuente, si la funcion llega al 100 %, `emu.py` da lo mismo, el original muestra el rastro (instrucciones, registros, huecos de pila o sitio del pool; di cual), se han probado antes al menos **8** formas naturales y lleva `// inferred:` con ese rastro.

**Funciones agotadas (regla de las 40).** Cualquier otra forma va al fuente si cumple TODO:
1. la funcion llega al 100 % en objdiff-cli con ella, y `emu.py` da lo mismo que el original;
2. no usa `asm`, `#pragma`, `goto` ni `volatile`, ni `#ifdef` para una sola unidad, y no lee memoria fuera de su objeto;
3. el original muestra el rastro: instrucciones, registros, huecos de pila o sitio en el pool. Di cual;
4. se han probado antes al menos **40** formas naturales, contando las de lotes anteriores apuntadas en `docs/`. Un barrido automatico cuenta como mucho por 20;
5. lleva `// inferred:` con ese rastro.
Las del grupo Z ya cumplen el recuento (compruebalo en sus notas).

**Permisos nuevos (usuario, 2026-12-26).** Los tres primeros piden siempre: el resto de la funcion ya igual, `emu.py` igual, el rastro en `// inferred:`, commit propio y una fila en las notas (tabla aparte por permiso).
1. **Inline `asm` de una o dos instrucciones**, si es lo unico que falta para el 100 %. No vale para mover registros ni para cambiar de orden instrucciones que ya salen: tiene que ser una instruccion que el compilador no genera desde C (como el `fsel` de LayerOcclusionCPU). Si un intrinseco da lo mismo, el intrinseco.
2. **`volatile` en un miembro o un global**, solo si lo escribe un callback o una interrupcion, y diciendo cual.
3. **20 formas naturales en vez de 40**, solo en una funcion que sea **lo unico** que impide enlazar una unidad de **10 KB o mas**: `linktest.py` tiene que dar 0 bytes con ella cerrada. Un barrido cuenta como mucho por 10. En las demas siguen siendo 40.
`#pragma` y `goto` siguen sin valer fuera de lo que nombra la regla 2 de `CLAUDE.md`.

Las que solo sirven para **enlazar** necesitan lo mismo, con el rastro en el sitio exacto del pool o del orden de enlace; antes, una instanciacion explicita. **Cada una en su commit y con su recuento de naturales y de barrido por separado: la que no lo traiga no se integra.** Todas en una tabla «Formas raras» de tus notas: unidad, funcion, direccion, bytes, forma, rastro y formas probadas (**naturales y de barrido por separado, contadas de verdad**), con las de la regla de las 40 aparte. La sesion principal las revisa antes de integrar. La que no cumpla: parche minimo en `docs/causas12-20261228-parches/<unidad con _>-<funcion>.patch`.
Un alias de un local (`T*& e = element;`) es natural y vale.

## Perdidas y bajadas
**Se puede sacar del 100 % una funcion ya cerrada** si se cumple todo: su unidad esta sin enlazar y ninguna unidad enlazada deja de estarlo; los bytes que se cierran superan a los que se pierden; `emu.py` da lo mismo que el original en la que baja, y el cambio acerca el tipo o la cabecera a lo que muestra el original; y queda en una tabla «Perdidas» de tus notas: funcion, bytes, antes -> despues, a cambio de que. Cualquier perdida que no este en esa tabla es un fallo. Rehacerlas es lo primero de la cola que lleve esa unidad.
Bajadas de funciones que no estaban al 100 %: 1 punto como mucho, solo por registros o pila, a cambio de mas bytes, y en una tabla.

## Permisos
- `splits.txt`: cortes con pruebas (`linktest.py` a 0 bytes o la funcion que faltaba al 100 %, build limpio, `main.dol: OK`, ninguna perdida) y una linea en las notas. Compilador por unidad (Wii/1.5, `game_units.json`) y `add_relocations`: con las mismas pruebas.
- `symbols.txt`: renombrados, `scope:local`, simbolos nuevos. `game_units.json` (`matching: true`): con todas las funciones al 100 %, `linktest.py` 0 bytes y `main.dol: OK`: **marcala tu mismo en ese momento y dilo en el resumen**.
- `configure.py`, `tools/project.py`, flags y el resto de `config.yml`: no (el relleno `pad_symbol` es solo de `bte/bd` y Gecko_ExceptionPPC, y ya esta). mwcceppc bajo gdb con `mwregs`: si, solo lectura.
- `std/string.h`, `std/string_members.h`, `std/vector.h`, `std/list.h`, `std/stdexcept.h` y `math/Vec.h` no se tocan: parche y aviso; lo mide la sesion principal con el arbol entero.
- Cabeceras compartidas: solo si cierran o enlazan algo, con re-emparejado en lote (`labeldiff_units.py`, `relabel.sh`, `refmap2.py`) y avisando en las notas de que unidades has re-emparejado. En una muy incluida cada nombre de parametro gasta un `@N` (un accesor inline 4, `virtual ~X() {}` 7): compruebalo en cuatro unidades de familias distintas antes de compilar todo. Si una firma cambia de orden, repasa TODAS las llamadas: el compilador no avisa.
- Las cabeceras de `Event/` son de la cola EN y las de `atn/` de luces y escena, de L: si otra necesita cambiar una, parche y aviso.
- **Una unidad, una sola cola:** no toques unidades que no esten en tu lista, salvo re-emparejar.

## Commits
- **Commit en cuanto cierre algo**: `tools/decomp/precommit.sh --pd <unidades> | tail -8` hasta `PRECOMMIT OK`; luego `lbl_8087D6E8`/`lbl_8087D6EC` y `sInstance` (0x8087EE78) como estaban en `symbols.txt` si cambiaron. Mensaje `Match Clase::metodo (0x<dir>)`, y al final la linea `Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>`. Ningun `.orig` en el commit.
- `GameEventScript`, `Event/Manager`, `PacketPack` y `BattleTask` se re-emparejan con `refmap2.py` (MAINREF), no con `pd.sh` ni `--pd`; si empareja mal, `posmap.py <unidad>`. La tabla de saltos 0x8078A788 de GameEventScript se corrige a mano en `symbols.txt` tras `refmap2.py`.
- Cada 30 min: `git diff > /home/claude/scratch-X/wip.patch`. Si te reanudan, sigue con la MISMA cola hasta la hora tope nueva que te den.

## Notas y final
- `docs/causas12-20261228-qX.md`: hora de inicio; por funcion, direccion ENTERA (0x........), `est`/`raw` antes -> despues, forma, `emu.py`, formas probadas (naturales / barrido) o motivo del descarte en una linea; Unidades enlazadas; Formas raras; Perdidas; Bajadas; Parches; **Para el port**; **Formas nuevas** (seccion `## Formas nuevas`, una linea `- sintoma -> forma` cada una); decisiones. **Lo no trabajado, en un apartado `## Sin mirar`**, sin mezclar con lo que solo se leyo.
- Tope: el de tu prompt (mira `date`). **No termines antes si quedan funciones de tu lista sin mirar.**
- Al acabar: todo en commits, `git status` limpio, y escribe `/home/claude/agentes/fin-X` (una linea: funciones y bytes cerrados por grupo, y unidades enlazadas). Responde solo con un resumen de 10 lineas como mucho.
