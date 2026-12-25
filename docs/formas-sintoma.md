# Formas que han cerrado funciones, por sintoma (causas y causas2)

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

## causas3-20261218 (sintoma -> forma; cola entre parentesis, detalle en docs/causas3-20261218-q<cola>.md)
- (AT) bool calculado justo tras la llamada -> `c ? true : false`. Dos punteros iguales calculados por separado -> `p = buf; p += len;` y el otro `buf + len`. Puntero de direccion tomada cargado una vez -> bloque en una inline que lo recibe por parametro. Store de miembro intercalado en la construccion de un Vector3 -> asignar ese miembro antes.
- (F) Matrices de los ejes de `RotateZYX_unk` en orden inverso a la matriz de trabajo -> copia de la rotacion en el .cpp con los tres `RotateAxis_unk` en OTRA inline anidada (`LineRotAxes_unk`), la de trabajo y `t` en la de fuera (GameUI fn_803D7850). | Escala + concat de matriz con las dos matrices encima de todo -> las dos en una inline (`LineScale_unk(m, w, len)`) (GameUI fn_803D7850).
- (F) Vector con nombre usado solo como argumento de `PSMTXTrans`, por encima de los temporales -> inline `SetTrans_unk(m, p0 + dir)` (temporal en orden de aparicion) (GameUI fn_803D7850). | Contador de bucle con prioridad de temporal (mwregs: `i` a la zona de los `@N`) -> el bucle entero en una inline con el objeto como parametro (GameScene vf0C, dos bucles).
- (F) Vectores con nombre declarados tarde por encima de uno anterior -> declararlos junto a los primeros y asignarlos despues (GameScene vf0C). | Relectura del miembro probado antes de copiar la struct que lo contiene -> `T* const& p = obj->m;` en la prueba (GameTask fn_80371790, parcial).
- (S) Bucle del constructor de un array miembro (primer elemento aparte y bucle desde el segundo) con principio/fin/vtable en otros registros -> el array dentro de un struct de un campo (`struct Lines { Line m[4]; }`), sin metodos en la cabecera para no renumerar (TutorialPopup ctor).
- (S) `@STRING@Resize_unk...FiiPCc` en un `operator=` de SimpleArray que nosotros sacamos como `...Fii` -> esa copia usa el `Resize_unk` de tres argumentos; si las demas instancias usan el de dos, especializacion explicita del `operator=` para ese tipo en el `.cpp` (AreaEffEntry_unk). | Tamano del origen de la copia de un SimpleArray en registro de mas prioridad -> `int n = o.mSize;` en local.
- (X) Bucle sobre un array de un miembro con el gestor reasignado (`scene = mScene;`) que gana a los contadores -> | Varias variables grandes (puntero, banderas) que el original reparte antes que `this` -> `simp.py` con FORCE
- (Q) Dos variables de induccion para el mismo `&a[i].m` (`mr rX, rY` antes del bucle y dos `addi ..., sizeof` al final) -> el uso que sobra por un puntero local `T* p = &a[i].m;` justo antes. | `slotmap.py`: un Vector3/matriz con nombre que el original pone DEBAJO de los locales con nombre declarados despues -> es un temporal: escribir la expresion en el argumento (`Vector3(0, f().y, 0)`, `&atn::Vector3(..)`, `f(Matrix3x4::Make(..))`).
- (Q) `ToRotation_unk()` u otro valor devuelto que solo se lee una componente -> `f().y` sin local (el temporal va con los temporales). | Esfera/struct pequeno construido por su constructor con FPR cruzados -> local rellenado campo a campo y asignado entero.
- (L2) Structs pequenos (GXColor) con la pila al reves: copia arriba, original en medio, segundo color abajo -> el que se modifica es un local con nombre que recibe el valor de un ayudante (`GXColor k = MakeK0_unk(..)`), y el otro tambien sale de su ayudante con sus propios argumentos (PostFxDamage fn_800AB774). Mismo principio que Rain: con nombre arriba, temporales de las inline debajo en orden de aparicion.
- (L2) Pila de vectores en el orden inverso (resultados arriba, operandos debajo) -> locales con nombre que se construyen con temporales: `Vector3 from = Vector3(x, y, z) - d * k;` (Rain fn_800B257C). | Comparacion `a >= b ? a : b` con el campo cargado antes que el valor -> inline `Max_unk(float a, float b)` por valor (Rain).
- (L2) `rlwinm; xori 1` de un bit -> `((flags >> n) & 1) ^ 1` (EffectDesc).
- (I) Constante de `.sdata2` de una copia debil (constructor, inline) que va DESPUES de la de una funcion posterior -> la inline que la referencia se declara arriba y se define mas abajo (detras de esa funcion): la copia debil sale detras del punto de definicion (`-ipa file` la sigue inlineando). | `li rA, K; mr r3, rThis` (argumento antes que `this`) en una llamada tras escribir el campo que lee una inline -> el argumento sale de la inline (`fn(IsHiddenPhase_unk())` aunque el valor se conozca).
- (I) Dos bloques casi iguales seguidos con stores dobles en el segundo (temporal + local) -> el segundo reutiliza el local del primero y se asigna desde una inline que devuelve por valor (`c = ToColorV_unk(..)`). | Productos de un struct en orden inverso (w..x) con la constante cargada tarde -> `operator*(float s)` que devuelve el struct construido.
- (I) Variable de una inline (CSE/parametro) con mas prioridad FPR que una constante local con nombre -> la constante como PARAMETRO de una inline que hace todo el calculo (`TurnY_unk(rot, target, step)`). | Bloque de un `case` con locales en la zona de temporales del original -> el bloque entero en una inline (dos niveles si sale al reves).
- (E) `neg/or/srwi.` (cada `x != 0` materializado) con salto al final de un `||` de dos botones -> `bool p = Pressed(a); if (!p) p = Pressed(b); return p;` con `Pressed` = `(g == 0 ? 0 : f(g, ..)) != 0` (TacView vf10). | Un struct temporal rellenado con constantes en otro orden por una inline de "set" (aim) -> el struct escrito en su sitio; la inline comun no existia (TacView fn_805A96D4, cierra).
- (E) Comparaciones de 8, 9, 10/11 hechas sobre `cmd - 6` (`subi; cmplwi 1`, `cmpwi 2`, `cmpwi 3`) -> `int sub = cmd - 6;` y pruebas sobre `sub`. | Copia de vector de `SetState_unk` con origen/destino cruzados -> la llamada por una inline de un nivel mas (`TacSetState_unk(CharaTask*, const T&)`).
- (E) Bandera de un bucle de busqueda puesta a 0 a la salida (`li r0, 0` tras el bucle, no antes) -> el bucle en una inline `bool` con `return true` / `return false`. | Miembro releido tras la prueba `> 0` antes de `--m` -> la prueba por una inline `bool IsX_unk(const T*)`; el global del gestor se relee despues (camara por accesor).
- (D) `Segment_unk(a, b)` con `addi` del final del segmento guardado aparte -> construir vacio y asignar `seg.mStart = a; seg.mEnd = b;` (fn_80153698). | Carga de un campo de parametro adelantada a otra del mismo objeto -> asignar antes el campo que el original carga antes (fn_80153698).
- (D) Direccion de una matriz local guardada en un registro salvado antes de una llamada intermedia (`rand`) -> la matriz como ULTIMO parametro de la inline que la usa (vfCC). | Prueba de bit en una inline `bool` que da doble `cntlzw` en un `if` -> accesor que devuelve `int` (sigue releyendo la palabra; el campo directo no relee) (fn_8014C540).
- (D) `bge X; b Y` en `if (!(a < 0))` -> `if (a < 0) v = 0; else v = ...;` sin inicializar `v` (fn_80149A30). | Ternario como argumento con `addi r3`/`li r4` antes de calcularlo -> el ternario en `int id = ...;` antes de la llamada (fn_80141674).
- (L1) `beq L; b fin` (con `b fin` sin repetir) en salidas tempranas seguidas -> una guarda negada `if (!(a != 0 && (f & 2) != 2 && b == 0)) return;` (con `if/else { return; }` sale un `b` de mas) (EffectRes fn_80238218). | Puntero de elemento (`&res->mDefs[mDef]`) calculado dos veces en el original (`add` repetido) -> sin local, la expresion repetida en la prueba y en la llamada (EffectRes fn_80238218).
- (L1) Registro del puntero de un miembro (`mGptr`) y del caracter cruzados -> declaraciones C arriba (`C ch; C* g;`) con `g = this->mGptr` leido una vez y usado en la prueba, el fin de fichero (`mGptr = g - 1`) y `g[-1]` (WordWrap pbackfail).
- (L1) mwregs "mover vN de A a B (entre X e Y)" con X/Y locales con nombre -> declarar un local con nombre para ese valor ENTRE X e Y (cuenta `unsigned int n = ...mCount;` entre `v` y `k1`): EffectSystem fn_8023329C; y un local que debe ir detras de otro que lo copia -> declarar el primero antes y asignarlo despues (`T* key; T* keys = ...; key = keys;`, EffectRes fn_80237CF0).
- (L1) `add rD, base, desp` del original frente a nuestro `add rD, desp, base` -> leer el campo por la expresion entera antes de tomar el puntero (`keys = a[i].b[j].mKeys;` y luego `&a[i].b[j]`). | Pool `@stringBase0` con cadenas que ninguna funcion del `.dol` usa al principio -> son de funciones que el enlazador quito: una funcion muerta con esas cadenas delante de la primera que usa el pool (replace de WordWrap, como EffectManager de L2).
- (L1) Relectura de una palabra tras probarla (`lwzx` dos veces) -> la prueba por una inline `TestBit_unk(const unsigned int& w, unsigned int m)` (EffectSystem fn_8022DA70, parcial).
- (HJ) Rotacion copiada a un miembro con `r.z = 0` muerto y la pila de la inline mal -> `mRot = d.ToRotation_unk();` sin local | Global que mwregs pide entre el destino y `this` en una copia de struct -> inline que copia y DEVUELVE el destino con
- (HJ) Bloque de un bucle con la pila en espejo (slotmap con el bloque invertido) -> el bloque entero en una inline con | Escritura de un miembro con el puntero del objeto en r3 y el original en r5 -> `CharaTask* c = m18EC; c->mPos = ..`.
- (HJ) Stores de un vector plano en orden z, x, y (nosotros y, x, z) y solo se cargan x/z -> `d = a - b; d.y = 0.0f;` (ya en
- (K2) Matriz de trabajo (`r`) por debajo de las temporales de los giros y el destino del concat (`t`) debajo de `r` -> en la inline, `Mtx t;` declarada antes que `Matrix3x4 r;` (dentro de una inline el orden de la pila sale al reves de la declaracion) y la escala en DOS niveles de inline (DrawHelper fn_80064AC4, parcial). | `addi rP, r1, X; stfsux f0, rP, rOff` (direccion del elemento calculada en el primer store) -> `a[i].x = ...;` y DESPUES `T& p = a[i];` para el resto.
- (K2) Color constante convertido (`ShadowColorF_unk(0, 0, 0, 1).ToGX_unk()`) que el original deja debajo del color con nombre -> temporal, no local (LayerShadow vf1C, parcial). | `SetGQR6` (o cualquier `mtspr`) repetido por vertice donde el original lo hace una vez -> sacarlo de la inline de carga y llamarlo una vez antes de los tres vertices (LayerOcclusionCPU fn_800B47AC, est 12 -> 2).
- (K2) Vectores intermedios de una prueba (`eye`, `e1`, `e2`, `normal`) en la zona baja de la pila y en orden de aparicion -> locales con nombre de una inline que recibe los puntos (`FacingDot_unk(v0, v1, v2, cam)`); como argumentos temporales de una inline salen al reves. | Vector con nombre de un bucle interior que el original pone por encima de los colores de depuracion -> declararlo junto a los primeros vectores con nombre y asignarlo dentro (`atn::Vector3 pos;` arriba, `pos = p[i];`).
- (K2) Indices `unsigned short` leidos al principio del bucle que ocupan los registros mas altos (r29-r31) y deben ir abajo -> `const unsigned short i0 = indices[0];` (el `const` cambia la prioridad; en los demas casos probados no movio nada). | Gestor global en un local con nombre (`RenderManager* rm`) que debe tener el registro mas alto -> referencia al miembro que se usa (`const atn::Camera& cam = instance_->mCamera;`) y `cam.mPos`/`cam.mFrustum` (fn_800B47AC, raw 44 -> 6).
- (K2) Copia de `Vector3` desde un global indexado con r3/r4 cruzados -> `const Vector3& from = tabla[i]; dst = from;`.
- (P) Local que debe ir en la PRIMERA vuelta del reparto (registro mas alto que `this`) con pocos vecinos vivos -> declarar | `@STRING@Resize_unk...FiiPCc` en un `Resize_unk(n, heap)` -> la version de tres argumentos con el nombre del dueno
- (P) Modelo por encima de la cuenta en el reparto -> `&chara->mMotion` en vez de `chara->GetModel_unk()` (fn_80566010). | `addi rX, rObj, off` de una matriz miembro que nosotros plegamos con una referencia `const T&` ->
- (P) Interpolaciones con la diferencia por encima del producto en la pila -> por la inline `LerpTo_unk(a, b, t)`, tambien
- (B) `&buf` del buffer de reallocacion en un registro salvado (el original repite `addi r3, r1, X` en cada llamada) -> el constructor del buffer pone los miembros a cero por inicializadores (`mData(0), mSize(0), mCap(0), mAlloc(alloc)`), no por un `unsigned int* w = (unsigned int*)this`. Especializado para Event::Actor y Event::Path en `include/Event/EventVector_unk.h`; el generico de `std/vector.h` se queda (lo necesitan otras unidades).
- (B) Destino del elemento nuevo y direccion del argumento de push_back cruzados (r30/r31) -> push_back un nivel de inline mas (`__push_actor_unk`). | Lista de un objeto guardada en un registro (`addi r29, r29, 0x164`) y el tamano leido por ella tras un `Add_unk` inlinado -> `DataList_unk<Actor>& list = seq->m164;`.
- (B) `fmadds` con el producto equivocado (el invariante sacado del bucle) -> el otro producto en un local (`float dy = 20.0f * line++; height * y + dy`). | `cmplwi` al comparar un `wchar_t` -> literal `L'\\'`.
- (R) Prueba de nulo de una inline `x == 0 ? 0 : x` con el valor cargado guardado aparte (`lwz r3; cmpwi; bne; li r0,0; b; mr r0,r3`) y una rama posterior que reutiliza ese valor -> la guarda con la inline del MIEMBRO por parametro (`InstanceOf_unk(entry->mModel)`, no `entry->GetInstance_unk()`) y la otra rama con la inline de forma contraria (`GetModel_unk`: `!= 0 ? m : 0`, da `beq; b; li`) (NewCampPartsBase vf60).
- (R) Copia de matriz `m = tmp` tras un `PSMTXConcat(m, s, tmp)` con origen/destino r3/r4 cruzados -> el producto y la copia en una inline `ConcatBy_unk(Matrix3x4& m, const Mtx s)` (vf60). | Copia de la traslacion de una matriz (`GetTrans_unk()`) con las cargas en otro orden -> `const Matrix3x4& m = ...; v = Vector3(m.m[0][3], m.m[1][3], m.m[2][3]);` (MapSelect vf2C, 6 -> 2).
- (R) Prueba de longitud de `vector::operator=` que relee `mCap` -> funcion plantilla no inline con la capacidad local (`__vec_check_grow_unk(need, max_size() - cap)`; literal en el pool) y `need` por `const&` en el crecimiento para el store temprano (vector<Light> 8 -> 3). | Esfera/temporal con la pila al reves de otro local con nombre -> declararla con nombre ENTRE los dos locales que la rodean en el original (SkillEffect fn_8059A0B4: `offset`, `sphere`, `light`).
- (R) Arrays paralelos indexados con `this + i*4` en un registro salvado (un `add` por vuelta) -> solo sale con un puntero al objeto por vuelta (forma no natural; CampSaveLoad ctor).
- (N) Global (`lbl_8087EFA8`) en un registro salvado dentro de una funcion inlinada que el original relee en cada sentencia -> accesor `static inline T* X_unk() { return g; }` en CADA sentencia (la funcion fuera de linea sigue igual) (fn_804FB674). | Llamada con dos `Vector3` temporales y un color temporal, con el color construido antes que los vectores -> los vectores como argumentos de una inline de un nivel mas que recibe `const Vector3&` y construye el color dentro (`PlayEffect2_unk`).
- (N) Copia de `Vector3` por el setter `SetTarget_unk(v)` con origen/destino (r10/r12) cruzados -> asignacion directa al miembro `cam.mTarget = Vector3(..)`. | Global releido en una rama (`lwz` del global otra vez antes de un metodo inlinado) -> esa llamada por el accesor que devuelve referencia (`PPManager2Ref_unk()->f(..)`) y las demas directas (fn_804D9C14, fn_804D90E0).
- (N) Desplazamiento de un bucle de jugadores con prioridad de temporal alta -> contador `int` (no `unsigned`) declarado en cada `for`; un `int i` de funcion compartido por varios bucles lo empeora (fn_804D824C). | Valor post-incrementado guardado en el mensaje y en una tabla (el original no lo relee) -> `unsigned char seq = p->m++;` en local y las dos escrituras desde el local.
- (N) Bucle de busqueda dentro de un bucle de usuarios que materializa la comparacion del iterador exterior (`subf; subf; or; srwi.`) -> sacarlo a una inline lo deja igual; el sintoma desaparece sin la busqueda (sin forma, fn_8050E094).
- (O) `(a - b).GetNormalize()` con temporal y copia de mas -> `T d = a - b; d.Normalize_unk();` (fn_8038E540). | Dos rayos seguidos cuyos extremos ocupan los mismos huecos en el original (marco mayor en el nuestro) -> `from`/`to` declarados una vez y asignados en cada rayo (fn_8038E540).
- (O) Banderas `bool` con el orden de registros al reves de su inicializacion -> declararlas sin valor en el orden de prioridad y asignarlas despues en el orden del original (fn_8038E540). | Factor de mezcla en un FPR distinto -> la expresion como argumento de la inline, sin local; `x * 0.125f` con la constante primera -> `x / 8.0f` (fn_8038E540).
- (O) Tres campos cargados una vez al principio y comparados en una cadena de `if` -> la cadena en una inline con los campos por valor (MapTask fn_8049ED90). | Puntero global releido antes de su prueba de nulo tras usarlo -> la prueba con un accesor `T* const&` (fn_80385B48; en fn_80384188 baja el fuzzy).
- (O) Campo de un parametro cargado entre las copias de un vector -> local con nombre (`float h = param->m10;`), y la componente en un local para el orden de f0/f3 (fn_8038E23C).

## causas4-20261222 (lo que mas cerro; las ~140 formas completas, por cola, en `docs/formas-causas4.md`: grep ahi por el sintoma)
- **«0 copiado»** (`li rA, 0; mr rB, rA` en banderas anidadas): la inline de DENTRO devuelve `int` con la expresion directa (`return a || (b && c);`), la de fuera `return t != 0 && Ready(t);` (o `Ready(t) == 0` si los saltos salen `beq`). Cerro ~15 (K2).
- Relectura/copia de un parametro por valor (`len = n2` de MSL): `const` en el parametro por valor (`std::string::compare`, CharaTask fn_8013CB68). `const T*` en TODA la cadena si el original adelanta cargas.
- Campo leido por el puntero de un sub-bloque -> moverlo a su struct y a su constructor (`Mtx_unk::m38/m48`).
- Conversion entero-float invisible (hueco de pila corrido) -> una conversion que el optimizador quita (alfa de un color sobrescrito).
- Banderas `bool` seguidas: struct puesto a cero en cadena, `a = b = false;`, o UN solo `bool` reutilizado. Palabra de banderas en r3: `flags` declarada la ultima.
- `mChara->mPos = v` cruzado -> `SetPos_unk(CharaTask*, const Vector3&)`; `GetModel_unk()` en cada uso, sin local.
- Global releido tras la prueba de nulo -> la prueba por `T* const& G_unk()` y el uso directo.
- Matrices de giro/escala al reves en la pila -> un nivel de inline por paso; la rotacion devuelve `Matrix3x4&`.
- Temporal sin nombre que va detras de los `@N` -> accesor con un local que se devuelve (`T* p = c->m; return p;`).
- Bloque de stores corrido "un nodo" -> barrer cada asignacion entre directo, setter `const&` y `*GetX() = X()`.
- Reserva mayor que el objeto -> la funcion de reserva redondea; no inventar un miembro.
- Dos instancias de una plantilla que piden formas distintas -> declarar cada local donde se calcula y barrer el producto de formas en un `.cpp` suelto.
- est 5-20 con muchas dimensiones -> busqueda en haz (`har.py`) sobre 8-10 formas independientes, no a mano.
- No vale (a parche): `const unsigned int& step = 1;` para que un bucle no sea contado; 17 `((void)0)` seguidos.

## causas5-20261223 (lo que mas cerro; todas, por cola, en `docs/formas-causas5.md`: grep ahi por el sintoma)
- (vector) `clear()` de POD/punteros con el tamano en otro registro o adelantado (`lwz; subf rA,rA,rA`), sobre todo en constructores -> inline del `.cpp` con el tamano por `const&`: `n = SizeOf_unk(v); v.mSize = SizeOf_unk(v) - n;` en TODAS las listas. Cerro 8 constructores de golpe.
- (vector) push_back POD inlinado: base del vector en registro mas bajo que tamano/capacidad -> `__push_unk` por `__vec_imp_unk<E>& base = *this`; `&buf`, capacidad y puntero reservado cruzados -> `__vec_grow_sel_unk<E>` por el miembro + `push_back` por una inline. Barrer las combinaciones. Especializacion en el `.cpp`, nunca en `std/vector.h` (medido: 0 cierres, 4 bajadas).
- (vector) push_back de punteros: `__append_copies_unk` con `BufAt_unk(this, this->mSize) = x` o con la cuenta en un local. `__push_front_unk`: solo en parche.
- (vector) Copia por pares (`lwz 4; lwz 0; stw 0; stw 4`) -> struct sin NINGUN constructor, o los dos primeros enteros en un struct base.
- (orden) Cargas de un parametro `const T&` que nosotros adelantamos y el original intercala con los stores -> parametro POR VALOR; si el llamador no copia, `T&` sin `const`; si es un miembro, `mutable`.
- (orden) Al reves: cargas de un parametro puntero que el original sube por encima de stores a otro objeto -> `const T*` (o `const Mtx`, `P* const*`) con su tipo REAL en la firma, no `const void*`.
- (orden) Constante que multiplica un vector cargada antes que las restas -> `float rate = k;` justo antes, o el producto en una inline con ese local.
- (orden) Un store corrido 1-3 sitios en un bloque largo -> sobra o falta una instruccion antes del reparto: barrer niveles de constructor, inline por valor, `T* p = GetX(); *p = X();`.
- (orden) PRIMERA funcion de la unidad con est 1-5 solo de orden: MWCC planifica distinto la primera que emite: delante habia otra (split o funcion quitada).
- (estructura) Direccion o constante izada sin motivo (`addi r28, r1, X` antes de la llamada) -> bucle de UNA vuelta en una inline.
- (estructura) Store de tres ceros muertos detras de una `Matrix3x4` local -> cuarta fila fuera de limites en el original (`m.m[3][0..2]`); en el port, `#if !TARGET_PC`.
- (estructura) «Constructor de subcadena» de `std::string` -> `s.substr(a, b)` (`std/string_substr.h`).
- (estructura) Comparaciones repetidas `v[1].. v[2].. v[3]` -> bucle que MWCC desenrolla.
- (estructura) `frsp f2, f2` que falta antes de `atan2` -> `ToRotation_unk()`, no `ToRotationZ_unk()`.
- (registros) Valor de una llamada que gana a todo -> `mwregs/simp.py`: quitar vecinos de uno en uno hasta 28 (accesor `!= 0` en los dos sitios de una bandera, miembro de un gestor por inline con local); el raw no se mueve hasta llegar.
- (registros) Mascaras sin nombre que ganan a las banderas de `CanAct_unk` -> falta una pasada del optimizador: otra prueba de la MISMA funcion era un `switch`, o una lectura repetida natural.
- (registros) Local que debe ir detras de los `@N` -> quitarlo y repetir el miembro (`mChara`). Puntero a elemento que debe seguir siendo variable -> declarado arriba y `&a.mData[(unsigned int)i]`.
- (registros) Busqueda inlinada -> sin puntero local (indexar dos veces), campo comparado por accesor con local, gestor por referencia local; `T*& found` del llamador si el resultado va detras de las expresiones.
- (registros) Objetivo de la camara r4/r5 -> inline con los DOS punteros por `T* const&` Y el objetivo por un accesor con local.
- (registros) Dos sentencias `m[i] = Create(..); m[i]->f(1);` en vez de `(m[i] = Create(..))->f(1)` en constructores de menus.
- (registros) Funcion entera con parametro y temporal cruzados -> el cuerpo entero en una inline. Bucles de objetivos con «0 copiado» -> `T* const& item = p;` Y las pruebas en inlines `int` de una expresion.
- (registros) Global y primer valor leido de el cruzados -> `T& table = *global;` y quitar conversiones que sobran.
- (pila) Copias de `Camera_unk` con todo cruzado -> constructor de copia desde un accesor `const Camera_unk&`, `float aspect` antes del `atan`, `SetCamera_unk(camera)` (Em309Ghoul).
- (pila) Vectores con nombre en huecos ascendentes -> declararlos sin valor en orden inverso y llenarlos. Matriz de giro como argumento -> inline que la DEVUELVE dentro del argumento. Un struct 4 bytes menor es OTRO tipo (`Segment_unk`).
- (pila) `stfs` muertos sueltos cada 16 o 20 bytes -> vector o color local sin usar: forma rara, a parche.
- (enlace) Orden de debiles: inlines y plantillas de funcion libres (primer uso), luego miembros de plantillas de clase definidos dentro, luego los de fuera, en orden INVERSO a la DECLARACION de sus plantillas. Vtables, RTTI y sus cadenas, en orden inverso a la definicion de las clases: reordenar los `#include`.
- (cabeceras) Cambiar una cabecera muy incluida sin renumerar: cada parametro con nombre gasta 1 `@N`, un accesor inline 4, `virtual ~X() {}` 7. Compensar, o llevar los cuerpos a otra cabecera; comprobarlo en 4 unidades antes de compilar todo.
- (presupuesto) Si al cambiar de compilador se pierden muchas copias debiles, mirar quien las llama: si es una sola funcion, basta con dejarla fuera del presupuesto (dos asserts en una inline que solo use ella). Event/Manager con Wii/1.5.
- (presupuesto) Funciones hermanas «por id» y «por indice»: la primera llama a la segunda y MWCC la mete en linea (Event/Manager fn_8048BD64).
- (presupuesto) `lfs` del mismo simbolo a los dos lados y aun asi distinto -> float a cero en `.sdata`: `explicit_zero_data`.

## causas6-20261224 (lo que mas cerro; todas, por cola, en `docs/formas-causas6.md`: grep ahi por el sintoma)
- (metodo) Las de est 41-100 SI cierran (65 KB en tres colas): `audit/rd.py` entero, reescribir el trozo que no casa, y con est < 10 pasar a registros. `mwregs/solve.py` (varios movimientos), `lv.py`/`lv2.py` (vecinos vivos: 29 en GPR), `beamsweep.py`, `varsweep.py`, `formcomb.py`, `har.py` (barridos en segundos).
- (cero izado) `li` de un cero sacado del bucle, o a un hueco de pila, con copias `asm` de Vector3 -> UN puntero local del bucle leido por `T* const&` (GameEventScript UpdatePoints, ApproachCharas).
- (cero izado) Constantes y direcciones izadas sin motivo y `frsp` de mas -> bucle de UNA vuelta sobre una tabla estatica de un elemento (Em302Kraken).
- (listas) Bucles de `std::list`: `it(l.begin())` + `IterNe(it, ((const list&)l).end())` con los dos iteradores POR VALOR + `(*it)` sin local; purga: `while (cur = it, IterNe(it, l.end()))` + `erase(cur)`. Con `erase` de vector: `T*& next = it; next = v.erase(it);`.
- (constructores) Bucle de un array miembro con el fin detras del inicio y del cero -> clase derivada del array con constructor `inline` en el `.cpp`: `T* end; T* p; p = mData; end = mData + N; do {..; p++;} while (p < end);`.
- (constructores) Menus: dos sentencias con el miembro entero en cada una, `m[i].x = Create(..); m[i].x->f(1);`, en TODOS los bucles.
- (registros) Puntero de una busqueda inlinada que le quita r31 a los parametros -> la busqueda devuelve un struct de un campo. Puntero de elemento compartido por dos bucles -> UN `T* out;` declarado el primero de la funcion.
- (registros) Todos los registros altos corridos -> quitar el nombre a los valores (accesor con local, `operator[]` real en vez de `.mData[i]`, `bool b = x && y;`). `this` delante de los contadores -> punteros de dentro del bucle declarados arriba sin valor.
- (registros) Global que debe ir detras de las direcciones de copia -> accesor con el gestor en un local. Gestor que debe ganar a dos copias -> sin local, y cada copia por una inline `CopyTo(dst, src)`.
- (orden) `cmpw rId, rCampo` con el campo cargado primero -> campo por `const int&`. Argumentos de `sprintf` del ultimo al primero -> cada campo por un accesor. Dos cargas al reves -> tipo real `const T*` en la FIRMA.
- (firmas) Un puntero en r4 que nadie usa antes de un `bl` es un argumento que falta. `addi rX, r1, local` directo donde copiamos un struct -> el parametro es `const T&`. Orden real de floats y texto: `DrawHelper::fn_80061AE4`.
- (saltos) `li B; bne; li A` que convertimos en aritmetica -> constantes de un `enum`. `cmplwi` fundido -> `0 <= x && x < N`. `bne; b` -> inline `bool` cuyo resultado no se usa.
- (estructura) `lwzu` tras `FindInsertPos` de un map -> comparacion por una inline. Codigo muerto en cadena -> bucle de dos vueltas con `if (k == 0)`. Recursion: el numero de instrucciones dice cuantas veces se expande.
- (estructura) `T& e = arr.mData[j]` -> `arr[j]` entero en cada uso. Global releido con el puntero vivo -> hay un store por referencia antes.
- (pila) `stfs` muertos cada 0x2C/0x1C -> `Matrix3x4` identidad sin usar. Matrices en orden ascendente -> todo el bloque en una inline. Huecos 8/16 de int -> float: alternan por conversion ESCRITA (la muerta, a parche).
- (enlace) Debiles: grupo A, inlines normales y especializaciones por primera referencia; grupo B, plantillas. Fijar el orden con instanciaciones explicitas (`template T& SimpleArray<T>::operator[](unsigned int) const;`), no con inlines sin usar. Vtable de la base detras de las `@STRING@` = son dos ficheros.

## causas7-20261224 (lo que mas cerro; todas, por cola, en `docs/formas-causas7.md`: grep ahi por el sintoma)
- **Cargas adelantadas al prologo o a stores a otro objeto** -> `const T*`/`const T&` en la FIRMA de cada puntero que solo se lee, o metodo `const`. Lo contrario (el original adelanta stores o relee): quitar el `const` o pasar `Vector3` por valor. Las dos pruebas las hace sola `tools/decomp/constadd.py` (y con `--quita`); repetirlas cuando el cuerpo ya esta bien.
- **Bucle de N <= 25 desenrollado de otra forma** (huecos que alternan, `0x4330` izado, `addis; addi r8,r8,4` sin plegar, `stwbrx` x4) -> limite SIN signo: `i < 24u` (AiTarget, PacketPack vf10 215 -> 35, HColliData).
- **Bloque largo sin saltos con las MISMAS instrucciones desordenadas (est 70+)** = ventana de planificacion corrida: no tocar la formula. Accesores por valor, setters, `atn::VecAssign_unk(v, expr)` en cada asignacion seguida de Vector3, constructor en structs pequenos; los stores muertos dicen cuantos nodos faltan (`tools/decomp/harfn.py` y `estw.py`).
- **Pila:** arriba y en orden de aparicion = temporal de la expresion escrita en el sitio (`f(&(a + b), &(a + c))`, `target += Turned(Curve(..), RotationY(a))`, la matriz el ultimo argumento); con nombre = al reves. Cada nivel de inline o de struct con constructor invierte el orden.
- **Stores muertos sueltos cada 0x10/0x20 y marco mayor** = un objeto pequeno que nadie lee (`Vector3(0, 0, x)`, siete `int`): MWCC da a cada campo su copia. Regla 2: con su rastro.
- **Constante calculada en ejecucion** (`fsubs f29,f0,f0`; `li rN,7; cmpw`) -> PARAMETRO de inline reasignado dentro (`t = 1.0f - t; return t;`, `n--;`): MWCC no pliega locales float ni parametros reasignados.
- **Global releido pero su campo conservado** (o al reves) -> MWCC solo une cargas alcanzadas por la MISMA expresion: barrer `lbl->`, accesor, `T* const&` y parametro en cada uso; con asignacion en la condicion, `if ((now = Ref_unk())->m != 0)`.
- **Argumentos releidos en cada llamada de una inline larga** -> parametros `T* const&` (GameUI 0x803D83A8, est -100). Miembro releido tras probarlo -> la prueba por `const T&` o por una inline con el objeto.
- **FPR o GPR salvados repartidos tarde** -> declararlos SIN valor en el bloque exterior, en el orden de los registros, y una variable por bucle. Todos corridos uno -> una variable tiene 29 vecinos o mas (`ORD=1 mwregs.py`, `lv2.py`): accesor de una linea en las pruebas de al lado, o una relectura que falta.
- **Funcion que mete todo en linea menos un `bl`** -> ese metodo recibe por VALOR un tipo con destructor, o es `__declspec(noinline)`; est de 1600 = los ayudantes que el original llama eran candidatos nuestros (PacketPack `resize`).
- **Banderas anidadas** (r4/r5 al reves) -> dos niveles de inline, valores por valor y `return a && b && c;`; para «puede actuar», el metodo real `CharaTask::CanAct_unk()`.
- **Struct:** copia en bloque al asignar y miembro a miembro al construir -> sub-struct sin constructor con un miembro de constructor declarado; pila invertida o `addi` de mas en un constructor -> sobra (o falta) un nivel de struct.
- **Vista `extern` de literales anchos** (`lbl_8078C638[41]`) que MWCC pliega -> los literales `L""` de verdad en toda la unidad y `@wstringBase0`.
- `lwz r3,144; bl X` con el resultado escrito en `g(..)->m = v[i].m` -> dos sentencias; `add` repetido de `a[i]` -> `a[(int)i]` o `begin()[(unsigned long)i]`; dos `int` parejos que corren media funcion -> `int links[2]`.
- **Enlazar:** `.sdata2` cruzado por `0.0174f * (4.0f * x)` -> `atn::DegToRad_unk(4.0f * x)` (Em206EggMonster); vtables al reves -> orden de las clases en la cabecera (ActionCameraMode).

## causas8-20261225 (lo que mas cerro; todas, por cola, en `docs/formas-causas8.md`: grep ahi)
- `switch` corto en arbol, bucle sin puntero de induccion, globales releidos, `bl` muerto tras un `b`, `p == NULL` como `li r0,0; cmplw` -> la funcion no paso por el optimizador IRO: nombra una variable o miembro con `__attribute__((aligned(32)))` (en la VARIABLE, no en el tipo) (WUD, ipcclt; pendiente en BoneCalc_unk y ModelDraw_unk).
- Dos `mr` del prologo cruzados con 5 o mas registros salvados -> el parametro es `int`, no `unsigned short`/`short`/`char`; y en la firma de la que lo recibe (D2A_Texture).
- `psq_st; stfs` en las copias de `Vector3` donde damos `stfs; psq_st` -> el metodo es `const` (PathData).
- Puntero que gana a los temporales de alrededor -> mezclar el local en unas pruebas y la expresion entera en otra, con la prueba de nulo por `T*& G_unk()` (GameTask).
- Base en r0 (`addi r0,rThis,off; lwzx rX,rIdx,r0`) -> sin puntero al elemento: `items[i].campo` en todos los usos (GameSaveData). `end()` de un `std::map` izado -> comparar iteradores como objetos (TeamAI x3).
- `bool sub = g != 0 && M_unk(g) != 0;` en vez de `if (..) sub = true;` cuando la bandera y el puntero estan cruzados (GameCamera).
- Buffer de `push_back` que gana al tamano y a la capacidad -> `__insert_realloc_unk` con el buffer sin destructor (`std/vector_podbuf_unk.h`: LibraryTask, CosEditItemList). Varios `clear()` seguidos -> cada valor en su local, el tamano primero.
- Interpolacion con todos los FPR ocupados -> `t` por `const float&` en TODAS las llamadas (Rain); conversor de color por `const float&` (Ghoul).
- Pila por zonas: con nombre > temporales > locales de inline; un nivel mas de inline da la vuelta a dos temporales (BattleTask 0x800F8C6C). Literales compuestos `(T){..}`: por debajo de los locales con nombre (LH_Model).
- Presupuesto de inline: medir con relleno propio en el arnes (no en el fuente) si es eso (MapTask); ahorrar con `begin()[i]` y `mSize`.
- ENLAZAR, copias debiles: salen tras su primera usuaria, en orden de uso, y detras las que ellas usan; las de plantilla fuera de la clase, al final y en orden de declaracion en la clase. Retrasar una = definir mas abajo la inline que la llama; adelantarla = usar el accesor en una funcion anterior; una virtual vacia que solo se llama y sobra = esta fuera de linea en su `.cpp`; `faltan` = una unidad anterior emite la misma (`tools/decomp/symidx.py`).
- ENLAZAR, pool: constante delante de las de una funcion que no la carga -> ayudante normal (ni `static` ni `inline`) definido delante y metido en linea por su usuaria; tabla delante de los `double` -> `static const` de fichero; cadenas de `__allocate` -> al reves de la instanciacion.
- ENLAZAR: dos `@stringBase0` en una unidad son dos ficheros; el RTTI sale al reves del orden de los `#include`.
