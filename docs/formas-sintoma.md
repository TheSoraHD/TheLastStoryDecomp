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

## causas2 (K2, I, E): al final de `docs/formas-causas3.md`

## causas3-20261218: las ~50 formas, en `docs/formas-causas3.md` (grep ahi por el sintoma)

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

## causas9-20261225 (lo que mas cerro o enlazo; todas, por cola, en `docs/formas-causas9.md`: grep ahi)
- (orden) Un solo store o carga corrido entre stores a un objeto y a globales, que nada mueve -> esos globales son `static` locales de la funcion (GraphicsDevice 0x80074EC8, RenderSystem 0x800BFCB4, tras miles de formas). Lo primero que hay que probar: `tools/decomp/staticlocal.py <unidad> <direccion> <globales>` (cerro tambien Model 0x8008E818, tras 200 formas).
- (orden) `li rN,0` de un argumento o miembro planificado el primero -> la constante en un local (`unsigned char n = 0;`) o struct de un campo con `= {0}` antes de la sentencia (asignarlo despues no vale).
- (orden) Dos argumentos o miembros r9/r10 cruzados al construir un struct grande -> los parametros del constructor van en otro orden.
- (registros) «Sin optimizador» que no lo es: `cntlzw; srwi.` de un `!x` devuelto por una inline -> `bool e = f.empty(); return e;` (local con nombre). `tools/decomp/pragscan.py` dice que pase del compilador cambia.
- (registros) Temporal un registro mas alto (`x * 3 + K`) -> el `int` de una inline de varios `return` en `unsigned int` o enum. Local `int` detras de los temporales -> `unsigned int`/`unsigned long` o `const unsigned int&`.
- (registros) Global leido antes de la prueba de nulo (`lwz r0,global; slwi r4; add r4,r0,r4`) -> struct de un campo por `T* const&`; detras de otro global -> asignado dentro de la condicion `(p = G) != 0 ? ..`.
- (registros) `n` y `first` cruzados en un `__push_front_unk` -> `n` sin local, la expresion repetida en las cuatro sentencias.
- (registros) Busqueda binaria inline con `mid` el ultimo -> sin variable: `__less(*__next(first, half), c)` y `first = __next(first, half) + 1` (`ctype<wchar_t>`, `range_map`).
- (registros) Pares cruzados por toda la funcion y un global en el registro mas bajo -> leerlo por un accesor en casi TODOS los usos (con uno menos no cambia nada).
- (registros) Orden de reparto a voluntad -> todos los locales arriba sin valor en el orden de `LAX=1 ORD=1 mwregs.py`, y `gx.py` para lo demas; barrer por separado el orden de DECLARACION y el de ASIGNACION.
- (registros) Dos `if (prueba) d = K;` iguales con un float cruzado -> inline con el valor POR VALOR y reasignado dentro, en los DOS sitios.
- (estructura) Constantes izadas al entrar en un `if` y usadas en todo el bloque -> bucle de UNA vuelta alrededor, con el `return` fuera (ItemManager 0x80444020; forma de la regla de las 40).
- (estructura) `subf; srwi; mtctr; cmplw; bge` con una sola guarda -> bucle de dos salidas (`int more = 1; for (; p < e && more; ++p)`).
- (estructura) `li j,0; lwz n; ble; b cond` antes de un `for` -> `j = 0; if (n > 0) for (; j < n; j++)`.
- (estructura) Copia de un struct a trozos (12, 12, 36) -> el parametro es un PUNTERO a un local relleno campo a campo. Copia palabra a palabra en vez de por pares -> al struct miembro le falta `T() {}`; pares de `stw` muertos -> agregado sin constructor.
- (estructura) Tres `stfs` muertos en huecos de tres objetos distintos -> UN `Vector3` con nombre y sus campos asignados.
- (estructura) Caja de ocho esquinas -> UNA `box` con `mMin`/`mMax` asignados y `box = f(box, m)`; esquinas por `Corner_unk(const float&, ..)`.
- (constructores) Todo en linea en el original y todo fuera en el nuestro -> faltan sentencias propias, no sobran niveles. Fin de bucle calculado una o dos veces -> depende del numero de variables de la funcion ENTERA.
- (constructores) `addis rX,rThis,2` recalculado en vez de compartido -> el fin del bucle en un local asignado dentro del constructor del array.
- (constructores) Un nodo de mas o de menos en un bloque `x->A = A()` -> meter la sentencia ANTERIOR en la misma inline; asertos de una inline comun (`ResHandle` 38 -> 36).
- (enlace) Vtables, RTTI y cadenas al reves -> invertir el orden de DEFINICION de las clases en su cabecera. Vtable de la contenedora la primera -> las clases anidadas van definidas dentro.
- (enlace) Destructores debiles en orden inverso, o `nonnull` de boost::function detras -> quitar los `virtual ~X() {}` escritos (el implicito). Virtuales cortas al final -> todas en linea en la clase, en orden inverso.
- (enlace) Copia debil detras de otra que debe ir delante -> donde esta su DEFINICION respecto a la primera usuaria; instanciacion explicita al FINAL del `.cpp`; inline libre que sale con las plantillas -> es una plantilla (`std::make_pair`).
- (enlace) `.sdata2` en otro orden -> una `static inline` no reserva sus constantes donde esta escrita; sin `static` si (el enlazador la quita). O `float a, b; b = K1; a = K2;`.
- (enlace) `@stringBase0` 4 bytes antes -> MWCC lo alinea a 8 solo si su tamano es multiplo de 8: falta o sobra una cadena. Un byte de `extab` -> `throw()`/`nothrow` en una llamada.
- (enlace) `lbl_` de 4 bytes a cero en `.sdata` sin definir -> son los `""` de inlines (`@STRING@funcion`): escribirlos en la inline.
- (enlace) Conversion int -> float de `.rodata` delante o detras de una tabla `static const` -> la tabla va antes o despues de la primera funcion que convierte.

