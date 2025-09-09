#include "../../include/categorias/declaraciones.h"

ListaUnidadSintactica lista_declaraciones;

const ListaUnidadSintactica* obtener_lista_declaraciones(void) {
    return &lista_declaraciones;
}

UnidadSintactica US_crear_declaracion_variable(StringView tipoVariable, ElementoEntrada *variables, 
                                          uint32_t cantidadVariables, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_DECLARACION;
    us.tipo = 0;
    us.lexema = crear_cadena_desde_cstr("");
    us.tipoRetorno = tipoVariable;
    us.parametros = variables;
    us.cantidadParametros = cantidadVariables;
    return us;
}

void imprimir_declaraciones(FILE *out) {
    (void)out; // TODO implementar
}


