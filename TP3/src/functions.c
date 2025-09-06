#include "../include/functions.h"

SyntaxElementList list_functions;

const SyntaxElementList* functions_list(void) {
    return &list_functions;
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

void functions_print(FILE *out) {
    (void)out; // TODO implementar
}