## causas10-20261225 (lo que mas cerro o enlazo; todas, por cola, en `docs/formas-causas10.md`: grep ahi)
- (registros, LO PRIMERO en una C o Z) Copias o constantes cruzadas que nada mueve -> el valor en un local de tipo `enum` (`E n = (E)v.mSize;`): el optimizador propaga un `int`, un puntero o un struct de un campo, y un `enum` no. Cerro unas quince (GameSoundControl, TacView, Loader, Manager, Em002_01...). Regla de las 40; en 64 bits, nunca con punteros.
- (registros) `this`, un parametro o un puntero en el registro contrario -> alias en tres pasos: `T* p; T*& r = p; r = x;` (ColliAttrManager, GameEventScript, SmallAllocator_8).
- (registros) Fin de rango cruzado con el iterador -> en dos pasos (`T* last = v.mData; last += v.mSize;`) (GameTask vf10), o leer los extremos dos veces, una para la cuenta (Event/Path).
- (registros) Puntero reservado detras de todas las cuentas -> la reserva comparte variable con el tamano (`n = n * sizeof(T); n = (unsigned int)::operator new(n);`) (EventParser, Path, NewCampTask).
- (registros) `__push_front_unk` especializado con los bytes cruzados -> los bytes por una inline por valor (Np131LivingArmor, CrowdManager).
- (registros) Destructor con dos vectores y registros cruzados en uno -> mirar la cuenta del OTRO, el que se destruye antes (Em204BigMulue, TextAnimation).
- (registros) Puntero de una tabla leido en un bucle -> `const T* const& p = tabla[i];` con conversion de tipo: temporal de numero bajo (TutorialTask).
- (registros) Copia de matriz con origen y destino cruzados -> `__MtxCopy(a.m, b.m)` directa, sin `operator=` (Chain).
- (orden) Un `add`, `lwz` o `mr` corrido justo detras de un `bl` -> el resultado por una inline o un local de mas (ChaserNpc).
- (orden) `lwz r0,X; stw r0,X` suelto -> un struct entero asignado sobre si mismo (NewCampTask).
- (pila) `stfs` o huecos en otro orden -> cada operacion por una inline que devuelve por valor y los locales con nombre juntos arriba (Chain, Em316LastLaser). Dos huecos int -> float cruzados = una conversion que nadie lee, antes.
- (estructura) Todo cambia y nada casa en una funcion grande -> es el presupuesto de inline: medir con relleno en el arnes y partir `x = k * f(p = g())` en sentencias (MaterialParser, EnemyQuarkFirst).
- (metodo) `emu.py` distinto con los bytes iguales -> `tools/decomp/emunames.sh`: los estaticos `@LOCAL@`/`@GUARD@`/`@N` van a otra direccion en cada `.o`.
- (enlace) Cadenas de `__allocate` en otro orden -> salen al reves de la definicion o instanciacion: instanciacion explicita arriba, especializacion al final (Event/Manager, NewCampTask).
- (enlace) Copia debil fuera de sitio -> cuerpo dentro de la clase plantilla = detras de su usuaria; fuera = al final; clase normal -> plantilla con `typedef`; funcion corta «debil» entre vecinas -> funcion normal sin `inline`.
- (enlace) Tablas de `.rodata` delante de las cadenas y direccionadas una a una -> son de otro fichero solo de datos (GameTaskTables_unk).
- (enlace) Vtables y RTTI de iostream o locale -> orden inverso al de instanciacion; las pide una funcion que quito el enlazador (TextParser_unk, locale). Objeto de una palabra en la pila = etiqueta pasada por valor (`__tag_unk()`), no una clase con destructor.

