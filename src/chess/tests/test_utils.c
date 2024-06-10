#include "test_utils.h"

void print_test_result(int condition, const char *testname, const char *details) {
    printf("Test %s: %s - %s\n", testname, condition ? "PASS" : "FAIL", details);
}

void test_cond(bool condition, const char *testname) {
    print_test_result(condition, testname, condition ? "Condition is true" : "Condition is false");
}

void test_int(int got, int expected, const char *testname) {
    char details[100];
    sprintf(details, "expected=%d, got=%d", expected, got);
    print_test_result(expected == got, testname, details);
}

void test_char(char got, char expected, const char *testname) {
    char details[100];
    sprintf(details, "expected='%c' (code %d), got='%c' (code %d)", expected, expected, got, got);
    print_test_result(expected == got, testname, details);
}

void test_string(const char *got, const char *expected, const char *testname) {
    char details[256];
    if (got == NULL) {
        sprintf(details, "expected='%s', got=NULL", expected);
        print_test_result(0, testname, details);
    } else {
        sprintf(details, "expected='%s', got='%s'", expected, got);
        print_test_result(strcmp(expected, got) == 0, testname, details);
    }
}
