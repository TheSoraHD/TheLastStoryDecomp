# La version americana (`SLSEXJ`), con el mismo fuente

La decomp reconstruye los dos `main.dol` enteros desde el fuente: PAL (`d4275869483fbc681f2ce6eddfbd9742e40c6b64`) y USA (`ed4f97b86dcca0634e9b6ff33e8648f2a779f1c5`).

## Uso

```bash
# orig/SLSEXJ/sys/main.dol: el del disco americano (no se sube)
python3 configure.py -v SLSEXJ <flags de siempre>
ninja                     # build/SLSEXJ/main.dol: OK
python3 configure.py <flags de siempre>   # vuelve a la PAL (por defecto)
```

`build.ninja` y `objdiff.json` son de la ultima version configurada. Las herramientas de `tools/decomp/` (`enumcount.py`, `igual.py`...) son solo de la PAL: con la americana configurada, fallan. El CI comprueba solo la PAL: el contenedor no tiene el `main.dol` americano.

## Que cambia

Seis funciones, todas del online. Los valores estan en `include/game_version.h` (`#ifdef VERSION_SLSEXJ`; sin definir, los de la PAL):

| Valor | PAL | USA | Donde |
|---|---|---|---|
| `GAME_CODE_UNK` | `0x534C5350` | `0x534C5345` | `atn/NetManager` fn_80508D9C (`DWC_Init`) |
| `RANKING_REGION_UNK` | 4 | 2 | `atn/NetManager` fn_8050C2F4, fn_8050C898, fn_8050C9D4, fn_8050CB24 |
| `MATCH_GROUP_UNK` | 1 | 2 | `atn/PacketPack` `MP::Manager2::Manager2`: valor inicial de `m54C` y minimo de "MatchGroup" en el menu de depuracion |

El ultimo anade una instruccion (0x804D0328: 0x10D4 -> 0x10D8) y mueve 4 bytes el `.text` de 0x804D13FC a 0x805BFABC. Las demas secciones y el SDK estan en las mismas direcciones, y los datos son iguales salvo los punteros a ese codigo.

## Configuracion sin duplicar

`config/SLSEXJ` solo tiene `build.sha1`. `symbols.txt`, `splits.txt` y `config.yml` salen de los de `SLSP01` con `tools/version_config.py`, en `build/SLSEXJ/config`, al pasar `configure.py`; se rehacen solo si cambian los de la PAL. `game_units.json` y `libs_ref.json` son los mismos.

Los nombres automaticos (`fn_804D1410`) conservan la direccion PAL en la americana.

## Port

`game_version.h` da los valores PAL si no se define la version: sincronizarlo no cambia nada. Para elegir la region en ejecucion, las tres macros pasan a ser valores del port en `#if TARGET_PC`.
