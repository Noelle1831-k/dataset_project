#include "app.h"

int find_layer(const App *app, int lid) {
    for (int i = 0; i < app->layer_count; i++) {
        if (app->layers[i].id == lid) {
            return i;
        }
    }
    return -1;
}

int find_elem(const App *app, int eid) {
    for (int i = 0; i < app->elem_count; i++) {
        if (app->elems[i].id == eid) {
            return i;
        }
    }
    return -1;
}

bool add_layer(App *app, const Layer *layer) {
    if (app->layer_count >= MAX_LAYERS) {
        return false;
    }
    app->layers[app->layer_count] = *layer;
    app->layer_count++;
    return true;
}

bool add_elem(App *app, const Elem *elem) {
    if (app->elem_count >= MAX_ELEMS) {
        return false;
    }
    app->elems[app->elem_count] = *elem;
    app->elem_count++;
    return true;
}

void insert_layer(App *app, int pos, const Layer *layer) {
    if (pos < 0 || pos > app->layer_count) {
        pos = app->layer_count;
    }
    if (app->layer_count >= MAX_LAYERS) {
        return;
    }
    for (int i = app->layer_count; i > pos; i--) {
        app->layers[i] = app->layers[i - 1];
    }
    app->layers[pos] = *layer;
    app->layer_count++;
}

void insert_elem(App *app, int pos, const Elem *elem) {
    if (pos < 0 || pos > app->elem_count) {
        pos = app->elem_count;
    }
    if (app->elem_count >= MAX_ELEMS) {
        return;
    }
    for (int i = app->elem_count; i > pos; i--) {
        app->elems[i] = app->elems[i - 1];
    }
    app->elems[pos] = *elem;
    app->elem_count++;
}

bool remove_elem(App *app, int eid) {
    int idx = find_elem(app, eid);
    if (idx < 0) {
        return false;
    }
    for (int i = idx; i + 1 < app->elem_count; i++) {
        app->elems[i] = app->elems[i + 1];
    }
    app->elem_count--;
    return true;
}

int remove_layer(App *app, int lid) {
    int idx = find_layer(app, lid);
    if (idx < 0) {
        return -1;
    }
    int removed = 0;
    int keep = 0;
    for (int i = 0; i < app->elem_count; i++) {
        if (app->elems[i].layer == lid) {
            removed++;
        } else {
            if (keep != i) {
                app->elems[keep] = app->elems[i];
            }
            keep++;
        }
    }
    app->elem_count = keep;
    for (int i = idx; i + 1 < app->layer_count; i++) {
        app->layers[i] = app->layers[i + 1];
    }
    app->layer_count--;
    return removed;
}
