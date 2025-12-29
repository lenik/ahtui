#include "../../include/ahtui.h"
#include "../../include/layout.h"
#include "../../include/container.h"

typedef struct {
    int columns;
    int rows;
    int column_spacing;
    int row_spacing;
    bool auto_size;
} grid_layout_data_t;

static void grid_layout_calculate(layout_t *layout, container_t *container) {
    if (!layout || !container || !layout->data) {
        return;
    }
    
    grid_layout_data_t *data = (grid_layout_data_t*)layout->data;
    widget_t *child = container->children;
    
    int cell_width = (container->content_width - (data->columns - 1) * data->column_spacing) / data->columns;
    int cell_height = (container->content_height - (data->rows - 1) * data->row_spacing) / data->rows;
    
    int current_col = 0;
    int current_row = 0;
    
    while (child && current_row < data->rows) {
        if (child->visible) {
            // Apply margins
            layout_props_t *props = child->layout_props;
            int margin_left = props ? props->margin_left : 0;
            int margin_top = props ? props->margin_top : 0;
            
            child->x = current_col * (cell_width + data->column_spacing) + margin_left;
            child->y = current_row * (cell_height + data->row_spacing) + margin_top;
            
            // Auto-size widget to fit cell if enabled
            if (data->auto_size) {
                child->width = cell_width - margin_left - (props ? props->margin_right : 0);
                child->height = cell_height - margin_top - (props ? props->margin_bottom : 0);
            }
            
            current_col++;
            if (current_col >= data->columns) {
                current_col = 0;
                current_row++;
            }
        }
        child = child->next;
    }
}

layout_t* layout_create_grid(int columns, int rows, int column_spacing, int row_spacing) {
    layout_t *layout = malloc(sizeof(layout_t));
    if (!layout) {
        return NULL;
    }
    
    grid_layout_data_t *data = malloc(sizeof(grid_layout_data_t));
    if (!data) {
        free(layout);
        return NULL;
    }
    
    layout->type = LAYOUT_GRID;
    data->columns = columns > 0 ? columns : 1;
    data->rows = rows > 0 ? rows : 1;
    data->column_spacing = column_spacing;
    data->row_spacing = row_spacing;
    data->auto_size = true;
    
    layout->data = data;
    layout->calculate = grid_layout_calculate;
    
    return layout;
}

void grid_layout_destroy(layout_t *layout) {
    if (layout && layout->data) {
        free(layout->data);
    }
}
