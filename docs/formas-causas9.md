# Formas de causas9-20261225, por cola (sintoma -> forma)

Lo que mas cerro, en la ultima seccion de `docs/formas-sintoma.md`. Detalle de cada funcion en `docs/causas9-20261225-q<cola>.md`.

## P (principal)
- Copias debiles de plantillas en otro orden -> mover la declaracion (o la adelantada) de la clase: la declarada despues sale primero; dentro de la clase, por orden de miembros; una inline no plantilla sale detras del miembro que la llama aunque ese miembro solo exista en linea (MSL iostream)
- Un byte distinto en `extab` -> una llamada que en el original no lanza: `throw()` o `nothrow` en su declaracion (`ios_base::getloc`)
- `.bss` con 12 bytes de mas por objeto y sin referencias -> objetos `static` con destructor en una funcion que quito el enlazador (MSL iostream)

## G (tarea del juego, dibujo, mapa)
- Constructor grande con est 3-4 de un `addi` corrido y, al poner el nivel de constructor que falta, 437 (todo fuera de linea) -> es el presupuesto: quitar asertos vacios de la inline comun (ResHandle 38 -> 36) y barrer (NewTitleTask ctor)
- Stores/cargas de un bloque de asignaciones `rs->X = X()` corridos una instruccion -> meter la sentencia ANTERIOR (`m054.mEnabled = 1`) dentro de la misma inline y pasarle el global directo; barrer directo / `*GetX() =` / setter por bloque (MapTask fn_8049ED90)
- Destructores debiles al final de la unidad en orden inverso al original (y las vtables bien) -> quitar los `virtual ~X() {}` escritos: con el implicito salen en orden de declaracion. Vtable de la clase contenedora la PRIMERA de .data -> las clases anidadas estan definidas DENTRO de ella (DrawHelper)
- Orden de reparto a voluntad: declarar todos los locales arriba sin valor y en el orden que pide `LAX=1 ORD=1 mwregs.py` (el primero, mas prioridad), y dejar el resto a `tools/decomp/gx.py` (M.climb: muchas copias por compilacion y permutaciones de sentencias)
- Enlazar, copia debil de un accesor inline que sale mucho mas tarde que en el original aunque su usuaria este bien -> su DEFINICION (`inline X Clase::GetY() {..}`) esta mas abajo que la primera usuaria: subirla delante; si no la usa nadie antes, usar el accesor en la funcion anterior a su sitio (`m263C` -> `GetMessageWindow_unk()`), que da el mismo codigo (GameTask, cinco grupos)
- `nonnull` de boost::function detras del destructor vacio de la clase -> ese destructor es el implicito (GamePauseTask)

## E2 (gestor y secuencias de los eventos)
- palabra larga de `std::string` y vtable cruzadas en una copia inlinada -> la prueba por un metodo `bool` que lee el campo de bits (parche)
- contador de un `__shrink_unk` que debe ir detras de los locales del elemento destruido -> el bucle en una inline aparte con la cuenta copiada a un local
- dos `clear()` seguidos con los dos `lwz` antes de restar -> el tamano leido en dos locales (`n = mSize; size = mSize; size -= n; mSize = size;`)
- `subfic; addi; or; srwi.` (`x != -1` materializado) donde damos `cmpwi` -> la expresion entera en el `return` de la inline, sin local
- copia debil detras de otra que tiene que ir delante -> instanciacion explicita al final del `.cpp` (al principio la pone la primera de todas y renumera)
- constructor con un nodo de mas al cambiar un tipo comun -> quitar uno de los grupos inferidos de miembros

