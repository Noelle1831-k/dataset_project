#include "app.h"

static void err(const char *code) {
    printf("ERR %s\n", code);
}

void do_new(App *app, const char *name, int cap) {
    if (find_ds(app, name) >= 0) {
        err("EXISTS");
        return;
    }
    int index = create_ds(app, name, cap);
    if (index < 0) {
        err("LIMIT");
        return;
    }
    push_action(app, ACT_NEW, index, 0, 0, cap);
    printf("OK NEW %s %d\n", name, cap);
}

void do_add(App *app, const char *name, long long value) {
    int index = find_ds(app, name);
    if (index < 0) {
        err("NOENT");
        return;
    }
    Dataset *ds = &app->sets[index];
    if (ds->len >= ds->cap) {
        err("CAP");
        return;
    }
    int slot = ds->len;
    ds->values[ds->len] = value;
    ds->len += 1;
    push_action(app, ACT_ADD, index, slot, 0, value);
    printf("OK ADD %s %d\n", name, ds->len);
}

void do_del(App *app, const char *name, long long value) {
    int index = find_ds(app, name);
    if (index < 0) {
        err("NOENT");
        return;
    }
    Dataset *ds = &app->sets[index];
    int slot = find_first(ds, value);
    if (slot < 0) {
        err("NOVAL");
        return;
    }
    long long old = 0;
    remove_at(ds, slot, &old);
    push_action(app, ACT_DEL, index, slot, old, 0);
    printf("OK DEL %s %d\n", name, ds->len);
}

void do_set(App *app, const char *name, int slot, long long value) {
    int index = find_ds(app, name);
    if (index < 0) {
        err("NOENT");
        return;
    }
    Dataset *ds = &app->sets[index];
    if (slot < 0 || slot >= ds->len) {
        err("IDX");
        return;
    }
    long long old = 0;
    set_at(ds, slot, value, &old);
    push_action(app, ACT_SET, index, slot, old, value);
    printf("OK SET %s %d %lld\n", name, slot, value);
}
