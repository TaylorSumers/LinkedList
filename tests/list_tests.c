#include "list_tests.h"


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



int main(void) {
    const TestCase tests[] = {
        {"ListCtor preserves size and value order", TestCtorPreservesValues},
    };

    return TestRun(tests, sizeof(tests) / sizeof(tests[0]));
}
