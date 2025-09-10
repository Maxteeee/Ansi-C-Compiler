#include "../../include/categorias/declaraciones.h"

ListaUnidadSintactica lista_declaraciones;

const ListaUnidadSintactica* obtener_lista_declaraciones(void) {
    return &lista_declaraciones;
}

UnidadSintactica US_crear_declaracion_variable(char* tipoVariable, ElementoEntrada *variables, uint32_t cantidadVariables, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_DECLARACION;
    us.tipo = 0;
    us.lexema = strdup(""); // Ver si aca no iria el nombre de los idetnficiadores
    us.tipoRetorno = strdup(tipoVariable);   
    us.parametros = variables; 
    us.cantidadParametros = cantidadVariables;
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

        ElementoEntrada *vars = us.parametros;
        if (vars == NULL) continue;

        for (uint32_t j = 0; j < us.cantidadParametros; j++) {
            if (vars[j].nombre != NULL) {
                hay_variables = 1;
                fprintf(out, "%s: %s, linea %u\n",
                        vars[j].nombre,
                        (vars[j].tipo != NULL) ? vars[j].tipo : "-",
                        us.ubicacion.linea);
            }
        }
    }

    if (!hay_variables) {
        fprintf(out, "-\n");
    }
}