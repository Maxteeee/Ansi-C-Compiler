#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "../utils.h"
#include "../sintaxis.h"
#include <stdio.h>

typedef enum {
    FUNC_PROTOTIPO,
    FUNC_DEFINICION
} func_t;

extern ListaUnidadSintactica lista_funciones;

UnidadSintactica US_crear_funcion(char* nombre, uint32_t tipo, char* tipoRetorno, ElementoEntrada *parametros, uint32_t cantidadParametros, Ubicacion ubicacion);

ElementoEntrada EE_crear_elemento_entrada(char* tipo, char* nombre);

void imprimir_funciones(FILE *out);
const ListaUnidadSintactica* obtener_lista_funciones(void);

#endif


