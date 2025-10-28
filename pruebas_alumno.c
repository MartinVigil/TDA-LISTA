#include "pa2m.h"
#include "src/lista.h"
#include "src/pila.h"
#include "src/cola.h"
#include <string.h>

char pasar_a_letra(int numero)
{
	switch (numero) {
	case 0:
		return 'a';
	case 1:
		return 'b';
	case 2:
		return 'c';
	case 3:
		return 'd';
	case 4:
		return 'e';
	case 5:
		return 'f';
	case 6:
		return 'h';
	case 7:
		return 'i';
	case 8:
		return 'j';
	case 9:
		return 'k';
	default:
		return 'z';
	}
}

int comparador_numeros(const void *elemento1, const void *elemento2)
{
	int *numero1 = (int *)elemento1;
	int *numero2 = (int *)elemento2;

	if (*numero1 == *numero2) {
		return 0;
	}
	return 1;
}

int comparador_chars(const void *elemento1, const void *elemento2)
{
	char *char1 = (char *)elemento1;
	char *char2 = (char *)elemento2;

	if (*char1 == *char2) {
		return 0;
	}
	return 1;
}

int comparador_strings(const void *elemento1, const void *elemento2)
{
	char *string1 = (char *)elemento1;
	char *string2 = (char *)elemento2;

	if (strcmp(string1, string2) == 0) {
		return 0;
	}

	return 1;
}

bool pasar(void *elemento, void *extra)
{
	return true;
}

bool pasar_si_es_valido(void *elemento, void *invalido)
{
	int *numero = (int *)elemento;
	int *numero_invalido = (int *)invalido;
	return !(*numero == *numero_invalido);
}

void lista_crear_devuelve_lista_vacia()
{
	lista_t *lista = lista_crear();
	pa2m_afirmar(lista != NULL, "lista_crear no devuelve NULL");
	pa2m_afirmar(lista_vacia(lista), "lista_crear devuelve lista vacia");
	free(lista);
}

void lista_agregar_devuelve_false_si_lista_o_dato_es_null()
{
	int numero = 1;
	int *elemento = &numero;
	bool agregado = lista_agregar(NULL, elemento);
	pa2m_afirmar(!agregado,
		     "lista_agregar devuelve false si lista o dato es null");
}

void lista_agregar_elemento_en_lista_vacia()
{
	lista_t *lista = lista_crear();
	int numero = 1;
	int *elemento = &numero;
	bool agregado = lista_agregar(lista, elemento);
	pa2m_afirmar(agregado,
		     "lista_agregar devuelve true si se agrega un elemento");
	pa2m_afirmar(
		lista_cantidad(lista) == 1,
		"lista_cantidad devuelve 1 si se agrega un elemento a una lista vacia");
	pa2m_afirmar(!lista_vacia(lista),
		     "lista_vacia devuelve false si se agrega un elemento");
	lista_destruir(lista);
}

void lista_agregar_varios_elementos_en_lista_vacia()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 15; i++) {
		int numero = i;
		int *elemento = &numero;
		lista_agregar(lista, elemento);
	}
	pa2m_afirmar(
		lista_cantidad(lista) == 15,
		"lista_cantidad devuelve numero correcto de elementos agregados a lista vacia (Esperado = 15 | Obtenido = %i)",
		lista_cantidad(lista));
	pa2m_afirmar(
		!lista_vacia(lista),
		"lista_vacia devuelve false si se agregan varios elementos");
	lista_destruir(lista);
}

