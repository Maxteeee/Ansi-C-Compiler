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
    us.lexema = strdup("");
    us.tipoRetorno = strdup("");
    return us;
}

void imprimir_sentencias(FILE *out) {
    fprintf(out, "* Listado de sentencias indicando tipo, numero de linea y de columna:\n");

    if (lista_sentencias.longitud == 0) {
        fprintf(out, "-\n");
        return;
    }

    // Ordenar sentencias por numero de linea y columna
    qsort(lista_sentencias.items, lista_sentencias.longitud, sizeof(UnidadSintactica), comparar_sentencias);

    for (size_t i = 0; i < lista_sentencias.longitud; i++) {
        UnidadSintactica *us = &lista_sentencias.items[i];
        const char* nombre_tipo;

        switch (us->tipo) {
            case SENT_EXPR:        nombre_tipo = "expresion"; break;
            case SENT_COMPUESTA:   nombre_tipo = "compuesta"; break;
            case SENT_IF:          nombre_tipo = "if"; break;
            case SENT_IF_ELSE:     nombre_tipo = "if/else"; break;
            case SENT_SWITCH:      nombre_tipo = "switch"; break;
            case SENT_WHILE:       nombre_tipo = "while"; break;
            case SENT_DO_WHILE:    nombre_tipo = "do/while"; break;
            case SENT_FOR:         nombre_tipo = "for"; break;
            case SENT_CASE:        nombre_tipo = "case"; break;
            case SENT_DEFAULT:     nombre_tipo = "default"; break;
            case SENT_CONTINUE:    nombre_tipo = "continue"; break;
            case SENT_BREAK:       nombre_tipo = "break"; break;
            case SENT_RETURN:      nombre_tipo = "return"; break;
            default:               nombre_tipo = "desconocida"; break;
        }

        fprintf(out, "%s: linea %u, columna %u\n",
                nombre_tipo,
                us->ubicacion.linea,
                us->ubicacion.columna);
    }
}

// Función de comparación para qsort - ordena por línea y luego por columna
int comparar_sentencias(const void *a, const void *b) {
    const UnidadSintactica *sent_a = (const UnidadSintactica *)a;
    const UnidadSintactica *sent_b = (const UnidadSintactica *)b;
    
    // Primero comparar por número de línea
    if (sent_a->ubicacion.linea < sent_b->ubicacion.linea) {
        return -1;
    } else if (sent_a->ubicacion.linea > sent_b->ubicacion.linea) {
        return 1;
    }
    
    // Si están en la misma línea, comparar por columna
    if (sent_a->ubicacion.columna < sent_b->ubicacion.columna) {
        return -1;
    } else if (sent_a->ubicacion.columna > sent_b->ubicacion.columna) {
        return 1;
    }
    
    // Si están en la misma línea y columna, son iguales
    return 0;
}

