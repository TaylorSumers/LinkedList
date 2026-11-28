#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <errno.h>
#include <time.h>
#include <direct.h>
#include <string.h>

#include "list.h"

#define MAX_LIST_CAPACITY (SIZE_MAX / sizeof(Node) - 1)

const int POISON = -INT_MAX;

static void PrintError(char* file, int line, char* error){
    assert(file);
    assert(error);

    fprintf(stderr, "%s:%d: %s\n", file, line, error);
}

static void SetNode(Node* node, size_t prev, size_t next, int value){
    assert(node);

    node->prev = prev;
    node->next = next;
    node->value = value;
}

static int ListRealloc(List* list, size_t new_capacity){
    assert(list);

    Node* new_buffer = (Node*)realloc(list->buffer, sizeof(Node) * (new_capacity + 1));
    if(new_buffer == NULL){
        PrintError(__FILE__, __LINE__, "realloc failed");
        return EXIT_FAILURE;
    }
    for(size_t i = list->capacity + 1; i < new_capacity + 1; i++){
        SetNode(&new_buffer[i], POISON, POISON, POISON);
    }

    list->capacity = new_capacity;
    list->buffer = new_buffer;
    return EXIT_SUCCESS;
}

static size_t GetNodePosition(const List* list, size_t index){
    assert(list);

    size_t next_pos = list->buffer[0].next;
    for (size_t i = 0; i < index; i++){
        next_pos = list->buffer[next_pos].next;
    }
    
    return next_pos;
}

static size_t GetFreeNodePosition(List* list){
    assert(list);

    size_t newNodePos = 1;
    while (newNodePos <= list->capacity && list->buffer[newNodePos].value != POISON){
        newNodePos++;
    }
    if (newNodePos > list->capacity){
        size_t new_capacity;

        if(list->capacity == 0){
            new_capacity = 2;
        }
        else if(list->capacity > MAX_LIST_CAPACITY / 2){
            new_capacity = MAX_LIST_CAPACITY;
        }
        else{
            new_capacity = list->capacity * 2;
        }

        if (new_capacity == list->capacity ||
            ListRealloc(list, new_capacity) != EXIT_SUCCESS){
            return 0;
        }
    }
    return newNodePos;
}

static void PutNewBeforeOld(List* list, size_t old_node_pos, size_t new_node_pos){
    assert(list);

    Node* new_node = &list->buffer[new_node_pos];
    Node* old_node = &list->buffer[old_node_pos];

    new_node->next = old_node_pos;
    new_node->prev = old_node->prev;

    list->buffer[old_node->prev].next = new_node_pos;
    list->buffer[old_node_pos].prev = new_node_pos;
    list->buffer[new_node_pos] = *new_node;
}

static int InsertBefore(List* list, int value, size_t pos){
    assert(list);

    size_t new_node_pos = GetFreeNodePosition(list);
    if (new_node_pos == 0){
        return EXIT_FAILURE;
    }
    
    Node new_node = {
        .value = value
    };
    list->buffer[new_node_pos] = new_node;
    PutNewBeforeOld(list, pos, new_node_pos);
    
    list->len++;
    return EXIT_SUCCESS;
}

static void ConnectNodes(List* list, size_t prev_node_pos, size_t next_node_pos){
    assert(list);

    list->buffer[prev_node_pos].next = next_node_pos;
    list->buffer[next_node_pos].prev = prev_node_pos;
}

int ListVerify(const List* list, char* file, int line){
    assert(list);
    assert(file);

    char error_buffer[100] = {0}; 

    if (list->buffer == NULL || list->capacity > MAX_LIST_CAPACITY || list->len > list->capacity){
        PrintError(file, line, "invalid list");
        return EXIT_FAILURE;
    }

    Node* buffer = list->buffer;
    if (buffer[0].value != POISON){
        LIST_DUMP(list);
        sprintf(error_buffer, "Header node value=%d is not equal to POISON", buffer[0].value);
        PrintError(file, line, error_buffer);
        return EXIT_FAILURE;
    }

    size_t prev = 0;
    size_t pos = buffer[0].next;
    size_t count = 0;

    while (pos != 0){
        if (pos > list->capacity || count == list->len){
            LIST_DUMP(list);
            PrintError(file, line, "invalid index or too many nodes");
            return EXIT_FAILURE;
        }

        const Node* node = &buffer[pos];
        if (node->prev != prev){
            LIST_DUMP(list);
            sprintf(error_buffer, "Integrity violation between nodes [%p] and [%p]", (void*)&buffer[prev], (void*)node);
            return EXIT_FAILURE;
        }

        if (node->value == POISON){
            LIST_DUMP(list);
            sprintf(error_buffer, "Invalid node [%p] with POISON value", (void*)node);
            return EXIT_FAILURE;
        }

        prev = pos;
        pos = node->next;
        count++;
    };

    if(buffer[0].prev != prev){
        LIST_DUMP(list);
        PrintError(file, line, "Integrity violation between header and tail");
        return EXIT_FAILURE;
    }
    
    if (count != list->len){
            LIST_DUMP(list);
            sprintf(error_buffer, "Actual list len=%zu is not equal to list.len=%zu", count, list->len);
            PrintError(file, line, error_buffer);  
            return EXIT_FAILURE;
    }

    printf("List verify not found defects");
    return EXIT_SUCCESS;
}

