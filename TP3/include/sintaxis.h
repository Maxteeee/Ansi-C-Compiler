#ifndef SINTAXIS_H
#define SINTAXIS_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint32_t linea;
    uint32_t columna;
} Ubicacion;

typedef struct {
    const char *datos;
    size_t longitud;
} StringView;

typedef enum {
    CAT_EXPRESION,
    CAT_DECLARACION,
    CAT_SENTENCIA,
    CAT_DEFINICION_EXTERNA,
    CAT_NO_RECONOCIDO
} categoria_t;

typedef enum {
    EXPR_ID,
    EXPR_CONST,
    EXPR_STRING,
    EXPR_PAREN,
    EXPR_CALL,
    EXPR_POST_INC,
    EXPR_POST_DEC,
    EXPR_PRE_INC,
    EXPR_PRE_DEC,
    EXPR_MULT,
    EXPR_ADD,
    EXPR_REL,
    EXPR_EQ,
    EXPR_AND,
    EXPR_OR,
    EXPR_ASSIGN,
    EXPR_ASSIGN_ADD,
    EXPR_ASSIGN_SUB,
    EXPR_ASSIGN_MULT,
    EXPR_ASSIGN_DIV
} expr_t;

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
    StringView tipo;     // Tipo de parámetro/variable: "int", "float", "long", etc.
    StringView nombre;     // Nombre de parámetro/variable: "base", "exp", "x", etc.
} ElementoEntrada;

typedef struct {
    Ubicacion ubicacion;           // línea y columna usadas en todas partes
    categoria_t categoria;         // Expresión, Declaración, Sentencia, DefiniciónExterna, NoReconocido
    uint32_t tipo;              // mapea al enum específico de la categoría (ej., sent_t, func_t, expr_t, no_rec_t)
    StringView lexema;          // forma textual para identificadores, literales, tokens crudos, nombres de función
    StringView tipoRetorno;      // tipo de retorno para funciones, tipo de variable para declaraciones
    ElementoEntrada *parametros;   // array de parámetros (solo funciones), variables (solo declaraciones)
    uint32_t cantidadParametros;        // número de parámetros/variables (0 si no aplica) - Ver si hace falta o lo podemos eliminar
} UnidadSintactica;

StringView crear_referencia_cadena(const char *cadena, size_t longitud);
StringView crear_cadena_desde_cstr(const char *cadena);

#endif
