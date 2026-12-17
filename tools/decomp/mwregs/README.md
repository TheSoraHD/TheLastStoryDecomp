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
