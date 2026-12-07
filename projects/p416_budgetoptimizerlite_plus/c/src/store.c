#include "app.h"

void store_init(Store *s) {
    s->histLen = 0;
    s->itemCount = 0;
    for (int i = 0; i < MAX_ITEMS; i += 1) {
        s->items[i].used = 0;
    }
    for (int i = 0; i < MAX_LIMITS; i += 1) {
        s->limits[i].used = 0;
    }
}

Entity *entity_find(Store *s, const char *eid) {
    for (int i = 0; i < MAX_ITEMS; i += 1) {
        if (s->items[i].used && strcmp(s->items[i].eid, eid) == 0) {
            return &s->items[i];
        }
    }
    return NULL;
}

int store_insert(Store *s, const Entity *ent) {
    if (s->itemCount >= MAX_ITEMS) {
        return 0;
    }
    for (int i = 0; i < MAX_ITEMS; i += 1) {
        if (!s->items[i].used) {
            s->items[i] = *ent;
            s->items[i].used = 1;
            s->itemCount += 1;
            return 1;
        }
    }
    return 0;
}

int store_remove(Store *s, const char *eid) {
    Entity *slot = entity_find(s, eid);
    if (slot == NULL) {
        return 0;
    }
    slot->used = 0;
    s->itemCount -= 1;
    return 1;
}

long long limit_of(Store *s, const char *cat) {
    for (int i = 0; i < MAX_LIMITS; i += 1) {
        if (s->limits[i].used && strcmp(s->limits[i].cat, cat) == 0) {
            return s->limits[i].limit;
        }
    }
    return 0;
}

int limit_set(Store *s, const char *cat, long long cents) {
    LimitRec *free_slot = NULL;
    for (int i = 0; i < MAX_LIMITS; i += 1) {
        if (s->limits[i].used && strcmp(s->limits[i].cat, cat) == 0) {
            if (cents == 0) {
                s->limits[i].used = 0;
            } else {
                s->limits[i].limit = cents;
            }
            return 1;
        }
        if (!s->limits[i].used && free_slot == NULL) {
            free_slot = &s->limits[i];
        }
    }
    if (cents == 0) {
        return 1;
    }
    if (free_slot == NULL) {
        return 0;
    }
    free_slot->used = 1;
    free_slot->limit = cents;
    snprintf(free_slot->cat, CAT_MAX, "%s", cat);
    return 1;
}
