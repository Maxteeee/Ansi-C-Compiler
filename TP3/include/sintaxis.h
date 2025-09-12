#ifndef SINTAXIS_H
#define SINTAXIS_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    uint32_t linea;
    uint32_t columna;
} Ubicacion;

typedef enum {
    CAT_EXPRESION,
    CAT_DECLARACION,
    CAT_SENTENCIA,
    CAT_DEFINICION_EXTERNA,
    CAT_NO_RECONOCIDO
} categoria_t;

typedef enum {
    EXPR_PRIMARIA,       // identificadores, constantes, strings, paréntesis
    EXPR_POSTFIJA,       // llamadas, ++, --
    EXPR_UNARIA,         // +, -, ++id, --id
    EXPR_ADITIVA,        // +, -
    EXPR_MULTIPLICATIVA, // *, /
    EXPR_COMPARACION,    // <, >, <=, >=, ==, !=
    EXPR_LOGICA,         // &&, ||
    EXPR_ASIGNACION      // =, +=, -=, *=, /=
} expresion_t;

typedef enum {
    SENT_EXPR,
    SENT_COMPUESTA,
    SENT_IF,
    SENT_IF_ELSE,
    SENT_SWITCH,
    SENT_WHILE,
    SENT_DO_WHILE,
    SENT_FOR,
    SENT_CASE,
    SENT_DEFAULT,
    SENT_CONTINUE,
    SENT_BREAK,
    SENT_RETURN
} sent_t;

typedef enum {
    FUNC_PROTOTIPO,
    FUNC_DEFINICION
} func_t;

typedef enum {
    NO_REC_SINTAXIS,
    NO_REC_TOKEN
} no_rec_t;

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
    ElementoEntrada *parametros;   // array de parámetros (solo funciones), variables (solo declaraciones)
    uint32_t cantidadParametros;        // número de parámetros/variables (0 si no aplica) - Ver si hace falta o lo podemos eliminar
} UnidadSintactica;


#endif
