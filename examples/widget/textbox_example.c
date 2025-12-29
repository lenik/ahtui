#include "../../include/ahtui.h"
#include <stdio.h>

void on_text_change(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    // Text changes are handled automatically by the textbox
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(5, 2, 60, 18, "TextBox Example");
    ahtui_show_window(main_window);
    
    // Create labels and textboxes
    widget_t *name_label = ahtui_create_label(5, 3, "Name:");
    widget_t *name_textbox = ahtui_create_textbox(15, 3, 25, "Enter your name");
    
    widget_t *email_label = ahtui_create_label(5, 5, "Email:");
    widget_t *email_textbox = ahtui_create_textbox(15, 5, 30, "user@example.com");
    
    widget_t *address_label = ahtui_create_label(5, 7, "Address:");
    widget_t *address_textbox = ahtui_create_textbox(15, 7, 35, "");
    
    widget_t *phone_label = ahtui_create_label(5, 9, "Phone:");
    widget_t *phone_textbox = ahtui_create_textbox(15, 9, 20, "+1-555-0123");
    
    widget_t *notes_label = ahtui_create_label(5, 11, "Notes:");
    widget_t *notes_textbox = ahtui_create_textbox(15, 11, 40, "Additional information...");
    
    widget_t *quit_btn = ahtui_create_button(25, 13, "Quit", on_quit_click);
    
    // Add widgets to window
    ahtui_add_widget_to_window(main_window, name_label);
    ahtui_add_widget_to_window(main_window, name_textbox);
    ahtui_add_widget_to_window(main_window, email_label);
    ahtui_add_widget_to_window(main_window, email_textbox);
    ahtui_add_widget_to_window(main_window, address_label);
    ahtui_add_widget_to_window(main_window, address_textbox);
    ahtui_add_widget_to_window(main_window, phone_label);
    ahtui_add_widget_to_window(main_window, phone_textbox);
    ahtui_add_widget_to_window(main_window, notes_label);
    ahtui_add_widget_to_window(main_window, notes_textbox);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "TextBox Demo: TAB to navigate, type to edit, Backspace to delete");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("TextBox Example starting...\n");
    printf("- Use TAB to navigate between text fields\n");
    printf("- Type to edit text in focused field\n");
    printf("- Use Backspace to delete characters\n");
    printf("- Click with mouse to focus text fields\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
