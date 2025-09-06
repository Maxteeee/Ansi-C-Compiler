/* Inicio de la seccion de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */
%{
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>


#include "../include/general.h"
#include "../include/syntax.h"
#include "../include/utils.h"

	/* Declaración de la funcion yylex del analizador léxico, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla cada vez que solicite un nuevo token */
extern int yylex(void);
	/* Declaracion de la función yyerror para reportar errores, necesaria para que la función yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char*);

SyntaxElementList syntax_list;

void inicializar_syntax() {
        // TODO separar en diferentes listas de elementos sintácticos según categoria a imprimir
    list_init(&syntax_list);
}

SyntaxElement make_syntax_element(category_t category, uint32_t kind, StringView lexeme, Location location) {
    SyntaxElement se;
    se.category = category;
    se.kind = kind;
    se.lexeme = lexeme;
    se.location = location;
    se.type = make_string_from_cstr("");
    se.paramCount = 0;
    se.signature = make_string_from_cstr("");
    return se;
}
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
    void* element;
}

        /* Tokens básicos */
%token <unsigned_long_type> TOKEN_CONST
%token <str> IDENTIFIER LITERAL_STRING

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

	/* */
%type <unsigned_long_type> exp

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
        : /* intencionalmente se deja el resto de esta línea vacía: es la producción nula */
        | input line
        ;

line
        : '\n'
        | exp '\n'  { printf ("El resultado de la expresion es: %lu\n", $1); YYACCEPT; } /* la macro 'YYACEPT;' produce que la función yyparse() retorne inmediatamente con valor 0 */
        ;

exp
        : TOKEN_CONST {
                char buf[64];
                snprintf(buf, sizeof(buf), "%lu", $1);
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_PRIMARY_CONST, make_string_from_cstr(buf),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $1;
        }
        | IDENTIFIER {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_PRIMARY_ID,
                                make_string_from_cstr($1),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                free($1);
                $$ = 0;
        }
        | LITERAL_STRING {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_PRIMARY_STRING,
                                make_string_from_cstr($1),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                free($1);
                $$ = 0;
        }

         /* Postfijos */
        | exp INC {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_POSTFIX_INC, make_string_from_cstr("++"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $1 + 1;
        }
        | exp DEC {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_POSTFIX_DEC, make_string_from_cstr("--"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $1 - 1;
        }

        /* Prefijos */
        | INC exp {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_UNARY_PRE_INC, make_string_from_cstr("++"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $2 + 1;
        }
        | DEC exp {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_UNARY_PRE_DEC, make_string_from_cstr("--"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $2 - 1;
        }

        /* Operadores aditivos */
        | exp '+' exp {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_ADD,
                                make_string_from_cstr("+"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $1 + $3;
        }
        | exp '-' exp {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_ADD,
                                make_string_from_cstr("-"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $1 - $3;
        }

        /* Operadores multiplicativos */
        | exp '*' exp {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_MULT,
                                make_string_from_cstr("*"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $1 * $3;
        }
        | exp '/' exp {
                SyntaxElement se = make_syntax_element(CAT_EXPRESSION, EXPR_MULT,
                                make_string_from_cstr("/"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&syntax_list, se);
                $$ = $1 / $3;
        }
        ;

statement_terminator:	';' | '\n'

%%
/* Fin de la sección de reglas gramaticales */

/* Inicio de la sección de epílogo (código de usuario) */

int main(int argc, char *argv[]) {
        inicializarUbicacion();
        list_init(&syntax_list);

        #if YYDEBUG
                yydebug = 1;
        #endif

        while(1) {
                printf("Ingrese una expresion aritmetica en notacion polaca inversa para resolver:\n");
                printf("(La funcion yyparse ha retornado con valor: %d)\n\n", yyparse());
                /* Valor | Significado */
                /*   0   | Análisis sintáctico exitoso (debido a un fin de entrada (EOF) indicado por el analizador léxico (yylex), ó bien a una invocación de la macro YYACCEPT) */
                /*   1   | Fallo en el análisis sintáctico (debido a un error en el análisis sintáctico del que no se pudo recuperar, ó bien a una invocación de la macro YYABORT) */
                /*   2   | Fallo en el análisis sintáctico (debido a un agotamiento de memoria) */
        }

        pausa();
        return 0;
}

	/* Definición de la funcion yyerror para reportar errores, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char* literalCadena) {
        fprintf(stderr, "Bison: %d:%d: %s\n", yylloc.first_line, yylloc.first_column, literalCadena);
}

/* Fin de la sección de epílogo (código de usuario) */