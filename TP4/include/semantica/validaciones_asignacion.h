#ifndef VALIDACIONES_ASIGNACION_H
#define VALIDACIONES_ASIGNACION_H

#include "../../include/ts.h"
#include "../../include/errores_semanticos.h"

/**
 * Verifica la validez semántica de una asignación del tipo:
 *     exp = exp
 * Retorna una copia del tipo del lado izquierdo o "error".
 */
char* validar_asignacion_lvalue(const char* izq, const char* der, unsigned int linea, unsigned int columna);

/**
 * Verifica la compatibilidad de tipos en una inicialización del tipo:
 *     tipo var = exp;
 */
void validar_asignacion_inicializacion(const char* tipoDeclarado, const char* tipoExp, unsigned int linea, unsigned int columna);

#endif
