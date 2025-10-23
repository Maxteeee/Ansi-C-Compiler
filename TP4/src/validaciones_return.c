#include "../include/validaciones_return.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int tipos_compatibles_return(const char* tipoReturn, const char* tipoEsperado) {
    if (!tipoReturn || !tipoEsperado) return 0;
    if (strcmp(tipoReturn, tipoEsperado) == 0) return 1;
    if (strcmp(tipoReturn, "int") == 0 && strcmp(tipoEsperado, "long") == 0) return 1;
    if (strcmp(tipoReturn, "float") == 0 && strcmp(tipoEsperado, "double") == 0) return 1;
    if (strcmp(tipoReturn, "unsigned int") == 0 && strcmp(tipoEsperado, "int") == 0) return 1;
    return 0;
}

void validar_return_sin_valor(Ubicacion ubicacion_return) {
    UnidadSintactica* func = TS_obtener_info_funcion_actual();
    
    if (!func) {
        agregar_error_semantico(ubicacion_return.linea, ubicacion_return.columna,
            "sentencia 'return' fuera de una funcion", NULL);
        return;
    }
    
    if (strcmp(func->tipoRetorno, "void") != 0) {
        char* msg = strdup("'return' sin valor en una funcion que no retorna void");
        char* nota = malloc(256);
        sprintf(nota, "declarado aqui: %d:%d",
                func->ubicacion.linea,
                func->ubicacion.columna);
        agregar_error_semantico(ubicacion_return.linea, ubicacion_return.columna, msg, nota);
        free(msg);
        free(nota);
    }
}

void validar_return_con_valor(const char* tipo_expresion, Ubicacion ubicacion_expresion, Ubicacion ubicacion_return) {
    UnidadSintactica* func = TS_obtener_info_funcion_actual();
    
    if (!func) {
        agregar_error_semantico(ubicacion_return.linea, ubicacion_return.columna,
            "sentencia 'return' fuera de una funcion", NULL);
        return;
    }
    
    char* tipoReal = NULL;
    if (TS_es_identificador(tipo_expresion)) {
        tipoReal = strdup(TS_buscar_tipo(tipo_expresion));
    } else {
        tipoReal = strdup(tipo_expresion);
    }
    
    const char* tipoEsperado = func->tipoRetorno;
    
    if (strcmp(tipoEsperado, "void") != 0 && !tipos_compatibles_return(tipoReal, tipoEsperado)) {
        char* msg = malloc(256);
        sprintf(msg, "Incompatibilidad de tipos al retornar el tipo '%s' pero se esperaba '%s'",
                tipoReal, tipoEsperado);
        agregar_error_semantico(ubicacion_expresion.linea, ubicacion_expresion.columna, msg, NULL);
        free(msg);
    }
    
    free(tipoReal);
}

