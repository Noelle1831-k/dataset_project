#include "app.h"

static const char *WEAPON_NAMES[4] = {"PISTOL", "RIFLE", "SHOTGUN", "SNIPER"};

int rank_compare_ptr(const void *pa, const void *pb) {
    const Fighter *a = *(const Fighter *const *)pa;
    const Fighter *b = *(const Fighter *const *)pb;
    int sa = a->alive ? 0 : 1;
    int sb = b->alive ? 0 : 1;
    if (sa != sb) {
        return sa < sb ? -1 : 1;
    }
    if (a->kills != b->kills) {
        return a->kills > b->kills ? -1 : 1;
    }
    if (a->hp != b->hp) {
        return a->hp > b->hp ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

const char *weapon_leader(const Arena *arena) {
    int counts[4] = {0, 0, 0, 0};
    int best = -1;
    int i = 0;
    int w = 0;
    while (i < arena->count) {
        const Fighter *fighter = &arena->fighters[i];
        if (fighter->alive) {
            w = 0;
            while (w < 4) {
                if (strcmp(fighter->weapon, WEAPON_NAMES[w]) == 0) {
                    counts[w] += 1;
                    break;
                }
                w += 1;
            }
        }
        i += 1;
    }
    i = 0;
    while (i < 4) {
        if (counts[i] > 0 && (best < 0 || counts[i] > counts[best])) {
            best = i;
        }
        i += 1;
    }
    if (best < 0) {
        return "NONE";
    }
    return WEAPON_NAMES[best];
}
