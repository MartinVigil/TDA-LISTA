#include "lista.h"
#include "pila.h"

#define POSICION_TOPE 0

struct pila {
	lista_t *base;
};

pila_t *pila_crear()
{
	pila_t *pila = malloc(sizeof(pila_t));
	if (!pila) {
		return NULL;
	}

	pila->base = lista_crear();
	if (!pila->base) {
		free(pila);
		return NULL;
	}

	return pila;
}

size_t pila_cantidad(pila_t *pila)
{
	if (!pila) {
		return 0;
	}

	return lista_cantidad(pila->base);
}

bool pila_apilar(pila_t *pila, void *elemento)
{
	if (!pila) {
		return false;
	}

	if (pila_cantidad(pila) == 0) {
		return lista_agregar(pila->base, elemento);
	}

	return lista_insertar(pila->base, elemento, POSICION_TOPE);
}

void *pila_desapilar(pila_t *pila)
{
	if (!pila) {
		return NULL;
	}

	return lista_eliminar_elemento(pila->base, POSICION_TOPE);
}

void *pila_ver_primero(pila_t *pila)
{
	if (!pila) {
		return NULL;
	}

	return lista_buscar_elemento(pila->base, POSICION_TOPE);
}

void pila_destruir(pila_t *pila)
{
	if (pila != NULL) {
		lista_destruir(pila->base);
		free(pila);
	}
}