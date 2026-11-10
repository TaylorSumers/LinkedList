#include <limits.h>
#include <string.h>

#include "list_tests.h"

// Each test must provide passed variable and cleanup label

static bool TestCtorPreservesValues(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);

    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == count);

    for (size_t i = 0; i < count; i++) {
        int actual = 0;
        TEST_CHECK(ListGet(&list, i, &actual) == EXIT_SUCCESS);
        TEST_CHECK(actual == values[i]);
    }

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListGetFirst(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;

    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListGetFirst(&list, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == values[0]);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListRemoveFirst(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;

    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListRemoveFirst(&list) == EXIT_SUCCESS);
    TEST_CHECK(ListGetFirst(&list, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == values[1]);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListInsert(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListInsert(&list, 20, 1) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == count + 1);
    TEST_CHECK(ListGet(&list, 1, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == 20);
    TEST_CHECK(ListGet(&list, 2, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == values[1]);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListInsertFirst(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListInsertFirst(&list, 5) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == count + 1);
    TEST_CHECK(ListGetFirst(&list, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == 5);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListInsertLast(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListInsertLast(&list, 40) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == count + 1);
    TEST_CHECK(ListGetLast(&list, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == 40);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListRemove(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListRemove(&list, 1) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == count - 1);
    TEST_CHECK(ListGet(&list, 1, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == values[2]);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListRemoveLast(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListRemoveLast(&list) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == count - 1);
    TEST_CHECK(ListGetLast(&list, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == values[count - 2]);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListGet(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListGet(&list, 1, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == values[1]);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListGetLast(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    int actual = 0;
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    TEST_CHECK(ListGetLast(&list, &actual) == EXIT_SUCCESS);
    TEST_CHECK(actual == values[count - 1]);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListReusesRemovedSlots(void) {
    bool passed = true;
    List list = {0};
    int values[] = {10, -1, 30};
    size_t count = sizeof(values) / sizeof(values[0]);
    TEST_CHECK(ListCtor(&list, values, count) == EXIT_SUCCESS);
    size_t capacity = list.capacity;

    TEST_CHECK(ListRemove(&list, 1) == EXIT_SUCCESS);
    TEST_CHECK(ListRemoveLast(&list) == EXIT_SUCCESS);
    TEST_CHECK(ListInsertLast(&list, 20) == EXIT_SUCCESS);
    TEST_CHECK(ListInsertLast(&list, 30) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == count);
    TEST_CHECK(list.capacity == capacity);

cleanup:
    ListDtor(&list);
    return passed;
}

static bool TestListCtorEmpty(void) {
    bool passed = true;
    List list = {0};
    TEST_CHECK(ListCtor(&list, NULL, 0) == EXIT_SUCCESS);
    TEST_CHECK(ListSize(&list) == 0);

cleanup:
    ListDtor(&list);
    return passed;
}

int main(int argc, char* argv[]) {
    // Run separately so a crash cannot stop the other tests.
    if (argc == 2 && strcmp(argv[1], "--empty-ctor") == 0) {
        const TestCase test = {"ListCtor with zero elements", TestListCtorEmpty};
        return TestRun(&test, 1);
    }

    const TestCase tests[] = {
        {"ListCtor preserves size and value order", TestCtorPreservesValues},
        {"ListInsert", TestListInsert},
        {"ListInsertFirst", TestListInsertFirst},
        {"ListInsertLast", TestListInsertLast},
        {"ListRemove", TestListRemove},
        {"ListRemoveFirst", TestListRemoveFirst},
        {"ListRemoveLast", TestListRemoveLast},
        {"ListGet", TestListGet},
        {"ListGetFirst", TestListGetFirst},
        {"ListGetLast", TestListGetLast},
        {"Insertion reuses removed slots", TestListReusesRemovedSlots},
    };

    return TestRun(tests, sizeof(tests) / sizeof(tests[0]));
}
