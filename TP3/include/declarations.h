#ifndef DECLARATIONS_H
#define DECLARATIONS_H

#include "./syntax.h"
#include "./utils.h"
#include <stdio.h>

extern SyntaxElementList list_declarations;

void declarations_print(FILE *out);
const SyntaxElementList* declarations_list(void);

#endif


