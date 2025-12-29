CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude $(AHCON_INCLUDE)
LDFLAGS = $(AHCON_LIB) 

SRCDIR = src
INCDIR = include
EXAMPLEDIR = examples
OBJDIR = obj
LIBDIR = lib

# ahcon integration
AHCON_DIR = ../ahcon
AHCON_LIB = $(AHCON_DIR)/libahcon.a
AHCON_INCLUDE = -I$(AHCON_DIR)/include

CORE_SOURCES = $(wildcard $(SRCDIR)/*.c)
WIDGET_SOURCES = $(wildcard $(SRCDIR)/widget/*.c)
LAYOUT_SOURCES = $(wildcard $(SRCDIR)/layout/*.c)

CORE_OBJECTS = $(CORE_SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
WIDGET_OBJECTS = $(WIDGET_SOURCES:$(SRCDIR)/widget/%.c=$(OBJDIR)/widget/%.o)
LAYOUT_OBJECTS = $(LAYOUT_SOURCES:$(SRCDIR)/layout/%.c=$(OBJDIR)/layout/%.o)

OBJECTS = $(CORE_OBJECTS) $(WIDGET_OBJECTS) $(LAYOUT_OBJECTS)

# Test sources and objects
TESTDIR = tests
WIDGET_TEST_SOURCES = $(wildcard $(TESTDIR)/widget/*.c)
LAYOUT_TEST_SOURCES = $(wildcard $(TESTDIR)/layout/*.c)
TEST_SOURCES = $(TESTDIR)/test_runner.c

WIDGET_TESTS = $(WIDGET_TEST_SOURCES:$(TESTDIR)/widget/%.c=test_widget_%)
LAYOUT_TESTS = $(LAYOUT_TEST_SOURCES:$(TESTDIR)/layout/%.c=test_layout_%)

# Create subdirectories in obj for widget and layout modules
$(OBJDIR)/widget/%.o: $(SRCDIR)/widget/%.c
	@mkdir -p $(OBJDIR)/widget
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/layout/%.o: $(SRCDIR)/layout/%.c
	@mkdir -p $(OBJDIR)/layout
	$(CC) $(CFLAGS) -c $< -o $@
LIBRARY = $(LIBDIR)/libahtui.a

EXAMPLE_SOURCES = $(wildcard $(EXAMPLEDIR)/*.c)
WIDGET_EXAMPLE_SOURCES = $(wildcard $(EXAMPLEDIR)/widget/*.c)
LAYOUT_EXAMPLE_SOURCES = $(wildcard $(EXAMPLEDIR)/layout/*.c)

EXAMPLES = $(EXAMPLE_SOURCES:$(EXAMPLEDIR)/%.c=%)
WIDGET_EXAMPLES = $(WIDGET_EXAMPLE_SOURCES:$(EXAMPLEDIR)/widget/%.c=widget_%)
LAYOUT_EXAMPLES = $(LAYOUT_EXAMPLE_SOURCES:$(EXAMPLEDIR)/layout/%.c=layout_%)

.PHONY: all clean examples tests install help

all: $(LIBRARY)

$(LIBRARY): $(OBJECTS) $(AHCON_LIB) | $(LIBDIR)
	ar rcs $@ $(OBJECTS)
	ar x $(AHCON_LIB)
	ar rcs $@ *.o
	rm -f *.o

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(LIBDIR):
	mkdir -p $(LIBDIR)

examples: $(LIBRARY) $(EXAMPLES) $(WIDGET_EXAMPLES) $(LAYOUT_EXAMPLES)

tests: $(LIBRARY) $(WIDGET_TESTS) $(LAYOUT_TESTS) test_runner

test_runner: $(TESTDIR)/test_runner.c $(LIBRARY)
	$(CC) $(CFLAGS) $< $(SRCDIR)/testing.c -L$(LIBDIR) -lahtui -o $@

pos_demo: $(EXAMPLEDIR)/pos_demo.c $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(LIBDIR) -lahtui -o $@

layout_demo: $(EXAMPLEDIR)/layout_demo.c $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(LIBDIR) -lahtui -o $@

widgets_demo: $(EXAMPLEDIR)/widgets_demo.c $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(LIBDIR) -lahtui -o $@

# Widget examples
widget_%: $(EXAMPLEDIR)/widget/%.c $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(LIBDIR) -lahtui -o $@

# Layout examples  
layout_%: $(EXAMPLEDIR)/layout/%.c $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(LIBDIR) -lahtui -o $@

# Widget tests
test_widget_%: $(TESTDIR)/widget/%.c $(LIBRARY)
	$(CC) $(CFLAGS) $< $(SRCDIR)/testing.c -L$(LIBDIR) -lahtui -o $@

# Layout tests
test_layout_%: $(TESTDIR)/layout/%.c $(LIBRARY)
	$(CC) $(CFLAGS) $< $(SRCDIR)/testing.c -L$(LIBDIR) -lahtui -o $@

clean:
	rm -rf $(OBJDIR) $(LIBDIR) $(EXAMPLES) $(WIDGET_EXAMPLES) $(LAYOUT_EXAMPLES) $(WIDGET_TESTS) $(LAYOUT_TESTS) test_runner

install: $(LIBRARY)
	@echo "Installing ahTui library..."
	@mkdir -p /usr/local/lib
	@mkdir -p /usr/local/include/ahtui
	@cp $(LIBRARY) /usr/local/lib/
	@cp $(INCDIR)/*.h /usr/local/include/ahtui/
	@echo "Installation complete. Use -lahtui to link against the library."

help:
	@echo "ahTui Framework Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  all        - Build the library"
	@echo "  examples   - Build all examples"
	@echo "  tests      - Build all tests"
	@echo "  clean      - Remove all build artifacts"
	@echo "  install    - Install library and headers"
	@echo ""
	@echo "Example targets:"
	@echo "  pos_demo        - MVVM demonstration"
	@echo "  layout_demo     - Layout system showcase"
	@echo "  widgets_demo    - All widgets showcase"
	@echo "  widget_*        - Individual widget examples"
	@echo "  layout_*        - Individual layout examples"
	@echo ""
	@echo "Test targets:"
	@echo "  test_runner     - Main test runner (all tests)"
	@echo "  test_widget_*   - Individual widget tests"
	@echo "  test_layout_*   - Individual layout tests"
	@echo ""
	@echo "Usage examples:"
	@echo "  make tests                    - Build and run all tests"
	@echo "  make test_widget_button       - Build button widget tests"
	@echo "  ./test_runner                 - Run all tests"
	@echo "  ./test_runner Button          - Run specific test suite"
