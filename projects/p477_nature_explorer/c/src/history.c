#include "app.h"

static void push_action(History *history, int type, int index,
                        const Entity *entity) {
    if (history->size >= MAX_HISTORY) {
        return;
    }
    Action *action = &history->entries[history->size];
    action->type = type;
    action->index = index;
    memset(&action->entity, 0, sizeof(Entity));
    if (entity != NULL) {
        action->entity = *entity;
    }
    history->size += 1;
}

void record_add(History *history, int ident) {
    Entity marker;
    memset(&marker, 0, sizeof(Entity));
    marker.id = ident;
    push_action(history, ACTION_ADD, -1, &marker);
}

void record_update(History *history, int index, const Entity *before) {
    push_action(history, ACTION_UPDATE, index, before);
}

void record_delete(History *history, int index, const Entity *before) {
    push_action(history, ACTION_DEL, index, before);
}

bool undo_last(History *history, Store *store, const char **label) {
    if (history->size <= 0) {
        return false;
    }
    history->size -= 1;
    Action action = history->entries[history->size];
    if (action.type == ACTION_ADD) {
        int index = store_find_index(store, action.entity.id);
        if (index >= 0) {
            Entity removed;
            store_remove(store, index, &removed);
        }
        *label = "ADD";
        return true;
    }
    if (action.type == ACTION_UPDATE) {
        int index = store_find_index(store, action.entity.id);
        if (index >= 0) {
            store_replace(store, index, &action.entity);
        } else {
            store_insert(store, action.index, &action.entity);
        }
        *label = "UPDATE";
        return true;
    }
    store_insert(store, action.index, &action.entity);
    *label = "DEL";
    return true;
}
