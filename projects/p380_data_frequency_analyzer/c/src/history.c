#include "app.h"

bool push_action(App *app, int kind, int ds, int slot, long long old_value, long long new_value) {
    if (app->nhist >= app->hist_cap) {
        int next_cap = app->hist_cap == 0 ? 64 : app->hist_cap * 2;
        Action *grown = (Action *)realloc(app->hist, sizeof(Action) * (size_t)next_cap);
        if (grown == NULL) {
            return false;
        }
        app->hist = grown;
        app->hist_cap = next_cap;
    }
    Action *action = &app->hist[app->nhist];
    action->kind = kind;
    action->ds = ds;
    action->slot = slot;
    action->old_value = old_value;
    action->new_value = new_value;
    app->nhist += 1;
    return true;
}

bool undo_one(App *app) {
    if (app->nhist == 0) {
        return false;
    }
    app->nhist -= 1;
    Action action = app->hist[app->nhist];
    if (action.kind == ACT_NEW) {
        remove_ds(app, action.ds);
        return true;
    }
    if (action.ds < 0 || action.ds >= app->nsets) {
        return true;
    }
    Dataset *ds = &app->sets[action.ds];
    long long ignored = 0;
    if (action.kind == ACT_ADD) {
        remove_at(ds, action.slot, &ignored);
    } else if (action.kind == ACT_DEL) {
        insert_at(ds, action.slot, action.old_value);
    } else if (action.kind == ACT_SET) {
        set_at(ds, action.slot, action.old_value, &ignored);
    }
    return true;
}

int undo_many(App *app, int count) {
    if (count > app->nhist) {
        return -1;
    }
    int applied = 0;
    while (applied < count) {
        if (!undo_one(app)) {
            break;
        }
        applied += 1;
    }
    return applied;
}
