#include "tp1.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

struct tp1 {
	struct pokemon *pokemones;
	size_t cantidad_pokemones;
};

char *leer_linea(FILE *archivo)
{
	if (!archivo) {
		return NULL;
	}

	size_t tamaño = 11 * sizeof(char);
	char *buffer = malloc(tamaño);
	if (!buffer) {
		return NULL;
	}
	size_t total_leido = 0;

	while (fgets(buffer + total_leido, (int)(tamaño - total_leido),
		     archivo)) {
		total_leido += strlen(buffer + total_leido);
		if (buffer[total_leido - 1] == '\n') {
			buffer[total_leido - 1] = '\0';
			return buffer;
		}
		tamaño *= 2;
		char *temp_buffer = realloc(buffer, tamaño);
		if (!temp_buffer) {
			free(buffer);
			return NULL;
		}
		buffer = temp_buffer;
	}

	if (total_leido > 0) {
		buffer[total_leido] = '\0';
		return buffer;
	}

	free(buffer);
	return NULL;
}

char **separar_por_coma(char *linea)
{
	if (!linea || strlen(linea) == 0) {
		return NULL;
	}

	int numero_comas = 0;
	int campo_actual = 0;
	int elemento_campo_actual = 0;
	size_t tamaño = 5;
	char **campos = malloc(6 * sizeof(char *));
	campos[campo_actual] = (char *)malloc(tamaño);

	for (int i = 0; linea[i] != '\0'; i++) {
		if (linea[i] == ',') {
			if (numero_comas == 5 || elemento_campo_actual < 1) {
				for (int j = 0; j <= campo_actual; j++) {
					free(campos[j]);
				}
				free(campos);
				return NULL;
			}
			numero_comas++;
			campos[campo_actual][elemento_campo_actual] = '\0';
			campo_actual++;
			elemento_campo_actual = 0;
			tamaño = 5;
			campos[campo_actual] = malloc(tamaño);
			continue;
		} else if (elemento_campo_actual >= tamaño - 1) {
			tamaño *= 2;
			char *temp_buffer =
				realloc(campos[campo_actual], tamaño);
			if (!temp_buffer) {
				for (int j = 0; j < campo_actual; j++) {
					free(campos[j]);
				}
				free(campos);
				return NULL;
			}
			campos[campo_actual] = temp_buffer;
		}
		campos[campo_actual][elemento_campo_actual] = linea[i];
		elemento_campo_actual++;
	}
	campos[campo_actual][elemento_campo_actual] = '\0';

	if (numero_comas != 5) {
		for (int j = 0; j <= campo_actual; j++) {
			free(campos[j]);
		}
		free(campos);
		return NULL;
	}

	return campos;
}

int parsear_tipo(char *tipo)
{
	if (strcmp(tipo, "ELEC") == 0)
		return TIPO_ELEC;
	if (strcmp(tipo, "FUEG") == 0)
		return TIPO_FUEG;
	if (strcmp(tipo, "PLAN") == 0)
		return TIPO_PLAN;
	if (strcmp(tipo, "AGUA") == 0)
		return TIPO_AGUA;
	if (strcmp(tipo, "NORM") == 0)
		return TIPO_NORM;
	if (strcmp(tipo, "FANT") == 0)
		return TIPO_FANT;
	if (strcmp(tipo, "PSI") == 0)
		return TIPO_PSI;
	if (strcmp(tipo, "LUCH") == 0)
		return TIPO_LUCH;
	return 8;
}

char *parsear_numero_a_tipo(int tipo)
{
	switch (tipo) {
	case TIPO_ELEC:
		return "ELEC";
	case TIPO_FUEG:
		return "FUEG";
	case TIPO_PLAN:
		return "PLAN";
	case TIPO_AGUA:
		return "AGUA";
	case TIPO_NORM:
		return "NORM";
	case TIPO_FANT:
		return "FANT";
	case TIPO_PSI:
		return "PSI";
	case TIPO_LUCH:
		return "LUCH";
	default:
		return "INVALIDO";
	}
}

int validar_campo(char *campo, int (*funcion)(int elemento))
{
	if (!campo || strlen(campo) == 0) {
		return 0;
	}

	for (int i = 0; campo[i] != '\0'; i++) {
		if (!funcion((unsigned char)campo[i])) {
			return 0;
		}
	}
	return 1;
}

