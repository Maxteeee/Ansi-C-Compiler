#include "../include/ts.h"

TablaSimbolos TS;

void iniciar_TS() {
    TS.items = NULL;
    TS.longitud = 0;
    TS.capacidad = 0;
}

UnidadSintactica* TS_buscar(const char* nombre) {
    for (size_t i = 0; i < TS.longitud; i++) {
        if (strcmp(TS.items[i].lexema, nombre) == 0) {
            return &TS.items[i];
        }
    }
    return NULL;
}

void TS_insertar(UnidadSintactica us) {
    UnidadSintactica* existente = TS_buscar(us.lexema);
    if (existente) {
        printf("%d:%d: Error semántico: '%s' ya fue declarado.\n",
               us.ubicacion.linea, us.ubicacion.columna, us.lexema);
        return; // no insertar duplicado
    }

    if (TS.longitud >= TS.capacidad) {
        size_t nueva_capacidad = TS.capacidad == 0 ? 8 : TS.capacidad * 2;
        UnidadSintactica* nuevos = realloc(TS.items, nueva_capacidad * sizeof(UnidadSintactica));
        if (!nuevos) return;
        TS.items = nuevos;
        TS.capacidad = nueva_capacidad;
    }

    TS.items[TS.longitud++] = us;
}

void TS_imprimir_variables() {
    printf("\n📄 Variables declaradas:\n");
    for (size_t i = 0; i < TS.longitud; i++) {
        if (TS.items[i].categoria == CAT_DECLARACION) {
            printf("  %s : %s\n", TS.items[i].lexema, TS.items[i].tipoRetorno);
        }
    }
}

void TS_imprimir_funciones() {
    printf("\n📄 Funciones declaradas/definidas:\n");
    for (size_t i = 0; i < TS.longitud; i++) {
        if (TS.items[i].categoria == CAT_DEFINICION_EXTERNA) {
            printf("  %s(", TS.items[i].lexema);
            for (uint32_t j = 0; j < TS.items[i].cantidadParametros; j++) {
                printf("%s %s", TS.items[i].parametros[j].tipo, TS.items[i].parametros[j].nombre);
                if (j + 1 < TS.items[i].cantidadParametros) printf(", ");
            }
            printf(") : %s\n", TS.items[i].tipoRetorno);
        }
    }
}

void liberar_TS() {
    for (size_t i = 0; i < TS.longitud; i++) {
        UnidadSintactica *us = &TS.items[i];
        if (us->lexema) free(us->lexema);
        if (us->tipoRetorno) free(us->tipoRetorno);
        if (us->parametros) {
            for (uint32_t j = 0; j < us->cantidadParametros; j++) {
                free(us->parametros[j].tipo);
                free(us->parametros[j].nombre);
            }
            free(us->parametros);
        }
    }
    free(TS.items);
    TS.items = NULL;
    TS.longitud = 0;
    TS.capacidad = 0;
}