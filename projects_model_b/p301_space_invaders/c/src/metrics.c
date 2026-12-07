#include "common.h"

static int int_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int64_t met_mean_bp(int64_t total, int64_t count) {
    if (count <= 0) return 0;
    return (total * 10000) / count;
}

int met_median(int *values, int count) {
    if (count <= 0) return 0;
    qsort(values, (size_t)count, sizeof(int), int_compare);
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    int64_t pair = (int64_t)values[middle - 1] + values[middle];
    return (int)(pair / 2);
}

void met_describe(const Alien *rows, int count, const Registry *registry,
                  char *out, size_t cap) {
    int alive = reg_alive_count(registry);
    int dead = count - alive;
    int hp_now = reg_hp_total(registry);
    int hp_cap = 0;
    int x_total = 0;
    int positions[MAX_ALIENS];
    for (int index = 0; index < count; index++) {
        hp_cap += rows[index].max_hp;
        x_total += rows[index].x;
        positions[index] = rows[index].x;
    }
    int median = met_median(positions, count);
    snprintf(out, cap,
             "STATS total=%d alive=%d dead=%d hp=%d hp_max=%d "
             "x_mean_bp=%" PRId64 " x_median=%d",
             count, alive, dead, hp_now, hp_cap,
             met_mean_bp(x_total, count), median);
}
