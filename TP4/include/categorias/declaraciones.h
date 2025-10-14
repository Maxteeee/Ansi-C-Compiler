#ifndef DECLARACIONES_H
#define DECLARACIONES_H

#include "../sintaxis.h"
#include "../utils.h"
#include <stdio.h>

extern ListaUnidadSintactica lista_declaraciones;

UnidadSintactica US_crear_declaracion_variable(char* tipoVariable, char* nombreVariable, Ubicacion ubicacion);

void imprimir_declaraciones(FILE *out);
const ListaUnidadSintactica* obtener_lista_declaraciones(void);

#endif