## R (materiales, luces, sombras y escena)
- temporal de `x * 3 + K` un registro mas alto que en el original (un `li rN` de argumento planificado antes) -> guardar el `int` que devuelve una inline de varios `return` en `unsigned int` o un enum (GraphicsDevice x4)
- `li r7,0` de un argumento `unsigned char` planificado el primero -> la constante en un local `unsigned char n = 0;`
- `lwz r0,global; slwi r4; add r4,r0,r4` con el global antes de la prueba de nulo -> struct de un campo pasado a la inline por `T* const&`
- global de gestor que va detras de la bandera de una inline -> `const Camera_unk& view = instance_->mCamera;` y cada uso por una inline
- suma de enteros reasociada en otro orden -> `(int)(unsigned int)x` en un termino
- referencia al elemento de un bucle que va detras del contador y del desplazamiento -> `const T& src = At_unk(o, i);`
- `insert` de un elemento POD en `std::vector` -> la especializacion de game/ShopIdentify, con la segunda copia en su inline
- constructor vacio en una cabecera sin renumerar -> solo declararlo y `inline X::X() {}` en el unico `.cpp` que lo usa
- ENLAZAR: constructor debil del elemento de `SimpleArray` delante de otras plantillas -> `Resize_unk` especializado `inline`
- Un solo store o carga corrido entre stores a un objeto y a globales, que ninguna forma mueve -> esos globales son `static` locales de la funcion (fn_80074EC8, fn_800BFCB4).
- Todo en linea en el original y todo fuera de linea en el nuestro al arreglar una pieza -> faltan sentencias propias, no sobran niveles (ctor de RenderManager).
- `li rX,0` aparte para los ultimos campos de una struct por valor -> el parametro es del tipo derivado con constructor (idem).
- Constantes en otro orden en `.sdata2` -> ayudante delante que devuelve la constante, o `float a, b; b = K1; a = K2;` (fn_800BDBC8).
- Destino de un bucle doble entre los locales con nombre -> puntero con nombre que avanza (vf20).
- Tres colores iguales copiados campo a campo y el bloque anterior corrido un nodo -> `for` de 3 sobre el array (ctor de Material).
- Camara desde una caja: el limite negado en un local antes de los stores, esquinas por una inline con `const float&` (fn_800B7090, parcial).

## N (enemigos)
- Misma lectura usada dos veces en un registro cruzado, y mwregs pide pasarla de las ultimas a las primeras -> el local de otro tipo entero (`unsigned long cap = v->capacity();`) o un accesor `const unsigned int&` (vector<float>::resize 0x8032BE88).
- `li rA, 0` / `addi rB, rThis, 8` cruzados en el buffer de `push_back` -> el asignador por una inline que recibe el vector por referencia (vector<Vector3>::push_back 0x8032AC1C).
- Varias variables que valen lo mismo y MWCC hace una operacion y `fmr` donde el original la repite -> la ultima cuenta escrita en la funcion, no devuelta por la inline (LastCocoonImago fn_8045CB24).
- Constante int -> float de `.rodata` DELANTE de una tabla `static const` (en el original, detras) -> la tabla va definida antes de la primera funcion que convierte un entero (enlaza LastCocoonImago).
- Copias debiles de virtuales cortas detras de la ultima funcion -> todas en linea en la clase, declaradas en orden inverso (destructor el primero) (enlaza LastCocoonImago).
- `addi r3, rThis, off` de un miembro con constructor planificado antes que el `stw` de la vtable -> faltan nodos que el compilador elimina: miembros puestos a cero dos veces (constructor y `Clear`) (Em403WarLion constructor; parcial).
- Bloque final de banderas con cargas y `stw` en otro orden (solo planificacion) -> una de las palabras partida en dos sentencias con la escritura de otra en medio (Em316LastLaser vf0C).
- `addi rX, r1, off` de un objeto temporal guardado en un registro, y nosotros lo recalculamos en cada llamada de su constructor -> el constructor con `T* self = this;` (EnvSeBase vf1C).
- `addi rX, rX, 4` del puntero al elemento en `insert` donde sale `addi rX, r5, 4` -> iterador de clase devuelto por valor por una inline (Em316LaserSphere).
- Especializacion de un miembro de `std::vector` que el original no mete en linea -> declarada arriba y definida sin `inline` en su sitio.
- Copias debiles en otro orden (`linktest` con bytes, todo al 100 %) -> llamadas anidadas `f(g())`: nombran `f` antes que `g`; con un local, al reves. Si entonces se cruzan los huecos de pila, el parametro es `const T&` y todos los colores son temporales (Em316LaserSphere vf10).
- Constante de `.sdata2` que el original tiene antes que las de las funciones vecinas -> una funcion normal delante que la usa, metida en linea despues (Em316LaserSphere `StepRate_unk`).

