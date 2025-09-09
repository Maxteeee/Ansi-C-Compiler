#ifndef EXPRESIONES_H
#define EXPRESIONES_H

#include "../sintaxis.h"
#include "../utils.h"
#include <stdio.h>

extern ListaUnidadSintactica lista_expresiones;

UnidadSintactica US_crear_expresion(uint32_t tipo, Ubicacion ubicacion, StringView lexema);

void imprimir_expresiones(FILE *out);
const ListaUnidadSintactica* obtener_lista_expresiones(void);

#endif


