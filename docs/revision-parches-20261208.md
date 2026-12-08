# revision-parches-20261208

Rama desde `permuta-20261207b` (861dfbc). Secuencial, sin agentes. Objetivo: revisar la medida de regperm y buscar formas naturales para los parches de la regla 2 aprobados.

## La medida

- objdiff marca como distinta una carga de `@N` cuando la etiqueta solo esta renumerada (el valor es el mismo), y eso baja el fuzzy de variantes que tras `pd.sh` dan 100 %.
- La normalizacion de mutsweep `--norm` y de regperm (`@N` -> `@N`, destinos de salto -> `X`) iba al reves: daba 0 a una variante que carga **otra constante**. Prueba en Em206EggMonster fn_802C1FEC: 0,2f -> 0,25f da normalizacion 0, objdiff 99,72 y valscore 1. Renumerar el pool sin cambiar datos (una declaracion con parametro con nombre) da objdiff 99,87, normalizacion 0 y valscore 0.
- `tools/decomp/valscore.py` compara cada relocalizacion por su contenido (pyelftools sobre los dos .o) y los saltos por su desplazamiento. Comprobado: 0 en los cuatro cierres de permuta y en MapPartsArea vf14; 2 y 8 en Em204Mulue fn_802A8BBC y ControlHighJumpAttack vf0C (iguales que antes).
- Los cuatro cierres de permuta-20261207 y el de MapPartsArea no cambian: se confirmaron con `pd.sh` + objdiff 100 % + mnemcheck. Los CLOSED de regperm de antes de este cambio podian ser falsos (ninguno lo era).
- `regperm.py` y `rpmin.py` puntuan con valscore; `rpmin.py` reduce linea a linea y prueba parejas: con el parche viejo de MapPartsArea quita solo la sonda `Val_unk` y el local muerto.
- Siempre, para dar una funcion por cerrada: aplicar el cambio, `pd.sh` (o `pdbatch.sh` y revisar `@N` con `labelcheck.py`), objdiff 100 %, mnemcheck, poolcheck.
