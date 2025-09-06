#ifndef STATEMENTS_H
#define STATEMENTS_H

#include "./syntax.h"
#include "./utils.h"
#include <stdio.h>

extern SyntaxElementList list_statements;

void statements_print(FILE *out);
const SyntaxElementList* statements_list(void);

#endif


