#include "../../include/categorias/funciones.h"

ListaUnidadSintactica lista_funciones;

const ListaUnidadSintactica* obtener_lista_funciones(void) {
    return &lista_funciones;
}

UnidadSintactica US_crear_funcion(StringView nombre, uint32_t tipo, StringView tipoRetorno, 
                              ElementoEntrada *parametros, uint32_t cantidadParametros, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_DEFINICION_EXTERNA;
    us.tipo = tipo;
    us.lexema = nombre;
    us.tipoRetorno = tipoRetorno;
    us.parametros = parametros;
    us.cantidadParametros = cantidadParametros;
    return us;
}

ElementoEntrada EE_crear_elemento_entrada(StringView tipo, StringView nombre) {
    ElementoEntrada ee = {0};
    ee.tipo = tipo;
    ee.nombre = nombre;
    return ee;
}

void imprimir_funciones(FILE *out) {
    (void)out; // TODO implementar
}


