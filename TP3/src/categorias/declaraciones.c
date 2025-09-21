#include "../../include/categorias/declaraciones.h"

ListaUnidadSintactica lista_declaraciones;

const ListaUnidadSintactica* obtener_lista_declaraciones(void) {
    return &lista_declaraciones;
}

UnidadSintactica US_crear_declaracion_variable(char* tipoVariable, char* nombreVariable, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_DECLARACION;
    us.tipo = 0;
    us.lexema = strdup(nombreVariable);
    us.tipoRetorno = strdup(tipoVariable);
    return us;
}

// Usa operadores ternarios, opcional: Cambiar por ifs para el grupo
void imprimir_declaraciones(FILE *out) {
    fprintf(out, "* Listado de variables declaradas (tipo de dato y numero de linea):\n");

    if (lista_declaraciones.longitud == 0) {
        fprintf(out, "-\n");
        return;
    }

    int hay_variables = 0;

    for (size_t i = 0; i < lista_declaraciones.longitud; i++) {
        UnidadSintactica us = lista_declaraciones.items[i];

        if (us.categoria != CAT_DECLARACION) {
            continue;
        }

        if (us.lexema != NULL && us.tipoRetorno != NULL) {
            hay_variables = 1;
            fprintf(out, "%s: %s, linea %u\n",
                    us.lexema,
                    us.tipoRetorno,
                    us.ubicacion.linea);
        }
    }

    if (!hay_variables) {
        fprintf(out, "-\n");
    }
}