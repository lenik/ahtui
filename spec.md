### **ahTui: Portable Text UI Framework with MVVM Architecture**

**ahTui** is a **portable, text-based user interface (TUI) framework** designed for building terminal-based applications using a **Model-View-ViewModel (MVVM)** architecture. The framework provides essential components such as windows, widgets (buttons, text boxes, sliders, etc.), a message loop for event handling, and support for property-binding and automatic UI updates. It is built in C and designed to be cross-platform, supporting Linux, macOS, Windows, and other terminal environments.

---

### **Key Features**

1. **Message Loop**:
   Handles events, UI updates, and user interactions in a loop.

2. **Window Management**:
   Supports multiple windows with independent content, layouts, and event handling.

3. **Common Controls/Widgets**:
   A variety of standard UI controls:

   * Buttons
   * Text Boxes
   * Sliders
   * Labels
   * Check Boxes
   * Radio Buttons
   * Lists
   * Menus

4. **MVVM Architecture**:

   * **Model**: Holds the application data.
   * **ViewModel**: Transforms the data from the Model for the View and manages data binding.
   * **View**: Displays the UI and listens for changes in the ViewModel to update accordingly.

5. **Property Binding**:
   Automatically updates UI elements when properties in the Model change, simplifying synchronization between the data and the interface.

6. **Input Handling**:
   Supports keyboard input, mouse events, and navigation within windows and widgets.

7. **Portability**:
   Designed to work across different terminal environments and operating systems, making it suitable for various platforms.

---

### **Architecture Overview (MVVM)**

#### **1. Model**:

* Represents the application’s data and business logic.
* Provides getter and setter functions for manipulating data.
* Notifies the ViewModel of changes through property change notifications.

#### **2. ViewModel**:

* Acts as a middle layer between the Model and the View.
* Exposes data from the Model in a format that the View can bind to.
* Handles property changes and notifies the View of any updates.

#### **3. View**:

* Displays the UI and reacts to changes in the ViewModel.
* Updates UI elements whenever the ViewModel's properties change.

---

### **Core Components of ahTui**

#### **1. Message Loop**

The message loop is at the core of ahTui, responsible for polling events and dispatching them to the appropriate windows or controls.

```c
void message_loop() {
    while (running) {
        event_t event = poll_events();  // Poll for events (keyboard, mouse, etc.)
        dispatch_event(event);          // Dispatch the event to the relevant widget or window
    }
}
```

---

#### **2. Window Management**

Windows serve as containers for widgets and are responsible for managing their layout, rendering, and event handling.

```c
typedef struct {
    int x, y, width, height;
    bool is_visible;
    widget_t *widgets; // Linked list or array of widgets in this window
} window_t;

void create_window(int x, int y, int width, int height) {
    window_t *window = malloc(sizeof(window_t));
    window->x = x;
    window->y = y;
    window->width = width;
    window->height = height;
    window->is_visible = true;
    window->widgets = NULL; // Initialize window with default widgets
}

void render_window(window_t *window) {
    if (window->is_visible) {
        // Render each widget inside the window
        for (int i = 0; i < window->widget_count; i++) {
            render_widget(window->widgets[i]);
        }
    }
}
```

---

#### **3. Widgets/Controls**

Common controls like buttons, text boxes, and sliders can be created and rendered in the window.

**Button Widget:**

```c
typedef struct {
    char *label;
    int x, y, width, height;
    void (*on_click)(void); // Function to call when clicked
} button_t;

void create_button(int x, int y, const char *label, void (*on_click)(void)) {
    button_t *button = malloc(sizeof(button_t));
    button->label = label;
    button->x = x;
    button->y = y;
    button->width = strlen(label);
    button->height = 1;
    button->on_click = on_click;
}

void render_button(button_t *button) {
    printf("\033[%d;%dH", button->y, button->x); // Move cursor to button's position
    printf("[%s]", button->label); // Render label
}

void button_click(button_t *button) {
    button->on_click();
}
```

**Text Box Widget:**

```c
typedef struct {
    char *text;
    int x, y, width, height;
    bool is_active;
} textbox_t;

void create_textbox(int x, int y, int width) {
    textbox_t *textbox = malloc(sizeof(textbox_t));
    textbox->x = x;
    textbox->y = y;
    textbox->width = width;
    textbox->height = 1;
    textbox->is_active = false;
    textbox->text = malloc(width);
}

void render_textbox(textbox_t *textbox) {
    printf("\033[%d;%dH", textbox->y, textbox->x); // Move cursor to textbox
    printf("%-*s", textbox->width, textbox->text); // Render text (with padding)
}

void textbox_input(textbox_t *textbox, char c) {
    if (textbox->is_active && strlen(textbox->text) < textbox->width - 1) {
        strncat(textbox->text, &c, 1);
    }
}
```

