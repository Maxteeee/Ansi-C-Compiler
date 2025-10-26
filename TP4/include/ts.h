#ifndef TS_H_
#define TS_H_

#include "general.h"
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>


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
    Ubicacion ubicacion;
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
void TS_imprimir_variables(FILE *out);
void TS_imprimir_funciones(FILE *out);
void TS_imprimir_errores_semanticos(FILE* out);

int TS_es_identificador(const char* valor);
char* TS_buscar_tipo(const char* nombre);
char* TS_obtener_tipo_completo(const char* nombre);
int TS_tipos_compatibles(const char* tipo1, const char* tipo2);
int TS_tipos_compatibles_para_mult(const char* tipo1, const char* tipo2);

// Gestión de scope/contexto de función actual
void TS_establecer_funcion_actual(const char* nombre);
void TS_limpiar_funcion_actual(void);
UnidadSintactica* TS_obtener_info_funcion_actual(void);
UnidadSintactica* TS_buscar_funcion_por_arity(const char* nombre, int arity);

#endif
