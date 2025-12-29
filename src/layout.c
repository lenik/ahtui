#include "../include/ahtui.h"
#include "../include/layout.h"
#include "../include/container.h"

void layout_destroy(layout_t *layout) {
    if (!layout) {
        return;
    }
    
    switch (layout->type) {
        case LAYOUT_LINEAR:
            linear_layout_destroy(layout);
            break;
        case LAYOUT_GRID:
            grid_layout_destroy(layout);
            break;
        case LAYOUT_FORM:
            form_layout_destroy(layout);
            break;
        case LAYOUT_STACK:
            stack_layout_destroy(layout);
            break;
        case LAYOUT_FLEX:
            flex_layout_destroy(layout);
            break;
        default:
            if (layout->data) {
                free(layout->data);
            }
            break;
    }
    
    free(layout);
}

void layout_calculate_positions(layout_t *layout, container_t *container) {
    if (!layout || !container || !layout->calculate) {
        return;
    }
    
    layout->calculate(layout, container);
}

// Widget layout properties management
layout_props_t* layout_create_props(void) {
    layout_props_t *props = malloc(sizeof(layout_props_t));
    if (!props) {
        return NULL;
    }
    
    // Initialize with default values
    props->margin_top = 0;
    props->margin_right = 0;
    props->margin_bottom = 0;
    props->margin_left = 0;
    props->padding_top = 0;
    props->padding_right = 0;
    props->padding_bottom = 0;
    props->padding_left = 0;
    props->flex_grow = 0;
    props->flex_shrink = 1;
    props->flex_basis = -1; // Auto
    
    return props;
}

void layout_set_margin(widget_t *widget, int top, int right, int bottom, int left) {
    if (!widget) {
        return;
    }
    
    if (!widget->layout_props) {
        widget->layout_props = layout_create_props();
        if (!widget->layout_props) {
            return;
        }
    }
    
    widget->layout_props->margin_top = top;
    widget->layout_props->margin_right = right;
    widget->layout_props->margin_bottom = bottom;
    widget->layout_props->margin_left = left;
}

void layout_set_padding(widget_t *widget, int top, int right, int bottom, int left) {
    if (!widget) {
        return;
    }
    
    if (!widget->layout_props) {
        widget->layout_props = layout_create_props();
        if (!widget->layout_props) {
            return;
        }
    }
    
    widget->layout_props->padding_top = top;
    widget->layout_props->padding_right = right;
    widget->layout_props->padding_bottom = bottom;
    widget->layout_props->padding_left = left;
}

void layout_set_flex(widget_t *widget, int grow, int shrink, int basis) {
    if (!widget) {
        return;
    }
    
    if (!widget->layout_props) {
        widget->layout_props = layout_create_props();
        if (!widget->layout_props) {
            return;
        }
    }
    
    widget->layout_props->flex_grow = grow >= 0 ? grow : 0;
    widget->layout_props->flex_shrink = shrink >= 0 ? shrink : 1;
    widget->layout_props->flex_basis = basis;
}

// Layout implementations are now in separate files
