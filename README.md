# ahTui: Portable Text UI Framework with MVVM Architecture

**ahTui** is a portable, text-based user interface (TUI) framework designed for building terminal-based applications using a **Model-View-ViewModel (MVVM)** architecture. Built in C, it provides essential components for creating interactive terminal applications with automatic property binding and UI updates.

## Features

- **Cross-platform compatibility** (Linux, macOS, Windows)
- **MVVM Architecture** with automatic data binding
- **Event-driven message loop** for responsive UI
- **Window management** with multiple window support
- **Layout system**: Linear, Grid, Form, Stack, and Flex layouts
- **Container widgets**: Div and Frame containers with layout management
- **Common UI widgets**: buttons, text boxes, labels, and more
- **Property binding system** for automatic UI synchronization
- **Keyboard navigation** and input handling

## Quick Start

### Building the Library

```bash
make all
```

### Building Examples

```bash
make examples
```

### Running the Demos

```bash
./pos_demo      # MVVM demonstration
./layout_demo   # Layout and container demonstration
```

## Architecture Overview

### MVVM Components

1. **Model**: Holds application data with property change notifications
2. **ViewModel**: Manages data binding between Model and View
3. **View**: Displays UI and reacts to ViewModel changes

### Core Components

- **Message Loop**: Handles events and UI updates
- **Window Management**: Container system for widgets
- **Layout System**: Automatic widget positioning and sizing
- **Container Widgets**: Div and Frame containers with layout management
- **Widget System**: Reusable UI components
- **Event System**: Keyboard and mouse input handling

## API Reference

### Application Lifecycle

```c
#include "ahtui.h"

int main() {
    ahtui_init();           // Initialize the framework
    
    // Create windows and widgets
    window_t *window = ahtui_create_window(10, 5, 50, 20, "My App");
    ahtui_show_window(window);
    
    ahtui_run();            // Start the message loop
    ahtui_cleanup();        // Clean up resources
    return 0;
}
```

### Creating Widgets

```c
// Create a button
widget_t *button = ahtui_create_button(5, 5, "Click Me", on_button_click);
ahtui_add_widget_to_window(window, button);

// Create a text box
widget_t *textbox = ahtui_create_textbox(5, 7, 20, "Initial text");
ahtui_add_widget_to_window(window, textbox);

// Create a label
widget_t *label = ahtui_create_label(5, 9, "Status: Ready");
ahtui_add_widget_to_window(window, label);
```

### Layout System

```c
// Create a linear layout (horizontal)
layout_t *layout = layout_create_linear(DIRECTION_HORIZONTAL, 5);

// Create a container with the layout
container_t *container = ahtui_create_div_container(10, 5, 40, 10);
container_set_layout(container, layout);

// Add widgets to the container
widget_t *btn1 = ahtui_create_button(0, 0, "Button 1", NULL);
widget_t *btn2 = ahtui_create_button(0, 0, "Button 2", NULL);
container_add_child(container, btn1);
container_add_child(container, btn2);

// Convert container to widget and add to window
widget_t *container_widget = ahtui_create_container_widget(container);
ahtui_add_widget_to_window(window, container_widget);
```

### Container Widgets

```c
// Create a frame container with caption
container_t *frame = ahtui_create_frame_container(5, 5, 30, 15, "Settings");

// Create a div container (no border)
container_t *div = ahtui_create_div_container(5, 5, 30, 15);

// Set layout for automatic positioning
layout_t *grid_layout = layout_create_grid(2, 3, 2, 1);
container_set_layout(frame, grid_layout);
```

### Layout Types

```c
// Linear Layout - arranges widgets in a line
layout_t *linear = layout_create_linear(DIRECTION_VERTICAL, 3);

// Grid Layout - arranges widgets in a grid
layout_t *grid = layout_create_grid(3, 2, 1, 1);  // 3 cols, 2 rows

// Form Layout - label-field pairs
layout_t *form = layout_create_form(10, 2, 1);  // label width, spacing

// Stack Layout - overlapping widgets
layout_t *stack = layout_create_stack(0);  // active index

// Flex Layout - flexible sizing
layout_t *flex = layout_create_flex(DIRECTION_HORIZONTAL, true);
```

### Widget Layout Properties

```c
// Set margins and padding
layout_set_margin(widget, 5, 5, 5, 5);  // top, right, bottom, left
layout_set_padding(widget, 2, 2, 2, 2);

// Set flex properties
layout_set_flex(widget, 1, 0, -1);  // grow, shrink, basis
```

### MVVM Implementation

