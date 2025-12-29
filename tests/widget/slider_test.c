#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include <stdio.h>
#include <string.h>

static bool slider_change_called = false;
static int slider_new_value = 0;

void test_slider_change_handler(widget_t *widget, event_t *event) {
    (void)event;
    slider_data_t *data = (slider_data_t*)widget->data;
    slider_change_called = true;
    slider_new_value = data->current_value;
}

bool test_slider_creation(void) {
    widget_t *slider = ahtui_create_slider(10, 5, 20, 0, 100, 50, test_slider_change_handler);
    
    ASSERT_TRUE(slider != NULL, "Slider creation failed");
    ASSERT_EQUAL(WIDGET_SLIDER, slider->type, "Slider type incorrect");
    ASSERT_EQUAL(10, slider->x, "Slider x position incorrect");
    ASSERT_EQUAL(5, slider->y, "Slider y position incorrect");
    ASSERT_EQUAL(20, slider->width, "Slider width incorrect");
    ASSERT_TRUE(slider->enabled, "Slider should be enabled by default");
    ASSERT_TRUE(slider->visible, "Slider should be visible by default");
    
    slider_data_t *data = (slider_data_t*)slider->data;
    ASSERT_TRUE(data != NULL, "Slider data is NULL");
    ASSERT_EQUAL(0, data->min_value, "Slider min_value incorrect");
    ASSERT_EQUAL(100, data->max_value, "Slider max_value incorrect");
    ASSERT_EQUAL(50, data->current_value, "Slider current_value incorrect");
    ASSERT_EQUAL(test_slider_change_handler, data->on_change, "Slider change handler incorrect");
    
    ahtui_destroy_widget(slider);
    TEST_PASS();
}

bool test_slider_value_adjustment(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *slider = ahtui_create_slider(10, 5, 20, 0, 100, 50, test_slider_change_handler);
    
    ahtui_add_widget_to_window(window, slider);
    ahtui_show_window(window);
    
    slider_data_t *data = (slider_data_t*)slider->data;
    
    // Test increasing value with '+' key
    slider_change_called = false;
    ahtui_simulate_key_press('+');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data->current_value > 50, "Slider value should increase with '+' key");
    ASSERT_TRUE(slider_change_called, "Slider change handler should be called");
    
    int increased_value = data->current_value;
    
    // Test decreasing value with '-' key
    slider_change_called = false;
    ahtui_simulate_key_press('-');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data->current_value < increased_value, "Slider value should decrease with '-' key");
    ASSERT_TRUE(slider_change_called, "Slider change handler should be called for decrease");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_slider_alternative_keys(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *slider = ahtui_create_slider(10, 5, 20, 0, 100, 50, test_slider_change_handler);
    
    ahtui_add_widget_to_window(window, slider);
    ahtui_show_window(window);
    
    slider_data_t *data = (slider_data_t*)slider->data;
    int initial_value = data->current_value;
    
    // Test 'l' key for increase
    ahtui_simulate_key_press('l');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data->current_value > initial_value, "Slider value should increase with 'l' key");
    
    int increased_value = data->current_value;
    
    // Test 'h' key for decrease
    ahtui_simulate_key_press('h');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data->current_value < increased_value, "Slider value should decrease with 'h' key");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_slider_boundary_values(void) {
    widget_t *slider = ahtui_create_slider(10, 5, 20, 10, 90, 50, test_slider_change_handler);
    slider_data_t *data = (slider_data_t*)slider->data;
    
    // Set to minimum value
    data->current_value = data->min_value;
    
    // Try to decrease below minimum
    if (slider->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = '-';
        slider->event_handler(slider, &event);
    }
    
    ASSERT_EQUAL(data->min_value, data->current_value, "Slider should not go below minimum value");
    
    // Set to maximum value
    data->current_value = data->max_value;
    
    // Try to increase above maximum
    if (slider->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = '+';
        slider->event_handler(slider, &event);
    }
    
    ASSERT_EQUAL(data->max_value, data->current_value, "Slider should not go above maximum value");
    
    ahtui_destroy_widget(slider);
    TEST_PASS();
}

