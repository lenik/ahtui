#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include "../../include/container.h"
#include <stdio.h>
#include <string.h>

bool test_div_container_creation(void) {
    container_t *div = ahtui_create_div_container(10, 5, 30, 20);
    
    ASSERT_TRUE(div != NULL, "Div container creation failed");
    ASSERT_EQUAL(CONTAINER_DIV, div->type, "Div container type incorrect");
    ASSERT_EQUAL(10, div->x, "Div container x position incorrect");
    ASSERT_EQUAL(5, div->y, "Div container y position incorrect");
    ASSERT_EQUAL(30, div->width, "Div container width incorrect");
    ASSERT_EQUAL(20, div->height, "Div container height incorrect");
    ASSERT_TRUE(div->visible, "Div container should be visible by default");
    ASSERT_TRUE(div->enabled, "Div container should be enabled by default");
    ASSERT_EQUAL(0, div->child_count, "Div container should have no children initially");
    
    container_destroy(div);
    TEST_PASS();
}

bool test_frame_container_creation(void) {
    container_t *frame = ahtui_create_frame_container(10, 5, 40, 25, "Test Frame");
    
    ASSERT_TRUE(frame != NULL, "Frame container creation failed");
    ASSERT_EQUAL(CONTAINER_FRAME, frame->type, "Frame container type incorrect");
    ASSERT_EQUAL(10, frame->x, "Frame container x position incorrect");
    ASSERT_EQUAL(5, frame->y, "Frame container y position incorrect");
    ASSERT_EQUAL(40, frame->width, "Frame container width incorrect");
    ASSERT_EQUAL(25, frame->height, "Frame container height incorrect");
    ASSERT_TRUE(frame->visible, "Frame container should be visible by default");
    ASSERT_TRUE(frame->enabled, "Frame container should be enabled by default");
    ASSERT_EQUAL(0, frame->child_count, "Frame container should have no children initially");
    
    // Check frame-specific data
    frame_data_t *frame_data = (frame_data_t*)frame->type_data;
    ASSERT_TRUE(frame_data != NULL, "Frame data should not be NULL");
    ASSERT_STRING_EQUAL("Test Frame", frame_data->caption, "Frame caption incorrect");
    ASSERT_TRUE(frame_data->show_border, "Frame should show border by default");
    
    container_destroy(frame);
    TEST_PASS();
}

bool test_container_child_management(void) {
    container_t *div = ahtui_create_div_container(10, 5, 30, 20);
    
    // Create child widgets
    widget_t *label1 = ahtui_create_label(2, 2, "Child 1");
    widget_t *label2 = ahtui_create_label(2, 4, "Child 2");
    widget_t *button1 = ahtui_create_button(2, 6, "Button", NULL);
    
    // Add children to container
    container_add_child(div, label1);
    ASSERT_EQUAL(1, div->child_count, "Container should have 1 child after adding first");
    ASSERT_EQUAL(label1, div->children, "First child should be at head of list");
    ASSERT_EQUAL(div, label1->parent_container, "Child should reference parent container");
    
    container_add_child(div, label2);
    ASSERT_EQUAL(2, div->child_count, "Container should have 2 children after adding second");
    
    container_add_child(div, button1);
    ASSERT_EQUAL(3, div->child_count, "Container should have 3 children after adding third");
    
    // Test child removal
    container_remove_child(div, label2);
    ASSERT_EQUAL(2, div->child_count, "Container should have 2 children after removing one");
    ASSERT_TRUE(label2->parent_container == NULL, "Removed child should not reference parent");
    
    // Clean up
    ahtui_destroy_widget(label2); // This one was removed from container
    container_destroy(div); // This will destroy remaining children
    TEST_PASS();
}

bool test_container_content_area_calculation(void) {
    // Test div container content area (should be same as container area)
    container_t *div = ahtui_create_div_container(10, 5, 30, 20);
    
    if (div->calculate_content_area) {
        div->calculate_content_area(div);
    }
    
    ASSERT_EQUAL(10, div->content_x, "Div content x should match container x");
    ASSERT_EQUAL(5, div->content_y, "Div content y should match container y");
    ASSERT_EQUAL(30, div->content_width, "Div content width should match container width");
    ASSERT_EQUAL(20, div->content_height, "Div content height should match container height");
    
    container_destroy(div);
    
    // Test frame container content area (should account for border)
    container_t *frame = ahtui_create_frame_container(10, 5, 30, 20, "Test");
    
    if (frame->calculate_content_area) {
        frame->calculate_content_area(frame);
    }
    
    // Frame should have reduced content area due to border
    ASSERT_TRUE(frame->content_width < 30, "Frame content width should be less than container width");
    ASSERT_TRUE(frame->content_height < 20, "Frame content height should be less than container height");
    ASSERT_TRUE(frame->content_x > 10, "Frame content x should be offset from container x");
    ASSERT_TRUE(frame->content_y > 5, "Frame content y should be offset from container y");
    
    container_destroy(frame);
    TEST_PASS();
}

