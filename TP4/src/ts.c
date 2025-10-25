#include <stdlib.h>
#include "../include/ts.h"
#include "../include/categorias/funciones.h"

ListaUnidadSintactica TS;

static char* funcion_actual_nombre = NULL;

UnidadSintactica* TS_buscar(const char* nombre) {
    for (size_t i = 0; i < TS.longitud; i++) {
        if (strcmp(TS.items[i].lexema, nombre) == 0) {
            return &TS.items[i];
        }
    }
    return NULL;
}

void TS_insertar(UnidadSintactica us) {
    UnidadSintactica* existente = TS_buscar(us.lexema);
    
    // Para variables (CAT_DECLARACION), no permitir duplicados
    if (existente && us.categoria != CAT_DEFINICION_EXTERNA) {
       // printf("%d:%d: Error semántico: '%s' ya fue declarado.\n",
            //    us.ubicacion.linea, us.ubicacion.columna, us.lexema);
        return; 
    }
    
    // Para funciones (CAT_DEFINICION_EXTERNA):
    if (us.categoria == CAT_DEFINICION_EXTERNA) {
        // Buscar si ya existe una entrada previa con el mismo nombre
        for (size_t i = 0; i < TS.longitud; i++) {
            if (strcmp(TS.items[i].lexema, us.lexema) == 0 &&
                TS.items[i].categoria == CAT_DEFINICION_EXTERNA) {
                
                // Si estamos insertando una DECLARACIÓN y ya existe cualquier cosa, no insertar
                if (us.tipo == FUNC_PROTOTIPO) {
                    return;
                }
                
                // Si estamos insertando una DEFINICIÓN y ya existe una definición, no insertar
                if (us.tipo != FUNC_PROTOTIPO && TS.items[i].tipo != FUNC_PROTOTIPO) {
                    return;
                }
                
                // Si estamos insertando una DEFINICIÓN y ya existe una DECLARACIÓN,
                // verificar compatibilidad de tipos
                if (us.tipo != FUNC_PROTOTIPO && TS.items[i].tipo == FUNC_PROTOTIPO) {
                    if (!funciones_tipos_compatibles(&us, &TS.items[i])) {
                        // Tipos incompatibles, no insertar la definición
                        return;
                    }
                }
            }
        }
    }

    if (TS.longitud >= TS.capacidad) {
        size_t nueva_capacidad = TS.capacidad == 0 ? 8 : TS.capacidad + 1;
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
    
    // Si es una función, construir tipo de puntero a función
    if (elem->categoria == CAT_DEFINICION_EXTERNA) {
        char* buffer = malloc(512);
        char* params = malloc(256);
        
        if (elem->cantidadParametros == 0 || !elem->parametros ||
            (elem->parametros[0].tipo && strcmp(elem->parametros[0].tipo, "void") == 0)) {
            strcpy(params, "void");
        } else {
            for (uint32_t i = 0; i < elem->cantidadParametros; i++) {
                if (i > 0) strcat(params, ", ");
                strcat(params, elem->parametros[i].tipo);
            }
        }
        
        sprintf(buffer, "%s (*)(%s)", elem->tipoRetorno, params);
        return buffer;
    }
    
    // Para variables, devolver el tipo directamente
    return elem->tipoRetorno;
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

// Función auxiliar para verificar si un tipo es numérico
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
