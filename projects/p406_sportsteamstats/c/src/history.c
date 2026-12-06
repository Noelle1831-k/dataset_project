#include "app.h"

void history_init(History *history, int limit) {
    history->limit = limit;
    history->count = 0;
    history->capacity = limit;
    history->entries = (Entry *)malloc(sizeof(Entry) * (size_t)limit);
}

void history_free(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
}

void history_record(App *app, const Entry *entry) {
    History *history = &app->history;
    if (history->count >= history->limit) {
        int i = 0;
        for (i = 0; i + 1 < history->count; i += 1) {
            history->entries[i] = history->entries[i + 1];
        }
        history->count -= 1;
    }
    if (history->count < history->capacity) {
        history->entries[history->count] = *entry;
        history->count += 1;
    }
}

int history_rollback(App *app, int *gid_out, const char **err) {
    History *history = &app->history;
    Entry entry;
    Game dropped;
    Game *target = NULL;
    if (history->count <= 0) {
        *err = "ERR EMPTY";
        return 0;
    }
    history->count -= 1;
    entry = history->entries[history->count];
    *gid_out = entry.before.gid;
    if (strcmp(entry.kind, "add") == 0) {
        store_remove(&app->store, entry.before.gid, &dropped);
        return 1;
    }
    if (strcmp(entry.kind, "update") == 0) {
        store_replace(&app->store, &entry.before);
        return 1;
    }
    if (strcmp(entry.kind, "delete") == 0) {
        store_insert(&app->store, &entry.before);
        return 1;
    }
    if (strcmp(entry.kind, "goal") == 0) {
        target = store_find(&app->store, entry.before.gid);
        if (target != NULL) {
            target->goals -= entry.extra;
            if (target->goals < 0) {
                target->goals = 0;
            }
        }
        return 1;
    }
    *gid_out = 0;
    return 1;
}

int history_replay(App *app, const Entry *entries, int count) {
    int applied = 0;
    int i = 0;
    for (i = 0; i < count; i += 1) {
        const Entry *item = &entries[i];
        if (strcmp(item->kind, "add") == 0) {
            apply_add(&app->store, &item->before);
        } else if (strcmp(item->kind, "delete") == 0) {
            Game dropped;
            store_remove(&app->store, item->before.gid, &dropped);
        } else if (strcmp(item->kind, "goal") == 0) {
            apply_goal(&app->store, &item->before, item->extra);
        }
        applied += 1;
    }
    return applied;
}
