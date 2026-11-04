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

List ListCtor(int* values, size_t len);
List ListEmptyCtor();
void ListDtor(List* list);
void ListDump(List* list);

int ListInsert(List* list, int value, size_t index);
int ListInsertFirst(List* list, int value);
int ListInsertLast(List* list, int value);

int ListRemove(List* list, size_t index);
int ListRemoveFirst(List* list);
int ListRemoveLast(List* list);

int ListGet(List* list, size_t index, int* out_val);
int ListGetFirst(List* list, int* out_val);
int ListGetLast(List* list, int* out_val);