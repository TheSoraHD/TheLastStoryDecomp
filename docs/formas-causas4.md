# Formas nuevas de causas4-20261222 (lista completa por cola; lo principal, en docs/formas-sintoma.md)


## Cola K1 (causas4)
- Campo del objeto leido por el puntero de un sub-bloque (`lwz 72(rBloque)` donde damos `lwz 80(rThis)`) y puesto a cero en el constructor antes que sus vecinos -> el campo es del sub-bloque: moverlo a su struct y a su constructor.
- `addi rX, rThis, off` entre los `mr` del prologo -> el primer campo leido por el puntero del bloque y guardado en un local (`int lod = mtx->m48;`).
- Registros del resultado, contador y desplazamiento de una busqueda cruzados (r5-r7) -> la busqueda escrita en la funcion, con el hash en un local antes de `index = -1`.
- `strlen` de una comparacion de `std::string` en el registro mas alto -> inline con `unsigned long n = strlen(name);` y `compare(0, size(), name, n)`; si solo queda la pila al reves, un segundo nivel (`IsName_unk` -> `CompareName_unk`).
- Puntero base y de recorrido de `find(c)` cruzados (r3/r5) -> `find` por una inline de una linea.
- Una plantilla con dos instancias que piden formas distintas -> arnes con las dos en un `.cpp` suelto y barrido del producto de formas; declarar cada local donde se calcula.

## Cola Z (causas4)
- Hueco de conversion entero-float distinto (0x220/0x228, la pareja `xoris; stw; lfd`) sin nada que lo explique -> hay una conversion que el optimizador quita: color de 0xAARRGGBB entero, con el alfa sobrescrito despues (Sequence fn_80541588).
- mwregs pide una interferencia que el asm no ensena -> un puntero o referencia cuyos accesos se pliegan despues del reparto: `T& r = local; r.f();` tras una llamada (Em301LShade vf10).
- Banderas `bool` de una inline que ganan a otro `bool` -> en un struct de banderas, puestas a cero en cadena `t.a = t.b = t.c = false;` (GameTextMessageWindow vf10).
- Dos banderas encadenadas con registros o `li 0` en otro orden -> `bool mode, player; mode = player = false;` (el orden de la cadena decide los dos `li`) (ControlCharge ctor y vf0C).
- Banderas seguidas que ganan a una variable declarada antes -> UN solo `bool ok;` reutilizado en todas las pruebas (TacView vf10).
- Parametro de una inline (`HasVoice_unk(mMessage)`) que gana a sus locales -> pasar el dueno y leer el miembro cada vez (fn_803B6970).
- Global releido tras una prueba de nulo -> la PRUEBA por `T* const& G_unk()` y el uso directo (TacView vf10); si ademas el global va detras del valor comparado -> pasarlo por parametro a la inline de la comparacion (ControlDropDown vf0C).
- `lwz mChara` r3 y `addi` del vector r4 cruzados en `mChara->mPos = v` -> `static inline void SetPos_unk(CharaTask* c, const Vector3& v)` (ControlDropDown, ControlLadder: 8 y 5 sitios de una vez); en restas y sumas, `CharaTask* c = mChara;` o `PosOf_unk(mChara)` (ControlChant).
- Esfera (centro + radio) con el radio cargado antes o en otro FPR -> construirla vacia y asignar `mCenter` y `mRadius` (ControlLadder, SkillEffect).
- Dos bucles con el mismo hueco de pila para su vector -> un solo vector declarado antes; vector con nombre que cae en la zona de temporales -> `GetNormalize()`, `Neg_unk(v)`, producto vectorial por inline (ControlCharge fn_801A4E08, ControlLadder).
- Resultado de `LerpTo_unk` en la zona alta de la pila -> local con nombre (ControlLadder).
- Puntero al modelo recalculado (`addi rX, rObj, 0xB0` dos veces) -> `p->GetModel_unk()->f()` en cada uso, sin local (ControlLadder).
- `float* const& kernel = obj->mArray;` antes de una llamada con argumentos que llaman a `sin`/`cos` (PostFxBloom); la hermana ya casada (`Layer2DBlur`) tenia la forma de los argumentos: buscar primero quien mas llama a la misma funcion.
- Orden de dos constantes en `.sdata2` (`2*pi * rand()/1000`) -> `RandTo_unk(float max)` con la division dentro (ControlDropDown).

