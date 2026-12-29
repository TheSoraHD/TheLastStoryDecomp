# CLAUDE.md — Decompilación de The Last Story (Wii, PAL `SLSP01`)

Repo `TheSoraHD/TheLastStoryDecomp` (plantilla decomp-toolkit + objdiff + ninja). El `main.dol` original (`orig/SLSP01/sys/main.dol`, SHA-1 `d4275869483fbc681f2ce6eddfbd9742e40c6b64`), los compiladores (`build/compilers/`) y `sjiswrap.exe` están en el repo privado `TheSoraHD/tls-build`. Comunicación con el usuario en español.

**Estado (2026-12-29): terminada en bytes.** 18109 / 18109 funciones, código y datos al 100 %, 1092 / 1092 unidades; `main.dol` sale entero del fuente. La americana (`SLSEXJ`) también, con el mismo fuente: `configure.py -v SLSEXJ` (`docs/version-usa.md`). **Lo que queda es legibilidad:** que el fuente se parezca a lo que escribió un programador, sin perder un byte.

> Este fichero se carga en cada sesión y en cada agente: **mantenerlo corto** (menos de 12 KB). Ni relatos ni trucos: van en `docs/`.

## Reglas innegociables

1. **`main.dol: OK` en todos los commits.** Todo está enlazado, así que el SHA-1 lo valida todo: `ninja` tiene que acabar con `build/SLSP01/main.dol: OK`. Ninguna función baja del 100 %, ni un rato. Lo que no salga idéntico se deja como estaba.
2. **No se añaden formas raras** (`asm`, `#pragma`, `goto`, `volatile`, asertos vacíos, valores que nadie lee, especializaciones y structs de un campo para mover un registro...). Las que hay están aprobadas donde están, y solo ahí: `docs/formas-aprobadas.md`, que se genera con `tools/decomp/raras.py --md`.
   Cambiar una forma rara por otra solo vale si la nueva es claramente más natural (escala, abajo).
   Si algo nuevo necesita una excepción, se pregunta antes.
3. **`codegen` e `inferred` no son lo mismo:**
   - `// inferred: motivo`: tipo, nombre o significado deducido, sin prueba en el binario.
   - `// codegen: motivo`: algo que está solo por el compilador; di qué rastro del original lo pide (dirección, registro, pila, sitio en el pool). Si una forma normal da el mismo objeto, se cambia y el comentario sobra.
   - **Lo que el juego calculaba y no usaba es `inferred`** solo si el comentario cita la prueba: instrucciones propias en el binario cuyo resultado nadie usa (una llamada, un store, una cuenta), o una función muerta con sus cadenas o constantes en el pool. Lo que no deja instrucciones y solo mueve un registro, un hueco de pila o el orden es `codegen`. En la duda, `codegen`.
4. **Nombres, solo con pruebas.** Un `fn_`, `vfXX`, `mXX` o `_unk` se renombra si lo demuestra una cadena del juego, una RTTI, el RSO americano (`docs/classes.md`), una librería pública o un dato inequívoco, con la prueba en `// inferred:`. Lo deducido por lo que hace la función no basta.
5. **Enum de `chr/control_appear`:** tiene que ser el **24281**. Lo mueve cualquier `inline` o nombre de parámetro nuevo en una cabecera que lea esa unidad. Si `main.dol` deja de salir tras tocar una cabecera, lo primero es `python3 tools/decomp/enumcount.py`; con `--ajusta` lo corrige en unos minutos.
6. No tocar sin avisar y explicar: `splits.txt`, `symbols.txt` (salvo renombrados con pruebas), `configure.py`, `tools/project.py`, `config.yml`, flags y compiladores.
7. No subir ficheros originales (`orig/`, `.dol`, ISO, assets).
8. Trabajar en rama, nunca en `main`; un commit por función, tipo o cambio pequeño, con un mensaje que diga qué forma se quita, y las líneas de atribución del sistema. `git push` y merge, solo con permiso explícito en la sesión.
9. Nada destructivo (`reset --hard`, `push --force`, `rm -rf` fuera de `build/`) sin confirmación. No salir del repo.
10. **No reescribir por gusto.** Un cambio entra si baja de escalón, quita código, arregla un tipo o corrige un comentario falso. Cada cambio de más es un conflicto en el port de PC, que sincroniza este árbol (también `tools/`).
11. **Trabajo secuencial por defecto:** no lanzar agentes sin preguntar antes al usuario. Codex y cualquier otro agente siguen estas mismas reglas (`AGENTS.md` remite aquí).
12. Lo que llame el build, solo con la biblioteca estándar de Python (el contenedor del CI no tiene más). Mirar `gh run list` antes de un merge.

