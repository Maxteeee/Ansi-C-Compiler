
/* Inicio de la sección de definiciones. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* De esas formas podemos poner declaraciones y definiciones de C y directivas del preprocesador */
    /* 2. Los comentarios (sólo hay de múltiples líneas) sin sangría también se copian tal cual al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

%{

#include "general.h"
#include "../include/categorias/no_reconocido.h"

/* Es indispensable que incluyamos el archivo de cabecera con las definiciones de YACC (*.tab.h) que se genera a partir del archivo fuente de YACC (*.y) */
#include "parser.tab.h"

%}

    /* La siguiente línea define explícitamente a yytext como un puntero a un caracter ( char* yytext; ). Ésta es la opción por defecto si no se pone nada. */
%pointer
    /* Con la siguiente opción la función de análisis int yylex(void); se comporta como si en la sección de usuario existiera la función int yywrap(void) return 1; la cual devuelve verdadero (no-cero), haciendo que una vez que la función de análisis int yylex(void) reciba una indicación de EOF desde YY_INPUT, asuma que no hay nada más para analizar de yyin y finalice (haciendo un return 0;) */
%option noyywrap

    /* Condiciones de arranque inclusivas */
/* %s */
    /* Condiciones de arranque exclusivas */
/* %x tokenNoReconocido */

    /* Declaraciones con cada nombre y su definición; se utilizan para simplificar las reglas */

digito [0-9]
hexdigito [0-9a-fA-F]
octdigito [0-7]

/* Fin de la sección de definiciones */

