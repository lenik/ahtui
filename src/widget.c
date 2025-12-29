#include "../include/ahtui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare strdup if not available
#ifndef _GNU_SOURCE
char *strdup(const char *s);
#endif

widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height) {
    widget_t *widget = malloc(sizeof(widget_t));
    if (!widget) return NULL;
    
    widget->type = type;
    widget->x = x;
    widget->y = y;
    widget->width = width;
    widget->height = height;
    widget->visible = true;
    widget->enabled = true;
    widget->focused = false;
    widget->id = NULL;
    widget->data = NULL;
    widget->render = NULL;
    widget->event_handler = NULL;
    widget->parent_window = NULL;
    widget->parent_container = NULL;
    widget->next = NULL;
    widget->layout_props = NULL;
    
    return widget;
}

void ahtui_destroy_widget(widget_t *widget) {
    if (!widget) return;
    
    // Free widget-specific data based on type
    if (widget->data) {
        switch (widget->type) {
            case WIDGET_BUTTON: {
                button_data_t *data = (button_data_t*)widget->data;
                if (data->label) free(data->label);
                break;
            }
            case WIDGET_TEXTBOX: {
                textbox_data_t *data = (textbox_data_t*)widget->data;
                if (data->text) free(data->text);
                break;
            }
            case WIDGET_LABEL: {
                label_data_t *data = (label_data_t*)widget->data;
                if (data->text) free(data->text);
                break;
            }
            case WIDGET_CHECKBOX: {
                checkbox_data_t *data = (checkbox_data_t*)widget->data;
                if (data->label) free(data->label);
                break;
            }
            case WIDGET_RADIOBUTTON: {
                radiobutton_data_t *data = (radiobutton_data_t*)widget->data;
                if (data->label) free(data->label);
                if (data->group) free(data->group);
                break;
            }
            case WIDGET_SLIDER: {
                // slider_data_t has no dynamically allocated members
                break;
            }
            default:
                break;
        }
        free(widget->data);
    }
    
    if (widget->id) free(widget->id);
    if (widget->layout_props) free(widget->layout_props);
    
    free(widget);
}

void ahtui_add_widget_to_window(window_t *window, widget_t *widget) {
    if (!window || !widget) return;
    
    widget->parent_window = window;
    widget->next = window->widgets;
    window->widgets = widget;
    window->widget_count++;
    
    // Set focus to first widget if no widget is focused
    if (!window->focused_widget && widget->enabled) {
        window->focused_widget = widget;
        widget->focused = true;
    }
}

void ahtui_render_widget(widget_t *widget) {
    if (!widget || !widget->visible || !widget->render) return;
    widget->render(widget);
}

// Widget creation functions that were missing implementations
widget_t* ahtui_create_button(int x, int y, const char *label, event_handler_t on_click) {
    widget_t *widget = ahtui_create_widget(WIDGET_BUTTON, x, y, strlen(label) + 4, 3);
    if (!widget) return NULL;
    
    button_data_t *data = malloc(sizeof(button_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->label = label ? strdup(label) : strdup("");
    data->on_click = on_click;
    
    widget->data = data;
    // widget->render = button_render; // Will be set by button.c
    // widget->event_handler = button_event_handler; // Will be set by button.c
    
    return widget;
}

widget_t* ahtui_create_textbox(int x, int y, int width, const char *initial_text) {
    widget_t *widget = ahtui_create_widget(WIDGET_TEXTBOX, x, y, width, 1);
    if (!widget) return NULL;
    
    textbox_data_t *data = malloc(sizeof(textbox_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->text = initial_text ? strdup(initial_text) : strdup("");
    data->max_length = width * 4; // Default max length
    data->cursor_pos = strlen(data->text);
    
    widget->data = data;
    // widget->render = textbox_render; // Will be set by textbox.c
    // widget->event_handler = textbox_event_handler; // Will be set by textbox.c
    
    return widget;
}

widget_t* ahtui_create_label(int x, int y, const char *text) {
    widget_t *widget = ahtui_create_widget(WIDGET_LABEL, x, y, text ? strlen(text) : 0, 1);
    if (!widget) return NULL;
    
    label_data_t *data = malloc(sizeof(label_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->text = text ? strdup(text) : strdup("");
    
    widget->data = data;
    // widget->render = label_render; // Will be set by label.c
    
    return widget;
}

widget_t* ahtui_create_checkbox(int x, int y, const char *label, bool checked, event_handler_t on_change) {
    widget_t *widget = ahtui_create_widget(WIDGET_CHECKBOX, x, y, (label ? strlen(label) : 0) + 4, 1);
    if (!widget) return NULL;
    
    checkbox_data_t *data = malloc(sizeof(checkbox_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->label = label ? strdup(label) : strdup("");
    data->checked = checked;
    data->on_change = on_change;
    
    widget->data = data;
    // widget->render = checkbox_render; // Will be set by checkbox.c
    // widget->event_handler = checkbox_event_handler; // Will be set by checkbox.c
    
    return widget;
}

widget_t* ahtui_create_radiobutton(int x, int y, const char *label, const char *group, bool selected, event_handler_t on_change) {
    widget_t *widget = ahtui_create_widget(WIDGET_RADIOBUTTON, x, y, (label ? strlen(label) : 0) + 4, 1);
    if (!widget) return NULL;
    
    radiobutton_data_t *data = malloc(sizeof(radiobutton_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->label = label ? strdup(label) : strdup("");
    data->group = group ? strdup(group) : strdup("");
    data->selected = selected;
    data->on_change = on_change;
    
    widget->data = data;
    // widget->render = radiobutton_render; // Will be set by radiobutton.c
    // widget->event_handler = radiobutton_event_handler; // Will be set by radiobutton.c
    
    return widget;
}

widget_t* ahtui_create_slider(int x, int y, int width, int min_val, int max_val, int current_val, event_handler_t on_change) {
    widget_t *widget = ahtui_create_widget(WIDGET_SLIDER, x, y, width, 1);
    if (!widget) return NULL;
    
    slider_data_t *data = malloc(sizeof(slider_data_t));
    if (!data) {
        ahtui_destroy_widget(widget);
        return NULL;
    }
    
    data->min_value = min_val;
    data->max_value = max_val;
    data->current_value = current_val;
    data->track_width = width;
    data->on_change = on_change;
    
    widget->data = data;
    // widget->render = slider_render; // Will be set by slider.c
    // widget->event_handler = slider_event_handler; // Will be set by slider.c
    
    return widget;
}

// Container widget creation function
widget_t* ahtui_create_container_widget(container_t *container) {
    if (!container) return NULL;
    
    widget_t *widget = ahtui_create_widget(WIDGET_CONTAINER, container->x, container->y, 
                                          container->width, container->height);
    if (!widget) return NULL;
    
    widget->data = container;
    container->parent_window = NULL; // Will be set when added to window
    
    return widget;
}

