#ifndef VALIDACIONES_RETURN_H
#define VALIDACIONES_RETURN_H

#include "../general.h"
#include "../ts.h"
#include "../errores_semanticos.h"

void validar_return_sin_valor(Ubicacion ubicacion_return);
void validar_return_con_valor(const char* tipo_expresion, Ubicacion ubicacion_expresion, Ubicacion ubicacion_return);
int tipos_compatibles_return(const char* tipoReturn, const char* tipoEsperado);

#endif

