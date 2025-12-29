# ahTui - Portable Text-Based UI Framework

## Overview

ahTui is a comprehensive, portable text-based user interface framework written in C. It provides a complete MVVM (Model-View-ViewModel) architecture with advanced layout systems, container widgets, and mouse/keyboard interaction support for creating sophisticated terminal applications.

## Key Features

- **MVVM Architecture**: Complete Model-View-ViewModel pattern with property binding
- **Rich Widget Set**: Buttons, text boxes, labels, checkboxes, radio buttons, sliders, containers
- **Advanced Layout System**: Linear, grid, form, stack, and flex layouts
- **Container System**: Div and frame containers with layout management
- **Mouse & Keyboard Support**: Full interaction support with focus management
- **Cross-Platform**: Linux, macOS, Windows support
- **Modular Design**: Clean, organized codebase with separate modules

## Project Structure

```
ahtui/
├── include/           # Header files
│   ├── ahtui.h       # Main framework header
│   ├── container.h   # Container system
│   ├── layout.h      # Layout system
│   └── mvvm.h        # MVVM architecture
├── src/              # Core source files
│   ├── core.c        # Application lifecycle & events
│   ├── window.c      # Window management
│   ├── widget.c      # Core widget functions
│   ├── container.c   # Container management
│   ├── layout.c      # Layout management
│   ├── mvvm.c        # MVVM implementation
│   ├── widget/       # Individual widget implementations
│   │   ├── button.c
│   │   ├── textbox.c
│   │   ├── label.c
│   │   ├── checkbox.c
│   │   ├── radiobutton.c
│   │   ├── slider.c
│   │   ├── div.c
│   │   └── frame.c
│   └── layout/       # Individual layout implementations
│       ├── linear.c
│       ├── grid.c
│       ├── form.c
│       ├── stack.c
│       └── flex.c
└── examples/         # Example applications
    ├── pos_demo.c    # MVVM demonstration
    ├── layout_demo.c # Layout system demo
    ├── widgets_demo.c # All widgets demo
    ├── widget/       # Individual widget examples
    │   ├── button_example.c
    │   ├── textbox_example.c
    │   ├── label_example.c
    │   ├── checkbox_example.c
    │   ├── radiobutton_example.c
    │   ├── slider_example.c
    │   └── container_example.c
    └── layout/       # Individual layout examples
        ├── linear_example.c
        ├── grid_example.c
        ├── form_example.c
        ├── stack_example.c
        └── flex_example.c
```

## Widget Types

### Basic Widgets
- **Button**: Interactive buttons with click handlers
- **TextBox**: Text input fields with editing capabilities
- **Label**: Static text display widgets

### Advanced Widgets
- **Checkbox**: Toggle switches with state management
- **RadioButton**: Mutually exclusive selection widgets
- **Slider**: Value selection with visual feedback

### Container Widgets
- **Div**: Invisible containers for grouping widgets
- **Frame**: Bordered containers with captions

## Layout Systems

### Linear Layout
Arranges widgets in horizontal or vertical lines with configurable spacing and alignment.

```c
layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 5);
```

### Grid Layout
Organizes widgets in rows and columns with automatic sizing and spacing control.

```c
layout_t *layout = layout_create_grid(3, 2, 1, 1); // 3 cols, 2 rows
```

### Form Layout
Specialized for label-field pairs with consistent alignment, perfect for data entry forms.

```c
layout_t *layout = layout_create_form(10, 2, 1); // label width, spacing
```

### Stack Layout
Overlays widgets in the same space with only one visible at a time, ideal for tabbed interfaces.

```c
layout_t *layout = layout_create_stack(0); // active index
```

### Flex Layout
Provides flexible sizing with grow/shrink properties for responsive layouts.

```c
layout_t *layout = layout_create_flex(DIRECTION_HORIZONTAL, true);
```

## MVVM Architecture

The framework implements a complete MVVM pattern:

- **Model**: Data structures with property change notifications
- **ViewModel**: Business logic and data transformation
- **View**: UI widgets that automatically update when data changes

```c
// Create model
model_t *model = model_create();
model_add_property(model, "x", PROPERTY_INT, &x_value);

// Create view model
viewmodel_t *viewmodel = viewmodel_create(model);

// Bind to UI
viewmodel_bind_property(viewmodel, "x", label_widget, update_label_callback);
```

