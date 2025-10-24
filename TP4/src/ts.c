#include "../include/ts.h"
#include "../include/categorias/funciones.h"

ListaUnidadSintactica TS;

const ListaUnidadSintactica* obtener_lista_tabla_simbolos(void) {
    return &TS;
}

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
    if (existente) {
       // printf("%d:%d: Error semántico: '%s' ya fue declarado.\n",
            //    us.ubicacion.linea, us.ubicacion.columna, us.lexema);
        return; 
    }

    if (TS.longitud >= TS.capacidad) {
        size_t nueva_capacidad = TS.capacidad == 0 ? 8 : TS.capacidad * 2;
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
                    fprintf(out, "%s %s",
                            us->parametros[j].tipo ? us->parametros[j].tipo : "(sin tipo)",
                            us->parametros[j].nombre ? us->parametros[j].nombre : "(sin nombre)");
                    if (j + 1 < us->cantidadParametros) fprintf(out, ", ");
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

int TS_tipos_compatibles_para_mult(const char* tipo1, const char* tipo2) {
    if (!tipo1 || !tipo2) return 0;
    
    const char* base1 = extraer_tipo_base(tipo1);
    const char* base2 = extraer_tipo_base(tipo2);
    

    if (!es_tipo_numerico(base1) || !es_tipo_numerico(base2)) {
        return 0;
    }
    

    return 1;
}