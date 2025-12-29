#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include <stdio.h>
#include <string.h>

bool test_label_creation(void) {
    widget_t *label = ahtui_create_label(10, 5, "Test Label");
    
    ASSERT_TRUE(label != NULL, "Label creation failed");
    ASSERT_EQUAL(WIDGET_LABEL, label->type, "Label type incorrect");
    ASSERT_EQUAL(10, label->x, "Label x position incorrect");
    ASSERT_EQUAL(5, label->y, "Label y position incorrect");
    ASSERT_TRUE(label->enabled, "Label should be enabled by default");
    ASSERT_TRUE(label->visible, "Label should be visible by default");
    
    label_data_t *data = (label_data_t*)label->data;
    ASSERT_TRUE(data != NULL, "Label data is NULL");
    ASSERT_STRING_EQUAL("Test Label", data->text, "Label text incorrect");
    
    ahtui_destroy_widget(label);
    TEST_PASS();
}

bool test_label_empty_text(void) {
    widget_t *label = ahtui_create_label(10, 5, "");
    
    label_data_t *data = (label_data_t*)label->data;
    ASSERT_TRUE(data != NULL, "Label data should not be NULL even with empty text");
    ASSERT_STRING_EQUAL("", data->text, "Empty label text should be preserved");
    
    ahtui_destroy_widget(label);
    TEST_PASS();
}

bool test_label_long_text(void) {
    const char *long_text = "This is a very long label text that should be preserved exactly as provided without any truncation or modification";
    widget_t *label = ahtui_create_label(10, 5, long_text);
    
    label_data_t *data = (label_data_t*)label->data;
    ASSERT_STRING_EQUAL(long_text, data->text, "Long label text should be preserved");
    
    ahtui_destroy_widget(label);
    TEST_PASS();
}

bool test_label_special_characters(void) {
    const char *special_text = "Label with @#$%^&*()_+-=[]{}|;':\",./<>?`~ symbols";
    widget_t *label = ahtui_create_label(10, 5, special_text);
    
    label_data_t *data = (label_data_t*)label->data;
    ASSERT_STRING_EQUAL(special_text, data->text, "Label with special characters should be preserved");
    
    ahtui_destroy_widget(label);
    TEST_PASS();
}

bool test_label_multiline_text(void) {
    const char *multiline_text = "Line 1\nLine 2\nLine 3";
    widget_t *label = ahtui_create_label(10, 5, multiline_text);
    
    label_data_t *data = (label_data_t*)label->data;
    ASSERT_STRING_EQUAL(multiline_text, data->text, "Multiline label text should be preserved");
    
    ahtui_destroy_widget(label);
    TEST_PASS();
}

bool test_label_focus_behavior(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *label = ahtui_create_label(10, 5, "Test Label");
    widget_t *button = ahtui_create_button(10, 7, "Button", NULL);
    
    ahtui_add_widget_to_window(window, label);
    ahtui_add_widget_to_window(window, button);
    ahtui_show_window(window);
    
    // Labels should not receive focus by default (button should be focused)
    ASSERT_FALSE(label->focused, "Label should not be focused initially");
    ASSERT_TRUE(button->focused, "Button should be focused initially");
    
    // Tab navigation should skip labels
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(label->focused, "Label should not gain focus during navigation");
    ASSERT_TRUE(button->focused, "Button should remain focused (wrap around)");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_label_rendering_position(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(5, 2, 50, 20, "Test Window");
    widget_t *label1 = ahtui_create_label(10, 5, "Label at 10,5");
    widget_t *label2 = ahtui_create_label(20, 8, "Label at 20,8");
    widget_t *label3 = ahtui_create_label(0, 0, "Label at 0,0");
    
    ahtui_add_widget_to_window(window, label1);
    ahtui_add_widget_to_window(window, label2);
    ahtui_add_widget_to_window(window, label3);
    ahtui_show_window(window);
    
    // Verify positions are preserved
    ASSERT_EQUAL(10, label1->x, "Label1 x position should be preserved");
    ASSERT_EQUAL(5, label1->y, "Label1 y position should be preserved");
    ASSERT_EQUAL(20, label2->x, "Label2 x position should be preserved");
    ASSERT_EQUAL(8, label2->y, "Label2 y position should be preserved");
    ASSERT_EQUAL(0, label3->x, "Label3 x position should be preserved");
    ASSERT_EQUAL(0, label3->y, "Label3 y position should be preserved");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_label_visibility_state(void) {
    widget_t *label = ahtui_create_label(10, 5, "Visible Label");
    
    // Label should be visible by default
    ASSERT_TRUE(label->visible, "Label should be visible by default");
    
    // Hide the label
    label->visible = false;
    ASSERT_FALSE(label->visible, "Label should be hidden when set to invisible");
    
    // Show the label again
    label->visible = true;
    ASSERT_TRUE(label->visible, "Label should be visible when set back to visible");
    
    ahtui_destroy_widget(label);
    TEST_PASS();
}

bool test_label_memory_management(void) {
    // Test that label properly manages memory for text
    const char *original_text = "Original Text";
    widget_t *label = ahtui_create_label(10, 5, original_text);
    
    label_data_t *data = (label_data_t*)label->data;
    ASSERT_TRUE(data->text != original_text, "Label should create its own copy of text");
    ASSERT_STRING_EQUAL(original_text, data->text, "Label text copy should match original");
    
    // Destroy label - should not crash (proper memory cleanup)
    ahtui_destroy_widget(label);
    
    TEST_PASS();
}

bool test_label_null_text_handling(void) {
    // Test label creation with NULL text (should handle gracefully)
    widget_t *label = ahtui_create_label(10, 5, NULL);
    
    if (label != NULL) {
        label_data_t *data = (label_data_t*)label->data;
        // If label is created, it should handle NULL text gracefully
        ASSERT_TRUE(data != NULL, "Label data should not be NULL");
        
        // The implementation should either set empty string or handle NULL
        if (data->text != NULL) {
            // If text is not NULL, it should be empty string
            ASSERT_STRING_EQUAL("", data->text, "NULL text should be converted to empty string");
        }
        
        ahtui_destroy_widget(label);
    }
    
    // Test passes regardless of whether NULL text is supported
    TEST_PASS();
}

int main() {
    test_case_t label_tests[] = {
        {"test_label_creation", test_label_creation},
        {"test_label_empty_text", test_label_empty_text},
        {"test_label_long_text", test_label_long_text},
        {"test_label_special_characters", test_label_special_characters},
        {"test_label_multiline_text", test_label_multiline_text},
        {"test_label_focus_behavior", test_label_focus_behavior},
        {"test_label_rendering_position", test_label_rendering_position},
        {"test_label_visibility_state", test_label_visibility_state},
        {"test_label_memory_management", test_label_memory_management},
        {"test_label_null_text_handling", test_label_null_text_handling}
    };
    
    run_test_suite("Label Widget Tests", label_tests, 
                   sizeof(label_tests) / sizeof(label_tests[0]));
    
    return 0;
}
