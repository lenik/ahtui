#include "../../include/ahtui.h"
#include "../../include/layout.h"
#include "../../include/container.h"

typedef struct {
    int label_width;
    int field_spacing;
    int row_spacing;
    layout_align_t label_alignment;
} form_layout_data_t;

static void form_layout_calculate(layout_t *layout, container_t *container) {
    if (!layout || !container || !layout->data) {
        return;
    }
    
    form_layout_data_t *data = (form_layout_data_t*)layout->data;
    widget_t *child = container->children;
    
    int current_y = 0;
    bool is_label = true; // Alternate between label and field
    
    while (child) {
        if (child->visible) {
            layout_props_t *props = child->layout_props;
            int margin_left = props ? props->margin_left : 0;
            int margin_top = props ? props->margin_top : 0;
            int margin_bottom = props ? props->margin_bottom : 0;
            
            if (is_label) {
                // Position label
                child->x = margin_left;
                child->y = current_y + margin_top;
                
                // Ensure label fits in designated width
                if (child->width > data->label_width) {
                    child->width = data->label_width;
                }
            } else {
                // Position field next to label
                child->x = data->label_width + data->field_spacing + margin_left;
                child->y = current_y + margin_top;
                
                // Move to next row after field
                current_y += child->height + margin_top + margin_bottom + data->row_spacing;
            }
            
            is_label = !is_label;
        }
        child = child->next;
    }
}

layout_t* layout_create_form(int label_width, int field_spacing, int row_spacing) {
    layout_t *layout = malloc(sizeof(layout_t));
    if (!layout) {
        return NULL;
    }
    
    form_layout_data_t *data = malloc(sizeof(form_layout_data_t));
    if (!data) {
        free(layout);
        return NULL;
    }
    
    layout->type = LAYOUT_FORM;
    data->label_width = label_width > 0 ? label_width : 10;
    data->field_spacing = field_spacing;
    data->row_spacing = row_spacing;
    data->label_alignment = ALIGN_START;
    
    layout->data = data;
    layout->calculate = form_layout_calculate;
    
    return layout;
}

void form_layout_destroy(layout_t *layout) {
    if (layout && layout->data) {
        free(layout->data);
    }
}
