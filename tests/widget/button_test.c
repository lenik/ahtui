#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include <stdio.h>
#include <string.h>

static bool button_click_called = false;
static widget_t *clicked_widget = NULL;

void test_button_click_handler(widget_t *widget, event_t *event) {
    (void)event;
    button_click_called = true;
    clicked_widget = widget;
}

bool test_button_creation(void) {
    widget_t *button = ahtui_create_button(10, 5, "Test Button", test_button_click_handler);
    
    ASSERT_TRUE(button != NULL, "Button creation failed");
    ASSERT_EQUAL(WIDGET_BUTTON, button->type, "Button type incorrect");
    ASSERT_EQUAL(10, button->x, "Button x position incorrect");
    ASSERT_EQUAL(5, button->y, "Button y position incorrect");
    ASSERT_TRUE(button->enabled, "Button should be enabled by default");
    ASSERT_TRUE(button->visible, "Button should be visible by default");
    
    button_data_t *data = (button_data_t*)button->data;
    ASSERT_TRUE(data != NULL, "Button data is NULL");
    ASSERT_STRING_EQUAL("Test Button", data->label, "Button label incorrect");
    ASSERT_EQUAL(test_button_click_handler, data->on_click, "Button click handler incorrect");
    
    ahtui_destroy_widget(button);
    TEST_PASS();
}

bool test_button_click_simulation(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *button = ahtui_create_button(10, 5, "Click Me", test_button_click_handler);
    
    ahtui_add_widget_to_window(window, button);
    ahtui_show_window(window);
    
    // Reset test state
    button_click_called = false;
    clicked_widget = NULL;
    
    // Simulate Enter key press (should trigger button click)
    ahtui_simulate_enter_key();
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(button_click_called, "Button click handler was not called");
    ASSERT_EQUAL(button, clicked_widget, "Wrong widget was clicked");
    
    // Reset and test space key
    button_click_called = false;
    clicked_widget = NULL;
    
    ahtui_simulate_key_press(' ');
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(button_click_called, "Button click handler was not called with space key");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_button_focus_navigation(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *button1 = ahtui_create_button(10, 5, "Button 1", NULL);
    widget_t *button2 = ahtui_create_button(10, 7, "Button 2", NULL);
    widget_t *button3 = ahtui_create_button(10, 9, "Button 3", NULL);
    
    ahtui_add_widget_to_window(window, button1);
    ahtui_add_widget_to_window(window, button2);
    ahtui_add_widget_to_window(window, button3);
    ahtui_show_window(window);
    
    // First widget should be focused initially
    ASSERT_TRUE(button1->focused, "First button should be focused initially");
    ASSERT_FALSE(button2->focused, "Second button should not be focused initially");
    ASSERT_FALSE(button3->focused, "Third button should not be focused initially");
    
    // Simulate tab navigation
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(button1->focused, "First button should lose focus after tab");
    ASSERT_TRUE(button2->focused, "Second button should gain focus after tab");
    ASSERT_FALSE(button3->focused, "Third button should not be focused yet");
    
    // Navigate to third button
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(button1->focused, "First button should not be focused");
    ASSERT_FALSE(button2->focused, "Second button should lose focus");
    ASSERT_TRUE(button3->focused, "Third button should gain focus");
    
    // Navigate back to first (wrap around)
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(button1->focused, "Should wrap around to first button");
    ASSERT_FALSE(button2->focused, "Second button should not be focused");
    ASSERT_FALSE(button3->focused, "Third button should lose focus");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_button_mouse_click(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(5, 2, 50, 20, "Test Window");
    widget_t *button = ahtui_create_button(10, 5, "Click Me", test_button_click_handler);
    
    ahtui_add_widget_to_window(window, button);
    ahtui_show_window(window);
    
    // Reset test state
    button_click_called = false;
    clicked_widget = NULL;
    
    // Calculate absolute button position (window offset + button position + border)
    int abs_x = window->x + button->x + 1;
    int abs_y = window->y + button->y + 1;
    
    // Simulate mouse click on button
    ahtui_simulate_mouse_click(abs_x, abs_y);
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(button_click_called, "Button click handler was not called with mouse click");
    ASSERT_EQUAL(button, clicked_widget, "Wrong widget was clicked with mouse");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_button_disabled_state(void) {
    widget_t *button = ahtui_create_button(10, 5, "Disabled Button", test_button_click_handler);
    
    // Disable the button
    button->enabled = false;
    
    ASSERT_FALSE(button->enabled, "Button should be disabled");
    
    // Reset test state
    button_click_called = false;
    clicked_widget = NULL;
    
    // Simulate click on disabled button - should not trigger handler
    if (button->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = '\n';
        button->event_handler(button, &event);
    }
    
    // Disabled button should not respond to events
    ASSERT_FALSE(button_click_called, "Disabled button should not respond to clicks");
    
    ahtui_destroy_widget(button);
    TEST_PASS();
}

int main() {
    test_case_t button_tests[] = {
        {"test_button_creation", test_button_creation},
        {"test_button_click_simulation", test_button_click_simulation},
        {"test_button_focus_navigation", test_button_focus_navigation},
        {"test_button_mouse_click", test_button_mouse_click},
        {"test_button_disabled_state", test_button_disabled_state}
    };
    
    run_test_suite("Button Widget Tests", button_tests, 
                   sizeof(button_tests) / sizeof(button_tests[0]));
    
    return 0;
}
