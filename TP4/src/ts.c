#include <stdlib.h>
#include "../include/ts.h"
#include "../include/categorias/funciones.h"
#include "../include/errores_semanticos.h"

// ------------------ helpers privados de ts.c ------------------

// Compara dos strings y devuelve 1 si son iguales, 0 si no.
static int ts_str_eq(const char* a, const char* b) {
    return a && b && strcmp(a,b)==0;
}

// Arma "ret(param,...)" para funciones, p.ej. "void(void)" o "int(int, float)"
static void ts_firma_func_to_str(const UnidadSintactica* f, char* out, size_t n) {
    if(!f || !out || n==0) return;
    size_t u = 0;
    u += snprintf(out+u, n-u, "%s(", f->tipoRetorno ? f->tipoRetorno : "(sin tipo)");
    if(!f->parametros || f->cantidadParametros==0) {
        u += snprintf(out+u, n-u, "void");
    } else {
        for(uint32_t i=0;i<f->cantidadParametros;i++){
            const char* t = f->parametros[i].tipo ? f->parametros[i].tipo : "(sin tipo)";
            u += snprintf(out+u, n-u, "%s%s", t, (i+1<f->cantidadParametros)?", ":"");
        }
    }
    u += snprintf(out+u, n-u, ")");  // cierra la firma
    if(u<n) out[u] = '\0'; else out[n-1] = '\0';
}

// Compara retorno y tipos de parámetros (ignora nombres)
static int ts_firmas_iguales(const UnidadSintactica* a, const UnidadSintactica* b) {
    if(!a || !b) return 0;
    if(!ts_str_eq(a->tipoRetorno, b->tipoRetorno)) return 0;
    if(a->cantidadParametros != b->cantidadParametros) return 0;
    for(uint32_t i=0;i<a->cantidadParametros;i++){
        const char* ta = a->parametros[i].tipo;
        const char* tb = b->parametros[i].tipo;
        if(!ts_str_eq(ta, tb)) return 0;
    }
    return 1;
}

// --------------------------------------------------------------

ListaUnidadSintactica TS;

static char* funcion_actual_nombre = NULL;

UnidadSintactica* TS_buscar(const char* nombre) {
    for (size_t i = 0; i < TS.longitud; i++) {
        if (TS.items[i].lexema && nombre && strcmp(TS.items[i].lexema, nombre) == 0) {
            return &TS.items[i];
        }
    }
    return NULL;
}

