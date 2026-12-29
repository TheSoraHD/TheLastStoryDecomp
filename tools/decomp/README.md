# tools/decomp

Herramientas de la decompilación. Se lanzan desde la raíz del repo, con el build hecho (`ninja`): leen `build/SLSP01/`. Solo la primera tabla hace falta para el trabajo de legibilidad; el build solo llama a `padsym.py`.

## Calidad del fuente

| Herramienta | Uso |
|---|---|
| `sobra.py [--kinds A,I,...] [--apply] <unidad...>` | Quita, una a una, las formas que no hacen falta para que salga el mismo objeto: asertos vacíos, `noinline`, especializaciones, ayudantes de un solo uso, locales que nadie lee, conversiones. Lo primero que se pasa a una unidad. |
| `raras.py [--lista] [--nivel N] [--md] [--marca] [ruta...]` | Cuenta y lista las formas `// codegen:` por escalón. `--md` escribe `docs/formas-aprobadas.md`; `--marca` pasa de `inferred` a `codegen` los comentarios que solo hablan del compilador. |
| `calidad.py [--tipos] [--firmas] [--largas] [--log F]` | Medidas de legibilidad: tipos repetidos, símbolos con varias firmas, líneas largas, avisos. |
| `igual.py <unidad...>`, `TODO=1 igual.py` | Compila y compara los objetos con los de una copia de referencia ya compilada (`$MAINREF`), sin mirar el número de las etiquetas. |
| `enumcount.py [--ajusta]` | Número del enum anónimo de `chr/control_appear` (24281 en el original). Lo mueve cualquier `inline` o nombre de parámetro nuevo en una cabecera. |
| `etiquetas.py [--dry]` | Pone en `symbols.txt` el número que las etiquetas `@N` tienen en el build actual, leído de `main.elf`. Tras un build con `main.dol: OK`; después, otro build. |

## Antes de un commit

| Herramienta | Uso |
|---|---|
| `mkref.sh` | Guarda en `$REF` el informe del build de partida. |
| `precommit.sh <unidades...>` | Todas las comprobaciones contra esa referencia; acaba en `PRECOMMIT OK` o `FAIL`. Usa las de abajo. |
| `regress.py`, `fuzzdrop.py <report> <referencia>` | Funciones perdidas y bajadas entre dos informes. |
| `ordercheck.py <unidad>`, `reorder.py <unidad>` | Orden de las funciones del fuente frente al `.dol`, y arreglarlo. |
| `mnemcheck.py`, `poolcheck.py`, `labelcheck.py`, `rep100.py` | Lo que `report.json` no ve: mnemónicos, constantes y cadenas, etiquetas, funciones que objdiff no da al 100 %. |

## Comparar y leer el original

| Herramienta | Uso |
|---|---|
| `fasm.py <unidad> <dirección o nombre>` | Asm del original, compacto. |
| `cmp.py <unidad> [filtro]` | OK/DIFF por función. |
| `odiff2.py`, `estdiff.py`, `side.py`, `slots.py <unidad> <símbolo>` | Instrucciones distintas, diferencias de estructura, las dos columnas, huecos de pila. |
| `fnstat.py`, `pct.sh`, `unitcmp.py`, `valscore.py` | Estado por función: porcentaje, frente a la referencia, por contenido. |
| `xref.py <nombre>`, `callers.py`, `datarefs.py`, `symidx.py` | Quién usa un símbolo y qué unidades lo definen. |
| `sigcheck.py [--func F]` | `extern "C"` con distinta firma entre ficheros. |
| `try.sh <fichero.cpp>`, `var.py <unidad> <símbolo> <variantes>` | Compilar un fichero suelto con los flags del juego; probar variantes de una función. |
| `regperm.py` (con `mutsweep.py` y `rpmin.py`) | Permutador para funciones que solo fallan en registros. |

## Enlace

`linktest.py <unidad>` enlaza la unidad y cuenta los bytes distintos; `linkwhy.py`, el primer símbolo fuera de sitio. Por secciones: `poolorder.py` (cadenas), `sdata2cmp.py`, `rttiorder.py` (vtables), `weakorder.py` (copias débiles). `staticlocal.py` prueba un global como `static` de una función. `pairnames.py`, `pairdata.py`, `pd.sh` y `pdbatch.sh` emparejan nombres de `symbols.txt` con los de nuestros objetos.

## Modelo del compilador y ejecución

- `mwregs/` ([README](mwregs/README.md)): reparto de registros (`mwx.py`, `mwregs.py`), planificador (`planif.py`), presupuesto de inlining (`presupuesto.py`) y volcados de cada pase (`pases.py`). `pragscan.py` dice qué pase se comporta distinto en una función.
- `audit/emu.py` y `audit/emupath.py`: ejecutan la función original y la nuestra y comparan. `audit/rd.py`: las dos al lado. `emunames.sh`: lo mismo con los nombres locales igualados.
- `audit/ast/run.sh`: tipos y expresiones del fuente con clang. **Lo usa el port de PC.**

## Otras

- `rso/`: nombres reales del `LastWorld_tools.rso` americano (`docs/classes.md`).
- `maps/`: nombres para `cmp.py`.
- `lote_mkcopy.sh`, `ninja_deps_mv.py`, `lote_nostr.py`, `conf_cloud.sh`: copias para trabajar en paralelo (`docs/entorno-nube.md`).

Los barridos, repartos de colas y ayudas de los lotes que cerraron funciones ya no hacen falta. Los que no estén en la carpeta se leen en el commit `1712148e` (`git show 1712148e:tools/decomp/README.md`).