## C (menus, objetos, tiendas)
- `addis rX,rThis,2` compartido entre el fin del bucle de un array miembro y lo que sigue, y en el original recalculado -> el fin del bucle en un LOCAL asignado (`T* p; T* end; p = m; end = m + N; do {} while (p < end)`) dentro del constructor del array; con `p < m + N` (o el array del compilador) se comparte (ShopBase ctor)
- fin de un bucle y contadores con el registro mas bajo, detras de todos los `@N` y de los desplazamientos -> struct de un campo para cada uno (ShopBase ctor)
- `@wstringBase0`/`@stringBase0` 4 bytes antes que en el nuestro -> MWCC lo alinea a 8 solo si su tamano es multiplo de 8: falta (o sobra) una cadena de una funcion quitada (ShopBase, enlazada)
- constructor con bucles inlinados que calculan el fin una o dos veces (`cmplw` repetido tras `mtctr`), distinto en objetos del mismo tipo -> no es el objeto: depende de cuantas variables tiene la funcion ENTERA. Quitar sentencias del cuerpo hasta que salga el patron y buscar ahi una variable menos (un nivel de inline de menos: `Create(this, Path_unk(".."))` en vez de `CreateLayout_unk(this, "..")`) (ShopUpGrade ctor)
- cero de un miembro cargado al principio y guardado despues de otra sentencia (`li r4,0` en el prologo; el nuestro `li r0,0` tarde) -> struct de un campo con inicializador `= {0}` antes de esa sentencia (la asignacion `z.n = 0` no vale) (ShopUpGrade fn_8058DB10)
- ENLAZAR: operadores de un iterador emitidos en dos grupos (comparaciones y swap ANTES de las plantillas del sort, y resta/suma/constructor/`*`/`++` DETRAS) -> el iterador es una plantilla de clase y las comparaciones, plantillas de funcion libres; el constructor sale tras `operator+` si este devuelve el iterador (ShopUpGrade)
- constantes (0, -1, 1, `lis`) izadas a registros salvados al entrar en un `if` y usadas en todo el bloque -> bucle de UNA vuelta alrededor del bloque, con el `return` FUERA (dentro se deshace antes de izar) (ItemManager fn_80444020, 24/154 -> 0/22)
- puntero global que debe ir detras de otro global leido en una inline -> asignarlo dentro de la condicion: `(inv = G) != 0 ? inv->f() : 0` con `inv` declarado antes (ItemManager fn_80444020)
- `add base, this, i*64; addis; addi` (this + indice antes que el desplazamiento del miembro) -> el elemento del array tiene un array de verdad (`a[p].mIds[k]`); con `(&a[p].x)[k]` o un cast, nunca (Inventory ctor)
- bucle desenrollado `a[i] = i` con la ultima constante en r0 -> contador `short` (Inventory ctor)

## A (multijugador)
- `linktest.py` no termina y el `.o` tiene `lbl_` de 4 bytes a cero en `.sdata` sin definir -> son los "" de inlines (`@STRING@funcion`): escribirlos en la inline; orden inverso al de definicion.
- `__declspec(noinline) inline` en las copias debiles de una funcion enorme -> quitarlos todos de golpe: la funcion ya pasa del presupuesto, y entonces se pueden usar en otras (orden de las copias).
- Array local de una funcion el PRIMERO de `.rodata` -> esta en una inline definida al principio; si la pila sale al reves, dos niveles.
- Orden de las cadenas RTTI -> orden de DEFINICION de las clases (inverso), no el de las declaraciones adelantadas; mirar que cabecera incluye a otra.
- Nombre de una clase sin vtable propia en el `.o` -> su destructor es inline en la cabecera: la copia debil deja el nombre.
- Cadenas sueltas en `.rodata` que nadie usa -> punteros globales no `static` que quito el enlazador (con `static` MWCC quita tambien la cadena).
- Copias debiles: detras de la funcion van las normales (y lo que usa cada una) y despues los miembros de plantilla; en un `for`, el cuerpo antes que la condicion.
- Copia debil de un destructor implicito que sale antes de su sitio -> declararlo en la clase y definirlo `inline` en el `.cpp` detras de la funcion que lo precede.
- Miembros puestos a valor antes que un `memset` de un miembro anterior -> todos en un struct con su propio constructor (lista + memset en el cuerpo) (0x804D0328, est 51 -> 28).
- `cntlzw; srwi; cntlzw; srwi; stb` -> `m = (x == 0 ? 1 : 0) == 0` por una inline con parametro `int`, y el miembro `bool` (0x804D0328).

