<div align="right">
<img width="32px" src="img/algo2.svg">
</div>

# TDA LISTA/PILA/COLA

- Para compilar:

```bash
make compilar
```

- Para ejecutar:

```bash
./main
```

- Para ejecutar con valgrind:
```bash
make correr-main
```
---
##  Lista

Para implementar la lista, al ser simplemente enlazada, use en su estructura un puntero al primer nodo (se inicializa en NULL), un puntero al ultimo nodo (se inicializa en NULL) y la cantidad de nodos. La estructura nodo esta compuesta por un puntero generico que permite almacener datos de cualquier tipo, y un puntero al siguiente nodo.

###  Funcionalidades

`lista_crear`: Reserva memoria para una lista vacia y la devuelve. La complejidad es O(1).

<div align="center">
<img width="70%" src="img/lista_en_memoria.png">
</div>

`lista_cantidad`: Devuelve el campo cantidad_elementos de la estructura lista_t, entonces, esta funcion es O(1).

`lista_vacia`: Esta funcion solo utiliza la funcion `lista_cantidad`, por lo tanto tiene la misma complejidad, O(1).

`lista_agregar`: Aprovechando el puntero al ultimo nodo, lo unico que tiene que hacer esta funcion es acceder al mismo y asignarle como siguiente nodo el que se va a agregar, por lo que su complejidad es O(1). Si la lista esta vacia, agregar un elemento se veria asi:


<div align="center">
<img width="70%" src="img/lista_agregar.png">
</div>

Y agregar otro elemento se ve de la siguiente forma:

<div align="center">
<img width="70%" src="img/lista_agregar2.png">
</div>

`lista_insertar`: Reserva memoria para el nodo a insertar, lo inserta en la posicion indicada y devuelve el elemento que se inserta. La forma de insertar el elemento cambia dependiendo de la posicion, si es en la posicion 0, el puntero al siguiente nodo del nodo a insertar apunta al primer nodo de la lista, y luego, el puntero al primer nodo de la lista pasa al nuevo nodo.  
Si la posicion es diferente de 0, por ejemplo, en la posicion 1, se inserta de esta forma:

<div align="center">
<img width="70%" src="img/lista_insertar.png">
</div>

<div align="center">
<img width="70%" src="img/lista_insertar2.png">
</div>

<div align="center">
<img width="70%" src="img/lista_insertar3.png">
</div>

<div align="center">
<img width="70%" src="img/lista_insertar4.png">
</div>

En el caso de que la posicion sea diferente de 0, esta funcion recorre la lista hasta la posicion anterior a la indicada. Por lo que, en su peor caso (insertar en la ultima posicion), tiene una complejidad O(n).

`lista_eliminar_elemento`: Recorre la lista hasta la posicion indicada, libera el nodo y devuelve el elemento. La complejidad es O(n) en el peor caso (eliminar el elemento en la ultima posicion).

<div align="center">
<img width="70%" src="img/lista_eliminar_elemento.png">
</div>

<div align="center">
<img width="70%" src="img/lista_eliminar_elemento2.png">
</div>

<div align="center">
<img width="70%" src="img/lista_eliminar_elemento3.png">
</div>

<div align="center">
<img width="70%" src="img/lista_eliminar_elemento4.png">
</div>

`lista_buscar_posicion`: Recorre la lista comparando uno a uno los elementos con el comparador pasado por parametro. si encuentra el elemento devuelve su posicion en la lista. La complejidad de esta funcion depende lo que haga internamente la funcion para comparar los elementos.

`lista_buscar_elemento`: Recorre la lista hasta la posicion indicada y devuelve el elemento en esa posicion. Esta funcion tiene un complejidad O(n) en su peor caso (anteultima posicion).

`lista_con_cada_elemento`: Recorre la lista aplicando a cada elemento la funcion pasada por parametro. Deja de recorrer la lista cuando la funcion pasada por parametro devuelve false. La complejidad de esta funcion depende lo que haga internamente la funcion que se le aplica a los elementos.

`lista_destruir`: Utilizando un puntero al nodo_actual y uno al nodo siguiente, para no perder acceso, va liberando uno a uno los nodos. Como ultimo paso libera la memoria de la lista.

<div align="center">
<img width="70%" src="img/lista_destruir.png">
</div>

Al recorrer la lista una sola vez, y en cada iteracion solo hacer un free, la complejidad es O(n), siendo la n la cantidad de elementos.

`lista_destruir_todo`: Lo mismo que `lista_destruir`, pero le aplica la funcion pasada por parametro a cada elemento de la lista. La complejidad de esta funcion depende lo que haga internamente la funcion que se le aplica a los elementos.

