/* Inicio de la seccion de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */
%{
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>


#include "general.h"
#include "tokens.h"
#include "utils.h"

	/* Declaración de la funcion yylex del analizador léxico, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla cada vez que solicite un nuevo token */
extern int yylex(void);
	/* Declaracion de la función yyerror para reportar errores, necesaria para que la función yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char*);

TokenList token_list;

void inicializar_tokens() {
        // TODO separar en diferentes listas de tokens según categoria a imprimir
    list_init(&token_list);
}

Token make_token(category_t category, uint32_t kind, StringView lexeme, Location where) {
    Token t;
    t.category = category;
    t.kind = kind;
    t.lexeme = lexeme;
    t.where = where;
    return t;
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
    char* str;
    Token* token;
}

        /* */
%token <unsigned_long_type> TOKEN_CONST
%token <str> IDENTIFIER LITERAL_STRING
%token INCR DEC
// %token AND OR EQ NE LE GE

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
                Token t = make_token(CAT_EXPRESSION, EXPR_PRIMARY_CONST, make_string_from_cstr(buf),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $1;
        }
        | IDENTIFIER {
                Token t = make_token(CAT_EXPRESSION, EXPR_PRIMARY_ID,
                                make_string_from_cstr($1),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                free($1);
                $$ = 0;
        }
        | LITERAL_STRING {
                Token t = make_token(CAT_EXPRESSION, EXPR_PRIMARY_STRING,
                                make_string_from_cstr($1),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                free($1);
                $$ = 0;
        }

         /* Postfijos */
        | exp INCR {
                Token t = make_token(CAT_EXPRESSION, EXPR_POSTFIX_INC, make_string_from_cstr("++"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $1 + 1;
        }
        | exp DEC {
                Token t = make_token(CAT_EXPRESSION, EXPR_POSTFIX_DEC, make_string_from_cstr("--"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $1 - 1;
        }

        /* Prefijos */
        | INCR exp {
                Token t = make_token(CAT_EXPRESSION, EXPR_UNARY_PRE_INC, make_string_from_cstr("++"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $2 + 1;
        }
        | DEC exp {
                Token t = make_token(CAT_EXPRESSION, EXPR_UNARY_PRE_DEC, make_string_from_cstr("--"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $2 - 1;
        }

        /* Operadores aditivos */
        | exp '+' exp {
                Token t = make_token(CAT_EXPRESSION, EXPR_ADD,
                                make_string_from_cstr("+"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $1 + $3;
        }
        | exp '-' exp {
                Token t = make_token(CAT_EXPRESSION, EXPR_ADD,
                                make_string_from_cstr("-"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $1 - $3;
        }

        /* Operadores multiplicativos */
        | exp '*' exp {
                Token t = make_token(CAT_EXPRESSION, EXPR_MULT,
                                make_string_from_cstr("*"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $1 * $3;
        }
        | exp '/' exp {
                Token t = make_token(CAT_EXPRESSION, EXPR_MULT,
                                make_string_from_cstr("/"),
                                (Location){ yylloc.first_line, yylloc.first_column });
                list_push(&token_list, t);
                $$ = $1 / $3;
        }
        ;

statement_terminator:	';' | '\n'

%%
/* Fin de la sección de reglas gramaticales */

/* Inicio de la sección de epílogo (código de usuario) */

int main(int argc, char *argv[]) {
        inicializarUbicacion();
        list_init(&token_list);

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