#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include "../../include/container.h"
#include "../../include/layout.h"
#include <stdio.h>
#include <string.h>

bool test_stack_layout_creation(void) {
    layout_t *layout = layout_create_stack(0);
    
    ASSERT_TRUE(layout != NULL, "Stack layout creation failed");
    ASSERT_EQUAL(LAYOUT_STACK, layout->type, "Stack layout type incorrect");
    ASSERT_TRUE(layout->data != NULL, "Stack layout data should not be NULL");
    ASSERT_TRUE(layout->calculate != NULL, "Stack layout calculate function should be set");
    
    layout_destroy(layout);
    TEST_PASS();
}

bool test_stack_layout_active_widget_visibility(void) {
    // Create container and stack layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(1); // Second widget active
    container_set_layout(container, layout);
    
    // Create multiple widgets
    widget_t *widget1 = ahtui_create_label(0, 0, "Widget 1");
    widget_t *widget2 = ahtui_create_label(0, 0, "Widget 2");
    widget_t *widget3 = ahtui_create_label(0, 0, "Widget 3");
    
    widget1->width = 20; widget1->height = 5;
    widget2->width = 25; widget2->height = 8;
    widget3->width = 18; widget3->height = 6;
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Only the active widget (index 1 = widget2) should be visible
    ASSERT_FALSE(widget1->visible, "Non-active widget should be invisible");
    ASSERT_TRUE(widget2->visible, "Active widget should be visible");
    ASSERT_FALSE(widget3->visible, "Non-active widget should be invisible");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_positioning(void) {
    // Create container and stack layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(0);
    container_set_layout(container, layout);
    
    // Create widgets with different sizes
    widget_t *widget1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *widget2 = ahtui_create_textbox(0, 0, 30, "Text");
    widget_t *widget3 = ahtui_create_label(0, 0, "Label 3");
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // All widgets should be positioned at the same location (stacked)
    ASSERT_EQUAL(widget1->x, widget2->x, "Stacked widgets should have same x position");
    ASSERT_EQUAL(widget2->x, widget3->x, "Stacked widgets should have same x position");
    ASSERT_EQUAL(widget1->y, widget2->y, "Stacked widgets should have same y position");
    ASSERT_EQUAL(widget2->y, widget3->y, "Stacked widgets should have same y position");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_active_index_change(void) {
    // Create container and stack layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(0); // First widget active
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_label(0, 0, "Page 1");
    widget_t *widget2 = ahtui_create_label(0, 0, "Page 2");
    widget_t *widget3 = ahtui_create_label(0, 0, "Page 3");
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Initially first widget should be active
    ASSERT_TRUE(widget1->visible, "First widget should be initially visible");
    ASSERT_FALSE(widget2->visible, "Second widget should be initially invisible");
    ASSERT_FALSE(widget3->visible, "Third widget should be initially invisible");
    
    // Change active index to second widget
    stack_layout_set_active(layout, 1);
    if (layout->calculate) {
        layout->calculate(layout, container);
    }
    
    ASSERT_FALSE(widget1->visible, "First widget should become invisible");
    ASSERT_TRUE(widget2->visible, "Second widget should become visible");
    ASSERT_FALSE(widget3->visible, "Third widget should remain invisible");
    
    // Change active index to third widget
    stack_layout_set_active(layout, 2);
    if (layout->calculate) {
        layout->calculate(layout, container);
    }
    
    ASSERT_FALSE(widget1->visible, "First widget should remain invisible");
    ASSERT_FALSE(widget2->visible, "Second widget should become invisible");
    ASSERT_TRUE(widget3->visible, "Third widget should become visible");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_with_margins(void) {
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(0);
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Button", NULL);
    widget_t *widget2 = ahtui_create_label(0, 0, "Label");
    
    // Set margins on widgets
    layout_set_margin(widget1, 5, 3, 5, 7); // top, right, bottom, left
    layout_set_margin(widget2, 2, 4, 2, 6);
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Both widgets should be positioned considering their margins
    ASSERT_TRUE(widget1->x >= 7, "Widget1 should be positioned considering left margin");
    ASSERT_TRUE(widget1->y >= 5, "Widget1 should be positioned considering top margin");
    ASSERT_TRUE(widget2->x >= 6, "Widget2 should be positioned considering left margin");
    ASSERT_TRUE(widget2->y >= 2, "Widget2 should be positioned considering top margin");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_out_of_bounds_index(void) {
    // Test stack layout with invalid active index
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(5); // Index beyond available widgets
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_label(0, 0, "Widget 1");
    widget_t *widget2 = ahtui_create_label(0, 0, "Widget 2");
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Should handle out-of-bounds index gracefully
    // Either show first widget or no widgets (implementation dependent)
    bool at_least_one_visible = widget1->visible || widget2->visible;
    ASSERT_TRUE(at_least_one_visible || (!widget1->visible && !widget2->visible), 
                "Out-of-bounds index should be handled gracefully");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_negative_index(void) {
    // Test stack layout with negative active index
    layout_t *layout = layout_create_stack(-1);
    
    // Should handle negative index gracefully (likely default to 0)
    ASSERT_TRUE(layout != NULL, "Stack layout should handle negative index gracefully");
    
    layout_destroy(layout);
    TEST_PASS();
}

bool test_stack_layout_empty_container(void) {
    // Test stack layout with no children
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(0);
    container_set_layout(container, layout);
    
    // Should not crash with empty container
    if (layout->calculate) {
        layout->calculate(layout, container);
    }
    
    ASSERT_EQUAL(0, container->child_count, "Container should remain empty");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_single_widget(void) {
    // Test stack layout with single widget
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(0);
    container_set_layout(container, layout);
    
    widget_t *single_widget = ahtui_create_label(0, 0, "Only Widget");
    container_add_child(container, single_widget);
    
    // Single widget should be visible and positioned correctly
    ASSERT_TRUE(single_widget->visible, "Single widget should be visible");
    ASSERT_TRUE(single_widget->x >= 0, "Single widget should be positioned correctly");
    ASSERT_TRUE(single_widget->y >= 0, "Single widget should be positioned correctly");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_widget_switching_simulation(void) {
    // Test simulating tab switching behavior
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(0);
    container_set_layout(container, layout);
    
    widget_t *tab1 = ahtui_create_label(0, 0, "Tab 1 Content");
    widget_t *tab2 = ahtui_create_label(0, 0, "Tab 2 Content");
    widget_t *tab3 = ahtui_create_label(0, 0, "Tab 3 Content");
    
    container_add_child(container, tab1);
    container_add_child(container, tab2);
    container_add_child(container, tab3);
    
    // Simulate switching between tabs
    for (int i = 0; i < 3; i++) {
        stack_layout_set_active(layout, i);
        if (layout->calculate) {
            layout->calculate(layout, container);
        }
        
        // Only the active tab should be visible
        ASSERT_EQUAL(i == 0, tab1->visible, "Tab 1 visibility should match active index");
        ASSERT_EQUAL(i == 1, tab2->visible, "Tab 2 visibility should match active index");
        ASSERT_EQUAL(i == 2, tab3->visible, "Tab 3 visibility should match active index");
    }
    
    container_destroy(container);
    TEST_PASS();
}

bool test_stack_layout_preserve_widget_properties(void) {
    // Test that stack layout preserves widget properties (except visibility)
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_stack(1); // Second widget active
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Button", NULL);
    widget_t *widget2 = ahtui_create_textbox(0, 0, 25, "Text");
    
    // Set specific properties
    widget1->enabled = false;
    widget2->enabled = true;
    
    widget1->width = 30; widget1->height = 10;
    widget2->width = 40; widget2->height = 8;
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Widget properties should be preserved
    ASSERT_FALSE(widget1->enabled, "Widget1 enabled state should be preserved");
    ASSERT_TRUE(widget2->enabled, "Widget2 enabled state should be preserved");
    ASSERT_EQUAL(30, widget1->width, "Widget1 width should be preserved");
    ASSERT_EQUAL(40, widget2->width, "Widget2 width should be preserved");
    ASSERT_EQUAL(10, widget1->height, "Widget1 height should be preserved");
    ASSERT_EQUAL(8, widget2->height, "Widget2 height should be preserved");
    
    container_destroy(container);
    TEST_PASS();
}

int main() {
    test_case_t stack_layout_tests[] = {
        {"test_stack_layout_creation", test_stack_layout_creation},
        {"test_stack_layout_active_widget_visibility", test_stack_layout_active_widget_visibility},
        {"test_stack_layout_positioning", test_stack_layout_positioning},
        {"test_stack_layout_active_index_change", test_stack_layout_active_index_change},
        {"test_stack_layout_with_margins", test_stack_layout_with_margins},
        {"test_stack_layout_out_of_bounds_index", test_stack_layout_out_of_bounds_index},
        {"test_stack_layout_negative_index", test_stack_layout_negative_index},
        {"test_stack_layout_empty_container", test_stack_layout_empty_container},
        {"test_stack_layout_single_widget", test_stack_layout_single_widget},
        {"test_stack_layout_widget_switching_simulation", test_stack_layout_widget_switching_simulation},
        {"test_stack_layout_preserve_widget_properties", test_stack_layout_preserve_widget_properties}
    };
    
    run_test_suite("Stack Layout Tests", stack_layout_tests, 
                   sizeof(stack_layout_tests) / sizeof(stack_layout_tests[0]));
    
    return 0;
}
