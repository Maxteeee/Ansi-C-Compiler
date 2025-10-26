#ifndef VALIDACIONES_INVOCACION_H
#define VALIDACIONES_INVOCACION_H

#include "../ts.h"
#include "../errores_semanticos.h"

char* validar_invocacion_funcion(const char* nombreFuncion, ElementoEntrada* args, int first_line, int first_column, int arg_line, int arg_column);

char* validar_identificador_argumento(const char* nombre, int linea, int columna);

#endif // VALIDACIONES_INVOCACION_H
