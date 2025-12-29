#include "../../include/ahtui.h"

// Forward declarations for core widget functions
widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height);
void ahtui_destroy_widget(widget_t *widget);

static void checkbox_render(widget_t *widget) {
    checkbox_data_t *data = (checkbox_data_t*)widget->data;
    if (!data || !data->label) {
        return;
    }
    
    int abs_x = widget->parent_window ? widget->parent_window->x + widget->x + 1 : widget->x;
    int abs_y = widget->parent_window ? widget->parent_window->y + widget->y + 1 : widget->y;
    
    if (widget->parent_container) {
        abs_x = widget->parent_container->content_x + widget->x;
        abs_y = widget->parent_container->content_y + widget->y;
    }
    
    ahtui_move_cursor(abs_x, abs_y);
    
    if (widget->focused) {
        printf(">");
    } else {
        printf(" ");
    }
    
    printf("[%c] %s", data->checked ? 'X' : ' ', data->label);
}

static void checkbox_event_handler(widget_t *widget, event_t *event) {
    checkbox_data_t *data = (checkbox_data_t*)widget->data;
    
    if (event->type == EVENT_KEY_PRESS) {
        if (event->data.key.key == '\n' || event->data.key.key == '\r' || event->data.key.key == ' ') {
            data->checked = !data->checked;
            if (data->on_change) {
                data->on_change(widget, event);
            }
        } else if (event->data.key.key == '\t') {
            if (widget->parent_window) {
                widget_t *current = widget->parent_window->widgets;
                widget_t *next_widget = NULL;
                bool found_current = false;
                
                while (current) {
                    if (found_current && current->enabled) {
                        next_widget = current;
                        break;
                    }
                    if (current == widget) {
                        found_current = true;
                    }
                    current = current->next;
                }
                
                if (!next_widget) {
                    current = widget->parent_window->widgets;
                    while (current && current != widget) {
                        if (current->enabled) {
                            next_widget = current;
                            break;
                        }
                        current = current->next;
                    }
                }
                
                if (next_widget) {
                    widget->focused = false;
                    next_widget->focused = true;
                    widget->parent_window->focused_widget = next_widget;
                }
            }
        }
    } else if (event->type == EVENT_MOUSE_CLICK && event->data.mouse.pressed) {
        data->checked = !data->checked;
        if (data->on_change) {
            data->on_change(widget, event);
        }
    }
}

widget_t* ahtui_create_checkbox(int x, int y, const char *label, bool checked, event_handler_t on_change) {
    int width = label ? strlen(label) + 4 : 6;
    widget_t *widget = ahtui_create_widget(WIDGET_CHECKBOX, x, y, width, 1);
    if (!widget) {
        return NULL;
    }
    
    checkbox_data_t *data = malloc(sizeof(checkbox_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    if (label) {
        data->label = malloc(strlen(label) + 1);
        strcpy(data->label, label);
    } else {
        data->label = malloc(8);
        strcpy(data->label, "Checkbox");
    }
    
    data->checked = checked;
    data->on_change = on_change;
    
    widget->data = data;
    widget->render = checkbox_render;
    widget->event_handler = checkbox_event_handler;
    
    return widget;
}

void checkbox_destroy(widget_t *widget) {
    if (widget && widget->data) {
        checkbox_data_t *data = (checkbox_data_t*)widget->data;
        if (data->label) {
            free(data->label);
        }
        free(widget->data);
    }
}