void lista_agregar_varios_elementos_de_distinto_tipo_en_lista_vacia()
{
	lista_t *lista = lista_crear();

	for (int i = 0; i < 10; i++) {
		char *elemento = malloc(sizeof(char));
		if (!elemento) {
			return;
		}
		*elemento = pasar_a_letra(i);
		lista_agregar(lista, elemento);
	}
	for (int i = 0; i < 15; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	pa2m_afirmar(
		lista_cantidad(lista) == 25,
		"lista_cantidad devuelve numero correcto de elementos agregados a lista vacia (Esperado = 25 | Obtenido = %i)",
		lista_cantidad(lista));
	pa2m_afirmar(
		!lista_vacia(lista),
		"lista_vacia devuelve false si se agregan varios elementos");
	lista_destruir_todo(lista, free);
}

void lista_buscar_elemento_devuelve_null_con_posicion_invalida()
{
	lista_t *lista = lista_crear();
	char letra = 'a';
	char *elemento = &letra;
	lista_agregar(lista, elemento);
	char letra2 = 'b';
	char *elemento2 = &letra2;
	lista_agregar(lista, elemento2);
	char *lista_null = lista_buscar_elemento(NULL, 0);
	char *posicion_inexistente = lista_buscar_elemento(lista, 2);
	char *posicion_inexistente2 = lista_buscar_elemento(lista, 3);
	pa2m_afirmar(
		!lista_null,
		"lista_buscar_elemento devuelve NULL si se pasa una lista null");
	pa2m_afirmar(
		!(posicion_inexistente && posicion_inexistente2),
		"lista_buscar_elemento devuelve NULL si se pasa una posicion que no existe");
	lista_destruir(lista);
}

void lista_buscar_elemento_devuelve_elemento_con_posicion_valida()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 5; i++) {
		char *elemento = malloc(sizeof(char));
		if (!elemento) {
			return;
		}
		*elemento = pasar_a_letra(i);
		lista_agregar(lista, elemento);
		char *elemento_encontrado =
			lista_buscar_elemento(lista, (size_t)(i));
		pa2m_afirmar(
			elemento_encontrado != NULL,
			"lista_buscar_elemento no devuelve NULL si se pasa una posicion valida");
		pa2m_afirmar(
			*elemento_encontrado == *elemento,
			"lista_buscar_elemento devuelve el dato correcto en la posicion indicada (Esperado = %c | Obtenido = %c)",
			*elemento, *elemento_encontrado);
	}
	for (int i = 0; i < 5; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
		int *elemento_encontrado =
			lista_buscar_elemento(lista, (size_t)(i + 5));
		pa2m_afirmar(
			elemento_encontrado != NULL,
			"lista_buscar_elemento no devuelve NULL si se pasa una posicion valida");
		pa2m_afirmar(
			*elemento_encontrado == *elemento,
			"lista_buscar_elemento devuelve el dato correcto en la posicion indicada (Esperado = %i | Obtenido = %i)",
			*elemento, *elemento_encontrado);
	}
	lista_destruir_todo(lista, free);
}

void lista_insertar_devuelve_false_si_lista_es_null()
{
	int numero = 1;
	int *elemento = &numero;
	bool insertado = lista_insertar(NULL, elemento, 0);
	pa2m_afirmar(!insertado,
		     "lista_insertar devuelve false si lista es NULL");
}

void lista_insertar_devuelve_true_si_posicion_existe()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 15; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	size_t cantidad_antes_de_insertar = lista_cantidad(lista);
	int *elemento_anterior_antes_de_insertar =
		lista_buscar_elemento(lista, 12);
	int *elemento_siguiente_antes_de_insertar =
		lista_buscar_elemento(lista, 13);
	int *elemento = malloc(sizeof(int));
	if (!elemento) {
		return;
	}
	*elemento = 100;
	bool insertado = lista_insertar(lista, elemento, 13);
	int *elemento_encontrado = lista_buscar_elemento(lista, 13);
	int *elemento_anterior_despues_de_insertar =
		lista_buscar_elemento(lista, 12);
	int *elemento_siguiente_despues_de_insertar =
		lista_buscar_elemento(lista, 14);
	pa2m_afirmar(insertado,
		     "lista_insertar devuelve true si la posicion existe");
	pa2m_afirmar(
		*elemento_encontrado == *elemento,
		"lista_insertar inserta el elemento correcto en la posicion indicada (Esperado = %i | Obtenido = %i)",
		*elemento, *elemento_encontrado);
	pa2m_afirmar(
		lista_cantidad(lista) == cantidad_antes_de_insertar + 1,
		"lista_insertar inserta el elemento y aumenta la cantidad de elementos en uno (Cantidad esperada = %i | Obtenida = %i)",
		cantidad_antes_de_insertar + 1, lista_cantidad(lista));
	pa2m_afirmar(
		*elemento_anterior_antes_de_insertar ==
			*elemento_anterior_despues_de_insertar,
		"El elemento anterior al insertado es el esperado (Esperado = %i | Obtenido = %i)",
		*elemento_anterior_antes_de_insertar,
		*elemento_anterior_despues_de_insertar);
	pa2m_afirmar(
		*elemento_siguiente_antes_de_insertar ==
			*elemento_siguiente_despues_de_insertar,
		"El elemento siguiente al insertado es el esperado (Esperado = %i | Obtenido = %i)",
		*elemento_siguiente_antes_de_insertar,
		*elemento_siguiente_despues_de_insertar);
	lista_destruir_todo(lista, free);
}

void lista_insertar_devuelve_false_con_posicion_cero_en_lista_vacia()
{
	lista_t *lista = lista_crear();
	int numero = 1;
	int *elemento = &numero;
	size_t cantidad_antes_de_insertar = lista_cantidad(lista);
	bool insertado = lista_insertar(lista, elemento, 0);
	pa2m_afirmar(
		!insertado,
		"lista_insertar devuelve false si se pasa la posicion 0 en una lista vacia");
	pa2m_afirmar(
		lista_cantidad(lista) == cantidad_antes_de_insertar,
		"lista_insertar no inserta el elemento y no aumenta la cantidad de elementos (Cantidad esperada = %i | Obtenida = %i)",
		cantidad_antes_de_insertar, lista_cantidad(lista));
	lista_destruir(lista);
}

