# Formas por sintoma (causas-20261216/17). Detalle: `grep -n <palabra> docs/trucos-mwcc.md`

Lee el sintoma en `estdiff.py`/`odiff2.py` y prueba la forma. Cada linea: sintoma -> forma (donde cerro).

## Registros cruzados (est 0)
- Global de gestor en r3/r4 cruzado con constantes, cargado antes/despues que en el original, o `v = global` con registro mas bajo -> leerlo por un accesor de una linea (`Menu_unk()`, `Scene_unk()`, `Pad_unk()`) en TODAS las llamadas del bloque. Primera prueba barata.
- Miembro elegido (`fn()->mFace`, `chara->mPos`, `m->campo`) que debe ganar a los locales -> accesor `const T& XOf_unk(const C*)`.
- Subir prioridad de un valor -> que salga de una inline (temporal `@N`). Bajarla -> local con nombre, declarado despues; o guardarlo en un objeto pequeno (miembro de una clase), que va detras de todo.
- Local reasignado varias veces -> un local por uso. Parametro que debe ir detras de `this` -> `const int& key = id;`.
- Variable de MENOR prioridad, o pareja leida una vez y usada despues -> asignarla dentro de la condicion: `if ((x = expr) > 0 && ...)`.
- Contador de bucle que pierde frente a temporales de inlines llamadas dentro -> el BUCLE entero en una inline. Contador que debe ir DETRAS -> bucle escrito en la funcion, con tamano y elemento por inlines con el vector por `const&`.
- Bloque entero con registros o pila al reves -> meter el bloque en una inline; si se invierte en el otro sentido, en DOS niveles. La paridad decide: barrer 0/1/2 niveles en cada ayudante por separado mirando solo `raw`.
- Variables de una inline: la declarada DESPUES tiene mas prioridad (al reves que los locales de la funcion). `ORD=1`/`ORD=2 mwregs.py` da el orden pedido.
- 29 vecinos (GPR) / 48 (FPR) = salta al primer registro: quitar o anadir un vecino (objeto en vez de temporal, puntero sin valor declarado antes, `adj.py`).
- Bandera `int f = 0; if (..) f = 1;` con registro cruzado -> `f++`, o `int f = a && b;`, o inline que devuelve bool.
- `layout` y `text`/valor cruzados en paneles -> layout por accesor de DOS niveles (`LayoutOf_unk(task)` -> `LayoutOf1_unk(&task->mData)`) o `D2A_Layout_unk* const& layout`. Primera prueba en cualquier menu.
- Busqueda inline con id/tabla/puntero cruzados -> probar `a[i]`, `a.mData[i]` y accesor `&a.mData[i]`, en la prueba y en el `return`.
- Dos `IsState_unk(A) || IsState_unk(B)` cruzados -> una inline con las dos mascaras directas.
- FPR cruzados: `const float` en un local declarado antes/despues; valores posteriores cada uno en su local y recortados en dos pasos; `(int)x` declarado ANTES del cociente de la misma x; `Abs` con parametro reutilizado: `inline float FAbs(float x) { x = (float)__fabs(x); return x; }`; `atn::Abs_unk` en vez de `(float)__fabs`.
- `x * (1.0f / t)` cruzado -> inline con `float inv = 1.0f / t;` local y los tres productos.
- Argumento float o entero reutilizado: `angle = DegToRad_unk(angle)` en vez de local nuevo.
- `VecCopy` cruzado -> `atn::VecAssign_unk(dst, src)`, o destino en `Vector3& at = ...; at = x;`.
- Tres asignaciones `*= r` mezclando int y float -> la del `int` primero en el fuente.
- `p = 0` muerto tras `if (p == 0)` -> es una inline que devuelve 0 pronto.
- `return c ? a : b` frente a `if (c) return a; return b;` en el accesor.
- Inicializacion multiple en el `for (p = a, n = 0, i = 1; ...)` separa orden de cargas y prioridad.

