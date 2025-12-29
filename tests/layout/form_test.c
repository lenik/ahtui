#include "../../include/testing.h"
#include "../../include/ahtui.h"
#include "../../include/container.h"
#include "../../include/layout.h"
#include <stdio.h>
#include <string.h>

bool test_form_layout_creation(void) {
    layout_t *layout = layout_create_form(15, 3, 2);
    
    ASSERT_TRUE(layout != NULL, "Form layout creation failed");
    ASSERT_EQUAL(LAYOUT_FORM, layout->type, "Form layout type incorrect");
    ASSERT_TRUE(layout->data != NULL, "Form layout data should not be NULL");
    ASSERT_TRUE(layout->calculate != NULL, "Form layout calculate function should be set");
    
    layout_destroy(layout);
    TEST_PASS();
}

bool test_form_layout_label_field_pairs(void) {
    // Create container and form layout
    container_t *container = ahtui_create_div_container(0, 0, 100, 80);
    layout_t *layout = layout_create_form(12, 2, 1); // 12 label width, 2 field spacing, 1 row spacing
    container_set_layout(container, layout);
    
    // Create label-field pairs
    widget_t *name_label = ahtui_create_label(0, 0, "Name:");
    widget_t *name_field = ahtui_create_textbox(0, 0, 20, "");
    widget_t *email_label = ahtui_create_label(0, 0, "Email:");
    widget_t *email_field = ahtui_create_textbox(0, 0, 25, "");
    widget_t *phone_label = ahtui_create_label(0, 0, "Phone:");
    widget_t *phone_field = ahtui_create_textbox(0, 0, 15, "");
    
    // Add widgets in alternating label-field pattern
    container_add_child(container, name_label);
    container_add_child(container, name_field);
    container_add_child(container, email_label);
    container_add_child(container, email_field);
    container_add_child(container, phone_label);
    container_add_child(container, phone_field);
    
    // Check label positioning (should be in label column)
    ASSERT_TRUE(name_label->x < 12, "Name label should be in label column");
    ASSERT_TRUE(email_label->x < 12, "Email label should be in label column");
    ASSERT_TRUE(phone_label->x < 12, "Phone label should be in label column");
    
    // Check field positioning (should be after label width + spacing)
    int expected_field_x = 12 + 2; // label_width + field_spacing
    ASSERT_TRUE(name_field->x >= expected_field_x - 1, "Name field should be positioned after label area");
    ASSERT_TRUE(email_field->x >= expected_field_x - 1, "Email field should be positioned after label area");
    ASSERT_TRUE(phone_field->x >= expected_field_x - 1, "Phone field should be positioned after label area");
    
    // Check that label-field pairs are on same row
    ASSERT_EQUAL(name_label->y, name_field->y, "Label and field should be on same row");
    ASSERT_EQUAL(email_label->y, email_field->y, "Label and field should be on same row");
    ASSERT_EQUAL(phone_label->y, phone_field->y, "Label and field should be on same row");
    
    // Check row spacing
    ASSERT_TRUE(email_label->y > name_label->y, "Second row should be below first");
    ASSERT_TRUE(phone_label->y > email_label->y, "Third row should be below second");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_form_layout_different_label_widths(void) {
    // Test form layout with different label width settings
    container_t *container1 = ahtui_create_div_container(0, 0, 100, 40);
    layout_t *layout1 = layout_create_form(8, 1, 1); // Narrow label width
    container_set_layout(container1, layout1);
    
    widget_t *label1 = ahtui_create_label(0, 0, "Short:");
    widget_t *field1 = ahtui_create_textbox(0, 0, 20, "");
    
    container_add_child(container1, label1);
    container_add_child(container1, field1);
    
    int narrow_field_x = field1->x;
    
    container_destroy(container1);
    
    // Test with wider label width
    container_t *container2 = ahtui_create_div_container(0, 0, 100, 40);
    layout_t *layout2 = layout_create_form(20, 1, 1); // Wide label width
    container_set_layout(container2, layout2);
    
    widget_t *label2 = ahtui_create_label(0, 0, "Short:");
    widget_t *field2 = ahtui_create_textbox(0, 0, 20, "");
    
    container_add_child(container2, label2);
    container_add_child(container2, field2);
    
    // Field should be positioned further right with wider label area
    ASSERT_TRUE(field2->x > narrow_field_x, "Field should be positioned further right with wider label area");
    
    container_destroy(container2);
    TEST_PASS();
}

bool test_form_layout_spacing_variations(void) {
    // Test different spacing values
    container_t *container = ahtui_create_div_container(0, 0, 100, 80);
    layout_t *layout = layout_create_form(10, 5, 3); // 5 field spacing, 3 row spacing
    container_set_layout(container, layout);
    
    widget_t *label1 = ahtui_create_label(0, 0, "Field1:");
    widget_t *field1 = ahtui_create_textbox(0, 0, 15, "");
    widget_t *label2 = ahtui_create_label(0, 0, "Field2:");
    widget_t *field2 = ahtui_create_textbox(0, 0, 15, "");
    
    container_add_child(container, label1);
    container_add_child(container, field1);
    container_add_child(container, label2);
    container_add_child(container, field2);
    
    // Check field spacing
    int expected_field_x = 10 + 5; // label_width + field_spacing
    ASSERT_TRUE(field1->x >= expected_field_x - 1 && field1->x <= expected_field_x + 1, 
                "Field spacing should be approximately correct");
    
    // Check row spacing
    int row_gap = label2->y - label1->y;
    ASSERT_TRUE(row_gap >= 3, "Row spacing should be at least the specified value");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_form_layout_with_margins(void) {
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_form(12, 2, 1);
    container_set_layout(container, layout);
    
    widget_t *label = ahtui_create_label(0, 0, "Name:");
    widget_t *field = ahtui_create_textbox(0, 0, 20, "");
    
    // Set margins on widgets
    layout_set_margin(label, 1, 2, 1, 3); // top, right, bottom, left
    layout_set_margin(field, 2, 1, 2, 1);
    
    container_add_child(container, label);
    container_add_child(container, field);
    
    // Layout should account for margins
    ASSERT_TRUE(label->x >= 3, "Label should be positioned considering left margin");
    ASSERT_TRUE(field->y >= 2, "Field should be positioned considering top margin");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_form_layout_odd_number_widgets(void) {
    // Test form layout with odd number of widgets (unmatched label/field)
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_form(10, 2, 1);
    container_set_layout(container, layout);
    
    widget_t *label1 = ahtui_create_label(0, 0, "Field1:");
    widget_t *field1 = ahtui_create_textbox(0, 0, 15, "");
    widget_t *label2 = ahtui_create_label(0, 0, "Field2:");
    widget_t *field2 = ahtui_create_textbox(0, 0, 15, "");
    widget_t *orphan_label = ahtui_create_label(0, 0, "Orphan:");
    
    container_add_child(container, label1);
    container_add_child(container, field1);
    container_add_child(container, label2);
    container_add_child(container, field2);
    container_add_child(container, orphan_label);
    
    // Orphan label should still be positioned in label column
    ASSERT_TRUE(orphan_label->x < 10, "Orphan label should be in label column");
    ASSERT_TRUE(orphan_label->y > label2->y, "Orphan label should be in next row");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_form_layout_empty_labels(void) {
    // Test form layout with empty labels (spacer rows)
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_form(10, 2, 1);
    container_set_layout(container, layout);
    
    widget_t *label1 = ahtui_create_label(0, 0, "Name:");
    widget_t *field1 = ahtui_create_textbox(0, 0, 15, "");
    widget_t *empty_label = ahtui_create_label(0, 0, "");
    widget_t *spacer_field = ahtui_create_label(0, 0, "--- Separator ---");
    widget_t *label2 = ahtui_create_label(0, 0, "Email:");
    widget_t *field2 = ahtui_create_textbox(0, 0, 20, "");
    
    container_add_child(container, label1);
    container_add_child(container, field1);
    container_add_child(container, empty_label);
    container_add_child(container, spacer_field);
    container_add_child(container, label2);
    container_add_child(container, field2);
    
    // Empty label should still be positioned correctly
    ASSERT_TRUE(empty_label->x < 10, "Empty label should be in label column");
    ASSERT_TRUE(spacer_field->x >= 12, "Spacer field should be in field column");
    ASSERT_TRUE(label2->y > empty_label->y, "Subsequent widgets should be positioned correctly");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_form_layout_single_pair(void) {
    // Test form layout with single label-field pair
    container_t *container = ahtui_create_div_container(0, 0, 50, 30);
    layout_t *layout = layout_create_form(8, 2, 1);
    container_set_layout(container, layout);
    
    widget_t *label = ahtui_create_label(0, 0, "Input:");
    widget_t *field = ahtui_create_textbox(0, 0, 15, "");
    
    container_add_child(container, label);
    container_add_child(container, field);
    
    // Single pair should be positioned correctly
    ASSERT_TRUE(label->x < 8, "Label should be in label column");
    ASSERT_TRUE(field->x >= 10, "Field should be in field column");
    ASSERT_EQUAL(label->y, field->y, "Label and field should be on same row");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_form_layout_zero_spacing(void) {
    // Test form layout with zero spacing
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_form(10, 0, 0); // No spacing
    container_set_layout(container, layout);
    
    widget_t *label1 = ahtui_create_label(0, 0, "Field1:");
    widget_t *field1 = ahtui_create_textbox(0, 0, 15, "");
    widget_t *label2 = ahtui_create_label(0, 0, "Field2:");
    widget_t *field2 = ahtui_create_textbox(0, 0, 15, "");
    
    container_add_child(container, label1);
    container_add_child(container, field1);
    container_add_child(container, label2);
    container_add_child(container, field2);
    
    // Field should be immediately after label area (no field spacing)
    ASSERT_TRUE(field1->x <= 10 + 1, "Field should be immediately after label area");
    
    // Rows should be adjacent (no row spacing)
    ASSERT_TRUE(label2->y <= label1->y + 2, "Rows should be adjacent with zero spacing");
    
    container_destroy(container);
    TEST_PASS();
}

bool test_form_layout_invisible_widgets(void) {
    // Test that invisible widgets are skipped but form structure is maintained
    container_t *container = ahtui_create_div_container(0, 0, 100, 60);
    layout_t *layout = layout_create_form(10, 2, 1);
    container_set_layout(container, layout);
    
    widget_t *label1 = ahtui_create_label(0, 0, "Field1:");
    widget_t *field1 = ahtui_create_textbox(0, 0, 15, "");
    widget_t *label2 = ahtui_create_label(0, 0, "Hidden:");
    widget_t *field2 = ahtui_create_textbox(0, 0, 15, "");
    widget_t *label3 = ahtui_create_label(0, 0, "Field3:");
    widget_t *field3 = ahtui_create_textbox(0, 0, 15, "");
    
    // Make middle pair invisible
    label2->visible = false;
    field2->visible = false;
    
    container_add_child(container, label1);
    container_add_child(container, field1);
    container_add_child(container, label2);
    container_add_child(container, field2);
    container_add_child(container, label3);
    container_add_child(container, field3);
    
    // Third pair should be positioned as if second pair doesn't exist
    ASSERT_TRUE(label3->y < label1->y + 10, "Invisible widgets should not create large gaps");
    ASSERT_TRUE(label3->x < 10, "Form structure should be maintained");
    ASSERT_TRUE(field3->x >= 12, "Form structure should be maintained");
    
    container_destroy(container);
    TEST_PASS();
}

int main() {
    test_case_t form_layout_tests[] = {
        {"test_form_layout_creation", test_form_layout_creation},
        {"test_form_layout_label_field_pairs", test_form_layout_label_field_pairs},
        {"test_form_layout_different_label_widths", test_form_layout_different_label_widths},
        {"test_form_layout_spacing_variations", test_form_layout_spacing_variations},
        {"test_form_layout_with_margins", test_form_layout_with_margins},
        {"test_form_layout_odd_number_widgets", test_form_layout_odd_number_widgets},
        {"test_form_layout_empty_labels", test_form_layout_empty_labels},
        {"test_form_layout_single_pair", test_form_layout_single_pair},
        {"test_form_layout_zero_spacing", test_form_layout_zero_spacing},
        {"test_form_layout_invisible_widgets", test_form_layout_invisible_widgets}
    };
    
    run_test_suite("Form Layout Tests", form_layout_tests, 
                   sizeof(form_layout_tests) / sizeof(form_layout_tests[0]));
    
    return 0;
}
