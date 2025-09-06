#ifndef EXPRESSIONS_H
#define EXPRESSIONS_H

#include "./syntax.h"
#include "./utils.h"
#include <stdio.h>

extern SyntaxElementList list_expressions;

SyntaxElement SE_make_expression(uint32_t kind, Location location, StringView lexeme);

void expressions_print(FILE *out);
const SyntaxElementList* expressions_list(void);

#endif


