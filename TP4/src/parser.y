/* Inicio de la seccion de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */
%{
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "../include/general.h"
#include "../include/utils.h"
#include "../include/categorias/declaraciones.h"
#include "../include/categorias/funciones.h"
#include "../include/categorias/no_reconocido.h"
#include "../include/ts.h"
#include "../include/errores_semanticos.h"
#include "../include/validaciones_return.h"

   /* Declaración de la funcion yylex del analizador léxico, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla cada vez que solicite un nuevo token */
extern int yylex(void);
   /* Declaracion de la función yyerror para reportar errores, necesaria para que la función yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char*);

extern char* buffer_error;
void agregar_al_buffer(const char* texto);
void reset_buffer(void);

static char* tipo_declaracion_actual = NULL;

void inicializar_sintaxis(void) {
   iniciar_lista(&lista_no_reconocidos);
   iniciar_lista(&TS);
}

extern FILE* yyin;
%}
/* Fin de la sección de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */


/* Inicio de la sección de declaraciones de Bison */


   /* Para requerir una versión mínima de Bison para procesar la gramática */
/* %require "2.4.1" */


   /* Para requirle a Bison que describa más detalladamente los mensajes de error al invocar a yyerror */
%define parse.error verbose
   /* Nota: esta directiva es para Bison 2.x. En Bison v3.0+, se reemplazó por: %define parse.error verbose */


   /* Para activar el seguimiento de las ubicaciones de los tokens (número de linea, número de columna) */
%locations


   /* Para especificar la colección completa de posibles tipos de datos para los valores semánticos */
%union {
   unsigned long unsigned_long_type;
   double double_type;
   char char_type;
   char* str;
   void* ptr;
}


/* Tokens de incremento/decremento */
%token INCR DEC

/* Tokens de tipos básicos */
%token CHAR DOUBLE FLOAT INT LONG SHORT SIGNED UNSIGNED VOID CONST

/* Tokens de control de flujo */
%token IF ELSE SWITCH CASE DEFAULT
%token DO FOR WHILE
%token BREAK CONTINUE RETURN


/* Tokens de operadores */
%token MAYOR_IGUAL IGUALDAD NO_IGUALDAD OR AND
%token ASIGNACION_SUMA ASIGNACION_RESTA ASIGNACION_MULT ASIGNACION_DIV

%token CONST_NUM LITERAL_CADENA


%token <str> IDENTIFICADOR
%type <str> tipo_basico modificador_opcional tipo_primario
%type <ptr> asignacion_opt declarador
%type <ptr> parametros_opt lista_parametros parametro
%type <ptr> argument_list argument_list_opt
%type <str> exp primary_exp


/* Precedencia y asociatividad de operadores*/
%right '=' ASIGNACION_SUMA ASIGNACION_RESTA ASIGNACION_MULT ASIGNACION_DIV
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
   :
   | input line
   ;

line 
   : '\n'
   | declaracion '\n' 
   | prototipo_funcion '\n'
   | definicion_funcion '\n'
   | error '\n' {
    UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS,
        strdup(buffer_error),
        (Ubicacion){ @1.first_line, @1.first_column });
    agregar_elemento_lista(&lista_no_reconocidos, us);
    reset_buffer();
    yyerrok;
   }
   | error ';' {
    UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS,
        strdup(buffer_error),
        (Ubicacion){ @1.first_line, @1.first_column });
    agregar_elemento_lista(&lista_no_reconocidos, us);
    reset_buffer();
    yyerrok;
   }
 ;

