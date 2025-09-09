#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "../sintaxis.h"
#include "../utils.h"
#include <stdio.h>

extern ListaUnidadSintactica lista_funciones;

UnidadSintactica US_crear_funcion(StringView nombre, uint32_t tipo, StringView tipoRetorno, 
                              ElementoEntrada *parametros, uint32_t cantidadParametros, Ubicacion ubicacion);

ElementoEntrada EE_crear_elemento_entrada(StringView tipo, StringView nombre);

void imprimir_funciones(FILE *out);
const ListaUnidadSintactica* obtener_lista_funciones(void);

#endif


