# Funciones de juguete con gramatica aleatoria (causas8 qGU)
El trozo que no casa se copia a una funcion pequena con structs falsos (mismos desplazamientos), se comprueba que da el mismo
cruce que la unidad de verdad y se prueban al azar cientos de combinaciones de formas (~0,03-0,1 s cada una, `try.sh`).
Copiar la carpeta a /tmp/juguete y ejecutar desde la raiz: `python3 /tmp/juguete/c3.py <semilla> <cuantas>`.
- `c1.py`/`c3.py`: GameTask fn_8036CA60 (cerro). `s1.py`/`s5.py`: GameSoundControl fn_803CDF84 (distancia 3).
- `d.py <fichero con VS>`: direccion del `delete` de GameSaveData_unk (-20444 / +0x11C4). `rs.py`, `v1u.py`, `u6.py`, `g3u.py`: erase(unique) de vf10.
- (GU2) `ge.py`: busqueda por mutacion sobre la funcion de VERDAD (`harfn.py`): cada eleccion con su clave, se mutan las 14 mejores. GameCamera 0x8038E9B0, 13/33 -> 0 en 10 min. `ta.py`/`ta2.py`: lo mismo para una plantilla y sus structs, cada variante en su `namespace` (TeamAI). `k1.py`: GameSaveData 0x803BC2D4. `m1.py`: compilar y comparar juguetes con el .o original.