void lista_insertar_devuelve_true_si_se_inserta_en_la_ultima_posicion()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 15; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	int *elemento_anterior_antes_de_insertar =
		lista_buscar_elemento(lista, 13);
	int *elemento_siguiente_antes_de_insertar =
		lista_buscar_elemento(lista, 14);
	int *elemento = malloc(sizeof(int));
	if (!elemento) {
		return;
	}
	*elemento = 50;
	bool insertado = lista_insertar(lista, elemento, 14);
	int *elemento_encontrado = lista_buscar_elemento(lista, 14);
	int *elemento_anterior_despues_de_insertar =
		lista_buscar_elemento(lista, 13);
	int *elemento_siguiente_despues_de_insertar =
		lista_buscar_elemento(lista, 15);
	pa2m_afirmar(
		insertado,
		"lista_insertar devuelve true si se pasa la ultima posicion");
	pa2m_afirmar(
		*elemento_encontrado == *elemento,
		"lista_insertar inserta el elemento correcto en la posicion indicada (Esperado = %i | Obtenido = %i)",
		*elemento, *elemento_encontrado);
	pa2m_afirmar(
		*elemento_anterior_antes_de_insertar ==
			*elemento_anterior_despues_de_insertar,
		"El elemento anterior al insertado es el esperado (Esperado = %i | Obtenido = %i)",
		*elemento_anterior_antes_de_insertar,
		*elemento_anterior_despues_de_insertar);
	pa2m_afirmar(
		*elemento_siguiente_antes_de_insertar ==
			*elemento_siguiente_despues_de_insertar,
		"El elemento siguiente al insertado es el esperado (Esperado = %i | Obtenido = %i)",
		*elemento_siguiente_antes_de_insertar,
		*elemento_siguiente_despues_de_insertar);
	lista_destruir_todo(lista, free);
}

void lista_insertar_devuelve_false_si_posicion_no_existe()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 30; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	int numero = 100;
	int *elemento = &numero;
	bool insertado = lista_insertar(lista, elemento, 30);
	bool insertado2 = lista_insertar(lista, elemento, 31);
	bool insertado3 = lista_insertar(lista, elemento, 32);
	pa2m_afirmar(!(insertado && insertado2 && insertado3),
		     "lista_insertar devuelve false si la posicion no existe");
	lista_destruir_todo(lista, free);
}

void lista_eliminar_elemento_devuelve_null_si_lista_es_null()
{
	void *eliminado = lista_eliminar_elemento(NULL, 0);
	pa2m_afirmar(!eliminado,
		     "lista_eliminar_elemento devuelve NULL si lista es NULL");
}

void lista_eliminar_elemento_devuelve_null_si_posicion_es_cero_en_lista_vacia()
{
	lista_t *lista = lista_crear();
	void *eliminado = lista_eliminar_elemento(lista, 0);
	pa2m_afirmar(
		!eliminado,
		"lista_eliminar_elemento devuelve NULL si se pasa la posicion cero en una lista vacia");
	lista_destruir(lista);
}

void lista_eliminar_elemento_devuelve_elemento_si_posicion_es_cero_en_lista_con_un_elemento()
{
	lista_t *lista = lista_crear();
	int *elemento = malloc(sizeof(int));
	if (!elemento) {
		return;
	}
	*elemento = 10;
	lista_agregar(lista, elemento);
	size_t cantidad_antes_de_eliminar = lista_cantidad(lista);
	int *eliminado = lista_eliminar_elemento(lista, 0);
	pa2m_afirmar(
		eliminado != NULL,
		"lista_eliminar_elemento no devuelve NULL si se pasa la posicion cero en una lista con un elemento");
	pa2m_afirmar(
		*elemento == *eliminado,
		"lista_eliminar_elemento devuelve el elemento esperado (Esperado = %i | Obtenido = %i)",
		*elemento, *eliminado);
	pa2m_afirmar(
		cantidad_antes_de_eliminar - 1 == lista_cantidad(lista),
		"lista_eliminar_elemento resta uno de la cantidad de elementos (Cantidad esperada = %i | Obtenida = %i)",
		cantidad_antes_de_eliminar - 1, lista_cantidad(lista));
	free(elemento);
	lista_destruir(lista);
}

