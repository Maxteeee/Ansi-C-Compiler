#include "../include/declarations.h"

SyntaxElementList list_declarations;

const SyntaxElementList* declarations_list(void) {
    return &list_declarations;
}

SyntaxElement SE_make_variable_declaration(StringView varType, InputElement *variables, 
                                          uint32_t varCount, Location location) {
    SyntaxElement se = {0};
    se.location = location;
    se.category = CAT_DECLARATION;
    se.kind = 0;
    se.lexeme = make_string_from_cstr("");
    se.returnType = varType;
    se.parameters = variables;
    se.paramCount = varCount;
    return se;
}

void declarations_print(FILE *out) {
    (void)out; // TODO implementar
}