## Cola X2 (causas4)
- Parametro que se pasa por direccion a otra inline y se relee de la pila solo cuando es una constante -> `const` en el parametro por valor.
- `li r0, 2; mulli r0, r0, K` (indice constante sin plegar) o `mulli rN, rN, K` de un indice que vale 1 -> el contador empieza en 0, ya se usa en el elemento 0, y sube con `i++`.
- Bool en r0 y lecturas en r3 en una cadena de `&&` (nosotros r5/r0) -> gestor por accesor Y miembro por otro accesor que recibe el gestor (`ModeOf(Config())`); con uno solo no sale.
- `fadds fX, var, cte` donde sale `cte, var` -> la constante por una inline (`DegToRad_unk(150.0f)`).
- Suma y constante cruzadas (f0/f3) alrededor de una llamada a `rand` -> la expresion escrita en su sitio, sin la inline.
- Objeto devuelto por encima de dos vectores -> los vectores dentro de una inline: el que no se lee, parametro por valor; el otro, local.
- Variable reasignada por bloques que gana a los locales anteriores -> un local por bloque, y el recorte por referencia (`Clamp(x)`), no `x = Clamp(..)`.
- `k * a - b` con las dos cargas cruzadas -> las dos por el mismo accesor (o las dos en locales, primero `a`).
- `subf` de una comparacion `!=` con los operandos al reves -> el valor viejo en un local.
- Mascara `1 << i` que va detras del puntero y del elemento -> `unsigned int bit;` declarada tras el puntero y asignada dentro del `if (p != 0)`.
- Puntero base e indice cruzados en un bucle -> `p[i]` con `p` local (ni `*p, p++` ni `m[i]`).
- Prueba con recarga del global (`g != 0 && modo`) -> la segunda lectura por `T* const& Ref()` y la prueba con un solo `return a || b`.
- Ultimo argumento float de `swprintf` cargado antes -> en un local.

## Cola V2 (causas4)
- Segmento de dos vectores = `Segment_unk` en un solo local, no dos `Vector3`.
- Extremos de una capsula: `Vector3 bottom = mPos; Vector3 top = mPos; top.y += h;` y despues los dos miembros (+0,9/+1,2).
- Funcion muy grande que se pasa del presupuesto de inline: operaciones de vectores por componentes (ZanGurgFinal: 35 -> 90).
- Matriz de destino aparte para `PSMTXConcat`.
- Una constante nueva renumera los `@N`: `refmap2.py <unidades>` lo arregla; `precommit.sh --pd` dejo etiquetas sin pareja.

## Cola G (causas4)
- Dos miembros comparados con la carga en un orden y el `cmpw` en el otro -> los dos como parametros por valor de una inline (`IsCameraStable_unk(m7FC, m800, wait)`): se evaluan de derecha a izquierda.
- Producto acumulado (`amp *= scale`) con el FPR cruzado -> repetir `amp * scale`. Carga entre el seno y su resta -> `double s = sin(..);` en local, la otra cuenta en medio y `1.0f - (float)s` despues.
- Gestor global leido otra vez tras una prueba y local en un registro mas bajo -> inline que lee el gestor en un LOCAL y devuelve `p != 0 ? p->mHead : 0`, usada en todas las lecturas.
- Constante float cargada antes que el vector que multiplica -> `float range = 80.0f;` en local, declarado detras del vector.
- Hueco del `fctiwz` del llamador cambiado -> `const T& status = p->mStatus;` (o el cociente en un local) dentro de la inline llamada.
- Stores muertos del `pair<iterator, bool>` de `map::insert` -> el arbol devuelve su par, `map::insert` lo guarda en un local y construye otro con `(r.first, r.second)`; iterador struct.
- `push_back` de punteros con el tamano detras de las constantes -> referencia local al vector (y al elemento) justo antes de la llamada.