void lista_eliminar_elemento_devuelve_elemento_si_posicion_existe()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 10; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	int *elemento = malloc(sizeof(int));
	if (!elemento) {
		return;
	}
	*elemento = 10;
	lista_agregar(lista, elemento);
	for (int i = 11; i < 16; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	int *elemento_anterior_antes_de_eliminar =
		lista_buscar_elemento(lista, 9);
	int *elemento_siguiente_antes_de_eliminar =
		lista_buscar_elemento(lista, 11);
	size_t cantidad_antes_de_eliminar = lista_cantidad(lista);
	int *eliminado = lista_eliminar_elemento(lista, 10);
	int *elemento_anterior_despues_de_eliminar =
		lista_buscar_elemento(lista, 9);
	int *elemento_siguiente_despues_de_eliminar =
		lista_buscar_elemento(lista, 10);
	pa2m_afirmar(
		eliminado != NULL,
		"lista_eliminar_elemento no devuelve NULL si la posicion existe");
	pa2m_afirmar(
		*elemento == *eliminado,
		"lista_eliminar_elemento devuelve el elemento esperado (Esperado = %i | Obtenido = %i)",
		*elemento, *eliminado);
	pa2m_afirmar(
		cantidad_antes_de_eliminar - 1 == lista_cantidad(lista),
		"lista_eliminar_elemento resta uno de la cantidad de elementos (Cantidad esperada = %i | Obtenida = %i)",
		cantidad_antes_de_eliminar - 1, lista_cantidad(lista));
	pa2m_afirmar(
		*elemento_anterior_antes_de_eliminar ==
			*elemento_anterior_despues_de_eliminar,
		"El elemento anterior al eliminado es el esperado (Esperado = %i | Obtenido = %i)",
		*elemento_anterior_antes_de_eliminar,
		*elemento_anterior_despues_de_eliminar);
	pa2m_afirmar(
		*elemento_siguiente_antes_de_eliminar ==
			*elemento_siguiente_despues_de_eliminar,
		"El elemento siguiente al eliminado es el esperado (Esperado = %i | Obtenido = %i)",
		*elemento_siguiente_antes_de_eliminar,
		*elemento_siguiente_despues_de_eliminar);
	free(elemento);
	lista_destruir_todo(lista, free);
}

void lista_eliminar_elemento_devuelve_elemento_si_es_la_ultima_posicion()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 15; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	int *elemento = malloc(sizeof(int));
	if (!elemento) {
		return;
	}
	*elemento = 15;
	lista_agregar(lista, elemento);
	size_t cantidad_antes_de_eliminar = lista_cantidad(lista);
	int *elemento_anterior_antes_de_eliminar =
		lista_buscar_elemento(lista, 14);
	int *eliminado = lista_eliminar_elemento(lista, 15);
	int *elemento_anterior_despues_de_eliminar =
		lista_buscar_elemento(lista, 14);
	pa2m_afirmar(
		eliminado != NULL,
		"lista_eliminar_elemento no devuelve NULL si la posicion es la ultima");
	pa2m_afirmar(
		*elemento == *eliminado,
		"lista_eliminar_elemento devuelve el elemento esperado (Esperado = %i | Obtenido = %i)",
		*elemento, *eliminado);
	pa2m_afirmar(
		cantidad_antes_de_eliminar - 1 == lista_cantidad(lista),
		"lista_eliminar_elemento resta uno de la cantidad de elementos (Cantidad esperada = %i | Obtenida = %i)",
		cantidad_antes_de_eliminar - 1, lista_cantidad(lista));
	pa2m_afirmar(
		*elemento_anterior_antes_de_eliminar ==
			*elemento_anterior_despues_de_eliminar,
		"El elemento anterior al eliminado es el esperado (Esperado = %i | Obtenido = %i)",
		*elemento_anterior_antes_de_eliminar,
		*elemento_anterior_despues_de_eliminar);
	free(elemento);
	lista_destruir_todo(lista, free);
}

void lista_buscar_posicion_devuelve_menos_uno_si_lista_es_null()
{
	int *elemento = malloc(sizeof(int));
	if (!elemento) {
		return;
	}
	*elemento = 1;
	int posicion =
		lista_buscar_posicion(NULL, elemento, comparador_numeros);
	pa2m_afirmar(posicion == -1,
		     "lista_buscar_posicion devuelve -1 si lista es NULL");
	free(elemento);
}

void lista_buscar_posicion_devuelve_menos_uno_si_comparador_es_null()
{
	lista_t *lista = lista_crear();
	int *elemento = malloc(sizeof(int));
	if (!elemento) {
		return;
	}
	*elemento = 1;
	lista_agregar(lista, elemento);

	int posicion = lista_buscar_posicion(lista, elemento, NULL);
	pa2m_afirmar(posicion == -1,
		     "lista_buscar_posicion devuelve -1 si comparador es NULL");
	lista_destruir_todo(lista, free);
}

