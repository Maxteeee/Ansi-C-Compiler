#ifndef DECLARATIONS_H
#define DECLARATIONS_H

#include "./syntax.h"
#include "./utils.h"
#include <stdio.h>

extern SyntaxElementList list_declarations;

SyntaxElement SE_make_variable_declaration(StringView varType, InputElement *variables, 
                                          uint32_t varCount, Location location);

void declarations_print(FILE *out);
const SyntaxElementList* declarations_list(void);

#endif


