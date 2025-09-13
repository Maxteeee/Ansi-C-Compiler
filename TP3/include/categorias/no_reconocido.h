#ifndef NO_RECONOCIDO_H
#define NO_RECONOCIDO_H

#include "../sintaxis.h"
#include "../utils.h"
#include <stdio.h>

typedef enum {
    NO_REC_SINTAXIS,
    NO_REC_TOKEN
} no_rec_t;

extern ListaUnidadSintactica lista_no_reconocidos;

UnidadSintactica US_crear_no_reconocido(uint32_t tipo, char* lexema, Ubicacion ubicacion);

void imprimir_no_reconocidos(FILE *out);
const ListaUnidadSintactica* obtener_lista_no_reconocidos(void);

#endif