## Orden de instrucciones
- `lfs` de un argumento float entre cargas de enteros, o `li`/`lwz` de entero antes/despues de un `lfs` -> la firma real tiene el float en otra posicion (`sigperm.py`; luego cambiar TODAS las llamadas).
- Objeto/miembro/global cargado antes que los demas argumentos -> la llamada en una inline con esos valores de parametros (gestor el primero). Cargado despues -> accesor en la propia llamada.
- El original relee un global antes de evaluar un argumento -> `Menu_unk()->f(g())`.
- Argumentos evaluados de derecha a izquierda -> inline con el objeto o el vector al final (callrev).
- Campos escritos con productos en orden inverso -> inline con los productos como argumentos.
- Incrementos del bucle (contador/desplazamiento) en otro orden, o `base + desp` recalculado cada vuelta -> `a[(unsigned int)i]` (o `(int)i` con contador sin signo), `a[i]` frente a `a.mData[i]`.
- Bucle hacia atras -> `T& e = a[(unsigned int)i];`. `i * sizeof` recalculado -> `a[i++].m = f();` frente a `a[i].m = f(); i++;`.
- `mr rX, rI` donde damos `li rX, 0` -> indice con el cast contrario al tipo del contador.
- Desplazamiento puesto a cero junto a `n = 0` -> `a[n++] = x; if (n >= N)`; en la entrada del bucle -> `if (++n >= N)`.
- `a[i++] = x` con size(): `index = v.size()` frente a `v.mSize` decide que carga se relee.
- `v.size()` en TODOS los usos frente a `v.mSize` arregla bucles sobre `std::vector`.
- Asignacion de un campo de bits: moverla entera detras/delante del grupo.
- Constantes float izadas de un bucle en otro orden -> `atn::Abs_unk(x) < eps`; `fmuls x, v, k` con la constante segunda -> `/ 2.0f`.
- Constante comparada cargada antes que el campo -> parametro `const float&`. `fcmpu` al reves -> campo por accesor float.

## Cargas de mas o de menos
- `addi rX, rObj, off` guardado que nosotros plegamos -> `T* const& p = &obj->miembro;` y `p->`; si es de un parametro embebido, DOS referencias encadenadas (`A& a = p->mA; B& b = a.mB;`) arriba.
- Cuenta + array vecinos como miembros sueltos, o `(T*)&miembro` -> `FixedArray_unk` / `SimpleVector` real; referencia al array.
- Relectura de un miembro tras compararlo -> la comparacion en una inline `bool`, o una lectura por accesor y otra directa, o alias `const T&` al contenedor, o inline con `const int&`.
- Dos busquedas seguidas que releen la cuenta -> cada una por un metodo distinto.
- Cargas juntas en el original (no repite) -> `Vector3(a.x + b.x, ...)` en vez de `operator+`.
- `frsp` de mas -> copiar a un local y el miembro desde el local.
- `lbz; extsb` directo -> campo `signed char`. `cmpwi A; blt; cmpwi B; ble` donde damos `subi; cmplwi` -> `A <= x && x <= B`, o `(int)(unsigned int)m`.
- Constante cero materializada dos veces -> `clear()` con bucle muerto en medio. Cero antes que los vecinos -> `bool`/`unsigned char` local.
- `srawi; andc` -> `x < 0 ? 0 : x`. `neg; andc; srawi; and` -> `x > 0 ? x : 0`. `neg; or; srwi` -> `x != 0`; dos `li` con saltos -> `x == 0 ? 0 : 1`.
- `rlwinm; xori 1` -> `(flags & M) == 0` o `((flags >> n) & 1) ^ 1`. `subfic/subi/or/srwi.` -> `!((x & 1) == 1)` en inline bool.
- `cmpwi r3, 0` sin salto -> `if (f()) n++;` con n muerto (REGLA 2: solo parche).
- `beq` muerto seguido -> `m == 0 || (m != 0 && c)`. `bne X; b fin` -> una guarda con `||`.
- `cond ? f(x) : 0` que escribe directo en el registro del argumento -> `f` dentro de otra inline.
- `fmr f2, f12` antes de `atan2` -> `ToRotationZ_unk`.

