#include "../include/expressions.h"

SyntaxElementList list_expressions;

const SyntaxElementList* expressions_list(void) {
    return &list_expressions;
}

void expressions_print(FILE *out) {
    (void)out; // TODO implementar
}


