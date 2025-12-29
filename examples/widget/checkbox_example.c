#include "../../include/ahtui.h"
#include <stdio.h>

void on_checkbox_change(widget_t *widget, event_t *event) {
    (void)event;
    checkbox_data_t *data = (checkbox_data_t*)widget->data;
    printf("Checkbox '%s' is now %s\n", data->label, data->checked ? "checked" : "unchecked");
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(5, 2, 60, 18, "Checkbox Example");
    ahtui_show_window(main_window);
    
    // Create various checkboxes for different settings
    widget_t *notifications_cb = ahtui_create_checkbox(5, 3, "Enable notifications", false, on_checkbox_change);
    widget_t *autosave_cb = ahtui_create_checkbox(5, 4, "Auto-save documents", true, on_checkbox_change);
    widget_t *darkmode_cb = ahtui_create_checkbox(5, 5, "Dark mode", false, on_checkbox_change);
    widget_t *sounds_cb = ahtui_create_checkbox(5, 6, "Sound effects", true, on_checkbox_change);
    widget_t *updates_cb = ahtui_create_checkbox(5, 7, "Check for updates", true, on_checkbox_change);
    
    widget_t *separator1 = ahtui_create_label(5, 9, "Privacy Settings:");
    widget_t *analytics_cb = ahtui_create_checkbox(5, 10, "Send usage analytics", false, on_checkbox_change);
    widget_t *crash_cb = ahtui_create_checkbox(5, 11, "Send crash reports", true, on_checkbox_change);
    widget_t *location_cb = ahtui_create_checkbox(5, 12, "Share location data", false, on_checkbox_change);
    
    widget_t *separator2 = ahtui_create_label(5, 14, "Advanced Options:");
    widget_t *debug_cb = ahtui_create_checkbox(5, 15, "Enable debug mode", false, on_checkbox_change);
    widget_t *experimental_cb = ahtui_create_checkbox(5, 16, "Use experimental features", false, on_checkbox_change);
    
    widget_t *quit_btn = ahtui_create_button(25, 17, "Quit", on_quit_click);
    
    // Add widgets to window
    ahtui_add_widget_to_window(main_window, notifications_cb);
    ahtui_add_widget_to_window(main_window, autosave_cb);
    ahtui_add_widget_to_window(main_window, darkmode_cb);
    ahtui_add_widget_to_window(main_window, sounds_cb);
    ahtui_add_widget_to_window(main_window, updates_cb);
    ahtui_add_widget_to_window(main_window, separator1);
    ahtui_add_widget_to_window(main_window, analytics_cb);
    ahtui_add_widget_to_window(main_window, crash_cb);
    ahtui_add_widget_to_window(main_window, location_cb);
    ahtui_add_widget_to_window(main_window, separator2);
    ahtui_add_widget_to_window(main_window, debug_cb);
    ahtui_add_widget_to_window(main_window, experimental_cb);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Checkbox Demo: TAB to navigate, SPACE/ENTER to toggle, mouse click works too");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Checkbox Example starting...\n");
    printf("- Use TAB to navigate between checkboxes\n");
    printf("- Press SPACE or ENTER to toggle focused checkbox\n");
    printf("- Click with mouse to toggle checkboxes\n");
    printf("- Watch console for checkbox state changes\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
