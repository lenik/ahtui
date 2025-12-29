#include "../../include/ahtui.h"
#include <stdio.h>

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 24, "Container Example - Div and Frame");
    ahtui_show_window(main_window);
    
    // Create a frame container with border and caption
    container_t *settings_frame = ahtui_create_frame_container(5, 3, 30, 8, "Settings Panel");
    widget_t *setting1 = ahtui_create_checkbox(2, 1, "Auto-save", true, NULL);
    widget_t *setting2 = ahtui_create_checkbox(2, 2, "Dark mode", false, NULL);
    widget_t *setting3 = ahtui_create_checkbox(2, 3, "Notifications", true, NULL);
    
    container_add_child(settings_frame, setting1);
    container_add_child(settings_frame, setting2);
    container_add_child(settings_frame, setting3);
    
    widget_t *frame_widget = ahtui_create_container_widget(settings_frame);
    ahtui_add_widget_to_window(main_window, frame_widget);
    
    // Create a div container (no border)
    container_t *info_div = ahtui_create_div_container(40, 3, 30, 8);
    widget_t *info1 = ahtui_create_label(2, 1, "User Information:");
    widget_t *info2 = ahtui_create_label(2, 2, "Name: John Doe");
    widget_t *info3 = ahtui_create_label(2, 3, "Email: john@example.com");
    widget_t *info4 = ahtui_create_label(2, 4, "Status: Active");
    
    container_add_child(info_div, info1);
    container_add_child(info_div, info2);
    container_add_child(info_div, info3);
    container_add_child(info_div, info4);
    
    widget_t *div_widget = ahtui_create_container_widget(info_div);
    ahtui_add_widget_to_window(main_window, div_widget);
    
    // Create another frame for controls
    container_t *controls_frame = ahtui_create_frame_container(5, 13, 65, 6, "Controls");
    widget_t *save_btn = ahtui_create_button(2, 1, "Save", NULL);
    widget_t *load_btn = ahtui_create_button(10, 1, "Load", NULL);
    widget_t *reset_btn = ahtui_create_button(18, 1, "Reset", NULL);
    widget_t *quit_btn = ahtui_create_button(27, 1, "Quit", on_quit_click);
    
    container_add_child(controls_frame, save_btn);
    container_add_child(controls_frame, load_btn);
    container_add_child(controls_frame, reset_btn);
    container_add_child(controls_frame, quit_btn);
    
    widget_t *controls_widget = ahtui_create_container_widget(controls_frame);
    ahtui_add_widget_to_window(main_window, controls_widget);
    
    // Add description labels
    widget_t *frame_desc = ahtui_create_label(5, 12, "Frame containers have borders and captions");
    widget_t *div_desc = ahtui_create_label(40, 12, "Div containers are borderless");
    
    ahtui_add_widget_to_window(main_window, frame_desc);
    ahtui_add_widget_to_window(main_window, div_desc);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Container Demo: Frame containers have borders, Div containers don't");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Container Example starting...\n");
    printf("- Frame containers display with borders and captions\n");
    printf("- Div containers are invisible containers for grouping\n");
    printf("- Both can contain child widgets\n");
    printf("- Use TAB to navigate between widgets\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
