#include "../../include/ahtui.h"

// Forward declarations for core widget functions
widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height);
void ahtui_destroy_widget(widget_t *widget);

static void label_render(widget_t *widget) {
    label_data_t *data = (label_data_t*)widget->data;
    if (!data || !data->text) {
        return;
    }
    
    int abs_x = widget->parent_window ? widget->parent_window->x + widget->x + 1 : widget->x;
    int abs_y = widget->parent_window ? widget->parent_window->y + widget->y + 1 : widget->y;
    
    if (widget->parent_container) {
        abs_x = widget->parent_container->content_x + widget->x;
        abs_y = widget->parent_container->content_y + widget->y;
    }
    
    ahtui_move_cursor(abs_x, abs_y);
    printf("%s", data->text);
}

static void label_event_handler(widget_t *widget, event_t *event) {
    // Labels don't handle events by default, but we provide tab navigation
    if (event->type == EVENT_KEY_PRESS && event->data.key.key == '\t') {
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
}

widget_t* ahtui_create_label(int x, int y, const char *text) {
    int width = text ? strlen(text) : 5;
    widget_t *widget = ahtui_create_widget(WIDGET_LABEL, x, y, width, 1);
    if (!widget) {
        return NULL;
    }
    
    label_data_t *data = malloc(sizeof(label_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    if (text) {
        data->text = malloc(strlen(text) + 1);
        strcpy(data->text, text);
    } else {
        data->text = malloc(6);
        strcpy(data->text, "Label");
    }
    
    widget->data = data;
    widget->render = label_render;
    widget->event_handler = label_event_handler;
    
    return widget;
}

void label_destroy(widget_t *widget) {
    if (widget && widget->data) {
        label_data_t *data = (label_data_t*)widget->data;
        if (data->text) {
            free(data->text);
        }
        free(widget->data);
    }
}
