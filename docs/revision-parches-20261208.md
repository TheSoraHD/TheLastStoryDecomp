# revision-parches-20261208

Rama desde `permuta-20261207b` (861dfbc). Secuencial, sin agentes. Objetivo: revisar la medida de regperm y buscar formas naturales para los parches de la regla 2 aprobados.

## La medida

- objdiff marca como distinta una carga de `@N` cuando la etiqueta solo esta renumerada (el valor es el mismo), y eso baja el fuzzy de variantes que tras `pd.sh` dan 100 %.
- La normalizacion de mutsweep `--norm` y de regperm (`@N` -> `@N`, destinos de salto -> `X`) iba al reves: daba 0 a una variante que carga **otra constante**. Prueba en Em206EggMonster fn_802C1FEC: 0,2f -> 0,25f da normalizacion 0, objdiff 99,72 y valscore 1. Renumerar el pool sin cambiar datos (una declaracion con parametro con nombre) da objdiff 99,87, normalizacion 0 y valscore 0.
- `tools/decomp/valscore.py`: parte de las filas de objdiff y solo da por iguales las que difieren **unicamente** en una relocalizacion cuyo contenido coincide (bytes de la constante, texto de la cadena, destinos de una tabla de saltos; un objeto que no define la etiqueta la busca en el otro). Asi hereda el emparejamiento de simbolos de objdiff (estaticos `x$N`, `__vt__` frente a `lbl_`, simbolos de seccion) y corrige solo la renumeracion del pool. Hay una version solo con objdump (`--objdump`, mas rapida) que daba ~4 % de falsos "distintos" en librerias; ningun falso 0.
- Validacion: 679 funciones de 60 unidades al azar: 674 coinciden con report.json; las 5 restantes son funciones que report.json da al 100 % y `objdiff-cli diff` no (regla 1), donde valscore coincide con objdiff. Ningun 0 en una funcion por debajo del 100 %. Errores encontrados por el camino en la propia herramienta: tablas de salto (`jumptable_X` frente a `@N`), destinos de salto con plantillas en el nombre, cadenas dentro de bloques de datos, etiquetas definidas en un objeto y externas en el otro. Comprobado: 0 en los cuatro cierres de permuta y en MapPartsArea vf14; 2 y 8 en Em204Mulue fn_802A8BBC y ControlHighJumpAttack vf0C (iguales que antes).
- Los cuatro cierres de permuta-20261207 y el de MapPartsArea no cambian: se confirmaron con `pd.sh` + objdiff 100 % + mnemcheck. Los CLOSED de regperm de antes de este cambio podian ser falsos (ninguno lo era).
- `regperm.py` y `rpmin.py` puntuan con valscore; `rpmin.py` reduce linea a linea y prueba parejas: con el parche viejo de MapPartsArea quita solo la sonda `Val_unk` y el local muerto.
- Siempre, para dar una funcion por cerrada: aplicar el cambio, `pd.sh` (o `pdbatch.sh` y revisar `@N` con `labelcheck.py`), objdiff 100 %, mnemcheck, poolcheck.
