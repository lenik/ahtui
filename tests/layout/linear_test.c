#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include "../../include/container.h"
#include "../../include/layout.h"
#include <stdio.h>
#include <string.h>

bool test_linear_layout_creation(void) {
    layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 5);
    
    ASSERT_TRUE(layout != NULL, "Linear layout creation failed");
    ASSERT_EQUAL(LAYOUT_LINEAR, layout->type, "Linear layout type incorrect");
    ASSERT_TRUE(layout->data != NULL, "Linear layout data should not be NULL");
    ASSERT_TRUE(layout->calculate != NULL, "Linear layout calculate function should be set");
    
    layout_destroy(layout);
    TEST_PASS();
}

bool test_linear_layout_horizontal_positioning(void) {
    // Create container and layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 3);
    container_set_layout(container, layout);
    
    // Create child widgets
    widget_t *widget1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Button 2", NULL);
    widget_t *widget3 = ahtui_create_button(0, 0, "Button 3", NULL);
    
    // Set widget sizes for predictable testing
    widget1->width = 10; widget1->height = 5;
    widget2->width = 15; widget2->height = 5;
    widget3->width = 12; widget3->height = 5;
    
    // Add widgets to container
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Layout should position widgets horizontally with spacing
    ASSERT_EQUAL(0, widget1->x, "First widget should be at x=0");
    ASSERT_TRUE(widget2->x > widget1->x + widget1->width, "Second widget should be after first widget with spacing");
    ASSERT_TRUE(widget3->x > widget2->x + widget2->width, "Third widget should be after second widget with spacing");
    
    // All widgets should be at the same y position
    ASSERT_EQUAL(widget1->y, widget2->y, "All widgets should have same y position in horizontal layout");
    ASSERT_EQUAL(widget2->y, widget3->y, "All widgets should have same y position in horizontal layout");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_linear_layout_vertical_positioning(void) {
    // Create container and layout
    container_t *container = ahtui_create_div_container(0, 0, 50, 100);
    layout_t *layout = layout_create_linear(DIRECTION_VERTICAL, 2);
    container_set_layout(container, layout);
    
    // Create child widgets
    widget_t *widget1 = ahtui_create_label(0, 0, "Label 1");
    widget_t *widget2 = ahtui_create_label(0, 0, "Label 2");
    widget_t *widget3 = ahtui_create_label(0, 0, "Label 3");
    
    // Set widget sizes for predictable testing
    widget1->width = 20; widget1->height = 3;
    widget2->width = 25; widget2->height = 4;
    widget3->width = 18; widget3->height = 3;
    
    // Add widgets to container
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Layout should position widgets vertically with spacing
    ASSERT_EQUAL(0, widget1->y, "First widget should be at y=0");
    ASSERT_TRUE(widget2->y > widget1->y + widget1->height, "Second widget should be below first widget with spacing");
    ASSERT_TRUE(widget3->y > widget2->y + widget2->height, "Third widget should be below second widget with spacing");
    
    // All widgets should be at the same x position
    ASSERT_EQUAL(widget1->x, widget2->x, "All widgets should have same x position in vertical layout");
    ASSERT_EQUAL(widget2->x, widget3->x, "All widgets should have same x position in vertical layout");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_linear_layout_with_margins(void) {
    // Create container and layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 5);
    container_set_layout(container, layout);
    
    // Create child widgets with margins
    widget_t *widget1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Button 2", NULL);
    
    widget1->width = 10; widget1->height = 5;
    widget2->width = 10; widget2->height = 5;
    
    // Set margins on widgets
    layout_set_margin(widget1, 2, 3, 2, 4); // top, right, bottom, left
    layout_set_margin(widget2, 1, 2, 1, 3);
    
    // Add widgets to container
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Layout should account for margins in positioning
    ASSERT_TRUE(widget1->x >= 4, "First widget should be positioned considering left margin");
    ASSERT_TRUE(widget2->x > widget1->x + widget1->width + 3 + 3, "Second widget should account for first widget's right margin and its own left margin");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_linear_layout_empty_container(void) {
    // Test layout behavior with no children
    container_t *container = ahtui_create_div_container(0, 0, 50, 30);
    layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 5);
    container_set_layout(container, layout);
    
    // Should not crash with empty container
    if (layout->calculate) {
        layout->calculate(layout, container);
    }
    
    ASSERT_EQUAL(0, container->child_count, "Container should remain empty");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_linear_layout_single_child(void) {
    // Test layout behavior with single child
    container_t *container = ahtui_create_div_container(0, 0, 50, 30);
    layout_t *layout = layout_create_linear(DIRECTION_VERTICAL, 10);
    container_set_layout(container, layout);
    
    widget_t *single_widget = ahtui_create_label(0, 0, "Only Child");
    single_widget->width = 20; single_widget->height = 5;
    
    container_add_child(container, single_widget);
    
    // Single widget should be positioned at origin (accounting for margins)
    ASSERT_TRUE(single_widget->x >= 0, "Single widget x should be at or near origin");
    ASSERT_TRUE(single_widget->y >= 0, "Single widget y should be at or near origin");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_linear_layout_invisible_widgets(void) {
    // Test that invisible widgets are skipped in layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 5);
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Visible 1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Invisible", NULL);
    widget_t *widget3 = ahtui_create_button(0, 0, "Visible 2", NULL);
    
    widget1->width = 10; widget1->height = 5;
    widget2->width = 10; widget2->height = 5;
    widget3->width = 10; widget3->height = 5;
    
    // Make middle widget invisible
    widget2->visible = false;
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Widget3 should be positioned as if widget2 doesn't exist
    int expected_widget3_x = widget1->x + widget1->width + 5; // spacing
    ASSERT_TRUE(widget3->x <= expected_widget3_x + 5, "Invisible widget should not affect layout spacing");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_linear_layout_zero_spacing(void) {
    // Test layout with zero spacing
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 0);
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Button 2", NULL);
    
    widget1->width = 10; widget1->height = 5;
    widget2->width = 15; widget2->height = 5;
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Widgets should be adjacent with no gap
    ASSERT_TRUE(widget2->x <= widget1->x + widget1->width + 1, "Widgets should be adjacent with zero spacing");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_linear_layout_direction_change(void) {
    // Test changing layout direction
    container_t *container = ahtui_create_div_container(0, 0, 100, 100);
    
    // Start with horizontal layout
    layout_t *horizontal_layout = layout_create_linear(DIRECTION_HORIZONTAL, 5);
    container_set_layout(container, horizontal_layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Button 2", NULL);
    
    widget1->width = 10; widget1->height = 5;
    widget2->width = 10; widget2->height = 5;
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Store horizontal positions
    int horizontal_widget2_x = widget2->x;
    
    // Change to vertical layout
    layout_t *vertical_layout = layout_create_linear(DIRECTION_VERTICAL, 5);
    container_set_layout(container, vertical_layout);
    
    // Widgets should now be arranged vertically
    ASSERT_TRUE(widget2->y > widget1->y, "After changing to vertical layout, second widget should be below first");
    ASSERT_TRUE(widget2->x != horizontal_widget2_x, "Widget positions should change when layout direction changes");
    
    container_destroy(container);
    TEST_PASS();
}

int main() {
    test_case_t linear_layout_tests[] = {
        {"test_linear_layout_creation", test_linear_layout_creation},
        {"test_linear_layout_horizontal_positioning", test_linear_layout_horizontal_positioning},
        {"test_linear_layout_vertical_positioning", test_linear_layout_vertical_positioning},
        {"test_linear_layout_with_margins", test_linear_layout_with_margins},
        {"test_linear_layout_empty_container", test_linear_layout_empty_container},
        {"test_linear_layout_single_child", test_linear_layout_single_child},
        {"test_linear_layout_invisible_widgets", test_linear_layout_invisible_widgets},
        {"test_linear_layout_zero_spacing", test_linear_layout_zero_spacing},
        {"test_linear_layout_direction_change", test_linear_layout_direction_change}
    };
    
    run_test_suite("Linear Layout Tests", linear_layout_tests, 
                   sizeof(linear_layout_tests) / sizeof(linear_layout_tests[0]));
    
    return 0;
}
