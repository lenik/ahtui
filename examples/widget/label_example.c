#include "../../include/ahtui.h"
#include <stdio.h>

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(5, 2, 70, 20, "Label Example");
    ahtui_show_window(main_window);
    
    // Create various labels with different styles and purposes
    widget_t *title_label = ahtui_create_label(5, 3, "=== Label Widget Demonstration ===");
    widget_t *subtitle_label = ahtui_create_label(5, 5, "Labels are used to display static text information");
    
    widget_t *info_label = ahtui_create_label(5, 7, "Information: Labels can contain any text content");
    widget_t *warning_label = ahtui_create_label(5, 8, "Warning: This is a warning message");
    widget_t *error_label = ahtui_create_label(5, 9, "Error: This represents an error state");
    widget_t *success_label = ahtui_create_label(5, 10, "Success: Operation completed successfully");
    
    widget_t *short_label = ahtui_create_label(5, 12, "Short");
    widget_t *long_label = ahtui_create_label(15, 12, "This is a very long label that demonstrates text display");
    
    widget_t *numeric_label = ahtui_create_label(5, 14, "Count: 42");
    widget_t *status_label = ahtui_create_label(20, 14, "Status: Ready");
    widget_t *version_label = ahtui_create_label(40, 14, "Version: 1.0.0");
    
    widget_t *separator_label = ahtui_create_label(5, 16, "----------------------------------------");
    
    widget_t *quit_btn = ahtui_create_button(30, 17, "Quit", on_quit_click);
    
    // Add widgets to window
    ahtui_add_widget_to_window(main_window, title_label);
    ahtui_add_widget_to_window(main_window, subtitle_label);
    ahtui_add_widget_to_window(main_window, info_label);
    ahtui_add_widget_to_window(main_window, warning_label);
    ahtui_add_widget_to_window(main_window, error_label);
    ahtui_add_widget_to_window(main_window, success_label);
    ahtui_add_widget_to_window(main_window, short_label);
    ahtui_add_widget_to_window(main_window, long_label);
    ahtui_add_widget_to_window(main_window, numeric_label);
    ahtui_add_widget_to_window(main_window, status_label);
    ahtui_add_widget_to_window(main_window, version_label);
    ahtui_add_widget_to_window(main_window, separator_label);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Label Demo: Labels display static text - TAB to navigate to Quit button");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Label Example starting...\n");
    printf("- Labels display static text content\n");
    printf("- They are used for titles, descriptions, and information\n");
    printf("- Labels can be of any length and contain any text\n");
    printf("- Use TAB to navigate to the Quit button\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
