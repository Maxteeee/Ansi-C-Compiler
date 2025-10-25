#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/semantica/validaciones_invocacion.h"
#include "../include/ts.h"
#include "../include/errores_semanticos.h"
#include "../include/utils.h"

extern ListaUnidadSintactica TS;


int TS_es_funcion(const char* nombre) {
    if (!nombre) return 0;
    for (int i = 0; i < TS.longitud; i++) {
        UnidadSintactica* us = &TS.items[i];
        if (us->lexema && strcmp(us->lexema, nombre) == 0) {
            if ((us->categoria == CAT_DEFINICION_EXTERNA || us->categoria == CAT_DECLARACION) &&
                (us->cantidadParametros >= 0 || us->parametros != NULL)) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}


static char* error_funcion_no_declarada(const char* nombre, int line, int col) {
    char* msg = malloc(256);
    sprintf(msg, "Funcion '%s' sin declarar", nombre);
    agregar_error_semantico(line, col, msg, NULL);
    free(msg);
    return strdup("error");
}

static char* error_no_es_funcion(const UnidadSintactica* us, int line, int col) {
    char* msg = malloc(256);
    char* nota = malloc(128);
    sprintf(msg, "El objeto invocado '%s' no es una funcion o un puntero a una funcion", us->lexema);
    sprintf(nota, "declarado aqui: %d:%d", us->ubicacion.linea, us->ubicacion.columna);
    agregar_error_semantico(line, col, msg, nota);
    free(msg);
    free(nota);
    return strdup(us->tipoRetorno ? us->tipoRetorno : "error");
}

static char* error_insuficientes_argumentos(const UnidadSintactica* us, int line, int col) {
    char* msg = malloc(256);
    char* nota = malloc(128);
    sprintf(msg, "Insuficientes argumentos para la funcion '%s'", us->lexema);
    sprintf(nota, "declarado aqui: %d:%d", us->ubicacion.linea, us->ubicacion.columna);
    agregar_error_semantico(line, col, msg, nota);
    free(msg);
    free(nota);
    return strdup(us->tipoRetorno ? us->tipoRetorno : "error");
}

static char* error_demasiados_argumentos(const UnidadSintactica* us, int line, int col) {
    char* msg = malloc(256);
    char* nota = malloc(128);
    sprintf(msg, "Demasiados argumentos para la funcion '%s'", us->lexema);
    sprintf(nota, "declarado aqui: %d:%d", us->ubicacion.linea, us->ubicacion.columna);
    agregar_error_semantico(line, col, msg, nota);
    free(msg);
    free(nota);
    return strdup(us->tipoRetorno ? us->tipoRetorno : "error");
}

static char* error_incompatibilidad_argumentos(const UnidadSintactica* us, int i, const char* tipoEsperado, const char* tipoReal) {
    char* msg = malloc(256);
    char* nota = malloc(256);
    sprintf(msg, "Incompatibilidad de tipos para el argumento %d de '%s'", i + 1, us->lexema);
    sprintf(nota, "se esperaba '%s' pero el argumento es de tipo '%s': %d:%d",
            tipoEsperado, tipoReal, us->ubicacion.linea, us->ubicacion.columna);
    agregar_error_semantico(us->ubicacion.linea, us->ubicacion.columna, msg, nota);
    free(msg);
    free(nota);
    return strdup(us->tipoRetorno ? us->tipoRetorno : "error");
}

static char* error_no_ignora_void(const UnidadSintactica* us, int line, int col) {
    char* msg = strdup("No se ignora el valor de retorno void como deberia ser");
    agregar_error_semantico(line, col, msg, NULL);
    free(msg);
    return strdup("error");
}

char* validar_invocacion_funcion(const char* nombreFuncion, ElementoEntrada* args, int first_line, int first_column, int arg_line, int arg_column) {
    int cantidadArgs = 0;
    if (args != NULL) {
        while (args[cantidadArgs].nombre != NULL) cantidadArgs++;
    }

    UnidadSintactica* simbolo = TS_buscar(nombreFuncion);

    // Caso 1: función no declarada
    if (!simbolo)
        return error_funcion_no_declarada(nombreFuncion, first_line, first_column);

    // Caso 2: el identificador no es una función
    if (simbolo->categoria != CAT_DEFINICION_EXTERNA &&
        simbolo->categoria != CAT_DECLARACION)
        return error_no_es_funcion(simbolo, first_line, first_column);

    // Caso 6: valor de retorno void no ignorado
    if (simbolo->tipoRetorno && strcmp(simbolo->tipoRetorno, "void") == 0)
        return error_no_ignora_void(simbolo, first_line, first_column);

    // Caso 3 y 4: cantidad de argumentos
    if (cantidadArgs < simbolo->cantidadParametros)
        return error_insuficientes_argumentos(simbolo, first_line, first_column);

    if (cantidadArgs > simbolo->cantidadParametros)
        return error_demasiados_argumentos(simbolo, first_line, first_column);

    // Caso 5: verificar tipos de argumentos
    for (int i = 0; i < cantidadArgs; i++) {
        const char* tipoParametro = simbolo->parametros[i].tipo;
        const char* tipoArg = TS_es_identificador(args[i].nombre)
            ? TS_buscar_tipo(args[i].nombre)
            : args[i].tipo;

        if (tipoParametro && tipoArg && strcmp(tipoParametro, tipoArg) != 0)
            return error_incompatibilidad_argumentos(simbolo, i, tipoParametro, tipoArg);
    }

    return strdup(simbolo->tipoRetorno ? simbolo->tipoRetorno : "int");
}
