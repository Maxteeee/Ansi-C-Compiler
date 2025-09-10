#include "../../include/categorias/funciones.h"

ListaUnidadSintactica lista_funciones;

const ListaUnidadSintactica* obtener_lista_funciones(void) {
    return &lista_funciones;
}

UnidadSintactica US_crear_funcion(char* nombre, uint32_t tipo, char* tipoRetorno, ElementoEntrada *parametros, uint32_t cantidadParametros, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_DEFINICION_EXTERNA;
    us.tipo = tipo;
    us.lexema = strdup(nombre);
    us.tipoRetorno = strdup(tipoRetorno);
    us.parametros = parametros;
    us.cantidadParametros = cantidadParametros;
    return us;
}

ElementoEntrada EE_crear_elemento_entrada(char* tipo, char*  nombre) {
    ElementoEntrada ee = {0};
    ee.tipo = strdup(tipo);
    ee.nombre = strdup(nombre);
    return ee;
}

void imprimir_funciones(FILE *out) {
    fprintf(out, "* Listado de funciones declaradas o definidas:\n");

    if (lista_funciones.longitud == 0) {
        fprintf(out, "-\n");
        return;
    }

    int hay_funciones = 0;

    for (size_t i = 0; i < lista_funciones.longitud; i++) {
        UnidadSintactica us = lista_funciones.items[i];

        // Solo funciones (definiciones o prototipos)
        if (us.categoria != CAT_DEFINICION_EXTERNA) {
            continue;
        }

        hay_funciones = 1;

        // Determinar si es prototipo o definición
        const char* tipo_func = (us.tipo == FUNC_PROTOTIPO) ? "declaracion" : "definicion";

        fprintf(out, "%s: %s, input: ", us.lexema, tipo_func);

        // Parámetros
        if (us.parametros == NULL || us.cantidadParametros == 0) {
            fprintf(out, "void");
        } else {
            for (uint32_t j = 0; j < us.cantidadParametros; j++) {
                ElementoEntrada* p = &us.parametros[j];
                if (p->tipo != NULL && p->nombre != NULL) {
                    fprintf(out, "%s %s", p->tipo, p->nombre);
                    if (j < us.cantidadParametros - 1) {
                        fprintf(out, ", ");
                    }
                }
            }
        }

        // Tipo de retorno
        fprintf(out, ", retorna: %s, linea %u\n",
                (us.tipoRetorno != NULL) ? us.tipoRetorno : "-",
                us.ubicacion.linea);
    }

    if (!hay_funciones) {
        fprintf(out, "-\n");
    }
}

