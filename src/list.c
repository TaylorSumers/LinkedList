#include <stdlib.h>
#include <assert.h>
#include <stdio.h>

#include "list.h"

const int POISON = -INT_MAX;

static void PrintError(char* file, int line, char* error){
    fprintf(stderr, "%s:%d: %s\n", file, line, error);
}

int ListVerify(List* list, char* file, int line){
    char error_buffer[100] = {0}; 

    size_t len = 0;
    Node* cur_node = list->buffer;
    if (cur_node->value != POISON){
        ListDump(list);
        sprintf(error_buffer, "Header node value=%d is not equal to POISON", cur_node->value);
        PrintError(file, line, error_buffer);
        return EXIT_FAILURE;
    }

    Node* prev_node = &list->buffer[cur_node->prev];
    Node* next_node = &list->buffer[cur_node->next];
    while (cur_node->next != 0){

        if (next_node->prev != prev_node->next){
            ListDump(list);
            sprintf(error_buffer, "References integrity violation between nodes <%p> and <%p>", (void *)prev_node, (void *)next_node);
            PrintError(file, line, error_buffer); 
            return EXIT_FAILURE;
        }

        prev_node = cur_node;
        cur_node = next_node;
        next_node = &list->buffer[next_node->next];
        len++;
    };

    if (len != list->len){
            ListDump(list);
            sprintf(error_buffer, "Actual list len=%lld is not equal to list.len=%lld", len, list->len);
            PrintError(file, line, error_buffer);  
            return EXIT_FAILURE;
    }
}

static int ListRealloc(List* list, size_t new_capacity){
    assert(list);

    Node* new_buffer = (Node*)realloc(list->buffer, sizeof(Node) * (new_capacity + 1));
    if(new_buffer == NULL){
        printf("realloc failed");
        return EXIT_FAILURE;
    }
    for(size_t i = list->capacity + 1; i < new_capacity + 1; i++){
        new_buffer[i].value = POISON;
        new_buffer[i].next = POISON;
        new_buffer[i].prev = POISON;
    }

    list->capacity = new_capacity;
    list->buffer = new_buffer;
    return EXIT_SUCCESS;
}

int ListCtor(List* out_list, int* values, size_t len){
    assert(out_list);

    Node* buffer = (Node*)malloc((len + 1) * sizeof(Node));
    if (buffer == NULL){
        PrintError(__FILE__, __LINE__, "memory allocation error");
        return EXIT_FAILURE;
    }

    out_list->buffer = buffer;
    out_list->len = len;
    out_list->capacity = len;

    out_list->buffer[0].next = 1;
    out_list->buffer[0].prev = len;
    out_list->buffer[0].value = POISON;
    if (len == 0){
        return EXIT_SUCCESS;
    }

    for (size_t i = 1; i < len; i++){
        out_list->buffer[i].prev = i - 1;
        out_list->buffer[i].next = i + 1;
        out_list->buffer[i].value = values[i - 1];
    }
    out_list->buffer[len].next = 0;
    out_list->buffer[len].prev = len - 1;
    out_list->buffer[len].value = values[len-1];

    return EXIT_SUCCESS;
}

void ListDtor(List* list){
    free(list->buffer);
}

void ListDump(const List* list){
    printf("address\t\t\tindex\tuindex\tvalue\t\tprev\t\tnext\n");
    for (size_t i = 0; i < list->capacity + 1; i++){
        printf("%p\t%lld\t%lld\t%d\t%lld\t\t%lld\n", (void *)&list->buffer[i], i, i-1, list->buffer[i].value, list->buffer[i].prev, list->buffer[i].next);
    }
}

size_t ListSize(const List* list){
    return list->len;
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
    while (newNodePos <= list->capacity && list->buffer[newNodePos].value != POISON){
        newNodePos++;
    }
    if (newNodePos > list->capacity && list->buffer[newNodePos].value != POISON){
        ListRealloc(list, list->capacity * 2);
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
    list->len++;

    list->buffer[newNodePos] = newNode;
    return EXIT_SUCCESS;
}

int ListInsertLast(List* list, int value){
    assert(list);
    size_t lastIndex = list->buffer[0].prev;

    size_t newNodePos = 1;
    while (newNodePos <= list->capacity && list->buffer[newNodePos].value != POISON){
        newNodePos++;
    }
    if (newNodePos > list->capacity && list->buffer[newNodePos].value != POISON){
        ListRealloc(list, list->capacity * 2);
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
    while (newNodePos <= list->capacity && list->buffer[newNodePos].value != POISON){
        newNodePos++;
    }
    if (newNodePos > list->capacity && list->buffer[newNodePos].value != POISON){
        ListRealloc(list, list->capacity * 2);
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
    else if (index == list->len - 1){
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

    list->buffer[oldNodePos].value = POISON;
    list->buffer[oldNodePos].prev = POISON;
    list->buffer[oldNodePos].next = POISON;

    list->len--;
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

    list->buffer[firstIndex].value = POISON;
    list->buffer[firstIndex].next = POISON;
    list->buffer[firstIndex].prev = POISON;

    list->len--;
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

    list->buffer[lastIndex].value = POISON;
    list->buffer[lastIndex].next = POISON;
    list->buffer[lastIndex].prev = POISON;
    
    list->len--;
    return EXIT_SUCCESS;
}

int ListGet(const List* list, size_t index, int* out_val){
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

int ListGetLast(const List* list, int* out_val){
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

int ListGetFirst(const List* list, int* out_val){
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