int ListCtor(List* out_list, int* values, size_t len){
    assert(out_list);   
    assert(values);

    if (len > MAX_LIST_CAPACITY){
        PrintError(__FILE__, __LINE__, "list is too large");
        return EXIT_FAILURE;
    }

    Node* buffer = (Node*)malloc((len + 1) * sizeof(Node));
    if (buffer == NULL){
        PrintError(__FILE__, __LINE__, "memory allocation error");
        return EXIT_FAILURE;
    }

    out_list->buffer = buffer;
    out_list->len = len;
    out_list->capacity = len;

    if (len == 0){
        SetNode(&out_list->buffer[0], 0, 0, POISON);
        LIST_AUTO_DUMP(out_list);
        return EXIT_SUCCESS;
    }

    SetNode(&out_list->buffer[0], len, 1, POISON);
    for (size_t i = 1; i < len; i++){
        SetNode(&out_list->buffer[i], i - 1, i + 1, values[i - 1]);
    }
    SetNode(&out_list->buffer[len], len - 1, 0, values[len-1]);

    LIST_AUTO_DUMP(out_list);
    return EXIT_SUCCESS;
}

void ListDtor(List* list){
    assert(list);
    LIST_AUTO_DUMP(list);
    free(list->buffer);
}

size_t ListSize(const List* list){
    assert(list);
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
        printf("Index %zu out of list bounds (list.len=%zu)", index, list->len);
        return EXIT_FAILURE;
    }

    size_t old_node_pos = GetNodePosition(list, index);
    int status = InsertBefore(list, value, old_node_pos);
    LIST_AUTO_DUMP(list);
    return status;
}

int ListInsertLast(List* list, int value){
    assert(list);

    int status = InsertBefore(list, value, 0);
    LIST_AUTO_DUMP(list);
    return status;
}

int ListInsertFirst(List* list, int value){
    assert(list);

    int status = InsertBefore(list, value, list->buffer[0].next);
    LIST_AUTO_DUMP(list);
    return status;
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
        printf("Index %zu out of list bounds (list.len=%zu)", index, list->len);
        return EXIT_FAILURE;
    }

    size_t oldNodePos = GetNodePosition(list, index);
    ConnectNodes(list, list->buffer[oldNodePos].prev, list->buffer[oldNodePos].next);
    SetNode(&list->buffer[oldNodePos], POISON, POISON, POISON);
    list->len--;

    LIST_AUTO_DUMP(list);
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
        ListVerify(list, __FILE__, __LINE__);
        return EXIT_FAILURE;
    }

    size_t secondIndex = list->buffer[firstIndex].next;
    ConnectNodes(list, 0, secondIndex);
    SetNode(&list->buffer[firstIndex], POISON, POISON, POISON);
    list->len--;

    LIST_AUTO_DUMP(list);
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
        ListVerify(list, __FILE__, __LINE__);
        return EXIT_FAILURE;
    }

    ConnectNodes(list, list->buffer[lastIndex].prev, 0);
    SetNode(&list->buffer[lastIndex], POISON, POISON, POISON);  
    list->len--;

    LIST_AUTO_DUMP(list);
    return EXIT_SUCCESS;
}

int ListGet(const List* list, size_t index, int* out_val){
    assert(list);
    assert(out_val);

    if(index >= list->len){
        printf("Index {%zu} out of list bounds (len=%zu)\n", index, list->len);
        return EXIT_FAILURE;
    }

    size_t node_pos = GetNodePosition(list, index);
    *out_val = list->buffer[node_pos].value;

    LIST_AUTO_DUMP(list);
    return EXIT_SUCCESS;
}

int ListGetLast(const List* list, int* out_val){
    assert(list);
    assert(out_val);

    if(list->len == 0){
        puts("List has no elements");
        return EXIT_FAILURE;
    }

    size_t lastIndex = list->buffer[0].prev;
    if (lastIndex == 0){
        ListVerify(list, __FILE__, __LINE__);
        return EXIT_FAILURE;
    }

    *out_val = list->buffer[lastIndex].value;

    LIST_AUTO_DUMP(list);
    return EXIT_SUCCESS;
}

int ListGetFirst(const List* list, int* out_val){
    assert(list);
    assert(out_val);

    if(list->len == 0){
        printf("List has no elements");
        return EXIT_FAILURE;
    }
    size_t firstIndex = list->buffer[0].next;
    if (firstIndex == 0){
        ListVerify(list, __FILE__, __LINE__);
        return EXIT_FAILURE;
    }

    *out_val = list->buffer[firstIndex].value;

    LIST_AUTO_DUMP(list);
    return EXIT_SUCCESS;
}

