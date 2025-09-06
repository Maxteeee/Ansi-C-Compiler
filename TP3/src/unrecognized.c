#include "../include/unrecognized.h"

SyntaxElementList list_unrecognized;

const SyntaxElementList* unrecognized_list(void) {
    return &list_unrecognized;
}

void unrecognized_print(FILE *out) {
    (void)out; //TODO implementar
}