---

#### **4. MVVM Implementation**

In MVVM, the **Model** represents the application data, the **ViewModel** manages the data binding and property changes, and the **View** is responsible for displaying the UI and reacting to changes in the ViewModel.

#### **Model Example (PosModel)**

```c
typedef struct {
    int _x;
    int _y;
    void (*propertyChangeListener)(const char *propertyName, int newVal, int oldVal);
} PosModel;

void set_x(PosModel *model, int newVal) {
    if (model->_x != newVal) {
        int oldVal = model->_x;
        model->_x = newVal;
        if (model->propertyChangeListener) {
            model->propertyChangeListener("x", newVal, oldVal);
        }
    }
}

int get_x(PosModel *model) {
    return model->_x;
}

void set_y(PosModel *model, int newVal) {
    if (model->_y != newVal) {
        int oldVal = model->_y;
        model->_y = newVal;
        if (model->propertyChangeListener) {
            model->propertyChangeListener("y", newVal, oldVal);
        }
    }
}

int get_y(PosModel *model) {
    return model->_y;
}

void addPropertyChangeListener(PosModel *model, void (*listener)(const char *propertyName, int newVal, int oldVal)) {
    model->propertyChangeListener = listener;
}
```

#### **ViewModel Example**

```c
typedef struct {
    void (*update)(int newVal, int oldVal);
} PropertyViewUpdater;

typedef struct {
    char *propertyName;
    PropertyViewUpdater *updater;
} ViewUpdater;

void connectProperty(ViewUpdater *viewUpdater, const char *propertyName, void (*update)(int newVal, int oldVal)) {
    viewUpdater->propertyName = propertyName;
    viewUpdater->updater->update = update;
}

void pointer_update(int newVal, int oldVal) {
    printf("Pointer position updated: %d\n", newVal); // Update the pointer in the UI
}

void propertyChangeListener(const char *propertyName, int newVal, int oldVal) {
    // Notify the ViewUpdater about the property change
    if (strcmp(propertyName, "x") == 0) {
        printf("X Property Changed: %d -> %d\n", oldVal, newVal);
    } else if (strcmp(propertyName, "y") == 0) {
        printf("Y Property Changed: %d -> %d\n", oldVal, newVal);
    }
}

int main() {
    // Create Model (PosModel)
    PosModel pos;
    pos._x = 0;
    pos._y = 0;

    // Create ViewUpdater (binds UI updates to property changes)
    ViewUpdater pointerViewUpdater;
    PropertyViewUpdater updater = { pointer_update };
    connectProperty(&pointerViewUpdater, "x", pointer_update);
    
    // Bind listener to the Model
    addPropertyChangeListener(&pos, propertyChangeListener);

    // Change position and automatically update the pointer UI
    set_x(&pos, 300); // pointer.left should update to 300
    set_y(&pos, 200); // pointer.top should update to 200

    return 0;
}
```

---

### **5. Documentation and Tutorials**

* **API Documentation**:
  Detailed documentation on all functions, classes, and structures in the library. Includes examples for creating windows, adding controls, and setting up the MVVM pattern.

* **Example Applications**:
  A variety of examples showing how to use windows, buttons, and text boxes, as well as how to set up an MVVM-based data-binding system.

* **Tutorial**:
  A step-by-step guide to creating a simple ahTui-based application using MVVM, including setting up models, views, and viewmodels, handling events, and running the application.

---

### **6. Extensibility**

1. **Custom Widgets**:
   Users can create their own widgets (e.g., dropdowns, progress bars) by following the structure of existing widgets.

2. **Custom Event Handling**:
   Developers can define custom event loops, data-binding logic, or modify existing implementations for special UI needs.

---

### **Conclusion**

ahTui now supports **MVVM architecture**, allowing for easier management of data and UI binding. The library offers powerful features for building portable text-based user interfaces, with separation of concerns between **Model**, **ViewModel**, and **View**. With **automatic data-binding** and **easy event handling**, developers can create flexible and maintainable TUI applications.

