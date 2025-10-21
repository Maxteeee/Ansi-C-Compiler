#include "../../include/categorias/funciones.h"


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

