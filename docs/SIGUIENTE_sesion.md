# Siguiente sesion

**Ultimo lote:** `bajas-20261202` (2026-12-02 05:09 - 12:05, cortado por el limite semanal de la API; cierre el 2026-12-03 02:09 - ~03:00), hasta 4 agentes, 21 colas, mergeado en la main de la decomp. Notas: `docs/bajas-20261202.md` (tabla de colas, mejoras parciales una por una, bajadas aceptadas, "Fuera y por que", decisiones pendientes) y `docs/bajas-20261202-q*.md` por cola (parches de forma en `docs/bajas-20261202-q*.patch`). Candidatas rehechas: `claude/bajas-candidatas-20261203.md` (proyecto). Para el port: `claude/port-bajas-20261203.md`; rama del port `sync-decomp14-20261203` (7ee229e5; build de 64 bits, ctest 16/16, 0 differ, views 0; sin probar en ejecucion; sin merge a la main del port): `claude/ports-sync14-notas.md`.

Cifras: **16511 / 18113** funciones (+41), codigo 67,85 %, datos 77,04 %, 758 unidades, lost 0; <90 % 243, <50 % 70 (99-100 501, 95-99 646, 90-95 212, 50-90 173); avisos 380, labelcheck 11, rep100 6.

## Decisiones pendientes para el usuario

1. Compilador por unidad: atn/SinusCurve entera al 100 % con MWCC Wii/1.5-1.7 (parche `docs/bajas-20261202-qA1-sinus.patch`, toca configure.py).
2. Regla 2: `center = lbl_807C7030;` en Em202ForestSpider fn_80278218 (+2 al 100 %, `docs/bajas-20261202-qK2.patch`).
3. Regla 2: cuatro `ColorToU8_unk` descartados en DropItem vf14 (84,6 -> 92,46, `docs/bajas-20261202-qK1.patch`).

## Que atacar

1. Colas no hechas: G4 (GameUI/GimmickManager), A4 (Rain/LayerOcclusionCPU/LayerShadow), E1 (Event/Path/DebugInfo/EventParser), M1 (D2AMpMenuMessageList), A9 (PacketPack/LH_Binary/Bezier), S1 (SDK: WUD, KPADMpls, dwc_lanmatch), y el resto de G8 (TeamAI fn_805AE454, SpecialEnemyBase fn_805A4A54, ShopIdentify `__insert_one_unk`). Scripts del lote: `tools/decomp/lote_*` y `docs/bajas-20261202-comun.md`.
2. `std/vector.h`: rama de crecimiento por memcpy para `std::string` (MotionCommand_unk y GameUI push_back, ~81 %) y un camino de crecimiento de `push_back<atn::Light>` mas barato para que ParseScene (34 %) y MapTask fn_804A0F80 entren en el presupuesto de inline.
3. El patron `v *= 1.0f / x` (local para la escala) en Em101LittleZesya, TeamAI_unk, EnemySeaLizerd, Em403WarLion, Em101ElderZesya; el `frsp` de una copia de una copia de Vector3 (ControlDropDown ctor, LandMine Start, MapPartsLocatorSet vf24).
4. Lo de antes: barrido combinado sobre el 99-100 %, mejoras parciales no subidas de cierres-20261201b, familias bloqueadas (ver `docs/cierres-20261201b.md`).

Al integrar agentes: si `symbols.txt` choca, `git merge-file --ours` por trozos (`tools/decomp/lote_merge.sh`) y pdbatch/relabel de las unidades en conflicto; nunca `git checkout --ours` del fichero entero.
