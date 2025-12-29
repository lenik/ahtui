#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include <stdio.h>
#include <string.h>

static bool checkbox_change_called = false;
static bool checkbox_new_state = false;

void test_checkbox_change_handler(widget_t *widget, event_t *event) {
    (void)event;
    checkbox_data_t *data = (checkbox_data_t*)widget->data;
    checkbox_change_called = true;
    checkbox_new_state = data->checked;
}

bool test_checkbox_creation(void) {
    widget_t *checkbox = ahtui_create_checkbox(10, 5, "Test Checkbox", true, test_checkbox_change_handler);
    
    ASSERT_TRUE(checkbox != NULL, "Checkbox creation failed");
    ASSERT_EQUAL(WIDGET_CHECKBOX, checkbox->type, "Checkbox type incorrect");
    ASSERT_EQUAL(10, checkbox->x, "Checkbox x position incorrect");
    ASSERT_EQUAL(5, checkbox->y, "Checkbox y position incorrect");
    ASSERT_TRUE(checkbox->enabled, "Checkbox should be enabled by default");
    ASSERT_TRUE(checkbox->visible, "Checkbox should be visible by default");
    
    checkbox_data_t *data = (checkbox_data_t*)checkbox->data;
    ASSERT_TRUE(data != NULL, "Checkbox data is NULL");
    ASSERT_STRING_EQUAL("Test Checkbox", data->label, "Checkbox label incorrect");
    ASSERT_TRUE(data->checked, "Checkbox initial state incorrect");
    ASSERT_EQUAL(test_checkbox_change_handler, data->on_change, "Checkbox change handler incorrect");
    
    ahtui_destroy_widget(checkbox);
    TEST_PASS();
}

bool test_checkbox_toggle_simulation(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *checkbox = ahtui_create_checkbox(10, 5, "Toggle Me", false, test_checkbox_change_handler);
    
    ahtui_add_widget_to_window(window, checkbox);
    ahtui_show_window(window);
    
    checkbox_data_t *data = (checkbox_data_t*)checkbox->data;
    
    // Reset test state
    checkbox_change_called = false;
    checkbox_new_state = false;
    
    // Initial state should be unchecked
    ASSERT_FALSE(data->checked, "Checkbox should be initially unchecked");
    
    // Simulate space key press to toggle
    ahtui_simulate_key_press(' ');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data->checked, "Checkbox should be checked after space key");
    ASSERT_TRUE(checkbox_change_called, "Checkbox change handler should be called");
    ASSERT_TRUE(checkbox_new_state, "Change handler should report checked state");
    
    // Reset and toggle again
    checkbox_change_called = false;
    
    ahtui_simulate_enter_key();
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(data->checked, "Checkbox should be unchecked after enter key");
    ASSERT_TRUE(checkbox_change_called, "Checkbox change handler should be called again");
    ASSERT_FALSE(checkbox_new_state, "Change handler should report unchecked state");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_checkbox_mouse_toggle(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(5, 2, 50, 20, "Test Window");
    widget_t *checkbox = ahtui_create_checkbox(10, 5, "Click Me", false, test_checkbox_change_handler);
    
    ahtui_add_widget_to_window(window, checkbox);
    ahtui_show_window(window);
    
    checkbox_data_t *data = (checkbox_data_t*)checkbox->data;
    
    // Reset test state
    checkbox_change_called = false;
    
    // Calculate absolute checkbox position
    int abs_x = window->x + checkbox->x + 1;
    int abs_y = window->y + checkbox->y + 1;
    
    // Simulate mouse click on checkbox
    ahtui_simulate_mouse_click(abs_x, abs_y);
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data->checked, "Checkbox should be checked after mouse click");
    ASSERT_TRUE(checkbox_change_called, "Checkbox change handler should be called with mouse click");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_checkbox_focus_navigation(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *checkbox1 = ahtui_create_checkbox(10, 5, "Option 1", false, NULL);
    widget_t *checkbox2 = ahtui_create_checkbox(10, 7, "Option 2", true, NULL);
    widget_t *checkbox3 = ahtui_create_checkbox(10, 9, "Option 3", false, NULL);
    
    ahtui_add_widget_to_window(window, checkbox1);
    ahtui_add_widget_to_window(window, checkbox2);
    ahtui_add_widget_to_window(window, checkbox3);
    ahtui_show_window(window);
    
    // First checkbox should be focused initially
    ASSERT_TRUE(checkbox1->focused, "First checkbox should be focused initially");
    ASSERT_FALSE(checkbox2->focused, "Second checkbox should not be focused initially");
    ASSERT_FALSE(checkbox3->focused, "Third checkbox should not be focused initially");
    
    // Navigate to second checkbox
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(checkbox1->focused, "First checkbox should lose focus");
    ASSERT_TRUE(checkbox2->focused, "Second checkbox should gain focus");
    ASSERT_FALSE(checkbox3->focused, "Third checkbox should not be focused yet");
    
    // Toggle second checkbox while focused
    checkbox_data_t *data2 = (checkbox_data_t*)checkbox2->data;
    bool initial_state = data2->checked;
    
    ahtui_simulate_key_press(' ');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data2->checked != initial_state, "Focused checkbox should toggle state");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_checkbox_disabled_state(void) {
    widget_t *checkbox = ahtui_create_checkbox(10, 5, "Disabled", false, test_checkbox_change_handler);
    checkbox_data_t *data = (checkbox_data_t*)checkbox->data;
    
    // Disable the checkbox
    checkbox->enabled = false;
    
    // Reset test state
    checkbox_change_called = false;
    bool initial_state = data->checked;
    
    // Try to toggle disabled checkbox
    if (checkbox->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = ' ';
        checkbox->event_handler(checkbox, &event);
    }
    
    // Disabled checkbox should not change state or call handler
    ASSERT_EQUAL(initial_state, data->checked, "Disabled checkbox should not change state");
    ASSERT_FALSE(checkbox_change_called, "Disabled checkbox should not call change handler");
    
    ahtui_destroy_widget(checkbox);
    TEST_PASS();
}

