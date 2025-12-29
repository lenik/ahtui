#include "../../include/ahtui.h"
#include "../../include/layout.h"
#include "../../include/container.h"

typedef struct {
    layout_direction_t direction;
    int spacing;
    layout_align_t alignment;
    bool wrap;
} linear_layout_data_t;

static void linear_layout_calculate(layout_t *layout, container_t *container) {
    if (!layout || !container || !layout->data) {
        return;
    }
    
    linear_layout_data_t *data = (linear_layout_data_t*)layout->data;
    widget_t *child = container->children;
    
    int current_x = 0;
    int current_y = 0;
    int max_height = 0;
    int max_width = 0;
    
    while (child) {
        if (child->visible) {
            // Apply margins
            layout_props_t *props = child->layout_props;
            int margin_left = props ? props->margin_left : 0;
            int margin_top = props ? props->margin_top : 0;
            int margin_right = props ? props->margin_right : 0;
            int margin_bottom = props ? props->margin_bottom : 0;
            
            if (data->direction == DIRECTION_HORIZONTAL) {
                child->x = current_x + margin_left;
                child->y = current_y + margin_top;
                
                current_x += child->width + margin_left + margin_right + data->spacing;
                max_height = (child->height + margin_top + margin_bottom > max_height) ? 
                           child->height + margin_top + margin_bottom : max_height;
            } else { // DIRECTION_VERTICAL
                child->x = current_x + margin_left;
                child->y = current_y + margin_top;
                
                current_y += child->height + margin_top + margin_bottom + data->spacing;
                max_width = (child->width + margin_left + margin_right > max_width) ? 
                          child->width + margin_left + margin_right : max_width;
            }
        }
        child = child->next;
    }
}

layout_t* layout_create_linear(layout_direction_t direction, int spacing) {
    layout_t *layout = malloc(sizeof(layout_t));
    if (!layout) {
        return NULL;
    }
    
    linear_layout_data_t *data = malloc(sizeof(linear_layout_data_t));
    if (!data) {
        free(layout);
        return NULL;
    }
    
    layout->type = LAYOUT_LINEAR;
    data->direction = direction;
    data->spacing = spacing;
    data->alignment = ALIGN_START;
    data->wrap = false;
    
    layout->data = data;
    layout->calculate = linear_layout_calculate;
    
    return layout;
}

void linear_layout_destroy(layout_t *layout) {
    if (layout && layout->data) {
        free(layout->data);
    }
}