```c
// Create Model
model_t *model = mvvm_create_model("MyModel");
int value = 42;
mvvm_add_property(model, "counter", &value, sizeof(int));

// Create ViewModel
viewmodel_t *viewmodel = mvvm_create_viewmodel("MyViewModel", model);

// Create View with update callback
view_t *view = mvvm_create_view("MyView", ui_context, update_ui_callback);

// Bind them together
mvvm_bind_view_to_viewmodel(view, viewmodel);

// Update property (automatically updates UI)
int new_value = 100;
mvvm_set_property(model, "counter", &new_value);
```

### Event Handling

```c
void on_button_click(widget_t *widget, event_t *event) {
    printf("Button clicked!\n");
    // Handle button click logic
}

void on_text_changed(widget_t *widget, event_t *event) {
    textbox_data_t *data = (textbox_data_t*)widget->data;
    printf("Text changed to: %s\n", data->text);
}
```

## Navigation

- **TAB**: Navigate between widgets
- **ENTER/SPACE**: Activate focused widget
- **Backspace**: Delete character in text boxes
- **Ctrl+C**: Quit application

## Examples

### Position Demo (`examples/pos_demo.c`)

Demonstrates MVVM architecture:

1. Creating a model with X/Y position properties
2. Setting up automatic UI updates through MVVM binding
3. User input handling with text boxes
4. Property changes triggering label updates

### Layout Demo (`examples/layout_demo.c`)

Demonstrates layout system and containers:

1. **Linear Layout**: Horizontal arrangement of buttons
2. **Grid Layout**: 2x2 grid of buttons
3. **Form Layout**: Label-field pairs for forms
4. **Stack Layout**: Overlapping widgets with one active
5. **Flex Layout**: Flexible sizing and distribution
6. **Frame Containers**: Bordered containers with captions
7. **Div Containers**: Simple containers without borders

## Building Your Own Application

1. Include the ahTui header:
   ```c
   #include "ahtui.h"
   ```

2. Link against the library:
   ```bash
   gcc myapp.c -lahtui -o myapp
   ```

3. Follow the MVVM pattern:
   - Define your data model with properties
   - Create ViewModels to manage data binding
   - Build Views that respond to property changes
   - Use the event system for user interactions

## Installation

### System-wide Installation

```bash
make install
```

This installs the library to `/usr/local/lib/` and headers to `/usr/local/include/ahtui/`.

### Manual Installation

Copy the library and headers to your preferred location:

```bash
cp lib/libahtui.a /path/to/your/libs/
cp include/*.h /path/to/your/includes/
```

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test with the example applications
5. Submit a pull request

## License

This project is open source. See the LICENSE file for details.

## Platform Notes

### Linux/macOS
- Uses termios for terminal control
- Requires no additional dependencies

### Windows
- Uses Windows Console API
- Compile with MinGW or Visual Studio

## Troubleshooting

### Common Issues

1. **Terminal not responding**: Ensure your terminal supports ANSI escape sequences
2. **Compilation errors**: Check that all source files are included in your build
3. **Linking errors**: Make sure to link with `-lahtui`

### Debug Mode

Build with debug symbols:
```bash
make CFLAGS="-Wall -Wextra -std=c99 -g -DDEBUG" all
```

## Layout System Details

### Linear Layout
- **Direction**: Horizontal or vertical arrangement
- **Spacing**: Gap between widgets
- **Alignment**: Start, center, end, or stretch
- **Wrapping**: Optional wrapping for overflow

### Grid Layout
- **Columns/Rows**: Fixed grid dimensions
- **Spacing**: Independent column and row spacing
- **Auto-sizing**: Automatic cell size calculation

### Form Layout
- **Label Width**: Fixed width for labels
- **Field Spacing**: Gap between label and field
- **Row Spacing**: Vertical gap between form rows
- **Label Alignment**: Label text alignment

### Stack Layout
- **Active Index**: Which widget is currently visible
- **Show All**: Option to show all widgets overlapped
- **Z-ordering**: Layering of stacked widgets

### Flex Layout
- **Direction**: Main axis direction (horizontal/vertical)
- **Wrap**: Allow wrapping to new lines
- **Justify Content**: Distribution along main axis
- **Align Items**: Alignment along cross axis
- **Flex Properties**: Grow, shrink, and basis values

## Container Types

### Div Container
- Simple rectangular container
- No visual decoration
- Supports all layout types
- Optional scrolling and clipping

### Frame Container
- Bordered container with optional caption
- Customizable border styles
- Caption positioning
- Content area calculation

### Window Container
- Top-level container for applications
- Built-in title bar and borders
- Focus management
- Event handling integration

## Future Enhancements

- Additional widget types (sliders, checkboxes, menus)
- Theme and color customization
- Mouse support
- Nested container hierarchies
- Animation and transitions
- Unicode and internationalization support