bool test_checkbox_label_variations(void) {
    // Test with empty label
    widget_t *checkbox1 = ahtui_create_checkbox(10, 5, "", false, NULL);
    checkbox_data_t *data1 = (checkbox_data_t*)checkbox1->data;
    ASSERT_STRING_EQUAL("", data1->label, "Empty label should be preserved");
    
    // Test with long label
    widget_t *checkbox2 = ahtui_create_checkbox(10, 7, "This is a very long checkbox label", true, NULL);
    checkbox_data_t *data2 = (checkbox_data_t*)checkbox2->data;
    ASSERT_STRING_EQUAL("This is a very long checkbox label", data2->label, "Long label should be preserved");
    
    // Test with special characters
    widget_t *checkbox3 = ahtui_create_checkbox(10, 9, "Label with @#$% symbols", false, NULL);
    checkbox_data_t *data3 = (checkbox_data_t*)checkbox3->data;
    ASSERT_STRING_EQUAL("Label with @#$% symbols", data3->label, "Special characters in label should be preserved");
    
    ahtui_destroy_widget(checkbox1);
    ahtui_destroy_widget(checkbox2);
    ahtui_destroy_widget(checkbox3);
    TEST_PASS();
}

int main() {
    test_case_t checkbox_tests[] = {
        {"test_checkbox_creation", test_checkbox_creation},
        {"test_checkbox_toggle_simulation", test_checkbox_toggle_simulation},
        {"test_checkbox_mouse_toggle", test_checkbox_mouse_toggle},
        {"test_checkbox_focus_navigation", test_checkbox_focus_navigation},
        {"test_checkbox_disabled_state", test_checkbox_disabled_state},
        {"test_checkbox_label_variations", test_checkbox_label_variations}
    };
    
    run_test_suite("Checkbox Widget Tests", checkbox_tests, 
                   sizeof(checkbox_tests) / sizeof(checkbox_tests[0]));
    
    return 0;
}
