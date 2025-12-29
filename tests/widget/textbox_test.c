#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include <stdio.h>
#include <string.h>

bool test_textbox_creation(void) {
    widget_t *textbox = ahtui_create_textbox(10, 5, 20, "Initial Text");
    
    ASSERT_TRUE(textbox != NULL, "Textbox creation failed");
    ASSERT_EQUAL(WIDGET_TEXTBOX, textbox->type, "Textbox type incorrect");
    ASSERT_EQUAL(10, textbox->x, "Textbox x position incorrect");
    ASSERT_EQUAL(5, textbox->y, "Textbox y position incorrect");
    ASSERT_EQUAL(20, textbox->width, "Textbox width incorrect");
    ASSERT_TRUE(textbox->enabled, "Textbox should be enabled by default");
    ASSERT_TRUE(textbox->visible, "Textbox should be visible by default");
    
    textbox_data_t *data = (textbox_data_t*)textbox->data;
    ASSERT_TRUE(data != NULL, "Textbox data is NULL");
    ASSERT_STRING_EQUAL("Initial Text", data->text, "Textbox initial text incorrect");
    ASSERT_TRUE(data->max_length > 0, "Textbox max_length should be positive");
    
    ahtui_destroy_widget(textbox);
    TEST_PASS();
}

bool test_textbox_text_input(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *textbox = ahtui_create_textbox(10, 5, 20, "");
    
    ahtui_add_widget_to_window(window, textbox);
    ahtui_show_window(window);
    
    textbox_data_t *data = (textbox_data_t*)textbox->data;
    
    // Test typing characters
    ahtui_simulate_key_sequence("Hello");
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("Hello", data->text, "Text input failed");
    
    // Test adding more characters
    ahtui_simulate_key_sequence(" World");
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("Hello World", data->text, "Additional text input failed");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_textbox_backspace(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *textbox = ahtui_create_textbox(10, 5, 20, "Hello World");
    
    ahtui_add_widget_to_window(window, textbox);
    ahtui_show_window(window);
    
    textbox_data_t *data = (textbox_data_t*)textbox->data;
    
    // Test single backspace
    ahtui_simulate_backspace(1);
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("Hello Worl", data->text, "Single backspace failed");
    
    // Test multiple backspaces
    ahtui_simulate_backspace(5);
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("Hello ", data->text, "Multiple backspaces failed");
    
    // Test backspace on remaining text
    ahtui_simulate_backspace(6);
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("", data->text, "Complete text deletion failed");
    
    // Test backspace on empty text (should not crash)
    ahtui_simulate_backspace(1);
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("", data->text, "Backspace on empty text should remain empty");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_textbox_max_length(void) {
    widget_t *textbox = ahtui_create_textbox(10, 5, 20, "");
    textbox_data_t *data = (textbox_data_t*)textbox->data;
    
    // Set a small max length for testing
    data->max_length = 5;
    
    // Simulate typing more characters than max length
    for (int i = 0; i < 10; i++) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = 'A' + i;
        if (textbox->event_handler) {
            textbox->event_handler(textbox, &event);
        }
    }
    
    // Should only contain first 4 characters (max_length - 1 for null terminator)
    ASSERT_TRUE(strlen(data->text) <= 4, "Text length exceeds max_length limit");
    
    ahtui_destroy_widget(textbox);
    TEST_PASS();
}

bool test_textbox_focus_navigation(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *textbox1 = ahtui_create_textbox(10, 5, 15, "Text 1");
    widget_t *textbox2 = ahtui_create_textbox(10, 7, 15, "Text 2");
    
    ahtui_add_widget_to_window(window, textbox1);
    ahtui_add_widget_to_window(window, textbox2);
    ahtui_show_window(window);
    
    // First textbox should be focused initially
    ASSERT_TRUE(textbox1->focused, "First textbox should be focused initially");
    ASSERT_FALSE(textbox2->focused, "Second textbox should not be focused initially");
    
    // Test typing in first textbox
    ahtui_simulate_key_sequence("ABC");
    ahtui_process_simulated_events();
    
    textbox_data_t *data1 = (textbox_data_t*)textbox1->data;
    ASSERT_STRING_EQUAL("Text 1ABC", data1->text, "Text input in first textbox failed");
    
    // Navigate to second textbox
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(textbox1->focused, "First textbox should lose focus");
    ASSERT_TRUE(textbox2->focused, "Second textbox should gain focus");
    
    // Test typing in second textbox
    ahtui_simulate_key_sequence("XYZ");
    ahtui_process_simulated_events();
    
    textbox_data_t *data2 = (textbox_data_t*)textbox2->data;
    ASSERT_STRING_EQUAL("Text 2XYZ", data2->text, "Text input in second textbox failed");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_textbox_special_characters(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *textbox = ahtui_create_textbox(10, 5, 30, "");
    
    ahtui_add_widget_to_window(window, textbox);
    ahtui_show_window(window);
    
    textbox_data_t *data = (textbox_data_t*)textbox->data;
    
    // Test various printable characters
    ahtui_simulate_key_sequence("Hello@123!#$%");
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("Hello@123!#$%", data->text, "Special characters input failed");
    
    // Test space characters
    ahtui_simulate_key_sequence("   spaces   ");
    ahtui_process_simulated_events();
    
    ASSERT_STRING_EQUAL("Hello@123!#$%   spaces   ", data->text, "Space characters input failed");
    
    ahtui_cleanup();
    TEST_PASS();
}

int main() {
    test_case_t textbox_tests[] = {
        {"test_textbox_creation", test_textbox_creation},
        {"test_textbox_text_input", test_textbox_text_input},
        {"test_textbox_backspace", test_textbox_backspace},
        {"test_textbox_max_length", test_textbox_max_length},
        {"test_textbox_focus_navigation", test_textbox_focus_navigation},
        {"test_textbox_special_characters", test_textbox_special_characters}
    };
    
    run_test_suite("Textbox Widget Tests", textbox_tests, 
                   sizeof(textbox_tests) / sizeof(textbox_tests[0]));
    
    return 0;
}
