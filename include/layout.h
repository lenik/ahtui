#ifndef LAYOUT_H
#define LAYOUT_H

#include <stdbool.h>

typedef struct widget_s widget_t;
typedef struct container_s container_t;

typedef enum {
    LAYOUT_NONE = 0,
    LAYOUT_LINEAR,
    LAYOUT_GRID,
    LAYOUT_FORM,
    LAYOUT_STACK,
    LAYOUT_FLEX
} layout_type_t;

typedef enum {
    DIRECTION_HORIZONTAL = 0,
    DIRECTION_VERTICAL
} layout_direction_t;

typedef enum {
    ALIGN_START = 0,
    ALIGN_CENTER,
    ALIGN_END,
    ALIGN_STRETCH
} layout_align_t;

typedef enum {
    JUSTIFY_START = 0,
    JUSTIFY_CENTER,
    JUSTIFY_END,
    JUSTIFY_SPACE_BETWEEN,
    JUSTIFY_SPACE_AROUND,
    JUSTIFY_SPACE_EVENLY
} layout_justify_t;

typedef struct layout_props_s {
    int margin_top, margin_right, margin_bottom, margin_left;
    int padding_top, padding_right, padding_bottom, padding_left;
    int min_width, min_height;
    int max_width, max_height;
    int flex_grow, flex_shrink;
    int flex_basis;
} layout_props_t;

typedef struct {
    layout_direction_t direction;
    layout_align_t align_items;
    layout_justify_t justify_content;
    int spacing;
    bool wrap;
} linear_layout_t;

typedef struct {
    int columns;
    int rows;
    int column_spacing;
    int row_spacing;
    int *column_widths;
    int *row_heights;
} grid_layout_t;

typedef struct {
    int label_width;
    int field_spacing;
    int row_spacing;
    layout_align_t label_align;
} form_layout_t;

typedef struct {
    int active_index;
    bool show_all;
} stack_layout_t;

typedef struct {
    layout_direction_t direction;
    layout_align_t align_items;
    layout_justify_t justify_content;
    bool wrap;
    layout_align_t align_content;
} flex_layout_t;

typedef struct layout_s {
    layout_type_t type;
    void *data;
    void (*calculate)(struct layout_s *layout, container_t *container);
} layout_t;

layout_t* layout_create_linear(layout_direction_t direction, int spacing);
layout_t* layout_create_grid(int columns, int rows, int col_spacing, int row_spacing);
layout_t* layout_create_form(int label_width, int field_spacing, int row_spacing);
layout_t* layout_create_stack(int active_index);
layout_t* layout_create_flex(layout_direction_t direction, bool wrap);

void layout_destroy(layout_t *layout);
void layout_calculate(layout_t *layout, container_t *container);
void layout_calculate_positions(layout_t *layout, container_t *container);

layout_props_t* layout_get_widget_props(widget_t *widget);
void layout_set_widget_props(widget_t *widget, layout_props_t *props);

void layout_set_margin(widget_t *widget, int top, int right, int bottom, int left);
void layout_set_padding(widget_t *widget, int top, int right, int bottom, int left);
void layout_set_flex(widget_t *widget, int grow, int shrink, int basis);

// Layout type-specific functions
void linear_layout_destroy(layout_t *layout);
void grid_layout_destroy(layout_t *layout);
void form_layout_destroy(layout_t *layout);
void stack_layout_destroy(layout_t *layout);
void flex_layout_destroy(layout_t *layout);
void stack_layout_set_active(layout_t *layout, int index);

#endif
