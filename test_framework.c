#include "include/ahtui.h"
#include <stdio.h>

void test_button_click(widget_t *widget, event_t *event) {
    (void)widget; (void)event;
    printf("Test button clicked - framework working!\n");
    ahtui_quit();
}

int main() {
    printf("Testing ahTui framework...\n");
    
    // Test basic initialization
    ahtui_init();
    if (!g_app) {
        printf("FAILED: Application initialization\n");
        return 1;
    }
    printf("✓ Application initialized\n");
    
    // Test window creation
    window_t *window = ahtui_create_window(10, 5, 40, 15, "Test Window");
    if (!window) {
        printf("FAILED: Window creation\n");
        ahtui_cleanup();
        return 1;
    }
    printf("✓ Window created\n");
    
    // Test widget creation
    widget_t *button = ahtui_create_button(5, 5, "Test Button", test_button_click);
    widget_t *label = ahtui_create_label(5, 7, "Framework Test");
    widget_t *textbox = ahtui_create_textbox(5, 9, 20, "Hello ahTui!");
    
    if (!button || !label || !textbox) {
        printf("FAILED: Widget creation\n");
        ahtui_cleanup();
        return 1;
    }
    printf("✓ Widgets created\n");
    
    // Test adding widgets to window
    ahtui_add_widget_to_window(window, button);
    ahtui_add_widget_to_window(window, label);
    ahtui_add_widget_to_window(window, textbox);
    printf("✓ Widgets added to window\n");
    
    // Test MVVM components
    model_t *test_model = mvvm_create_model("TestModel");
    if (!test_model) {
        printf("FAILED: Model creation\n");
        ahtui_cleanup();
        return 1;
    }
    
    int test_value = 42;
    mvvm_add_property(test_model, "test_prop", &test_value, sizeof(int));
    
    int *retrieved_value = (int*)mvvm_get_property(test_model, "test_prop");
    if (!retrieved_value || *retrieved_value != 42) {
        printf("FAILED: Property get/set\n");
        mvvm_destroy_model(test_model);
        ahtui_cleanup();
        return 1;
    }
    printf("✓ MVVM Model and properties working\n");
    
    // Test property change
    int new_value = 100;
    mvvm_set_property(test_model, "test_prop", &new_value);
    retrieved_value = (int*)mvvm_get_property(test_model, "test_prop");
    if (!retrieved_value || *retrieved_value != 100) {
        printf("FAILED: Property change\n");
        mvvm_destroy_model(test_model);
        ahtui_cleanup();
        return 1;
    }
    printf("✓ Property binding working\n");
    
    mvvm_destroy_model(test_model);
    
    ahtui_show_window(window);
    printf("✓ All tests passed!\n");
    printf("\nPress Ctrl+C to exit or interact with the test UI...\n");
    
    // Run for a short time to test the message loop
    ahtui_run();
    
    ahtui_cleanup();
    printf("✓ Framework cleanup completed\n");
    
    return 0;
}
