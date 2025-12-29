#ifndef AHTUI_H
#define AHTUI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/select.h>
    #include <time.h>
#endif

typedef enum {
    EVENT_NONE = 0,
    EVENT_KEY_PRESS,
    EVENT_MOUSE_CLICK,
    EVENT_MOUSE_MOVE,
    EVENT_MOUSE_DRAG,
    EVENT_MOUSE_RELEASE,
    EVENT_WINDOW_RESIZE,
    EVENT_QUIT
} event_type_t;

typedef struct {
    event_type_t type;
    union {
        struct {
            int key;
            bool ctrl;
            bool alt;
            bool shift;
        } key;
        struct {
            int x, y;
            int button;
            bool pressed;
            bool double_click;
        } mouse;
        struct {
            int width, height;
        } resize;
    } data;
} event_t;

typedef struct widget_s widget_t;
typedef struct window_s window_t;

typedef void (*event_handler_t)(widget_t *widget, event_t *event);
typedef void (*render_func_t)(widget_t *widget);
typedef void (*property_change_listener_t)(const char *property_name, void *new_val, void *old_val, void *context);

typedef struct {
    char *label;
    event_handler_t on_click;
} button_data_t;

typedef struct {
    char *text;
    int max_length;
    int cursor_pos;
} textbox_data_t;

typedef struct {
    char *text;
} label_data_t;

typedef struct {
    char *label;
    bool checked;
    event_handler_t on_change;
} checkbox_data_t;

typedef struct {
    char *label;
    char *group;
    bool selected;
    event_handler_t on_change;
} radiobutton_data_t;

typedef struct {
    int min_value;
    int max_value;
    int current_value;
    int track_width;
    event_handler_t on_change;
} slider_data_t;

typedef struct {
    char *caption;
    bool show_border;
} frame_data_t;

typedef enum {
    WIDGET_BUTTON = 0,
    WIDGET_TEXTBOX,
    WIDGET_LABEL,
    WIDGET_CHECKBOX,
    WIDGET_RADIOBUTTON,
    WIDGET_SLIDER,
    WIDGET_LIST,
    WIDGET_MENU,
    WIDGET_CONTAINER
} widget_type_t;

struct widget_s {
    widget_type_t type;
    int x, y, width, height;
    bool visible;
    bool enabled;
    bool focused;
    char *id;
    void *data;
    render_func_t render;
    event_handler_t event_handler;
    window_t *parent_window;
    struct container_s *parent_container;
    widget_t *next;
    struct layout_props_s *layout_props;
};

struct window_s {
    int x, y, width, height;
    bool visible;
    bool active;
    char *title;
    widget_t *widgets;
    int widget_count;
    widget_t *focused_widget;
    window_t *next;
    struct container_s *container;
};

typedef struct {
    bool running;
    window_t *windows;
    window_t *active_window;
    int window_count;
} application_t;

extern application_t *g_app;

void ahtui_init(void);
void ahtui_cleanup(void);
void ahtui_run(void);
void ahtui_quit(void);

event_t ahtui_poll_event(void);
void ahtui_dispatch_event(event_t *event);

window_t* ahtui_create_window(int x, int y, int width, int height, const char *title);
void ahtui_destroy_window(window_t *window);
void ahtui_show_window(window_t *window);
void ahtui_hide_window(window_t *window);
void ahtui_render_window(window_t *window);

widget_t* ahtui_create_widget(widget_type_t type, int x, int y, int width, int height);
void ahtui_destroy_widget(widget_t *widget);
void ahtui_add_widget_to_window(window_t *window, widget_t *widget);
void ahtui_render_widget(widget_t *widget);

widget_t* ahtui_create_button(int x, int y, const char *label, event_handler_t on_click);
widget_t* ahtui_create_textbox(int x, int y, int width, const char *initial_text);
widget_t* ahtui_create_label(int x, int y, const char *text);
widget_t* ahtui_create_checkbox(int x, int y, const char *label, bool checked, event_handler_t on_change);
widget_t* ahtui_create_radiobutton(int x, int y, const char *label, const char *group, bool selected, event_handler_t on_change);
widget_t* ahtui_create_slider(int x, int y, int width, int min_val, int max_val, int current_val, event_handler_t on_change);

void ahtui_clear_screen(void);
void ahtui_move_cursor(int x, int y);
void ahtui_set_color(int fg, int bg);
void ahtui_reset_color(void);

#include "layout.h"
#include "container.h"
#include "mvvm.h"

widget_t* ahtui_create_container_widget(container_t *container);
container_t* ahtui_create_div_container(int x, int y, int width, int height);
container_t* ahtui_create_frame_container(int x, int y, int width, int height, const char *caption);

#endif
