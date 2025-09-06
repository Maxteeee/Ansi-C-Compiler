#ifndef UNRECOGNIZED_H
#define UNRECOGNIZED_H

#include "./syntax.h"
#include "./utils.h"
#include <stdio.h>

extern SyntaxElementList list_unrecognized;

void unrecognized_print(FILE *out);
const SyntaxElementList* unrecognized_list(void);

#endif


