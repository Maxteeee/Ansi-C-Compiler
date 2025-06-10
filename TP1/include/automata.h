#ifndef AUTOMATA_H
#define AUTOMATA_H

typedef enum {
    Q0,
    Q1,
    Q2,
    Q3,
    Q4,
    Q5,
    Q6
} estado_t;

typedef enum {
    DIGITO_0,
    DIGITO_1_7,
    DIGITO_8_9,
    HEXA_AF,
    X_CHAR,
    INVALIDO
} simbolo_t;

typedef enum {
    NO_RECONOCIDO,
    DECIMAL,
    OCTAL,
    HEXADECIMAL
} tipo_constante_t;

simbolo_t clasificar_caracter(char caracter);
tipo_constante_t procesar_palabra(const char* palabra);

extern estado_t tabla_transiciones[][6];
extern tipo_constante_t interpretacion_estado[];
extern const char* tipo_nombres[];

#endif