## Pila
- Vectores con nombre, arriba; temporales, debajo en orden de aparicion. Dibuja el mapa de huecos del original (`slotmap.py`) y quita el nombre a lo que caiga en orden de aparicion.
- Objetos > 0xC van por encima de los pequenos: pareja `from`/`to` arriba = struct o array de 0x18. 8 bytes de mas en medio = struct local con un campo que el original no tiene.
- Dos temporales cruzados -> uno en inline (o DOS niveles). Vector por debajo de los locales -> `(a - b).Length_unk()`, `PSVECSquareMag(&(a - b))`, `Turned_unk(mtx, v)`.
- Vector con nombre por encima de otro calculado antes -> declararlo vacio y `Set_unk(x, y, z)`.
- `dir`/`back` cruzados -> calculo entero en una inline que devuelve el segundo.
- Matrices temporales en otro orden -> rotar/escalar cada una en su inline (`RotateAxes_unk` si son tres seguidas); traslacion `m = Translated_unk(m, ..)` por valor. `addi r3, r1, X` repetido -> la matriz devuelta esta en un local con nombre. Matrices de dos `case` mezcladas -> declararlas fuera del `switch`.
- Dos `case` iguales con uno al reves -> ese con un nivel de inline mas.
- Rayos: extremos como temporales de la inline (`IsHit_unk(a + up, b + up, mask)`).
- Argumento por valor y resultado cruzados -> argumento local con nombre y parametro `const T&`.
- Interpolacion `(b - a) * t + a` -> siempre por inline que la devuelve; dos niveles la manda al fondo.

## Copias y contenedores
- POD con ctor por defecto escrito: `lwz;stw;lwz;stw`; sin el, por pares. Por pares dentro de una copia campo a campo = struct anidado. Miembros sueltos = declarar el struct entero.
- push_back con ctor/dtor -> `include/std/vector_object_unk.h`, `vector_string_push_unk.h`, `vector_wstring_push_unk.h`. POD: no insistir.
- Destructor de vector local que prueba `this` tres veces -> clase derivada vacia de `std::vector`.
- Sort de MSL: `(int)comp(a, b) == 0` en el `while`; seleccion en inline aparte Y minimo que avanza su parametro.
- `std::map` siguiente: `void Next(Node*& n)`, no `return`.
- Constructor que guarda 4 floats calculados -> `Set_unk(a, b, c, d)` por valor.
- `d = a - b; d.y = 0.0f;`, no el ctor con 0.0f en medio.

## Pool y etiquetas
- Solo cambian constantes `@N` -> `@N` repetido en `symbols.txt` en el tramo de la unidad. `estdiff.py --raw` lo ensena.
- `lblseq.py`/difflib por valores arregla `.sdata2` tras `pd.sh`; GameEventScript, CharaTask, GameUI, Event/Manager, EnemyQuarkStand: `MAINREF=/home/claude/mainref python3 tools/decomp/refmap2.py <unidad>` en vez de `pd.sh`.
- Literal en otro sitio del pool -> ayudante normal (ni `static` ni `inline`) definido donde toca.

## Metodo
- `.cpp` enorme: para iterar quita cuerpos de funciones que no son objetivo; verifica con el fichero entero.
- Parametro con nombre nuevo en una cabecera muy incluida renumera los `@N` de todas: ayudante `static` en el `.cpp`, o parametros sin nombre.