void lista_buscar_posicion_con_comparador_de_ints_devuelve_posicion_del_elemento_si_existe()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 5; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
		int *elemento_a_buscar = malloc(sizeof(int));
		if (!elemento_a_buscar) {
			return;
		}
		*elemento_a_buscar = i;
		int posicion = lista_buscar_posicion(lista, elemento_a_buscar,
						     comparador_numeros);
		pa2m_afirmar(
			i == posicion,
			"lista_buscar_posicion con comparador de ints devuelve la posicion esperada (Esperado = %i | Obtenido = %i)",
			i, posicion);
		free(elemento_a_buscar);
	}
	lista_destruir_todo(lista, free);
}

void lista_buscar_posicion_con_comparador_de_chars_devuelve_posicion_del_elemento_si_existe()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 5; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = pasar_a_letra(i);
		lista_agregar(lista, elemento);
		int *elemento_a_buscar = malloc(sizeof(int));
		if (!elemento_a_buscar) {
			return;
		}
		*elemento_a_buscar = pasar_a_letra(i);
		int posicion = lista_buscar_posicion(lista, elemento_a_buscar,
						     comparador_chars);
		pa2m_afirmar(
			i == posicion,
			"lista_buscar_posicion con comparador de chars devuelve la posicion esperada (Esperado = %i | Obtenido = %i)",
			i, posicion);
		free(elemento_a_buscar);
	}
	lista_destruir_todo(lista, free);
}

void lista_buscar_posicion_con_comparador_de_strings_devuelve_posicion_del_elemento_si_existe()
{
	lista_t *lista = lista_crear();
	char **lista_strings = malloc(sizeof(char *) * 5);
	lista_strings[0] = "asdasdsad";
	lista_strings[1] = "qweqweqwewq";
	lista_strings[2] = "zxczxczxcz";
	lista_strings[3] = "tyutyutyuty";
	lista_strings[4] = "ghjghjghjghj";
	for (int i = 0; i < 5; i++) {
		lista_agregar(lista, lista_strings[i]);
		int posicion = lista_buscar_posicion(lista, lista_strings[i],
						     comparador_strings);
		pa2m_afirmar(
			i == posicion,
			"lista_buscar_posicion con comparador de strings devuelve la posicion esperada (Esperado = %i | Obtenido = %i)",
			i, posicion);
	}
	free(lista_strings);
	lista_destruir(lista);
}

void lista_con_cada_elemento_devuelve_cero_si_lista_es_null()
{
	size_t cantidad_aplicada = lista_con_cada_elemento(NULL, pasar, NULL);
	pa2m_afirmar(cantidad_aplicada == 0,
		     "lista_con_cada_elemento devuelve 0 si lista es NULL");
}

void lista_con_cada_elemento_devuelve_cero_si_f_es_null()
{
	lista_t *lista = lista_crear();
	size_t cantidad_aplicada = lista_con_cada_elemento(lista, NULL, NULL);
	pa2m_afirmar(cantidad_aplicada == 0,
		     "lista_con_cada_elemento devuelve 0 si f es NULL");
	free(lista);
}

void lista_con_cada_elemento_recorre_toda_la_lista()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 500; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	size_t cantidad_aplicada = lista_con_cada_elemento(lista, pasar, NULL);
	pa2m_afirmar(
		lista_cantidad(lista) == cantidad_aplicada,
		"lista_con_cada_elemento recorre toda la lista si se pasa una funcion que siempre devuelve true (Cantidad esperada: %i | Cantidad obtenida: %i)",
		lista_cantidad(lista), cantidad_aplicada);
	lista_destruir_todo(lista, free);
}

void lista_con_cada_elemento_recorre_la_lista_hasta_que_f_devuelve_false()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 15; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	int *invalido = malloc(sizeof(int));
	if (!invalido) {
		return;
	}
	*invalido = 5;
	size_t cantidad_esperada = 6;
	size_t cantidad_aplicada =
		lista_con_cada_elemento(lista, pasar_si_es_valido, invalido);
	pa2m_afirmar(
		cantidad_esperada == cantidad_aplicada,
		"lista_con_cada_elemento recorre la lista hasta que la funcion devuelve false (Cantidad esperada: %i | Cantidad obtenida: %i)",
		cantidad_esperada, cantidad_aplicada);
	free(invalido);
	lista_destruir_todo(lista, free);
}

void lista_iterador_crear_devuelve_null_si_lista_es_null()
{
	lista_iterador_t *iterador = lista_iterador_crear(NULL);
	pa2m_afirmar(!iterador,
		     "lista_iterador_crear devuelve NULL si lista es NULL");
}

