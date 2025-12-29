#include "../include/ahtui.h"
#include "../include/container.h"
#include "../include/layout.h"

void container_destroy(container_t *container) {
    if (!container) {
        return;
    }
    
    // Destroy all child widgets
    widget_t *child = container->children;
    while (child) {
        widget_t *next = child->next;
        ahtui_destroy_widget(child);
        child = next;
    }
    
    // Destroy layout if present
    if (container->layout) {
        layout_destroy(container->layout);
    }
    
    // Destroy type-specific data
    switch (container->type) {
        case CONTAINER_DIV:
            div_destroy(container);
            break;
        case CONTAINER_FRAME:
            frame_destroy(container);
            break;
        default:
            if (container->type_data) {
                free(container->type_data);
            }
            break;
    }
    
    free(container);
}

void container_add_child(container_t *container, widget_t *widget) {
    if (!container || !widget) {
        return;
    }
    
    widget->parent_container = container;
    
    if (!container->children) {
        container->children = widget;
    } else {
        widget_t *current = container->children;
        while (current->next) {
            current = current->next;
        }
        current->next = widget;
    }
    
    container->child_count++;
    
    // Recalculate layout if present
    if (container->layout) {
        layout_calculate_positions(container->layout, container);
    }
}

void container_remove_child(container_t *container, widget_t *widget) {
    if (!container || !widget || !container->children) {
        return;
    }
    
    if (container->children == widget) {
        container->children = widget->next;
        widget->next = NULL;
        widget->parent_container = NULL;
        container->child_count--;
        return;
    }
    
    widget_t *current = container->children;
    while (current->next) {
        if (current->next == widget) {
            current->next = widget->next;
            widget->next = NULL;
            widget->parent_container = NULL;
            container->child_count--;
            break;
        }
        current = current->next;
    }
    
    // Recalculate layout if present
    if (container->layout) {
        layout_calculate_positions(container->layout, container);
    }
}

void container_set_layout(container_t *container, layout_t *layout) {
    if (!container) {
        return;
    }
    
    // Destroy old layout if present
    if (container->layout) {
        layout_destroy(container->layout);
    }
    
    container->layout = layout;
    
    // Calculate positions with new layout
    if (layout) {
        layout_calculate_positions(layout, container);
    }
}

void container_render(container_t *container) {
    if (!container || !container->visible || !container->render) {
        return;
    }
    
    container->render(container);
}

void container_set_position(container_t *container, int x, int y) {
    if (!container) {
        return;
    }
    
    container->x = x;
    container->y = y;
    
    // Recalculate content area
    if (container->calculate_content_area) {
        container->calculate_content_area(container);
    }
    
    // Recalculate layout
    if (container->layout) {
        layout_calculate_positions(container->layout, container);
    }
}

void container_set_size(container_t *container, int width, int height) {
    if (!container) {
        return;
    }
    
    container->width = width;
    container->height = height;
    
    // Recalculate content area
    if (container->calculate_content_area) {
        container->calculate_content_area(container);
    }
    
    // Recalculate layout
    if (container->layout) {
        layout_calculate_positions(container->layout, container);
    }
}

// Container implementations are now in separate files