## B (combate)
- mascaras de `CanAct_unk` en r0 y banderas en r5, al reves que el original -> metodo real `t->CanAct_unk()` (no una copia `static`) con una copia de Vector3 en la misma funcion, y el objeto por `T* const& t`
- palabra de banderas en r3 y campos probados en r0, al reves que el original -> TODAS las pruebas de esa palabra y de los campos de la cadena por accesores `bool`
- `psq_st; stfs` al devolver un `Vector3` miembro -> virtual `const` en toda la jerarquia
- copia debil de una virtual propia detras de las de la base -> `inline` en su `.cpp`
- constantes y bases izadas de un bucle que ganan a los locales -> a las variables con 29 vecinos les sobra uno o dos: prueba de campo por una inline (`lwz; rlwinm` pasan a `@N` bajos), color con `if` y no con ternario; `mwregs/lv2.py` da la cuenta
- `li j,0; lwz n; cmpwi n,0; ble; b cond` antes de un `for` -> `j = 0; if (n > 0) for (; j < n; j++)`
- cuenta de un contenedor releida en una busqueda inlinada -> el dueno por `const T&`
- dos cargas de miembro r3/r4 cruzadas con la direccion de un temporal -> la misma inline `f(T* const&)` en los dos bloques iguales, no solo en el que falla
- todos los registros salvados rotados un puesto y un `lbz` + `cmpwi` al principio -> el accesor del byte devuelve `signed char`: no hay `extsb`, pero el `cmpwi` se planifica detras de la copia del tercer parametro
- ordenacion escrita a mano con los registros cruzados -> `MslSort_unk` con iterador de clase y comparador por referencia
- posicion copiada con un vecino de menos -> el accesor devuelve `Vector3` por valor
- copias debiles fuera de sitio al enlazar -> destructor implicito en vez de escrito vacio, e `inline` definida detras de la funcion que la precede en el `.dol`

## E1 (guiones y acciones de los eventos)
- Destructor con `vector<string>` y objetos de otros miembros corridos -> `__shrink_unk` de `string` con tamano y datos en locales (0x80394320).
- Valor pasado a un parametro `int` que debe ir detras de los temporales de inline -> local `unsigned int` (0x80394320).
- Bucle con `mtctr` donde el original relee la cuenta -> alias `const int& ev = event;` a un local del cuerpo (0x80395848).
- Puntero de antes de un bucle que va detras de las constantes izadas y delante de los `@N` -> alias a un local y copia (0x80395848).
- Busqueda en un map con encontrado/nodo/clave cruzados -> `const&` de clave y, en orden, nodo, `int id = key`, encontrado (0x80395848).
- Valor de una inline cruzado con el resultado de la busqueda -> escribir la prueba en el bucle, sin inline (0x80395848).
- Literal y longitud cruzados en `s == "..."` -> `strlen` en `unsigned int` dentro de `char_traits::length` (0x8055F68C).
- ENLAZAR: todas las vtables, RTTI y cadenas de `.data`/`.rodata` al reves -> invertir el orden de las clases en su cabecera (ActionEffectPlay).

