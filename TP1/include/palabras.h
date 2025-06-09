#ifndef PALABRAS_H
#define PALABRAS_H

#include "automata.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <ctype.h>

#define MAX_PALABRAS 50
#define MAX_LONGITUD 30

typedef struct {
    char valor[MAX_LONGITUD];
    tipo_constante_t tipo;
} palabra_t;

int leer_palabras(FILE* archivo, palabra_t palabras[]);
void mostrar_resultados(palabra_t palabras[], int num_palabras);
void limpiar_token(char* token);

#endif