#include "app.h"

#include <stddef.h>
#include <string.h>

void store_init(Store *store) {
    memset(store, 0, sizeof(*store));
    store->next_seq = 1;
}

Shot *store_find(Store *store, const char *id) {
    int index = 0;
    while (index < APP_MAX_SHOTS) {
        Shot *shot = &store->shots[index];
        if (shot->used && strcmp(shot->id, id) == 0) {
            return shot;
        }
        index += 1;
    }
    return NULL;
}

const Shot *store_find_const(const Store *store, const char *id) {
    int index = 0;
    while (index < APP_MAX_SHOTS) {
        const Shot *shot = &store->shots[index];
        if (shot->used && strcmp(shot->id, id) == 0) {
            return shot;
        }
        index += 1;
    }
    return NULL;
}

int store_insert(Store *store, const Shot *shot) {
    if (store_find_const(store, shot->id) != NULL) {
        return 0;
    }
    int index = 0;
    while (index < APP_MAX_SHOTS) {
        if (!store->shots[index].used) {
            store->shots[index] = *shot;
            store->shots[index].used = 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_remove(Store *store, const char *id) {
    Shot *shot = store_find(store, id);
    if (shot == NULL) {
        return 0;
    }
    shot->used = 0;
    return 1;
}

int store_restore(Store *store, const Shot *shot) {
    Shot *existing = store_find(store, shot->id);
    if (existing != NULL) {
        *existing = *shot;
        existing->used = 1;
        return 1;
    }
    Shot restored = *shot;
    restored.used = 1;
    return store_insert(store, &restored);
}

int store_active_count(const Store *store) {
    int count = 0;
    int index = 0;
    while (index < APP_MAX_SHOTS) {
        if (store->shots[index].used) {
            count += 1;
        }
        index += 1;
    }
    return count;
}

int store_next_sequence(Store *store) {
    int value = store->next_seq;
    store->next_seq += 1;
    return value;
}

const char *type_name(int type) {
    if (type == 1) {
        return "3PT";
    }
    if (type == 2) {
        return "FT";
    }
    return "2PT";
}

int points_for_type(int type) {
    if (type == 1) {
        return 3;
    }
    if (type == 2) {
        return 1;
    }
    return 2;
}

int zone_index(int distance) {
    if (distance <= 3) {
        return 0;
    }
    if (distance <= 15) {
        return 1;
    }
    if (distance <= 23) {
        return 2;
    }
    return 3;
}
