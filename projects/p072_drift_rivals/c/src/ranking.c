#include "app.h"

/* Deterministic multi-key ranking with explicit tie-breaking. */

static int car_less(const Car *a, const Car *b) {
    if (a->best != b->best) {
        return a->best > b->best;
    }
    if (a->damage != b->damage) {
        return a->damage < b->damage;
    }
    return a->cid < b->cid;
}

void ranked_cars(const World *w, const Car **out, int *n) {
    int count = 0;
    int i;
    int j;
    int ids[MAX_CARS];
    int total = world_ids(w, ids);
    for (i = 0; i < total; i += 1) {
        const Car *car = world_find_const(w, ids[i]);
        if (car != NULL) {
            out[count] = car;
            count += 1;
        }
    }
    for (i = 1; i < count; i += 1) {
        const Car *key = out[i];
        j = i - 1;
        while (j >= 0 && car_less(key, out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    *n = count;
}

const Car *leader_car(const World *w) {
    const Car *picks[MAX_CARS];
    int n = 0;
    ranked_cars(w, picks, &n);
    if (n == 0) {
        return NULL;
    }
    return picks[0];
}
