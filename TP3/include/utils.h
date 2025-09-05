#ifndef UTILS_H
#define UTILS_H

#include "./tokens.h"

typedef struct {
    Token *items;
    size_t length;
    size_t capacity;
} TokenList;

void list_init(TokenList *list);
void list_push(TokenList *list, Token token);
void list_free(TokenList *list);

#endif
