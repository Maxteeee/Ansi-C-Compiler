#ifndef SENTENCIAS_H
#define SENTENCIAS_H

#include "../sintaxis.h"
#include "../utils.h"
#include <stdio.h>

typedef enum {
    SENT_EXPR,
    SENT_COMPUESTA,
    SENT_IF,
    SENT_IF_ELSE,
    SENT_SWITCH,
    SENT_WHILE,
    SENT_DO_WHILE,
    SENT_FOR,
    SENT_CASE,
    SENT_DEFAULT,
    SENT_CONTINUE,
    SENT_BREAK,
    SENT_RETURN
} sent_t;

extern ListaUnidadSintactica lista_sentencias;

UnidadSintactica US_crear_sentencia(uint32_t tipo, Ubicacion ubicacion);

void imprimir_sentencias(FILE *out);
const ListaUnidadSintactica* obtener_lista_sentencias(void);
int comparar_sentencias(const void *a, const void *b);

#endif


