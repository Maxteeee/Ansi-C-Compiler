#include "../include/utils.h"
#include <stdlib.h>

void list_init(SyntaxElementList *list) {
    list->items = NULL;
    list->length = 0;
    list->capacity = 0;
}

void list_push(SyntaxElementList *list, SyntaxElement element) {
    if (list->length >= list->capacity) {
        size_t new_capacity = list->capacity == 0 ? 8 : list->capacity * 2;
        SyntaxElement *new_items = realloc(list->items, new_capacity * sizeof(SyntaxElement));
        if (!new_items) {
            return;
        }
        list->items = new_items;
        list->capacity = new_capacity;
    }
    
    list->items[list->length] = element;
    list->length++;
}

void list_free(SyntaxElementList *list) {
    // Liberar arrays de parámetros para funciones y declaraciones
    for (size_t i = 0; i < list->length; i++) {
        if (list->items[i].parameters != NULL) {
            free(list->items[i].parameters);
        }
    }
    
    free(list->items);
    list->items = NULL;
    list->length = 0;
    list->capacity = 0;
}
