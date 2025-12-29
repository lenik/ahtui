#ifndef TESTING_H
#define TESTING_H

#include "ahtui.h"
#include <stdbool.h>

// Test framework structures
typedef struct test_result_s {
    char *test_name;
    bool passed;
    char *error_message;
    struct test_result_s *next;
} test_result_t;

typedef struct {
    char *suite_name;
    int total_tests;
    int passed_tests;
    int failed_tests;
    test_result_t *results;
} test_suite_t;

// Event simulation functions
void ahtui_simulate_key_press(char key);
void ahtui_simulate_key_sequence(const char *sequence);
void ahtui_simulate_mouse_click(int x, int y);
void ahtui_simulate_mouse_move(int x, int y);
void ahtui_simulate_tab_navigation(int steps);
void ahtui_simulate_enter_key(void);
void ahtui_simulate_backspace(int count);

// Event queue management
void ahtui_init_event_simulation(void);
void ahtui_cleanup_event_simulation(void);
void ahtui_process_simulated_events(void);
bool ahtui_has_pending_events(void);

// Test framework functions
test_suite_t* test_suite_create(const char *name);
void test_suite_destroy(test_suite_t *suite);
void test_suite_add_result(test_suite_t *suite, const char *test_name, bool passed, const char *error);
void test_suite_print_results(test_suite_t *suite);

// Test assertion macros
#define ASSERT_TRUE(condition, message) \
    do { \
        if (!(condition)) { \
            test_suite_add_result(current_suite, __func__, false, message); \
            return false; \
        } \
    } while(0)

#define ASSERT_FALSE(condition, message) \
    do { \
        if (condition) { \
            test_suite_add_result(current_suite, __func__, false, message); \
            return false; \
        } \
    } while(0)

#define ASSERT_EQUAL(expected, actual, message) \
    do { \
        if ((expected) != (actual)) { \
            test_suite_add_result(current_suite, __func__, false, message); \
            return false; \
        } \
    } while(0)

#define ASSERT_STRING_EQUAL(expected, actual, message) \
    do { \
        if (strcmp((expected), (actual)) != 0) { \
            test_suite_add_result(current_suite, __func__, false, message); \
            return false; \
        } \
    } while(0)

#define TEST_PASS() \
    do { \
        test_suite_add_result(current_suite, __func__, true, NULL); \
        return true; \
    } while(0)

// Global test suite for current tests
extern test_suite_t *current_suite;

// Test runner functions
typedef bool (*test_function_t)(void);

typedef struct {
    const char *name;
    test_function_t function;
} test_case_t;

void run_test_suite(const char *suite_name, test_case_t *tests, int test_count);

#endif
