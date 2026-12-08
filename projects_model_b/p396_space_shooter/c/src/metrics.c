#include "common.h"

static int sort_hp(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void met_state(const Registry *reg) {
    const Ship *ship = &reg->ship;
    int active = 0, destroyed = 0;
    reg_counters(reg, &active, &destroyed);
    printf("STATE x=%lld y=%lld power=%lld hull=%lld shield=%lld fuel=%lld "
           "credits=%lld score=%lld kills=%lld active=%d\n",
           (long long)ship->x, (long long)ship->y, (long long)ship->power,
           (long long)ship->hull, (long long)ship->shield, (long long)ship->fuel,
           (long long)ship->credits, (long long)ship->score, (long long)ship->kills, active);
}

void met_stats(const Registry *reg) {
    int active = 0, destroyed = 0;
    reg_counters(reg, &active, &destroyed);
    int64_t hps[MAX_ENEMIES];
    int count = 0;
    for (int i = 0; i < reg->enemy_count; ++i) {
        if (strcmp(reg->enemies[i].status, "active") == 0) {
            hps[count++] = reg->enemies[i].hp;
        }
    }
    qsort(hps, (size_t)count, sizeof(hps[0]), sort_hp);
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += hps[i];
    }
    int64_t mean = count > 0 ? total / count : 0;
    int64_t median = 0;
    if (count % 2 == 1) {
        median = hps[count / 2];
    } else if (count > 0) {
        median = (hps[count / 2 - 1] + hps[count / 2]) / 2;
    }
    int64_t maximum = count > 0 ? hps[count - 1] : 0;
    int64_t minimum = count > 0 ? hps[0] : 0;
    int64_t ratio = reg->spawned > 0 ? reg->ship.kills * 10000 / reg->spawned : 0;
    printf("STATS spawned=%d active=%d destroyed=%d kills=%lld score=%lld credits=%lld "
           "fuel=%lld meanhp=%lld medianhp=%lld maxhp=%lld minhp=%lld killratio=%lld\n",
           reg->spawned, active, destroyed, (long long)reg->ship.kills,
           (long long)reg->ship.score, (long long)reg->ship.credits,
           (long long)reg->ship.fuel, (long long)mean, (long long)median,
           (long long)maximum, (long long)minimum, (long long)ratio);
}
