#include "../../include/ahtui.h"
#include "../../include/layout.h"
#include "../../include/container.h"

typedef struct {
    int active_index;
    bool show_all;
    int z_order_offset;
} stack_layout_data_t;

static void stack_layout_calculate(layout_t *layout, container_t *container) {
    if (!layout || !container || !layout->data) {
        return;
    }
    
    stack_layout_data_t *data = (stack_layout_data_t*)layout->data;
    widget_t *child = container->children;
    
    int index = 0;
    
    while (child) {
        if (child->visible) {
            layout_props_t *props = child->layout_props;
            int margin_left = props ? props->margin_left : 0;
            int margin_top = props ? props->margin_top : 0;
            
            // All widgets positioned at the same location (stacked)
            child->x = margin_left;
            child->y = margin_top;
            
            // Only show active widget unless show_all is enabled
            if (!data->show_all) {
                child->visible = (index == data->active_index);
            }
            
            index++;
        }
        child = child->next;
    }
}

layout_t* layout_create_stack(int active_index) {
    layout_t *layout = malloc(sizeof(layout_t));
    if (!layout) {
        return NULL;
    }
    
    stack_layout_data_t *data = malloc(sizeof(stack_layout_data_t));
    if (!data) {
        free(layout);
        return NULL;
    }
    
    layout->type = LAYOUT_STACK;
    data->active_index = active_index >= 0 ? active_index : 0;
    data->show_all = false;
    data->z_order_offset = 0;
    
    layout->data = data;
    layout->calculate = stack_layout_calculate;
    
    return layout;
}

void stack_layout_set_active(layout_t *layout, int index) {
    if (layout && layout->data && layout->type == LAYOUT_STACK) {
        stack_layout_data_t *data = (stack_layout_data_t*)layout->data;
        data->active_index = index >= 0 ? index : 0;
    }
}

void stack_layout_destroy(layout_t *layout) {
    if (layout && layout->data) {
        free(layout->data);
    }
}
