#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/ts.h"
#include "../../include/errores_semanticos.h"
#include "../../include/semantica/validaciones_asignacion.h"

static const char* extraer_tipo_base_asignacion(const char* tipo) {
    if (!tipo) return "error";

    // Saltar 'const ' al inicio si existe
    while (strncmp(tipo, "const ", 6) == 0) {
        tipo += 6;
    }

    while (*tipo == ' ') tipo++;

    return tipo;
}

// ============================================================
// Asignación general: exp '=' exp
// ============================================================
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

    if (simbolo->tipoRetorno && strstr(simbolo->tipoRetorno, "const")) {
        char msg[128];
        snprintf(msg, sizeof(msg), "Asignacion de la variable de solo lectura '%s'", simbolo->lexema);
        agregar_error_semantico(linea, columna, msg, NULL);
    }

    // Verificar si se intenta asignar un valor void
    if (der && strcmp(der, "void") == 0) {
        agregar_error_semantico(linea, columna,
            "No se ignora el valor de retorno void como deberia ser", NULL);
        return strdup("error");
    }

    return simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
}

// ============================================================
// Asignación en declaración: '=' exp
// ============================================================
void validar_asignacion_inicializacion(const char* tipoDeclarado, const char* tipoExp, unsigned int linea, unsigned int columna) {
    const char* tipoDer = TS_es_identificador(tipoExp)
      ? TS_obtener_tipo_completo(tipoExp)
      : tipoExp;

    if (!tipoDer)
        tipoDer = "error";

    const char* baseIzq = extraer_tipo_base_asignacion(tipoDeclarado);
    const char* baseDer = extraer_tipo_base_asignacion(tipoDer);

    /* const char* baseIzq = strstr(tipoDeclarado, "const ") ? tipoDeclarado + 6 : tipoDeclarado;
    const char* baseDer = strstr(tipoDer, "const ") ? tipoDer + 6 : tipoDer; */

    int compatible = 0;

    // Casos compatibles
    if (strcmp(baseIzq, baseDer) == 0) {
        compatible = 1;
    } else if (
        (strcmp(baseIzq, "unsigned int") == 0 &&
        (strcmp(baseDer, "int") == 0 || strcmp(baseDer, "float") == 0)) ||
        (strcmp(baseIzq, "float") == 0 && strcmp(baseDer, "double") == 0) ||
        TS_tipos_compatibles(baseIzq, baseDer)
    ) {
        compatible = 1;
    }

    if (!compatible && strcmp(baseIzq, "error") != 0 && strcmp(baseDer, "error") != 0) {
        char msg[256];
        snprintf(msg, sizeof(msg), "Incompatibilidad de tipos al inicializar el tipo '%s' usando el tipo '%s'", baseIzq, baseDer);
        agregar_error_semantico(linea, columna, msg, NULL);
    }
}
