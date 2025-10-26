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

// Función para comparar si dos funciones tienen tipos compatibles
int funciones_tipos_compatibles(const UnidadSintactica* f1, const UnidadSintactica* f2) {
    // Comparar tipo de retorno
    if (f1->tipoRetorno == NULL || f2->tipoRetorno == NULL) return 0;
    if (strcmp(f1->tipoRetorno, f2->tipoRetorno) != 0) return 0;
    
    // Comparar cantidad de parámetros
    if (f1->cantidadParametros != f2->cantidadParametros) return 0;
    
    // Comparar tipo de cada parámetro
    for (uint32_t i = 0; i < f1->cantidadParametros; i++) {
        if (f1->parametros[i].tipo == NULL || f2->parametros[i].tipo == NULL) return 0;
        if (strcmp(f1->parametros[i].tipo, f2->parametros[i].tipo) != 0) return 0;
    }
    
    return 1; // Son compatibles
}