void TS_insertar(UnidadSintactica us) {
    UnidadSintactica* existente = TS_buscar(us.lexema);

    if (existente) {
        // --- Control de declaración de símbolos ---
        int ex_es_var  = (existente->categoria == CAT_DECLARACION);
        int ex_es_func = (existente->categoria == CAT_DEFINICION_EXTERNA);
        int us_es_var  = (us.categoria == CAT_DECLARACION);
        int us_es_func = (us.categoria == CAT_DEFINICION_EXTERNA);

        // CASO 2 — Tipo diferente de símbolo (var ↔ func)
        if ((ex_es_var && us_es_func) || (ex_es_func && us_es_var)) {
            char tipo_prev[256] = {0};
            if (ex_es_var) {
                snprintf(tipo_prev, sizeof tipo_prev, "%s",
                         existente->tipoRetorno ? existente->tipoRetorno : "(sin tipo)");
            } else {
                ts_firma_func_to_str(existente, tipo_prev, sizeof tipo_prev);
            }

            char msg[256];
            snprintf(msg, sizeof msg, "'%s' redeclarado como un tipo diferente de simbolo", us.lexema);

            char nota[256];
            snprintf(nota, sizeof nota,
                     "la declaracion previa de '%s' es de tipo '%s': %u:%u",
                     existente->lexema, tipo_prev,
                     existente->ubicacion.linea, existente->ubicacion.columna);

            agregar_error_semantico(us.ubicacion.linea, us.ubicacion.columna, msg, nota);
            return;
        }

        // CASO 4 — Redeclaración de variable (mismo tipo)
        if (ex_es_var && us_es_var && ts_str_eq(existente->tipoRetorno, us.tipoRetorno)) {
            char msg[256];
            snprintf(msg, sizeof msg, "Redeclaracion de '%s'", us.lexema);

            char nota[256];
            snprintf(nota, sizeof nota,
                     "la declaracion previa de '%s' es de tipo '%s': %u:%u",
                     existente->lexema,
                     existente->tipoRetorno ? existente->tipoRetorno : "(sin tipo)",
                     existente->ubicacion.linea, existente->ubicacion.columna);

            agregar_error_semantico(us.ubicacion.linea, us.ubicacion.columna, msg, nota);
            return;
        }

        // CASO 3 — Conflicto de tipos (var ↔ var con tipos distintos)
        if (ex_es_var && us_es_var && !ts_str_eq(existente->tipoRetorno, us.tipoRetorno)) {
            char msg[256];
            snprintf(msg, sizeof msg, "'%s' redeclarado con un tipo diferente", us.lexema);

            char nota[256];
            snprintf(nota, sizeof nota,
                     "la declaracion previa de '%s' es de tipo '%s': %u:%u",
                     existente->lexema,
                     existente->tipoRetorno ? existente->tipoRetorno : "(sin tipo)",
                     existente->ubicacion.linea, existente->ubicacion.columna);

            agregar_error_semantico(us.ubicacion.linea, us.ubicacion.columna, msg, nota);
            return;
        }

        // CASO 5 — Reglas de funciones (redefinición / firmas inconsistentes / upgrade)
        if (ex_es_func && us_es_func) {
            int ex_def = (existente->tipo == FUNC_DEFINICION);
            int us_def = (us.tipo == FUNC_DEFINICION);

            // a) ambas definiciones -> redefinición
            if (ex_def && us_def) {
                char msg[256];
                snprintf(msg, sizeof msg, "Redefinicion de la funcion '%s'", us.lexema);

                char nota[256];
                snprintf(nota, sizeof nota, "definida aqui: %u:%u",
                         existente->ubicacion.linea, existente->ubicacion.columna);

                agregar_error_semantico(us.ubicacion.linea, us.ubicacion.columna, msg, nota);
                return;
            }

            // b) firmas distintas -> declaraciones/definiciones inconsistentes
            if (!ts_firmas_iguales(existente, &us)) {
                char firma_prev[256] = {0};
                ts_firma_func_to_str(existente, firma_prev, sizeof firma_prev);

                char msg[256];
                snprintf(msg, sizeof msg, "Declaracion inconsistente de la funcion '%s'", us.lexema);

                char nota[256];
                snprintf(nota, sizeof nota,
                         "la declaracion previa de '%s' es de tipo '%s': %u:%u",
                         existente->lexema, firma_prev,
                         existente->ubicacion.linea, existente->ubicacion.columna);

                agregar_error_semantico(us.ubicacion.linea, us.ubicacion.columna, msg, nota);
                return;
            }

            // c) misma firma:
            //    - si lo nuevo es definición y lo previo era prototipo -> upgrade (sin duplicar entrada)
            //    - si ambos son prototipos -> ignorar
            if (us_def && !ex_def) {
                existente->tipo = FUNC_DEFINICION;
                existente->ubicacion = us.ubicacion; // conservar ubicación de la definición real
            }
            return;
        }

        return;
    }

    // --- Inserción normal ---
    if (TS.longitud >= TS.capacidad) {
        size_t nueva_capacidad = TS.capacidad == 0 ? 8 : TS.capacidad * 2;  // duplicar capacidad
        UnidadSintactica* nuevos = realloc(TS.items, nueva_capacidad * sizeof(UnidadSintactica));
        if (!nuevos) return;
        TS.items = nuevos;
        TS.capacidad = nueva_capacidad;
    }

    TS.items[TS.longitud++] = us;
}


void TS_imprimir_variables(FILE *out) {
    fprintf(out, "* Listado de variables declaradas (tipo de dato y numero de linea):\n");

    int hay_variables = 0;
    for (size_t i = 0; i < TS.longitud; i++) {
        UnidadSintactica *us = &TS.items[i];
        if (us->categoria == CAT_DECLARACION) {
            fprintf(out, "%s: %s, linea %u, columna %u\n",
                    us->lexema ? us->lexema : "(sin nombre)",
                    us->tipoRetorno ? us->tipoRetorno : "(sin tipo)",
                    us->ubicacion.linea,
                    us->ubicacion.columna);
            hay_variables = 1;
        }
    }

    if (!hay_variables) {
        fprintf(out, "-\n");
    }
}

void TS_imprimir_funciones(FILE *out) {
    fprintf(out, "* Listado de funciones declaradas y definidas:\n");

    int hay_funciones = 0;
    for (size_t i = 0; i < TS.longitud; i++) {
        UnidadSintactica *us = &TS.items[i];

        if (us->categoria == CAT_DEFINICION_EXTERNA) {
            hay_funciones = 1;

            const char* tipo_func = (us->tipo == FUNC_PROTOTIPO) ? "declaracion" : "definicion";

            fprintf(out, "%s: %s, input: ",
                    us->lexema ? us->lexema : "(sin nombre)", tipo_func);

            if (us->cantidadParametros == 0 || us->parametros == NULL) {
                fprintf(out, "void");
            } else {
                for (uint32_t j = 0; j < us->cantidadParametros; j++) {
                    fprintf(out, "%s", us->parametros[j].tipo ? us->parametros[j].tipo : "(sin tipo)");
                    
                    // Solo imprimir el nombre si existe y no está vacío
                    if (us->parametros[j].nombre && us->parametros[j].nombre[0] != '\0') {
                        fprintf(out, " %s", us->parametros[j].nombre);
                    }
                    
                    // Imprimir coma solo si no es el último parámetro
                    if (j + 1 < us->cantidadParametros) {
                        fprintf(out, ", ");
                    }
                }
            }

            fprintf(out, ", retorna: %s, linea %u\n",
                    us->tipoRetorno ? us->tipoRetorno : "(sin tipo)",
                    us->ubicacion.linea);
        }
    }

    if (!hay_funciones) {
        fprintf(out, "-\n");
    }
}

