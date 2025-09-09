#include "../include/utils.h"
#include <stdlib.h>

void iniciar_lista(ListaUnidadSintactica *lista) {
    lista->items = NULL;
    lista->longitud = 0;
    lista->capacidad = 0;
}

void agregar_elemento_lista(ListaUnidadSintactica *lista, UnidadSintactica elemento) {
    if (lista->longitud >= lista->capacidad) {
        size_t nueva_capacidad = lista->capacidad == 0 ? 8 : lista->capacidad * 2;
        UnidadSintactica *new_items = realloc(lista->items, nueva_capacidad * sizeof(UnidadSintactica));
        if (!new_items) {
            return;
        }
        lista->items = new_items;
        lista->capacidad = nueva_capacidad;
    }
    
    lista->items[lista->longitud] = elemento;
    lista->longitud++;
}

void liberar_memoria_lista(ListaUnidadSintactica *lista) {
    // Liberar arrays de parámetros para funciones y declaraciones
    for (size_t i = 0; i < lista->longitud; i++) {
        if (lista->items[i].parametros != NULL) {
            free(lista->items[i].parametros);
        }
    }
    
    free(lista->items);
    lista->items = NULL;
    lista->longitud = 0;
    lista->capacidad = 0;
}