## O (gimmicks, mapas y tablas)
- `n` y `first` cruzados en un `__push_front_unk` de memcpy/memset (mwregs: el local `n`, `@89xx`, tiene que ir ENTRE dos subexpresiones comunes `@114xx`) -> `n` sin local: la expresion repetida (o una inline `Num_unk(first, last)`) en las cuatro sentencias; MWCC la hace subexpresion comun detras de `first` (vector<GimmickLocSwing_unk>::push_back 0x80499080, 0/9 -> 0/0 tras ~230 formas; con struct, const, int o alias no se mueve)
- Cajas (AABB_unk): bucle que lee el objeto entero (`v.mData[i]->..`) en cada uso y `frsp`/copias repetidas -> UNA `local` con `local.mMin = X->GetMin_unk(); local.mMax = X->GetMax_unk(); local = f(local, m);`, sin locales; y la caja vacia inicial escrita en la funcion, no por la inline de la base (MapPartsLocatorSet vf24, 62/149 -> 0/0, enlazada)
- ENLAZAR: copia debil de una inline libre que en el original sale detras de TODAS las inlines normales -> es una plantilla de funcion (`std::make_pair`); y una que sale entre dos `push_back` (miembros de plantillas de clase) -> es miembro de una plantilla de clase (en el `.cpp`, `template <class C> struct X { static void f(C&, int); }`, sin tocar la cabecera) (MapPartsGimmickLoc, enlazada)
- `li rN,0` del tamano nuevo del buffer cargado ANTES de los tres intercambios de `__swap_out_unk` y sin `stw` de mas -> `struct { size_type n; } cleared = {0};` antes de los `__vec_swap_unk` y `buf.mSize = cleared.n;` al final (vector<static_string<32>>::push_back 0x800422D4, 2/10 -> 0/0)
- Tres `stfs` muertos de un vector que nadie lee en huecos de TRES objetos (x en uno, y en +4 de otro, z en +8 de otro) -> UN `Vector3 rot;` con nombre y sus tres campos asignados (MWCC da a cada campo su copia); los FPR, por `float zero = 0.0f; float yaw = cam->rot.y;` en ese orden y `rot.x = zero; rot.y = yaw; rot.z = zero;` (DropItem vf14 0x8040A32C, 9/129 -> 0/0, enlazada; Lemon 0x80416268 tiene el mismo dibujo)
- `PSVECMag` de una diferencia con el vector DEBAJO de los que tienen nombre -> `Dist_unk(a, b)` con el vector dentro; `lwz` de la palabra de banderas repetido tras la prueba (`addi r3` en medio) -> la prueba por una inline `bool` (DropItem vf14)
- Direcciones de vectores locales (`addi rX,r1,N`) sacadas de un bucle en otro ORDEN (las de la primera sentencia del cuerpo salen las ultimas) -> el bucle es `while (n <= 1)` con `n` conocido, no `do {} while`: MWCC quita la primera prueba pero saca las direcciones en el orden del texto (Lemon fn_80416268). Que registro toca a cada una: destino antes que origen con `VecAssign_unk(d, a - b)`, origen antes con `d = a - b`; barrerlo en CADA copia mirando el mapa hueco:registro (Lemon, 0/8 -> 0/0)
- Bloque largo con las MISMAS instrucciones desordenadas y el `li rN,0` de un constructor en un registro volatil alto (r10) donde damos r0 -> el cero del constructor es UN local (`int zero = 0; m34 = (void*)zero; m38 = ..zero;`), no cuatro ceros literales (atn::ColliResult_unk en Lemon fn_80415F6C 0x80415F6C, 32/83 -> 0/0 junto con segmento vacio + asignado y las inlines `Neg_unk`/`Scale_unk`)
- `~X` con un bucle `delete v[i]` (contador y desplazamiento en r29/r28 por r28/r27) y ademas un `vector<string>` miembro -> las dos cosas a la vez: el bucle escrito en el destructor (no en un metodo inline) y `__vec_storage_unk<string>::__shrink_unk` con el tamano en un local (`size = mSize; p = mData + size; n = size - newSize;`): la cuenta del `vector<string>` abre r27 antes (CharaPathMove 0x8043D6F4, 0/6 -> 0/0, enlazada). REGLA: el reparto usa el registro salvado YA ABIERTO mas bajo; si el original usa uno mas bajo que el nuestro, otra variable de OTRO bloque lo abrio antes
- Un producto (`player * 32`) que el original recalcula en el bucle interior: la prueba anterior y el bucle en UNA inline con el factor por valor (PlayerParam_unk).
- El resultado de una llamada en un registro anterior al de los locales: `const int&` como parametro de una inline, ligado a la llamada (PlayerParam_unk).
- Un contador o puntero de bucle numerado detras de los temporales: local de la funcion exterior, recibido por referencia por la inline (PlayerParam_unk).
- Copias de `Vector3` con `stfs; psq_st` en otro orden: quitar `const` al parametro puntero (Ocean, sin cerrar).
- Formas de Bat: ver «Segundo tramo».

