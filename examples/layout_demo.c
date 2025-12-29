#include "../include/ahtui.h"
#include <stdio.h>

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

void on_switch_layout_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    printf("Layout switch functionality would go here\n");
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 22, "Layout Demo - Containers & Layouts");
    ahtui_show_window(main_window);
    
    // Create a frame container for linear layout demo
    container_t *linear_frame = ahtui_create_frame_container(2, 2, 35, 8, "Linear Layout (Horizontal)");
    layout_t *linear_layout = layout_create_linear(DIRECTION_HORIZONTAL, 2);
    container_set_layout(linear_frame, linear_layout);
    
    // Add widgets to linear layout
    widget_t *btn1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *btn2 = ahtui_create_button(0, 0, "Button 2", NULL);
    widget_t *btn3 = ahtui_create_button(0, 0, "Button 3", NULL);
    
    container_add_child(linear_frame, btn1);
    container_add_child(linear_frame, btn2);
    container_add_child(linear_frame, btn3);
    
    // Create linear frame widget and add to window
    widget_t *linear_widget = ahtui_create_container_widget(linear_frame);
    ahtui_add_widget_to_window(main_window, linear_widget);
    
    // Create a frame container for grid layout demo
    container_t *grid_frame = ahtui_create_frame_container(39, 2, 35, 8, "Grid Layout (2x2)");
    layout_t *grid_layout = layout_create_grid(2, 2, 1, 1);
    container_set_layout(grid_frame, grid_layout);
    
    // Add widgets to grid layout
    widget_t *grid_btn1 = ahtui_create_button(0, 0, "A", NULL);
    widget_t *grid_btn2 = ahtui_create_button(0, 0, "B", NULL);
    widget_t *grid_btn3 = ahtui_create_button(0, 0, "C", NULL);
    widget_t *grid_btn4 = ahtui_create_button(0, 0, "D", NULL);
    
    container_add_child(grid_frame, grid_btn1);
    container_add_child(grid_frame, grid_btn2);
    container_add_child(grid_frame, grid_btn3);
    container_add_child(grid_frame, grid_btn4);
    
    // Create grid frame widget and add to window
    widget_t *grid_widget = ahtui_create_container_widget(grid_frame);
    ahtui_add_widget_to_window(main_window, grid_widget);
    
    // Create a frame container for form layout demo
    container_t *form_frame = ahtui_create_frame_container(2, 11, 35, 8, "Form Layout");
    layout_t *form_layout = layout_create_form(8, 2, 1);
    container_set_layout(form_frame, form_layout);
    
    // Add form widgets (label-field pairs)
    widget_t *name_label = ahtui_create_label(0, 0, "Name:");
    widget_t *name_field = ahtui_create_textbox(0, 0, 15, "John Doe");
    widget_t *email_label = ahtui_create_label(0, 0, "Email:");
    widget_t *email_field = ahtui_create_textbox(0, 0, 15, "john@example.com");
    
    container_add_child(form_frame, name_label);
    container_add_child(form_frame, name_field);
    container_add_child(form_frame, email_label);
    container_add_child(form_frame, email_field);
    
    // Create form frame widget and add to window
    widget_t *form_widget = ahtui_create_container_widget(form_frame);
    ahtui_add_widget_to_window(main_window, form_widget);
    
    // Create a frame container for stack layout demo
    container_t *stack_frame = ahtui_create_frame_container(39, 11, 35, 8, "Stack Layout (Active: 0)");
    layout_t *stack_layout = layout_create_stack(0);
    container_set_layout(stack_frame, stack_layout);
    
    // Add widgets to stack layout
    widget_t *stack_label1 = ahtui_create_label(0, 0, "This is page 1 of the stack");
    widget_t *stack_label2 = ahtui_create_label(0, 0, "This is page 2 of the stack");
    widget_t *stack_label3 = ahtui_create_label(0, 0, "This is page 3 of the stack");
    
    container_add_child(stack_frame, stack_label1);
    container_add_child(stack_frame, stack_label2);
    container_add_child(stack_frame, stack_label3);
    
    // Create stack frame widget and add to window
    widget_t *stack_widget = ahtui_create_container_widget(stack_frame);
    ahtui_add_widget_to_window(main_window, stack_widget);
    
    // Create a simple div container for flex layout demo
    container_t *flex_div = ahtui_create_div_container(2, 20, 72, 1);
    layout_t *flex_layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(flex_div, flex_layout);
    
    // Add flex items with different flex properties
    widget_t *flex_btn1 = ahtui_create_button(0, 0, "Flex 1", NULL);
    widget_t *flex_btn2 = ahtui_create_button(0, 0, "Flex 2 (grow)", NULL);
    widget_t *flex_btn3 = ahtui_create_button(0, 0, "Flex 3", NULL);
    
    // Set flex properties
    layout_set_flex(flex_btn1, 0, 1, -1);  // No grow
    layout_set_flex(flex_btn2, 1, 1, -1);  // Grow to fill space
    layout_set_flex(flex_btn3, 0, 1, -1);  // No grow
    
    container_add_child(flex_div, flex_btn1);
    container_add_child(flex_div, flex_btn2);
    container_add_child(flex_div, flex_btn3);
    
    // Create flex div widget and add to window
    widget_t *flex_widget = ahtui_create_container_widget(flex_div);
    ahtui_add_widget_to_window(main_window, flex_widget);
    
    // Add control buttons
    widget_t *quit_btn = ahtui_create_button(30, 21, "Quit (Ctrl+C)", on_quit_click);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(2, 0, "Layout Demo: Linear, Grid, Form, Stack, and Flex layouts with containers");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Layout Demo starting...\n");
    printf("This demo shows different layout types:\n");
    printf("- Linear Layout: Arranges widgets horizontally or vertically\n");
    printf("- Grid Layout: Arranges widgets in a grid pattern\n");
    printf("- Form Layout: Label-field pairs for forms\n");
    printf("- Stack Layout: Overlapping widgets (only one visible)\n");
    printf("- Flex Layout: Flexible sizing and distribution\n");
    printf("\nPress Ctrl+C to exit\n\n");
    
    ahtui_run();
    
    ahtui_cleanup();
    
    return 0;
}