bool test_slider_mouse_interaction(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(5, 2, 50, 20, "Test Window");
    widget_t *slider = ahtui_create_slider(10, 5, 20, 0, 100, 50, test_slider_change_handler);
    
    ahtui_add_widget_to_window(window, slider);
    ahtui_show_window(window);
    
    slider_data_t *data = (slider_data_t*)slider->data;
    
    // Reset test state
    slider_change_called = false;
    
    // Calculate position for clicking at the beginning of slider (should set to min value)
    int abs_x = window->x + slider->x + 1;
    int abs_y = window->y + slider->y + 1;
    
    // Click at the beginning of slider track
    ahtui_simulate_mouse_click(abs_x, abs_y);
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(slider_change_called, "Slider change handler should be called with mouse click");
    ASSERT_TRUE(data->current_value <= 50, "Clicking at beginning should set lower value");
    
    // Click at the end of slider track
    abs_x = window->x + slider->x + slider->width;
    ahtui_simulate_mouse_click(abs_x, abs_y);
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data->current_value >= 50, "Clicking at end should set higher value");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_slider_focus_navigation(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *slider1 = ahtui_create_slider(10, 5, 15, 0, 100, 25, NULL);
    widget_t *slider2 = ahtui_create_slider(10, 7, 15, 0, 100, 75, NULL);
    
    ahtui_add_widget_to_window(window, slider1);
    ahtui_add_widget_to_window(window, slider2);
    ahtui_show_window(window);
    
    slider_data_t *data1 = (slider_data_t*)slider1->data;
    slider_data_t *data2 = (slider_data_t*)slider2->data;
    
    // First slider should be focused initially
    ASSERT_TRUE(slider1->focused, "First slider should be focused initially");
    ASSERT_FALSE(slider2->focused, "Second slider should not be focused initially");
    
    // Adjust first slider
    int initial_value1 = data1->current_value;
    ahtui_simulate_key_press('+');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data1->current_value > initial_value1, "First slider should be adjusted when focused");
    
    // Navigate to second slider
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(slider1->focused, "First slider should lose focus");
    ASSERT_TRUE(slider2->focused, "Second slider should gain focus");
    
    // Adjust second slider
    int initial_value2 = data2->current_value;
    ahtui_simulate_key_press('-');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(data2->current_value < initial_value2, "Second slider should be adjusted when focused");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_slider_disabled_state(void) {
    widget_t *slider = ahtui_create_slider(10, 5, 20, 0, 100, 50, test_slider_change_handler);
    slider_data_t *data = (slider_data_t*)slider->data;
    
    // Disable the slider
    slider->enabled = false;
    
    int initial_value = data->current_value;
    slider_change_called = false;
    
    // Try to adjust disabled slider
    if (slider->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = '+';
        slider->event_handler(slider, &event);
    }
    
    // Disabled slider should not change value or call handler
    ASSERT_EQUAL(initial_value, data->current_value, "Disabled slider should not change value");
    ASSERT_FALSE(slider_change_called, "Disabled slider should not call change handler");
    
    ahtui_destroy_widget(slider);
    TEST_PASS();
}

bool test_slider_custom_range(void) {
    // Test slider with custom range (negative to positive)
    widget_t *slider = ahtui_create_slider(10, 5, 20, -50, 50, 0, test_slider_change_handler);
    slider_data_t *data = (slider_data_t*)slider->data;
    
    ASSERT_EQUAL(-50, data->min_value, "Custom min_value should be set correctly");
    ASSERT_EQUAL(50, data->max_value, "Custom max_value should be set correctly");
    ASSERT_EQUAL(0, data->current_value, "Custom initial value should be set correctly");
    
    // Test adjustment within custom range
    if (slider->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = '+';
        slider->event_handler(slider, &event);
    }
    
    ASSERT_TRUE(data->current_value > 0, "Slider should increase from zero");
    ASSERT_TRUE(data->current_value <= 50, "Slider should not exceed max value");
    
    // Test negative adjustment
    data->current_value = 0;
    if (slider->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = '-';
        slider->event_handler(slider, &event);
    }
    
    ASSERT_TRUE(data->current_value < 0, "Slider should decrease below zero");
    ASSERT_TRUE(data->current_value >= -50, "Slider should not go below min value");
    
    ahtui_destroy_widget(slider);
    TEST_PASS();
}

int main() {
    test_case_t slider_tests[] = {
        {"test_slider_creation", test_slider_creation},
        {"test_slider_value_adjustment", test_slider_value_adjustment},
        {"test_slider_alternative_keys", test_slider_alternative_keys},
        {"test_slider_boundary_values", test_slider_boundary_values},
        {"test_slider_mouse_interaction", test_slider_mouse_interaction},
        {"test_slider_focus_navigation", test_slider_focus_navigation},
        {"test_slider_disabled_state", test_slider_disabled_state},
        {"test_slider_custom_range", test_slider_custom_range}
    };
    
    run_test_suite("Slider Widget Tests", slider_tests, 
                   sizeof(slider_tests) / sizeof(slider_tests[0]));
    
    return 0;
}
