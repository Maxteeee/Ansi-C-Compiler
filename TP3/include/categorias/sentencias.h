#ifndef SENTENCIAS_H
#define SENTENCIAS_H

#include "../sintaxis.h"
#include "../utils.h"
#include <stdio.h>

extern ListaUnidadSintactica lista_sentencias;

UnidadSintactica US_crear_sentencia(uint32_t tipo, Ubicacion ubicacion);

void imprimir_sentencias(FILE *out);
const ListaUnidadSintactica* obtener_lista_sentencias(void);

#endif


