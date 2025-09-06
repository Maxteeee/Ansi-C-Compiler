#include "../include/declarations.h"

SyntaxElementList list_declarations;

const SyntaxElementList* declarations_list(void) {
    return &list_declarations;
}

void declarations_print(FILE *out) {
    (void)out; // TODO implementar
}


