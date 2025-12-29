#include "../include/ahtui.h"
#include <stdio.h>

void on_checkbox_change(widget_t *widget, event_t *event) {
    (void)event;
    checkbox_data_t *data = (checkbox_data_t*)widget->data;
    printf("Checkbox '%s' is now %s\n", data->label, data->checked ? "checked" : "unchecked");
}

void on_radio_change(widget_t *widget, event_t *event) {
    (void)event;
    radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
    printf("Radio button '%s' selected in group '%s'\n", data->label, data->group);
}

void on_slider_change(widget_t *widget, event_t *event) {
    (void)event;
    slider_data_t *data = (slider_data_t*)widget->data;
    printf("Slider value changed to: %d\n", data->current_value);
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 24, "Widget Demo - All Widget Types");
    ahtui_show_window(main_window);
    
    // Create a frame for checkboxes
    container_t *checkbox_frame = ahtui_create_frame_container(2, 2, 35, 6, "Checkboxes");
    layout_t *checkbox_layout = layout_create_linear(DIRECTION_VERTICAL, 1);
    container_set_layout(checkbox_frame, checkbox_layout);
    
    // Add checkboxes
    widget_t *cb1 = ahtui_create_checkbox(0, 0, "Enable notifications", false, on_checkbox_change);
    widget_t *cb2 = ahtui_create_checkbox(0, 0, "Auto-save", true, on_checkbox_change);
    widget_t *cb3 = ahtui_create_checkbox(0, 0, "Dark mode", false, on_checkbox_change);
    
    container_add_child(checkbox_frame, cb1);
    container_add_child(checkbox_frame, cb2);
    container_add_child(checkbox_frame, cb3);
    
    widget_t *checkbox_widget = ahtui_create_container_widget(checkbox_frame);
    ahtui_add_widget_to_window(main_window, checkbox_widget);
    
    // Create a frame for radio buttons
    container_t *radio_frame = ahtui_create_frame_container(39, 2, 35, 6, "Radio Buttons");
    layout_t *radio_layout = layout_create_linear(DIRECTION_VERTICAL, 1);
    container_set_layout(radio_frame, radio_layout);
    
    // Add radio buttons (same group)
    widget_t *rb1 = ahtui_create_radiobutton(0, 0, "Small", "size", true, on_radio_change);
    widget_t *rb2 = ahtui_create_radiobutton(0, 0, "Medium", "size", false, on_radio_change);
    widget_t *rb3 = ahtui_create_radiobutton(0, 0, "Large", "size", false, on_radio_change);
    
    container_add_child(radio_frame, rb1);
    container_add_child(radio_frame, rb2);
    container_add_child(radio_frame, rb3);
    
    widget_t *radio_widget = ahtui_create_container_widget(radio_frame);
    ahtui_add_widget_to_window(main_window, radio_widget);
    
    // Create a frame for sliders
    container_t *slider_frame = ahtui_create_frame_container(2, 9, 72, 6, "Sliders");
    layout_t *slider_layout = layout_create_linear(DIRECTION_VERTICAL, 1);
    container_set_layout(slider_frame, slider_layout);
    
    // Add sliders
    widget_t *volume_label = ahtui_create_label(0, 0, "Volume:");
    widget_t *volume_slider = ahtui_create_slider(8, 0, 30, 0, 100, 75, on_slider_change);
    
    widget_t *brightness_label = ahtui_create_label(0, 0, "Brightness:");
    widget_t *brightness_slider = ahtui_create_slider(12, 0, 30, 0, 255, 128, on_slider_change);
    
    container_add_child(slider_frame, volume_label);
    container_add_child(slider_frame, volume_slider);
    container_add_child(slider_frame, brightness_label);
    container_add_child(slider_frame, brightness_slider);
    
    widget_t *slider_widget = ahtui_create_container_widget(slider_frame);
    ahtui_add_widget_to_window(main_window, slider_widget);
    
    // Create a frame for traditional widgets
    container_t *traditional_frame = ahtui_create_frame_container(2, 16, 72, 6, "Traditional Widgets");
    layout_t *traditional_layout = layout_create_form(10, 2, 1);
    container_set_layout(traditional_frame, traditional_layout);
    
    // Add traditional widgets in form layout
    widget_t *name_label = ahtui_create_label(0, 0, "Name:");
    widget_t *name_textbox = ahtui_create_textbox(0, 0, 20, "Enter name");
    widget_t *submit_label = ahtui_create_label(0, 0, "Action:");
    widget_t *submit_button = ahtui_create_button(0, 0, "Submit Form", NULL);
    
    container_add_child(traditional_frame, name_label);
    container_add_child(traditional_frame, name_textbox);
    container_add_child(traditional_frame, submit_label);
    container_add_child(traditional_frame, submit_button);
    
    widget_t *traditional_widget = ahtui_create_container_widget(traditional_frame);
    ahtui_add_widget_to_window(main_window, traditional_widget);
    
    // Add control buttons
    widget_t *quit_btn = ahtui_create_button(30, 23, "Quit (Ctrl+C)", on_quit_click);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(2, 0, "Widget Demo: Use TAB to navigate, SPACE/ENTER to activate, +/- or h/l for sliders");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Widget Demo starting...\n");
    printf("Available widgets:\n");
    printf("- Checkboxes: Toggle with SPACE/ENTER\n");
    printf("- Radio Buttons: Select with SPACE/ENTER (mutual exclusion)\n");
    printf("- Sliders: Use +/- or h/l keys to adjust values\n");
    printf("- Text Boxes: Type to edit, Backspace to delete\n");
    printf("- Buttons: Activate with SPACE/ENTER\n");
    printf("\nNavigation: TAB to move between widgets\n");
    printf("Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    
    ahtui_cleanup();
    
    return 0;
}
