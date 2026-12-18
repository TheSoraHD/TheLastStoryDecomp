# decisiones-20261218

D1 de causas3 (`docs/causas3-20261218.md`, "Decisiones pendientes"), aprobada por el usuario el 2026-12-18. Base: main a86662d.

## EffectManager fn_8023A680 (564 B)
Funcion inventada sin llamadas `fn_EfpInfoList_unk` (devuelve "EfpInfoList") justo antes de fn_8023A680: en el original es un volcado CSV de depuracion de los `.efp` cargados que el enlazador quito y del que solo quedan sus cadenas al principio del pool. Mismo caso que `LightBackDir_unk` (decisiones-20261210). Re-emparejado con `pd.sh`.

## dwc_transport DWCi_TransportProcess (1040 B)
`u32* pTimeout = &timeout; *pTimeout = DWCi_GetConnectionTimeout();`. Antes de aplicarla, a peticion del usuario:
- **Otras decomps:** la unica con esta funcion es la de Pokemon Negro 2 / Blanco 2 (fuddlesworth/pokebw2, GPL-3: solo leida, no copiada), NitroDWC de DS: `timeout = DWC_GetConnectionKeepAliveTime();` con el getter como funcion publica, `u32 timeout` declarado antes que `u64 now`, y `aid`/`connection` a nivel de funcion. Es la misma forma que teniamos. El setter de la Wii (fn_806CE060) es `DWC_SetConnectionKeepAliveTime`; el getter no esta en el `.dol` (inlineado y quitado por el enlazador).
- **Formas probadas (99,81 % todas salvo donde se indica):** `timeout` antes que `now`; `u64 now` (99,77); `timeout` el primero; getter no `static`; getter definido despues de la funcion (inline o no) y al final del fichero; `aid` a nivel de funcion como en NitroDWC (99,58); cuerpo del getter con local inicializado (98,65), ternario (99,62), salida temprana (98,25), `if/else` con local. Las de causas3 (qAT): inline de `OSGetTime()`, `if/else` y ternario directos, inline con punteros de salida, `timeout[1]`, dos niveles.
- **Causa** (`mwregs`): el temporal de la inline (@1070) tiene que ir por detras de `now` en la prioridad; solo la direccion tomada lo consigue.

## Resultado
Funciones 17246 -> **17248 / 18114**, codigo 80,41 -> **80,43 %**, datos 79,62 -> **79,71 %**, unidades 823 -> **824** (`dwc/src/base/dwc_transport.c` con `matching: true` en `libs_ref.json`), build limpio `main.dol: OK`, lost 0, sin bajadas, labelcheck 11, rep100 4, avisos 411. dwc_transport re-emparejada con `refmap2.py`.
