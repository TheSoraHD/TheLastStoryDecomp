# mwregs: por que cada registro (MWCC Wii/1.3)

Ejecuta el compilador bajo gdb, sin modificarlo, vuelca el reparto de registros de una funcion y lo compara con el original.

    python3 tools/decomp/mwregs/mwregs.py <unidad> <simbolo>          # ~1 s (necesita el build hecho y gdb)
    python3 tools/decomp/clasdiff.py --json F.json                    # lista de funciones
    python3 tools/decomp/mwregs/batch.py 0 1 F.json                   # todas las de est 0 -> /tmp/mwb0.json

Salida por clase (GPR/FPR): `primeros` = variable, registro nuestro, registro del original, primera instruccion;
`resuelve` = `orden` (basta mover una variable en la prioridad), `interferencia` (basta que dos variables coincidan o no
en vida) o `no`; `mover` = un movimiento que reproduce el original; `todas` = interferencias sueltas que lo reproducen.
`simfail` tiene que ser 0: el simulador (`sim.py`) repite el reparto real.

Como reparte: se asigna de numero virtual mayor a menor; primero los registros volatiles libres (el mas bajo), luego los
salvados ya abiertos, luego uno nuevo desde r31/f31. Las variables con 29 vecinos o mas (GPR) van en otra vuelta, antes.
Numeros, de menor a mayor prioridad (visto en las funciones probadas): parametros; locales con nombre (el declarado
antes, mayor); temporales `@N` (bucles, globales releidos, locales de inlines; los creados antes, mayor); resto de temporales.

Limites: solo Wii/1.3 (direcciones fijas); fuente convertido a Shift-JIS sin sjiswrap (el .o sale identico).

`ORD=1 python3 tools/decomp/mwregs/mwregs.py <unidad> <simbolo>`: imprime el orden de prioridad completo de los registros salvados (nuestro/original, `*` = cruzado).
Simplificacion (repetida exacta en las funciones probadas): de numero menor a mayor se quitan las variables con menos de 29 vecinos vivos (contando registros fisicos); las que quedan van primero.

Dos clases de `@N`: los locales de inlines (numeros bajos, se reparten antes) y las subexpresiones comunes que saca el
optimizador (`@N` altos, en orden de sentencia, se reparten despues). Una carga hecha en un local de la inline exterior y
pasada como parametro es de la primera clase; la misma expresion repetida, de la segunda.

# planif.py y orden.cpp: el planificador de MWCC, en modelo (causas12)

`BR=0x5bc320,0x5bc418 python3 tools/decomp/mwregs/pases.py <unidad> <funcion corta> /tmp/pp [fuente]` da cuatro volcados: 000/001 entrada y
salida de la primera pasada (registros virtuales) y 002/003 de la segunda (fisicos). `python3 tools/decomp/mwregs/planif.py <entrada> <salida> [B28]`
compara el modelo con el volcado; con el bloque ensena cada eleccion (ciclo, sucesoras que libera, si ya no puede esperar, camino).
Desde Python: `planif.sched(lineas, mem, why, fis)`; `mem(a, b)` dice si dos accesos a memoria dependen (sin ella no hay dependencias de memoria).
- Primera prueba en una funcion atascada: pasar las instrucciones del ORIGINAL (un bloque) por la segunda pasada (`fis=True`). Si salen en el mismo orden no falta
  ninguna instruccion: lo que falla es el orden de las sentencias o el reparto. Si no salen, hay algo de mas o de menos (ejemplo: `orden_ejemplo.py`).
- SDK con Wii/1.0 o 1.1: `CC13=1` delante de `pases.py` y el `.c` como cuarto argumento (antes, comprobar que Wii/1.3 da el mismo `.o`).
- GC/3.0a5.2: mismo algoritmo, otras direcciones: lista 0x599740, entrada 0x5995c0, fin 0x599697, reparto 0x5970e0/0x596f27, `BLOCKS` 0x7108c8, `GFUNC` 0x7109b4,
  `OPINFO` 0x6b52ec, `CLASS` 0x726060.

`orden.cpp` (`g++ -O3 -o /tmp/orden tools/decomp/mwregs/orden.cpp`): las dos pasadas mas el reparto de FPR para UN bloque sin saltos, unas miles de formas por
segundo. Lee `$DIRG/spec.txt` (sentencias) y `$DIRG/tgt.txt` (orden y registros del original); `orden_ejemplo.py` escribe los dos para KPADMplsMath 0x8065AFB0.
`orden e` evalua un orden (`P="..."`), `orden f 1 20 8000` busca el orden de sentencias con los registros del original impuestos, `orden n 1 20 8000` busca que
valores llevan nombre (`N="..."`). Es solo para coma flotante; los enteros estan en `planif.py` pero no en `orden.cpp`.

# presupuesto.py: presupuesto de inlining exacto (causas12)

`python3 tools/decomp/mwregs/presupuesto.py game/MapTask fn_804A0F80 [fuente.cpp]` da `O S D`: con D = S - 4*O > 0 y S > 2000 la funcion no mete
en linea nada (regla en `docs/inlining.md`, R3). Con otro `.cpp` como tercer argumento mide un borrador sin tocar el arbol. Dos segundos por medida.
