#include "../../include/ahtui.h"
#include <stdio.h>

void on_submit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    printf("Form submitted!\n");
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 24, "Form Layout Example");
    ahtui_show_window(main_window);
    
    // User registration form
    container_t *registration_form = ahtui_create_frame_container(5, 3, 45, 14, "User Registration Form");
    layout_t *form_layout = layout_create_form(12, 2, 1);
    container_set_layout(registration_form, form_layout);
    
    widget_t *name_label = ahtui_create_label(0, 0, "Full Name:");
    widget_t *name_field = ahtui_create_textbox(0, 0, 20, "Enter full name");
    widget_t *email_label = ahtui_create_label(0, 0, "Email:");
    widget_t *email_field = ahtui_create_textbox(0, 0, 20, "user@example.com");
    widget_t *phone_label = ahtui_create_label(0, 0, "Phone:");
    widget_t *phone_field = ahtui_create_textbox(0, 0, 20, "+1-555-0123");
    widget_t *address_label = ahtui_create_label(0, 0, "Address:");
    widget_t *address_field = ahtui_create_textbox(0, 0, 20, "Street address");
    widget_t *city_label = ahtui_create_label(0, 0, "City:");
    widget_t *city_field = ahtui_create_textbox(0, 0, 20, "City name");
    widget_t *submit_label = ahtui_create_label(0, 0, "");
    widget_t *submit_btn = ahtui_create_button(0, 0, "Submit", on_submit_click);
    
    container_add_child(registration_form, name_label);
    container_add_child(registration_form, name_field);
    container_add_child(registration_form, email_label);
    container_add_child(registration_form, email_field);
    container_add_child(registration_form, phone_label);
    container_add_child(registration_form, phone_field);
    container_add_child(registration_form, address_label);
    container_add_child(registration_form, address_field);
    container_add_child(registration_form, city_label);
    container_add_child(registration_form, city_field);
    container_add_child(registration_form, submit_label);
    container_add_child(registration_form, submit_btn);
    
    widget_t *form_widget = ahtui_create_container_widget(registration_form);
    ahtui_add_widget_to_window(main_window, form_widget);
    
    // Settings form with different label width
    container_t *settings_form = ahtui_create_frame_container(55, 3, 18, 10, "Settings");
    layout_t *settings_layout = layout_create_form(8, 1, 1);
    container_set_layout(settings_form, settings_layout);
    
    widget_t *theme_label = ahtui_create_label(0, 0, "Theme:");
    widget_t *theme_field = ahtui_create_textbox(0, 0, 8, "Dark");
    widget_t *lang_label = ahtui_create_label(0, 0, "Language:");
    widget_t *lang_field = ahtui_create_textbox(0, 0, 8, "EN");
    widget_t *size_label = ahtui_create_label(0, 0, "Font:");
    widget_t *size_field = ahtui_create_textbox(0, 0, 8, "12pt");
    widget_t *save_label = ahtui_create_label(0, 0, "");
    widget_t *save_btn = ahtui_create_button(0, 0, "Save", NULL);
    
    container_add_child(settings_form, theme_label);
    container_add_child(settings_form, theme_field);
    container_add_child(settings_form, lang_label);
    container_add_child(settings_form, lang_field);
    container_add_child(settings_form, size_label);
    container_add_child(settings_form, size_field);
    container_add_child(settings_form, save_label);
    container_add_child(settings_form, save_btn);
    
    widget_t *settings_widget = ahtui_create_container_widget(settings_form);
    ahtui_add_widget_to_window(main_window, settings_widget);
    
    // Login form (compact)
    container_t *login_form = ahtui_create_frame_container(5, 19, 35, 4, "Quick Login");
    layout_t *login_layout = layout_create_form(10, 1, 0);
    container_set_layout(login_form, login_layout);
    
    widget_t *user_label = ahtui_create_label(0, 0, "Username:");
    widget_t *user_field = ahtui_create_textbox(0, 0, 15, "admin");
    widget_t *pass_label = ahtui_create_label(0, 0, "Password:");
    widget_t *pass_field = ahtui_create_textbox(0, 0, 15, "****");
    
    container_add_child(login_form, user_label);
    container_add_child(login_form, user_field);
    container_add_child(login_form, pass_label);
    container_add_child(login_form, pass_field);
    
    widget_t *login_widget = ahtui_create_container_widget(login_form);
    ahtui_add_widget_to_window(main_window, login_widget);
    
    // Control buttons
    widget_t *quit_btn = ahtui_create_button(45, 19, "Quit", on_quit_click);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Form Layout Demo: Arranges widgets in label-field pairs with consistent alignment");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Form Layout Example starting...\n");
    printf("- Form layouts arrange widgets in label-field pairs\n");
    printf("- Labels are aligned in a fixed-width column\n");
    printf("- Fields are positioned with consistent spacing\n");
    printf("- Perfect for data entry forms and settings panels\n");
    printf("- Use TAB to navigate between form fields\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
