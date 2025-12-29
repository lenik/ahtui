#ifndef MVVM_H
#define MVVM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct property_s property_t;
typedef struct model_s model_t;
typedef struct viewmodel_s viewmodel_t;
typedef struct view_s view_t;

typedef void (*property_changed_callback_t)(const char *property_name, void *new_value, void *old_value, void *context);
typedef void (*view_update_callback_t)(void *view_context, const char *property_name, void *value);

struct property_s {
    char *name;
    void *value;
    size_t value_size;
    property_changed_callback_t on_changed;
    void *context;
    property_t *next;
};

struct model_s {
    char *name;
    property_t *properties;
    property_changed_callback_t global_listener;
    void *listener_context;
};

struct viewmodel_s {
    model_t *model;
    view_t *view;
    char *name;
};

struct view_s {
    char *name;
    void *ui_context;
    view_update_callback_t update_callback;
    viewmodel_t *viewmodel;
};

model_t* mvvm_create_model(const char *name);
void mvvm_destroy_model(model_t *model);

property_t* mvvm_add_property(model_t *model, const char *name, void *initial_value, size_t value_size);
void mvvm_set_property(model_t *model, const char *name, void *value);
void* mvvm_get_property(model_t *model, const char *name);
void mvvm_add_property_listener(model_t *model, const char *property_name, property_changed_callback_t callback, void *context);
void mvvm_add_global_listener(model_t *model, property_changed_callback_t callback, void *context);

viewmodel_t* mvvm_create_viewmodel(const char *name, model_t *model);
void mvvm_destroy_viewmodel(viewmodel_t *viewmodel);

view_t* mvvm_create_view(const char *name, void *ui_context, view_update_callback_t update_callback);
void mvvm_destroy_view(view_t *view);

void mvvm_bind_view_to_viewmodel(view_t *view, viewmodel_t *viewmodel);

#endif