## Nuevas de causas2 (B, P, L1, O)
- Local que debe ganar a la bandera de una inline llamada justo despues -> `T* const& p = &obj->m;` (con un GLOBAL no vale). Parametro que va delante de `this` en un push_back -> `T* const& item = param;`.
- Puntero con 29 vecinos justos que no entra en la primera vuelta -> quitar los locales declarados DESPUES (a expresion o accesor).
- Valor o pareja (ancho/alto) que debe ganar a `this`, o iterador `T**` que gana a desplazamientos -> objeto/clase de uno o dos miembros (`struct XRef { X* p; XRef(..) }`, iterador como clase).
- Llamada de un ternario (`s ? strlen(s) : 0`) en registro alto -> la llamada por una inline de una linea. Candidata: MaterialParser fn_80080B34.
- `lfs` de dos factores cruzados -> los dos por accesores, el global primero. Constante float reutilizada -> `float k = cte;` antes. FPR cruzados con `sprintf` -> las llamadas como argumentos, sin locales.
- `addi rOrigen/rDestino` de copia de vector cruzados -> origen por inline que lo devuelve por VALOR. Copia de matriz igual -> `MulBy(m, b)` con local y asignacion, desde otra inline.
- Global en registro bajo: para un solo store -> local con nombre; leido antes de un bucle -> `SimpleArray<T>& list = g->mList;`; releido tras una prueba en r0 -> la prueba con accesor `T* const& Sm_unk()`.
- `mChara->m638` -> `mChara->fn_80339F6C()`; `&mChara->mMotion` en un ctor expandido -> `mChara->GetModel_unk()`.
- `lwz rB, base; lwzx rX, rB, rOff` (nosotros `lwzx rX, rOff, rB`) -> `const T& t = v[i];`, o inline `T& At(T** a, unsigned int i)` con `v.mData`. Desplazamiento de bucle -> `array[i].mName` con el `operator[]` real.
- `cmplw` al reves con un elemento de tabla -> `const T& e = tabla[i];`. Clave que va detras del puntero de busqueda -> la inline recibe el dueno y lee la clave en un local suyo.
- Bandera y cuenta r0/r3 en `i >= 0 && i < n` -> inline con `const A&` y `(int)list.size()`. Tope -> inline que reutiliza su parametro (`if (n > 1) n = 1; return n;`).
- Producto invariante de un bucle con FPR cruzado -> sin local. `lwz` de dos miembros antes de convertir -> `int` los dos y luego los `float`.
- Puntero leido de un array en un bucle -> declarado al principio del bloque. Interpolaciones seguidas e independientes -> permutar las sentencias.
- `addi rX, rObj, off` con el PRIMER acceso plegado -> `const V* const&` en la inline de dentro.
- Segundo `beq` tras `delete` que salta justo antes de `bl __dl__FPv` -> `p->~T(); ::operator delete(p);`.
- Struct temporal rellenado antes que las direcciones de otros -> constructor con los valores, no de copia. Texto que ocupa el primer registro salvado -> `const char* const& name = "";`.
- Constante float al principio de la funcion antes de los argumentos -> argumento por defecto. Par s/n de `std::string(const char*)` cruzado -> la ruta por inline con el objeto.
- Hueco de 4 bytes sobre dos Vector3 -> `Vector3 p[2] = {a, b};`. Marco de pila mayor -> tamano de un struct mal. `stw` a un temporal adelantada en una rama -> el metodo copia tambien ese campo (muerto).
- Parametros nuevos en plantilla de cabecera sin renumerar -> cuerpos en el `.cpp` y parametros sin nombre.

## Nuevas de causas2 (L2, K1, N, G)
- Local que guarda `a->b` para leer varios campos, cruzado -> referencia al miembro: `T& k = a->b->m;`. Local que sale de un miembro y va DETRAS de casi todo -> accesor (`DataOf_unk(this)`).
- Local que debe ir detras de los `@N` -> struct de un campo SIN constructor, asignado despues (con constructor va delante).
- Puntero releido en cada vuelta que gana a todo -> `T* x; T*& e = x;` FUERA del bucle y `e = ...` dentro.
- Variable en la vuelta equivocada del reparto -> `tools/decomp/mwregs/simp.py` (vecinos vivos); anadir un vecino (`int n = size()` en local) o quitarlo (partir en sentencias sobre el mismo local, `float x = v.x;` para una componente). Umbral FPR visto: 26.
- Argumentos en orden `r4, r5, r3` -> la llamada por una inline con los mismos parametros.
- `lhz`/`lwz` del parametro antes de los `stw` del prologo -> `const T&`/`const T*`. Firma comprobable en las cadenas RTTI de boost (`strings main.dol | grep mfi`).
- Valor de un miembro de un objeto local que sobrevive a una llamada -> objeto local `const`. `x * 2` no compartido -> `(unsigned short)x * 2` en el segundo.
- Entero cargado tras los floats -> va el ultimo en la firma; `li` que sobra -> la funcion no lo recibe.
- `li 0` repetido en lecturas seguidas y un array de una entrada -> bucle de N vueltas tambien con N = 1.
- `int b = x == y;` en registro alto -> `bool b`. `mfcr r0; extrwi` -> `flag &= (a > b)`.
- Seno/coseno en el primer FPR -> `(float)cos(x)` dentro de una inline `float`.
- `addi rX, r1, off` guardado de un struct local -> alias `const T& s = local;`; de una matriz local -> puntero declarado junto a ella, o la rotacion la devuelve por referencia.
- `SimpleVector` asignado con origen/destino cruzados -> su `operator=` ya tiene cuerpo propio en `Array_unk.h`.
- `rlwimi` al reves -> orden de los operandos del `|`. Escala de matriz con cargas intercaladas -> doble bucle `m[r][c] *= k`. Copia de `Camera_unk` r4-r7 -> `SetCamera_unk(view, const Camera_unk&)`.
- Cuenta que gana al contador en una inline -> `for (unsigned int i = 0, n = cuenta; ...)`. Bucle de inline con registros al reves -> escrito en la funcion.
- Modelo demasiado alto -> `chara->GetModel_unk()` en vez de `&chara->mMotion`. `lwz` antes del `stw` de otro campo -> calcular el local antes.
- Busqueda en un gestor (contador r3, gestor r5) -> gestor en un local de la inline Y cast contrario al contador, las dos a la vez. Relee el global entre dos inlines -> una lectura directa y otra por accesor de referencia, o local del llamador.
- `num` en registro de otra variable -> quitar el local y repetir `list.size()`. `clear()` que recalcula el nodo final -> `erase(begin(), end())`.
- DIFF_REPLACE con el mismo texto -> el global es `extern` en nuestro `.o`: definirlo. `bl` a "constructor" de 0xC bytes sobre un miembro ya construido -> es un metodo que pone los valores.
- PacketPack: `tools/decomp/fastvar.py` (variantes en 2 s); menus: `laysweep.py`.

