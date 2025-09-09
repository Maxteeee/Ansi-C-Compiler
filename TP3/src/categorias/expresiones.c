#include "../../include/categorias/expresiones.h"

ListaUnidadSintactica lista_expresiones;

const ListaUnidadSintactica* obtener_lista_expresiones(void) {
    return &lista_expresiones;
}

UnidadSintactica US_crear_expresion(uint32_t tipo, Ubicacion ubicacion, StringView lexema) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_EXPRESION;
    us.tipo = tipo;
    us.lexema = lexema;
    us.tipoRetorno = crear_cadena_desde_cstr("");
    us.parametros = NULL;
    us.cantidadParametros = 0;
    return us;
}

void imprimir_expresiones(FILE *out) {
    (void)out; // TODO implementar
}


