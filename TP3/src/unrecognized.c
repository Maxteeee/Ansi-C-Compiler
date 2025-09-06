#include "../include/unrecognized.h"

SyntaxElementList list_unrecognized;

const SyntaxElementList* unrecognized_list(void) {
    return &list_unrecognized;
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

void unrecognized_print(FILE *out) {
    (void)out; //TODO implementar
}


