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
#include "../include/categorias/sentencias.h"
#include "../include/categorias/no_reconocido.h"


   /* Declaración de la funcion yylex del analizador léxico, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla cada vez que solicite un nuevo token */
extern int yylex(void);
   /* Declaracion de la función yyerror para reportar errores, necesaria para que la función yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char*);


void inicializar_sintaxis(void) {
   iniciar_lista(&lista_declaraciones);
   iniciar_lista(&lista_funciones);
   iniciar_lista(&lista_sentencias);
   iniciar_lista(&lista_no_reconocidos);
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
   void* ptr;  // usaremos esto para ElementoEntrada* arrays
}


/* Tokens de incremento/decremento */
%token INCR DEC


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
%token MAYOR_IGUAL IGUALDAD NO_IGUALDAD AND OR
%token ASSIGN_ADD ASSIGN_SUB ASSIGN_MULT ASSIGN_DIV

%token TOKEN_CONST LITERAL_STRING


%token <str> IDENTIFICADOR
%type <str> tipo_basico modificador_opcional tipo_primario
%type <str> lista_identificadores
%type <ptr> asignacion_opt exp declarador


%type <ptr> parametros_opt lista_parametros parametro

%type <ptr> sentencia
%type <ptr> sentencia_expr sentencia_compuesta
%type <ptr> sentencia_if sentencia_switch
%type <ptr> sentencia_while sentencia_do_while sentencia_for
%type <ptr> sentencia_case sentencia_default
%type <ptr> sentencia_continue sentencia_break sentencia_return 
%type <ptr> lista_sentencias_opt lista_sentencias sentencia_expr_opt exp_opt

/* Precedencia y asociatividad de operadores*/
%right '=' ASSIGN_ADD ASSIGN_SUB ASSIGN_MULT ASSIGN_DIV
%left OR
%left AND
%left IGUALDAD NO_IGUALDAD
%left '<' '>' MENOR_IGUAL MAYOR_IGUAL
%left '+' '-'
%left '*' '/'
%right INCR DEC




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
   | declaracion'\n' 
   | prototipo_funcion '\n'
   | definicion_funcion '\n'
   | sentencia '\n'
   | exp  '\n'
   | error ';' {
       /* Error sintáctico general, recuperar en punto y coma */
       UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
           strdup("Error sintáctico"), 
           (Ubicacion){ yylloc.first_line, yylloc.first_column });
       agregar_elemento_lista(&lista_no_reconocidos, us);
       yyerrok;
   }
   | error '\n' {
       /* Error sintáctico general, recuperar en nueva línea */
       UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
           strdup("Error sintáctico"), 
           (Ubicacion){ yylloc.first_line, yylloc.first_column });
       agregar_elemento_lista(&lista_no_reconocidos, us);
       yyerrok;
   }
 ;
exp
   : primary_exp
   | exp INCR
   | exp DEC
   | INCR exp
   | DEC exp
   | exp '+' exp
   | exp '-' exp
   | exp '*' exp
   | exp '/' exp
   | exp '<' exp
   | exp '>' exp
   | exp MENOR_IGUAL exp
   | exp MAYOR_IGUAL exp
   | exp IGUALDAD exp
   | exp NO_IGUALDAD exp
   | exp AND exp
   | exp OR exp
   | exp '=' exp
   | exp ASSIGN_ADD exp
   | exp ASSIGN_SUB exp
   | exp ASSIGN_MULT exp
   | exp ASSIGN_DIV exp
   | exp '(' argument_list_opt ')'
   | error {
       UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
           strdup("Error sintáctico en expresión"), 
           (Ubicacion){ yylloc.first_line, yylloc.first_column });
       agregar_elemento_lista(&lista_no_reconocidos, us);
       yyerrok;
       $$ = NULL;
   }
   ;


argument_list_opt
   : 
   | argument_list
   ;


argument_list
   : exp
   | argument_list ',' exp
   ;


primary_exp
   : TOKEN_CONST
   | IDENTIFICADOR
   | LITERAL_STRING
   | '(' exp ')'
   ;


