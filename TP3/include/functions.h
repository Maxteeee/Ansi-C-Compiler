#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "./syntax.h"
#include "./utils.h"
#include <stdio.h>

extern SyntaxElementList list_functions;

void functions_print(FILE *out);
const SyntaxElementList* functions_list(void);

#endif