char *almacenar_copia_nombre(char *nombre)
{
	if (!nombre) {
		return NULL;
	}

	size_t tamaño = strlen(nombre) + 1;
	char *copia_nombre = malloc(tamaño);
	if (!copia_nombre) {
		return NULL;
	}

	memcpy(copia_nombre, nombre, tamaño);
	return copia_nombre;
}

struct pokemon *parsear_pokemon(char *linea)
{
	if (!linea || strlen(linea) == 0) {
		return NULL;
	}

	char **campos = separar_por_coma(linea);

	if (!campos) {
		return NULL;
	}

	if (!validar_campo(campos[0], isdigit) ||
	    !validar_campo(campos[3], isdigit) ||
	    !validar_campo(campos[4], isdigit) ||
	    !validar_campo(campos[5], isdigit) ||
	    !validar_campo(campos[1], isalnum) ||
	    parsear_tipo(campos[2]) == 8) {
		for (int i = 0; i < 6; i++) {
			free(campos[i]);
		}
		free(campos);
		return NULL;
	}

	struct pokemon *pokemon = malloc(sizeof(struct pokemon));

	pokemon->id = atoi(campos[0]);
	pokemon->nombre = almacenar_copia_nombre(campos[1]);
	pokemon->tipo = parsear_tipo(campos[2]);
	pokemon->ataque = atoi(campos[3]);
	pokemon->defensa = atoi(campos[4]);
	pokemon->velocidad = atoi(campos[5]);

	for (int i = 0; i < 6; i++) {
		free(campos[i]);
	}
	free(campos);

	return pokemon;
}

void ordenar_pokemon_por_id(struct pokemon *pokemones, int cantidad_pokemones)
{
	if (!pokemones) {
		return;
	}
	for (int i = 0; i < cantidad_pokemones - 1; i++) {
		int menor = i;
		for (int j = i + 1; j < cantidad_pokemones; j++) {
			if (pokemones[j].id < pokemones[menor].id) {
				menor = j;
			}
		}
		struct pokemon aux = pokemones[i];
		pokemones[i] = pokemones[menor];
		pokemones[menor] = aux;
	}
}

size_t tp1_cantidad(tp1_t *tp1)
{
	if (!tp1) {
		return 0;
	}
	return tp1->cantidad_pokemones;
}

tp1_t *tp1_leer_archivo(const char *nombre)
{
	if (!nombre || strlen(nombre) == 0) {
		return NULL;
	}

	FILE *archivo = fopen(nombre, "r");

	if (!archivo) {
		return NULL;
	}

	char *linea;
	size_t tamaño_tp1_t = sizeof(tp1_t);
	size_t tamaño_pokemon = sizeof(struct pokemon);
	size_t capacidad = 5;
	tp1_t *tp1 = malloc(tamaño_tp1_t);
	if (!tp1) {
		fclose(archivo);
		return NULL;
	}
	tp1->pokemones = malloc(tamaño_pokemon * capacidad);
	if (!tp1->pokemones) {
		free(tp1);
		fclose(archivo);
		return NULL;
	}
	tp1->cantidad_pokemones = 0;

	while ((linea = leer_linea(archivo)) != NULL) {
		struct pokemon *pokemon = parsear_pokemon(linea);
		if (!pokemon) {
			free(linea);
		} else {
			int seguir = 1;
			for (int i = 0;
			     i < tp1->cantidad_pokemones && seguir == 1; i++) {
				if (tp1->pokemones[i].id == pokemon->id) {
					free(pokemon->nombre);
					seguir = 0;
				}
			}
			if (seguir) {
				if (tp1_cantidad(tp1) >= capacidad) {
					capacidad *= 2;
					struct pokemon *temp_buffer = realloc(
						tp1->pokemones,
						tamaño_pokemon * capacidad);
					if (!temp_buffer) {
						free(linea);
						free(tp1->pokemones);
						free(tp1);
						free(pokemon);
						fclose(archivo);
						return NULL;
					}
					tp1->pokemones = temp_buffer;
				}
				tp1->pokemones[tp1->cantidad_pokemones] =
					*pokemon;
				tp1->cantidad_pokemones++;
			}
			free(linea);
			free(pokemon);
		}
	}

	fclose(archivo);

	if (tp1_cantidad(tp1) < 1) {
		free(tp1->pokemones);
	}

	if (tp1_cantidad(tp1) > 1) {
		ordenar_pokemon_por_id(tp1->pokemones, (int)tp1_cantidad(tp1));
	}
	return tp1;
}

