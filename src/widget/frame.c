#include "../../include/ahtui.h"
#include "../../include/container.h"

// Forward declaration for ahtui_render_widget
void ahtui_render_widget(widget_t *widget);

static void frame_calculate_content_area(container_t *container) {
    if (!container) return;
    
    frame_data_t *frame_data = (frame_data_t*)container->type_data;
    if (!frame_data || !frame_data->show_border) {
        container->content_x = container->x;
        container->content_y = container->y;
        container->content_width = container->width;
        container->content_height = container->height;
    } else {
        container->content_x = container->x + 1;
        container->content_y = container->y + 1;
        container->content_width = container->width - 2;
        container->content_height = container->height - 2;
    }
}

static void frame_render(container_t *container) {
    if (!container || !container->visible) {
        return;
    }
    
    frame_data_t *frame_data = (frame_data_t*)container->type_data;
    if (!frame_data) {
        return;
    }
    
    if (frame_data->show_border) {
        ahtui_move_cursor(container->x, container->y);
        
        printf("┌");
        for (int i = 0; i < container->width - 2; i++) {
            printf("─");
        }
        printf("┐");
        
        if (frame_data->caption) {
            int caption_len = strlen(frame_data->caption);
            int caption_x = container->x + (container->width - caption_len - 2) / 2;
            ahtui_move_cursor(caption_x, container->y);
            printf(" %s ", frame_data->caption);
        }
        
        for (int i = 1; i < container->height - 1; i++) {
            ahtui_move_cursor(container->x, container->y + i);
            printf("│");
            ahtui_move_cursor(container->x + container->width - 1, container->y + i);
            printf("│");
        }
        
        ahtui_move_cursor(container->x, container->y + container->height - 1);
        printf("└");
        for (int i = 0; i < container->width - 2; i++) {
            printf("─");
        }
        printf("┘");
    }
    
    // Render children
    widget_t *child = container->children;
    while (child) {
        if (child->visible) {
            ahtui_render_widget(child);
        }
        child = child->next;
    }
}

container_t* ahtui_create_frame_container(int x, int y, int width, int height, const char *caption) {
    container_t *container = malloc(sizeof(container_t));
    if (!container) {
        return NULL;
    }
    
    container->type = CONTAINER_FRAME;
    container->x = x;
    container->y = y;
    container->width = width;
    container->height = height;
    container->visible = true;
    container->children = NULL;
    container->child_count = 0;
    container->layout = NULL;
    container->parent_window = NULL;
    
    frame_data_t *data = malloc(sizeof(frame_data_t));
    if (!data) {
        free(container);
        return NULL;
    }
    
    data->show_border = true;
    if (caption) {
        data->caption = malloc(strlen(caption) + 1);
        strcpy(data->caption, caption);
    } else {
        data->caption = NULL;
    }
    
    container->type_data = data;
    container->render = frame_render;
    container->calculate_content_area = frame_calculate_content_area;
    
    // Calculate initial content area
    frame_calculate_content_area(container);
    
    return container;
}

void frame_destroy(container_t *container) {
    if (container && container->type_data) {
        frame_data_t *data = (frame_data_t*)container->type_data;
        if (data->caption) {
            free(data->caption);
        }
        free(container->type_data);
    }
}