## Cola B (causas4)
- Store del cuerpo entre las restauraciones del epilogo (`stw; lwz r31, X(r1); stw`) -> el objeto escrito es `const` y POD: quitar
  constructores de sus miembros y pasar los valores por una inline.
- `lwz rX, 0(rThis)` tras un bucle donde damos `Y(r1)` -> evitar que un bucle anterior sea contado: `const unsigned int& step = 1; n -= step`.
- Uso de la copia guardada de un parametro (`0(r25)`) donde damos `0(r3)`, con un bucle detras -> contador por `unsigned int& c = n;`.
- Bucle de una sola vuelta que el original no deja -> sin bucle (tambien cuenta como bucle contado).

## Cola V3b (causas4)
- Centro y radio de una esfera guardados por separado: el centro por un `Vector3` temporal.
- `Lerp` con `const&` cuando el original relee el valor.
- `mode == 0 || mode == 1 || mode == 8` en una inline `bool` da la prueba con mascara de bits.
- Desplazamiento plegado en la carga: accesor `GetCamera_unk()`.
- Valor calculado antes de la llamada del hash del nombre: inline `SetX(layout, name, i, value)`.
- `T* const&` al layout en cada rama.
- `cmpw` del contador y `add base,offset` en cada vuelta: `int i; i < (int)v.size()` con `v[(unsigned int)i]` directo, no por una inline con `int i` (fn_804DF4B8).

## Cola V3a (causas4)
- Locales de la cola de una funcion (cadena, manejador) DEBAJO de los temporales en la pila -> esa cola en una inline (`LoadTable_unk`): Font_unk fn_8006CABC.
- Dos colores sacados de miembros `GXColor` con copia en la pila -> inline que recibe el `GXColor` por valor y devuelve el color en floats, como argumentos (Actor::fn_80013558, raw 6).
- `lwz` de un campo antes de la prueba de una inline -> declarar ese local antes que el que sale de la inline (DebugInfo fn_8022354C, 97,81 -> 99,56).

## Cola F (causas4)
- Orden de stores y constantes corrido "un nodo" en un bloque grande de asignaciones `obj->a = A(); obj->b = B();` -> barrer cada bloque entre directo, setter `const&` y `*GetX() = X()`: cada forma suma o quita un nodo invisible a la ventana de planificacion (~GameTask).
- Miembro cargado en un temporal sin nombre que debe ir DETRAS de los `@N` (mwregs: `mover vN` entre `@N` y un local) -> accesor con un local que se devuelve (`T* p = c->m; return p;`); el accesor directo, el local en la funcion y el `const&` no lo dan (GameVoice, parche).
- Local de un elemento de lista con registro cruzado en un segundo bucle -> repetir la expresion `v[i].mPtr` sin local (GameVoice fn_803EB4A8, parche).
- Cabecera muy incluida: medir el corrimiento de `@N` en dos unidades de familias distintas (una que copia el struct y otra que no): el operador de copia implicito tambien gasta numeros.

## Cola H (causas4)
- Pila con las parejas de matrices al reves de una en una -> cada paso (rotar, escalar, sumar) un nivel de inline mas, no el bloque entero.
- Vectores de nodos en orden ascendente en la pila -> UNA inline con todos con nombre; el cruce de sus copias -> `SetSphere_unk(s, c, r)` y `SetCapsule_unk(c, a, b, r)`.
- `addi` de dos matrices locales en orden inverso -> `MtxPtr dst = d.m;` antes de `SetIdentity`.
- Copia del objetivo en dos huecos -> parametro `Vector3` por valor y un local en el llamador.
- `lwzx` del elemento detras de una llamada con base y desplazamiento guardados -> `T*& At(T** a, unsigned int i)`.
- Slot del temporal de `boost::bind` por debajo de la `function` -> pasar el `bind` directo a la inline que asigna.
- `y` propia releida y la ajena compartida -> solo la propia por `PosOf_unk(this).y`.

