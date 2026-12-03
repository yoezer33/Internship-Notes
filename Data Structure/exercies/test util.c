/* test_util.h - tiny shared test harness for the DSA evidence programs */
#ifndef TEST_UTIL_H
#define TEST_UTIL_H
#include <stdio.h>

static int tests_run = 0, tests_passed = 0;

#define CHECK(desc, cond)                                              \
    do {                                                               \
        tests_run++;                                                   \
        if (cond) { tests_passed++; printf("  [PASS] %s\n", desc); }   \
        else      { printf("  [FAIL] %s  (line %d)\n", desc, __LINE__); } \
    } while (0)

/* prints the total and returns a process exit code (0 = all passed) */
static int test_summary(void) {
    printf("\n=============================\n");
    printf("Tests passed: %d / %d\n", tests_passed, tests_run);
    return (tests_passed == tests_run) ? 0 : 1;
}
#endif