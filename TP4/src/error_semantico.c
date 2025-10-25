#include <stdlib.h>
#include <string.h>
#include "../include/errores_semanticos.h"

static struct {
    ErrorSemantico* items;
    size_t longitud;
    size_t capacidad;
} ListaErrores = { NULL, 0, 0 };

void agregar_error_semantico(unsigned int linea, unsigned int columna, const char* mensaje, const char* nota) {
    // Evitar duplicados exactos
    for (size_t i = 0; i < ListaErrores.longitud; i++) {
        ErrorSemantico* existente = &ListaErrores.items[i];
        if (existente->linea == linea &&
            existente->columna == columna &&
            strcmp(existente->mensaje, mensaje) == 0 &&
            ((!existente->nota && !nota) || (existente->nota && nota && strcmp(existente->nota, nota) == 0))) {
            return;
        }
    }

    if (ListaErrores.longitud >= ListaErrores.capacidad) {
        size_t nueva_capacidad = ListaErrores.capacidad == 0 ? 8 : ListaErrores.capacidad * 2;
        ErrorSemantico* nuevos = realloc(ListaErrores.items, nueva_capacidad * sizeof(ErrorSemantico));
        if (!nuevos) return;
        ListaErrores.items = nuevos;
        ListaErrores.capacidad = nueva_capacidad;
    }

    ErrorSemantico* e = &ListaErrores.items[ListaErrores.longitud++];
    e->linea = linea;
    e->columna = columna;
    e->mensaje = strdup(mensaje);
    e->nota = nota ? strdup(nota) : NULL;
}

void TS_imprimir_errores_semanticos(FILE* out) {
    fprintf(out, "* Listado de errores semanticos:\n");
    if (ListaErrores.longitud == 0) {
        fprintf(out, "-\n");
        return;
    }

    for (size_t i = 0; i < ListaErrores.longitud; i++) {
        ErrorSemantico* e = &ListaErrores.items[i];
        fprintf(out, "%u:%u: %s\n", e->linea, e->columna, e->mensaje);
        if (e->nota) {
            fprintf(out, "Nota: %s\n", e->nota);
        }
    }
}

void TS_liberar_errores(void) {
    for (size_t i = 0; i < ListaErrores.longitud; i++) {
        free(ListaErrores.items[i].mensaje);
        if (ListaErrores.items[i].nota) free(ListaErrores.items[i].nota);
    }
    free(ListaErrores.items);
    ListaErrores.items = NULL;
    ListaErrores.longitud = 0;
    ListaErrores.capacidad = 0;
}