## T (efectos, textos, ficheros)
- `lis rX; addi rX, rX` izado en un registro salvado donde damos `lis r4; addi rX, r4` -> la variable copiada justo antes del bucle sale de una inline que devuelve el iterador por valor (Xsca 0x805BD4B8).
- Contador de bucle que mwregs pide delante de los `@N` -> `struct { u32 i; } index;` junto al bucle (THPPlayer 0x805B6120).
- Contador y desplazamiento de un bucle cruzados -> el bucle entero en una inline con el objeto como parametro (EffectSystem 0x8022B850).
- Dos inlinados del mismo metodo de `vector` que piden registros distintos -> especializarlo para uno y que el otro llame al general por `__resize_unk` desde una inline (EffectSystem 0x8022B850 y 0x8022BEAC).
- Palabra releida tras probar un bit -> la prueba por `const unsigned int&` (EffectSystem 0x8022DA70, parcial).
- `beq X; beq X`, `b; b` muerto y campos releidos -> sin IRO: basta `aligned(4)` en un local (XsfParser 0x805BF660).
- Bloques seguidos que no se mezclan tras un bucle desenrollado -> `if (i != N) return 0;` detras del bucle da la frontera (THPPlayer 0x805B602C, parcial: deja dos `b`).
- Swap con `stwbrx` y registros corridos -> resultado del intercambio en un local declarado el ultimo, sin IRO (XsfParser 0x805BEB54).
- Miembros de plantilla con cuerpo en la clase que en el original salen al final -> definirlos fuera y declararlos en el orden de sus copias (XsfParser, enlazada).
- Un objeto de 2 bytes en `.sdata2` y las constantes siguientes alineadas a 8 -> son dos ficheros (FileUtil / DebugMessages).
- Indice de MWCC que debe ir el ultimo -> indice a mano con `(unsigned int)i` y locales declarados sin valor en el orden del reparto (FileUtil 0x8006945C).
- Variable con 27 vecinos vivos (`lv2.py`) que tiene que pasar de 29 -> quitar locales de las inlines del bucle, o declarar antes los que viven a la vez (TextParser 0x800E114C y 0x800E2064).
- Lecturas de `mCap` que el original no une -> `std::vector<T>& list = v; list.push_back(x);` (D2A_MessageTable 0x801F36C8).
- Base e indice por inlines con local y mascara por una sin local (EffectSystem 0x8022DA70).

