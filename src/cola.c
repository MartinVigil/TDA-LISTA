#include "lista.h"
#include "cola.h"

#define POSICION_FRENTE 0

struct cola {
	lista_t *base;
};

cola_t *cola_crear()
{
	cola_t *cola = malloc(sizeof(cola_t));
	if (!cola) {
		return NULL;
	}

	cola->base = lista_crear();
	if (!cola->base) {
		free(cola);
		return NULL;
	}

	return cola;
}

bool cola_encolar(cola_t *cola, void *elemento)
{
	if (!cola) {
		return false;
	}

	return lista_agregar(cola->base, elemento);
}

void *cola_desencolar(cola_t *cola)
{
	if (!cola) {
		return NULL;
	}

	return lista_eliminar_elemento(cola->base, POSICION_FRENTE);
}

void *cola_ver_primero(cola_t *cola)
{
	if (!cola) {
		return NULL;
	}

	return lista_buscar_elemento(cola->base, POSICION_FRENTE);
}

size_t cola_cantidad(cola_t *cola)
{
	if (!cola) {
		return 0;
	}

	return lista_cantidad(cola->base);
}

void cola_destruir(cola_t *cola)
{
	if (cola != NULL) {
		lista_destruir(cola->base);
		free(cola);
	}
}