#include "../include/mvvm.h"

model_t* mvvm_create_model(const char *name) {
    model_t *model = malloc(sizeof(model_t));
    if (!model) {
        return NULL;
    }
    
    if (name) {
        model->name = malloc(strlen(name) + 1);
        strcpy(model->name, name);
    } else {
        model->name = NULL;
    }
    
    model->properties = NULL;
    model->global_listener = NULL;
    model->listener_context = NULL;
    
    return model;
}

void mvvm_destroy_model(model_t *model) {
    if (!model) {
        return;
    }
    
    property_t *prop = model->properties;
    while (prop) {
        property_t *next = prop->next;
        if (prop->name) {
            free(prop->name);
        }
        if (prop->value) {
            free(prop->value);
        }
        free(prop);
        prop = next;
    }
    
    if (model->name) {
        free(model->name);
    }
    
    free(model);
}

static property_t* find_property(model_t *model, const char *name) {
    if (!model || !name) {
        return NULL;
    }
    
    property_t *prop = model->properties;
    while (prop) {
        if (prop->name && strcmp(prop->name, name) == 0) {
            return prop;
        }
        prop = prop->next;
    }
    
    return NULL;
}

property_t* mvvm_add_property(model_t *model, const char *name, void *initial_value, size_t value_size) {
    if (!model || !name) {
        return NULL;
    }
    
    property_t *existing = find_property(model, name);
    if (existing) {
        return existing;
    }
    
    property_t *prop = malloc(sizeof(property_t));
    if (!prop) {
        return NULL;
    }
    
    prop->name = malloc(strlen(name) + 1);
    strcpy(prop->name, name);
    
    prop->value_size = value_size;
    prop->value = malloc(value_size);
    if (initial_value) {
        memcpy(prop->value, initial_value, value_size);
    } else {
        memset(prop->value, 0, value_size);
    }
    
    prop->on_changed = NULL;
    prop->context = NULL;
    prop->next = model->properties;
    model->properties = prop;
    
    return prop;
}

void mvvm_set_property(model_t *model, const char *name, void *value) {
    if (!model || !name || !value) {
        return;
    }
    
    property_t *prop = find_property(model, name);
    if (!prop) {
        return;
    }
    
    void *old_value = malloc(prop->value_size);
    memcpy(old_value, prop->value, prop->value_size);
    
    if (memcmp(prop->value, value, prop->value_size) != 0) {
        memcpy(prop->value, value, prop->value_size);
        
        if (prop->on_changed) {
            prop->on_changed(name, value, old_value, prop->context);
        }
        
        if (model->global_listener) {
            model->global_listener(name, value, old_value, model->listener_context);
        }
    }
    
    free(old_value);
}

void* mvvm_get_property(model_t *model, const char *name) {
    if (!model || !name) {
        return NULL;
    }
    
    property_t *prop = find_property(model, name);
    if (!prop) {
        return NULL;
    }
    
    return prop->value;
}

void mvvm_add_property_listener(model_t *model, const char *property_name, property_changed_callback_t callback, void *context) {
    if (!model || !property_name || !callback) {
        return;
    }
    
    property_t *prop = find_property(model, property_name);
    if (prop) {
        prop->on_changed = callback;
        prop->context = context;
    }
}

void mvvm_add_global_listener(model_t *model, property_changed_callback_t callback, void *context) {
    if (!model || !callback) {
        return;
    }
    
    model->global_listener = callback;
    model->listener_context = context;
}

viewmodel_t* mvvm_create_viewmodel(const char *name, model_t *model) {
    viewmodel_t *viewmodel = malloc(sizeof(viewmodel_t));
    if (!viewmodel) {
        return NULL;
    }
    
    if (name) {
        viewmodel->name = malloc(strlen(name) + 1);
        strcpy(viewmodel->name, name);
    } else {
        viewmodel->name = NULL;
    }
    
    viewmodel->model = model;
    viewmodel->view = NULL;
    
    return viewmodel;
}

void mvvm_destroy_viewmodel(viewmodel_t *viewmodel) {
    if (!viewmodel) {
        return;
    }
    
    if (viewmodel->name) {
        free(viewmodel->name);
    }
    
    free(viewmodel);
}

view_t* mvvm_create_view(const char *name, void *ui_context, view_update_callback_t update_callback) {
    view_t *view = malloc(sizeof(view_t));
    if (!view) {
        return NULL;
    }
    
    if (name) {
        view->name = malloc(strlen(name) + 1);
        strcpy(view->name, name);
    } else {
        view->name = NULL;
    }
    
    view->ui_context = ui_context;
    view->update_callback = update_callback;
    view->viewmodel = NULL;
    
    return view;
}

void mvvm_destroy_view(view_t *view) {
    if (!view) {
        return;
    }
    
    if (view->name) {
        free(view->name);
    }
    
    free(view);
}

static void viewmodel_property_changed(const char *property_name, void *new_value, void *old_value, void *context) {
    viewmodel_t *viewmodel = (viewmodel_t*)context;
    if (viewmodel && viewmodel->view && viewmodel->view->update_callback) {
        viewmodel->view->update_callback(viewmodel->view->ui_context, property_name, new_value);
    }
}

void mvvm_bind_view_to_viewmodel(view_t *view, viewmodel_t *viewmodel) {
    if (!view || !viewmodel) {
        return;
    }
    
    view->viewmodel = viewmodel;
    viewmodel->view = view;
    
    if (viewmodel->model) {
        mvvm_add_global_listener(viewmodel->model, viewmodel_property_changed, viewmodel);
    }
}
