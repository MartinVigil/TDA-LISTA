#ifndef FUNCIONES_MAIN_H_
#define FUNCIONES_MAIN_H_

#include "lista.h"
#include "tp1.h"
#include <stdio.h>
#include <string.h>

bool agregar_pokemon_a_lista(struct pokemon *pokemon, void *extra);

void mostrar_pokemon(struct pokemon *pokemon);

struct pokemon *buscar_por_nombre(lista_t *lista, char *nombre);

struct pokemon *buscar_por_id(lista_t *lista, int id);

#endif // FUNCIONES_MAIN_H_