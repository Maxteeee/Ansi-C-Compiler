#include "../include/palabras.h"

void limpiar_token(char* token) {

    int i, j;
    for (i = 0, j = 0; token[i] != '\0'; i++) {

        if (token[i] != '\n' && token[i] != '\r') {
            token[j++] = token[i];
        }
        
    }
    token[j] = '\0';

}

int leer_palabras(FILE* archivo, palabra_t palabras[]) {
    char buffer[MAX_LONGITUD * MAX_PALABRAS];
    int num_palabras = 0;

    size_t bytes_leidos = fread(buffer, 1, sizeof(buffer) - 1, archivo);
    buffer[bytes_leidos] = '\0';

    char* token = strtok(buffer, ",");

    while (token != NULL && num_palabras < MAX_PALABRAS) {

        limpiar_token(token);

        strncpy(palabras[num_palabras].valor, token, MAX_LONGITUD - 1);
        palabras[num_palabras].valor[MAX_LONGITUD - 1] = '\0';

        num_palabras++;
        token = strtok(NULL, ",");
    }

    return num_palabras;
}

void mostrar_resultados(palabra_t palabras[], int num_palabras) {
    for (int i = 0; i < num_palabras; i++) {
        printf("%-20s%s\n", palabras[i].valor, tipo_nombres[palabras[i].tipo]);
    }
}