void lista_iterador_crear_con_lista_vacia()
{
	lista_t *lista = lista_crear();
	lista_iterador_t *iterador = lista_iterador_crear(lista);
	void *elemento_actual = lista_iterador_obtener_actual(iterador);

	pa2m_afirmar(
		iterador != NULL,
		"lista_iterador_crear no devuelve NULL si se le pasa una lista vacia");
	pa2m_afirmar(
		!elemento_actual,
		"lista_iterador_obtener_actual devuelve NULL en lista vacia");
	pa2m_afirmar(
		!lista_iterador_hay_mas_elementos(iterador),
		"lista_iterador_hay_mas_elementos devuelve false en lista vacia");

	lista_iterador_siguiente(iterador);
	void *elemento_actual2 = lista_iterador_obtener_actual(iterador);
	pa2m_afirmar(!elemento_actual2,
		     "lista_iterador_siguiente no hace nada en lista vacia");

	lista_destruir_todo(lista, free);
	lista_iterador_destruir(iterador);
}

void lista_iterador_con_lista_con_elementos()
{
	lista_t *lista = lista_crear();
	for (int i = 0; i < 15; i++) {
		int *elemento = malloc(sizeof(int));
		if (!elemento) {
			return;
		}
		*elemento = i;
		lista_agregar(lista, elemento);
	}
	lista_iterador_t *iterador = lista_iterador_crear(lista);
	pa2m_afirmar(
		iterador != NULL,
		"lista_iterador_crear no devuelve NULL si se le pasa una lista con elementos");
	size_t i = 0;
	for (; lista_iterador_hay_mas_elementos(iterador);
	     lista_iterador_siguiente(iterador)) {
		int *elemento_actual = lista_iterador_obtener_actual(iterador);
		int *elemento_actual_lista = lista_buscar_elemento(lista, i);
		pa2m_afirmar(
			*elemento_actual_lista == *elemento_actual,
			"lista_iterador_obtener_actual devuelve el elemento esperado (Esperado: %i | Obtenido: %i)",
			*elemento_actual_lista, *elemento_actual);
		i++;
	}

	pa2m_afirmar(
		i == lista_cantidad(lista),
		"El iterador recorrio la cantidad esperada de elementos (Cantidad esperada: %i | Cantidad obtenida: %i)",
		lista_cantidad(lista), i);

	lista_iterador_destruir(iterador);
	lista_destruir_todo(lista, free);
}

void pila_crear_devuelve_pila_vacia()
{
	pila_t *pila = pila_crear();
	pa2m_afirmar(pila != NULL, "pila_crear no devuelve NULL");
	pa2m_afirmar(pila_cantidad(pila) == 0,
		     "pila_crear devuelve pila vacia");
	pa2m_afirmar(!pila_desapilar(pila),
		     "pila_desapilar devuelve NULL en pila vacia");
	pa2m_afirmar(!pila_ver_primero(pila),
		     "pila_ver_primero devuelve NULL en pila vacia");
	pila_destruir(pila);
}

void pila_apilar_y_desapilar_pruebas()
{
	pila_t *pila = pila_crear();
	int numero = 1;
	int *elemento = &numero;
	bool apilado = pila_apilar(pila, elemento);
	pa2m_afirmar(apilado, "Se apila un elemento");
	pa2m_afirmar(pila_cantidad(pila) == 1,
		     "La cantidad es la esperada (Esperada: 1 | Obtenida: %i)",
		     pila_cantidad(pila));
	int *desapilado = pila_desapilar(pila);
	pa2m_afirmar(
		*elemento == *desapilado,
		"pila_desapilar devuelve el ultimo elemento apilado (Esperado: %i | Obtenido: %i)",
		*elemento, *desapilado);
	pa2m_afirmar(pila_cantidad(pila) == 0,
		     "La cantidad es la esperada (Esperada: 0 | Obtenida: %i)",
		     pila_cantidad(pila));
	pa2m_afirmar(!pila_desapilar(pila), "pila_desapilar devuelve NULL");
	int numero2 = 2;
	int *elemento2 = &numero2;
	int numero3 = 3;
	int *elemento3 = &numero3;
	bool apilado2 = pila_apilar(pila, elemento2);
	bool apilado3 = pila_apilar(pila, elemento3);
	pa2m_afirmar(apilado2 && apilado3, "Se apilan dos elementos");
	pa2m_afirmar(pila_cantidad(pila) == 2,
		     "La cantidad es la esperada (Esperada: 2 | Obtenida: %i)",
		     pila_cantidad(pila));
	int *tope = pila_ver_primero(pila);
	pa2m_afirmar(
		*tope == *elemento3,
		"pila_ver_primero devuelve el ultimo elemento apilado (Esperado: %i | Obtenido: %i)",
		*tope, *elemento3);
	desapilado = pila_desapilar(pila);
	pa2m_afirmar(
		*elemento3 == *desapilado,
		"pila_desapilar devuelve el ultimo elemento apilado (Esperado: %i | Obtenido: %i)",
		*elemento3, *desapilado);
	pa2m_afirmar(pila_cantidad(pila) == 1,
		     "La cantidad es la esperada (Esperada: 1 | Obtenida: %i)",
		     pila_cantidad(pila));
	desapilado = pila_desapilar(pila);
	pa2m_afirmar(
		*elemento2 == *desapilado,
		"pila_desapilar devuelve el ultimo elemento apilado (Esperado: %i | Obtenido: %i)",
		*elemento2, *desapilado);
	pa2m_afirmar(pila_cantidad(pila) == 0,
		     "La cantidad es la esperada (Esperada: 0 | Obtenida: %i)",
		     pila_cantidad(pila));
	tope = pila_ver_primero(pila);
	pa2m_afirmar(!tope, "pila_ver_primero devuelve NULL");
	pila_destruir(pila);
}

