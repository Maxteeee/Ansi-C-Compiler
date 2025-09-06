#ifndef UTILS_H
#define UTILS_H

#include "./syntax.h"

typedef struct {
    SyntaxElement *items;
    size_t length;
    size_t capacity;
} SyntaxElementList;

void list_init(SyntaxElementList *list);
void list_push(SyntaxElementList *list, SyntaxElement element);
void list_free(SyntaxElementList *list);

#endif
