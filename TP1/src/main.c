#include "../include/automata.h"
#include "../include/palabras.h"
#include <stdlib.h>

int main(int argc, char *argv[]) {

    const char* nombre_archivo;  

    if (argc > 1) {
        nombre_archivo = argv[1];  
    }

    FILE* archivo_entrada = fopen(nombre_archivo, "r");

    if (archivo_entrada == NULL) {
        fprintf(stderr, "El archivo %s no existe\n", nombre_archivo);
        return 1;
    }

    palabra_t palabras[MAX_PALABRAS];
    int num_palabras = leer_palabras(archivo_entrada, palabras);

    fclose(archivo_entrada);

    for (int i = 0; i < num_palabras; i++) {
        palabras[i].tipo = procesar_palabra(palabras[i].valor);
    }

    mostrar_resultados(palabras, num_palabras);

    return 0;
}