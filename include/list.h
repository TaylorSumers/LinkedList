#ifndef LIST_H
#define LIST_H

extern const int POISON;

typedef struct Node{
    int value;
    size_t next;
    size_t prev;
} Node;

typedef struct List{
    Node* buffer;
    size_t len;
    size_t capacity;
} List;



int ListCtor(List* out_list, int* values, size_t len);
void ListDtor(List* list);
void ListDump(const List* list, const char* file, const char* func);

#define LIST_AUTO_DUMP_ENABLED 1
#define LIST_DUMP(list) ListDump(list, __FILE__, __func__)

#if LIST_AUTO_DUMP_ENABLED
    #define LIST_AUTO_DUMP(list) LIST_DUMP(list)
#else
    #define LIST_AUTO_DUMP(list) ((void)0)
#endif

size_t ListSize(const List* list);
int ListVerify(const List* list, char* file, int line);

int ListInsert(List* list, int value, size_t index);
int ListInsertFirst(List* list, int value);
int ListInsertLast(List* list, int value);

int ListRemove(List* list, size_t index);
int ListRemoveFirst(List* list);
int ListRemoveLast(List* list);

int ListGet(const List* list, size_t index, int* out_val);
int ListGetFirst(const List* list, int* out_val);
int ListGetLast(const List* list, int* out_val);

#endif