#include <stdlib.h>
#include <assert.h>
#include <stdio.h>

#include "list.h"

// int ListVerify(List* list){

// }

int ListRealloc(List* list, size_t new_capacity){
    assert(list);

    Node* new_buffer = (Node*)realloc(list->buffer, sizeof(Node) * (new_capacity + 1));
    if(new_buffer == NULL){
        printf("realloc failed");
        return EXIT_FAILURE;
    }
    for(size_t i = list->capacity + 1; i < new_capacity + 1; i++){
        new_buffer[i].value = -1;
        new_buffer[i].next = -1;
        new_buffer[i].prev = -1;
    }

    list->capacity = new_capacity;
    list->buffer = new_buffer;
    return EXIT_SUCCESS;
}

List ListCtor(int* values, size_t len){
    List list = {
        .buffer = (Node*)malloc((len + 1) * sizeof(Node)),
        .len = len,
        .capacity = len
    };

    list.buffer[0].next = 1;
    list.buffer[0].prev = len;
    list.buffer[0].value = -1;
    for (size_t i = 1; i < len; i++){
        list.buffer[i].prev = i - 1;
        list.buffer[i].next = i + 1;
        list.buffer[i].value = values[i - 1];
    }
    list.buffer[len].next = 0;
    list.buffer[len].prev = len - 1;
    list.buffer[len].value = values[len-1];

    return list;
}

List ListEmptyCtor(){
    List list = {
        .buffer = (Node*)malloc(1 * sizeof(Node)),
        .len = 0,
        .capacity = 0
    };
    list.buffer[0].value = -1;
    list.buffer[0].prev = 0;
    list.buffer[0].next = 0;

    return list;
}

void ListDtor(List* list){
    free(list->buffer);
}

void ListDump(List* list){
    printf("index\tuindex\tvalue\tprev\tnext\n");
    for (size_t i = 0; i < list->capacity + 1; i++){
        printf("%lld\t%lld\t%d\t%lld\t%lld\n", i, i-1, list->buffer[i].value, list->buffer[i].prev, list->buffer[i].next);
    }
}

int ListInsert(List* list, int value, size_t index){
    assert(list);
    
    if (index == 0){
        return ListInsertFirst(list, value);
    }
    else if (index == list->len){
        return ListInsertLast(list, value);
    }
    else if(index > list->len){
        printf("Index %lld out of list bounds (list.len=%lld)", index, list->len);
        return EXIT_FAILURE;
    }

    index++; // Пропуск служебного элемента

    if(list->len >= list->capacity){
        ListRealloc(list, list->capacity * 2);
    }

    size_t oldNodePos = 0;
    for (size_t i = 0; i < index; i++){
        oldNodePos = list->buffer[oldNodePos].next;
    }

    size_t newNodePos = 1;
    while (newNodePos < list->capacity && list->buffer[newNodePos].value != -1){
        newNodePos++;
    }
    if (newNodePos == list->capacity && list->buffer[newNodePos].value != -1){
        ListRealloc(list, list->capacity * 2);
        newNodePos++;
    }

    Node* oldNode = &(list->buffer[oldNodePos]);

    Node newNode = {
        .value = value,
        .next = oldNodePos,
        .prev = oldNode->prev
    };
    size_t oldNodePrevPos = list->buffer[oldNodePos].prev;
    list->buffer[oldNodePrevPos].next = newNodePos;
    list->buffer[oldNodePos].prev = newNodePos;


    list->buffer[newNodePos] = newNode;
    return EXIT_SUCCESS;
}

int ListInsertLast(List* list, int value){
    assert(list);
    size_t lastIndex = list->buffer[0].prev;

    size_t newNodePos = 1;
    while (newNodePos < list->capacity && list->buffer[newNodePos].value != -1){
        newNodePos++;
    }
    if (newNodePos == list->capacity && list->buffer[newNodePos].value != -1){
        ListRealloc(list, list->capacity * 2);
        newNodePos++;
    }
    
    Node newNode = {
        .value = value,
        .next = 0,
        .prev = lastIndex
    };
    list->buffer[newNodePos] = newNode;
    list->buffer[lastIndex].next = newNodePos;
    list->buffer[0].prev = newNodePos;
    list->len++;

    return EXIT_SUCCESS;
}

