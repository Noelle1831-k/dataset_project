#include "app.h"

#include <string.h>

const char *mutation_add(Store *store, History *history, const ShotInput *values) {
    if (store_find_const(store, values->id) != NULL) {
        return "DUP_ID";
    }
    Shot shot;
    memset(&shot, 0, sizeof(shot));
    strncpy(shot.id, values->id, APP_MAX_NAME - 1);
    strncpy(shot.player, values->player, APP_MAX_NAME - 1);
    shot.type = values->type;
    shot.distance = values->distance;
    shot.made = values->made;
    shot.seq = store_next_sequence(store);
    shot.used = 1;
    if (!store_insert(store, &shot)) {
        return "FULL";
    }
    Shot empty;
    memset(&empty, 0, sizeof(empty));
    history_record(history, "ADD", shot.id, &empty);
    return NULL;
}

const char *mutation_update(Store *store, History *history, const ShotInput *values) {
    Shot *current = store_find(store, values->id);
    if (current == NULL) {
        return "NOT_FOUND";
    }
    Shot previous = *current;
    strncpy(current->player, values->player, APP_MAX_NAME - 1);
    current->type = values->type;
    current->distance = values->distance;
    current->made = values->made;
    history_record(history, "UPDATE", current->id, &previous);
    return NULL;
}

const char *mutation_delete(Store *store, History *history, const char *id) {
    const Shot *found = store_find_const(store, id);
    if (found == NULL) {
        return "NOT_FOUND";
    }
    Shot previous = *found;
    store_remove(store, id);
    history_record(history, "DEL", id, &previous);
    return NULL;
}
