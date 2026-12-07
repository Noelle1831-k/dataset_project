#include "app.h"

const char *mutation_add(Store *store, History *history, int athlete_id,
                         const char *name, int speed, int agility, int accuracy) {
    if (store->count >= CAPACITY) {
        return "CAPACITY";
    }
    if (store_find(store, athlete_id) != NULL) {
        return "DUP";
    }
    Athlete athlete;
    memset(&athlete, 0, sizeof(athlete));
    athlete.id = athlete_id;
    snprintf(athlete.name, sizeof(athlete.name), "%s", name);
    athlete.speed = speed;
    athlete.agility = agility;
    athlete.accuracy = accuracy;
    if (!store_add(store, &athlete)) {
        return "CAPACITY";
    }
    if (!history_push(history, ACTION_ADD, athlete_id, -1, -1, NULL)) {
        store_remove(store, athlete_id);
        return "CAPACITY";
    }
    return NULL;
}

const char *mutation_set(Store *store, History *history, int athlete_id,
                         int metric, int value) {
    Athlete *athlete = store_find(store, athlete_id);
    if (athlete == NULL) {
        return "NOTFOUND";
    }
    int old_value = metric_value(athlete, metric);
    store_set(store, athlete_id, metric, value);
    if (!history_push(history, ACTION_SET, athlete_id, metric, old_value, NULL)) {
        store_set(store, athlete_id, metric, old_value);
        return "CAPACITY";
    }
    return NULL;
}

const char *mutation_delete(Store *store, History *history, int athlete_id) {
    Athlete *athlete = store_find(store, athlete_id);
    if (athlete == NULL) {
        return "NOTFOUND";
    }
    Athlete snapshot = *athlete;
    store_remove(store, athlete_id);
    if (!history_push(history, ACTION_DEL, athlete_id, -1, -1, &snapshot)) {
        store_restore(store, &snapshot);
        return "CAPACITY";
    }
    return NULL;
}

int mutation_undo(Store *store, History *history, int *kind, int *athlete_id) {
    Action action;
    if (!history_pop(history, &action)) {
        return 0;
    }
    if (action.kind == ACTION_ADD) {
        store_remove(store, action.athlete_id);
    } else if (action.kind == ACTION_SET) {
        Athlete *athlete = store_find(store, action.athlete_id);
        if (athlete != NULL) {
            store_set(store, action.athlete_id, action.metric, action.old_value);
        }
    } else if (action.kind == ACTION_DEL) {
        store_restore(store, &action.snapshot);
    }
    *kind = action.kind;
    *athlete_id = action.athlete_id;
    return 1;
}