int TS_es_identificador(const char* valor) {
    return TS_buscar(valor) != NULL;
}

char* TS_buscar_tipo(const char* nombre) {
    UnidadSintactica* elem = TS_buscar(nombre);
    return elem ? elem->tipoRetorno : NULL;
}

char* TS_obtener_tipo_completo(const char* nombre) {
    UnidadSintactica* elem = TS_buscar(nombre);
    if (!elem) return NULL;

    if (elem->categoria == CAT_DEFINICION_EXTERNA) {
        // Construir "ret (*)(param,...)" SIEMPRE en heap
        char* buffer = (char*)malloc(512);
        char* params = (char*)malloc(256);
        if (!buffer || !params) { free(buffer); free(params); return NULL; }
        params[0] = '\0';

        // Primero verificamos cantidadParametros y elem->parametros antes de acceder a parametros[0]
        if (elem->cantidadParametros == 0 || !elem->parametros) {
            strcpy(params, "void");
        } else if (elem->cantidadParametros > 0 && elem->parametros[0].tipo && 
                   strcmp(elem->parametros[0].tipo, "void") == 0) {
            strcpy(params, "void");
        } else {
            for (uint32_t i = 0; i < elem->cantidadParametros; i++) {
                const char* t = elem->parametros[i].tipo ? elem->parametros[i].tipo : "(sin tipo)";
                if (i > 0) strncat(params, ", ", 256 - strlen(params) - 1);
                strncat(params, t, 256 - strlen(params) - 1);
            }
        }

        snprintf(buffer, 512, "%s (*)(%s)",
                 elem->tipoRetorno ? elem->tipoRetorno : "(sin tipo)",
                 params);
        free(params);
        return buffer;
    }

    // Variable → devolver SIEMPRE copia en heap (para que el llamador pueda free sin riesgo)
    const char* t = elem->tipoRetorno ? elem->tipoRetorno : "(sin tipo)";
    char* copia = (char*)malloc(strlen(t) + 1);
    if (!copia) return NULL;
    strcpy(copia, t);
    return copia;
}

static const char* extraer_tipo_base(const char* tipo) {
    if (!tipo) return NULL;

    // Buscar la última palabra (el tipo base)
    const char* ultima_palabra = tipo;
    const char* ptr = tipo;

    while (*ptr) {
        if (*ptr == ' ') {
            ultima_palabra = ptr + 1;
        }
        ptr++;
    }

    return ultima_palabra;
}

// Verifica si un tipo base es numérico
static int es_tipo_numerico(const char* tipo_base) {
    if (!tipo_base) return 0;

    const char* tiposNumericos[] = {
        "int", "float", "double", "long", "short", "char",
        NULL
    };

    for (int i = 0; tiposNumericos[i]; i++) {
        if (strcmp(tiposNumericos[i], tipo_base) == 0) {
            return 1;
        }
    }

    return 0;
}

void TS_establecer_funcion_actual(const char* nombre) {
    if (funcion_actual_nombre) {
        free(funcion_actual_nombre);
    }
    funcion_actual_nombre = strdup(nombre);
}

void TS_limpiar_funcion_actual(void) {
    if (funcion_actual_nombre) {
        free(funcion_actual_nombre);
        funcion_actual_nombre = NULL;
    }
}

UnidadSintactica* TS_obtener_info_funcion_actual(void) {
    if (!funcion_actual_nombre) {
        return NULL;
    }
    return TS_buscar(funcion_actual_nombre);
}

int TS_tipos_compatibles(const char* tipo1, const char* tipo2) {
    if (!tipo1 || !tipo2) return 0;
    if (strcmp(tipo1, tipo2) == 0) return 1;

    // Conversiones implícitas permitidas
    if (strcmp(tipo1, "int") == 0 && strcmp(tipo2, "long") == 0) return 1;
    if (strcmp(tipo1, "float") == 0 && strcmp(tipo2, "double") == 0) return 1;
    if (strcmp(tipo1, "unsigned int") == 0 && strcmp(tipo2, "int") == 0) return 1;

    return 0;
}

int TS_tipos_compatibles_para_mult(const char* tipo1, const char* tipo2) {
    if (!tipo1 || !tipo2) return 0;

    const char* base1 = extraer_tipo_base(tipo1);
    const char* base2 = extraer_tipo_base(tipo2);

    if (!es_tipo_numerico(base1) || !es_tipo_numerico(base2)) {
        return 0;
    }

    return 1;
}