## Nuevas de causas2 (K2, I, E)
- Contador y puntero que suben juntos -> no hay puntero: `dst[n++] = x`, `src[i]`. `addi ptr; addi i` -> `it++, i++`. `add rE, rBase, rDesp` cada vuelta o `mulli` repetido -> `a[(unsigned int)i]` solo en esa expresion.
- Direccion de fila sacada del bucle interior -> `a[i][j] = id++; f(a[i][j])`. Constantes `li r0; stw` de una en una -> bucle `a[i] = id++`.
- `int` de comparacion o de un bit con registro cambiado -> `bool` (y al reves). `li rX, 0` compartido por miembro y local -> `int n = 0; m = n;`.
- Tabla global leida una vez para varias busquedas inlinadas -> `T* t = Escena_unk();`; id/indice/objeto rotados -> el id como primer parametro del buscador.
- Global de configuracion con campos de un solo bloque -> puntero al bloque (`&g->mPlayer`, accesor real), no al global.
- `add rD, rA, rB` al reves en `MAX(..) + x` -> el MAX en su local. Valor que gana a constantes -> inline con `c ? a : b`.
- Relectura en `p[i]->f() && p[i]->m == x` -> `p[i]` por inline que devuelve `T* const&`. `add` de `this + i*8` repetido -> la segunda lectura con `((Base*)this)->m`.
- Banderas: pruebas sin recargar y escritura con recarga -> struct de banderas por `const&` en las pruebas; compartida con la prueba siguiente -> local del llamador por `const unsigned int&`.
- `switch` de una inline bool que el original no materializa -> el bloque entero en un metodo inline con `return` dentro. `cmpwi 1; beq; cmpwi 2; beq` a los dos brazos de un ternario -> `if (x == 1 || x == 2)`.
- `beq X; b fin; b fin` -> `if (c) { switch { default: return; } } else { return; }`.
- Local que reutiliza otro bucle -> uno nuevo por vuelta. Local float detras de los parametros -> `const float& u = expr;`.
- Cuatro componentes cargadas de w a x -> color como temporal de cuatro componentes. `lfs/stfs` al FIFO al reves -> vertice entero por una inline. Capsula con cargas entrelazadas -> el radio en un local antes.
- `addi` del destino antes que el del temporal -> inline `Turn_unk(d, m, v) { d = v; MultVec }`. Objetivo de camara sin plegar -> parametro `GameCameraTarget_unk* const&`.
- `push_back`: cuenta leida una vez y conservada -> pasarla por valor. `<iostream>` incluido despues de la inline con el static -> orden de `.bss`.