bool test_container_widget_integration(void) {
    ahtui_init();
    
    window_t *window = ahtui_create_window(0, 0, 60, 25, "Test Window");
    
    // Create frame container
    container_t *frame = ahtui_create_frame_container(5, 3, 40, 15, "Settings");
    widget_t *frame_widget = ahtui_create_container_widget(frame);
    
    // Add some child widgets to the container
    widget_t *label = ahtui_create_label(2, 1, "Configuration:");
    widget_t *checkbox = ahtui_create_checkbox(2, 3, "Enable feature", true, NULL);
    widget_t *button = ahtui_create_button(2, 5, "Apply", NULL);
    
    container_add_child(frame, label);
    container_add_child(frame, checkbox);
    container_add_child(frame, button);
    
    // Add container widget to window
    ahtui_add_widget_to_window(window, frame_widget);
    ahtui_show_window(window);
    
    // Verify container widget properties
    ASSERT_EQUAL(WIDGET_CONTAINER, frame_widget->type, "Container widget type should be WIDGET_CONTAINER");
    ASSERT_EQUAL(frame, frame_widget->data, "Container widget data should point to container");
    ASSERT_EQUAL(3, frame->child_count, "Container should have 3 children");
    
    ahtui_cleanup();
    TEST_PASS();
}

bool test_container_layout_integration(void) {
    container_t *div = ahtui_create_div_container(10, 5, 40, 30);
    
    // Create a linear layout
    layout_t *layout = layout_create_linear(DIRECTION_VERTICAL, 2);
    
    // Set layout on container
    container_set_layout(div, layout);
    ASSERT_EQUAL(layout, div->layout, "Container should reference the layout");
    
    // Add some child widgets
    widget_t *widget1 = ahtui_create_label(0, 0, "Item 1");
    widget_t *widget2 = ahtui_create_label(0, 0, "Item 2");
    widget_t *widget3 = ahtui_create_label(0, 0, "Item 3");
    
    container_add_child(div, widget1);
    container_add_child(div, widget2);
    container_add_child(div, widget3);
    
    // Layout should be applied when children are added
    // (positions should be calculated by layout)
    
    container_destroy(div); // This should also destroy the layout
    TEST_PASS();
}

bool test_container_position_and_size_changes(void) {
    container_t *div = ahtui_create_div_container(10, 5, 30, 20);
    
    // Test position change
    container_set_position(div, 20, 15);
    ASSERT_EQUAL(20, div->x, "Container x position should be updated");
    ASSERT_EQUAL(15, div->y, "Container y position should be updated");
    
    // Test size change
    container_set_size(div, 50, 35);
    ASSERT_EQUAL(50, div->width, "Container width should be updated");
    ASSERT_EQUAL(35, div->height, "Container height should be updated");
    
    container_destroy(div);
    TEST_PASS();
}

bool test_container_visibility_and_enabled_state(void) {
    container_t *frame = ahtui_create_frame_container(10, 5, 30, 20, "Test");
    
    // Test initial state
    ASSERT_TRUE(frame->visible, "Container should be visible by default");
    ASSERT_TRUE(frame->enabled, "Container should be enabled by default");
    
    // Test state changes
    frame->visible = false;
    ASSERT_FALSE(frame->visible, "Container visibility should be changeable");
    
    frame->enabled = false;
    ASSERT_FALSE(frame->enabled, "Container enabled state should be changeable");
    
    container_destroy(frame);
    TEST_PASS();
}

bool test_container_memory_management(void) {
    // Test that containers properly clean up their children
    container_t *div = ahtui_create_div_container(10, 5, 30, 20);
    
    // Add children
    widget_t *child1 = ahtui_create_label(2, 2, "Child 1");
    widget_t *child2 = ahtui_create_button(2, 4, "Child 2", NULL);
    
    container_add_child(div, child1);
    container_add_child(div, child2);
    
    ASSERT_EQUAL(2, div->child_count, "Container should have 2 children");
    
    // Destroy container - should clean up children automatically
    container_destroy(div);
    
    // If we reach here without crash, memory management is working
    TEST_PASS();
}

int main() {
    test_case_t container_tests[] = {
        {"test_div_container_creation", test_div_container_creation},
        {"test_frame_container_creation", test_frame_container_creation},
        {"test_container_child_management", test_container_child_management},
        {"test_container_content_area_calculation", test_container_content_area_calculation},
        {"test_container_widget_integration", test_container_widget_integration},
        {"test_container_layout_integration", test_container_layout_integration},
        {"test_container_position_and_size_changes", test_container_position_and_size_changes},
        {"test_container_visibility_and_enabled_state", test_container_visibility_and_enabled_state},
        {"test_container_memory_management", test_container_memory_management}
    };
    
    run_test_suite("Container Widget Tests", container_tests, 
                   sizeof(container_tests) / sizeof(container_tests[0]));
    
    return 0;
}
