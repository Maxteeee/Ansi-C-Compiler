/* Inicio de la seccion de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */
%{
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "../include/sintaxis.h"
#include "../include/general.h"
#include "../include/utils.h"
#include "../include/categorias/declaraciones.h"
#include "../include/categorias/funciones.h"

	/* Declaración de la funcion yylex del analizador léxico, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla cada vez que solicite un nuevo token */
extern int yylex(void);
	/* Declaracion de la función yyerror para reportar errores, necesaria para que la función yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char*);

void inicializar_sintaxis(void) {
    iniciar_lista(&lista_declaraciones);
    iniciar_lista(&lista_funciones);
}

extern FILE* yyin;

%}
/* Fin de la sección de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */

/* Inicio de la sección de declaraciones de Bison */

	/* Para requerir una versión mínima de Bison para procesar la gramática */
/* %require "2.4.1" */

	/* Para requirle a Bison que describa más detalladamente los mensajes de error al invocar a yyerror */
%error-verbose
	/* Nota: esta directiva (escrita de esta manera) quedó obsoleta a partir de Bison v3.0, siendo reemplazada por la directiva: %define parse.error verbose */

	/* Para activar el seguimiento de las ubicaciones de los tokens (número de linea, número de columna) */
%locations

	/* Para especificar la colección completa de posibles tipos de datos para los valores semánticos */
%union {
    unsigned long unsigned_long_type;
    double double_type;
    char char_type;
    char* str;
}

/* Tokens de incremento/decremento */
%token INC DEC

/* Tokens de tipos de almacenamiento */
%token AUTO EXTERN REGISTER STATIC TYPEDEF

/* Tokens de tipos básicos */
%token CHAR DOUBLE FLOAT INT LONG SHORT SIGNED UNSIGNED VOID

/* Tokens de calificadores */
%token CONST VOLATILE

/* Tokens de estructuras */
%token STRUCT UNION ENUM

/* Tokens de control de flujo */
%token IF ELSE SWITCH CASE DEFAULT
%token DO FOR WHILE
%token BREAK CONTINUE GOTO RETURN

/* Tokens de operadores */
%token SIZEOF
%token LE GE EQ NE AND OR
%token ASSIGN_ADD ASSIGN_SUB ASSIGN_MULT ASSIGN_DIV

%token TOKEN_CONST LITERAL_STRING

%token <str> IDENTIFIER
%type <str> tipo_basico
%type <str> lista_identificadores

/* Precedencia y asociatividad de operadores*/
%right '=' ASSIGN_ADD ASSIGN_SUB ASSIGN_MULT ASSIGN_DIV
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right INC DEC


	/* Para especificar el no-terminal de inicio de la gramática (el axioma). Si esto se omitiera, se asumiría que es el no-terminal de la primera regla */
%start input

/* Fin de la sección de declaraciones de Bison */

/* Inicio de la sección de reglas gramaticales */

%%

input
    : /* vacío */
    | input line
    ;

line
    : '\n'
    | exp '\n'
    | declaracion '\n'
    ;

exp
    : primary_exp
    | exp INC
    | exp DEC
    | INC exp
    | DEC exp
    | exp '+' exp
    | exp '-' exp
    | exp '*' exp
    | exp '/' exp
    | exp '<' exp
    | exp '>' exp
    | exp LE exp
    | exp GE exp
    | exp EQ exp
    | exp NE exp
    | exp AND exp
    | exp OR exp
    | exp '=' exp
    | exp ASSIGN_ADD exp
    | exp ASSIGN_SUB exp
    | exp ASSIGN_MULT exp
    | exp ASSIGN_DIV exp
    | exp '(' argument_list_opt ')'
    ;

argument_list_opt
    : /* vacío */
    | argument_list
    ;

argument_list
    : exp
    | argument_list ',' exp
    ;

primary_exp
    : TOKEN_CONST
    | IDENTIFIER
    | LITERAL_STRING
    | '(' exp ')'
    ;

/* ------------------ DECLARACIONES DE VARIABLES ------------------ */
declaracion
    : tipo_basico lista_identificadores ';' {
        ElementoEntrada* listaVars = (ElementoEntrada*) $2;
        int cantidad = 0;
        while (listaVars[cantidad].nombre != NULL) cantidad++;
        for (int i = 0; i < cantidad; i++) {
            listaVars[i].tipo = strdup($1);
        }
        UnidadSintactica us = US_crear_declaracion_variable(
            $1, listaVars, cantidad,
            (Ubicacion){ yylloc.first_line, yylloc.first_column }
        );
        agregar_elemento_lista(&lista_declaraciones, us);
        free($1);
    }
    ;

tipo_basico
    : INT      { $$ = strdup("int"); }
    | FLOAT    { $$ = strdup("float"); }
    | CHAR     { $$ = strdup("char"); }
    | DOUBLE   { $$ = strdup("double"); }
    | LONG     { $$ = strdup("long"); }
    | SHORT    { $$ = strdup("short"); }
    | SIGNED   { $$ = strdup("signed"); }
    | UNSIGNED { $$ = strdup("unsigned"); }
    | VOID     { $$ = strdup("void"); }
    ;

lista_identificadores
    : IDENTIFIER {
        ElementoEntrada* arr = malloc(2 * sizeof(ElementoEntrada));
        arr[0].nombre = strdup($1);
        arr[0].tipo = NULL;
        arr[1].nombre = NULL;
        $$ = (char*) arr;
        free($1);
    }
    | lista_identificadores ',' IDENTIFIER {
        ElementoEntrada* arr = (ElementoEntrada*) $1;
        int count = 0;
        while (arr[count].nombre != NULL) count++;
        arr = realloc(arr, (count + 2) * sizeof(ElementoEntrada));
        arr[count].nombre = strdup($3);
        arr[count].tipo = NULL;
        arr[count + 1].nombre = NULL;
        $$ = (char*) arr;
        free($3);
    }
    ;

%%
/* Fin de la sección de reglas gramaticales */

/* Inicio de la sección de epílogo (código de usuario) */

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <archivo de entrada>\n", argv[0]);
        return 1;
    }

    FILE *entrada = fopen(argv[1], "r");
    if (!entrada) {
        perror("Error al abrir el archivo de entrada");
        return 1;
    }
    yyin = entrada;

    inicializarUbicacion();
    inicializar_sintaxis();

    yyparse();

    FILE *salida = stdout;

    imprimir_declaraciones(salida);
    fprintf(salida, "\n");
    imprimir_funciones(salida);

    liberar_memoria_lista(&lista_declaraciones);
    liberar_memoria_lista(&lista_funciones);

    return 0;
}

	/* Definición de la funcion yyerror para reportar errores, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char* literalCadena) {
        fprintf(stderr, "Bison: %d:%d: %s\n", yylloc.first_line, yylloc.first_column, literalCadena);
}

/* Fin de la sección de epílogo (código de usuario) */