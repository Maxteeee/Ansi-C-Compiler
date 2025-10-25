#ifndef ERRORES_SEMANTICOS_H_
#define ERRORES_SEMANTICOS_H_

#include <stdio.h>

typedef struct {
    unsigned int linea;
    unsigned int columna;
    char* mensaje;
    char* nota; 
} ErrorSemantico;

void agregar_error_semantico(unsigned int linea, unsigned int columna, const char* mensaje, const char* nota);
void TS_imprimir_errores_semanticos(FILE* out);
void TS_liberar_errores(void);

#endif