## Qué es más natural (de mejor a peor)

1. La sentencia normal, con el miembro o el método de la clase.
2. Un local con nombre, un `const`, un orden de declaraciones, un accesor con nombre que usan varias funciones.
3. Una inline propia de una función, por valor o por `const&`; `noinline`.
4. Un local que nadie lee, un valor en un struct de un campo, un `enum` para que no se propague, un aserto vacío, una especialización, una función muerta.
5. Desplazamientos a mano, `goto`, `volatile`, `#pragma`, `asm`.

`raras.py` cuenta por estos escalones. **No son raras** las funciones muertas que quitó el enlazador cuando el pool demuestra que existían: el juego las tenía.

## Estructura del código

- **Un tipo, una cabecera; una función, una firma.** Nada de vistas parciales por fichero ni de repetir un `extern "C"` en cada `.cpp`: la declaración va en la cabecera de quien define la función.
- Métodos y virtuales, como miembros de su clase; `extern "C"` solo para funciones sin clase. Prohibido declarar un nombre mangled (`__ct__…`, `__vt__…`) o escribir el puntero de la vtable a mano.
- Datos del propio split, definidos en el fuente; `extern lbl_` solo para datos de otras unidades.
- Orden del fuente = orden del `.dol` (`-ipa file`): `tools/decomp/ordercheck.py <unidad>`.
- Virtuales sin nombre `vfXX` (desplazamiento en la vtable); no virtuales `fn_<dirección>`; clases y ayudantes de nombre inventado, con `_unk`; miembros `mXX` (`m04`).
- `chr::Chara_unk` = `CharaTask`. Tipos del motor: `atn::Vector3`, `atn::Matrix3x4` (`include/math/Vec.h`), `atn::CsvBase<...>` (`include/atn/Csv.h`), `atn::Loader`.
- Comentarios de código en ASCII (sjiswrap) y en inglés; dicen un porqué, no el historial de intentos ni lo que ya se lee en el código.
- Ficheros: `<familia>/<Clase>.cpp`; `<ruta>_cont.cpp` = continuación de una unidad.

## Cómo se comprueba un cambio

```bash
ninja                                              # todo + SHA-1: tiene que dar main.dol: OK
ninja build/SLSP01/src/<unidad>.o                  # una unidad
python3 tools/decomp/igual.py <unidad>             # el objeto, igual que el de una copia de referencia (TODO=1: todos)
python3 tools/decomp/cmp.py <unidad> [filtro]      # OK/DIFF por función
python3 tools/decomp/odiff2.py <unidad> <símbolo>  # instrucciones distintas
python3 tools/decomp/fasm.py <unidad> <dirección>  # asm del original, compacto
python3 tools/decomp/enumcount.py [--ajusta]       # el enum de chr/control_appear
python3 tools/decomp/sobra.py [--apply] <unidad>   # formas que se pueden quitar sin cambiar el objeto
python3 tools/decomp/raras.py [--lista] [ruta]     # formas codegen por escalón
python3 tools/decomp/calidad.py [--tipos] [--firmas]   # medidas de legibilidad
tools/decomp/precommit.sh <unidades...>            # comprobaciones antes de un commit
```

