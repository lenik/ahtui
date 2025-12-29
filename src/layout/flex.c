#include "../../include/ahtui.h"
#include "../../include/layout.h"
#include "../../include/container.h"

typedef struct {
    layout_direction_t direction;
    bool wrap;
    layout_justify_t justify_content;
    layout_align_t align_items;
} flex_layout_data_t;

static void flex_layout_calculate(layout_t *layout, container_t *container) {
    if (!layout || !container || !layout->data) {
        return;
    }
    
    flex_layout_data_t *data = (flex_layout_data_t*)layout->data;
    widget_t *child = container->children;
    
    // Calculate total flex grow and shrink values
    int total_flex_grow = 0;
    int total_flex_shrink = 0;
    int total_fixed_size = 0;
    int child_count = 0;
    
    widget_t *temp = child;
    while (temp) {
        if (temp->visible) {
            layout_props_t *props = temp->layout_props;
            if (props) {
                total_flex_grow += props->flex_grow;
                total_flex_shrink += props->flex_shrink;
                if (props->flex_basis >= 0) {
                    total_fixed_size += props->flex_basis;
                } else {
                    total_fixed_size += (data->direction == DIRECTION_HORIZONTAL) ? 
                                      temp->width : temp->height;
                }
            } else {
                total_fixed_size += (data->direction == DIRECTION_HORIZONTAL) ? 
                                  temp->width : temp->height;
            }
            child_count++;
        }
        temp = temp->next;
    }
    
    int available_space = (data->direction == DIRECTION_HORIZONTAL) ? 
                         container->content_width : container->content_height;
    int remaining_space = available_space - total_fixed_size;
    
    int current_pos = 0;
    
    while (child) {
        if (child->visible) {
            layout_props_t *props = child->layout_props;
            int margin_left = props ? props->margin_left : 0;
            int margin_top = props ? props->margin_top : 0;
            
            int flex_size = 0;
            if (props && total_flex_grow > 0 && remaining_space > 0) {
                flex_size = (remaining_space * props->flex_grow) / total_flex_grow;
            }
            
            if (data->direction == DIRECTION_HORIZONTAL) {
                child->x = current_pos + margin_left;
                child->y = margin_top;
                
                int child_width = child->width + flex_size;
                if (props && props->flex_basis >= 0) {
                    child_width = props->flex_basis + flex_size;
                }
                child->width = child_width;
                current_pos += child_width + margin_left + (props ? props->margin_right : 0);
            } else { // DIRECTION_VERTICAL
                child->x = margin_left;
                child->y = current_pos + margin_top;
                
                int child_height = child->height + flex_size;
                if (props && props->flex_basis >= 0) {
                    child_height = props->flex_basis + flex_size;
                }
                child->height = child_height;
                current_pos += child_height + margin_top + (props ? props->margin_bottom : 0);
            }
        }
        child = child->next;
    }
}

layout_t* layout_create_flex(layout_direction_t direction, bool wrap) {
    layout_t *layout = malloc(sizeof(layout_t));
    if (!layout) {
        return NULL;
    }
    
    flex_layout_data_t *data = malloc(sizeof(flex_layout_data_t));
    if (!data) {
        free(layout);
        return NULL;
    }
    
    layout->type = LAYOUT_FLEX;
    data->direction = direction;
    data->wrap = wrap;
    data->justify_content = JUSTIFY_START;
    data->align_items = ALIGN_START;
    
    layout->data = data;
    layout->calculate = flex_layout_calculate;
    
    return layout;
}

void flex_layout_destroy(layout_t *layout) {
    if (layout && layout->data) {
        free(layout->data);
    }
}
