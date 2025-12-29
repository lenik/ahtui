#include "../../include/ahtui.h"

// Forward declarations for core widget functions
widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height);
void ahtui_destroy_widget(widget_t *widget);

static void textbox_render(widget_t *widget) {
    textbox_data_t *data = (textbox_data_t*)widget->data;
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
        printf("[");
    } else {
        printf(" ");
    }
    
    int display_width = widget->width - 2;
    if (data->text && strlen(data->text) > 0) {
        int text_len = strlen(data->text);
        if (text_len > display_width) {
            printf("%-*.*s", display_width, display_width, data->text);
        } else {
            printf("%-*s", display_width, data->text);
        }
    } else {
        for (int i = 0; i < display_width; i++) {
            printf(" ");
        }
    }
    
    if (widget->focused) {
        printf("]");
    } else {
        printf(" ");
    }
}

static void textbox_event_handler(widget_t *widget, event_t *event) {
    textbox_data_t *data = (textbox_data_t*)widget->data;
    
    if (event->type == EVENT_KEY_PRESS) {
        if (event->data.key.key == '\t') {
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
        } else if (event->data.key.key == 127 || event->data.key.key == 8) { // Backspace
            if (data->text && strlen(data->text) > 0) {
                int len = strlen(data->text);
                data->text[len - 1] = '\0';
            }
        } else if (event->data.key.key >= 32 && event->data.key.key <= 126) { // Printable characters
            if (data->text) {
                int len = strlen(data->text);
                if (len < data->max_length - 1) {
                    data->text[len] = event->data.key.key;
                    data->text[len + 1] = '\0';
                }
            }
        }
    } else if (event->type == EVENT_MOUSE_CLICK && event->data.mouse.pressed) {
        // Focus the textbox on mouse click
        if (widget->parent_window && widget->parent_window->focused_widget != widget) {
            if (widget->parent_window->focused_widget) {
                widget->parent_window->focused_widget->focused = false;
            }
            widget->focused = true;
            widget->parent_window->focused_widget = widget;
        }
    }
}

widget_t* ahtui_create_textbox(int x, int y, int width, const char *initial_text) {
    widget_t *widget = ahtui_create_widget(WIDGET_TEXTBOX, x, y, width, 1);
    if (!widget) {
        return NULL;
    }
    
    textbox_data_t *data = malloc(sizeof(textbox_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->max_length = width * 4; // Allow for longer text than display width
    data->text = malloc(data->max_length);
    data->cursor_pos = 0;
    
    if (initial_text) {
        strncpy(data->text, initial_text, data->max_length - 1);
        data->text[data->max_length - 1] = '\0';
    } else {
        data->text[0] = '\0';
    }
    
    widget->data = data;
    widget->render = textbox_render;
    widget->event_handler = textbox_event_handler;
    
    return widget;
}

void textbox_destroy(widget_t *widget) {
    if (widget && widget->data) {
        textbox_data_t *data = (textbox_data_t*)widget->data;
        if (data->text) {
            free(data->text);
        }
        free(widget->data);
    }
}
