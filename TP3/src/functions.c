#include "../include/functions.h"

SyntaxElementList list_functions;

const SyntaxElementList* functions_list(void) {
    return &list_functions;
}

void functions_print(FILE *out) {
    (void)out; // TODO implementar
}


