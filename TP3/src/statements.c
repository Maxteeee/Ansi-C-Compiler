#include "../include/statements.h"

SyntaxElementList list_statements;

const SyntaxElementList* statements_list(void) {
    return &list_statements;
}

void statements_print(FILE *out) {
    (void)out; // TODO implementar
}


