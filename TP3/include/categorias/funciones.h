#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "../sintaxis.h"
#include "../utils.h"
#include <stdio.h>

extern ListaUnidadSintactica lista_funciones;

UnidadSintactica US_crear_funcion(char* nombre, uint32_t tipo, char* tipoRetorno, ElementoEntrada *parametros, uint32_t cantidadParametros, Ubicacion ubicacion);

ElementoEntrada EE_crear_elemento_entrada(char* tipo, char* nombre);

void imprimir_funciones(FILE *out);
const ListaUnidadSintactica* obtener_lista_funciones(void);

#endif