## M (modelos, fuentes y colisiones)
- `cntlzw; srwi.` de un `!x`/`x == 0` devuelto por una inline (`empty()`) donde damos `cmpwi; bne`, con el resto igual -> NO es falta de IRO: la inline devuelve un LOCAL CON NOMBRE (`bool empty = f.empty(); return empty;`), que IRO_DeadStore no borra en la primera pasada. Prueba barata: `#pragma opt_dead_assignments off` en un .cpp suelto (nunca en el fuente): si est cae a 0, es eso. (BoneCalc_unk 0x8009A5CC y 0x8009ADA4, enlazada; las dos llevaban >100 formas y la pista de `aligned` era falsa)
- Puntero elegido con `if/else` (elemento o 0) en un registro alto, entre las direcciones izadas -> lo devuelve una inline (`FindEdit_unk(this, index)`) (BoneCalc 0x8009ADA4, raw 126 -> 33)
- Matriz/vectores locales: el orden de la pila es el de declaracion (el primero, arriba); dos registros cruzados (nodo/indice) -> declarar uno sin valor antes del otro (BoneCalc)
- Un solo temporal por debajo de TODO en la pila (tambien de los locales de una inline) y mwregs «cruzados» solo en los `addi rN, r1, X` -> no hay inline: el codigo de la inline va escrito en la funcion con locales con nombre, y el otro temporal tambien con nombre (ColliTest_unk 0x80051684, 0/62 -> 0/0 tras ~90 formas de meter y sacar inlines)
- `tools/decomp/pragscan.py <unidad> <simbolos>` (rama agent-M): compila con cada pragma de optimizacion on/off y dice que pase del compilador se comporta distinto en el original. Solo diagnostico, 1-4 min por unidad
- Dos `if (prueba) d = K;` iguales y un float (o entero) de la segunda en un registro de temporal (f27 y no f31), con los FPR de las restas anteriores corridos -> inline con el valor POR VALOR y reasignado dentro (`Clip(float d, const V& a, const V& b) { if (Dot(a, b) > 0) d = K; return d; }`), en los DOS sitios y con las restas escritas en la llamada; en un solo sitio, o con `return K; return d;`, no sale (ColliTest 0x80050E18, 4/55 -> 0/0)
- ENLAZAR: constante de .sdata2 delante de la de una funcion que no la carga -> ayudante normal `bool IsZeroF(float f) { if (Abs(f) < K) { return true; } return false; }` definido delante y usado por las de despues; con `return Abs(f) < K;` las usuarias bajan (ColliTest_unk, enlazada)
- `orc; srwi; subf; srwi.; bne` de `x >= K` sin signo -> la comparacion la devuelve una inline `int` y se prueba con `== 0` (`IsFull_unk(rm) == 0`); con `!f()` da `xori; cntlzw; slw` (ModelDraw 0x8009D58C)
- Par de `stw` a un temporal que ya nadie lee antes de un push_back -> el struct no tiene ningun constructor: agregado `T key = {a, b};` (los que tienen constructor los trocea IRO). Copia `lwz;stw` de uno en uno en vez de por pares -> al struct miembro le falta `T() {}` (ModelDraw)
- Dos cargas de argumentos con r9/r10 cruzados al construir un struct grande -> dos parametros del constructor en otro orden (ModelDraw: `Mtx*` antes que `Scene*`)
- Banderas y punteros de un bloque con registros girados -> todos declarados sin valor arriba y barrer los ordenes de DECLARACION y de ASIGNACION por separado, con la lectura repetida (`mask`) tambien en un local asignado el ultimo (ModelDraw 0x8009D58C, 23/236 -> 0/0 en 6 pasos)
- Conversiones int -> float seguidas con los huecos de pila (744/752) que no alternan -> falta una conversion ESCRITA que nadie lee en ese punto; y el puntero que se calcula con los mismos indices (`curTex = &m[a][b][c]`) va ANTES de las conversiones (Font_unk 0x8006D7B0, est 29 -> 0, parcial)
- Cargas de un vertice al FIFO con f0/f3 cruzados en todo el bucle y temporales de vector muy abajo en la pila -> vertice entero por una inline `V(const Vertex& v)` y el vector construido en la LLAMADA (`TextPos(m, Vector3(x, y, 0.0f))`), no dentro de la inline (Font_unk 0x8006D7B0, raw 548 -> 248 -> 66; parcial, 0/66)

