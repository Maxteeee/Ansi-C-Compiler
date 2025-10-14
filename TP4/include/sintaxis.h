#ifndef SINTAXIS_H
#define SINTAXIS_H

#include "general.h"
#include <stddef.h>
#include <string.h>
#include <stdint.h>

typedef enum {
    CAT_EXPRESION,
    CAT_DECLARACION,
    CAT_SENTENCIA,
    CAT_DEFINICION_EXTERNA,
    CAT_NO_RECONOCIDO
} categoria_t;

typedef struct {
    char* tipo;     
    char*  nombre;     
} ElementoEntrada;

typedef struct {
    Ubicacion ubicacion;           
    categoria_t categoria;         
    uint32_t tipo;              
    char* lexema;          
    char* tipoRetorno;      
    union {
        struct {
            ElementoEntrada *parametros;   
            uint32_t cantidadParametros;
        };
    };
} UnidadSintactica;


#endif
