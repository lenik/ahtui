#include "../../include/ahtui.h"
#include <stdio.h>

static int current_tab = 0;
static layout_t *stack_layout = NULL;

void on_tab_click(widget_t *widget, event_t *event) {
    (void)event;
    // Get tab number from button label
    button_data_t *data = (button_data_t*)widget->data;
    if (strstr(data->label, "Tab 1")) {
        current_tab = 0;
    } else if (strstr(data->label, "Tab 2")) {
        current_tab = 1;
    } else if (strstr(data->label, "Tab 3")) {
        current_tab = 2;
    }
    
    if (stack_layout) {
        stack_layout_set_active(stack_layout, current_tab);
    }
    
    printf("Switched to tab %d\n", current_tab + 1);
}

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 24, "Stack Layout Example");
    ahtui_show_window(main_window);
    
    // Tab buttons (not in stack)
    widget_t *tab1_btn = ahtui_create_button(5, 3, "Tab 1", on_tab_click);
    widget_t *tab2_btn = ahtui_create_button(15, 3, "Tab 2", on_tab_click);
    widget_t *tab3_btn = ahtui_create_button(25, 3, "Tab 3", on_tab_click);
    
    ahtui_add_widget_to_window(main_window, tab1_btn);
    ahtui_add_widget_to_window(main_window, tab2_btn);
    ahtui_add_widget_to_window(main_window, tab3_btn);
    
    // Stack container for tab content
    container_t *stack_container = ahtui_create_frame_container(5, 5, 60, 15, "Tab Content");
    stack_layout = layout_create_stack(0); // Start with first tab active
    container_set_layout(stack_container, stack_layout);
    
    // Tab 1 content - User Profile
    container_t *tab1_content = ahtui_create_div_container(2, 1, 50, 10);
    widget_t *profile_title = ahtui_create_label(0, 0, "=== User Profile ===");
    widget_t *profile_name = ahtui_create_label(0, 1, "Name: John Doe");
    widget_t *profile_email = ahtui_create_label(0, 2, "Email: john.doe@example.com");
    widget_t *profile_role = ahtui_create_label(0, 3, "Role: Administrator");
    widget_t *profile_status = ahtui_create_label(0, 4, "Status: Active");
    widget_t *edit_profile_btn = ahtui_create_button(0, 6, "Edit Profile", NULL);
    
    container_add_child(tab1_content, profile_title);
    container_add_child(tab1_content, profile_name);
    container_add_child(tab1_content, profile_email);
    container_add_child(tab1_content, profile_role);
    container_add_child(tab1_content, profile_status);
    container_add_child(tab1_content, edit_profile_btn);
    
    widget_t *tab1_widget = ahtui_create_container_widget(tab1_content);
    container_add_child(stack_container, tab1_widget);
    
    // Tab 2 content - Settings
    container_t *tab2_content = ahtui_create_div_container(2, 1, 50, 10);
    widget_t *settings_title = ahtui_create_label(0, 0, "=== Application Settings ===");
    widget_t *theme_setting = ahtui_create_checkbox(0, 2, "Dark theme", false, NULL);
    widget_t *notifications_setting = ahtui_create_checkbox(0, 3, "Enable notifications", true, NULL);
    widget_t *autosave_setting = ahtui_create_checkbox(0, 4, "Auto-save documents", true, NULL);
    widget_t *updates_setting = ahtui_create_checkbox(0, 5, "Check for updates", false, NULL);
    widget_t *save_settings_btn = ahtui_create_button(0, 7, "Save Settings", NULL);
    
    container_add_child(tab2_content, settings_title);
    container_add_child(tab2_content, theme_setting);
    container_add_child(tab2_content, notifications_setting);
    container_add_child(tab2_content, autosave_setting);
    container_add_child(tab2_content, updates_setting);
    container_add_child(tab2_content, save_settings_btn);
    
    widget_t *tab2_widget = ahtui_create_container_widget(tab2_content);
    container_add_child(stack_container, tab2_widget);
    
    // Tab 3 content - Statistics
    container_t *tab3_content = ahtui_create_div_container(2, 1, 50, 10);
    widget_t *stats_title = ahtui_create_label(0, 0, "=== Usage Statistics ===");
    widget_t *login_count = ahtui_create_label(0, 2, "Total Logins: 1,247");
    widget_t *session_time = ahtui_create_label(0, 3, "Average Session: 2h 34m");
    widget_t *documents_created = ahtui_create_label(0, 4, "Documents Created: 89");
    widget_t *last_login = ahtui_create_label(0, 5, "Last Login: 2024-12-28 14:30");
    widget_t *refresh_stats_btn = ahtui_create_button(0, 7, "Refresh Stats", NULL);
    widget_t *export_stats_btn = ahtui_create_button(18, 7, "Export Data", NULL);
    
    container_add_child(tab3_content, stats_title);
    container_add_child(tab3_content, login_count);
    container_add_child(tab3_content, session_time);
    container_add_child(tab3_content, documents_created);
    container_add_child(tab3_content, last_login);
    container_add_child(tab3_content, refresh_stats_btn);
    container_add_child(tab3_content, export_stats_btn);
    
    widget_t *tab3_widget = ahtui_create_container_widget(tab3_content);
    container_add_child(stack_container, tab3_widget);
    
    widget_t *stack_widget = ahtui_create_container_widget(stack_container);
    ahtui_add_widget_to_window(main_window, stack_widget);
    
    // Control buttons
    widget_t *quit_btn = ahtui_create_button(35, 3, "Quit", on_quit_click);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Stack Layout Demo: Click tab buttons to switch between stacked content panels");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Stack Layout Example starting...\n");
    printf("- Stack layouts overlay widgets in the same space\n");
    printf("- Only one widget (active index) is visible at a time\n");
    printf("- Perfect for tabbed interfaces and wizards\n");
    printf("- Click tab buttons to switch between content\n");
    printf("- Use TAB to navigate between interactive widgets\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
