#ifndef CONTAINER_H
#define CONTAINER_H

#include "layout.h"
#include <stdbool.h>

typedef struct widget_s widget_t;
typedef struct layout_s layout_t;

typedef enum {
    CONTAINER_DIV = 0,
    CONTAINER_FRAME,
    CONTAINER_WINDOW
} container_type_t;

typedef struct container_s {
    container_type_t type;
    int x, y, width, height;
    int content_x, content_y, content_width, content_height;
    bool visible;
    bool enabled;
    char *id;
    
    widget_t *children;
    int child_count;
    
    layout_t *layout;
    
    struct container_s *parent;
    struct container_s *next;
    struct window_s *parent_window;
    
    void *type_data;
    
    void (*render)(struct container_s *container);
    void (*calculate_content_area)(struct container_s *container);
    void (*add_child)(struct container_s *container, widget_t *child);
    void (*remove_child)(struct container_s *container, widget_t *child);
} container_t;

// frame_data_t is defined in widget/frame.c

container_t* container_create(container_type_t type, int x, int y, int width, int height);
void container_destroy(container_t *container);

container_t* container_create_div(int x, int y, int width, int height);
container_t* container_create_frame(int x, int y, int width, int height, const char *caption);

void container_set_layout(container_t *container, layout_t *layout);
void container_add_child(container_t *container, widget_t *child);
void container_remove_child(container_t *container, widget_t *child);

void container_render(container_t *container);
void container_calculate_layout(container_t *container);

void container_set_position(container_t *container, int x, int y);
void container_set_size(container_t *container, int width, int height);

// Container type-specific functions
void div_destroy(container_t *container);
void frame_destroy(container_t *container);

widget_t* container_find_child_by_id(container_t *container, const char *id);
container_t* container_find_container_by_id(container_t *root, const char *id);

void frame_set_caption(container_t *frame, const char *caption);
void frame_set_border_style(container_t *frame, int style);

#endif
