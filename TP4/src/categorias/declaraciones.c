#include "../../include/categorias/declaraciones.h"

UnidadSintactica US_crear_declaracion_variable(char* tipoVariable, char* nombreVariable, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_DECLARACION;
    us.tipo = 0;
    us.lexema = strdup(nombreVariable);
    us.tipoRetorno = strdup(tipoVariable);
    return us;
}

