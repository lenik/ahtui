#include "../../include/ahtui.h"
#include <stdio.h>

void on_volume_change(widget_t *widget, event_t *event) {
    (void)event;
    slider_data_t *data = (slider_data_t*)widget->data;
    printf("Volume changed to: %d%%\n", data->current_value);
}

void on_brightness_change(widget_t *widget, event_t *event) {
    (void)event;
    slider_data_t *data = (slider_data_t*)widget->data;
    printf("Brightness changed to: %d\n", data->current_value);
}

void on_temperature_change(widget_t *widget, event_t *event) {
    (void)event;
    slider_data_t *data = (slider_data_t*)widget->data;
    printf("Temperature changed to: %d°C\n", data->current_value);
}

void on_speed_change(widget_t *widget, event_t *event) {
    (void)event;
    slider_data_t *data = (slider_data_t*)widget->data;
    printf("Speed changed to: %d RPM\n", data->current_value);
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(5, 2, 70, 18, "Slider Example");
    ahtui_show_window(main_window);
    
    // Create various sliders with different ranges and purposes
    widget_t *volume_label = ahtui_create_label(5, 3, "Volume (0-100%):");
    widget_t *volume_slider = ahtui_create_slider(5, 4, 40, 0, 100, 75, on_volume_change);
    
    widget_t *brightness_label = ahtui_create_label(5, 6, "Brightness (0-255):");
    widget_t *brightness_slider = ahtui_create_slider(5, 7, 40, 0, 255, 128, on_brightness_change);
    
    widget_t *temperature_label = ahtui_create_label(5, 9, "Temperature (10-40°C):");
    widget_t *temperature_slider = ahtui_create_slider(5, 10, 40, 10, 40, 22, on_temperature_change);
    
    widget_t *speed_label = ahtui_create_label(5, 12, "Fan Speed (0-3000 RPM):");
    widget_t *speed_slider = ahtui_create_slider(5, 13, 40, 0, 3000, 1500, on_speed_change);
    
    widget_t *controls_label = ahtui_create_label(5, 15, "Controls: +/- or h/l keys to adjust, mouse click to set position");
    widget_t *quit_btn = ahtui_create_button(30, 16, "Quit", on_quit_click);
    
    // Add widgets to window
    ahtui_add_widget_to_window(main_window, volume_label);
    ahtui_add_widget_to_window(main_window, volume_slider);
    ahtui_add_widget_to_window(main_window, brightness_label);
    ahtui_add_widget_to_window(main_window, brightness_slider);
    ahtui_add_widget_to_window(main_window, temperature_label);
    ahtui_add_widget_to_window(main_window, temperature_slider);
    ahtui_add_widget_to_window(main_window, speed_label);
    ahtui_add_widget_to_window(main_window, speed_slider);
    ahtui_add_widget_to_window(main_window, controls_label);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Slider Demo: TAB to navigate, +/- or h/l to adjust, mouse click to set");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Slider Example starting...\n");
    printf("- Use TAB to navigate between sliders\n");
    printf("- Use +/= keys or 'l' to increase value\n");
    printf("- Use -/_ keys or 'h' to decrease value\n");
    printf("- Click on slider track to set position\n");
    printf("- Watch console for value changes\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
