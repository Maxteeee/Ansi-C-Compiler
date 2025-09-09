#include "../../include/categorias/no_reconocido.h"

ListaUnidadSintactica lista_no_reconocidos;

const ListaUnidadSintactica* obtener_lista_no_reconocidos(void) {
    return &lista_no_reconocidos;
}

UnidadSintactica US_crear_no_reconocido(uint32_t tipo, StringView lexema, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_NO_RECONOCIDO;
    us.tipo = tipo;
    us.lexema = lexema;
    us.tipoRetorno = crear_cadena_desde_cstr("");
    us.parametros = NULL;
    us.cantidadParametros = 0;
    return us;
}

void imprimir_no_reconocidos(FILE *out) {
    (void)out; //TODO implementar
}


