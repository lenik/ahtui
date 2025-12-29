#include "../include/testing.h"
#include "../include/ahtui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Declare strdup if not available
#ifndef _GNU_SOURCE
char *strdup(const char *s);
#endif

// Event simulation queue
typedef struct simulated_event_s {
    event_t event;
    struct simulated_event_s *next;
} simulated_event_t;

static simulated_event_t *event_queue_head = NULL;
static simulated_event_t *event_queue_tail = NULL;
static bool simulation_mode = false;

// Global test suite
test_suite_t *current_suite = NULL;

// Event simulation functions
void ahtui_init_event_simulation(void) {
    simulation_mode = true;
    event_queue_head = NULL;
    event_queue_tail = NULL;
}

void ahtui_cleanup_event_simulation(void) {
    simulation_mode = false;
    while (event_queue_head) {
        simulated_event_t *next = event_queue_head->next;
        free(event_queue_head);
        event_queue_head = next;
    }
    event_queue_tail = NULL;
}

static void queue_event(event_t *event) {
    simulated_event_t *sim_event = malloc(sizeof(simulated_event_t));
    if (!sim_event) return;
    
    sim_event->event = *event;
    sim_event->next = NULL;
    
    if (!event_queue_head) {
        event_queue_head = event_queue_tail = sim_event;
    } else {
        event_queue_tail->next = sim_event;
        event_queue_tail = sim_event;
    }
}

void ahtui_simulate_key_press(char key) {
    event_t event;
    event.type = EVENT_KEY_PRESS;
    event.data.key.key = key;
    queue_event(&event);
}

void ahtui_simulate_key_sequence(const char *sequence) {
    for (int i = 0; sequence[i] != '\0'; i++) {
        ahtui_simulate_key_press(sequence[i]);
    }
}

void ahtui_simulate_mouse_click(int x, int y) {
    event_t event;
    event.type = EVENT_MOUSE_CLICK;
    event.data.mouse.x = x;
    event.data.mouse.y = y;
    event.data.mouse.button = 1; // Left button
    queue_event(&event);
}

void ahtui_simulate_mouse_move(int x, int y) {
    event_t event;
    event.type = EVENT_MOUSE_MOVE;
    event.data.mouse.x = x;
    event.data.mouse.y = y;
    queue_event(&event);
}

void ahtui_simulate_tab_navigation(int steps) {
    for (int i = 0; i < steps; i++) {
        ahtui_simulate_key_press('\t');
    }
}

void ahtui_simulate_enter_key(void) {
    ahtui_simulate_key_press('\n');
}

void ahtui_simulate_backspace(int count) {
    for (int i = 0; i < count; i++) {
        ahtui_simulate_key_press(127); // Backspace
    }
}

bool ahtui_has_pending_events(void) {
    return event_queue_head != NULL;
}

void ahtui_process_simulated_events(void) {
    if (!simulation_mode) return;
    
    while (event_queue_head) {
        simulated_event_t *current = event_queue_head;
        event_queue_head = current->next;
        
        if (!event_queue_head) {
            event_queue_tail = NULL;
        }
        
        // Process the event through the normal event handling system
        extern application_t *g_app;
        if (g_app && g_app->active_window && g_app->active_window->focused_widget) {
            widget_t *focused = g_app->active_window->focused_widget;
            if (focused->event_handler) {
                focused->event_handler(focused, &current->event);
            }
        }
        
        free(current);
    }
}

// Test framework functions
test_suite_t* test_suite_create(const char *name) {
    test_suite_t *suite = malloc(sizeof(test_suite_t));
    if (!suite) return NULL;
    
    suite->suite_name = strdup(name);
    suite->total_tests = 0;
    suite->passed_tests = 0;
    suite->failed_tests = 0;
    suite->results = NULL;
    
    return suite;
}

void test_suite_destroy(test_suite_t *suite) {
    if (!suite) return;
    
    free(suite->suite_name);
    
    test_result_t *result = suite->results;
    while (result) {
        test_result_t *next = result->next;
        free(result->test_name);
        if (result->error_message) {
            free(result->error_message);
        }
        free(result);
        result = next;
    }
    
    free(suite);
}

void test_suite_add_result(test_suite_t *suite, const char *test_name, bool passed, const char *error) {
    if (!suite) return;
    
    test_result_t *result = malloc(sizeof(test_result_t));
    if (!result) return;
    
    result->test_name = strdup(test_name);
    result->passed = passed;
    if (error) {
        result->error_message = strdup(error);
    } else {
        result->error_message = NULL;
    }
    result->next = suite->results;
    suite->results = result;
    
    suite->total_tests++;
    if (passed) {
        suite->passed_tests++;
    } else {
        suite->failed_tests++;
    }
}

void test_suite_print_results(test_suite_t *suite) {
    if (!suite) return;
    
    printf("\n=== Test Suite: %s ===\n", suite->suite_name);
    printf("Total: %d, Passed: %d, Failed: %d\n", 
           suite->total_tests, suite->passed_tests, suite->failed_tests);
    
    test_result_t *result = suite->results;
    while (result) {
        printf("  %s: %s", result->test_name, result->passed ? "PASS" : "FAIL");
        if (!result->passed && result->error_message) {
            printf(" - %s", result->error_message);
        }
        printf("\n");
        result = result->next;
    }
    
    double pass_rate = (double)suite->passed_tests / suite->total_tests * 100.0;
    printf("Pass Rate: %.1f%%\n\n", pass_rate);
}

void run_test_suite(const char *suite_name, test_case_t *tests, int test_count) {
    current_suite = test_suite_create(suite_name);
    
    printf("Running test suite: %s\n", suite_name);
    
    for (int i = 0; i < test_count; i++) {
        printf("  Running test: %s... ", tests[i].name);
        
        // Initialize event simulation for each test
        ahtui_init_event_simulation();
        
        bool result = tests[i].function();
        
        // Process any pending simulated events
        ahtui_process_simulated_events();
        
        // Cleanup event simulation
        ahtui_cleanup_event_simulation();
        
        printf("%s\n", result ? "PASS" : "FAIL");
    }
    
    test_suite_print_results(current_suite);
    test_suite_destroy(current_suite);
    current_suite = NULL;
}
