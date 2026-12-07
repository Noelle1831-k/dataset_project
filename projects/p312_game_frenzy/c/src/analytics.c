#include "app.h"

static int number_compare(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long median_of(long long *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(values[0]), number_compare);
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void cmd_stats(World *world, char *out) {
    long long heights[MAX_FIGHTERS];
    int alive = 0;
    long long total_hp = 0;
    for (int i = 0; i < world->count; i += 1) {
        Fighter *fighter = &world->fighters[i];
        if (fighter->alive) {
            alive += 1;
        }
        total_hp += fighter->hp;
        heights[i] = fighter->hp;
    }
    int dead = world->count - alive;
    long long mean = world->count > 0 ? total_hp / world->count : 0;
    long long middle = median_of(heights, world->count);
    long long top = best_score(world);
    snprintf(out, OUT_SIZE, "OK STATS %d %d %lld %lld %lld %lld %lld %d",
             alive, dead, total_hp, mean, middle, top,
             world->points, world->unlocked_count);
}
