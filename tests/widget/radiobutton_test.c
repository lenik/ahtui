#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include <stdio.h>
#include <string.h>

static bool radiobutton_change_called = false;
static widget_t *changed_radiobutton = NULL;

void test_radiobutton_change_handler(widget_t *widget, event_t *event) {
    (void)event;
    radiobutton_change_called = true;
    changed_radiobutton = widget;
}

bool test_radiobutton_creation(void) {
    widget_t *radiobutton = ahtui_create_radiobutton(10, 5, "Test Radio", "group1", true, test_radiobutton_change_handler);
    
    ASSERT_TRUE(radiobutton != NULL, "RadioButton creation failed");
    ASSERT_EQUAL(WIDGET_RADIOBUTTON, radiobutton->type, "RadioButton type incorrect");
    ASSERT_EQUAL(10, radiobutton->x, "RadioButton x position incorrect");
    ASSERT_EQUAL(5, radiobutton->y, "RadioButton y position incorrect");
    ASSERT_TRUE(radiobutton->enabled, "RadioButton should be enabled by default");
    ASSERT_TRUE(radiobutton->visible, "RadioButton should be visible by default");
    
    radiobutton_data_t *data = (radiobutton_data_t*)radiobutton->data;
    ASSERT_TRUE(data != NULL, "RadioButton data is NULL");
    ASSERT_STRING_EQUAL("Test Radio", data->label, "RadioButton label incorrect");
    ASSERT_STRING_EQUAL("group1", data->group, "RadioButton group incorrect");
    ASSERT_TRUE(data->selected, "RadioButton initial state incorrect");
    ASSERT_EQUAL(test_radiobutton_change_handler, data->on_change, "RadioButton change handler incorrect");
    
    ahtui_destroy_widget(radiobutton);
    TEST_PASS();
}

