#include "app.h"

/* World container with car records and snapshot-ready layout. */

void world_init(World *w) {
    w->inited = 0;
    w->base = 0;
    w->segments = 0;
    w->runs = 0;
    w->count = 0;
}

void world_reset(World *w, int base, int segments) {
    int i;
    world_init(w);
    w->inited = 1;
    w->base = base;
    w->segments = segments;
    for (i = 0; i < MAX_CARS; i += 1) {
        w->cars[i].cid = 0;
        w->cars[i].name[0] = '\0';
        w->cars[i].grip = 1;
        w->cars[i].power = 1;
        w->cars[i].damage = 0;
        w->cars[i].runs = 0;
        w->cars[i].best = 0;
    }
}

Car *world_find(World *w, int cid) {
    int i;
    for (i = 0; i < w->count; i += 1) {
        if (w->cars[i].cid == cid) {
            return &w->cars[i];
        }
    }
    return NULL;
}

const Car *world_find_const(const World *w, int cid) {
    int i;
    for (i = 0; i < w->count; i += 1) {
        if (w->cars[i].cid == cid) {
            return &w->cars[i];
        }
    }
    return NULL;
}

Car *world_add(World *w, int cid, const char *name, int grip, int power) {
    Car *car;
    if (w->count >= MAX_CARS) {
        return NULL;
    }
    car = &w->cars[w->count];
    car->cid = cid;
    strncpy(car->name, name, NAME_MAX - 1);
    car->name[NAME_MAX - 1] = '\0';
    car->grip = grip;
    car->power = power;
    car->damage = 0;
    car->runs = 0;
    car->best = 0;
    w->count += 1;
    return car;
}

int world_ids(const World *w, int *out) {
    int i;
    int j;
    for (i = 0; i < w->count; i += 1) {
        out[i] = w->cars[i].cid;
    }
    for (i = 0; i < w->count; i += 1) {
        for (j = i + 1; j < w->count; j += 1) {
            if (out[j] < out[i]) {
                int tmp = out[i];
                out[i] = out[j];
                out[j] = tmp;
            }
        }
    }
    return w->count;
}

int world_damaged(const World *w) {
    int i;
    int total = 0;
    for (i = 0; i < w->count; i += 1) {
        if (w->cars[i].damage > 0) {
            total += 1;
        }
    }
    return total;
}
