#ifndef UTILS_H
#define UTILS_H

#include "./sintaxis.h"

typedef struct {
    UnidadSintactica *items;
    size_t longitud;
    size_t capacidad;
} ListaUnidadSintactica;

void iniciar_lista(ListaUnidadSintactica *lista);
void agregar_elemento_lista(ListaUnidadSintactica *lista, UnidadSintactica elemento);
void liberar_memoria_lista(ListaUnidadSintactica *lista);

#endif
