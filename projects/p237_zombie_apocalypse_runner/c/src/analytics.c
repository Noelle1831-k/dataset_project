#include "app.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

int median_score(int *scores, int n) {
    int mid = 0;
    if (n <= 0) {
        return 0;
    }
    qsort(scores, (size_t)n, sizeof(int), compare_int);
    mid = n / 2;
    if (n % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

int busiest_zone(const int *zones) {
    int best = -1;
    int best_count = 0;
    int zone = 0;
    while (zone < ZONE_COUNT) {
        int count = zones[zone];
        if (count > best_count) {
            best_count = count;
            best = zone;
        }
        zone += 1;
    }
    return best;
}

int cmd_stats(World *w, char **tok, int n, Buffer *out, const char **err) {
    int count = 0;
    int alive = 0;
    int total = 0;
    int down = 0;
    int avg = 0;
    int median = 0;
    int zones[ZONE_COUNT];
    int scores[MAX_SURVIVORS];
    int i = 0;
    if (!require_tokens(n, 1, err)) {
        return 0;
    }
    (void)tok;
    memset(zones, 0, sizeof(zones));
    count = w->count;
    while (i < count) {
        const Survivor *s = &w->survivors[i];
        total += s->score;
        scores[i] = s->score;
        if (s->alive != 0) {
            alive += 1;
        }
        zones[s->zone] += 1;
        i += 1;
    }
    down = count - alive;
    if (count > 0) {
        avg = total / count;
        median = median_score(scores, count);
    }
    buffer_add(out, "STATS ");
    buffer_add_int(out, count);
    buffer_add(out, " ");
    buffer_add_int(out, alive);
    buffer_add(out, " ");
    buffer_add_int(out, down);
    buffer_add(out, " ");
    buffer_add_int(out, total);
    buffer_add(out, " ");
    buffer_add_int(out, avg);
    buffer_add(out, " ");
    buffer_add_int(out, median);
    buffer_add(out, " ");
    buffer_add_int(out, busiest_zone(zones));
    buffer_add(out, " ");
    buffer_add_int(out, w->escaped);
    return 1;
}