tp1_t *tp1_guardar_archivo(tp1_t *tp1, const char *nombre)
{
	if (!tp1 || !nombre || nombre[0] == '\0') {
		return NULL;
	}

	FILE *archivo = fopen(nombre, "w");

	if (!archivo) {
		return NULL;
	}

	for (int i = 0; i < tp1->cantidad_pokemones; i++) {
		int id = tp1->pokemones[i].id;
		char *nombre = tp1->pokemones[i].nombre;
		char *tipo = parsear_numero_a_tipo(tp1->pokemones[i].tipo);
		int ataque = tp1->pokemones[i].ataque;
		int defensa = tp1->pokemones[i].defensa;
		int velocidad = tp1->pokemones[i].velocidad;
		fprintf(archivo, "%i,%s,%s,%i,%i,%i", id, nombre, tipo, ataque,
			defensa, velocidad);
		if (i + 1 != tp1->cantidad_pokemones) {
			fprintf(archivo, "\n");
		}
	}

	fclose(archivo);

	return tp1;
}

void tp1_destruir(tp1_t *tp1)
{
	if (tp1 == NULL) {
		return;
	}

	if (tp1->cantidad_pokemones > 0) {
		for (int i = 0; i < tp1->cantidad_pokemones; i++) {
			free(tp1->pokemones[i].nombre);
		}
		free(tp1->pokemones);
	}

	free(tp1);
}

void agregar_pokemon(tp1_t *un_tp, tp1_t *otro_tp, struct pokemon pokemon)
{
	otro_tp->pokemones[otro_tp->cantidad_pokemones] = pokemon;
	otro_tp->pokemones[otro_tp->cantidad_pokemones].nombre =
		almacenar_copia_nombre(pokemon.nombre);
	otro_tp->cantidad_pokemones++;
}

tp1_t *tp1_union(tp1_t *un_tp, tp1_t *otro_tp)
{
	if (!un_tp || !otro_tp) {
		return NULL;
	}

	tp1_t *nuevo_tp = malloc(sizeof(tp1_t));
	if (!nuevo_tp) {
		return NULL;
	}
	size_t tamaño_pokemones = sizeof(struct pokemon);
	nuevo_tp->pokemones = malloc(tamaño_pokemones);
	if (!nuevo_tp) {
		free(nuevo_tp);
		return NULL;
	}
	nuevo_tp->cantidad_pokemones = 0;

	int i = 0, j = 0;
	while (i < un_tp->cantidad_pokemones ||
	       j < otro_tp->cantidad_pokemones) {
		if (nuevo_tp->cantidad_pokemones * sizeof(struct pokemon) >=
		    tamaño_pokemones) {
			tamaño_pokemones *= 2;
			struct pokemon *temp_buffer =
				realloc(nuevo_tp->pokemones, tamaño_pokemones);
			if (!temp_buffer) {
				tp1_destruir(nuevo_tp);
				return NULL;
			}
			nuevo_tp->pokemones = temp_buffer;
		}
		if (i >= un_tp->cantidad_pokemones) {
			agregar_pokemon(otro_tp, nuevo_tp,
					otro_tp->pokemones[j]);
			j++;
		} else if (j >= otro_tp->cantidad_pokemones) {
			agregar_pokemon(un_tp, nuevo_tp, un_tp->pokemones[i]);
			i++;
		} else if (un_tp->pokemones[i].id > otro_tp->pokemones[j].id) {
			agregar_pokemon(otro_tp, nuevo_tp,
					otro_tp->pokemones[j]);
			j++;
		} else if (un_tp->pokemones[i].id < otro_tp->pokemones[j].id) {
			agregar_pokemon(un_tp, nuevo_tp, un_tp->pokemones[i]);
			i++;
		} else {
			agregar_pokemon(un_tp, nuevo_tp, un_tp->pokemones[i]);
			i++;
			j++;
		}
	}
	if (tp1_cantidad(nuevo_tp) < 1) {
		free(nuevo_tp->pokemones);
	}
	return nuevo_tp;
}

