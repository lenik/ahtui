#include "../../include/ahtui.h"

// Forward declarations for core widget functions
widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height);
void ahtui_destroy_widget(widget_t *widget);

static void slider_render(widget_t *widget) {
    slider_data_t *data = (slider_data_t*)widget->data;
    if (!data) {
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
    
    // Calculate slider position
    int range = data->max_value - data->min_value;
    int position = 0;
    if (range > 0) {
        position = ((data->current_value - data->min_value) * (data->track_width - 1)) / range;
    }
    
    printf("[");
    for (int i = 0; i < data->track_width; i++) {
        if (i == position) {
            printf("█");
        } else {
            printf("─");
        }
    }
    printf("] %d", data->current_value);
}

static void slider_event_handler(widget_t *widget, event_t *event) {
    slider_data_t *data = (slider_data_t*)widget->data;
    
    if (event->type == EVENT_KEY_PRESS) {
        bool value_changed = false;
        
        if (event->data.key.key == 27) { // Arrow keys start with ESC
            // This is a simplified arrow key detection
            // In a full implementation, you'd need to read the full escape sequence
        } else if (event->data.key.key == '+' || event->data.key.key == '=' || 
                   event->data.key.key == 'l' || event->data.key.key == 'L') {
            if (data->current_value < data->max_value) {
                data->current_value++;
                value_changed = true;
            }
        } else if (event->data.key.key == '-' || event->data.key.key == '_' ||
                   event->data.key.key == 'h' || event->data.key.key == 'H') {
            if (data->current_value > data->min_value) {
                data->current_value--;
                value_changed = true;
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
        
        if (value_changed && data->on_change) {
            data->on_change(widget, event);
        }
    } else if (event->type == EVENT_MOUSE_CLICK && event->data.mouse.pressed) {
        // Calculate new value based on mouse position within slider
        int widget_abs_x = widget->parent_window ? widget->parent_window->x + widget->x + 1 : widget->x;
        if (widget->parent_container) {
            widget_abs_x = widget->parent_container->content_x + widget->x;
        }
        
        int click_pos = event->data.mouse.x - widget_abs_x - 1; // Account for '[' character
        if (click_pos >= 0 && click_pos < data->track_width) {
            int range = data->max_value - data->min_value;
            int new_value = data->min_value + (click_pos * range) / (data->track_width - 1);
            if (new_value != data->current_value) {
                data->current_value = new_value;
                if (data->on_change) {
                    data->on_change(widget, event);
                }
            }
        }
    }
}

widget_t* ahtui_create_slider(int x, int y, int width, int min_val, int max_val, int current_val, event_handler_t on_change) {
    widget_t *widget = ahtui_create_widget(WIDGET_SLIDER, x, y, width, 1);
    if (!widget) {
        return NULL;
    }
    
    slider_data_t *data = malloc(sizeof(slider_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->min_value = min_val;
    data->max_value = max_val;
    data->current_value = (current_val < min_val) ? min_val : 
                         (current_val > max_val) ? max_val : current_val;
    data->track_width = width - 10; // Reserve space for brackets and value display
    if (data->track_width < 5) {
        data->track_width = 5;
    }
    data->on_change = on_change;
    
    widget->data = data;
    widget->render = slider_render;
    widget->event_handler = slider_event_handler;
    
    return widget;
}

void slider_destroy(widget_t *widget) {
    if (widget && widget->data) {
        free(widget->data);
    }
}
