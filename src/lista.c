#include "lista.h"
#include <stdio.h>

typedef struct nodo {
	void *dato;
	struct nodo *nodo_siguiente;
} nodo_t;

struct lista {
	nodo_t *primer_nodo;
	nodo_t *ultimo_nodo;
	size_t cantidad_elementos;
};

struct lista_iterador {
	lista_t *lista;
	nodo_t *nodo_actual;
};

size_t lista_cantidad(lista_t *lista)
{
	if (!lista) {
		return 0;
	}

	return lista->cantidad_elementos;
}

bool lista_vacia(lista_t *lista)
{
	return (!lista || lista_cantidad(lista) == 0);
}

lista_t *lista_crear()
{
	size_t tamaño_lista = sizeof(lista_t);
	lista_t *lista = malloc(tamaño_lista);
	if (!lista) {
		return NULL;
	}

	lista->primer_nodo = NULL;
	lista->ultimo_nodo = NULL;
	lista->cantidad_elementos = 0;

	return lista;
}

void lista_destruir(lista_t *lista)
{
	if (!lista) {
		return;
	}

	nodo_t *nodo_actual = lista->primer_nodo;
	for (size_t i = 0; i < lista_cantidad(lista); i++) {
		nodo_t *nodo_siguiente = nodo_actual->nodo_siguiente;
		free(nodo_actual);
		nodo_actual = nodo_siguiente;
	}

	free(lista);
}

void lista_destruir_todo(lista_t *lista, void (*destructor)(void *))
{
	if (!lista) {
		return;
	}

	nodo_t *nodo_actual = lista->primer_nodo;
	for (size_t i = 0; i < lista_cantidad(lista); i++) {
		nodo_t *nodo_siguiente = nodo_actual->nodo_siguiente;
		destructor(nodo_actual->dato);
		free(nodo_actual);
		nodo_actual = nodo_siguiente;
	}

	free(lista);
}

nodo_t *buscar_nodo(lista_t *lista, size_t posicion)
{
	nodo_t *nodo = lista->primer_nodo;
	for (size_t i = 0; i < posicion; i++) {
		nodo = nodo->nodo_siguiente;
	}
	return nodo;
}

bool lista_agregar(lista_t *lista, void *dato)
{
	if (!lista) {
		return false;
	}

	nodo_t *nuevo_nodo = malloc(sizeof(nodo_t));
	if (!nuevo_nodo) {
		return false;
	}

	nuevo_nodo->dato = dato;
	nuevo_nodo->nodo_siguiente = NULL;

	if (lista_vacia(lista)) {
		lista->primer_nodo = nuevo_nodo;
	} else {
		lista->ultimo_nodo->nodo_siguiente = nuevo_nodo;
	}
	lista->ultimo_nodo = nuevo_nodo;
	lista->cantidad_elementos++;

	return true;
}

void *lista_buscar_elemento(lista_t *lista, size_t posicion)
{
	if (!lista || posicion >= lista_cantidad(lista)) {
		return NULL;
	}

	if (posicion == lista_cantidad(lista) - 1) {
		return lista->ultimo_nodo->dato;
	}

	nodo_t *nodo = buscar_nodo(lista, posicion);

	return nodo->dato;
}

bool lista_insertar(lista_t *lista, void *elemento, size_t posicion)
{
	if (!lista || (posicion >= lista_cantidad(lista) && posicion != 0) ||
	    (posicion == lista_cantidad(lista) && posicion == 0)) {
		return false;
	}

	nodo_t *nodo_a_insertar = malloc(sizeof(nodo_t));
	if (!nodo_a_insertar) {
		return false;
	}
	nodo_a_insertar->dato = elemento;

	if (posicion != 0) {
		nodo_t *nodo_anterior = buscar_nodo(lista, posicion - 1);
		nodo_a_insertar->nodo_siguiente = nodo_anterior->nodo_siguiente;
		nodo_anterior->nodo_siguiente = nodo_a_insertar;
	} else {
		nodo_a_insertar->nodo_siguiente = lista->primer_nodo;
		lista->primer_nodo = nodo_a_insertar;
	}

	lista->cantidad_elementos++;
	return true;
}

void *lista_eliminar_elemento(lista_t *lista, size_t posicion)
{
	if (!lista || posicion >= lista_cantidad(lista)) {
		return NULL;
	}

	nodo_t *nodo_a_eliminar;

	if (posicion == 0) {
		nodo_a_eliminar = lista->primer_nodo;
		lista->primer_nodo = nodo_a_eliminar->nodo_siguiente;
	} else {
		nodo_t *nodo_anterior = buscar_nodo(lista, posicion - 1);
		if (posicion == lista_cantidad(lista) - 1) {
			lista->ultimo_nodo = nodo_anterior;
		}
		nodo_a_eliminar = nodo_anterior->nodo_siguiente;
		nodo_anterior->nodo_siguiente = nodo_a_eliminar->nodo_siguiente;
	}

	void *elemento = nodo_a_eliminar->dato;
	free(nodo_a_eliminar);
	lista->cantidad_elementos--;
	return elemento;
}

int lista_buscar_posicion(lista_t *lista, void *elemento,
			  int (*comparador)(const void *, const void *))
{
	if (!lista || !comparador) {
		return -1;
	}

	nodo_t *nodo = lista->primer_nodo;
	for (int i = 0; i < lista_cantidad(lista); i++) {
		if (comparador(nodo->dato, elemento) == 0) {
			return i;
		}
		nodo = nodo->nodo_siguiente;
	}

	return -1;
}

size_t lista_con_cada_elemento(lista_t *lista, bool (*f)(void *, void *),
			       void *extra)
{
	if (!lista || !f) {
		return 0;
	}

	nodo_t *nodo = lista->primer_nodo;
	bool seguir = true;
	size_t cantidad = 0;
	for (size_t i = 0; i < lista_cantidad(lista) && seguir; i++) {
		seguir = f(nodo->dato, extra);
		cantidad++;
		nodo = nodo->nodo_siguiente;
	}
	return cantidad;
}

lista_iterador_t *lista_iterador_crear(lista_t *lista)
{
	if (!lista) {
		return NULL;
	}

	lista_iterador_t *iterador = malloc(sizeof(lista_iterador_t));
	if (!iterador) {
		return NULL;
	}
	iterador->lista = lista;
	iterador->nodo_actual = lista->primer_nodo;

	return iterador;
}

bool lista_iterador_hay_mas_elementos(lista_iterador_t *it)
{
	if (!it) {
		return false;
	}

	return it->nodo_actual != NULL;
}

void lista_iterador_siguiente(lista_iterador_t *it)
{
	if (it != NULL && lista_iterador_hay_mas_elementos(it)) {
		it->nodo_actual = it->nodo_actual->nodo_siguiente;
	}
}

void *lista_iterador_obtener_actual(lista_iterador_t *it)
{
	if (!it || !it->nodo_actual) {
		return NULL;
	}

	return it->nodo_actual->dato;
}

void lista_iterador_destruir(lista_iterador_t *it)
{
	if (it != NULL) {
		free(it);
	}
}