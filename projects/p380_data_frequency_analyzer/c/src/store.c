#include "app.h"

int find_ds(const App *app, const char *name) {
    int idx = 0;
    while (idx < app->nsets) {
        if (strcmp(app->sets[idx].name, name) == 0) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

int create_ds(App *app, const char *name, int cap) {
    if (app->nsets >= MAX_SETS) {
        return -1;
    }
    Dataset *ds = &app->sets[app->nsets];
    memset(ds, 0, sizeof(Dataset));
    strncpy(ds->name, name, MAX_NAME);
    ds->name[MAX_NAME] = '\0';
    ds->cap = cap;
    ds->len = 0;
    ds->values = (long long *)malloc(sizeof(long long) * (size_t)cap);
    if (ds->values == NULL) {
        return -1;
    }
    app->nsets += 1;
    return app->nsets - 1;
}

void remove_ds(App *app, int index) {
    if (index < 0 || index >= app->nsets) {
        return;
    }
    free(app->sets[index].values);
    int i = index;
    while (i < app->nsets - 1) {
        app->sets[i] = app->sets[i + 1];
        i += 1;
    }
    app->nsets -= 1;
}

bool insert_at(Dataset *ds, int index, long long value) {
    if (index < 0 || index > ds->len || ds->len >= ds->cap) {
        return false;
    }
    int i = ds->len;
    while (i > index) {
        ds->values[i] = ds->values[i - 1];
        i -= 1;
    }
    ds->values[index] = value;
    ds->len += 1;
    return true;
}

bool remove_at(Dataset *ds, int index, long long *out) {
    if (index < 0 || index >= ds->len) {
        return false;
    }
    *out = ds->values[index];
    int i = index;
    while (i < ds->len - 1) {
        ds->values[i] = ds->values[i + 1];
        i += 1;
    }
    ds->len -= 1;
    return true;
}

bool set_at(Dataset *ds, int index, long long value, long long *out) {
    if (index < 0 || index >= ds->len) {
        return false;
    }
    *out = ds->values[index];
    ds->values[index] = value;
    return true;
}
