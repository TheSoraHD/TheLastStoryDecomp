The Last Story — Decompilación
==============================

[![Code](https://bytematch.dev/TheSoraHD/TheLastStoryDecomp.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/TheSoraHD/TheLastStoryDecomp)
[![Functions](https://bytematch.dev/TheSoraHD/TheLastStoryDecomp.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/TheSoraHD/TheLastStoryDecomp)

Decompilación de **The Last Story** (Wii, versión europea `SLSP01`). El objetivo es un código C/C++ que,
compilado con los compiladores originales de Metrowerks, produzca un `main.dol` idéntico byte a byte al del juego.

Este repositorio **no contiene** ningún fichero del juego. Para compilarlo hace falta una copia propia del disco
(`orig/SLSP01/sys/main.dol`, SHA-1 `d4275869483fbc681f2ce6eddfbd9742e40c6b64`).

**In short:** a complete, byte-identical decompilation of *The Last Story* (Wii, PAL). Every function and every byte of
data of `main.dol` comes from the C/C++ in this repository. No game files are included: you need your own copy. What is
left is readability: natural code, real types and proven names. The documentation is in Spanish; issues and pull requests
in English are welcome.

Estado
------

A 29 de diciembre de 2026, **terminada en bytes**:

| | |
|---|---|
| Funciones | 18109 / 18109 |
| Código | 100 % |
| Datos | 100 % |
| Unidades enlazadas desde el fuente | 1092 / 1092 |
| `main.dol` | idéntico al original (SHA-1) |

**Qué significa el 100 %:** al compilar este fuente con los compiladores de la época sale el mismo `main.dol` que lleva
el disco, sin copiar de él ni un tramo.

**Qué no significa:** que el fuente sea el que escribió el estudio. El ejecutable no guarda los nombres de casi nada, ni
los comentarios, y a veces varias formas de escribir una función dan los mismos bytes. Por eso en el código hay:

- **nombres por poner:** `fn_8013CB68` (función en esa dirección), `vf10` (virtual), `m04` (miembro) y `_unk` (nombre
  inventado). Se cambian solo cuando algo demuestra el nombre real: una cadena del juego, su RTTI o una librería pública;
- **comentarios `// inferred:`**, en lo deducido (qué es un campo, para qué sirve una función);
- **comentarios `// codegen:`**, en las formas que están solo para que el compilador dé el mismo código. Son lo menos
  natural del fuente, y lo que se está quitando ([lista](docs/formas-aprobadas.md)).

Compilar
--------

El proyecto usa la plantilla de [decomp-toolkit](https://github.com/encounter/decomp-toolkit) con
[ninja](https://ninja-build.org/) y [objdiff](https://github.com/encounter/objdiff).

1. Copia `main.dol` del disco en `orig/SLSP01/sys/main.dol`.
2. Consigue los compiladores de Metrowerks (GC/Wii) en `build/compilers/` y `sjiswrap.exe` en `build/tools/`.
3. `python3 configure.py` (en Linux/macOS, con `--wrapper` apuntando a [wibo](https://github.com/decompals/wibo) o wine).
4. `ninja`.

Tarda unos minutos y tiene que acabar en `build/SLSP01/main.dol: OK`: es la comprobación del SHA-1. El CI hace lo mismo
en cada push. Montaje completo en Linux: [`docs/entorno-nube.md`](docs/entorno-nube.md); la plantilla, en
[`docs/getting_started.md`](docs/getting_started.md).

Contribuir
----------

No queda ninguna función por cerrar. Lo que ayuda ahora:

- **Quitar formas raras.** `python3 tools/decomp/raras.py --lista src/<fichero>` las enseña con su motivo, y
  `python3 tools/decomp/sobra.py <unidad>` prueba qué se puede quitar sin que cambie el objeto.
- **Unificar tipos y firmas:** un tipo en una sola cabecera, y una función declarada una sola vez, en la de quien la
  define (`python3 tools/decomp/calidad.py --tipos --firmas`).
- **Nombres reales**, con su prueba.
- **Comentarios** que ya no son verdad.

La única condición es que `ninja` siga dando `main.dol: OK` en cada commit. Las reglas completas están en
[`CLAUDE.md`](CLAUDE.md).

Cómo se escribe el código
-------------------------

- La forma más normal que dé el mismo objeto: la sentencia directa, con el miembro o el método de la clase.
- Métodos dentro de su clase; `extern "C"`, solo para funciones que no son de ninguna.
- Las funciones de un `.cpp` van en el orden del `.dol`: el compilador las emite como están escritas.
- Comentarios en inglés y en ASCII, para decir un porqué. El detalle, en `CLAUDE.md`.

Estructura
----------

- `src/`: código del juego (motor `atn/`, `Event/`, `AI/`, `chr/`, `db/`, `gmk/`, `game/`, `MP/`).
- `include/`: cabeceras del juego y del motor.
- `libs/`: librerías de Nintendo, Metrowerks y terceros (ver Agradecimientos).
- `config/SLSP01/`: `splits.txt`, `symbols.txt`, `game_units.json`, `libs_ref.json`.
- `tools/decomp/`: scripts de comparación y de análisis del compilador ([índice](tools/decomp/README.md)).
- `docs/`: formas y trucos del compilador, clases, librerías e [historial](docs/historial.md).

Agradecimientos
---------------

Este proyecto se apoya en el trabajo de muchas otras decompilaciones y herramientas. Gracias a todos sus autores.

### Herramientas

- [decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff)
  y [sjiswrap](https://github.com/encounter/sjiswrap), de encounter.
- [wibo](https://github.com/decompals/wibo), de decompals.
- [decomp.dev](https://decomp.dev) y la comunidad de decompilación de GameCube/Wii.

### Fuentes de librerías usadas en `libs/`

- [xbret/xenoblade](https://github.com/xbret/xenoblade) (CC0): RVL SDK, NW4R, MSL, Runtime, MetroTRK y NdevExi2A
  (`libs/`, ver `libs/LICENSE.xenoblade`).
- [SMGCommunity/Garigari](https://github.com/SMGCommunity/Garigari) (CC0), decompilación de Super Mario Galaxy 2:
  módulos del RVL SDK (BTE, VI, NAND, KPAD, NWC24, THP…) en `libs/smg2`.
- mscharged-decomp (CC0), decompilación de Mario Strikers Charged: KPAD, DWC, NHTTP, SO y GameSpy en `libs/msc`.
- [zeldaret/ss](https://github.com/zeldaret/ss) (CC0), decompilación de Skyward Sword: NW4R de 2010 en `libs/ss_nw4r`.
- [zeldaret/tp](https://github.com/zeldaret/tp) (CC0), decompilación de Twilight Princess: HOME Button Menu en
  `libs/tp_revolution`.
- [doldecomp/mkw](https://github.com/doldecomp/mkw) (CC0), decompilación de Mario Kart Wii: SO, DWC y GameSpy.
- [Swiftshine/key](https://github.com/Swiftshine/key) (CC0), decompilación de Kirby's Epic Yarn: cabeceras del SDK,
  WPAD y `HBMAxSound` en `libs/key`.
- [koopthekoopa/wii-ipl](https://github.com/koopthekoopa/wii-ipl) (CC0): SSL y AXFX.
- [revvmp/pokemon-rumble-decomp](https://github.com/revvmp/pokemon-rumble-decomp) (MIT): AXFX y `db_DbgPrintBase`.
- [nitrocaster/GameSpy](https://github.com/nitrocaster/GameSpy) (BSD-3, código de IGN): GameSpy OpenSDK, base de `libs/gamespy`.
- [Boost](https://www.boost.org/) 1.35 (Boost Software License 1.0): subconjunto en `libs/boost`.
- Bluedroid (Apache 2.0, Broadcom), a través de las decompilaciones anteriores: pila Bluetooth (BTE).
- [robojumper/sdk_2009-12-11](https://github.com/robojumper/sdk_2009-12-11), decompilación del Revolution SDK de
  diciembre de 2009 (robojumper y muff1n): cuerpo de `KPADGetMplsZeroDriftMode` en `libs/msc/src/RVL_SDK/kpad/KPAD.c`
  y la forma de las funciones de Motion Plus de `libs/msc/src/RVL_SDK/kpad/KPADMpls_unk.c` (`KMPLS.c`: `dpd_revise_scale`,
  `calc_mpls_dir`, `revise_dir_dpd`, `set_calibration_data`).
  El repositorio no declara licencia.

### Consultados como referencia (sin copiar código)

- [doldecomp/ogws](https://github.com/doldecomp/ogws) (Wii Sports), [Etrainquandt17/Whippy](https://github.com/Etrainquandt17/Whippy)
  y [riptl/wii-symbols](https://github.com/riptl/wii-symbols) (tamaños de símbolos de otros juegos).

Licencia
--------

El código propio de este repositorio se publica bajo CC0 1.0 (ver [`LICENSE`](LICENSE)). Las librerías de `libs/`
conservan la licencia de su origen (ver los `LICENSE` y `README` de cada carpeta).
