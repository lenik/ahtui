#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include "../../include/container.h"
#include "../../include/layout.h"
#include <stdio.h>
#include <string.h>

bool test_flex_layout_creation(void) {
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    
    ASSERT_TRUE(layout != NULL, "Flex layout creation failed");
    ASSERT_EQUAL(LAYOUT_FLEX, layout->type, "Flex layout type incorrect");
    ASSERT_TRUE(layout->data != NULL, "Flex layout data should not be NULL");
    ASSERT_TRUE(layout->calculate != NULL, "Flex layout calculate function should be set");
    
    layout_destroy(layout);
    TEST_PASS();
}

bool test_flex_layout_horizontal_distribution(void) {
    // Create container and horizontal flex layout
    container_t *container = ahtui_create_div_container(0, 0, 120, 50);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    // Create widgets with different flex properties
    widget_t *fixed_widget = ahtui_create_button(0, 0, "Fixed", NULL);
    widget_t *flex_widget1 = ahtui_create_button(0, 0, "Flex1", NULL);
    widget_t *flex_widget2 = ahtui_create_button(0, 0, "Flex2", NULL);
    
    // Set initial sizes
    fixed_widget->width = 20; fixed_widget->height = 10;
    flex_widget1->width = 10; flex_widget1->height = 10;
    flex_widget2->width = 10; flex_widget2->height = 10;
    
    // Set flex properties
    layout_set_flex(fixed_widget, 0, 0, -1);    // Fixed size, no grow/shrink
    layout_set_flex(flex_widget1, 1, 1, -1);    // Flexible, grow factor 1
    layout_set_flex(flex_widget2, 2, 1, -1);    // Flexible, grow factor 2
    
    container_add_child(container, fixed_widget);
    container_add_child(container, flex_widget1);
    container_add_child(container, flex_widget2);
    
    // Fixed widget should maintain its size
    ASSERT_EQUAL(20, fixed_widget->width, "Fixed widget should maintain its width");
    
    // Flex widgets should grow to fill available space
    ASSERT_TRUE(flex_widget1->width > 10, "Flex widget 1 should grow beyond initial size");
    ASSERT_TRUE(flex_widget2->width > 10, "Flex widget 2 should grow beyond initial size");
    
    // Widget with higher grow factor should be larger
    ASSERT_TRUE(flex_widget2->width > flex_widget1->width, "Widget with higher grow factor should be larger");
    
    // All widgets should be positioned horizontally
    ASSERT_TRUE(flex_widget1->x > fixed_widget->x, "Flex widget 1 should be positioned after fixed widget");
    ASSERT_TRUE(flex_widget2->x > flex_widget1->x, "Flex widget 2 should be positioned after flex widget 1");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_vertical_distribution(void) {
    // Create container and vertical flex layout
    container_t *container = ahtui_create_div_container(0, 0, 50, 120);
    layout_t *layout = layout_create_flex(DIRECTION_VERTICAL, false);
    container_set_layout(container, layout);
    
    // Create widgets with different flex properties
    widget_t *header = ahtui_create_label(0, 0, "Header");
    widget_t *content = ahtui_create_textbox(0, 0, 40, "Content");
    widget_t *footer = ahtui_create_label(0, 0, "Footer");
    
    // Set initial sizes
    header->width = 40; header->height = 5;
    content->width = 40; content->height = 20;
    footer->width = 40; footer->height = 5;
    
    // Set flex properties
    layout_set_flex(header, 0, 0, -1);     // Fixed size header
    layout_set_flex(content, 1, 1, -1);    // Flexible content area
    layout_set_flex(footer, 0, 0, -1);     // Fixed size footer
    
    container_add_child(container, header);
    container_add_child(container, content);
    container_add_child(container, footer);
    
    // Header and footer should maintain their heights
    ASSERT_EQUAL(5, header->height, "Header should maintain its height");
    ASSERT_EQUAL(5, footer->height, "Footer should maintain its height");
    
    // Content should grow to fill available space
    ASSERT_TRUE(content->height > 20, "Content should grow beyond initial height");
    
    // Widgets should be positioned vertically
    ASSERT_TRUE(content->y > header->y, "Content should be positioned below header");
    ASSERT_TRUE(footer->y > content->y, "Footer should be positioned below content");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_with_margins(void) {
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Button1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Button2", NULL);
    
    widget1->width = 20; widget1->height = 10;
    widget2->width = 20; widget2->height = 10;
    
    // Set margins and flex properties
    layout_set_margin(widget1, 2, 5, 2, 3); // top, right, bottom, left
    layout_set_margin(widget2, 1, 2, 1, 4);
    layout_set_flex(widget1, 1, 1, -1);
    layout_set_flex(widget2, 1, 1, -1);
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Layout should account for margins in positioning and sizing
    ASSERT_TRUE(widget1->x >= 3, "Widget1 should be positioned considering left margin");
    ASSERT_TRUE(widget2->x > widget1->x + widget1->width + 5, "Widget2 should account for widget1's right margin");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_flex_basis(void) {
    // Test flex layout with specific flex basis values
    container_t *container = ahtui_create_div_container(0, 0, 150, 50);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Widget1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Widget2", NULL);
    widget_t *widget3 = ahtui_create_button(0, 0, "Widget3", NULL);
    
    // Set flex basis (initial size before growing/shrinking)
    layout_set_flex(widget1, 0, 0, 30);  // Fixed at 30 units
    layout_set_flex(widget2, 1, 1, 40);  // Start at 40, can grow/shrink
    layout_set_flex(widget3, 2, 1, 20);  // Start at 20, can grow/shrink more
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Widget1 should be close to its flex basis (no grow/shrink)
    ASSERT_TRUE(widget1->width >= 28 && widget1->width <= 32, "Widget1 should be close to flex basis");
    
    // Widget2 and Widget3 should be adjusted from their basis
    ASSERT_TRUE(widget2->width != 40 || widget3->width != 20, "Flexible widgets should be adjusted from basis");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_shrink_behavior(void) {
    // Test flex shrink when container is too small
    container_t *container = ahtui_create_div_container(0, 0, 60, 50); // Small container
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Large1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Large2", NULL);
    widget_t *widget3 = ahtui_create_button(0, 0, "Large3", NULL);
    
    // Set large initial sizes that exceed container width
    widget1->width = 30; widget1->height = 10;
    widget2->width = 30; widget2->height = 10;
    widget3->width = 30; widget3->height = 10;
    
    // Set different shrink factors
    layout_set_flex(widget1, 0, 0, -1);  // Cannot shrink
    layout_set_flex(widget2, 0, 1, -1);  // Can shrink normally
    layout_set_flex(widget3, 0, 2, -1);  // Shrinks more readily
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Widget1 should maintain its size (no shrink)
    ASSERT_EQUAL(30, widget1->width, "Non-shrinking widget should maintain size");
    
    // Widget2 and Widget3 should shrink to fit
    ASSERT_TRUE(widget2->width < 30, "Shrinkable widget should be smaller than initial");
    ASSERT_TRUE(widget3->width < 30, "Shrinkable widget should be smaller than initial");
    
    // Widget3 should shrink more than Widget2 (higher shrink factor)
    ASSERT_TRUE(widget3->width <= widget2->width, "Widget with higher shrink factor should be smaller or equal");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_wrap_behavior(void) {
    // Test flex layout with wrapping enabled
    container_t *container = ahtui_create_div_container(0, 0, 80, 100);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, true); // Enable wrapping
    container_set_layout(container, layout);
    
    // Create widgets that exceed container width
    widget_t *widgets[5];
    for (int i = 0; i < 5; i++) {
        widgets[i] = ahtui_create_button(0, 0, "Button", NULL);
        widgets[i]->width = 25; // 5 * 25 = 125 > 80 (container width)
        widgets[i]->height = 15;
        layout_set_flex(widgets[i], 0, 0, -1); // Fixed size
        container_add_child(container, widgets[i]);
    }
    
    // With wrapping, some widgets should be on different rows
    bool has_wrapped = false;
    for (int i = 1; i < 5; i++) {
        if (widgets[i]->y > widgets[0]->y) {
            has_wrapped = true;
            break;
        }
    }
    
    ASSERT_TRUE(has_wrapped, "Flex layout with wrap should place some widgets on new rows");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_empty_container(void) {
    // Test flex layout with no children
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    // Should not crash with empty container
    if (layout->calculate) {
        layout->calculate(layout, container);
    }
    
    ASSERT_EQUAL(0, container->child_count, "Container should remain empty");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_single_widget(void) {
    // Test flex layout with single widget
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    widget_t *single_widget = ahtui_create_button(0, 0, "Only Widget", NULL);
    single_widget->width = 30; single_widget->height = 15;
    layout_set_flex(single_widget, 1, 1, -1); // Flexible
    
    container_add_child(container, single_widget);
    
    // Single flexible widget should grow to fill available space
    ASSERT_TRUE(single_widget->width >= 30, "Single flexible widget should grow");
    ASSERT_TRUE(single_widget->x >= 0, "Single widget should be positioned correctly");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_mixed_fixed_flexible(void) {
    // Test mix of fixed and flexible widgets
    container_t *container = ahtui_create_div_container(0, 0, 120, 50);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    widget_t *fixed1 = ahtui_create_button(0, 0, "Fixed1", NULL);
    widget_t *flexible = ahtui_create_textbox(0, 0, 20, "Flex");
    widget_t *fixed2 = ahtui_create_button(0, 0, "Fixed2", NULL);
    
    fixed1->width = 25; fixed1->height = 10;
    flexible->width = 20; flexible->height = 10;
    fixed2->width = 25; fixed2->height = 10;
    
    // Set flex properties
    layout_set_flex(fixed1, 0, 0, -1);     // Fixed
    layout_set_flex(flexible, 1, 1, -1);   // Flexible
    layout_set_flex(fixed2, 0, 0, -1);     // Fixed
    
    container_add_child(container, fixed1);
    container_add_child(container, flexible);
    container_add_child(container, fixed2);
    
    // Fixed widgets should maintain their sizes
    ASSERT_EQUAL(25, fixed1->width, "First fixed widget should maintain width");
    ASSERT_EQUAL(25, fixed2->width, "Second fixed widget should maintain width");
    
    // Flexible widget should grow to fill remaining space
    int expected_flexible_width = 120 - 25 - 25; // Remaining space
    ASSERT_TRUE(flexible->width >= expected_flexible_width - 5, "Flexible widget should fill remaining space");
    
    // Widgets should be positioned in order
    ASSERT_TRUE(flexible->x > fixed1->x, "Flexible widget should be after first fixed widget");
    ASSERT_TRUE(fixed2->x > flexible->x, "Second fixed widget should be after flexible widget");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_flex_layout_invisible_widgets(void) {
    // Test that invisible widgets are excluded from flex calculations
    container_t *container = ahtui_create_div_container(0, 0, 100, 50);
    layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(container, layout);
    
    widget_t *widget1 = ahtui_create_button(0, 0, "Visible1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Invisible", NULL);
    widget_t *widget3 = ahtui_create_button(0, 0, "Visible2", NULL);
    
    widget1->width = 20; widget1->height = 10;
    widget2->width = 20; widget2->height = 10;
    widget3->width = 20; widget3->height = 10;
    
    // Make middle widget invisible
    widget2->visible = false;
    
    layout_set_flex(widget1, 1, 1, -1);
    layout_set_flex(widget2, 1, 1, -1);
    layout_set_flex(widget3, 1, 1, -1);
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    container_add_child(container, widget3);
    
    // Visible widgets should share the space as if invisible widget doesn't exist
    ASSERT_TRUE(widget3->x < widget1->x + widget1->width + widget2->width, 
                "Invisible widget should not affect layout spacing");
    
    container_destroy(container);
    TEST_PASS();
}

int main() {
    test_case_t flex_layout_tests[] = {
        {"test_flex_layout_creation", test_flex_layout_creation},
        {"test_flex_layout_horizontal_distribution", test_flex_layout_horizontal_distribution},
        {"test_flex_layout_vertical_distribution", test_flex_layout_vertical_distribution},
        {"test_flex_layout_with_margins", test_flex_layout_with_margins},
        {"test_flex_layout_flex_basis", test_flex_layout_flex_basis},
        {"test_flex_layout_shrink_behavior", test_flex_layout_shrink_behavior},
        {"test_flex_layout_wrap_behavior", test_flex_layout_wrap_behavior},
        {"test_flex_layout_empty_container", test_flex_layout_empty_container},
        {"test_flex_layout_single_widget", test_flex_layout_single_widget},
        {"test_flex_layout_mixed_fixed_flexible", test_flex_layout_mixed_fixed_flexible},
        {"test_flex_layout_invisible_widgets", test_flex_layout_invisible_widgets}
    };
    
    run_test_suite("Flex Layout Tests", flex_layout_tests, 
                   sizeof(flex_layout_tests) / sizeof(flex_layout_tests[0]));
    
    return 0;
}
