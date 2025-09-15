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
    char* tipo;     // Tipo de parámetro/variable: "int", "float", "long", etc.
    char*  nombre;     // Nombre de parámetro/variable: "base", "exp", "x", etc.
} ElementoEntrada;

typedef struct {
    Ubicacion ubicacion;           // línea y columna usadas en todas partes
    categoria_t categoria;         // Expresión, Declaración, Sentencia, DefiniciónExterna, NoReconocido
    uint32_t tipo;              // mapea al enum específico de la categoría (ej., sent_t, func_t, expr_t, no_rec_t)
    char* lexema;          // forma textual para identificadores, literales, tokens crudos, nombres de función
    char* tipoRetorno;      // tipo de retorno para funciones, tipo de variable para declaraciones
    union {
        struct {
            ElementoEntrada *parametros;   // array de parámetros (solo funciones), variables (solo declaraciones)
            uint32_t cantidadParametros;        // número de parámetros/variables (0 si no aplica) - Ver si hace falta o lo podemos eliminar
        };
    };
} UnidadSintactica;


#endif