tp1_t *tp1_interseccion(tp1_t *un_tp, tp1_t *otro_tp)
{
	if (!un_tp || !otro_tp) {
		return NULL;
	}

	tp1_t *nuevo_tp = malloc(sizeof(tp1_t));
	if (!nuevo_tp) {
		return NULL;
	}

	size_t tamaño_pokemones = sizeof(struct pokemon);
	nuevo_tp->pokemones = malloc(tamaño_pokemones);
	if (!nuevo_tp) {
		free(nuevo_tp);
		return NULL;
	}
	nuevo_tp->cantidad_pokemones = 0;

	int i = 0, j = 0;
	while (i < un_tp->cantidad_pokemones &&
	       j < otro_tp->cantidad_pokemones) {
		if (nuevo_tp->cantidad_pokemones * sizeof(struct pokemon) >=
		    tamaño_pokemones) {
			tamaño_pokemones *= 2;
			struct pokemon *temp_buffer =
				realloc(nuevo_tp->pokemones, tamaño_pokemones);
			if (!temp_buffer) {
				tp1_destruir(nuevo_tp);
				return NULL;
			}
			nuevo_tp->pokemones = temp_buffer;
		}
		if (un_tp->pokemones[i].id > otro_tp->pokemones[j].id) {
			j++;
		} else if (un_tp->pokemones[i].id < otro_tp->pokemones[j].id) {
			i++;
		} else {
			agregar_pokemon(un_tp, nuevo_tp, un_tp->pokemones[i]);
			i++;
			j++;
		}
	}
	if (tp1_cantidad(nuevo_tp) < 1) {
		free(nuevo_tp->pokemones);
	}
	return nuevo_tp;
}

tp1_t *tp1_diferencia(tp1_t *un_tp, tp1_t *otro_tp)
{
	if (!un_tp || !otro_tp) {
		return NULL;
	}

	tp1_t *nuevo_tp = malloc(sizeof(tp1_t));
	if (!nuevo_tp) {
		return NULL;
	}

	size_t tamaño_pokemones = sizeof(struct pokemon);
	nuevo_tp->pokemones = malloc(tamaño_pokemones);
	if (!nuevo_tp) {
		free(nuevo_tp);
		return NULL;
	}
	nuevo_tp->cantidad_pokemones = 0;

	int i = 0, j = 0;
	while (i < un_tp->cantidad_pokemones) {
		if (nuevo_tp->cantidad_pokemones * sizeof(struct pokemon) >=
		    tamaño_pokemones) {
			tamaño_pokemones *= 2;
			struct pokemon *temp_buffer =
				realloc(nuevo_tp->pokemones, tamaño_pokemones);
			if (!temp_buffer) {
				tp1_destruir(nuevo_tp);
				return NULL;
			}
			nuevo_tp->pokemones = temp_buffer;
		}
		if (j >= otro_tp->cantidad_pokemones ||
		    un_tp->pokemones[i].id < otro_tp->pokemones[j].id) {
			agregar_pokemon(un_tp, nuevo_tp, un_tp->pokemones[i]);
			i++;
		} else if (un_tp->pokemones[i].id > otro_tp->pokemones[j].id) {
			j++;
		} else {
			i++;
			j++;
		}
	}
	if (tp1_cantidad(nuevo_tp) < 1) {
		free(nuevo_tp->pokemones);
	}
	return nuevo_tp;
}

struct pokemon *tp1_buscar_nombre(tp1_t *tp, const char *nombre)
{
	if (!tp || !nombre || nombre[0] == '\0') {
		return NULL;
	}

	for (int i = 0; i < tp1_cantidad(tp); i++) {
		if (strcmp(tp->pokemones[i].nombre, nombre) == 0) {
			return &tp->pokemones[i];
		}
	}
	return NULL;
}

struct pokemon *tp1_buscar_id(tp1_t *tp, int id)
{
	int izquierda = 0;
	int derecha = (int)tp1_cantidad(tp) - 1;

	while (izquierda <= derecha) {
		int medio = izquierda + (derecha - izquierda) / 2;
		if (tp->pokemones[medio].id == id) {
			return &tp->pokemones[medio];
		} else if (tp->pokemones[medio].id < id) {
			izquierda = medio + 1;
		} else {
			derecha = medio - 1;
		}
	}
	return NULL;
}

size_t tp1_con_cada_pokemon(tp1_t *un_tp, bool (*f)(struct pokemon *, void *),
			    void *extra)
{
	if (!un_tp || !f) {
		return 0;
	}

	bool seguir = true;
	size_t cantidad = 0;
	for (int i = 0; i < tp1_cantidad(un_tp) && seguir; i++) {
		seguir = f(&un_tp->pokemones[i], extra);
		cantidad++;
	}
	return cantidad;
}
