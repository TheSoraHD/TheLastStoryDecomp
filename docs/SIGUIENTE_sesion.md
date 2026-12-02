# Siguiente sesion

**Preparada:** `claude/prompt-12h-bajas.md` (decisiones del usuario del 2026-12-02: funciones por debajo del 90 %, 12 h con hasta 4 agentes; cuenta el 100 % o la logica corregida con +5 puntos; todo menos MSL iostream, auto_03 y NETAES; sync14 del port sin merge). Candidatas y colas: `claude/bajas-candidatas-20261202.md` (264 funciones, 354 KB, 27 colas E1-E2, G1-G8, A1-A9, K1-K2, S1, N1-N4, M1). Lanzar con: "Lee y ejecuta prompt-12h-bajas.md".

**Ultimo lote:** `cierres-20261201b` (2026-12-01 17:16 - 2026-12-02 ~05:15, secuencial sin agentes; segunda sesion de cierres), mergeado en la main de la decomp. Notas: `docs/cierres-20261201b.md` (commits, cifras, "Fuera y por que", hallazgos); candidatas: `claude/cierres-candidatas-20261202.md` (99-100 %) y `claude/cierres2-candidatas-20261202.md` (90-99 %); cambios para el port: `claude/port-cierres-20261202.md`. Port: rama `sync-decomp13-20261202` (sin merge a la main del port, sin probar en ejecucion): `claude/ports-sync13-notas.md`. sync9-sync12 tampoco se han probado en el PC: sync13 las incluye.

Cifras: **16470 / 18113** funciones (+16), codigo 67,39 %, datos 77,04 %, 758 unidades, lost 0, sin bajadas; rep100/labelcheck/poolcheck iguales; avisos 380. Por debajo del 100 %: 1643 (99-100 % 492, 95-99 % 640, 90-95 % 210, 50-90 % 226, <50 % 75).

## Que atacar

1. **Port en el PC (sync13)**: todo lo de sync11/sync12 mas lo de esta sesion (solo cambios de cuerpo: inlines estaticas nuevas en los `.cpp`, ninguna firma ni layout cambiado). En Windows, enlazar y regenerar `gen_stubs.py` si sale algun simbolo nuevo.
2. **Palancas nuevas que aun no se han pasado por todo**: el barrido combinado (`callrev,callrev2,preuse,lreuse,ltype,swap,dperm,hoist,callref,wrapc,val,decl,inl`, 5 rondas con meseta) solo llego a ~165 de las 435 del 99-100 % (lista `lcomb` regenerable con `mklist`); `ltype` solo sobre 95-100 %; `lreuse` solo sobre 95-100 %. Los aciertos de `wrapc` de varias plantillas (DamageCalc) se reescriben como dos niveles de inline concretos.
3. **Mejoras parciales no subidas** (detalle en "Fuera y por que"): GameUI ctor 99,99 (orden de dos stw tras `m30C.clear()`), ShopIdentify fn_80589DE0 99,95, ShopUpGrade fn_805969D4 99,91 / fn_8058D994 99,79, NewTitleTask fn_80536CA8 99,92, ControlThrustForGhoul vf0C 99,91, MP/D2AMpMenuLobby fn_804C0A40 99,84, MapPartsBase fn_80494354 98,92 (depende de ParseScene, 34 %).
4. **Familias bloqueadas**: `Loader::Get_unk<T>` (12 copias), Event Cut/Channel/Section push_back (99,99), cuaterniones Em401/Em403/Quadruped fn_80321724, Em403 fn_8032A3D4 / LastCocoonQuadruped fn_80468534 (la forma de DamageCalc no sirve ahi), BulletParam_unk fn_8021A7A0... y DrawHelper fn_800602E8 (copia del 0 entre resultados de inlines).
5. Restos de la fase 6 y de sigcheck/viewscan: ver "Que atacar" de miembros-20261130.

Herramientas de la sesion: `tools/decomp/mutsweep.py` (tipos nuevos; `CALLREV_METHODS=push_back,...` limita `callrev`). Los scripts de barrido de esta sesion (`laysweep.py`, `gensweep.py`, `sigsweep.py`, `batchsweep.sh`, `comb.sh`) estaban en scratch y no se conservan; su idea esta en las notas.