void pila_funciones_con_punteros_null()
{
	pa2m_afirmar(pila_cantidad(NULL) == 0,
		     "pila_cantidad devuelve 0 si pila es NULL");
	pa2m_afirmar(!pila_apilar(NULL, NULL),
		     "pila_apilar devuelve false si pila es NULL");
	pa2m_afirmar(!pila_desapilar(NULL),
		     "pila_desapilar devuelve NULL si pila es NULL");
	pa2m_afirmar(!pila_ver_primero(NULL),
		     "pila_ver_primero devuelve NULL si pila es NULL");
}

void cola_crear_devuelve_cola_vacia()
{
	cola_t *cola = cola_crear();
	pa2m_afirmar(cola != NULL, "cola_crear no devuelve NULL");
	pa2m_afirmar(cola_cantidad(cola) == 0,
		     "cola_crear devuelve cola vacia");
	pa2m_afirmar(!cola_desencolar(cola),
		     "cola_desencolar devuelve NULL en cola vacia");
	pa2m_afirmar(!cola_ver_primero(cola),
		     "cola_ver_primero devuelve NULL en cola vacia");
	cola_destruir(cola);
}

void cola_encolar_y_desencolar_pruebas()
{
	cola_t *cola = cola_crear();
	int numero = 1;
	int *elemento = &numero;
	bool encolado = cola_encolar(cola, elemento);
	pa2m_afirmar(encolado, "Se encola un elemento");
	pa2m_afirmar(cola_cantidad(cola) == 1,
		     "La cantidad es la esperada (Esperada: 1 | Obtenida: %i)",
		     cola_cantidad(cola));
	int *desencolado = cola_desencolar(cola);
	pa2m_afirmar(
		*elemento == *desencolado,
		"cola_desencolar devuelve el primer elemento encolado (Esperado: %i | Obtenido: %i)",
		*elemento, *desencolado);
	pa2m_afirmar(cola_cantidad(cola) == 0,
		     "La cantidad es la esperada (Esperada: 0 | Obtenida: %i)",
		     cola_cantidad(cola));
	pa2m_afirmar(!cola_desencolar(cola), "cola_desencolar devuelve NULL");
	int numero2 = 2;
	int *elemento2 = &numero2;
	int numero3 = 3;
	int *elemento3 = &numero3;
	bool encolado2 = cola_encolar(cola, elemento2);
	bool encolado3 = cola_encolar(cola, elemento3);
	pa2m_afirmar(encolado2 && encolado3, "Se encolan dos elementos");
	pa2m_afirmar(cola_cantidad(cola) == 2,
		     "La cantidad es la esperada (Esperada: 2 | Obtenida: %i)",
		     cola_cantidad(cola));
	int *frente = cola_ver_primero(cola);
	pa2m_afirmar(
		*frente == *elemento2,
		"cola_ver_primero devuelve el primer elemento encolado (Esperado: %i | Obtenido: %i)",
		*elemento2, *frente);
	desencolado = cola_desencolar(cola);
	pa2m_afirmar(
		*elemento2 == *desencolado,
		"cola_desencolar devuelve el primer elemento encolado (Esperado: %i | Obtenido: %i)",
		*elemento2, *desencolado);
	pa2m_afirmar(cola_cantidad(cola) == 1,
		     "La cantidad es la esperada (Esperada: 1 | Obtenida: %i)",
		     cola_cantidad(cola));
	desencolado = cola_desencolar(cola);
	pa2m_afirmar(
		*elemento3 == *desencolado,
		"cola_desencolar devuelve el elemento esperado (Esperado: %i | Obtenido: %i)",
		*elemento3, *desencolado);
	pa2m_afirmar(cola_cantidad(cola) == 0,
		     "La cantidad es la esperada (Esperada: 0 | Obtenida: %i)",
		     cola_cantidad(cola));
	frente = cola_ver_primero(cola);
	pa2m_afirmar(!frente, "cola_ver_primero devuelve NULL");
	cola_destruir(cola);
}