## Nuevas de causas2 (D)
- Constante o variable con 29 vecinos justos en una inline expandida -> en otra inline del bloque, `const T* const& p = a.mData[i];` (un vecino menos).
- `set` de un bit con mascara e indice cruzados -> `unsigned int old = w[i]; w[i] = old | (1u << n);`. `lis; addi` de una mascara guardada -> `group + 0x20`, no `|`.
- `fctiwz` de una inline en otro hueco (marco 16 mayor) -> `int v = (int)(..); return v;`.
- `v -= Vector3(v.x * k, ..)` que relee `v.x` -> `v -= Friction_unk(v, dt)` (por valor). Miembro leido pronto y sumado al final -> `float y = rot.y;` antes.
- Copia de matriz r3/r4 cruzados -> struct de un puntero pasado por VALOR. `addi` solo para la ultima fila -> filas por `const T&` a `SetRows_unk(dst, r0, r1, r2, r3)`.
- Banderas `bool` anidadas con la del medio en r0 -> solo la mas interna `return a && b;`, las de fuera con `bool r = false; if (..) r = true;`.
- `mover vN a 0` en mwregs sobre un `rlwinm` de bandera -> la prueba directa `(m & F) == F`.
- Temporales de vector en orden de aparicion en la zona baja -> la expresion entera como argumento.
- `tools/decomp/har.py`: cientos de formas de una funcion en una compilacion.

## Nuevas de causas2 (C, R, HJ, Q, cierre)
- Pruebas de `switch` 7, 3, 1 -> `default: if (x != 1) break; case 7:`. Parametro que gana a su contador -> copiarlo a un local declarado el primero y reutilizar el parametro.
- Puntero de `clear()` que debe ganar -> `T* end; T*& p = end;` antes de la cuenta. Temporizador por rama -> un solo local declarado arriba.
- Palabra releida tras un campo de bits -> inline con `const unsigned int&`. Array pequeno a cero -> bucle.
- Desplazamiento y puntero de elemento cruzados -> accesor con el indice por `const int&`. `lfs` de un vector parametro que no cruza un `stw`, o llamadores con `&Vector3(..)` -> el parametro es un `Vector3` por valor.
- `""` en otro sitio del pool -> `"\0"`. Segunda condicion que salta al `else if` -> un solo `if (a && b)`.
- Matrices con el hueco en orden de aparicion -> `TurnMtx_unk(v, RotZ_unk(a))` (una inline la devuelve, otra la aplica por `const&`).
- `PSVECNormalize` sobre un temporal y luego se usa el original -> `v.GetNormalize();` con el resultado descartado (asi es el original: cambia la logica).
- Float leido una vez que gana al local de otra inline -> accesor que lo guarda en un local y lo devuelve. `&this->mPos` izada que sale al final -> `const T& o = PosOf_unk(this);` DENTRO del bucle. Constante izada que sale la primera -> argumento de una inline.
- Gestor cargado entre `cmplwi` y el salto -> gestor como parametro de la inline; `li 0; b` primero -> `i >= N ? 0 : &a[i]`.
- `li rX, 0` del desplazamiento antes de la prueba del bucle desenrollado -> `p[(unsigned long)i]` (`(unsigned int)i` no lo da).
- Puntero miembro leido dos veces (prueba y escritura) -> accesor `T* const&` Y `bool IsSet_unk(T* const&)` en la prueba.
- Argumentos calculados juntos antes de un bloque grande -> el bloque entero es un metodo inline; una variable suya que va detras de los `@N` -> local de la funcion pasado por `int&`.
- `0x80000000` en las bases de un RTTI -> herencia privada. Las `@STRING@` de `.sdata` salen al reves que la definicion de sus inline.
- Valor de un solo uso repetido en comparaciones que va detras de los `@N` -> guardado en un struct de un campo y leido por un accesor `const int& Get_unk() const` (D2AMpMenuFriend fn_804B83F4).
- Variable que se reutiliza como acumulador y sale en otro orden en la pila -> el valor leido en su propio local y el acumulador `float m = a;` aparte (LayerOcclusionCPU fn_800B3978).
