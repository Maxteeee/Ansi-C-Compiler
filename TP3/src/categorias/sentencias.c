#include "../../include/categorias/sentencias.h"

ListaUnidadSintactica lista_sentencias;

const ListaUnidadSintactica* obtener_lista_sentencias(void) {
    return &lista_sentencias;
}

UnidadSintactica US_crear_sentencia(uint32_t tipo, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_SENTENCIA;
    us.tipo = tipo;
    us.lexema = crear_cadena_desde_cstr("");
    us.tipoRetorno = crear_cadena_desde_cstr("");
    us.parametros = NULL;
    us.cantidadParametros = 0;
    return us;
}

void imprimir_sentencias(FILE *out) {
    (void)out; // TODO implementar
}


