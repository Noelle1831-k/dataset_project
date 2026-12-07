#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Route *a = (const Route *)left;
    const Route *b = (const Route *)right;
    long long score_a = pace_score(a);
    long long score_b = pace_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    return strcmp(a->rid, b->rid);
}

long long pace_score(const Route *route) {
    if (route->dur <= 0) {
        return 0;
    }
    return (route->dist * 1000) / route->dur;
}

void rank_command(Store *state, const char *mode, long long limit, char *out, int cap) {
    Route *buffer = (Route *)malloc(sizeof(Route) * MAX_ROUTES);
    int count = 0;
    int used = 0;
    int index = 0;
    if (buffer == NULL) {
        snprintf(out, (size_t)cap, "ERR MEM");
        return;
    }
    count = collect_routes(state, mode, buffer, MAX_ROUTES);
    qsort(buffer, (size_t)count, sizeof(Route), compare_rank);
    if (limit <= 0) {
        count = 0;
    } else if (limit < (long long)count) {
        count = (int)limit;
    }
    if (count == 0) {
        snprintf(out, (size_t)cap, "OK RANK 0 -");
        free(buffer);
        return;
    }
    used = snprintf(out, (size_t)cap, "OK RANK %d ", count);
    index = 0;
    while (index < count && used < cap) {
        if (index > 0) {
            used += snprintf(out + used, (size_t)(cap - used), ",");
        }
        if (used >= cap) {
            break;
        }
        used += snprintf(out + used, (size_t)(cap - used), "%s:%lld",
                         buffer[index].rid, pace_score(&buffer[index]));
        index += 1;
    }
    free(buffer);
}
