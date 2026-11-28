#include <stdio.h>
#include <stdlib.h>
#include "list.h"


int main(void){
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    ListCtor(&list, values, count);
    list.buffer[2].prev = 0;
    ListVerify(&list, __FILE__, __LINE__);

    ListDtor(&list);
    ((void)0);
    return 0;
}