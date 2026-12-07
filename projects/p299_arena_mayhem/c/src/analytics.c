#include "app.h"

static int compare_ints(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int collect_living_hp(const Arena *arena, int *values) {
    int count = 0;
    int i = 0;
    while (i < arena->count) {
        if (arena->fighters[i].alive) {
            values[count] = arena->fighters[i].hp;
            count += 1;
        }
        i += 1;
    }
    return count;
}

static int average_hp(const Arena *arena) {
    int values[MAX_FIGHTERS];
    int count = collect_living_hp(arena, values);
    int total = 0;
    int i = 0;
    if (count == 0) {
        return 0;
    }
    while (i < count) {
        total += values[i];
        i += 1;
    }
    return total / count;
}

static int median_hp(const Arena *arena) {
    int values[MAX_FIGHTERS];
    int count = collect_living_hp(arena, values);
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(values[0]), compare_ints);
    return values[(count - 1) / 2];
}

int do_stats(const Arena *arena, Result *res) {
    res->count = 1;
    snprintf(res->lines[0], MAX_LINE, "OK STATS %d %d %d %d %d %d %d %d %s",
             arena->tick, arena->moves, arena->attacks, arena->pickups,
             arena->damage, arena->kills, average_hp(arena), median_hp(arena),
             weapon_leader(arena));
    return 1;
}