## Building and Running

### Build the Library
```bash
make all
```

### Build Examples
```bash
make examples
```

### Run Examples
```bash
# Core demos
./pos_demo          # MVVM demonstration
./layout_demo       # Layout system showcase
./widgets_demo      # All widgets showcase

# Widget examples
./examples/widget/button_example
./examples/widget/textbox_example
./examples/widget/checkbox_example
# ... etc

# Layout examples
./examples/layout/linear_example
./examples/layout/grid_example
./examples/layout/form_example
# ... etc
```

## Quick Start Example

```c
#include "ahtui.h"

void on_button_click(widget_t *widget, event_t *event) {
    printf("Button clicked!\n");
}

int main() {
    ahtui_init();
    
    // Create window
    window_t *window = ahtui_create_window(10, 5, 40, 10, "Hello ahTui");
    ahtui_show_window(window);
    
    // Create widgets
    widget_t *label = ahtui_create_label(5, 2, "Hello, World!");
    widget_t *button = ahtui_create_button(5, 4, "Click Me", on_button_click);
    
    // Add to window
    ahtui_add_widget_to_window(window, label);
    ahtui_add_widget_to_window(window, button);
    
    // Run application
    ahtui_run();
    ahtui_cleanup();
    
    return 0;
}
```

## Navigation Controls

- **TAB**: Navigate between widgets
- **ENTER/SPACE**: Activate focused widget
- **Backspace**: Delete character in text boxes
- **+/- or h/l**: Adjust slider values
- **Mouse Click**: Focus and activate widgets
- **Ctrl+C**: Quit application

## Advanced Features

### Layout Properties
Set margins, padding, and flex properties on widgets:

```c
layout_set_margin(widget, 5, 5, 5, 5);  // top, right, bottom, left
layout_set_padding(widget, 2, 2, 2, 2);
layout_set_flex(widget, 1, 0, -1);      // grow, shrink, basis
```

### Container Management
Create and manage container hierarchies:

```c
container_t *frame = ahtui_create_frame_container(x, y, w, h, "Caption");
container_set_layout(frame, layout);
container_add_child(frame, widget);
```

### Event Handling
Comprehensive event system with mouse and keyboard support:

```c
void widget_event_handler(widget_t *widget, event_t *event) {
    if (event->type == EVENT_MOUSE_CLICK) {
        // Handle mouse click
    } else if (event->type == EVENT_KEY_PRESS) {
        // Handle keyboard input
    }
}
```

## Example Applications

The framework includes comprehensive examples demonstrating all features:

### Widget Examples
- **Button Example**: Interactive buttons with various styles
- **TextBox Example**: Text input and editing capabilities
- **Label Example**: Static text display variations
- **Checkbox Example**: Settings panels with toggles
- **RadioButton Example**: Mutually exclusive selections
- **Slider Example**: Value adjustment with visual feedback
- **Container Example**: Div and frame container usage

### Layout Examples
- **Linear Example**: Horizontal and vertical arrangements
- **Grid Example**: Calculator-style and form grids
- **Form Example**: Registration and settings forms
- **Stack Example**: Tabbed interface implementation
- **Flex Example**: Responsive toolbar and sidebar layouts

## Development Notes

The framework is designed with modularity and extensibility in mind:

- Each widget type has its own source file
- Layout algorithms are separated into individual modules
- Clean separation between core functionality and specific implementations
- Comprehensive error handling and memory management
- Cross-platform compatibility layer

### Console Driver Integration

The framework now uses **ahcon** as its console driver, providing:

- **Portable Console API**: Abstracted console operations across platforms
- **Enhanced Input Handling**: Improved keyboard and mouse event processing
- **Better Terminal Control**: Advanced cursor, color, and screen management
- **Fallback Implementation**: Graceful degradation when ahcon features unavailable

**ahcon Integration Features:**
- Automatic screen buffer management (alternate screen)
- Mouse tracking and event handling
- Cursor positioning and state management
- Color and text attribute control
- Cross-platform terminal compatibility

## Future Enhancements

- Additional widget types (menus, trees, tables)
- Theme and color customization system
- Animation and transition effects
- Unicode and internationalization support
- Plugin architecture for custom widgets

## License

This framework is designed for educational and development purposes, demonstrating modern UI framework architecture and implementation techniques in C.
