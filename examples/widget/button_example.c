#include "../../include/ahtui.h"
#include <stdio.h>

void on_button_click(widget_t *widget, event_t *event) {
    (void)event;
    printf("Button clicked!\n");
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(5, 2, 50, 15, "Button Example");
    ahtui_show_window(main_window);
    
    // Create various buttons
    widget_t *normal_btn = ahtui_create_button(5, 3, "Normal Button", on_button_click);
    widget_t *long_btn = ahtui_create_button(5, 5, "This is a Long Button", on_button_click);
    widget_t *short_btn = ahtui_create_button(5, 7, "OK", on_button_click);
    widget_t *quit_btn = ahtui_create_button(5, 9, "Quit", on_quit_click);
    
    // Add buttons to window
    ahtui_add_widget_to_window(main_window, normal_btn);
    ahtui_add_widget_to_window(main_window, long_btn);
    ahtui_add_widget_to_window(main_window, short_btn);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Button Demo: Use TAB to navigate, SPACE/ENTER to click");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Button Example starting...\n");
    printf("- Use TAB to navigate between buttons\n");
    printf("- Press SPACE or ENTER to click focused button\n");
    printf("- Click with mouse to activate buttons\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
