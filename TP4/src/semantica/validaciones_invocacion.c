#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/semantica/validaciones_invocacion.h"
#include "../../include/ts.h"
#include "../../include/errores_semanticos.h"
#include "../../include/utils.h"

extern ListaUnidadSintactica TS;

static int es_identificador_valido(const char* str) {
    if (!str) return 0;
    
    // Verificar si es un tipo básico
    const char* tipos_basicos[] = {"int", "float", "double", "char", "void", "unsigned", "long", "short", "const", "error", NULL};
    for (int i = 0; tipos_basicos[i]; i++) {
        if (strcmp(str, tipos_basicos[i]) == 0) {
            return 0;
        }
    }
    
    // Verificar si contiene '*' (tipo puntero) o espacios (tipo compuesto)
    if (strstr(str, "*") != NULL || strstr(str, " ") != NULL) {
        return 0;
    }
    
    return 1;
}

char* validar_identificador_argumento(const char* nombre, int linea, int columna) {
    if (!es_identificador_valido(nombre)) {
        return strdup(nombre); // Es un tipo, devolverlo tal como está
    }
    
    const char* tipo = TS_buscar_tipo(nombre);
    if (!tipo) {
        // Identificador no declarado
        char* msg = malloc(256);
        sprintf(msg, "'%s' sin declarar", nombre);
        agregar_error_semantico(linea, columna, msg, NULL);
        free(msg);
        return strdup("error");
    }
    
    return strdup(tipo);
}

static int tipos_compatibles(const char* esperado, const char* real) {
    if (!esperado || !real) return 0;

    if (strncmp(esperado, "const ", 6) == 0) esperado += 6;
    if (strncmp(real, "const ", 6) == 0) real += 6;

    if (strcmp(esperado, real) == 0) return 1;

    const char* numericos[] = {
        "int", "unsigned int", "long", "unsigned long",
        "short", "unsigned short",
        "float", "double", NULL
    };

    int es_num_esp = 0, es_num_real = 0;
    for (int i = 0; numericos[i]; i++) {
        if (strcmp(esperado, numericos[i]) == 0) es_num_esp = 1;
        if (strcmp(real, numericos[i]) == 0) es_num_real = 1;
    }

    if (es_num_esp && es_num_real) return 1;

    if (strchr(esperado, '*') || strchr(real, '*'))
        return strcmp(esperado, real) == 0;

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

static char* error_incompatibilidad_argumentos(const UnidadSintactica* us, int i, const char* tipoEsperado, const char* tipoReal, Ubicacion ubicArg, Ubicacion ubicParam) {
    char* msg = malloc(256);
    char* nota = malloc(256);
    sprintf(msg, "Incompatibilidad de tipos para el argumento %d de '%s'", i + 1, us->lexema);
    sprintf(nota, "se esperaba '%s' pero el argumento es de tipo '%s': %d:%d",
            tipoEsperado, tipoReal, ubicParam.linea, ubicParam.columna);
    agregar_error_semantico(ubicArg.linea, ubicArg.columna, msg, nota);
    free(msg);
    free(nota);
    return NULL; 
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
    if (!simbolo) {
        return error_funcion_no_declarada(nombreFuncion, first_line, first_column);
    }

    // Caso 2: el identificador no es una función
    if (simbolo->categoria != CAT_DEFINICION_EXTERNA) {
        if (simbolo->categoria == CAT_DECLARACION && simbolo->cantidadParametros > 0) {
        } else {
            return error_no_es_funcion(simbolo, first_line, first_column);
        }
    }

    // Caso 3 y 4: cantidad de argumentos
    if (cantidadArgs < simbolo->cantidadParametros) {
        return error_insuficientes_argumentos(simbolo, first_line, first_column);
    }

    if (cantidadArgs > simbolo->cantidadParametros) {
        return error_demasiados_argumentos(simbolo, first_line, first_column);
    }

    // Caso 5: verificar tipos de argumentos
    for (int i = 0; i < cantidadArgs; i++) {

        const char* tipoParametro = simbolo->parametros[i].tipo;
        char* tipoArg = TS_es_identificador(args[i].nombre)
            ? TS_obtener_tipo_completo(args[i].nombre)
            : strdup(args[i].tipo ? args[i].tipo : "(sin tipo)");

        if (tipoParametro && tipoArg && !tipos_compatibles(tipoParametro, tipoArg)) {
            error_incompatibilidad_argumentos(
                simbolo,
                i,
                tipoParametro,
                tipoArg,
                args[i].ubicacion,
                simbolo->parametros[i].ubicacion
            );
        }

        free(tipoArg);
    }

    return strdup(simbolo->tipoRetorno ? simbolo->tipoRetorno : "int");
}
