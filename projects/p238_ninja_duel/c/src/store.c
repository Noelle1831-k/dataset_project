#include "app.h"

const char *const STANCE_NAMES[4] = {"wind", "water", "fire", "shadow"};
const int STANCE_BONUS[4] = {1, 0, 3, 2};
const int STANCE_SCORE[4] = {20, 10, 30, 25};

void store_init(Store *s, int duels) {
    memset(s, 0, sizeof(Store));
    s->duels = duels;
    s->seq = 1;
}

void store_clear_ninjas(Store *s) {
    s->count = 0;
}

Ninja *store_find(Store *s, const char *id) {
    for (int i = 0; i < s->count; i++) {
        if (strcmp(s->items[i].id, id) == 0) {
            return &s->items[i];
        }
    }
    return NULL;
}

Ninja *store_add(Store *s, const char *id, int duel, int hp,
                 int stamina, int atk, int stance) {
    Ninja *n = NULL;
    if (s->count >= MAX_NINJAS) {
        return NULL;
    }
    n = &s->items[s->count];
    memset(n, 0, sizeof(Ninja));
    strncpy(n->id, id, 16);
    n->id[16] = '\0';
    n->duel = duel;
    n->hp = hp;
    n->stamina = stamina;
    n->atk = atk;
    n->stance = stance;
    n->x = 4;
    n->y = 4;
    n->seq = s->seq;
    s->count += 1;
    s->seq += 1;
    return n;
}

int store_count(const Store *s) {
    return s->count;
}

void store_snapshot(const Store *s, Snapshot *snap) {
    memcpy(snap->items, s->items, sizeof(Ninja) * (size_t)s->count);
    snap->count = s->count;
    snap->duels = s->duels;
    snap->seq = s->seq;
    snap->strikes = s->strikes;
    snap->dmg_sum = s->dmg_sum;
}

void store_restore(Store *s, const Snapshot *snap) {
    memcpy(s->items, snap->items, sizeof(Ninja) * (size_t)snap->count);
    s->count = snap->count;
    s->duels = snap->duels;
    s->seq = snap->seq;
    s->strikes = snap->strikes;
    s->dmg_sum = snap->dmg_sum;
}
