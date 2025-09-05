#include "../include/utils.h"
#include <stdlib.h>

void list_init(TokenList *list) {
    list->items = NULL;
    list->length = 0;
    list->capacity = 0;
}

void list_push(TokenList *list, Token token) {
    if (list->length >= list->capacity) {
        size_t new_capacity = list->capacity == 0 ? 8 : list->capacity * 2;
        Token *new_items = realloc(list->items, new_capacity * sizeof(Token));
        if (!new_items) {
            return;
        }
        list->items = new_items;
        list->capacity = new_capacity;
    }
    
    list->items[list->length] = token;
    list->length++;
}

void list_free(TokenList *list) {
    free(list->items);
    list->items = NULL;
    list->length = 0;
    list->capacity = 0;
}