bool test_radiobutton_selection(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *radio1 = ahtui_create_radiobutton(10, 5, "Option 1", "group1", true, test_radiobutton_change_handler);
    widget_t *radio2 = ahtui_create_radiobutton(10, 7, "Option 2", "group1", false, test_radiobutton_change_handler);
    widget_t *radio3 = ahtui_create_radiobutton(10, 9, "Option 3", "group1", false, test_radiobutton_change_handler);
    
    ahtui_add_widget_to_window(window, radio1);
    ahtui_add_widget_to_window(window, radio2);
    ahtui_add_widget_to_window(window, radio3);
    ahtui_show_window(window);
    
    radiobutton_data_t *data1 = (radiobutton_data_t*)radio1->data;
    radiobutton_data_t *data2 = (radiobutton_data_t*)radio2->data;
    radiobutton_data_t *data3 = (radiobutton_data_t*)radio3->data;
    
    // Initial state: radio1 selected
    ASSERT_TRUE(data1->selected, "Radio1 should be initially selected");
    ASSERT_FALSE(data2->selected, "Radio2 should be initially unselected");
    ASSERT_FALSE(data3->selected, "Radio3 should be initially unselected");
    
    // Navigate to radio2 and select it
    ahtui_simulate_tab_navigation(1);
    ahtui_process_simulated_events();
    
    ASSERT_TRUE(radio2->focused, "Radio2 should be focused after tab");
    
    // Reset test state
    radiobutton_change_called = false;
    changed_radiobutton = NULL;
    
    // Select radio2
    ahtui_simulate_key_press(' ');
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(data1->selected, "Radio1 should be deselected when radio2 is selected");
    ASSERT_TRUE(data2->selected, "Radio2 should be selected");
    ASSERT_FALSE(data3->selected, "Radio3 should remain unselected");
    ASSERT_TRUE(radiobutton_change_called, "RadioButton change handler should be called");
    ASSERT_EQUAL(radio2, changed_radiobutton, "Correct radiobutton should trigger change");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_radiobutton_different_groups(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 50, 20, "Test Window");
    widget_t *radio1 = ahtui_create_radiobutton(10, 5, "Group1 Option1", "group1", true, NULL);
    widget_t *radio2 = ahtui_create_radiobutton(10, 7, "Group1 Option2", "group1", false, NULL);
    widget_t *radio3 = ahtui_create_radiobutton(30, 5, "Group2 Option1", "group2", true, NULL);
    widget_t *radio4 = ahtui_create_radiobutton(30, 7, "Group2 Option2", "group2", false, NULL);
    
    ahtui_add_widget_to_window(window, radio1);
    ahtui_add_widget_to_window(window, radio2);
    ahtui_add_widget_to_window(window, radio3);
    ahtui_add_widget_to_window(window, radio4);
    ahtui_show_window(window);
    
    radiobutton_data_t *data1 = (radiobutton_data_t*)radio1->data;
    radiobutton_data_t *data2 = (radiobutton_data_t*)radio2->data;
    radiobutton_data_t *data3 = (radiobutton_data_t*)radio3->data;
    radiobutton_data_t *data4 = (radiobutton_data_t*)radio4->data;
    
    // Initial state
    ASSERT_TRUE(data1->selected, "Group1 radio1 should be selected");
    ASSERT_FALSE(data2->selected, "Group1 radio2 should be unselected");
    ASSERT_TRUE(data3->selected, "Group2 radio3 should be selected");
    ASSERT_FALSE(data4->selected, "Group2 radio4 should be unselected");
    
    // Select radio2 (same group as radio1)
    radio2->focused = true;
    if (radio2->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = ' ';
        radio2->event_handler(radio2, &event);
    }
    
    // Group1 should change, Group2 should remain unchanged
    ASSERT_FALSE(data1->selected, "Group1 radio1 should be deselected");
    ASSERT_TRUE(data2->selected, "Group1 radio2 should be selected");
    ASSERT_TRUE(data3->selected, "Group2 radio3 should remain selected");
    ASSERT_FALSE(data4->selected, "Group2 radio4 should remain unselected");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_radiobutton_mouse_selection(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(5, 2, 50, 20, "Test Window");
    widget_t *radio1 = ahtui_create_radiobutton(10, 5, "Option 1", "group1", true, test_radiobutton_change_handler);
    widget_t *radio2 = ahtui_create_radiobutton(10, 7, "Option 2", "group1", false, test_radiobutton_change_handler);
    
    ahtui_add_widget_to_window(window, radio1);
    ahtui_add_widget_to_window(window, radio2);
    ahtui_show_window(window);
    
    radiobutton_data_t *data1 = (radiobutton_data_t*)radio1->data;
    radiobutton_data_t *data2 = (radiobutton_data_t*)radio2->data;
    
    // Reset test state
    radiobutton_change_called = false;
    
    // Calculate absolute position for radio2
    int abs_x = window->x + radio2->x + 1;
    int abs_y = window->y + radio2->y + 1;
    
    // Click on radio2
    ahtui_simulate_mouse_click(abs_x, abs_y);
    ahtui_process_simulated_events();
    
    ASSERT_FALSE(data1->selected, "Radio1 should be deselected after clicking radio2");
    ASSERT_TRUE(data2->selected, "Radio2 should be selected after mouse click");
    ASSERT_TRUE(radiobutton_change_called, "RadioButton change handler should be called with mouse click");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_radiobutton_disabled_state(void) {
    widget_t *radio1 = ahtui_create_radiobutton(10, 5, "Enabled", "group1", true, test_radiobutton_change_handler);
    widget_t *radio2 = ahtui_create_radiobutton(10, 7, "Disabled", "group1", false, test_radiobutton_change_handler);
    
    // Disable radio2
    radio2->enabled = false;
    
    radiobutton_data_t *data1 = (radiobutton_data_t*)radio1->data;
    radiobutton_data_t *data2 = (radiobutton_data_t*)radio2->data;
    
    // Reset test state
    radiobutton_change_called = false;
    
    // Try to select disabled radio button
    if (radio2->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = ' ';
        radio2->event_handler(radio2, &event);
    }
    
    // Disabled radio button should not change state
    ASSERT_TRUE(data1->selected, "Radio1 should remain selected");
    ASSERT_FALSE(data2->selected, "Disabled radio2 should not become selected");
    ASSERT_FALSE(radiobutton_change_called, "Disabled radio button should not call change handler");
    
    ahtui_destroy_widget(radio1);
    ahtui_destroy_widget(radio2);
    TEST_PASS();
}

bool test_radiobutton_group_isolation(void) {
    // Test that radio buttons in different groups don't affect each other
    widget_t *group1_radio1 = ahtui_create_radiobutton(10, 5, "G1R1", "group1", true, NULL);
    widget_t *group1_radio2 = ahtui_create_radiobutton(10, 7, "G1R2", "group1", false, NULL);
    widget_t *group2_radio1 = ahtui_create_radiobutton(30, 5, "G2R1", "group2", false, NULL);
    widget_t *group2_radio2 = ahtui_create_radiobutton(30, 7, "G2R2", "group2", true, NULL);
    
    radiobutton_data_t *g1r1_data = (radiobutton_data_t*)group1_radio1->data;
    radiobutton_data_t *g1r2_data = (radiobutton_data_t*)group1_radio2->data;
    radiobutton_data_t *g2r1_data = (radiobutton_data_t*)group2_radio1->data;
    radiobutton_data_t *g2r2_data = (radiobutton_data_t*)group2_radio2->data;
    
    // Initial state
    ASSERT_TRUE(g1r1_data->selected, "Group1 Radio1 should be selected");
    ASSERT_FALSE(g1r2_data->selected, "Group1 Radio2 should be unselected");
    ASSERT_FALSE(g2r1_data->selected, "Group2 Radio1 should be unselected");
    ASSERT_TRUE(g2r2_data->selected, "Group2 Radio2 should be selected");
    
    // Select group1_radio2 - should only affect group1
    if (group1_radio2->event_handler) {
        event_t event;
        event.type = EVENT_KEY_PRESS;
        event.data.key.key = ' ';
        group1_radio2->event_handler(group1_radio2, &event);
    }
    
    ASSERT_FALSE(g1r1_data->selected, "Group1 Radio1 should be deselected");
    ASSERT_TRUE(g1r2_data->selected, "Group1 Radio2 should be selected");
    ASSERT_FALSE(g2r1_data->selected, "Group2 Radio1 should remain unselected");
    ASSERT_TRUE(g2r2_data->selected, "Group2 Radio2 should remain selected");
    
    ahtui_destroy_widget(group1_radio1);
    ahtui_destroy_widget(group1_radio2);
    ahtui_destroy_widget(group2_radio1);
    ahtui_destroy_widget(group2_radio2);
    TEST_PASS();
}

int main() {
    test_case_t radiobutton_tests[] = {
        {"test_radiobutton_creation", test_radiobutton_creation},
        {"test_radiobutton_selection", test_radiobutton_selection},
        {"test_radiobutton_different_groups", test_radiobutton_different_groups},
        {"test_radiobutton_mouse_selection", test_radiobutton_mouse_selection},
        {"test_radiobutton_disabled_state", test_radiobutton_disabled_state},
        {"test_radiobutton_group_isolation", test_radiobutton_group_isolation}
    };
    
    run_test_suite("RadioButton Widget Tests", radiobutton_tests, 
                   sizeof(radiobutton_tests) / sizeof(radiobutton_tests[0]));
    
    return 0;
}
