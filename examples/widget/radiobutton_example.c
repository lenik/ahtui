#include "../../include/ahtui.h"
#include <stdio.h>

void on_size_change(widget_t *widget, event_t *event) {
    (void)event;
    radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
    printf("Size changed to: %s\n", data->label);
}

void on_color_change(widget_t *widget, event_t *event) {
    (void)event;
    radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
    printf("Color changed to: %s\n", data->label);
}

void on_theme_change(widget_t *widget, event_t *event) {
    (void)event;
    radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
    printf("Theme changed to: %s\n", data->label);
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(5, 2, 60, 20, "Radio Button Example");
    ahtui_show_window(main_window);
    
    // Size selection group
    widget_t *size_label = ahtui_create_label(5, 3, "Select Size:");
    widget_t *small_rb = ahtui_create_radiobutton(5, 4, "Small", "size", true, on_size_change);
    widget_t *medium_rb = ahtui_create_radiobutton(5, 5, "Medium", "size", false, on_size_change);
    widget_t *large_rb = ahtui_create_radiobutton(5, 6, "Large", "size", false, on_size_change);
    widget_t *xlarge_rb = ahtui_create_radiobutton(5, 7, "Extra Large", "size", false, on_size_change);
    
    // Color selection group
    widget_t *color_label = ahtui_create_label(25, 3, "Select Color:");
    widget_t *red_rb = ahtui_create_radiobutton(25, 4, "Red", "color", false, on_color_change);
    widget_t *green_rb = ahtui_create_radiobutton(25, 5, "Green", "color", true, on_color_change);
    widget_t *blue_rb = ahtui_create_radiobutton(25, 6, "Blue", "color", false, on_color_change);
    widget_t *yellow_rb = ahtui_create_radiobutton(25, 7, "Yellow", "color", false, on_color_change);
    
    // Theme selection group
    widget_t *theme_label = ahtui_create_label(5, 9, "Select Theme:");
    widget_t *light_rb = ahtui_create_radiobutton(5, 10, "Light Theme", "theme", true, on_theme_change);
    widget_t *dark_rb = ahtui_create_radiobutton(5, 11, "Dark Theme", "theme", false, on_theme_change);
    widget_t *auto_rb = ahtui_create_radiobutton(5, 12, "Auto (System)", "theme", false, on_theme_change);
    widget_t *custom_rb = ahtui_create_radiobutton(5, 13, "Custom Theme", "theme", false, on_theme_change);
    
    widget_t *separator = ahtui_create_label(5, 15, "Radio buttons in the same group are mutually exclusive");
    widget_t *quit_btn = ahtui_create_button(25, 17, "Quit", on_quit_click);
    
    // Add widgets to window
    ahtui_add_widget_to_window(main_window, size_label);
    ahtui_add_widget_to_window(main_window, small_rb);
    ahtui_add_widget_to_window(main_window, medium_rb);
    ahtui_add_widget_to_window(main_window, large_rb);
    ahtui_add_widget_to_window(main_window, xlarge_rb);
    
    ahtui_add_widget_to_window(main_window, color_label);
    ahtui_add_widget_to_window(main_window, red_rb);
    ahtui_add_widget_to_window(main_window, green_rb);
    ahtui_add_widget_to_window(main_window, blue_rb);
    ahtui_add_widget_to_window(main_window, yellow_rb);
    
    ahtui_add_widget_to_window(main_window, theme_label);
    ahtui_add_widget_to_window(main_window, light_rb);
    ahtui_add_widget_to_window(main_window, dark_rb);
    ahtui_add_widget_to_window(main_window, auto_rb);
    ahtui_add_widget_to_window(main_window, custom_rb);
    
    ahtui_add_widget_to_window(main_window, separator);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Radio Button Demo: TAB to navigate, SPACE/ENTER to select, mouse click works");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Radio Button Example starting...\n");
    printf("- Use TAB to navigate between radio buttons\n");
    printf("- Press SPACE or ENTER to select focused radio button\n");
    printf("- Click with mouse to select radio buttons\n");
    printf("- Radio buttons in same group are mutually exclusive\n");
    printf("- Watch console for selection changes\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