####  Iterador
La estructura iterador tiene un puntero a la estructura lista_t y otro puntero al nodo actual. Esta estructura permite iterar la lista externamente.

`lista_iterador_crear`: Reserva memoria para un iterador, asigna el primer nodo de la lista como el nodo_actual. Devuelve el iterador. La complejidad de esta funcion es O(1).

<div align="center">
<img width="70%" src="img/iterador_en_memoria.png">
</div>

`lista_iterador_siguiente`: Reasigna el puntero del nodo_actual a su siguiente nodo. La complejidad de esta funcion es O(1). Un ejemplo de aplicar lista_iterador_siguiente (continuacion de la imagen anterior).

<div align="center">
<img width="70%" src="img/iterador_siguiente.png">
</div>

`lista_iterador_hay_mas_elementos`: Verifica si nodo_actual es NULL.  
La complejidad de esta funcion es O(1).

`lista_iterador_obtener_actual`: Devuelve el nodo_actual de la estructura lista_iterador_t.  
La complejidad de esta funcion es O(1).

`lista_iterador_destruir`: Libera la memoria del iterador.  
La complejidad de esta funcion es O(1).

##  Pila

La implementacion de la pila toma como base la estructura lista_t, esto permite usar todas sus funcionalidades, adaptandolas a las restricciones de la pila.

###  Funcionalidades

`pila_crear`: Reserva memoria para la base lista_t y para la pila. Devuelve la pila vacia. Su complejidad es O(1).

<div align="center">
<img width="70%" src="img/pila_en_memoria.png">
</div>

`pila_apilar`: Reserva memoria para el nuevo nodo. Si la pila esta vacia, usa la funcion `lista_agregar`. Asi se veria en memoria:

<div align="center">
<img width="70%" src="img/apilar.png">
</div>

Si la lista no esta vacia se usa la funcion `lista_insertar` en la posicion 0, de la siguiente manera:

<div align="center">
<img width="70%" src="img/apilar2.png">
</div>

<div align="center">
<img width="70%" src="img/apilar3.png">
</div>

<div align="center">
<img width="70%" src="img/apilar4.png">
</div>

La funcion `lista_agregar` es O(1) en todos sus casos. En cambio, la funcion `lista_insertar`, en su peor caso, es O(n), pero como en el caso de esta implementacion siempre se usa la posicion 0 para insertar, solo tiene que cambiar el puntero del primer nodo al nuevo nodo. Por lo tanto, la complejidad de la funcion `pila_apilar` es O(1).

`pila_desapilar`: Usa la funcion `lista_eliminar_elemento`, siempre en la posicion 0. Reasigna el puntero del primer nodo a su nodo siguiente. La complejidad es O(1).

<div align="center">
<img width="70%" src="img/desapilar.png">
</div>

<div align="center">
<img width="70%" src="img/desapilar2.png">
</div>

<div align="center">
<img width="70%" src="img/desapilar3.png">
</div>

<div align="center">
<img width="70%" src="img/desapilar4.png">
</div>

`pila_ver_primero`: Usa la funcion `lista_buscar_elemento`, siempre en la posicion 0. Por lo que su complejidad es O(1).

`pila_cantidad`: Usa la funcion `lista_cantidad`. Por lo que su complejidad es O(1).

`pila_destruir`: Usa la funcion `lista_destruir`, que es O(1), y un free de la pila. Por lo que su complejidad es O(1).

##  Cola

La implementacion de la cola tambien toma como base la estructura lista_t, y adapta sus funciones a las restricciones de la cola.

###  Funcionalidades

`cola_crear`: Reserva memoria para la base lista_t y para la cola. Devuelve la cola vacia. Su complejidad es O(1).

<div align="center">
<img width="70%" src="img/cola_en_memoria.png">
</div>

`cola_encolar`: Reserva memoria para el nuevo nodo. Usa siempre la funcion `lista_agregar`, ya que, a diferencia de la pila, los elementos nuevos se agregan siempre como el siguiente nodo del ultimo nodo. Asi se veria en memoria encolar el primer elemento:

<div align="center">
<img width="70%" src="img/encolar.png">
</div>

Y asi se veria encolar el segundo elemento:

<div align="center">
<img width="70%" src="img/encolar2.png">
</div>

La funcion `lista_agregar` es O(1) en todos sus casos. Por lo tanto, la complejidad de esta funcion es O(1).

`cola_desencolar`: Usa la funcion `lista_eliminar_elemento`, siempre en la posicion 0. Reasigna el puntero del primer nodo a su nodo siguiente. La complejidad es O(1).

