#ifndef ARMV8_10_TEST_UTILS_H
#define ARMV8_10_TEST_UTILS_H

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

void test_cond(bool condition, const char *testname);
void test_int(int got, int expected, const char *testname);
void test_char(char got, char expected, const char *testname);
void test_string(const char *got, const char *expected, const char *testname);


#endif //ARMV8_10_TEST_UTILS_H
