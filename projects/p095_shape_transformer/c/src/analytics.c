#include "app.h"

void summarize(const State *state, Stats *stats) {
    int i;
    memset(stats, 0, sizeof(Stats));
    stats->count = state->count;
    for (i = 0; i < state->count; i += 1) {
        const Shape *shape = &state->shapes[i];
        long long area = shape->area;
        stats->total += area;
        if (stats->minimum == 0 || area < stats->minimum) {
            stats->minimum = area;
        }
        if (area > stats->maximum) {
            stats->maximum = area;
        }
        if (strcmp(shape->kind, "rect") == 0) {
            stats->rect += 1;
        } else if (strcmp(shape->kind, "circle") == 0) {
            stats->circle += 1;
        } else {
            stats->tri += 1;
        }
        if (shape->rot != 0) {
            stats->rotated += 1;
        }
        if (shape->skew != 0) {
            stats->skewed += 1;
        }
    }
    if (stats->count > 0) {
        stats->average = stats->total / stats->count;
    }
    stats->undo = state->hcount;
}

int cmd_stats(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    Stats stats;
    (void)toks;
    if (n != 2) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    summarize(state, &stats);
    printf("STATS count=%lld total_area=%lld avg_area=%lld max_area=%lld "
           "min_area=%lld rect=%lld circle=%lld tri=%lld rotated=%lld "
           "skewed=%lld undo=%lld\n",
           stats.count, stats.total, stats.average, stats.maximum,
           stats.minimum, stats.rect, stats.circle, stats.tri,
           stats.rotated, stats.skewed, stats.undo);
    return 1;
}