## causas11-20261226 (lo que mas cerro o enlazo; todas, por cola, en `docs/formas-causas11.md`: grep ahi)
- (metodo, LO PRIMERO en una grande con todo corrido) `tools/decomp/mwregs/mwx.py`: escribir el orden de reparto del original y corregir UNA variable cada vez; 28 vecinos o menos = 2a vuelta, 29 o mas = primera (NewCampPartsOption vf14, PacketPack 0x804EB934, StrapTask).
- (registros) Subexpresion comun que va detras de los locales con nombre -> local asignado solo dentro de una rama y leido en otra con la misma condicion (GameMessageList).
- (registros) Variable que nada mueve -> escrita por una referencia: `T* p; T*& r = p; r = ..` (SmallAllocator_8, ColliCalc_unk); bandera detras de `&local` -> `T* const& p = &local;` ANTES de su primera asignacion (ControlDamage).
- (registros) Puntero que cae ENTRE los temporales de dos inlines iguales -> nace en una inline de dentro que hace la primera sentencia y lo devuelve; los `@N` van al reves dentro de cada nivel (ColliCalc_unk).
- (registros) FPR de una formula o una posicion -> sin locales: expresion entera, constantes literales por `const float&`, `v.x *= s` en el sitio (ZanGurgFinal, MiniMapTask); inline que DEVUELVE el vector (D3AnimeInstance).
- (registros) Copias de matriz al reves -> primero el `const` de cada puntero de la firma (EffectSystem); productos al reves -> un nivel mas de inline (Model 0x800909B0).
- (registros) Listas vaciadas seguidas -> leer juntos los tamanos de las dos ultimas (Em403WarLion). Fin de una lista cruzado -> `const std::list&` y `const_iterator` (PPDATAU).
- (estructura) `bl` a un constructor que en las vecinas va en linea -> barrer 0..40 `((void)0)` en ESE constructor (SmallAllocator_8). Ceros izados uno a uno, `this` en la pila -> `aligned(4)` en un local, funcion sin IRO (PacketPack 0x804E9360).
- (orden) `li` muerto delante de otro -> la inline prueba el estado dos veces; `b` inalcanzable -> `do { .. break; .. } while (0);` (em005).
- (enlace) Copia `nonnull` de boost::function con funciones detras, dos `@wstringBase0`, o cuatro bytes a cero delante de una constante alineada a 8 en `.sdata2` -> son dos ficheros: corte nuevo (Model, ModelDraw_unk, GameChoiceWindow).
- (enlace) Copia debil delante de su primera usuaria, o constante de un bloque repetido delante de las de su funcion -> ayudante NORMAL (ni `static` ni `inline`) ahi, usada en linea (Model, MiniMapTask).
- (enlace) RTTI de `boost::bind` que «falta» y vtables corridas 8 -> sobra delante el RTTI de otra clase: su cabecera, la primera (ControlDamage).
