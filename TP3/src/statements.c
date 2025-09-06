#include "../include/statements.h"

SyntaxElementList list_statements;

const SyntaxElementList* statements_list(void) {
    return &list_statements;
}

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

void statements_print(FILE *out) {
    (void)out; // TODO implementar
}