- Struct local por encima de una matriz en la pila -> declararla (sin constructor) ANTES de la matriz y poner todos sus campos a mano despues.
- `addi rX, r1, matriz` guardado y `mr r3, rX` en su segundo uso -> la rotacion en una inline que devuelve `Matrix3x4&` (`BurstRotation_unk`) y pasa como parametro.
- Tamano de un `FixedArray_unk` leido dos veces seguidas (prueba y modulo) -> `empty()` y `size()` en los DOS sitios; en uno solo empeora.
- `push_back` de punteros en un bucle con la capacidad detras de las constantes -> `std::vector<T*>& list = v; T* const& item = p; list.push_back(item);` (con vector local; con miembro no hace nada).

## Cola V4a (causas4)
- Struct de parametros en la pila entre la lista y la matriz -> declararlo al principio del cuerpo del bucle, y sus campos en el orden de las constantes (`mDelay, mAccel, mMaxSpeed, mTime, mTurn`), como en Em101LittleZesya.
- `lwzx rX, rLista, rIndice` donde damos `add; lwz 4(..)` -> `FixedArray_unk` real en vez de cuenta + array (95,41 -> 98,57 con el resto).
- Matrices de los giros en orden inverso -> la inline de giro llamada desde otra de una linea.

## Cola P (causas4)
- Cargas de un parametro puntero que el original adelanta por delante de los stores a `this`, intercaladas con ellos -> `const T*` en
  TODA la cadena (fabrica y constructor inline): con un solo `const` no cambia nada.
- El original relee un parametro por valor tras copiarlo a un miembro -> `const T param` en la definicion (no cambia el nombre).
- `motion` que gana a `this` -> `Motion_unk* const& motion = &chara->mMotion;`.
- `&obj->mPos` guardado en vez de `obj` a traves de una llamada -> accesor que devuelve el puntero, en un local.
- FPR de un local de una rama con un registro de mas o de menos -> declarar los float de la rama juntos y sin valor, y permutar el orden.
- `std::string(const char*)` con ruta, `strlen` y temporal cruzados -> la ruta por un accesor de una linea, sin local.
- Mascara de bit en un bucle con todos los registros cruzados -> quitar el local: `(1 << p) == ((1 << p) & flags)`.
- Puntero de un `new` con 29 vecinos justos -> en el constructor inlinado, un miembro convertido (`(T*)c->m1208`) en un local tipado.
- `main.dol` FAILED con todo al 100 % -> comparar las direcciones de los simbolos del enlace de prueba; -8 en `.rodata` = NUL extra de un formato.
- Metodo: con est 5-20, busqueda en haz sobre 8-10 dimensiones independientes (75 -> 0 en tres pasadas en ControlSwapAttack; a mano
  se quedaba en 75).

## «0 copiado» (cola K2, causas4; antes en mwcc-blockers como sin forma)
- `li rA,0; mr rB,rA` (o `mr rX, rY` del primer predicado) en banderas anidadas -> la inline de DENTRO devuelve `int` con la expresion directa (`inline int Ready(T* t) { return a || (b && c); }`), sin `bool r = false; if (..) r = true;`; la de fuera, `return t != 0 && Ready(t);`. Cerro 6 en atn/DrawHelper. Candidatas: ParseUtil x4, TeamAI fn_805AE5E8, Em101ElderZesya fn_80258A50, Em301LShade fn_802D5D18, BulletPoint vf10, DropItem vf10, FlamingArrow Collect_unk x2, CosEditItemList fn_801D94D0, BattleTask vf14.

## Cola H2 (causas4)
- Palabra de banderas en r3 y las tres `bool` en r5, r6, r7 -> en la inline, `bool free; bool active; bool r; unsigned int flags;` (flags el
  ultimo) y `flags = c->mFlags;` tras los ceros. Mismo sintoma en BattleCharaTask fn_800E7F04, chr/ControlChant vf0C y BattleTask fn_800F8C6C.
- `addi rX, rField, 0x97c` guardado y usado con 0xc y 4 donde damos 0x988 y 0x980 plegados -> mirar la condicion de FUERA: `x == 1 || x == 2`
  cambia el plegado del cuerpo; `(unsigned int)(x - 1) <= 1` da el mismo salto y no lo cambia.
- `lbzu rN, 0x97c(rField)` y los demas campos con desplazamiento pequeno -> `GameCamera*` como base y una inline que recibe
  `GameCameraTarget_unk&` y no toca nada por la camara. EnemyQuarkFirst vf108 tiene el mismo `lbzu` (0x803382F4).
