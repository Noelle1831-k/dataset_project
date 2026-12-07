#include "common.h"

static int aid_compare(const void *left, const void *right) {
    const Alien *a = (const Alien *)left;
    const Alien *b = (const Alien *)right;
    return (a->aid > b->aid) - (a->aid < b->aid);
}

void reg_reset(Registry *registry) {
    registry->count = 0;
    registry->next_id = 1;
}

void reg_add(Registry *registry, const Alien *alien) {
    if (registry->count >= MAX_ALIENS) return;
    registry->items[registry->count++] = *alien;
    if (alien->aid >= registry->next_id) {
        registry->next_id = alien->aid + 1;
    }
}

Alien *reg_get(Registry *registry, int aid) {
    for (int index = 0; index < registry->count; index++) {
        if (registry->items[index].aid == aid) {
            return &registry->items[index];
        }
    }
    return NULL;
}

void reg_sorted(Registry *registry, Alien *out, int *count) {
    for (int index = 0; index < registry->count; index++) {
        out[index] = registry->items[index];
    }
    qsort(out, (size_t)registry->count, sizeof(Alien), aid_compare);
    *count = registry->count;
}

int reg_alive_count(const Registry *registry) {
    int total = 0;
    for (int index = 0; index < registry->count; index++) {
        if (registry->items[index].alive) total++;
    }
    return total;
}

int reg_hp_total(const Registry *registry) {
    int total = 0;
    for (int index = 0; index < registry->count; index++) {
        total += registry->items[index].hp;
    }
    return total;
}