/* ------------------ EXPRESIONES ------------------ */
exp
   : primary_exp 
   | exp INCR { $$ = $1; }
   | exp DEC { $$ = $1; }
   | INCR exp { $$ = $2; }
   | DEC exp { $$ = $2; }
   | '+' exp %prec INCR { $$ = $2; }
   | '-' exp %prec INCR { $$ = $2; }
   | exp '+' exp { $$ = $1; free($3); }
   | exp '-' exp { $$ = $1; free($3); }
   | exp '*' exp 
       {
    
        const char* rawIzq = $1;
        const char* rawDer = $3;

      
        char* tipoIzq = strdup(TS_es_identificador(rawIzq) ? TS_buscar_tipo(rawIzq) : rawIzq);
        char* tipoDer = strdup(TS_es_identificador(rawDer) ? TS_buscar_tipo(rawDer) : rawDer);

        char* tipoResultado = NULL;

     
         if (!TS_tipos_compatibles_para_mult(tipoIzq, tipoDer)) {
         char* msg = malloc(256);
         sprintf(msg, "Operandos invalidos del operador binario * (tienen '%s' y '%s')", tipoIzq, tipoDer);
         agregar_error_semantico(@2.first_line, @2.first_column, msg, NULL);
         free(msg);

         tipoResultado = strdup("error");
      } else {
         tipoResultado = strdup(tipoIzq);
      }

        $$ = tipoResultado;

  
        free(tipoIzq);
        free(tipoDer);
        free($1);
        free($3);
    }
   | exp '/' exp { $$ = $1; free($3); }
   | exp '<' exp { $$ = strdup("int"); free($1); free($3); }
   | exp '>' exp { $$ = strdup("int"); free($1); free($3); }
   | exp MENOR_IGUAL exp { $$ = strdup("int"); free($1); free($3); }
   | exp MAYOR_IGUAL exp { $$ = strdup("int"); free($1); free($3); }
   | exp IGUALDAD exp { $$ = strdup("int"); free($1); free($3); }
   | exp NO_IGUALDAD exp { $$ = strdup("int"); free($1); free($3); }
   | exp AND exp { $$ = strdup("int"); free($1); free($3); }
   | exp OR exp { $$ = strdup("int"); free($1); free($3); }
   | exp '=' exp  
   {
      const char* izq = $1;
      const char* der = $3;

      // Verificamos que el lado izquierdo sea un identificador válido (lvalue)
      if (!TS_es_identificador(izq)) {
         agregar_error_semantico(@1.first_line, @1.first_column,
            "Se requiere un valor-L modificable como operando izquierdo de la asignacion", NULL);
         $$ = strdup("error");
      } else {
         UnidadSintactica* simbolo = TS_buscar(izq);

         if (!simbolo) {
            agregar_error_semantico(@1.first_line, @1.first_column,
               "Se requiere un valor-L modificable como operando izquierdo de la asignacion", NULL);
            $$ = strdup("error");
         } else {
            // Verificar si es const
            if (simbolo->tipoRetorno && strstr(simbolo->tipoRetorno, "const")) {
               char* msg = malloc(128);
               sprintf(msg, "Asignacion de la variable de solo lectura '%s'", simbolo->lexema);
               agregar_error_semantico(@2.first_line, @2.first_column, msg, NULL);
               free(msg);
            }

            /* // Verificar tipo de la expresión derecha
            const char* tipoIzq = simbolo->tipoRetorno;
            const char* tipoDer = TS_es_identificador(der) ? TS_buscar_tipo(der) : der;

            if (tipoIzq && tipoDer && strcmp(tipoIzq, tipoDer) != 0 &&
               strcmp(tipoDer, "error") != 0) {
               char* msg = malloc(256);
               sprintf(msg, "Incompatibilidad de tipos al inicializar el tipo '%s' usando el tipo '%s'",
                        tipoIzq, tipoDer);
               agregar_error_semantico(@2.first_line, @2.first_column, msg, NULL);
               free(msg);
            } */

            //  = strdup(tipoIzq ? tipoIzq : "error");
            $$ = simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
         }
      }

      free((void*)izq);
      free((void*)der);
   }
   | exp ASIGNACION_SUMA exp { $$ = $1; free($3); }
   | exp ASIGNACION_RESTA exp { $$ = $1; free($3); }
   | exp ASIGNACION_MULT exp { $$ = $1; free($3); }
   | exp ASIGNACION_DIV exp { $$ = $1; free($3); }
   | exp '(' argument_list_opt ')' {
      const char* nombreFuncion = $1;
      ElementoEntrada* args = (ElementoEntrada*)$3;
      int cantidadArgs = 0;

      if (args != NULL) {
         while (args[cantidadArgs].nombre != NULL)
               cantidadArgs++;
      }

      UnidadSintactica* simbolo = TS_buscar(nombreFuncion);

      if (!simbolo) {
         // Caso 1: función no declarada
         char* msg = malloc(256);
         sprintf(msg, "Funcion '%s' sin declarar", nombreFuncion);
         agregar_error_semantico(@1.first_line, @1.first_column, msg, NULL);
         free(msg);
         $$ = simbolo && simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
      } else if (simbolo->categoria != CAT_DEFINICION_EXTERNA &&
                  simbolo->categoria != CAT_DECLARACION) {
         // Caso 2: el identificador no es una función
         char* nota = malloc(64);
         sprintf(nota, "declarado aqui: %d:%d", simbolo->ubicacion.linea, simbolo->ubicacion.columna);
         char* msg = malloc(256);
         sprintf(msg, "El objeto invocado '%s' no es una funcion", nombreFuncion);
         agregar_error_semantico(@1.first_line, @1.first_column, msg, nota);
         free(msg);
         free(nota);
         $$ = simbolo && simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
      } else {
         // Caso 6: No se ignora el valor de retorno void como deberia ser
         if (simbolo->tipoRetorno && strcmp(simbolo->tipoRetorno, "void") == 0) {
               char* msg = strdup("No se ignora el valor de retorno void como deberia ser");
               agregar_error_semantico(@1.first_line, @1.first_column, msg, NULL);
               free(msg);
               $$ = strdup("error");
         } 
         else if (cantidadArgs < simbolo->cantidadParametros) {
               // Caso 3: insuficientes argumentos
               char* nota = malloc(64);
               sprintf(nota, "declarado aqui: %d:%d", simbolo->ubicacion.linea, simbolo->ubicacion.columna);
               char* msg = malloc(256);
               sprintf(msg, "Insuficientes argumentos para la funcion '%s'", nombreFuncion);
               agregar_error_semantico(@1.first_line, @1.first_column, msg, nota);
               free(msg);
               free(nota);
               $$ = simbolo && simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
         } 
         else if (cantidadArgs > simbolo->cantidadParametros) {
               // Caso 4: demasiados argumentos
               char* nota = malloc(64);
               sprintf(nota, "declarado aqui: %d:%d", simbolo->ubicacion.linea, simbolo->ubicacion.columna);
               char* msg = malloc(256);
               sprintf(msg, "Demasiados argumentos para la funcion '%s'", nombreFuncion);
               agregar_error_semantico(@1.first_line, @1.first_column, msg, nota);
               free(msg);
               free(nota);
               $$ = simbolo && simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
         } 
         else {
            // Caso 5: verificar tipos de argumentos
            for (int i = 0; i < cantidadArgs; i++) {
               const char* tipoParametro = simbolo->parametros[i].tipo;
               const char* tipoArg = TS_es_identificador(args[i].nombre)
                  ? TS_buscar_tipo(args[i].nombre)
                  : args[i].tipo;

               if (tipoParametro && tipoArg && strcmp(tipoParametro, tipoArg) != 0) {
                  char* nota = malloc(128);
                  sprintf(nota,
                        "se esperaba '%s' pero el argumento es de tipo '%s': %d:%d",
                        tipoParametro, tipoArg,
                        simbolo->ubicacion.linea, simbolo->ubicacion.columna);
                  char* msg = malloc(256);
                  sprintf(msg, "Incompatibilidad de tipos para el argumento #%d de '%s'",
                        i + 1, nombreFuncion);
                  agregar_error_semantico(@3.first_line, @3.first_column, msg, nota);
                  free(msg);
                  free(nota);
                  $$ = simbolo && simbolo->tipoRetorno ? strdup(simbolo->tipoRetorno) : strdup("error");
               }
            }
         }
      }
      free($1);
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
   : CONST_NUM { $$ = strdup("int");}
   | IDENTIFICADOR      { $$ = strdup($1); free($1); }
   | LITERAL_CADENA     { $$ = strdup("char*"); }
   | '(' exp ')'        { $$ = $2; }     
   ;

/* ------------------ DECLARACIONES DE VARIABLES ------------------ */
declaracion
  : tipo_basico primera_variable variables_adicionales ';' {
      free($1);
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
    | CONST       { $$ = strdup("const"); }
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

primera_variable
  : declarador {
      char* tipo = $<str>0; 
      UnidadSintactica us = US_crear_declaracion_variable(
          tipo, (char*)$1,
          (Ubicacion){ @1.first_line, @1.first_column }
      );
      TS_insertar(us);
      tipo_declaracion_actual = strdup(tipo);
      free($1);
  }
  ;

variables_adicionales
  : 
  | variables_adicionales ',' declarador {
      UnidadSintactica us = US_crear_declaracion_variable(
          tipo_declaracion_actual, (char*)$3,
          (Ubicacion){ @3.first_line, @3.first_column }
      );
      TS_insertar(us);
      free($3);
  }
  ;

declarador
  : IDENTIFICADOR asignacion_opt {
      $$ = strdup($1);
      free($1);
  }
  ;

asignacion_opt
   : { $$ = NULL; }
   | '=' exp {
      const char* tipoDeclarado = tipo_declaracion_actual ? tipo_declaracion_actual : "error";
      const char* tipoExp = $2;

      // Si el tipo derecho es un identificador, buscamos su tipo en la TS
      const char* tipoDer = TS_es_identificador(tipoExp) ? TS_buscar_tipo(tipoExp) : tipoExp;

      if (tipoDer == NULL)
         tipoDer = "error";

      if (strcmp(tipoDeclarado, "error") != 0 && strcmp(tipoDer, "error") != 0) {

         // ⚙️ Normalizamos los tipos (removemos "const " si existe)
         char baseIzq[64], baseDer[64];
         strcpy(baseIzq, tipoDeclarado);
         strcpy(baseDer, tipoDer);

         if (strncmp(baseIzq, "const ", 6) == 0)
            memmove(baseIzq, baseIzq + 6, strlen(baseIzq + 6) + 1);
         if (strncmp(baseDer, "const ", 6) == 0)
            memmove(baseDer, baseDer + 6, strlen(baseDer + 6) + 1);

         // ⚙️ Verificamos si son equivalentes en tipos enteros compatibles
         int compatibles_enteros =
            (strcmp(baseIzq, "int") == 0 && strcmp(baseDer, "unsigned int") == 0) ||
            (strcmp(baseIzq, "unsigned int") == 0 && strcmp(baseDer, "int") == 0);

         // ⚙️ Si no son iguales y tampoco son compatibles, reportamos error
         if (strcmp(baseIzq, baseDer) != 0 && !compatibles_enteros) {
            char* msg = malloc(256);
            sprintf(msg,
               "Incompatibilidad de tipos al inicializar el tipo '%s' usando el tipo '%s'",
               tipoDeclarado, tipoDer);
            agregar_error_semantico(@2.first_line, @2.first_column, msg, NULL);
            free(msg);
         }
      }

      free($2);
      $$ = NULL;  
   };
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
      TS_insertar(us);
      free($1);
      free($2);
   }
;


parametros_opt
   : { $$ = NULL; }
   | VOID { $$ = NULL; }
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
   | tipo_basico {
       ElementoEntrada* arr = malloc(2 * sizeof(ElementoEntrada));
       arr[0].tipo = strdup($1);
       arr[0].nombre = strdup("");
       arr[1].tipo = NULL;
       arr[1].nombre = NULL;
       $$ = (void*) arr;
       free($1);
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
   ;

sentencia_expr 
   : exp ';' 
   | exp '\n' {
      /* Error recovery: missing semicolon */
      UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS,
          buffer_error ? strdup(buffer_error) : strdup(""),
          (Ubicacion){ @1.first_line, @1.first_column });
      agregar_elemento_lista(&lista_no_reconocidos, us);
      yyerrok;
   }
   ;

sentencia_compuesta 
   : '{' lista_sentencias_opt '}'
   ;
   
lista_sentencias_opt
   : /* vacío */ 
   | lista_sentencias
   ;

lista_sentencias
   : elemento_bloque
   | lista_sentencias elemento_bloque
   ;

elemento_bloque
   : sentencia 
   | declaracion 
   | '\n' { reset_buffer(); }
   | error ';' {
      UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS,
        strdup(buffer_error),
        (Ubicacion){ @1.last_line, @1.first_column }); 
       agregar_elemento_lista(&lista_no_reconocidos, us);
       reset_buffer();
       yyerrok;
   }
   | error '\n' {
       UnidadSintactica us = US_crear_no_reconocido(NO_REC_SINTAXIS,
       strdup(buffer_error),
        (Ubicacion){ @1.last_line, @1.first_column }); 
       agregar_elemento_lista(&lista_no_reconocidos, us);
       reset_buffer();
       yyerrok;
   }
   ;