- `li rA, 0; mr rB, rA` con `bne` detras de la ultima bandera -> inline `int` con la expresion y `== 0` en la de fuera (con `!` salen `beq`).
- Dos constantes de una variable (`li 1` / `li 2`) con registro cruzado -> ternario en vez de `if/else` (GreaterDaemonRedMp vf10, parcial).

## Cola V4b (causas4)
- Constructor con un argumento mas en una cabecera muy incluida -> sobrecarga declarada SIN nombres de parametros en la clase y cuerpo `inline` en el `.cpp` que la usa: los `.o` de los otros 15 usuarios de `Layer3D.h` salen identicos.
- Presupuesto de inline al limite (97 -> 45 al anadir una inline mas): mezclar las dos formas; cuatro capas por constructor y la quinta con el `if`.
- `clrlwi x, x, 1` en una plantilla de `wchar_t` donde la de `char` da `srwi x, x, 1` -> `n * sizeof(C) / 2`.

## Cola C (causas4)
- Local que debe ir DETRAS de un parametro de la funcion -> `const T& x = Accesor_unk(obj);` (accesor que devuelve por valor).
- Dos FPR/GPR iguales para el mismo calculo en dos ramas (t en f4 en las dos) -> reutilizar el parametro o la variable: `now -= start;`.
- `li r3, 0` del `bool` despues de cargar el primer valor de un `&&` -> primer valor en un local por accesor y el segundo como `const int& h = obj->m;`.
- `slot`/id que pierde frente a una inline -> accesor con un local que se devuelve (`IntL_unk`).
- `lwz 8(r3); addi r3, r3, 8` donde damos `lwzu` -> la prueba del puntero por un accesor del objeto.
- Bloque con `p = m; b = p; ... p + n` cruzado -> sin local: volver a escribir el miembro.
- Excepcion en la pila con `4(rX)` donde el original tiene `Y(r31)` -> el texto en una clase propia con el `strcpy` dentro.
- Accion de limpieza de mas en `extab` alrededor de `strcpy`/`strlen` -> `__attribute__((nothrow))` (`throw()` no la quita).
- Cadena que en el original esta fuera de `@stringBase0` y delante de los RTTI -> es el pool de OTRA unidad: partir el split.
- Orden del pool en clases plantilla -> orden de DECLARACION de las virtuales y destructor fuera de la clase; el orden de las definiciones no cuenta.
- SDK con solo registros -> permutar primero las declaraciones de la inline llamada, no solo las de la funcion.

## Cola K2 (causas4)
- Bandera `li r, 0` copiada de otra con `mr` -> ver **0 copiado**.
- Reserva mayor que el objeto en la pila -> la funcion de reserva redondea; quitar el miembro inventado.
- Puntero `&a[i]` que debe ganar a los locales -> llamada a una inline con `&a[i]` y el resto con `a[i]`, o declarar arriba, por delante de el,
  las variables que lo acompanan en el bucle (`row`, `col`): cuentan como vecinos vivos y lo mandan a la primera vuelta.
- Matriz de giro con `addi` del destino antes que el de la matriz -> la inline de los giros devuelve `Matrix3x4&` y se usa en el `PSMTXConcat`.
- Cuenta de un bucle de busqueda antes que el `mulli` del desplazamiento -> el bucle y su `if` final en una inline con la cuenta en un local.
- `addi p; stfs; addi i` al reves con todo lo demas igual -> una variable mas o menos en la funcion (un valor repetido, a un local).
- Constante izada (`lfs` antes de una llamada) que ademas va al final de `.sdata2` -> `static const float` pasado por `const float&`.
- Puntero calculado (`m = mtx[idx]`) que debe ganar a los contadores del bucle -> la inline recibe la base y el indice y lo calcula en un local suyo;
  si recibe el puntero ya calculado no cambia nada.
- Direccion de una lista izada en un registro bajo -> puntero declarado arriba y asignado tras crear la lista.
- `lis; addi`/`lwz` del buscador inlinado con el identificador detras del desplazamiento -> el gestor por un accesor, sin locales.