int ListInsertFirst(List* list, int value){
    assert(list);
    size_t firstIndex = list->buffer[0].next;

    size_t newNodePos = 1;
    while (newNodePos < list->capacity && list->buffer[newNodePos].value != -1){
        newNodePos++;
    }
    if (newNodePos == list->capacity && list->buffer[newNodePos].value != -1){
        ListRealloc(list, list->capacity * 2);
        newNodePos++;
    }
    
    Node newNode = {
        .value = value,
        .next = list->buffer[0].next,
        .prev = 0
    };
    list->buffer[newNodePos] = newNode;
    list->buffer[firstIndex].prev = newNodePos;
    list->buffer[0].next = newNodePos;
    list->len++;

    return EXIT_SUCCESS;
}

int ListRemove(List* list, size_t index){
    assert(list);

    if (index == 0){
        return ListRemoveFirst(list);
    }
    else if (index == list->len){
        return ListRemoveLast(list);
    }
    else if(index >= list->len){
        printf("Index %lld out of list bounds (list.len=%lld)", index, list->len);
        return EXIT_FAILURE;
    }

    index++; // Пропуск служебного элемента

    size_t oldNodePos = 0;
    for (size_t i = 0; i < index; i++){
        oldNodePos = list->buffer[oldNodePos].next;
    }

    size_t prevNodePos = list->buffer[oldNodePos].prev;
    size_t nextNodePos = list->buffer[oldNodePos].next;

    list->buffer[prevNodePos].next = nextNodePos;
    list->buffer[nextNodePos].prev = prevNodePos;

    list->buffer[oldNodePos].value = -1;
    list->buffer[oldNodePos].prev = -1;
    list->buffer[oldNodePos].next = -1;

    return EXIT_SUCCESS;
}

int ListRemoveFirst(List* list){
    assert(list);

    if(list->len == 0){
        printf("List has no elements");
        return EXIT_FAILURE;
    }

    size_t firstIndex = list->buffer[0].next;
    if (firstIndex == 0){
        // verify list len
        return EXIT_FAILURE;
    }

    size_t secondIndex = list->buffer[firstIndex].next;
    list->buffer[0].next = secondIndex;
    list->buffer[secondIndex].prev = 0;

    list->buffer[firstIndex].value = -1;
    list->buffer[firstIndex].next = -1;
    list->buffer[firstIndex].prev = -1;

    return EXIT_SUCCESS;
}

int ListRemoveLast(List* list){
    assert(list);

    if(list->len == 0){
        printf("List has no elements");
        return EXIT_FAILURE;
    }

    size_t lastIndex = list->buffer[0].prev;
    if (lastIndex == 0){
        // verify list len
        return EXIT_FAILURE;
    }

    size_t prelastIndex = list->buffer[lastIndex].prev;
    list->buffer[0].prev = prelastIndex;
    list->buffer[prelastIndex].next = 0;

    list->buffer[lastIndex].value = -1;
    list->buffer[lastIndex].next = -1;
    list->buffer[lastIndex].prev = -1;

    return EXIT_SUCCESS;
}

int ListGet(List* list, size_t index, int* out_val){
    assert(list);

    if(index >= list->len){
        printf("Index {%lld} out of list bounds (len=%lld)\n", index, list->len);
        return EXIT_FAILURE;
    }

    size_t nextPos = list->buffer[0].next;

    for (size_t i = 0; i < index; i++){
        nextPos = list->buffer[nextPos].next;

        if (nextPos == 0){
            // verify list len
            return EXIT_FAILURE;
        }
    }
    *out_val = list->buffer[nextPos].value;
    return EXIT_SUCCESS;
}

int ListGetLast(List* list, int* out_val){
    assert(list);

    if(list->len == 0){
        puts("List has no elements");
        return EXIT_FAILURE;
    }

    size_t lastIndex = list->buffer[0].prev;
    if (lastIndex == 0){
        // verify list len
        return EXIT_FAILURE;
    }

    *out_val = list->buffer[lastIndex].value;
    return EXIT_SUCCESS;
}

int ListGetFirst(List* list, int* out_val){
    assert(list);

    if(list->len == 0){
        printf("List has no elements");
        return EXIT_FAILURE;
    }
    size_t firstIndex = list->buffer[0].next;
    if (firstIndex == 0){
        // verify list len
        return EXIT_FAILURE;
    }

    *out_val = list->buffer[firstIndex].value;
    return EXIT_SUCCESS;
}

