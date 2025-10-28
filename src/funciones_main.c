#include "funciones_main.h"

bool agregar_pokemon_a_lista(struct pokemon *pokemon, void *extra)
{
	lista_t *lista = extra;
	return lista_agregar(lista, pokemon);
}

char *parsear_numero_a_tipo_completo(int tipo)
{
	switch (tipo) {
	case TIPO_ELEC:
		return "Electrico";
	case TIPO_FUEG:
		return "Fuego";
	case TIPO_PLAN:
		return "Planta";
	case TIPO_AGUA:
		return "Agua";
	case TIPO_NORM:
		return "Normal";
	case TIPO_FANT:
		return "Fantasma";
	case TIPO_PSI:
		return "Psiquico";
	case TIPO_LUCH:
		return "Lucha";
	default:
		return "Invalido";
	}
}

void mostrar_pokemon(struct pokemon *pokemon)
{
	if (!pokemon) {
		printf("\nEl pokemon no existe :(\n\n");
	} else {
		printf("\nId: %i\n", pokemon->id);
		printf("Nombre: %s\n", pokemon->nombre);
		printf("Tipo: %s\n",
		       parsear_numero_a_tipo_completo(pokemon->tipo));
		printf("Ataque: %i\n", pokemon->ataque);
		printf("Defensa: %i\n", pokemon->defensa);
		printf("Velocidad: %i\n\n", pokemon->velocidad);
	}
}

struct pokemon *buscar_por_nombre(lista_t *lista, char *nombre)
{
	lista_iterador_t *iterador = lista_iterador_crear(lista);
	for (; lista_iterador_hay_mas_elementos(iterador);
	     lista_iterador_siguiente(iterador)) {
		struct pokemon *elemento =
			lista_iterador_obtener_actual(iterador);
		if (strcmp(nombre, elemento->nombre) == 0) {
			lista_iterador_destruir(iterador);
			return elemento;
		}
	}
	lista_iterador_destruir(iterador);
	return NULL;
}

struct pokemon *buscar_por_id(lista_t *lista, int id)
{
	lista_iterador_t *iterador = lista_iterador_crear(lista);
	for (; lista_iterador_hay_mas_elementos(iterador);
	     lista_iterador_siguiente(iterador)) {
		struct pokemon *elemento =
			lista_iterador_obtener_actual(iterador);
		if (id == elemento->id) {
			lista_iterador_destruir(iterador);
			return elemento;
		}
	}
	lista_iterador_destruir(iterador);
	return NULL;
}