<div align="center">
<img width="70%" src="img/desencolar.png">
</div>

<div align="center">
<img width="70%" src="img/desencolar2.png">
</div>

<div align="center">
<img width="70%" src="img/desencolar3.png">
</div>

<div align="center">
<img width="70%" src="img/desencolar4.png">
</div>

`cola_ver_primero`: Usa la funcion `lista_buscar_elemento`, siempre en la posicion 0. Por lo que su complejidad es O(1).

`cola_cantidad`: Usa la funcion `lista_cantidad`. Por lo que su complejidad es O(1).

`cola_destruir`: Usa la funcion `lista_destruir`, que es O(1), y un free de la cola. Por lo que su complejidad es O(1).

---

## Respuestas a las preguntas teóricas

### Lista

Una lista es un conjunto de elementos, donde cada elemento ocupa una posicion. Se puede acceder a cualquier elemento y tambien se puede insertar o eliminar elementos en cualquier posicion.

### Lista enlazada

Una lista enlazada esta compuesta por nodos, donde cada nodo esta compuesto por un elemento/dato, y un puntero al siguiente nodo de la lista. El ultimo nodo apunta a NULL, indicando asi el fin de la lista.

<div align="center">
<img width="70%" src="img/lista_enlazada.png">
</div>

#### Ventajas

- No necesita memoria contigua. Cada nodo puede estar en cualquier lugar del heap.

#### Desventajas

- Solo se puede reccorer en una direccion.
- El acceso a los elementos que no sean el primero (o el ultimo si tambien tiene un puntero al ultimo nodo) es O(n), ya que se tiene que recorrer la lista hasta la posicion indicada.

### Lista doblemente enlazada

Una lista doblemente enlazada tambien esta compuesta por nodos, pero en este caso, estan compuestos por un elemento/dato, un puntero al siguiente nodo de la lista y otro puntero al nodo anterior. 

<div align="center">
<img width="70%" src="img/lista_doblemente_enlazada.png">
</div>

#### Ventajas

- No necesita memoria contigua. Cada nodo puede estar en cualquier lugar del heap.
- Se puede reccorer en las dos direcciones.
- Permite evitar el uso de variables auxiliares en funciones como las de eliminar e insertar.

#### Desventajas

- La implementacion es mas complicada, al tener que manejar tambien el puntero al nodo anterior.
- El acceso a los elementos que no sean el primero (o el ultimo si tambien tiene un puntero al ultimo nodo) es O(n), ya que se tiene que recorrer la lista hasta la posicion indicada.

### Lista circular

Una lista circular es una variacion de la lista enlazada, se diferencia de esta en que el ultimo nodo apunta al primer nodo en lugar de a NULL, permitiendo asi, recorrer la lista infinitamente. Esto, a su vez, obliga a agregar en su implementacion, un puntero al ultimo nodo, ya que esto va a permitir terminar el recorrido.

Asi se veria su implementacion de esta forma (simplemente enlazada):

<div align="center">
<img width="70%" src="img/lista_circular.png">
</div>

Tambien se puede implementar en forma doblemente enlazada, en la que cada nodo apunta tambien a su nodo anterior y, ademas, el primer nodo apunta al ultimo nodo.  
Esto se ve asi:

<div align="center">
<img width="70%" src="img/lista_circular_doblemente_enlazada.png">
</div>

### Direrencias pila y cola

La diferencia en el funcionamiento de una pila y una cola radica en que, en una pila, el primer elemento en entrar es el ultimo en salir, y en una cola, el primer elemento en entrar es el primero en salir.

Para entender visualmente esto, asi seria el proceso de agregar y eliminar un elemento en una cola:

<div align="center">
<img width="70%" src="img/encolar_ej.png">
</div>

<div align="center">
<img width="70%" src="img/desencolar_ej.png">
</div>

Y asi seria el de agregar y eliminar un elemento en una pila:

<div align="center">
<img width="70%" src="img/apilar_ej.png">
</div>

<div align="center">
<img width="70%" src="img/apilar_ej2.png">
</div>

<div align="center">
<img width="70%" src="img/desapilar_ej.png">
</div>

### Direrencias iterador interno y externo

La diferencia entre un iterador interno y uno externo es que el iterador externo puede ser creado por el usuario, y es este quien tiene el control de ese iterador, pueder ir iterando el TDA y haciendo con cada elemento diferentes cosas. En cambio, el iterador interno es una primitiva del TDA que recorre automaticamente los elementos y le aplica a cada uno la funcion pasada por el usuario, el cual no tiene control en cada iteracion como la tiene con el externo.
