#include "../../include/ahtui.h"

// Forward declarations for core widget functions
widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height);
void ahtui_destroy_widget(widget_t *widget);

static void radiobutton_render(widget_t *widget) {
    radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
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
    
    printf("(%c) %s", data->selected ? '*' : ' ', data->label);
}

static void radiobutton_event_handler(widget_t *widget, event_t *event) {
    radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
    
    if (event->type == EVENT_KEY_PRESS) {
        if (event->data.key.key == '\n' || event->data.key.key == '\r' || event->data.key.key == ' ') {
            if (!data->selected) {
                // Deselect other radio buttons in the same group
                if (widget->parent_window && data->group) {
                    widget_t *current = widget->parent_window->widgets;
                    while (current) {
                        if (current->type == WIDGET_RADIOBUTTON && current != widget) {
                            radiobutton_data_t *other_data = (radiobutton_data_t*)current->data;
                            if (other_data && other_data->group && 
                                strcmp(other_data->group, data->group) == 0) {
                                other_data->selected = false;
                            }
                        }
                        current = current->next;
                    }
                }
                
                data->selected = true;
                if (data->on_change) {
                    data->on_change(widget, event);
                }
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
        if (!data->selected) {
            // Deselect other radio buttons in the same group
            if (widget->parent_window && data->group) {
                widget_t *current = widget->parent_window->widgets;
                while (current) {
                    if (current->type == WIDGET_RADIOBUTTON && current != widget) {
                        radiobutton_data_t *other_data = (radiobutton_data_t*)current->data;
                        if (other_data && other_data->group && 
                            strcmp(other_data->group, data->group) == 0) {
                            other_data->selected = false;
                        }
                    }
                    current = current->next;
                }
            }
            
            data->selected = true;
            if (data->on_change) {
                data->on_change(widget, event);
            }
        }
    }
}

widget_t* ahtui_create_radiobutton(int x, int y, const char *label, const char *group, bool selected, event_handler_t on_change) {
    int width = label ? strlen(label) + 4 : 6;
    widget_t *widget = ahtui_create_widget(WIDGET_RADIOBUTTON, x, y, width, 1);
    if (!widget) {
        return NULL;
    }
    
    radiobutton_data_t *data = malloc(sizeof(radiobutton_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    if (label) {
        data->label = malloc(strlen(label) + 1);
        strcpy(data->label, label);
    } else {
        data->label = malloc(12);
        strcpy(data->label, "Radio Button");
    }
    
    if (group) {
        data->group = malloc(strlen(group) + 1);
        strcpy(data->group, group);
    } else {
        data->group = malloc(8);
        strcpy(data->group, "default");
    }
    
    data->selected = selected;
    data->on_change = on_change;
    
    widget->data = data;
    widget->render = radiobutton_render;
    widget->event_handler = radiobutton_event_handler;
    
    return widget;
}

void radiobutton_destroy(widget_t *widget) {
    if (widget && widget->data) {
        radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
        if (data->label) {
            free(data->label);
        }
        if (data->group) {
            free(data->group);
        }
        free(widget->data);
    }
}
