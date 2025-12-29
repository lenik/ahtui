#include "../../include/ahtui.h"
#include <stdio.h>

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 24, "Flex Layout Example");
    ahtui_show_window(main_window);
    
    // Horizontal flex layout - toolbar style
    container_t *toolbar_container = ahtui_create_frame_container(5, 3, 60, 4, "Toolbar (Horizontal Flex)");
    layout_t *toolbar_layout = layout_create_flex(DIRECTION_HORIZONTAL, false);
    container_set_layout(toolbar_container, toolbar_layout);
    
    widget_t *new_btn = ahtui_create_button(0, 0, "New", NULL);
    widget_t *open_btn = ahtui_create_button(0, 0, "Open", NULL);
    widget_t *save_btn = ahtui_create_button(0, 0, "Save", NULL);
    widget_t *spacer = ahtui_create_label(0, 0, ""); // Flexible spacer
    widget_t *help_btn = ahtui_create_button(0, 0, "Help", NULL);
    
    // Set flex properties
    layout_set_flex(new_btn, 0, 0, -1);    // Fixed size
    layout_set_flex(open_btn, 0, 0, -1);   // Fixed size
    layout_set_flex(save_btn, 0, 0, -1);   // Fixed size
    layout_set_flex(spacer, 1, 1, 0);      // Flexible spacer
    layout_set_flex(help_btn, 0, 0, -1);   // Fixed size
    
    container_add_child(toolbar_container, new_btn);
    container_add_child(toolbar_container, open_btn);
    container_add_child(toolbar_container, save_btn);
    container_add_child(toolbar_container, spacer);
    container_add_child(toolbar_container, help_btn);
    
    widget_t *toolbar_widget = ahtui_create_container_widget(toolbar_container);
    ahtui_add_widget_to_window(main_window, toolbar_widget);
    
    // Vertical flex layout - sidebar style
    container_t *sidebar_container = ahtui_create_frame_container(5, 9, 20, 12, "Sidebar (Vertical Flex)");
    layout_t *sidebar_layout = layout_create_flex(DIRECTION_VERTICAL, false);
    container_set_layout(sidebar_container, sidebar_layout);
    
    widget_t *nav_title = ahtui_create_label(0, 0, "Navigation");
    widget_t *nav_home = ahtui_create_button(0, 0, "Home", NULL);
    widget_t *nav_docs = ahtui_create_button(0, 0, "Documents", NULL);
    widget_t *nav_settings = ahtui_create_button(0, 0, "Settings", NULL);
    widget_t *nav_spacer = ahtui_create_label(0, 0, ""); // Flexible spacer
    widget_t *nav_logout = ahtui_create_button(0, 0, "Logout", NULL);
    
    // Set flex properties for vertical layout
    layout_set_flex(nav_title, 0, 0, -1);     // Fixed size
    layout_set_flex(nav_home, 0, 0, -1);      // Fixed size
    layout_set_flex(nav_docs, 0, 0, -1);      // Fixed size
    layout_set_flex(nav_settings, 0, 0, -1);  // Fixed size
    layout_set_flex(nav_spacer, 1, 1, 0);     // Flexible spacer
    layout_set_flex(nav_logout, 0, 0, -1);    // Fixed size at bottom
    
    container_add_child(sidebar_container, nav_title);
    container_add_child(sidebar_container, nav_home);
    container_add_child(sidebar_container, nav_docs);
    container_add_child(sidebar_container, nav_settings);
    container_add_child(sidebar_container, nav_spacer);
    container_add_child(sidebar_container, nav_logout);
    
    widget_t *sidebar_widget = ahtui_create_container_widget(sidebar_container);
    ahtui_add_widget_to_window(main_window, sidebar_widget);
    
    // Content area with flex items
    container_t *content_container = ahtui_create_frame_container(30, 9, 35, 12, "Content Area (Flex Items)");
    layout_t *content_layout = layout_create_flex(DIRECTION_VERTICAL, false);
    container_set_layout(content_container, content_layout);
    
    widget_t *header = ahtui_create_label(0, 0, "Document Editor");
    widget_t *content_area = ahtui_create_textbox(0, 0, 30, "Type your content here...");
    widget_t *status_bar = ahtui_create_label(0, 0, "Status: Ready | Words: 0");
    
    // Header fixed, content flexible, status fixed
    layout_set_flex(header, 0, 0, -1);        // Fixed header
    layout_set_flex(content_area, 1, 1, 0);   // Flexible content area
    layout_set_flex(status_bar, 0, 0, -1);    // Fixed status bar
    
    container_add_child(content_container, header);
    container_add_child(content_container, content_area);
    container_add_child(content_container, status_bar);
    
    widget_t *content_widget = ahtui_create_container_widget(content_container);
    ahtui_add_widget_to_window(main_window, content_widget);
    
    // Control buttons
    widget_t *quit_btn = ahtui_create_button(30, 22, "Quit", on_quit_click);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    // Add instructions
    widget_t *instructions = ahtui_create_label(5, 1, "Flex Layout Demo: Flexible sizing with grow/shrink properties for responsive layouts");
    ahtui_add_widget_to_window(main_window, instructions);
    
    printf("Flex Layout Example starting...\n");
    printf("- Flex layouts provide flexible sizing and distribution\n");
    printf("- Widgets can grow, shrink, or maintain fixed sizes\n");
    printf("- Perfect for toolbars, sidebars, and responsive layouts\n");
    printf("- Flex properties: grow (expand), shrink (contract), basis (initial size)\n");
    printf("- Use TAB to navigate between widgets\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