## S (SDK, red y MSL)
- Copia de UN parametro (`mr rX, r7`) delante de las de los demas en el prologo -> ese parametro se copia a un local que se vuelve a asignar mas abajo en otro bloque (`T* sp = p; .. if (..) { sp = p; ..`): MWCC adelanta la copia que tiene detras otra copia del mismo valor, que luego quita (KPADMpls fn_8065AA80, 0/3 -> 0/0 tras ~90 formas)
- `subf` y `subi; clrlwi` de dos indices en orden inverso al fuente con `(u8)(..)` -> `& 0xFF` en las dos (KPADMpls fn_80659DF0)
- Struct pasado por puntero que se copia a trozos (12, 12, 36) en vez de en bloque -> el parametro es un PUNTERO a un local relleno miembro a miembro, no un valor (fn_80659DF0)
- Funcion con mas de 18 variables vivas en todo el cuerpo: `mwregs/simp.py` ensena el atasco; las que en el original van DESPUES de los parametros (v, c, uwp) se declaran las PRIMERAS, sin ternario (`p = c ? a : b` crea un `@N`: usar if/else) (fn_80659DF0, 0/263 -> 0/6)
- ENLAZAR (C, `-ipa file`): constantes de `.sdata2` en otro orden -> una `static` que siempre entra en linea no reserva las suyas donde esta escrita; sin `static` si (el enlazador la quita)
- Global en el registro mas bajo y el campo leido de el en otro (r3/r5, nosotros r7/r3), y mas pares cruzados repartidos por toda la funcion -> faltan valores de inline: leer un global por un accesor en casi TODOS los usos (aqui 6 de 7; con 5 no cambia nada) (DWCi_LanConnectAttemptCallback, 2/30 -> 0/0)
- `mid` de una busqueda binaria inline con el registro mas bajo de prioridad (detras de `first`, `n`, `half` y la clave) -> sin variable: la comparacion y el avance por ayudantes, `if (__less(*__next(first, half), c)) { first = __next(first, half) + 1;` (ctype<wchar_t>::do_is/do_toupper/do_tolower, 0/11 -> 0/0 tras ~50 formas)
- Clave de esa busqueda cargada una vez fuera del bucle y con registro bajo -> se compara con el OBJETO entero (`less(const E& a, const E& b)`), no con una referencia al campo (range_map::insert)
- `addi rPos` antes que `mr r3, this` en una llamada `v.insert(i, x)` -> la posicion pasa por un iterador (struct con el puntero) con otra `insert` dentro (range_map::insert x2, est 10 -> 0/0)
- `subf; srwi; mtctr; cmplw; bge` (cuenta ANTES de la unica guarda) donde damos dos guardas -> el bucle tiene dos salidas: `int more = 1; for (; p < e && more; ++p)` (do_toupper/do_tolower/do_is de rango, tras ~90 formas naturales)
- SDK/red en C: recursion metida en linea en la que `v[last + 1]` sale `(v + last*4)[1]` y nosotros recalculamos `(last + 1) * 4` -> todos los indices y parametros `s32` (`long`), tambien los de la ayudante de intercambio; con `int` ninguna de ~400 formas (DWCi_LanQuickSort 0x806A97B0, 193/209 -> 0/0; arrastra fn_806A8290)
- Locales de un `case` detras de los de una recursion en linea -> el bucle y la llamada en una `static` aparte; el que queda delante de las subexpresiones comunes, por un accesor sin local (`GetNumPlayers()`), y el miembro leido una vez sin local (fn_806A8290, 2/218 -> 0/0, enlazada)
- `li r0,0; stb r0,N(r1)` sueltos en un `resize`/`insert` de vector -> etiqueta vacia pasada por valor: `f(n) { f(n, tag()); }` en CADA paso. El mapa de huecos dice los niveles: con cada nivel de inline se invierte el orden (locales y luego hijos / hijos al reves y luego locales) (__locale_imp::replace 0x806920C0, 95/472 -> 0/0)
- Capacidad leida una vez en una prueba y con registro bajo -> `const size_t* cap = &this->cap_;` y `*cap` en la prueba (__insert_one_unk de MSL, 0/7 -> 0/0). Resultado que se reparte demasiado pronto -> devolverlo por `size_t& r` (replace, 0/10 -> 0/0)
- Iterador `p` detras de los punteros de otro iterador -> `iterator last = ..; iterator& p = last;` (__round_unk 0x80693AB8, 8/26 -> 0/0 tras ~120 formas)
- Texto y longitud cruzados en `string(const char*)` de MSL -> `Traits::length(s)` y no `strlen(s)` en el constructor (locale::__global, 0/12 -> 0/0)
