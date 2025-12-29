#include "../include/ahtui.h"

typedef struct {
    int x;
    int y;
} position_t;

typedef struct {
    widget_t *x_label;
    widget_t *y_label;
    widget_t *x_textbox;
    widget_t *y_textbox;
    widget_t *update_button;
    widget_t *pointer_display;
} pos_view_context_t;

static model_t *pos_model = NULL;
static viewmodel_t *pos_viewmodel = NULL;
static view_t *pos_view = NULL;
static pos_view_context_t view_context = {0};

typedef struct {
    char *text;
} label_data_t;

typedef struct {
    char *text;
    int max_length;
    int cursor_pos;
} textbox_data_t;

void update_position_display(void *ui_context, const char *property_name, void *value) {
    pos_view_context_t *ctx = (pos_view_context_t*)ui_context;
    
    if (strcmp(property_name, "x") == 0) {
        int *x_val = (int*)value;
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "X: %d", *x_val);
        
        if (ctx->x_label && ctx->x_label->data) {
            label_data_t *label_data = (label_data_t*)ctx->x_label->data;
            free(label_data->text);
            label_data->text = malloc(strlen(buffer) + 1);
            strcpy(label_data->text, buffer);
        }
    } else if (strcmp(property_name, "y") == 0) {
        int *y_val = (int*)value;
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "Y: %d", *y_val);
        
        if (ctx->y_label && ctx->y_label->data) {
            label_data_t *label_data = (label_data_t*)ctx->y_label->data;
            free(label_data->text);
            label_data->text = malloc(strlen(buffer) + 1);
            strcpy(label_data->text, buffer);
        }
    }
}

void on_update_button_click(widget_t *widget, event_t *event) {
    textbox_data_t *x_data = (textbox_data_t*)view_context.x_textbox->data;
    textbox_data_t *y_data = (textbox_data_t*)view_context.y_textbox->data;
    
    if (x_data && x_data->text && y_data && y_data->text) {
        int new_x = atoi(x_data->text);
        int new_y = atoi(y_data->text);
        
        mvvm_set_property(pos_model, "x", &new_x);
        mvvm_set_property(pos_model, "y", &new_y);
    }
}

void on_quit_button_click(widget_t *widget, event_t *event) {
    ahtui_quit();
}

int main() {
    ahtui_init();
    
    window_t *main_window = ahtui_create_window(5, 2, 60, 20, "Position Demo - MVVM Architecture");
    ahtui_show_window(main_window);
    
    pos_model = mvvm_create_model("PositionModel");
    
    int initial_x = 100;
    int initial_y = 200;
    mvvm_add_property(pos_model, "x", &initial_x, sizeof(int));
    mvvm_add_property(pos_model, "y", &initial_y, sizeof(int));
    
    pos_viewmodel = mvvm_create_viewmodel("PositionViewModel", pos_model);
    
    pos_view = mvvm_create_view("PositionView", &view_context, update_position_display);
    
    mvvm_bind_view_to_viewmodel(pos_view, pos_viewmodel);
    
    view_context.x_label = ahtui_create_label(2, 2, "X: 100");
    view_context.y_label = ahtui_create_label(2, 3, "Y: 200");
    
    widget_t *x_input_label = ahtui_create_label(2, 5, "Enter X:");
    view_context.x_textbox = ahtui_create_textbox(12, 5, 15, "100");
    
    widget_t *y_input_label = ahtui_create_label(2, 6, "Enter Y:");
    view_context.y_textbox = ahtui_create_textbox(12, 6, 15, "200");
    
    view_context.update_button = ahtui_create_button(2, 8, "Update Position", on_update_button_click);
    widget_t *quit_button = ahtui_create_button(20, 8, "Quit", on_quit_button_click);
    
    widget_t *instructions = ahtui_create_label(2, 10, "Instructions:");
    widget_t *inst1 = ahtui_create_label(2, 11, "1. Modify X and Y values in text boxes");
    widget_t *inst2 = ahtui_create_label(2, 12, "2. Press 'Update Position' to see MVVM in action");
    widget_t *inst3 = ahtui_create_label(2, 13, "3. Watch the labels update automatically!");
    widget_t *inst4 = ahtui_create_label(2, 14, "4. Use TAB to navigate, ENTER/SPACE to activate");
    
    ahtui_add_widget_to_window(main_window, view_context.x_label);
    ahtui_add_widget_to_window(main_window, view_context.y_label);
    ahtui_add_widget_to_window(main_window, x_input_label);
    ahtui_add_widget_to_window(main_window, view_context.x_textbox);
    ahtui_add_widget_to_window(main_window, y_input_label);
    ahtui_add_widget_to_window(main_window, view_context.y_textbox);
    ahtui_add_widget_to_window(main_window, view_context.update_button);
    ahtui_add_widget_to_window(main_window, quit_button);
    ahtui_add_widget_to_window(main_window, instructions);
    ahtui_add_widget_to_window(main_window, inst1);
    ahtui_add_widget_to_window(main_window, inst2);
    ahtui_add_widget_to_window(main_window, inst3);
    ahtui_add_widget_to_window(main_window, inst4);
    
    ahtui_run();
    
    mvvm_destroy_view(pos_view);
    mvvm_destroy_viewmodel(pos_viewmodel);
    mvvm_destroy_model(pos_model);
    
    ahtui_cleanup();
    
    return 0;
}
