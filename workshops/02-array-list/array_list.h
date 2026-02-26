#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include "item_t.h"
#include <stdbool.h>
typedef struct 
{
    item_t* base;
    int size;
    int max_size;
    item_t* copy;
    int copy_size;
    /* data */
}array_list;

array_list* array_list_build(int n);
bool array_list_is_empty(array_list* al);
int array_list_size(array_list* al);
item_t array_list_get(array_list* al, int i);
void array_list_set(array_list* al, int i, item_t x);
item_t array_list_delete(array_list* al, int i);
void array_list_insert(array_list* al, int i, item_t x);
void array_list_print(array_list* al);
#endif