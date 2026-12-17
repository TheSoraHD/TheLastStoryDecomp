# Siguiente sesion

**La version al dia es `claude/SIGUIENTE_sesion.md` del proyecto.** Ultimo lote de la decomp: `causas2-20261217` (17202 / 18114, codigo 79,81 %), notas en `docs/causas2-20261217.md`. Lo de abajo es de lotes anteriores.

**Ultimo lote: `ceros-20261210`** (8 h, secuencial). Funciones del juego al 0 % y huecos del enlazado del port. Resultado en `claude/ceros-resultado-20261210.md`; para el port, `claude/port-ceros-20261210.md` y `claude/ports-sync24-notas.md`.

**Lotes anteriores:**

- `decisiones-20261210`: decision D1 de bajas3 (Light fn_80079994).
- `espejo-20261210`: `claude/espejo-resultado-20261210.md`.
- Sync23 del port: `claude/ports-sync23-notas.md`.

**Mains:**

- **Decomp:** la de `ceros-20261210` (ver el final de este fichero).
- **Port:** el merge de `huecos-20261210`; `DECOMP_BASE` = esa main de la decomp. Paquete `lastworld-linux-x86_64-<commit>.tar.gz` enviado el 2026-12-10.

**Cifras de la decomp:**

- Funciones al 100 %: **16601** / 18114.
- Codigo 68,86 %, datos 77,19 %, unidades 770.
- lost 0, labelcheck 10, rep100 6, avisos 382.
- Funciones del juego al 0 %: 10, todas con bloqueo conocido:
  - asm no aprobado: LH_Binary x2, LayerOcclusionCPU;
  - ciclo de MemoryManager: SmallAllocator x2;
  - MSL sentry/flush sin vtables de streams: WordWrap x3;
  - recursion de `~Curve`: Event/Manager size/clear.

**Stubs del port:** 166 (122 funciones de SDK/red/en linea/MSL; 44 datos). 39 datos con valor inicial copiados del main.dol.

## En cada sincronizacion del port

- Mirar el PR de Aurora https://github.com/encounter/aurora/pull/326 (`TheSoraHD:gx-efb-depth`, profundidad del EFB de 24 bits). Desde la nube: `git ls-remote origin "refs/pull/326/*"` en `extern/aurora`, y comprobar si `refs/pull/326/head` esta en `origin/main`. El 2026-12-10 seguia sin fusionar: main de Aurora en `f77492f`, rama del PR en `708a630`.
  - Si se fusiona: actualizar el submodulo `extern/aurora` a un commit que lo tenga y borrar `port/patches/aurora/0002-efb-depth-24bit.patch`. Comprobar que la opcion sigue llamandose `AuroraConfig::efbDepthBits` (`port/src/host/main.cpp`).
  - Si piden cambios: rehacer el commit en la rama del fork y copiar el mismo diff al parche 0002.
  - Si se cierra sin fusionar: el parche se queda en el port.
- `build/win` se configura con `$(sh port/tools/cloud_deps.sh --flags)`. Los tests de Windows no corren en la nube porque wine aborta (guia §51).
- `check_wii_branches.py` necesita `unifdef` (`apt install unifdef`); sin el, se salta la comprobacion sin fallar.
- Stubs desde cero: vaciar `stubs_auto.S`, `aliases.ld` y `dol_data_table.inc`, enlazar y pasar `gen_stubs.py` con el log.

## Decisiones pendientes

- Ninguna nueva de este lote (`claude/decisiones-pendientes-ceros-20261210.md`: opciones posibles que necesitarian aprobacion).
- Siguen abiertas las de lotes anteriores que no se aprobaron.

## Que atacar despues

- **Gemelas** (`twins.py --min 200 --fuzzy 80 --top 3`): fue lo que mas rindio en espejo. Quedan parejas por mirar en la familia de enemigos, GameCamera fn_80384188 (95,2, hermana de fn_80385B48 al 98,5) y los tres `ApproachCharas_unk` de GameEventScript (95,9).
- **PacketPack fn_804E7AC0 (99,19):**
  - queda el ctor vacio de `PPCharaEntry_unk`, que el original no tiene;
  - quitarlo hace POD la entrada, y las copias de fn_804E6DD0/fn_804E9C64 dejan de ser miembro a miembro;
  - lo del original: copia miembro a miembro en fn_804E7434 y fn_804E6DD0, y en bloque las palabras 0x34-0xAF en fn_804E9C64;
  - idea: un subobjeto POD para 0x34-0xAF con algo que deje la clase no-POD sin un ctor que se llame.
