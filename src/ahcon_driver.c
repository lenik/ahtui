#include "../include/ahcon_driver.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <unistd.h>

static bool ahcon_initialized = false;
static int saved_state = -1;

void ahcon_driver_init(void) {
    if (ahcon_initialized) {
        return;
    }
    
    // Initialize console with fallback implementations
    printf("\033[?1049h");  // Enable alternate screen buffer
    printf("\033[?1000h");  // Enable mouse tracking
    printf("\033[?1002h");  // Enable button event tracking
    printf("\033[2J");      // Clear screen
    printf("\033[H");       // Move cursor to home
    fflush(stdout);
    
    ahcon_initialized = true;
}

void ahcon_driver_shutdown(void) {
    if (!ahcon_initialized) {
        return;
    }
    
    // Restore normal screen buffer and disable mouse
    printf("\033[?1002l");  // Disable button event tracking
    printf("\033[?1000l");  // Disable mouse tracking
    printf("\033[?1049l");  // Restore screen buffer
    fflush(stdout);
    
    ahcon_initialized = false;
}

void ahcon_driver_clear_screen(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void ahcon_driver_get_screen_size(int *width, int *height) {
    // Fallback to default size
    if (width) *width = 80;
    if (height) *height = 24;
}

void ahcon_driver_move_cursor(int x, int y) {
    printf("\033[%d;%dH", y + 1, x + 1);
    fflush(stdout);
}

void ahcon_driver_get_cursor_position(int *x, int *y) {
    // Fallback if not supported
    if (x) *x = 0;
    if (y) *y = 0;
}

void ahcon_driver_save_cursor(void) {
    printf("\033[s");
    fflush(stdout);
}

void ahcon_driver_restore_cursor(void) {
    printf("\033[u");
    fflush(stdout);
}

void ahcon_driver_write_text(const char *text) {
    if (text) {
        printf("%s", text);
    }
}

void ahcon_driver_write_char(char c) {
    putchar(c);
}

void ahcon_driver_set_color(int fg, int bg) {
    // Use printf for color control until ahcon API is clarified
    printf("\033[%d;%dm", 30 + fg, 40 + bg);
}

void ahcon_driver_set_attributes(int attrs) {
    // Use printf for attributes until ahcon API is clarified
    if (attrs & ATTR_BOLD) printf("\033[1m");
    if (attrs & ATTR_UNDERLINE) printf("\033[4m");
}

void ahcon_driver_reset_attributes(void) {
    printf("\033[0m");
}

event_t ahcon_driver_poll_event(void) {
    event_t event = {0};
    
    // Simple fallback event polling using getchar with timeout
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    
    timeout.tv_sec = 0;
    timeout.tv_usec = 1000; // 1ms timeout
    
    int result = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout);
    
    if (result > 0 && FD_ISSET(STDIN_FILENO, &readfds)) {
        int ch = getchar();
        if (ch != EOF) {
            if (ch == 3) { // Ctrl+C
                event.type = EVENT_QUIT;
            } else {
                event.type = EVENT_KEY_PRESS;
                event.data.key.key = ch;
                event.data.key.ctrl = false;
                event.data.key.alt = false;
                event.data.key.shift = false;
            }
        }
    } else {
        event.type = EVENT_NONE;
    }
    
    return event;
}

int ahcon_driver_key_available(void) {
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    
    timeout.tv_sec = 0;
    timeout.tv_usec = 0; // No timeout for availability check
    
    return select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout) > 0;
}

void ahcon_driver_enable_mouse(bool enable) {
    if (enable) {
        printf("\033[?1000h\033[?1002h"); // Enable mouse tracking
    } else {
        printf("\033[?1002l\033[?1000l"); // Disable mouse tracking
    }
    fflush(stdout);
}

event_t ahcon_key_to_event(int key, int key_type) {
    event_t event = {0};
    event.type = EVENT_KEY_PRESS;
    
    // Handle special keys
    switch (key_type) {
        case KEY_TYPE_NORMAL:
            event.data.key.key = key;
            break;
            
        case KEY_TYPE_ARROW:
            switch (key) {
                case KEY_UP:
                    event.data.key.key = 27; // ESC sequence start
                    break;
                case KEY_DOWN:
                    event.data.key.key = 27;
                    break;
                case KEY_LEFT:
                    event.data.key.key = 27;
                    break;
                case KEY_RIGHT:
                    event.data.key.key = 27;
                    break;
                default:
                    event.data.key.key = key;
                    break;
            }
            break;
            
        case KEY_TYPE_FUNCTION:
            event.data.key.key = key;
            break;
            
        case KEY_TYPE_SPECIAL:
            switch (key) {
                case KEY_TAB:
                    event.data.key.key = '\t';
                    break;
                case KEY_ENTER:
                    event.data.key.key = '\r';
                    break;
                case KEY_BACKSPACE:
                    event.data.key.key = 8;
                    break;
                case KEY_DELETE:
                    event.data.key.key = 127;
                    break;
                case KEY_ESCAPE:
                    event.data.key.key = 27;
                    break;
                default:
                    event.data.key.key = key;
                    break;
            }
            break;
            
        default:
            event.data.key.key = key;
            break;
    }
    
    // Set modifier flags (would need additional ahcon support)
    event.data.key.ctrl = false;
    event.data.key.alt = false;
    event.data.key.shift = false;
    
    // Handle Ctrl+C as quit event
    if (event.data.key.key == 3) {
        event.type = EVENT_QUIT;
    }
    
    return event;
}

event_t ahcon_mouse_to_event(int x, int y, int buttons, int event_type) {
    event_t event = {0};
    
    switch (event_type) {
        case MOUSE_PRESS:
            event.type = EVENT_MOUSE_CLICK;
            event.data.mouse.pressed = true;
            break;
        case MOUSE_RELEASE:
            event.type = EVENT_MOUSE_RELEASE;
            event.data.mouse.pressed = false;
            break;
        case MOUSE_MOVE:
            event.type = EVENT_MOUSE_MOVE;
            event.data.mouse.pressed = false;
            break;
        case MOUSE_SCROLL:
            event.type = EVENT_MOUSE_MOVE; // Treat scroll as move for now
            event.data.mouse.pressed = false;
            break;
        default:
            event.type = EVENT_NONE;
            return event;
    }
    
    event.data.mouse.x = x;
    event.data.mouse.y = y;
    
    // Convert ahcon button flags to ahTui button number
    if (buttons & MOUSE_LEFT) {
        event.data.mouse.button = 0;
    } else if (buttons & MOUSE_RIGHT) {
        event.data.mouse.button = 1;
    } else if (buttons & MOUSE_MIDDLE) {
        event.data.mouse.button = 2;
    } else {
        event.data.mouse.button = 0;
    }
    
    event.data.mouse.double_click = false; // Would need additional tracking
    
    return event;
}

void ahcon_driver_save_state(void) {
    // Save cursor position as fallback
    printf("\033[s");
    fflush(stdout);
}

void ahcon_driver_restore_state(void) {
    // Restore cursor position as fallback
    printf("\033[u");
    fflush(stdout);
}

void ahcon_driver_set_title(const char *title) {
    if (title) {
        printf("\033]0;%s\007", title);  // Set terminal title using escape sequence
        fflush(stdout);
    }
}

void ahcon_driver_set_alternate_screen(bool enable) {
    if (enable) {
        printf("\033[?1049h");  // Enable alternate screen
    } else {
        printf("\033[?1049l");  // Disable alternate screen
    }
    fflush(stdout);
}

void ahcon_driver_beep(void) {
    printf("\a");  // Use ASCII bell character as fallback
    fflush(stdout);
}
