#include "../../include/ahtui.h"

// Forward declarations for core widget functions
widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height);
void ahtui_destroy_widget(widget_t *widget);

static void button_render(widget_t *widget) {
    button_data_t *data = (button_data_t*)widget->data;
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
        printf("[%s]", data->label);
    } else {
        printf(" %s ", data->label);
    }
}

static void button_event_handler(widget_t *widget, event_t *event) {
    button_data_t *data = (button_data_t*)widget->data;
    
    if (event->type == EVENT_KEY_PRESS) {
        if (event->data.key.key == '\n' || event->data.key.key == '\r' || event->data.key.key == ' ') {
            if (data && data->on_click) {
                data->on_click(widget, event);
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
        // Handle mouse click on button
        if (data && data->on_click) {
            data->on_click(widget, event);
        }
    }
}

widget_t* ahtui_create_button(int x, int y, const char *label, event_handler_t on_click) {
    int width = label ? strlen(label) + 2 : 4;
    widget_t *widget = ahtui_create_widget(WIDGET_BUTTON, x, y, width, 1);
    if (!widget) {
        return NULL;
    }
    
    button_data_t *data = malloc(sizeof(button_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    if (label) {
        data->label = malloc(strlen(label) + 1);
        strcpy(data->label, label);
    } else {
        data->label = malloc(7);
        strcpy(data->label, "Button");
    }
    
    data->on_click = on_click;
    
    widget->data = data;
    widget->render = button_render;
    widget->event_handler = button_event_handler;
    
    return widget;
}

void button_destroy(widget_t *widget) {
    if (widget && widget->data) {
        button_data_t *data = (button_data_t*)widget->data;
        if (data->label) {
            free(data->label);
        }
        free(widget->data);
    }
}
