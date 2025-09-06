#ifndef SYNTAX_H
#define SYNTAX_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint32_t line;
    uint32_t column;
} Location;

typedef struct {
    const char *data;
    size_t length;
} StringView;

typedef enum {
    CAT_EXPRESSION,
    CAT_DECLARATION,
    CAT_STATEMENT,
    CAT_EXTERNAL_DEFINITION,
    CAT_UNRECOGNIZED
} category_t;

typedef enum {
    EXPR_PRIMARY_ID,
    EXPR_PRIMARY_CONST,
    EXPR_PRIMARY_STRING,
    EXPR_PRIMARY_PAREN,
    EXPR_POSTFIX_CALL,
    EXPR_POSTFIX_INC,
    EXPR_POSTFIX_DEC,
    EXPR_UNARY_PRE_INC,
    EXPR_UNARY_PRE_DEC,
    EXPR_MULT,
    EXPR_ADD,
    EXPR_REL,
    EXPR_EQ,
    EXPR_AND,
    EXPR_OR,
    EXPR_ASSIGN,
    EXPR_ASSIGN_ADD,
    EXPR_ASSIGN_SUB,
    EXPR_ASSIGN_MULT,
    EXPR_ASSIGN_DIV
} expr_t;

typedef enum {
    STMT_EXPR,
    STMT_COMPOUND,
    STMT_IF,
    STMT_IF_ELSE,
    STMT_SWITCH,
    STMT_WHILE,
    STMT_DO_WHILE,
    STMT_FOR,
    STMT_CASE,
    STMT_DEFAULT,
    STMT_CONTINUE,
    STMT_BREAK,
    STMT_RETURN
} stmt_t;

typedef enum {
    FUNC_PROTOTYPE,
    FUNC_DEFINITION
} func_t;

typedef enum {
    UNREC_SYNTAX,
    UNREC_TOKEN
} unrec_t;

typedef struct {
    StringView type;     // Parameter/variable type: "int", "float", "long", etc.
    StringView name;     // Parameter/variable name: "base", "exp", "x", etc.
} InputElement;

typedef struct {
    Location location;           // line and column used everywhere
    category_t category;         // Expression, Declaration, Statement, ExternalDefinition, Unrecognized
    uint32_t kind;              // maps to the category-specific enum (e.g., stmt_t, func_t, expr_t, unrec_t)
    StringView lexeme;          // textual form for identifiers, literals, raw tokens, function names
    StringView returnType;      // return type for functions, variable type for declarations
    InputElement *parameters;   // array of parameters (functions only), variables (declarations only)
    uint32_t paramCount;        // number of parameters/variables (0 if not applicable)
} SyntaxElement;

StringView make_string_ref(const char *str, size_t len);
StringView make_string_from_cstr(const char *str);

// Helper constructors for unified SyntaxElement
SyntaxElement SE_make_statement(uint32_t kind, Location location);
SyntaxElement SE_make_expression(uint32_t kind, Location location, StringView lexeme);
SyntaxElement SE_make_function(StringView name, uint32_t kind, StringView returnType, 
                              InputElement *parameters, uint32_t paramCount, Location location);
SyntaxElement SE_make_variable_declaration(StringView varType, InputElement *variables, 
                                          uint32_t varCount, Location location);
SyntaxElement SE_make_unrecognized(uint32_t kind, StringView lexeme, Location location);

// Helper for InputElement
InputElement IE_make_input_element(StringView type, StringView name);

#endif