- **GimmickManager LoadSeTableTask::vf0C (99,82):** queda un cruce de registros r17/r20 (`size` frente al puntero fuente de las copias inline de cadenas). `regperm.py` no sirve aqui: la funcion esta definida dentro de la clase.
- **Separadores de `atn::Csv`** (`lbl_8087D708`/`D710`/`D720`, en tramos `auto_` de `.sdata`):
  - los leen muchas unidades, asi que son globales de una unidad entre AreaEffConfig y AudioDevice (ArenaTask, Arms, ArmsCreate_unk o AABBTree) o de la siguiente;
  - partirlo quitaria 3 datos de la copia del main.dol en el PC;
  - necesita pruebas para `splits.txt`.
- **MapTask fn_804A0F80 (5 %):** el original inlinea todos los Lerp y operadores. Con un helper por area sube a 27 %; con los Lerp a mano, a 47 %. El coste de las candidatas de color (ctor y `operator=` de `atn::Color`) es mayor en nuestras cabeceras.
- **El `""` del `new` en el pool de LH_Motion_cont** (`Get_unk<LoadMotion>`, 97,4): esta a 0x1B, detras de los mensajes de `std::string`. Necesitaria una funcion que use esos mensajes antes en la unidad (funcion inventada: pide aprobacion).
- Los ~159 por debajo del 90 % son casi todos bloqueos conocidos (registros, presupuesto de inline, pila, `vector::clear`/`resize`).

## Pendiente de probar en el PC

- **ceros-20261210** (`claude/port-ceros-20261210.md`): ningun cambio de logica.
  - Las tablas de sonidos de los eventos (SE_UICOM_*, SE_CGCS1_*/SE_CGGR1_*) y los nombres de los comandos salen ahora del ejecutable, no de la copia del main.dol.
  - Los datos `.sbss` que eran stubs ahora los define su unidad.
- **Formas nuevas de espejo, misma logica** (lista en `claude/port-espejo-20261210.md`):
  - salto de aranas y cangrejos;
  - camara;
  - rutas de GameScene;
  - EnemyTasha y EnemyQuarkSecond;
  - absorcion del Kraken;
  - sonido de ambiente por lineas;
  - combate con el demonio grande (Em203GreaterDaemon fn_80292DB4 ahora devuelve `int`).
- Luces direccionales (Light fn_80079994: `fneg` en lugar de multiplicar por -1, mismo resultado).
- Danos enormes al bloquear (`claude/prompt-8h-combate.md`, nunca ejecutado): el usuario ya no los ve (2026-12-10). Se da por resuelto salvo que reaparezca; si vuelve, ese prompt sigue valiendo.
- Lluvia (Rain fn_800B257C, formas nuevas de bajas3): mas adelante.
- Movimiento de los companeros controlados por la IA (TeamAI Move_unk, formas nuevas de bajas3; en espejo tambien TeamAI fn_805AE5E8/fn_805AE7B4): que sigan a Zael y se coloquen bien en combate.
- Textos que pasan por subcadenas de `std::string`/`std::wstring` o por `stringstream::str()`: el usuario ve bien los textos del juego; se da por bueno.
- `PORT_GUARDHEAP=1` (cada reserva en su bloque con pagina de guarda: detecta desbordes y usos tras liberar) solo existe en Linux. Es para una pasada en la nube con los datos del usuario, no para su PC con Windows.
- Al final del testeo, rendimiento de `efb_depth` (activada y desactivada) en el Capitulo 40.
- La prueba headless hasta el titulo de esta sesion no se pudo hacer: el puente con el PC no estaba conectado.

## Medida

- Para buscar: `tools/decomp/valscore.py` y `tools/decomp/twins.py`.
- Para dar una funcion por cerrada: `pd.sh`, objdiff-cli al 100 %, mnemcheck y poolcheck.
- Para cambios en cabeceras muy incluidas: copia de referencia en un worktree, `labeldiff_units.py` y `relabel.sh` (`docs/ceros-20261210.md`, hallazgos).
