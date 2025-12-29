#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include "../../include/container.h"
#include "../../include/layout.h"
#include <stdio.h>
#include <string.h>

bool test_grid_layout_creation(void) {
    layout_t *layout = layout_create_grid(3, 2, 5, 3);
    
    ASSERT_TRUE(layout != NULL, "Grid layout creation failed");
    ASSERT_EQUAL(LAYOUT_GRID, layout->type, "Grid layout type incorrect");
    ASSERT_TRUE(layout->data != NULL, "Grid layout data should not be NULL");
    ASSERT_TRUE(layout->calculate != NULL, "Grid layout calculate function should be set");
    
    layout_destroy(layout);
    TEST_PASS();
}

bool test_grid_layout_positioning(void) {
    // Create container and 3x2 grid layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_grid(3, 2, 2, 1); // 3 cols, 2 rows, 2 col spacing, 1 row spacing
    container_set_layout(container, layout);
    
    // Create 6 widgets to fill the grid
    widget_t *widgets[6];
    for (int i = 0; i < 6; i++) {
        char label[20];
        snprintf(label, sizeof(label), "Cell %d", i + 1);
        widgets[i] = ahtui_create_button(0, 0, label, NULL);
        widgets[i]->width = 15;
        widgets[i]->height = 8;
        container_add_child(container, widgets[i]);
    }
    
    // Check grid positioning (left-to-right, top-to-bottom)
    // Row 1: widgets[0], widgets[1], widgets[2]
    // Row 2: widgets[3], widgets[4], widgets[5]
    
    // First row should be at same y position
    ASSERT_EQUAL(widgets[0]->y, widgets[1]->y, "First row widgets should have same y position");
    ASSERT_EQUAL(widgets[1]->y, widgets[2]->y, "First row widgets should have same y position");
    
    // Second row should be below first row
    ASSERT_TRUE(widgets[3]->y > widgets[0]->y, "Second row should be below first row");
    ASSERT_EQUAL(widgets[3]->y, widgets[4]->y, "Second row widgets should have same y position");
    ASSERT_EQUAL(widgets[4]->y, widgets[5]->y, "Second row widgets should have same y position");
    
    // Columns should be spaced horizontally
    ASSERT_TRUE(widgets[1]->x > widgets[0]->x, "Second column should be to the right of first");
    ASSERT_TRUE(widgets[2]->x > widgets[1]->x, "Third column should be to the right of second");
    
    // Same column widgets should have same x position
    ASSERT_EQUAL(widgets[0]->x, widgets[3]->x, "Same column widgets should have same x position");
    ASSERT_EQUAL(widgets[1]->x, widgets[4]->x, "Same column widgets should have same x position");
    ASSERT_EQUAL(widgets[2]->x, widgets[5]->x, "Same column widgets should have same x position");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_spacing(void) {
    // Test grid with specific spacing values
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_grid(2, 2, 10, 5); // 2x2 grid, 10 col spacing, 5 row spacing
    container_set_layout(container, layout);
    
    // Create 4 widgets
    widget_t *widgets[4];
    for (int i = 0; i < 4; i++) {
        widgets[i] = ahtui_create_button(0, 0, "Button", NULL);
        widgets[i]->width = 20;
        widgets[i]->height = 10;
        container_add_child(container, widgets[i]);
    }
    
    // Check column spacing
    int expected_col2_x = widgets[0]->x + widgets[0]->width + 10;
    ASSERT_TRUE(widgets[1]->x >= expected_col2_x - 2 && widgets[1]->x <= expected_col2_x + 2, 
                "Column spacing should be approximately correct");
    
    // Check row spacing
    int expected_row2_y = widgets[0]->y + widgets[0]->height + 5;
    ASSERT_TRUE(widgets[2]->y >= expected_row2_y - 2 && widgets[2]->y <= expected_row2_y + 2, 
                "Row spacing should be approximately correct");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_partial_fill(void) {
    // Test grid with fewer widgets than cells
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_grid(3, 2, 2, 1); // 3x2 grid (6 cells)
    container_set_layout(container, layout);
    
    // Add only 4 widgets (partial fill)
    widget_t *widgets[4];
    for (int i = 0; i < 4; i++) {
        widgets[i] = ahtui_create_label(0, 0, "Item");
        widgets[i]->width = 15;
        widgets[i]->height = 8;
        container_add_child(container, widgets[i]);
    }
    
    // First 3 widgets should be in first row
    ASSERT_EQUAL(widgets[0]->y, widgets[1]->y, "First three widgets should be in same row");
    ASSERT_EQUAL(widgets[1]->y, widgets[2]->y, "First three widgets should be in same row");
    
    // Fourth widget should be in second row, first column
    ASSERT_TRUE(widgets[3]->y > widgets[0]->y, "Fourth widget should be in second row");
    ASSERT_EQUAL(widgets[0]->x, widgets[3]->x, "Fourth widget should be in first column");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_overflow(void) {
    // Test grid with more widgets than cells
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_grid(2, 2, 2, 1); // 2x2 grid (4 cells)
    container_set_layout(container, layout);
    
    // Add 6 widgets (more than grid cells)
    widget_t *widgets[6];
    for (int i = 0; i < 6; i++) {
        widgets[i] = ahtui_create_button(0, 0, "Btn", NULL);
        widgets[i]->width = 15;
        widgets[i]->height = 8;
        container_add_child(container, widgets[i]);
    }
    
    // First 4 widgets should fill the 2x2 grid
    // Additional widgets should continue in new rows
    ASSERT_TRUE(widgets[4]->y > widgets[2]->y, "Overflow widgets should create new rows");
    ASSERT_TRUE(widgets[5]->y >= widgets[4]->y, "Overflow widgets should be positioned in grid pattern");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_with_margins(void) {
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_grid(2, 2, 5, 3);
    container_set_layout(container, layout);
    
    // Create widgets with margins
    widget_t *widget1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *widget2 = ahtui_create_button(0, 0, "Button 2", NULL);
    
    widget1->width = 20; widget1->height = 10;
    widget2->width = 20; widget2->height = 10;
    
    // Set margins
    layout_set_margin(widget1, 2, 3, 2, 4); // top, right, bottom, left
    layout_set_margin(widget2, 1, 2, 1, 3);
    
    container_add_child(container, widget1);
    container_add_child(container, widget2);
    
    // Layout should account for margins
    ASSERT_TRUE(widget1->x >= 4, "Widget should be positioned considering left margin");
    ASSERT_TRUE(widget2->x > widget1->x, "Second widget should be in next grid cell");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_single_row(void) {
    // Test 1xN grid (single row, multiple columns)
    container_t *container = ahtui_create_div_container(0, 0, 200, 30);
    layout_t *layout = layout_create_grid(4, 1, 5, 0); // 4 columns, 1 row
    container_set_layout(container, layout);
    
    widget_t *widgets[4];
    for (int i = 0; i < 4; i++) {
        widgets[i] = ahtui_create_button(0, 0, "Btn", NULL);
        widgets[i]->width = 30;
        widgets[i]->height = 15;
        container_add_child(container, widgets[i]);
    }
    
    // All widgets should be in same row
    for (int i = 1; i < 4; i++) {
        ASSERT_EQUAL(widgets[0]->y, widgets[i]->y, "All widgets should be in same row");
    }
    
    // Widgets should be spaced horizontally
    for (int i = 1; i < 4; i++) {
        ASSERT_TRUE(widgets[i]->x > widgets[i-1]->x, "Widgets should be spaced horizontally");
    }
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_single_column(void) {
    // Test Nx1 grid (multiple rows, single column)
    container_t *container = ahtui_create_div_container(0, 0, 50, 200);
    layout_t *layout = layout_create_grid(1, 4, 0, 3); // 1 column, 4 rows
    container_set_layout(container, layout);
    
    widget_t *widgets[4];
    for (int i = 0; i < 4; i++) {
        widgets[i] = ahtui_create_label(0, 0, "Label");
        widgets[i]->width = 25;
        widgets[i]->height = 12;
        container_add_child(container, widgets[i]);
    }
    
    // All widgets should be in same column
    for (int i = 1; i < 4; i++) {
        ASSERT_EQUAL(widgets[0]->x, widgets[i]->x, "All widgets should be in same column");
    }
    
    // Widgets should be spaced vertically
    for (int i = 1; i < 4; i++) {
        ASSERT_TRUE(widgets[i]->y > widgets[i-1]->y, "Widgets should be spaced vertically");
    }
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_zero_spacing(void) {
    // Test grid with zero spacing
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_grid(2, 2, 0, 0); // No spacing
    container_set_layout(container, layout);
    
    widget_t *widgets[4];
    for (int i = 0; i < 4; i++) {
        widgets[i] = ahtui_create_button(0, 0, "Btn", NULL);
        widgets[i]->width = 20;
        widgets[i]->height = 15;
        container_add_child(container, widgets[i]);
    }
    
    // Widgets should be adjacent with no gaps
    ASSERT_TRUE(widgets[1]->x <= widgets[0]->x + widgets[0]->width + 1, 
                "Adjacent widgets should have minimal spacing");
    ASSERT_TRUE(widgets[2]->y <= widgets[0]->y + widgets[0]->height + 1, 
                "Vertically adjacent widgets should have minimal spacing");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_grid_layout_invisible_widgets(void) {
    // Test that invisible widgets are skipped but maintain grid structure
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_grid(3, 2, 2, 1);
    container_set_layout(container, layout);
    
    widget_t *widgets[6];
    for (int i = 0; i < 6; i++) {
        widgets[i] = ahtui_create_button(0, 0, "Btn", NULL);
        widgets[i]->width = 15;
        widgets[i]->height = 8;
        container_add_child(container, widgets[i]);
    }
    
    // Make middle widget invisible
    widgets[1]->visible = false;
    
    // Recalculate layout
    if (layout->calculate) {
        layout->calculate(layout, container);
    }
    
    // Visible widgets should still maintain grid positions
    ASSERT_TRUE(widgets[2]->x > widgets[0]->x, "Grid structure should be maintained despite invisible widget");
    
    container_destroy(container);
    TEST_PASS();
}

int main() {
    test_case_t grid_layout_tests[] = {
        {"test_grid_layout_creation", test_grid_layout_creation},
        {"test_grid_layout_positioning", test_grid_layout_positioning},
        {"test_grid_layout_spacing", test_grid_layout_spacing},
        {"test_grid_layout_partial_fill", test_grid_layout_partial_fill},
        {"test_grid_layout_overflow", test_grid_layout_overflow},
        {"test_grid_layout_with_margins", test_grid_layout_with_margins},
        {"test_grid_layout_single_row", test_grid_layout_single_row},
        {"test_grid_layout_single_column", test_grid_layout_single_column},
        {"test_grid_layout_zero_spacing", test_grid_layout_zero_spacing},
        {"test_grid_layout_invisible_widgets", test_grid_layout_invisible_widgets}
    };
    
    run_test_suite("Grid Layout Tests", grid_layout_tests, 
                   sizeof(grid_layout_tests) / sizeof(grid_layout_tests[0]));
    
    return 0;
}
