#include "array_list.h"
#include "xmalloc.h"
#include "assertions.h"

array_list *array_list_build(int n)
{
    array_list *al = (array_list *)xmalloc(sizeof(array_list));
    al->base = (item_t *)xmalloc(n * sizeof(item_t));
    //(*al).base = (item_t*)xmalloc(n*sizeof(item_t));
    al->copy = NULL;
    al->size = 0;
    al->copy_size = 0;
    al->max_size = n;

    return al;
}

bool array_list_is_empty(array_list *al)
{
    if (al->size == 0)
        return true;
    return false;
}

int array_list_size(array_list *al)
{
    return al->size;
}

item_t array_list_get(array_list *al, int i)
{
    if (i >= al->size || i < 0)
    {
        DEBUG_PRINT("GET: Index out bounds: %d and size: %d!", i, al->size);
        exit(EXIT_FAILURE);
    }
    return al->base[i];
}

void array_list_set(array_list *al, int i, item_t x)
{
    if (i >= al->size || i < 0)
    {
        DEBUG_PRINT("GET: Index out bounds: %d and size: %d!", i, al->size);
        exit(EXIT_FAILURE);
    }
    al->base[i] = x;
    if (al->copy != NULL && i < al->copy_size)
    {
        al->copy[i] = x;
    }
}

item_t array_list_delete(array_list *al, int i)
{
    if (i >= al->size || i < 0)
    {
        DEBUG_PRINT("DELETE: Index out bounds: %d and size: %d!", i, al->size);
        exit(EXIT_FAILURE);
    }
    item_t it = al->base[i];
    for (int j = i; j < al->size - 1; j++)
    {
        al->base[j] = al->base[j + 1];
    }
    al->size--;
    if (al->copy != NULL)
    {
        for (int j = i; j < al->copy_size - 1; j++)
        {
            al->copy[j] = al->copy[j + 1];
        }
        al->copy_size--;
    }
    if (al->size == al->copy_size)
    {
        free(al->base);
        al->base = al->copy;
        al->copy = NULL;
        al->copy_size = 0;
        al->max_size *= 2;
    }
    return it;
}

void array_list_insert(array_list *al, int i, item_t x)
{
    if (i > al->size || i < 0)
    {
        DEBUG_PRINT("INSERT: Index out bounds: %d and size: %d!", i, al->size);
        exit(EXIT_FAILURE);
    }
    if (al->size >= al->max_size / 2)
    {
        if (al->copy == NULL)
        {
            al->copy = (item_t *)xmalloc(2 * al->max_size * sizeof(item_t));
        }
        int additional_copies = 2;
        while (additional_copies > 0 && al->copy_size < al->size)
        {
            *(al->copy + al->copy_size) = *(al->base + al->copy_size); // al->copy[al->copy_size]=al->base[al->copy_size];
            al->copy_size++;
            additional_copies--;
        }
        if (al->copy_size == al->size)
        {
            free(al->base);
            al->base = al->copy;
            al->copy = NULL;
            al->copy_size = 0;
            al->max_size *= 2;
        }
    }

    for (int j = al->size; j > i; j--)
    {
        al->base[j] = al->base[j - 1];
    }
    al->base[i] = x;
    al->size++;
}

void array_list_print(array_list *al)
{
    printf("m_s=%d,s=%d,cs=%d[", al->max_size, al->size, al->copy_size);
    for (int i = 0; i < al->size; i++)
    {
        if (i < al->size - 1)
        {
            printf("(%d,%d),", al->base[i].key, al->base[i].value);
        }
        else
        {
            printf("(%d,%d)", al->base[i].key, al->base[i].value);
        }
    }
    printf("]\n");
}