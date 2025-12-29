#ifndef AHCON_DRIVER_H
#define AHCON_DRIVER_H

#include "ahcon.h"
#include "ahtui.h"

/**
 * ahCon Driver for ahTui Framework
 * 
 * This module provides the integration layer between ahTui and ahcon,
 * replacing direct terminal handling with ahcon's portable console API.
 */

// Console driver initialization and cleanup
void ahcon_driver_init(void);
void ahcon_driver_shutdown(void);

// Screen management
void ahcon_driver_clear_screen(void);
void ahcon_driver_get_screen_size(int *width, int *height);

// Cursor control
void ahcon_driver_move_cursor(int x, int y);
void ahcon_driver_get_cursor_position(int *x, int *y);
void ahcon_driver_save_cursor(void);
void ahcon_driver_restore_cursor(void);

// Text output
void ahcon_driver_write_text(const char *text);
void ahcon_driver_write_char(char c);

// Color and attributes
void ahcon_driver_set_color(int fg, int bg);
void ahcon_driver_set_attributes(int attrs);
void ahcon_driver_reset_attributes(void);

// Input handling
event_t ahcon_driver_poll_event(void);
int ahcon_driver_key_available(void);
void ahcon_driver_enable_mouse(bool enable);

// Event conversion functions
event_t ahcon_key_to_event(int key, int key_type);
event_t ahcon_mouse_to_event(int x, int y, int buttons, int event_type);

// Console state management
void ahcon_driver_save_state(void);
void ahcon_driver_restore_state(void);
void ahcon_driver_set_title(const char *title);

// Advanced features
void ahcon_driver_set_alternate_screen(bool enable);
void ahcon_driver_beep(void);

#endif /* AHCON_DRIVER_H */
