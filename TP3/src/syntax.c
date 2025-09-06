#include "../include/syntax.h"
#include <string.h>

StringView make_string_ref(const char *str, size_t len) {
    StringView sv = { str, len };
    return sv;
}

StringView make_string_from_cstr(const char *str) {
    StringView sv = { str, str ? strlen(str) : 0 };
    return sv;
}

// Helper constructors for unified SyntaxElement
SyntaxElement SE_make_statement(uint32_t kind, Location location) {
    SyntaxElement se = {0};
    se.location = location;
    se.category = CAT_STATEMENT;
    se.kind = kind;
    se.lexeme = make_string_from_cstr("");
    se.returnType = make_string_from_cstr("");
    se.parameters = NULL;
    se.paramCount = 0;
    return se;
}

SyntaxElement SE_make_expression(uint32_t kind, Location location, StringView lexeme) {
    SyntaxElement se = {0};
    se.location = location;
    se.category = CAT_EXPRESSION;
    se.kind = kind;
    se.lexeme = lexeme;
    se.returnType = make_string_from_cstr("");
    se.parameters = NULL;
    se.paramCount = 0;
    return se;
}

SyntaxElement SE_make_function(StringView name, uint32_t kind, StringView returnType, 
                              InputElement *parameters, uint32_t paramCount, Location location) {
    SyntaxElement se = {0};
    se.location = location;
    se.category = CAT_EXTERNAL_DEFINITION;
    se.kind = kind;
    se.lexeme = name;
    se.returnType = returnType;
    se.parameters = parameters;
    se.paramCount = paramCount;
    return se;
}

SyntaxElement SE_make_variable_declaration(StringView varType, InputElement *variables, 
                                          uint32_t varCount, Location location) {
    SyntaxElement se = {0};
    se.location = location;
    se.category = CAT_DECLARATION;
    se.kind = 0; // Could add declaration kinds later
    se.lexeme = make_string_from_cstr("");
    se.returnType = varType;
    se.parameters = variables;
    se.paramCount = varCount;
    return se;
}

SyntaxElement SE_make_unrecognized(uint32_t kind, StringView lexeme, Location location) {
    SyntaxElement se = {0};
    se.location = location;
    se.category = CAT_UNRECOGNIZED;
    se.kind = kind;
    se.lexeme = lexeme;
    se.returnType = make_string_from_cstr("");
    se.parameters = NULL;
    se.paramCount = 0;
    return se;
}

// Helper for InputElement
InputElement IE_make_input_element(StringView type, StringView name) {
    InputElement ie = {0};
    ie.type = type;
    ie.name = name;
    return ie;
}
