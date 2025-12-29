#include "../include/ahtui.h"
#include "../include/ahcon_driver.h"

application_t *g_app = NULL;


static void setup_terminal(void) {
    // Initialize ahcon console driver
    ahcon_driver_init();
    ahcon_driver_enable_mouse(true);
    ahcon_driver_clear_screen();
}

static void restore_terminal(void) {
    // Shutdown ahcon console driver
    ahcon_driver_shutdown();
}

void ahtui_init(void) {
    if (g_app != NULL) {
        return;
    }
    
    g_app = malloc(sizeof(application_t));
    if (!g_app) {
        fprintf(stderr, "Failed to allocate application structure\n");
        exit(1);
    }
    
    g_app->running = true;
    g_app->windows = NULL;
    g_app->active_window = NULL;
    g_app->window_count = 0;
    
    setup_terminal();
}

void ahtui_cleanup(void) {
    if (!g_app) {
        return;
    }
    
    window_t *window = g_app->windows;
    while (window) {
        window_t *next = window->next;
        ahtui_destroy_window(window);
        window = next;
    }
    
    restore_terminal();
    free(g_app);
    g_app = NULL;
}

void ahtui_run(void) {
    if (!g_app) {
        fprintf(stderr, "Application not initialized\n");
        return;
    }
    
    while (g_app->running) {
        event_t event = ahtui_poll_event();
        if (event.type != EVENT_NONE) {
            ahtui_dispatch_event(&event);
        }
        
        window_t *window = g_app->windows;
        while (window) {
            if (window->visible) {
                ahtui_render_window(window);
            }
            window = window->next;
        }
        
        fflush(stdout);
        
#ifdef _WIN32
        Sleep(16);
#else
        sleep(0);
#endif
    }
}

void ahtui_quit(void) {
    if (g_app) {
        g_app->running = false;
    }
}

event_t ahtui_poll_event(void) {
    // Use ahcon driver for event polling
    return ahcon_driver_poll_event();
}

static widget_t* find_widget_at_position(window_t *window, int x, int y) {
    if (!window || !window->visible) {
        return NULL;
    }
    
    // Check if position is within window bounds
    if (x < window->x || x >= window->x + window->width ||
        y < window->y || y >= window->y + window->height) {
        return NULL;
    }
    
    // Search through widgets
    widget_t *widget = window->widgets;
    while (widget) {
        if (widget->visible && widget->enabled) {
            int widget_abs_x = window->x + widget->x + 1;
            int widget_abs_y = window->y + widget->y + 1;
            
            // Adjust for container positioning
            if (widget->parent_container) {
                widget_abs_x = widget->parent_container->content_x + widget->x;
                widget_abs_y = widget->parent_container->content_y + widget->y;
            }
            
            if (x >= widget_abs_x && x < widget_abs_x + widget->width &&
                y >= widget_abs_y && y < widget_abs_y + widget->height) {
                return widget;
            }
        }
        widget = widget->next;
    }
    
    return NULL;
}

void ahtui_dispatch_event(event_t *event) {
    if (!g_app || !event) {
        return;
    }
    
    if (event->type == EVENT_QUIT) {
        ahtui_quit();
        return;
    }
    
    // Handle mouse events
    if (event->type == EVENT_MOUSE_CLICK || event->type == EVENT_MOUSE_RELEASE) {
        // Find which window contains the mouse position
        window_t *target_window = NULL;
        window_t *window = g_app->windows;
        
        while (window) {
            if (window->visible && 
                event->data.mouse.x >= window->x && 
                event->data.mouse.x < window->x + window->width &&
                event->data.mouse.y >= window->y && 
                event->data.mouse.y < window->y + window->height) {
                target_window = window;
                break;
            }
            window = window->next;
        }
        
        if (target_window) {
            // Make this window active if it isn't already
            if (g_app->active_window != target_window) {
                if (g_app->active_window) {
                    g_app->active_window->active = false;
                }
                g_app->active_window = target_window;
                target_window->active = true;
            }
            
            // Find widget at mouse position
            widget_t *target_widget = find_widget_at_position(target_window, 
                                                            event->data.mouse.x, 
                                                            event->data.mouse.y);
            
            if (target_widget) {
                // Change focus to clicked widget
                if (target_window->focused_widget != target_widget) {
                    if (target_window->focused_widget) {
                        target_window->focused_widget->focused = false;
                    }
                    target_window->focused_widget = target_widget;
                    target_widget->focused = true;
                }
                
                // Dispatch event to widget
                if (target_widget->event_handler) {
                    target_widget->event_handler(target_widget, event);
                }
            }
        }
        return;
    }
    
    // Handle keyboard events - send to focused widget
    if (g_app->active_window && g_app->active_window->focused_widget) {
        widget_t *widget = g_app->active_window->focused_widget;
        if (widget->event_handler) {
            widget->event_handler(widget, event);
        }
    }
}

void ahtui_clear_screen(void) {
    ahcon_driver_clear_screen();
}

void ahtui_move_cursor(int x, int y) {
    ahcon_driver_move_cursor(x, y);
}

void ahtui_set_color(int fg, int bg) {
    ahcon_driver_set_color(fg, bg);
}

void ahtui_reset_color(void) {
    ahcon_driver_reset_attributes();
}
