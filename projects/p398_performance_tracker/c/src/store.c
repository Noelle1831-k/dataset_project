#include "app.h"

int athlete_total(const Athlete *athlete) {
    return athlete->speed + athlete->agility + athlete->accuracy;
}

int metric_value(const Athlete *athlete, int metric) {
    if (metric == SPEED) {
        return athlete->speed;
    }
    if (metric == AGILITY) {
        return athlete->agility;
    }
    if (metric == ACCURACY) {
        return athlete->accuracy;
    }
    return athlete_total(athlete);
}

const char *metric_field(int metric) {
    if (metric == SPEED) {
        return "speed";
    }
    if (metric == AGILITY) {
        return "agility";
    }
    return "accuracy";
}

void store_init(Store *store) {
    store->count = 0;
}

Athlete *store_find(Store *store, int athlete_id) {
    int index = 0;
    while (index < store->count) {
        if (store->athletes[index].id == athlete_id) {
            return &store->athletes[index];
        }
        index += 1;
    }
    return NULL;
}

const Athlete *store_find_const(const Store *store, int athlete_id) {
    int index = 0;
    while (index < store->count) {
        if (store->athletes[index].id == athlete_id) {
            return &store->athletes[index];
        }
        index += 1;
    }
    return NULL;
}

int store_add(Store *store, const Athlete *athlete) {
    if (store->count >= CAPACITY || store_find(store, athlete->id) != NULL) {
        return 0;
    }
    store->athletes[store->count] = *athlete;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int athlete_id) {
    int index = 0;
    while (index < store->count) {
        if (store->athletes[index].id == athlete_id) {
            int move = index;
            while (move + 1 < store->count) {
                store->athletes[move] = store->athletes[move + 1];
                move += 1;
            }
            store->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_restore(Store *store, const Athlete *athlete) {
    if (store->count >= CAPACITY || store_find(store, athlete->id) != NULL) {
        return 0;
    }
    store->athletes[store->count] = *athlete;
    store->count += 1;
    return 1;
}

Athlete *store_set(Store *store, int athlete_id, int metric, int value) {
    Athlete *athlete = store_find(store, athlete_id);
    if (athlete == NULL) {
        return NULL;
    }
    if (metric == SPEED) {
        athlete->speed = value;
    } else if (metric == AGILITY) {
        athlete->agility = value;
    } else if (metric == ACCURACY) {
        athlete->accuracy = value;
    }
    return athlete;
}
