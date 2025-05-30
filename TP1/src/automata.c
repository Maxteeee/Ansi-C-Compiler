#include "../include/automata.h"

estado_t tabla_transiciones[][6] = {

    { Q1, Q2, Q2, Q6, Q6, Q6 },  
    { Q3, Q3, Q6, Q6, Q4, Q6 },  
    { Q2, Q2, Q2, Q6, Q6, Q6 },  
    { Q3, Q3, Q6, Q6, Q6, Q6 },  
    { Q5, Q5, Q5, Q5, Q6, Q6 },  
    { Q5, Q5, Q5, Q5, Q6, Q6 },  
    { Q6, Q6, Q6, Q6, Q6, Q6 }

};

tipo_constante_t interpretacion_estado[] = {
    NO_RECONOCIDO,  // Q0
    OCTAL,          // Q1 
    DECIMAL,        // Q2 
    OCTAL,          // Q3 
    HEXADECIMAL,    // Q4 
    HEXADECIMAL,    // Q5 
    NO_RECONOCIDO   // Q6 
};

const char* tipo_nombres[] = {
    "NO RECONOCIDA",
    "DECIMAL",
    "OCTAL",
    "HEXADECIMAL"
};

simbolo_t clasificar_caracter(char caracter) {
    switch (caracter) {
    case '0':
        return DIGITO_0;
    case '1': case '2': case '3': case '4': case '5': case '6': case '7':
        return DIGITO_1_7;
    case '8': case '9':
        return DIGITO_8_9;
    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
        return HEXA_AF;
    case 'x': case 'X':
        return X_CHAR;
    default:
        return INVALIDO;
    }
}    

tipo_constante_t procesar_palabra(const char* palabra) {

    estado_t estado = Q0;
    int i = 0;

    while (palabra[i] != '\0') {
        simbolo_t simbolo = clasificar_caracter(palabra[i]);

        estado = tabla_transiciones[estado][simbolo];

        if (estado == Q6) {
            return NO_RECONOCIDO;
        }

        i++;
    }

    return interpretacion_estado[estado];
}