/* ------------------ DECLARACIONES DE VARIABLES ------------------ */
declaracion
  : tipo_basico lista_identificadores ';' {
      ElementoEntrada** listaVars = (ElementoEntrada**)$2;
      int cantidad = 0;
      while (listaVars[cantidad] != NULL) cantidad++;

      for (int i = 0; i < cantidad; i++) {
          listaVars[i]->tipo = strdup($1);
      }

      // Creamos un array contiguo de ElementoEntrada para US_crear_declaracion_variable
      ElementoEntrada* vars_contiguos = malloc(sizeof(ElementoEntrada) * cantidad);
      for (int i = 0; i < cantidad; i++) {
          vars_contiguos[i] = *(listaVars[i]); // copia el struct
          free(listaVars[i]);                  // liberamos puntero individual
      }
      free(listaVars); // liberamos el array de punteros

      UnidadSintactica us = US_crear_declaracion_variable(
          $1, vars_contiguos, cantidad,
          (Ubicacion){ yylloc.first_line, yylloc.first_column }
      );
      agregar_elemento_lista(&lista_declaraciones, us);
      free($1);
  }
  | error ';' {
      UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
          strdup("Error sintáctico en declaración"), 
          (Ubicacion){ yylloc.first_line, yylloc.first_column });
      agregar_elemento_lista(&lista_no_reconocidos, us);
      yyerrok;
  }
  | error '\n' {
      UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
          strdup("Error sintáctico en declaración"), 
          (Ubicacion){ yylloc.first_line, yylloc.first_column });
      agregar_elemento_lista(&lista_no_reconocidos, us);
      yyerrok;
  }
  ;

tipo_basico
    : modificador_opcional tipo_primario {
        if (strlen($1) > 0) {
            size_t len = strlen($1) + 1 + strlen($2) + 1;
            $$ = malloc(len);
            sprintf($$, "%s %s", $1, $2);
            free($1);
            free($2);
        } else {
            $$ = $2;  
            free($1);
        }
    }
    ;

modificador_opcional
    : { $$ = strdup(""); }
    | SIGNED      { $$ = strdup("signed"); }
    | UNSIGNED    { $$ = strdup("unsigned"); }
    ;


tipo_primario
    : INT      { $$ = strdup("int"); }
    | FLOAT    { $$ = strdup("float"); }
    | CHAR     { $$ = strdup("char"); }
    | DOUBLE   { $$ = strdup("double"); }
    | LONG     { $$ = strdup("long"); }
    | SHORT    { $$ = strdup("short"); }
    | VOID     { $$ = strdup("void"); }
    ;


lista_identificadores
  : declarador {
      ElementoEntrada** arr = malloc(2 * sizeof(ElementoEntrada*));
      arr[0] = $1;
      arr[1] = NULL;
      $$ = (void*) arr;
  }
  | lista_identificadores ',' declarador {
      ElementoEntrada** arr = (ElementoEntrada**)$1;
      int count = 0;
      while (arr[count] != NULL) count++;
      arr = realloc(arr, (count + 2) * sizeof(ElementoEntrada*));
      arr[count] = $3;
      arr[count + 1] = NULL;
      $$ = (void*) arr;
  }
  ;

declarador
  : IDENTIFICADOR asignacion_opt {
      ElementoEntrada* e = malloc(sizeof(ElementoEntrada));
      e->nombre = strdup($1);
      e->tipo = NULL;    // Se asignará luego en declaracion
      $$ = e;
      free($1);
  }
  ;

asignacion_opt
   : { $$ = NULL; }
   | '=' exp { $$ = $2; }
   ;

/* ------------------ PROTOTIPOS DE FUNCIONES ------------------ */
prototipo_funcion
   : tipo_basico IDENTIFICADOR '(' parametros_opt ')' ';' {
       ElementoEntrada* params = (ElementoEntrada*) $4;
       int cantidad = 0;
       if (params != NULL) {
           while (params[cantidad].nombre != NULL) cantidad++;
       }
       UnidadSintactica us = US_crear_funcion(
           $2, FUNC_PROTOTIPO, $1, params, cantidad,
           (Ubicacion){ yylloc.first_line, yylloc.first_column }
       );
       agregar_elemento_lista(&lista_funciones, us);
       free($1);
       free($2);
   }
   | error ';' {
       UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
           strdup("Error sintáctico en prototipo de función"), 
           (Ubicacion){ yylloc.first_line, yylloc.first_column });
       agregar_elemento_lista(&lista_no_reconocidos, us);
       yyerrok;
   }
   ;


parametros_opt
   : { $$ = NULL; }
   | lista_parametros { $$ = $1; }
   ;


parametro
   : tipo_basico IDENTIFICADOR {
       ElementoEntrada* arr = malloc(2 * sizeof(ElementoEntrada));
       arr[0].tipo = strdup($1);
       arr[0].nombre = strdup($2);
       arr[1].tipo = NULL;
       arr[1].nombre = NULL;
       $$ = (void*) arr;
       free($1);
       free($2);
   }
   ;


lista_parametros
   : parametro { $$ = $1; }
   | lista_parametros ',' parametro {
       ElementoEntrada* arr = (ElementoEntrada*) $1;
       int count = 0;
       while (arr[count].nombre != NULL) count++;
       ElementoEntrada* nuevo = (ElementoEntrada*) $3;
       arr = realloc(arr, (count + 2) * sizeof(ElementoEntrada));
       arr[count] = nuevo[0];
       arr[count + 1].tipo = NULL;
       arr[count + 1].nombre = NULL;
       free(nuevo);
       $$ = (void*) arr;
   }
   ;


