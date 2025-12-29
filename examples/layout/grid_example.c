#include "../../include/ahtui.h"
#include <stdio.h>

void on_quit_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    // Create main window
    window_t *main_window = ahtui_create_window(2, 1, 76, 24, "Grid Layout Example");
    ahtui_show_window(main_window);
    
    // 3x2 Grid layout example
    container_t *grid_container = ahtui_create_frame_container(5, 3, 50, 12, "3x2 Grid Layout");
    layout_t *grid_layout = layout_create_grid(3, 2, 2, 1);
    container_set_layout(grid_container, grid_layout);
    
    widget_t *cell1 = ahtui_create_button(0, 0, "Cell 1,1", NULL);
    widget_t *cell2 = ahtui_create_button(0, 0, "Cell 1,2", NULL);
    widget_t *cell3 = ahtui_create_button(0, 0, "Cell 1,3", NULL);
    widget_t *cell4 = ahtui_create_button(0, 0, "Cell 2,1", NULL);
    widget_t *cell5 = ahtui_create_button(0, 0, "Cell 2,2", NULL);
    widget_t *cell6 = ahtui_create_button(0, 0, "Cell 2,3", NULL);
    
    container_add_child(grid_container, cell1);
    container_add_child(grid_container, cell2);
    container_add_child(grid_container, cell3);
    container_add_child(grid_container, cell4);
    container_add_child(grid_container, cell5);
    container_add_child(grid_container, cell6);
    
    widget_t *grid_widget = ahtui_create_container_widget(grid_container);
    ahtui_add_widget_to_window(main_window, grid_widget);
    
    // 2x3 Grid with mixed content
    container_t *mixed_grid = ahtui_create_frame_container(5, 17, 40, 6, "2x3 Mixed Grid");
    layout_t *mixed_layout = layout_create_grid(2, 3, 1, 0);
    container_set_layout(mixed_grid, mixed_layout);
    
    widget_t *label1 = ahtui_create_label(0, 0, "Name:");
    widget_t *textbox1 = ahtui_create_textbox(0, 0, 12, "John");
    widget_t *label2 = ahtui_create_label(0, 0, "Age:");
    widget_t *textbox2 = ahtui_create_textbox(0, 0, 12, "25");
    widget_t *label3 = ahtui_create_label(0, 0, "City:");
    widget_t *textbox3 = ahtui_create_textbox(0, 0, 12, "NYC");
    
    container_add_child(mixed_grid, label1);
    container_add_child(mixed_grid, textbox1);
    container_add_child(mixed_grid, label2);
    container_add_child(mixed_grid, textbox2);
    container_add_child(mixed_grid, label3);
    container_add_child(mixed_grid, textbox3);
    
    widget_t *mixed_widget = ahtui_create_container_widget(mixed_grid);
    ahtui_add_widget_to_window(main_window, mixed_widget);
    
    // Calculator-style 4x4 grid
    container_t *calc_container = ahtui_create_frame_container(58, 3, 16, 12, "Calculator");
    layout_t *calc_layout = layout_create_grid(4, 4, 0, 0);
    container_set_layout(calc_container, calc_layout);
    
    // Create calculator buttons
    char *calc_buttons[] = {"7", "8", "9", "/", "4", "5", "6", "*", "1", "2", "3", "-", "0", ".", "=", "+"};
    for (int i = 0; i < 16; i++) {
        widget_t *calc_btn = ahtui_create_button(0, 0, calc_buttons[i], NULL);
        container_add_child(calc_container, calc_btn);
    }
    
    widget_t *calc_widget = ahtui_create_container_widget(calc_container);
    ahtui_add_widget_to_window(main_window, calc_widget);
    
    // Control buttons
    widget_t *quit_btn = ahtui_create_button(30, 1, "Quit", on_quit_click);
    ahtui_add_widget_to_window(main_window, quit_btn);
    
    printf("Grid Layout Example starting...\n");
    printf("- Grid layouts arrange widgets in rows and columns\n");
    printf("- Widgets are placed left-to-right, top-to-bottom\n");
    printf("- Column and row spacing can be configured\n");
    printf("- Auto-sizing fits widgets to grid cells\n");
    printf("- Use TAB to navigate between widgets\n");
    printf("- Press Ctrl+C to exit\n\n");
    
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
