#include "../include/expressions.h"

SyntaxElementList list_expressions;

const SyntaxElementList* expressions_list(void) {
    return &list_expressions;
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

void expressions_print(FILE *out) {
    (void)out; // TODO implementar
}