/* ------------------ SENTENCIAS ------------------ */


sentencia
   : sentencia_expr
   | sentencia_compuesta
   | sentencia_if
   | sentencia_switch
   | sentencia_while
   | sentencia_do_while
   | sentencia_for
   | sentencia_case
   | sentencia_default
   | sentencia_continue
   | sentencia_break
   | sentencia_return
   | error ';' {
       /* Error en sentencia, recuperar en punto y coma */
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
           strdup("Error sintáctico en sentencia"), 
           (Ubicacion){ yylloc.first_line, yylloc.first_column });
       agregar_elemento_lista(&lista_no_reconocidos, *us);
       free(us);
       yyerrok;
       $$ = NULL;
   }
   ;

// Comentamos la linea de agregar a la lista porque no se pide imprimir las sentencias de este tipo.
sentencia_expr 
   : exp ';' {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_EXPR, (Ubicacion){ yylloc.first_line, yylloc.first_column });
       // agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

// Comentamos la linea de agregar a la lista porque no se pide imprimir las sentencias compuestas.
sentencia_compuesta 
   : '{' lista_sentencias_opt '}' {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_COMPUESTA, (Ubicacion){ yylloc.first_line, yylloc.first_column });
       // agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;
   
lista_sentencias_opt
   : 
   | lista_sentencias
   ;

lista_sentencias
   : elemento_bloque
   | lista_sentencias elemento_bloque
   ;

elemento_bloque
   : sentencia
   | declaracion
   | '\n'
   ;

sentencia_if
   : IF '(' exp ')' sentencia {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_IF, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   | IF '(' exp ')' sentencia ELSE sentencia {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_IF_ELSE, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_switch
   : SWITCH '(' exp ')' sentencia {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_SWITCH, (Ubicacion){ @1.first_line, @1.first_column  });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_while
   : WHILE '(' exp ')' sentencia {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_WHILE, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_do_while
   : DO sentencia WHILE '(' exp ')' ';' {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_DO_WHILE, (Ubicacion){ @1.first_line, @1.first_column  });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_for
   : FOR '(' exp_opt ';' exp_opt ';' exp_opt ')' sentencia {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_FOR, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_expr_opt
   : 
   | sentencia_expr
   ;

exp_opt
   : 
   | exp
   ;

sentencia_case
   : CASE TOKEN_CONST ':' sentencia {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_CASE, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_default
   : DEFAULT ':' sentencia {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_DEFAULT, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_continue
   : CONTINUE ';' {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_CONTINUE, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_break
   : BREAK ';' {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_BREAK, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   ;

sentencia_return
   : RETURN ';' {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_RETURN, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$ = us;
   }
   | RETURN exp ';' {
       UnidadSintactica* us = malloc(sizeof(UnidadSintactica));
       *us = US_crear_sentencia(SENT_RETURN, (Ubicacion){ @1.first_line, @1.first_column });
       agregar_elemento_lista(&lista_sentencias, *us);
       $$=us;
}

/* ------------------ DEFINICIONES DE FUNCIONES ------------------ */

definicion_funcion
    : tipo_basico IDENTIFICADOR '(' parametros_opt ')' sentencia_compuesta {
        ElementoEntrada* params = (ElementoEntrada*) $4;
        int cantidad = 0;
        if (params != NULL) {
            while (params[cantidad].nombre != NULL) cantidad++;
        }

        UnidadSintactica us = US_crear_funcion(
            $2, FUNC_DEFINICION, $1, params, cantidad,
            (Ubicacion){ @1.first_line, @1.first_column }
        );
        agregar_elemento_lista(&lista_funciones, us);
        free($1);
        free($2);
    }
    | error '}' {
        /* Error en definición de función, recuperar en llave de cierre */
        UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS, 
            strdup("Error sintáctico en definición de función"), 
            (Ubicacion){ yylloc.first_line, yylloc.first_column });
        agregar_elemento_lista(&lista_no_reconocidos, us);
        yyerrok;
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
      yyerror("Error al abrir el archivo de entrada");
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
   fprintf(salida, "\n");
   imprimir_sentencias(salida);
   fprintf(salida, "\n");
   imprimir_no_reconocidos(salida);


   liberar_memoria_lista(&lista_declaraciones);
   liberar_memoria_lista(&lista_funciones);
   liberar_memoria_lista(&lista_sentencias);
   liberar_memoria_lista(&lista_no_reconocidos);


   return 0;
}


   /* Definición de la funcion yyerror para reportar errores, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char* literalCadena) {
       fprintf(stderr, "Bison: %d:%d: %s\n", yylloc.first_line, yylloc.first_column, literalCadena);
}


/* Fin de la sección de epílogo (código de usuario) */

