#include "array_list.h"
#include "item_t.h"

int main(){
    array_list* al = array_list_build(5);
    printf("isEmpty: %d",array_list_is_empty(al));
    printf("\n");
    printf("size: %d",array_list_size(al));
    printf("\n");
    //printf("A[0]=: %d",array_list_get(al,0));
    //printf("\n");
    item_t i1={1,100};
    item_t i2= {2,200};
    item_t i3= {3,300};
    item_t i4= {4,400};
    item_t i5= {5,500};
    item_t i6= {6,600};
    item_t i7= {7,700};
    array_list_insert(al,0,i1); //[(1,100)]
    array_list_print(al);
    array_list_insert(al,0,i2); //[(2,200),(1,100)]
    array_list_print(al);
    array_list_insert(al,1,i3); //[(2,200),(3,300),(1,100)]
    array_list_print(al);
    array_list_insert(al,0,i4); //[(4,400),(2,200),(3,300),(1,100)]
    array_list_print(al);
    item_t del=array_list_delete(al,1); //[(4,400),(3,300),(1,100)]
    printf("deleted element: (%d,%d)",del.key,del.value);   //[(2,200)]
    printf("\n");
    array_list_print(al);
    array_list_insert(al,1,i5); //[(4,400),(5,500),(3,300),(1,100)]
    array_list_print(al);
    array_list_insert(al,2,i6); //[(4,400),(5,500),(6,600),(3,300),(1,100)]
    array_list_print(al);
    array_list_insert(al,3,i7); //[(4,400),(5,500),(6,600),(7,700),(3,300),(1,100)]
    array_list_print(al);
    return 0;
}