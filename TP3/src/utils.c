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
    for (size_t i = 0; i < lista->longitud; i++) {
        UnidadSintactica *us = &lista->items[i];

        // liberar tipoRetorno y lexema
        if (us->tipoRetorno) free(us->tipoRetorno);
        if (us->lexema) free(us->lexema);

        // liberar parametros
        if (us->parametros) {
            for (uint32_t j = 0; j < us->cantidadParametros; j++) {
                if (us->parametros[j].nombre) free(us->parametros[j].nombre);
                if (us->parametros[j].tipo) free(us->parametros[j].tipo);
            }
            free(us->parametros);
        }
    }
    free(lista->items);
    lista->items = NULL;
    lista->longitud = 0;
    lista->capacidad = 0;
}

/*

void liberar_memoria_lista(ListaUnidadSintactica *lista) {
    for (size_t i = 0; i < lista->longitud; i++) {
        UnidadSintactica *us = &lista->items[i];

        if (us->lexema) free(us->lexema);
        if (us->tipoRetorno) free(us->tipoRetorno);

        for (uint32_t j = 0; j < us->cantidadParametros; j++) {
            free(us->parametros[j].nombre);
            free(us->parametros[j].tipo);
        }

        free(us->parametros);
    }

    free(lista->items);
    lista->items = NULL;
    lista->longitud = 0;
    lista->capacidad = 0;
}

*/