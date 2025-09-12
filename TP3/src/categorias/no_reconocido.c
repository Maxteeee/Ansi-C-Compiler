#include "../../include/categorias/no_reconocido.h"

ListaUnidadSintactica lista_no_reconocidos;

const ListaUnidadSintactica* obtener_lista_no_reconocidos(void) {
    return &lista_no_reconocidos;
}

UnidadSintactica US_crear_no_reconocido(uint32_t tipo, char* lexema, Ubicacion ubicacion) {
    UnidadSintactica us = {0};
    us.ubicacion = ubicacion;
    us.categoria = CAT_NO_RECONOCIDO;
    us.tipo = tipo;
    us.lexema = lexema;
    us.tipoRetorno = strdup("");
    us.parametros = NULL;
    us.cantidadParametros = 0;
    return us;
}

void imprimir_no_reconocidos(FILE *out) {
    fprintf(out, "* Listado de estructuras sintacticas no reconocidas:\n");
    
    int hay_errores_sintacticos = 0;
    for (size_t i = 0; i < lista_no_reconocidos.longitud; i++) {
        UnidadSintactica *us = &lista_no_reconocidos.items[i];
        if (us->tipo == NO_REC_SINTAXIS) {
            fprintf(out, "\"%s\": linea %u\n", 
                us->lexema ? us->lexema : "Error sintáctico", 
                us->ubicacion.linea);
            hay_errores_sintacticos = 1;
        }
    }
    
    if (!hay_errores_sintacticos) {
        fprintf(out, "-\n");
    }
    
    fprintf(out, "\n* Listado de cadenas no reconocidas:\n");
    
    int hay_errores_lexicos = 0;
    for (size_t i = 0; i < lista_no_reconocidos.longitud; i++) {
        UnidadSintactica *us = &lista_no_reconocidos.items[i];
        if (us->tipo == NO_REC_TOKEN) {
            fprintf(out, "%s: linea %u, columna %u\n", 
                us->lexema ? us->lexema : "Token no reconocido", 
                us->ubicacion.linea, 
                us->ubicacion.columna);
            hay_errores_lexicos = 1;
        }
    }
    
    if (!hay_errores_lexicos) {
        fprintf(out, "-\n");
    }
}


