#include "../include/ahtui.h"
#include "../include/container.h"

window_t* ahtui_create_window(int x, int y, int width, int height, const char *title) {
    window_t *window = malloc(sizeof(window_t));
    if (!window) {
        return NULL;
    }
    
    window->x = x;
    window->y = y;
    window->width = width;
    window->height = height;
    window->visible = false;
    window->active = false;
    window->widgets = NULL;
    window->widget_count = 0;
    window->focused_widget = NULL;
    window->next = NULL;
    
    if (title) {
        window->title = malloc(strlen(title) + 1);
        strcpy(window->title, title);
    } else {
        window->title = NULL;
    }
    
    if (g_app) {
        window->next = g_app->windows;
        g_app->windows = window;
        g_app->window_count++;
        
        if (!g_app->active_window) {
            g_app->active_window = window;
            window->active = true;
        }
    }
    
    return window;
}

void ahtui_destroy_window(window_t *window) {
    if (!window) {
        return;
    }
    
    widget_t *widget = window->widgets;
    while (widget) {
        widget_t *next = widget->next;
        ahtui_destroy_widget(widget);
        widget = next;
    }
    
    if (window->title) {
        free(window->title);
    }
    
    if (g_app) {
        if (g_app->windows == window) {
            g_app->windows = window->next;
        } else {
            window_t *prev = g_app->windows;
            while (prev && prev->next != window) {
                prev = prev->next;
            }
            if (prev) {
                prev->next = window->next;
            }
        }
        
        if (g_app->active_window == window) {
            g_app->active_window = g_app->windows;
            if (g_app->active_window) {
                g_app->active_window->active = true;
            }
        }
        
        g_app->window_count--;
    }
    
    free(window);
}

void ahtui_show_window(window_t *window) {
    if (window) {
        window->visible = true;
    }
}

void ahtui_hide_window(window_t *window) {
    if (window) {
        window->visible = false;
    }
}

void ahtui_render_window(window_t *window) {
    if (!window || !window->visible) {
        return;
    }
    
    ahtui_move_cursor(window->x, window->y);
    
    printf("┌");
    for (int i = 0; i < window->width - 2; i++) {
        printf("─");
    }
    printf("┐");
    
    if (window->title) {
        int title_len = strlen(window->title);
        int title_x = window->x + (window->width - title_len) / 2;
        ahtui_move_cursor(title_x, window->y);
        printf(" %s ", window->title);
    }
    
    for (int i = 1; i < window->height - 1; i++) {
        ahtui_move_cursor(window->x, window->y + i);
        printf("│");
        for (int j = 1; j < window->width - 1; j++) {
            printf(" ");
        }
        printf("│");
    }
    
    ahtui_move_cursor(window->x, window->y + window->height - 1);
    printf("└");
    for (int i = 0; i < window->width - 2; i++) {
        printf("─");
    }
    printf("┘");
    
    widget_t *widget = window->widgets;
    while (widget) {
        if (widget->visible) {
            ahtui_render_widget(widget);
        }
        widget = widget->next;
    }
}
