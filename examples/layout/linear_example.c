#include "../../include/ahtui.h"
#include <stdio.h>

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 24, "Linear Layout Example");
    ahtui_show_window(main_window);
    
    // Horizontal linear layout example
    container_t *horizontal_container = ahtui_create_frame_container(5, 3, 60, 6, "Horizontal Linear Layout");
    layout_t *horizontal_layout = layout_create_linear(DIRECTION_HORIZONTAL, 3);
    container_set_layout(horizontal_container, horizontal_layout);
    
    widget_t *btn1 = ahtui_create_button(0, 0, "Button 1", NULL);
    widget_t *btn2 = ahtui_create_button(0, 0, "Button 2", NULL);
    widget_t *btn3 = ahtui_create_button(0, 0, "Button 3", NULL);
    widget_t *btn4 = ahtui_create_button(0, 0, "Button 4", NULL);
    
    container_add_child(horizontal_container, btn1);
    container_add_child(horizontal_container, btn2);
    container_add_child(horizontal_container, btn3);
    container_add_child(horizontal_container, btn4);
    
    widget_t *horizontal_widget = ahtui_create_container_widget(horizontal_container);
    ahtui_add_widget_to_window(main_window, horizontal_widget);
    
    // Vertical linear layout example
    container_t *vertical_container = ahtui_create_frame_container(5, 11, 25, 10, "Vertical Linear Layout");
    layout_t *vertical_layout = layout_create_linear(DIRECTION_VERTICAL, 1);
    container_set_layout(vertical_container, vertical_layout);
    
    widget_t *item1 = ahtui_create_label(0, 0, "Menu Item 1");
    widget_t *item2 = ahtui_create_label(0, 0, "Menu Item 2");
    widget_t *item3 = ahtui_create_label(0, 0, "Menu Item 3");
    widget_t *item4 = ahtui_create_label(0, 0, "Menu Item 4");
    widget_t *item5 = ahtui_create_label(0, 0, "Menu Item 5");
    
    container_add_child(vertical_container, item1);
    container_add_child(vertical_container, item2);
    container_add_child(vertical_container, item3);
    container_add_child(vertical_container, item4);
    container_add_child(vertical_container, item5);
    
    widget_t *vertical_widget = ahtui_create_container_widget(vertical_container);
    ahtui_add_widget_to_window(main_window, vertical_widget);
    
    // Mixed content vertical layout
    container_t *mixed_container = ahtui_create_frame_container(35, 11, 30, 10, "Mixed Content Vertical");
    layout_t *mixed_layout = layout_create_linear(DIRECTION_VERTICAL, 2);
    container_set_layout(mixed_container, mixed_layout);
    
    widget_t *title = ahtui_create_label(0, 0, "Settings Panel");
    widget_t *checkbox1 = ahtui_create_checkbox(0, 0, "Enable feature", true, NULL);
    widget_t *checkbox2 = ahtui_create_checkbox(0, 0, "Auto-update", false, NULL);
    widget_t *save_btn = ahtui_create_button(0, 0, "Save Settings", NULL);
    
    container_add_child(mixed_container, title);
    container_add_child(mixed_container, checkbox1);
    container_add_child(mixed_container, checkbox2);
    container_add_child(mixed_container, save_btn);
    
    widget_t *mixed_widget = ahtui_create_container_widget(mixed_container);
    ahtui_add_widget_to_window(main_window, mixed_widget);
    
    // Control buttons
    widget_t *quit_btn = ahtui_create_button(30, 22, "Quit", on_quit_click);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Linear Layout Demo: Arranges widgets in horizontal or vertical lines with spacing");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Linear Layout Example starting...\n");
    printf("- Linear layouts arrange widgets in a single direction\n");
    printf("- DIRECTION_HORIZONTAL: left to right arrangement\n");
    printf("- DIRECTION_VERTICAL: top to bottom arrangement\n");
    printf("- Spacing parameter controls gap between widgets\n");
    printf("- Use TAB to navigate between widgets\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
