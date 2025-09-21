
/* Inicio de la sección de definiciones. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* De esas formas podemos poner declaraciones y definiciones de C y directivas del preprocesador */
    /* 2. Los comentarios (sólo hay de múltiples líneas) sin sangría también se copian tal cual al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

%{

#include "general.h"
#include "../include/categorias/no_reconocido.h"

/* Es indispensable que incluyamos el archivo de cabecera con las definiciones de YACC (*.tab.h) que se genera a partir del archivo fuente de YACC (*.y) */
#include "parser.tab.h"

char* buffer_error = NULL;
size_t buffer_len = 0;
size_t buffer_cap = 0;

void append_to_buffer(const char* texto) {
    size_t len = strlen(texto);
    if (buffer_len + len + 1 >= buffer_cap) {
        buffer_cap = (buffer_cap + len + 1) * 2;
        buffer_error = realloc(buffer_error, buffer_cap);
    }
    memcpy(buffer_error + buffer_len, texto, len);
    buffer_len += len;
    buffer_error[buffer_len] = '\0';
}

void reset_buffer() {
    buffer_len = 0;
    if (buffer_error != NULL)
        buffer_error[0] = '\0';
}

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
    append_to_buffer(yytext);
    yylloc.last_column += yyleng;
    yylval.unsigned_long_type = strtoul(yytext, NULL, 16);
    return TOKEN_CONST;
}

0{octdigito}* {
    append_to_buffer(yytext);
    yylloc.last_column += yyleng;
    yylval.unsigned_long_type = strtoul(yytext, NULL, 8);
    return TOKEN_CONST;
}

{digito}+"."{digito}+([eE][+-]?{digito}+)?[fFlL]? {
    append_to_buffer(yytext);
    yylloc.last_column += yyleng;
    yylval.double_type = strtod(yytext, NULL);
    return TOKEN_CONST;
}

\'([^\\']|\\[nt0'"\\]|\\[0-7]{1,3}|\\x{hexdigito}+)?\' {
    append_to_buffer(yytext);
    yylloc.last_column += yyleng;
    yylval.char_type = yytext[0]; 
    return TOKEN_CONST;
}

[1-9]{digito}* {
    append_to_buffer(yytext);
    yylloc.last_column += yyleng;
    yylval.unsigned_long_type = strtoul(yytext, NULL, 10);
    return TOKEN_CONST;
}

"auto"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return AUTO; }
"extern"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return EXTERN; }
"register"  {  append_to_buffer(yytext); yylloc.last_column += yyleng; return REGISTER; }
"static"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return STATIC; }
"typedef"   {  append_to_buffer(yytext); yylloc.last_column += yyleng; return TYPEDEF; }

"char"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return CHAR; }
"double"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return DOUBLE; }
"float"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return FLOAT; }
"int"       {  append_to_buffer(yytext); yylloc.last_column += yyleng; return INT; }
"long"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return LONG; }
"short"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return SHORT; }
"signed"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return SIGNED; }
"unsigned"  {  append_to_buffer(yytext); yylloc.last_column += yyleng; return UNSIGNED; }
"void"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return VOID; }

"const"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return CONST; }
"volatile"  {  append_to_buffer(yytext); yylloc.last_column += yyleng; return VOLATILE; }

"struct"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return STRUCT; }
"union"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return UNION; }

"enum"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ENUM; }

"case"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return CASE; }
"default"   {  append_to_buffer(yytext); yylloc.last_column += yyleng; return DEFAULT; }

"if"        {  append_to_buffer(yytext); yylloc.last_column += yyleng; return IF; }
"else"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ELSE; }
"switch"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return SWITCH; }

"do"        {  append_to_buffer(yytext); yylloc.last_column += yyleng; return DO; }
"for"       {  append_to_buffer(yytext); yylloc.last_column += yyleng; return FOR; }
"while"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return WHILE; }

"break"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return BREAK; }
"continue"  {  append_to_buffer(yytext); yylloc.last_column += yyleng; return CONTINUE; }
"goto"      {  append_to_buffer(yytext); yylloc.last_column += yyleng; return GOTO; }
"return"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return RETURN; }

"sizeof"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return SIZEOF; }

[a-zA-Z_][a-zA-Z0-9_]* {
    append_to_buffer(yytext);
    yylloc.last_column += yyleng;
    yylval.str = strdup(yytext);
    return IDENTIFICADOR;
}

\"([^"\\]|\\.)*\" {
    append_to_buffer(yytext);
    yylloc.last_column += yyleng;
    yylval.str = strdup(yytext);
    return LITERAL_STRING;
}

"++"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return INCR; }   
"--"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return DEC; }  

"*"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '*'; }
"/"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '/'; }

"+"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '+'; }
"-"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '-'; }

"<"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '<'; }
">"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '>'; }
"<="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return MENOR_IGUAL; }
">="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return MAYOR_IGUAL; }

"=="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return IGUALDAD; }
"!="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return NO_IGUALDAD; }

"&&"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return AND; }
"||"    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return OR; }

"="     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '='; }
"+="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ASSIGN_ADD; }
"-="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ASSIGN_SUB; }
"*="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ASSIGN_MULT; }
"/="    {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ASSIGN_DIV; }

"("     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '('; }
")"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ')'; }
","     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ','; }

"{" {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '{'; }
"}" {  append_to_buffer(yytext); yylloc.last_column += yyleng; return '}'; }

";"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ';'; }

":"     {  append_to_buffer(yytext); yylloc.last_column += yyleng; return ':'; }

[ \t]+ {  append_to_buffer(yytext); yylloc.first_column = yylloc.last_column += yyleng; }

\n {
        append_to_buffer(yytext);
        yylloc.first_line = yylloc.last_line += yyleng;
        yylloc.first_column = yylloc.last_column = INICIO_CONTEO_COLUMNA;
        reset_buffer();
        return '\n';
    }

[@$`\\][^ \t\n\r]* { 
    yylloc.last_column += yyleng; 
    
    UnidadSintactica us = US_crear_no_reconocido(NO_REC_TOKEN, 
        strdup(yytext), 
        (Ubicacion){ yylloc.first_line, yylloc.first_column });
    agregar_elemento_lista(&lista_no_reconocidos, us);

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