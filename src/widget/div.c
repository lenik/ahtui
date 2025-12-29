#include "../../include/ahtui.h"
#include "../../include/container.h"

// Forward declarations for core widget functions
void ahtui_render_widget(widget_t *widget);

typedef struct {
    bool show_background;
} div_data_t;

static void div_calculate_content_area(container_t *container) {
    if (!container) return;
    
    container->content_x = container->x;
    container->content_y = container->y;
    container->content_width = container->width;
    container->content_height = container->height;
}

static void div_render(container_t *container) {
    if (!container || !container->visible) {
        return;
    }
    
    // Div containers don't render borders, just their children
    widget_t *child = container->children;
    while (child) {
        if (child->visible) {
            ahtui_render_widget(child);
        }
        child = child->next;
    }
}

container_t* ahtui_create_div_container(int x, int y, int width, int height) {
    container_t *container = malloc(sizeof(container_t));
    if (!container) {
        return NULL;
    }
    
    container->type = CONTAINER_DIV;
    container->x = x;
    container->y = y;
    container->width = width;
    container->height = height;
    container->visible = true;
    container->children = NULL;
    container->child_count = 0;
    container->layout = NULL;
    container->parent_window = NULL;
    
    div_data_t *data = malloc(sizeof(div_data_t));
    if (!data) {
        free(container);
        return NULL;
    }
    
    data->show_background = false;
    container->type_data = data;
    
    container->render = div_render;
    container->calculate_content_area = div_calculate_content_area;
    
    // Calculate initial content area
    div_calculate_content_area(container);
    
    return container;
}

void div_destroy(container_t *container) {
    if (container && container->type_data) {
        free(container->type_data);
    }
}
