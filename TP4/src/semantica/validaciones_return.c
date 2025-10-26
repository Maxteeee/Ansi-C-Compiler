#include "../../include/semantica/validaciones_return.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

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
    
    const char* tipoReal = NULL;
    
    if (TS_es_identificador(tipo_expresion)) {
        tipoReal = TS_obtener_tipo_completo(tipo_expresion);
    }
    
    if (!tipoReal && func->parametros) {
        for (uint32_t i = 0; i < func->cantidadParametros; i++) {
            if (func->parametros[i].nombre && strcmp(func->parametros[i].nombre, tipo_expresion) == 0) {
                tipoReal = func->parametros[i].tipo;
                break;
            }
        }
    }
    
    if (!tipoReal) {
        tipoReal = tipo_expresion;
    }
    
    int esIdentificadorNoEncontrado = (tipoReal == tipo_expresion) && 
                                       strchr(tipo_expresion, '*') == NULL && 
                                       strchr(tipo_expresion, '(') == NULL;
    
    if (!esIdentificadorNoEncontrado && strcmp(func->tipoRetorno, "void") != 0 && !TS_tipos_compatibles(tipoReal, func->tipoRetorno)) {
        char* msg = malloc(256);
        sprintf(msg, "Incompatibilidad de tipos al retornar el tipo '%s' pero se esperaba '%s'",
                tipoReal, func->tipoRetorno);
        agregar_error_semantico(ubicacion_expresion.linea, ubicacion_expresion.columna, msg, NULL);
    }
}