/* Inicio de la sección de reglas. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* Esto podría utilizarse para declarar variables que son locales a la rutina de análisis léxico y (después de las declaraciones) al código que debe ejecutarse siempre que se entra a la rutina de análisis léxico */
    /* 2. NO pueden hacerse comentarios sin sangría, ya que estos no se copian literalmente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
%%

    reinicializarUbicacion();

0[xX]{hexdigito}+ {
    yylloc.last_column += yyleng;
    yylval.unsigned_long_type = strtoul(yytext, NULL, 16);
    return TOKEN_CONST;
}

0{octdigito}* {
    yylloc.last_column += yyleng;
    yylval.unsigned_long_type = strtoul(yytext, NULL, 8);
    return TOKEN_CONST;
}

{digito}+"."{digito}+([eE][+-]?{digito}+)?[fFlL]? {
    yylloc.last_column += yyleng;
    yylval.double_type = strtod(yytext, NULL);
    return TOKEN_CONST;
}

\'([^\\']|\\[nt0'"\\]|\\[0-7]{1,3}|\\x{hexdigito}+)?\' {
    yylloc.last_column += yyleng;
    yylval.char_type = yytext[0]; 
    return TOKEN_CONST;
}

[1-9]{digito}* {
    yylloc.last_column += yyleng;
    yylval.unsigned_long_type = strtoul(yytext, NULL, 10);
    return TOKEN_CONST;
}

"auto"      { yylloc.last_column += yyleng; return AUTO; }
"extern"    { yylloc.last_column += yyleng; return EXTERN; }
"register"  { yylloc.last_column += yyleng; return REGISTER; }
"static"    { yylloc.last_column += yyleng; return STATIC; }
"typedef"   { yylloc.last_column += yyleng; return TYPEDEF; }

"char"      { yylloc.last_column += yyleng; return CHAR; }
"double"    { yylloc.last_column += yyleng; return DOUBLE; }
"float"     { yylloc.last_column += yyleng; return FLOAT; }
"int"       { yylloc.last_column += yyleng; return INT; }
"long"      { yylloc.last_column += yyleng; return LONG; }
"short"     { yylloc.last_column += yyleng; return SHORT; }
"signed"    { yylloc.last_column += yyleng; return SIGNED; }
"unsigned"  { yylloc.last_column += yyleng; return UNSIGNED; }
"void"      { yylloc.last_column += yyleng; return VOID; }

"const"     { yylloc.last_column += yyleng; return CONST; }
"volatile"  { yylloc.last_column += yyleng; return VOLATILE; }

"struct"    { yylloc.last_column += yyleng; return STRUCT; }
"union"     { yylloc.last_column += yyleng; return UNION; }

"enum"      { yylloc.last_column += yyleng; return ENUM; }

"case"      { yylloc.last_column += yyleng; return CASE; }
"default"   { yylloc.last_column += yyleng; return DEFAULT; }

"if"        { yylloc.last_column += yyleng; return IF; }
"else"      { yylloc.last_column += yyleng; return ELSE; }
"switch"    { yylloc.last_column += yyleng; return SWITCH; }

"do"        { yylloc.last_column += yyleng; return DO; }
"for"       { yylloc.last_column += yyleng; return FOR; }
"while"     { yylloc.last_column += yyleng; return WHILE; }

"break"     { yylloc.last_column += yyleng; return BREAK; }
"continue"  { yylloc.last_column += yyleng; return CONTINUE; }
"goto"      { yylloc.last_column += yyleng; return GOTO; }
"return"    { yylloc.last_column += yyleng; return RETURN; }

"sizeof"    { yylloc.last_column += yyleng; return SIZEOF; }

[a-zA-Z_][a-zA-Z0-9_]* {
    yylloc.last_column += yyleng;
    yylval.str = strdup(yytext);
    return IDENTIFICADOR;
}

\"([^"\\]|\\.)*\" {
    yylloc.last_column += yyleng;
    yylval.str = strdup(yytext);
    return LITERAL_STRING;
}

"++"    { yylloc.last_column += yyleng; return INCR; }   
"--"    { yylloc.last_column += yyleng; return DEC; }  

"*"     { yylloc.last_column += yyleng; return '*'; }
"/"     { yylloc.last_column += yyleng; return '/'; }

"+"     { yylloc.last_column += yyleng; return '+'; }
"-"     { yylloc.last_column += yyleng; return '-'; }

"<"     { yylloc.last_column += yyleng; return '<'; }
">"     { yylloc.last_column += yyleng; return '>'; }
"<="    { yylloc.last_column += yyleng; return MENOR_IGUAL; }
">="    { yylloc.last_column += yyleng; return MAYOR_IGUAL; }

"=="    { yylloc.last_column += yyleng; return IGUALDAD; }
"!="    { yylloc.last_column += yyleng; return NO_IGUALDAD; }

"&&"    { yylloc.last_column += yyleng; return AND; }
"||"    { yylloc.last_column += yyleng; return OR; }

"="     { yylloc.last_column += yyleng; return '='; }
"+="    { yylloc.last_column += yyleng; return ASSIGN_ADD; }
"-="    { yylloc.last_column += yyleng; return ASSIGN_SUB; }
"*="    { yylloc.last_column += yyleng; return ASSIGN_MULT; }
"/="    { yylloc.last_column += yyleng; return ASSIGN_DIV; }

"("     { yylloc.last_column += yyleng; return '('; }
")"     { yylloc.last_column += yyleng; return ')'; }
","     { yylloc.last_column += yyleng; return ','; }

"{" { yylloc.last_column += yyleng; return '{'; }
"}" { yylloc.last_column += yyleng; return '}'; }

";"     { yylloc.last_column += yyleng; return ';'; }

":"     { yylloc.last_column += yyleng; return ':'; }

[ \t]+ { yylloc.first_column = yylloc.last_column += yyleng; }

\n {
        yylloc.first_line = yylloc.last_line += yyleng;
        yylloc.first_column = yylloc.last_column = INICIO_CONTEO_COLUMNA;
        return '\n';
    }

[@$`\\][^ \t\n\r]* { 
    yylloc.last_column += yyleng; 
    
    UnidadSintactica us = US_crear_no_reconocido(NO_REC_TOKEN, 
        strdup(yytext), 
        (Ubicacion){ yylloc.first_line, yylloc.first_column });
    agregar_elemento_lista(&lista_no_reconocidos, us);
    
    fprintf(stderr, "Flex: %d:%d: Error lexico: token no reconocido: %s\n", 
        yylloc.first_line, yylloc.first_column, yytext); 
}


    /* Reglas por defecto de Flex: */
        /* <*>.|\n { ECHO; } */
            /* (ECHO; escribe yytext en la salida del escáner: FILE* yyout (variable global a la cual por defecto se le asigna stdout)) */
        /* <<EOF>> { yyterminate(); } */
            /* (yyterminate(); hace que la función yylex finalice retornando un 0, indicando un fin-de-entrada (EOF)) */

%%
/* Fin de la sección de reglas */ 

/* Inicio de la sección de código de usuario, la cual: */
	/* 1. Se utiliza para rutinas de complemento que llaman al analizador léxico o son llamadas por este; la presencia de esta sección es opcional */
    /* 2. Toda esta sección simplemente se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

/* Fin de la sección de código de usuario */