- Un cambio en una cabecera se comprueba con el árbol entero. Las etiquetas `@N` que se renumeran no cambian el `.dol`, pero `report.json` empareja por nombre: `etiquetas.py` y otro build antes de cerrar.
- `sobra.py` compila cada candidato y compara el objeto: es lo primero que hay que pasar a una unidad. No toca cabeceras.
- Si la forma natural cambia el objeto: primero el diagnóstico (`tools/decomp/mwregs/`: `mwx.py`, reparto de registros; `planif.py`, planificador; `presupuesto.py`, inlining), después la forma. 30 minutos por función como mucho.
- Tras `configure.py`, `git diff config/`: puede añadir `data:string_table` a un símbolo de `symbols.txt` (0x8075765C) que no se sube.

## Entorno

- Montaje en la nube y trabajo con agentes: `docs/entorno-nube.md`.
- Juego: `Wii/1.3`, `-ipa file`, `-func_align 4`, `-RTTI on`, `-str reuse,readonly`, `-sdata 4 -sdata2 4`, `-use_lmw_stmw on`, `-enc SJIS`. Cinco unidades van con `Wii/1.5` (`mw_version` en `game_units.json`).
- Enlazador `GC/1.3.2` (el único que da el `.dol` exacto). Runtime `GC/3.0a5.2`. SDK `Wii/1.1`; red `GC/3.0a5.2`; DWC y GameSpy `Wii/1.3 -func_align 16 -sdata 0 -sdata2 0`; NW4R SND `GC/3.0a5.2`.
- Unidades del juego: `config/SLSP01/game_units.json`, fuente en `src/<name>`. Librerías: `config/SLSP01/libs_ref.json`.

## Dónde está cada cosa (leer solo lo que haga falta)

- `docs/formas-mwcc.md`: qué forma del fuente da qué código, por síntoma. `docs/trucos-mwcc.md` y `docs/mwcc-blockers.md`: trucos y bloqueos. Los tres, con `grep`, nunca enteros.
- `docs/formas-aprobadas.md`: formas raras que hay, por fichero.
- `docs/inlining.md` (presupuesto de inlining), `docs/msl_cpp.md` (`basic_string`, `vector`, `list`), `docs/fuente-enlazable.md` (qué hace que un fuente enlace), `docs/classes.md`, `docs/game_units.md`, `tools/decomp/README.md`.
- `docs/historial.md`: lotes hechos. Sus notas, y las herramientas que cerraban funciones, ya no están en el árbol: `git show 1712148e:<ruta>`.
- **Ficheros grandes, nunca enteros:** `config/SLSP01/symbols.txt` (3 MB), `splits.txt`, `docs/classes.md`, `build/SLSP01/report.json` y los `.s` de `build/SLSP01/asm`. Filtrar también la salida de `ninja` (`| tail`).

## Antes de dar una tarea por terminada

- [ ] `ninja` con `main.dol: OK`, `enumcount.py` en 24281 y sin avisos nuevos del compilador.
- [ ] Ninguna forma rara nueva; las que cambian, a un escalón mejor. `docs/formas-aprobadas.md`, al día.
- [ ] Comentarios `inferred` y `codegen` puestos, y los que ya no son verdad, fuera.
- [ ] Commit en la rama y, al cerrar un lote, una fila en `docs/historial.md`.

## Mapa del `.dol` (`.text`)

| Rango | Contenido |
|---|---|
| `0x80004000–0x800062F8` | `.init` |
| `0x800081C0–0x800DE000` | Motor `atn::` |
| `0x800DE000–0x805BFAC0` | Juego (`Event::`, `AI::`, `gmk::`, `chr::`, `MP::`…) |
| `0x805BFAC0–0x8067A034` | RVL SDK, NdevExi2A, MetroTRK |
| `0x8067AA78–0x80697D34` | MSL, Runtime |
| `0x80697BB8–0x80705300` | Red del SDK, DWC, GameSpy |
| `0x80703F30–0x807263DC` | NW4R |