sentencia_if
   :  IF '(' exp ')' salto_linea_opt sentencia salto_linea_opt else_opt
   ;

else_opt
   : 
   | ELSE sentencia 
   ;

salto_linea_opt
    : 
    | salto_linea_opt '\n' { reset_buffer(); }
    ;

sentencia_switch
   : SWITCH '(' exp ')' sentencia {
   }
   ;

sentencia_while
   : WHILE '(' exp ')' sentencia {
   }
   ;

sentencia_do_while
   : DO sentencia WHILE '(' exp ')' ';' {
   }
   ;

sentencia_for
   : FOR '(' exp_opt ';' exp_opt ';' exp_opt ')' sentencia {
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
   : CASE CONST_NUM ':' '\n' sentencia {
   }
   | CASE CONST_NUM ':' sentencia {
   }
   ;

sentencia_default
   : DEFAULT ':' '\n' sentencia {
   }
   | DEFAULT ':' sentencia {
   }
   ;

sentencia_continue
   : CONTINUE ';' {
   }
   ;

sentencia_break
   : BREAK ';' {
   }
   ;

sentencia_return
   : RETURN ';' {
        validar_return_sin_valor((Ubicacion){ @1.first_line, @1.first_column });
   }
   | RETURN exp ';' {
        validar_return_con_valor($2, 
                                (Ubicacion){ @2.first_line, @2.first_column },
                                (Ubicacion){ @1.first_line, @1.first_column });
        free($2);
   }

/* ------------------ DEFINICIONES DE FUNCIONES ------------------ */

definicion_funcion
    : tipo_basico IDENTIFICADOR '(' parametros_opt ')' {
      ElementoEntrada* params = (ElementoEntrada*) $4;
      int cantidad = 0;
      if (params != NULL) {
         while (params[cantidad].nombre != NULL) cantidad++;
      }

      UnidadSintactica us = US_crear_funcion(
         $2, FUNC_DEFINICION, $1, params, cantidad,
         (Ubicacion){ @2.first_line, @2.first_column }
      );
      TS_insertar(us);
      TS_establecer_funcion_actual($2);
    } sentencia_compuesta {
      TS_limpiar_funcion_actual();
      free($1);
      free($2);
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

   if (argc >= 3) {
      salida = fopen(argv[2], "w");
      if (!salida) {
         fprintf(stderr, "Error: No se pudo crear el archivo de salida '%s'\n", argv[2]);
         fclose(entrada);
         return 1;
      }
    }

  
   TS_imprimir_variables(salida);
   fprintf(salida, "\n");
   TS_imprimir_funciones(salida);
   fprintf(salida, "\n");
   TS_imprimir_errores_semanticos(salida);
   fprintf(salida, "\n");
   imprimir_no_reconocidos(salida);
  
   if (salida != stdout) {
       fclose(salida);
   }

   fclose(entrada);
   free(buffer_error);

   liberar_memoria_lista(&lista_no_reconocidos);
   liberar_memoria_lista(&TS);
   TS_liberar_errores();
   TS_limpiar_funcion_actual();

   return 0;
}

void yyerror(const char* literalCadena) {
   fprintf(stderr, "Bison: %d:%d: %s\n", yylloc.first_line, yylloc.first_column, literalCadena);

}


/* Fin de la sección de epílogo (código de usuario) */

