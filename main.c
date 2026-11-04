#include <stdio.h>
#include <stdlib.h>
#include "list.h"


int main(void){
    int initarr[5] = {1, 2, 3, 4, 5};
    List list = ListCtor(initarr, 5);
    ListDump(&list);

    ListRemove(&list, 2);
    ListDump(&list);

    ListDtor(&list);
    return 0;
}