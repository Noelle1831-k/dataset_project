#include "app.h"

void store_init(App *app) {
    app->count = 0;
    app->hcount = 0;
}

int store_find(App *app, int id) {
    int index = 0;
    while (index < app->count) {
        if (app->records[index].id == id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Entry *store_by_id(App *app, int id) {
    int index = store_find(app, id);
    if (index < 0) {
        return NULL;
    }
    return &app->records[index];
}

int store_append(App *app, const Entry *item) {
    if (app->count >= MAX_ENTRIES) {
        return 0;
    }
    app->records[app->count] = *item;
    app->count += 1;
    return 1;
}

void store_remove_at(App *app, int index) {
    if (index < 0 || index >= app->count) {
        return;
    }
    int i = index;
    while (i + 1 < app->count) {
        app->records[i] = app->records[i + 1];
        i += 1;
    }
    app->count -= 1;
}
