#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "./syntax.h"
#include "./utils.h"
#include <stdio.h>

extern SyntaxElementList list_functions;

SyntaxElement SE_make_function(StringView name, uint32_t kind, StringView returnType, 
                              InputElement *parameters, uint32_t paramCount, Location location);

void functions_print(FILE *out);
const SyntaxElementList* functions_list(void);

#endif


