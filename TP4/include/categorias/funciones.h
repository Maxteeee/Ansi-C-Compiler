#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "../utils.h"
#include "../ts.h"
#include <stdio.h>

typedef enum {
    FUNC_PROTOTIPO,
    FUNC_DEFINICION
} func_t;


UnidadSintactica US_crear_funcion(char* nombre, uint32_t tipo, char* tipoRetorno, ElementoEntrada *parametros, uint32_t cantidadParametros, Ubicacion ubicacion);

ElementoEntrada EE_crear_elemento_entrada(char* tipo, char* nombre);

int funciones_tipos_compatibles(const UnidadSintactica* f1, const UnidadSintactica* f2);


#endif


