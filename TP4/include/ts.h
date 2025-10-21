#ifndef TS_H_
#define TS_H_

#include "general.h"
#include <stddef.h>
#include <string.h>
#include <stdint.h>

typedef enum {
    CAT_EXPRESION,
    CAT_DECLARACION,
    CAT_SENTENCIA,
    CAT_DEFINICION_EXTERNA,
    CAT_NO_RECONOCIDO
} categoria_t;

typedef struct {
    char* tipo;     
    char*  nombre;     
} ElementoEntrada;

typedef struct {
    Ubicacion ubicacion;           
    categoria_t categoria;         
    uint32_t tipo;              
    char* lexema;          
    char* tipoRetorno;      
    union {
        struct {
            ElementoEntrada *parametros;   
            uint32_t cantidadParametros;
        };
    };
} UnidadSintactica;

typedef struct {
    UnidadSintactica *items;
    size_t longitud;
    size_t capacidad;
} ListaUnidadSintactica;

extern ListaUnidadSintactica TS;


UnidadSintactica* TS_buscar(const char* nombre);
void TS_insertar(UnidadSintactica us);
void TS_imprimir_variables();
void TS_imprimir_funciones();

const ListaUnidadSintactica* obtener_lista_tabla_simbolos(void);

#endif