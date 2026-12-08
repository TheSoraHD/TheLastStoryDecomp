# Siguiente sesion

**Ultimo lote: `permuta-20261207`** (decomp; 2026-12-07 17:32 - 2026-12-08 ~05:30, secuencial sin agentes, regperm de fondo). Mergeado en main si el merge final salio limpio (ver `claude/permuta-resultado-20261208.md`).

- **Decomp:** funciones 16585 -> **16588** / 18114, codigo 68,77 %, datos 77,19 %, unidades 770, lost 0, avisos 367, labelcheck/rep100 iguales.
- **Resultado:** `claude/permuta-resultado-20261208.md`. **Port:** `claude/port-permuta-20261207.md` (miembros de SoundRef/MindowsFolder, menus tipados, `SetMode_unk`, `TransMtx_unk.h`, firma de fn_80050900). Sin errores de logica nuevos.
- `DECOMP_BASE` para la proxima sincronizacion del port: 5485b4d -> main actual (siguen pendientes familias3/decisiones/estructura y esta).

## Decisiones pendientes

- **MapPartsArea vf14** (95,65 -> 100 % tras `pd.sh`): el parche de regperm (`docs/permuta-20261207-MapPartsArea-vf14.patch`) usa la sonda `Val_unk` y un local que no se lee (regla 2). A) aplicarlo como excepcion; B) dejarlo y buscar la forma natural.

## Pendiente de probar en el PC

- `claude/prompt-8h-combate.md` (danos enormes al bloquear).
- Pruebas de sync20 y las nuevas de estructura (numeros de dano de los estados 9/10, grupos de esferas).

## Que atacar despues

- **regperm** (`tools/decomp/regperm.py`, README): de los 358 objetivos quedan ~160 sin barrer (lista en `docs/permuta-20261207.md`: se generan con el mismo criterio desde report.json), y la cola 95-99,5 % con todas las sueltas solo hizo 35 de ~700. Lo que cerro fueron **mutaciones sueltas con puntuacion normalizada**, no las combinaciones: merece una pasada de solo sueltas (`--singles 300 --maxcomp 300`) sobre todo lo que esta por encima del 95 %, empezando por las unidades a una funcion de enlazar (`docs/familias3-20261206-enlace.md`). Cada cierre se reduce con `rpmin.py` y se reescribe a mano en forma natural.
- Familias sin palanca (no repetir sin idea nueva): `docs/mwcc-blockers.md` (anadidas: vf24 de los cuadrupedos, Em204Mulue fn_802A8BBC, ControlCliffhang vf0C, LensFlare vf10, LayerOcclusionCPU).
- Regla 10: lo que queda de selfcount (148 no inline) son funciones libres de otras unidades salvo 6 que dependen de vistas (`CrabSkill_unk`, `SaveWork_unk`/`SaveSlot_unk`) o del orden de evaluacion (Font_unk); viewscan 56 casi todo datos con campos desconocidos.
