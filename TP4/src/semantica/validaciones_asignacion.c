#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/ts.h"
#include "../../include/errores_semanticos.h"
#include "../../include/semantica/validaciones_asignacion.h"

static const char* normalizar_tipo(const char* tipo) {
    if (!tipo) return "error";

    while (strncmp(tipo, "const ", 6) == 0) {
        tipo += 6;
    }

    while (*tipo == ' ') tipo++;

    return tipo;
}

char* validar_asignacion_lvalue(const char* izq, const char* der, unsigned int linea, unsigned int columna) {

    if (!TS_es_identificador(izq)) {
        agregar_error_semantico(linea, columna,
            "Se requiere un valor-L modificable como operando izquierdo de la asignacion", NULL);
        return strdup("error");
    }

    UnidadSintactica* simbolo = TS_buscar(izq);
    if (!simbolo) {
        agregar_error_semantico(linea, columna,
            "Se requiere un valor-L modificable como operando izquierdo de la asignacion", NULL);
        return strdup("error");
    }

    // Verificar si se quiere reasignar el valor e una variable con const
    if (simbolo->tipoRetorno && strstr(simbolo->tipoRetorno, "const")) {
        char* msg = malloc(128);
        snprintf(msg, 128, "Asignacion de la variable de solo lectura '%s'", simbolo->lexema);
        agregar_error_semantico(linea, columna, msg, NULL);
        free(msg);
    }

    // Verificar si se intenta asignar un valor void
    if (der && strcmp(der, "void") == 0) {
        agregar_error_semantico(linea, columna,
            "No se ignora el valor de retorno void como deberia ser", NULL);
        return strdup("error");
    }

    return simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
}

void validar_asignacion_inicializacion(const char* tipoDeclarado, const char* tipoExp, unsigned int linea, unsigned int columna) {
    const char* tipoDer = TS_es_identificador(tipoExp)
      ? TS_obtener_tipo_completo(tipoExp)
      : tipoExp;

    if (!tipoDer)
        tipoDer = "error";

    tipoDeclarado = normalizar_tipo(tipoDeclarado);

    int compatible = 0;

    if (TS_tipos_compatibles(tipoDeclarado, tipoDer)) {
        compatible = 1;
    } 

    if (!compatible && strcmp(tipoDeclarado, "error") != 0 && strcmp(tipoDer, "error") != 0) {
        char* msg = malloc(128);
        snprintf(msg, 128, "Incompatibilidad de tipos al inicializar el tipo '%s' usando el tipo '%s'", tipoDeclarado, tipoDer);
        agregar_error_semantico(linea, columna, msg, NULL);
        free(msg);
    }
}