void cola_funciones_con_punteros_null()
{
	pa2m_afirmar(cola_cantidad(NULL) == 0,
		     "cola_cantidad devuelve 0 si cola es NULL");
	pa2m_afirmar(!cola_encolar(NULL, NULL),
		     "cola_encolar devuelve false si cola es NULL");
	pa2m_afirmar(!cola_desencolar(NULL),
		     "cola_desencolar devuelve NULL si cola es NULL");
	pa2m_afirmar(!cola_ver_primero(NULL),
		     "cola_ver_primero devuelve NULL si cola es NULL");
}

int main()
{
	pa2m_nuevo_grupo("Pruebas de lista_crear");
	lista_crear_devuelve_lista_vacia();

	pa2m_nuevo_grupo("Pruebas de lista_agregar");
	lista_agregar_devuelve_false_si_lista_o_dato_es_null();
	lista_agregar_elemento_en_lista_vacia();
	lista_agregar_varios_elementos_en_lista_vacia();
	lista_agregar_varios_elementos_de_distinto_tipo_en_lista_vacia();

	pa2m_nuevo_grupo("Pruebas de lista_buscar_elemento");
	lista_buscar_elemento_devuelve_null_con_posicion_invalida();
	lista_buscar_elemento_devuelve_elemento_con_posicion_valida();

	pa2m_nuevo_grupo("Pruebas de lista_insertar");
	lista_insertar_devuelve_false_si_lista_es_null();
	lista_insertar_devuelve_true_si_posicion_existe();
	lista_insertar_devuelve_false_con_posicion_cero_en_lista_vacia();
	lista_insertar_devuelve_true_si_se_inserta_en_la_ultima_posicion();
	lista_insertar_devuelve_false_si_posicion_no_existe();

	pa2m_nuevo_grupo("Pruebas de lista_eliminar_elemento");
	lista_eliminar_elemento_devuelve_null_si_lista_es_null();
	lista_eliminar_elemento_devuelve_null_si_posicion_es_cero_en_lista_vacia();
	lista_eliminar_elemento_devuelve_elemento_si_posicion_es_cero_en_lista_con_un_elemento();
	lista_eliminar_elemento_devuelve_elemento_si_posicion_existe();
	lista_eliminar_elemento_devuelve_elemento_si_es_la_ultima_posicion();

	pa2m_nuevo_grupo("Pruebas de lista_buscar_posicion");
	lista_buscar_posicion_devuelve_menos_uno_si_lista_es_null();
	lista_buscar_posicion_devuelve_menos_uno_si_comparador_es_null();
	lista_buscar_posicion_con_comparador_de_ints_devuelve_posicion_del_elemento_si_existe();
	lista_buscar_posicion_con_comparador_de_chars_devuelve_posicion_del_elemento_si_existe();
	lista_buscar_posicion_con_comparador_de_strings_devuelve_posicion_del_elemento_si_existe();

	pa2m_nuevo_grupo("Pruebas de lista_con_cada_elemento");
	lista_con_cada_elemento_devuelve_cero_si_lista_es_null();
	lista_con_cada_elemento_devuelve_cero_si_f_es_null();
	lista_con_cada_elemento_recorre_toda_la_lista();
	lista_con_cada_elemento_recorre_la_lista_hasta_que_f_devuelve_false();

	pa2m_nuevo_grupo("Pruebas del iterador");
	lista_iterador_crear_devuelve_null_si_lista_es_null();
	lista_iterador_crear_con_lista_vacia();
	lista_iterador_con_lista_con_elementos();

	pa2m_nuevo_grupo("Pruebas de pila_crear");
	pila_crear_devuelve_pila_vacia();

	pa2m_nuevo_grupo("Pruebas de pila_apilar y pila_desapilar");
	pila_apilar_y_desapilar_pruebas();

	pa2m_nuevo_grupo("Pruebas de funciones de pila con punteros NULL");
	pila_funciones_con_punteros_null();

	pa2m_nuevo_grupo("Pruebas de cola_crear");
	cola_crear_devuelve_cola_vacia();

	pa2m_nuevo_grupo("Pruebas de cola_encolar y cola_desencolar");
	cola_encolar_y_desencolar_pruebas();

	pa2m_nuevo_grupo("Pruebas de funciones de cola con punteros NULL");
	cola_funciones_con_punteros_null();

	return pa2m_mostrar_reporte();
}
