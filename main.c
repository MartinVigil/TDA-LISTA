#include "src/funciones_main.h"

int main(int argc, char *argv[])
{
	if (argc != 5) {
		printf("\nSolo podes ingresar 5 parametros.\n\n");
		return 1;
	}

	char *nombre_archivo = argv[1];

	tp1_t *tp1 = tp1_leer_archivo(nombre_archivo);
	if (!tp1) {
		printf("\nError abriendo el archivo.\n\n");
		return 1;
	}

	lista_t *lista = lista_crear();
	if (!lista) {
		tp1_destruir(tp1);
		return 1;
	}

	tp1_con_cada_pokemon(tp1, agregar_pokemon_a_lista, lista);

	if (strcmp(argv[2], "buscar") != 0) {
		printf("\nSolo podes BUSCAR pokemones.\n\n");
		lista_destruir(lista);
		tp1_destruir(tp1);
		return 1;
	}

	struct pokemon *pokemon = NULL;
	if (strcmp(argv[3], "nombre") == 0) {
		char *nombre = argv[4];
		pokemon = buscar_por_nombre(lista, nombre);
	} else if (strcmp(argv[3], "id") == 0) {
		int id = atoi(argv[4]);
		pokemon = buscar_por_id(lista, id);
	} else {
		printf("\nSolo podes buscar por id o por nombre.\n\n");
		lista_destruir(lista);
		tp1_destruir(tp1);
		return 1;
	}

	mostrar_pokemon(pokemon);
	lista_destruir(lista);
	tp1_destruir(tp1);
	return 0;
}
